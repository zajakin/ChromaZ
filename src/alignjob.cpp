#include <QCoreApplication>
#include "alignjob.h"
#include "msa.h"
#include "ab1parser.h"
#include "bowtie2.h"
#include "minimap2.h"
#include "samalign.h"
#include <algorithm>
#include <cctype>
#include <array>
#include <cstring>
#include <mutex>
#include <new>
#include <stdexcept>
#include <thread>

namespace {
// Сообщения для окна (контекст перевода AlignJob); в пакетном режиме переводчика нет — по-английски.
struct Text {
  Q_DECLARE_TR_FUNCTIONS(AlignJob)
};
} // namespace

namespace {

std::string cleanSeq(const QString &raw) {
  std::string in = raw.toStdString(), out;
  out.reserve(in.size());
  for (char c : in) if (c != '-' && c != ' ') out.push_back(c);
  return out;
}

QString fromStd(const std::string &s) { return QString::fromStdString(s); }

const char *kOutOfMemory = QT_TRANSLATE_NOOP(
    "AlignJob",
    "Not enough memory for the alignment. Use the Wavefront (WFA) algorithm, Bowtie 2 or minimap2 "
    "(they need a loaded reference), a shorter reference, or fewer threads.");

// Число потоков по умолчанию: не больше 8 — каждый держит свои матрицы динамического
// программирования. Явное значение (поле Threads / --threads) ограничивается только бюджетом памяти.
int resolveThreads(int threads) {
  int T = threads > 0 ? threads : std::min(8, (int)std::thread::hardware_concurrency());
  return T > 0 ? T : 2;
}

// Пул потоков на std::thread: fn(i) для i = 0..n-1. При исключении в fn возвращает false и
// (если error != nullptr) текст первой ошибки.
bool parallelFor(int n, int threads, const std::atomic<bool> &cancel, const std::function<void(int)> &fn,
                 QString *error = nullptr) {
  int T = std::max(1, std::min(resolveThreads(threads), n));
  std::atomic<int> next{0};
  std::atomic<bool> failed{false};
  // Текст ошибки — в буфере без выделения памяти: при bad_alloc новое выделение могло бы не удаться.
  std::mutex errMutex;
  bool haveError = false, outOfMemory = false;
  char what[256] = {0};
  auto record = [&](bool oom, const char *msg) {
    std::lock_guard<std::mutex> lock(errMutex);
    if (haveError) return;
    haveError = true;
    outOfMemory = oom;
    if (msg) std::strncpy(what, msg, sizeof(what) - 1);
  };
  auto worker = [&]() {
    for (;;) {
      if (cancel.load() || failed.load()) return;
      int i = next.fetch_add(1);
      if (i >= n) return;
      try { fn(i); }
      catch (const std::bad_alloc &) { record(true, nullptr); failed = true; return; }
      catch (const std::exception &e) { record(false, e.what()); failed = true; return; }
      catch (...) { record(false, "unknown error"); failed = true; return; }
    }
  };
  if (T == 1) { worker(); }
  else {
    std::vector<std::thread> pool;
    pool.reserve(T - 1);
    for (int t = 0; t < T - 1; ++t) pool.emplace_back(worker);
    worker();
    for (auto &th : pool) th.join();
  }
  if (failed.load() && error) {
    if (outOfMemory) *error = QCoreApplication::translate("AlignJob", kOutOfMemory);
    else *error = Text::tr("Alignment failed: %1").arg(QString::fromLocal8Bit(what));
  }
  return !failed.load();
}

// Названия — те же, что в меню алгоритмов главного окна (общий перевод, контекст MainWindow).
QString algorithmName(AlignmentAlgorithm a) {
  switch (a) {
  case AlignmentAlgorithm::OverlapCAP3:     return QCoreApplication::translate("MainWindow", "Overlap (CAP3-style)");
  case AlignmentAlgorithm::AffineGapBlock:  return QCoreApplication::translate("MainWindow", "Gotoh (Affine)");
  case AlignmentAlgorithm::NeedlemanWunsch: return "Needleman-Wunsch";
  case AlignmentAlgorithm::SmithWaterman:   return "Smith-Waterman";
  case AlignmentAlgorithm::BlastSeedExtend: return QCoreApplication::translate("MainWindow", "Seed & Extend (BLAST-like)");
  case AlignmentAlgorithm::BandedGlobal:    return QCoreApplication::translate("MainWindow", "Banded DP");
  case AlignmentAlgorithm::Wavefront:       return "Wavefront (WFA)";
  case AlignmentAlgorithm::InternalClustal: return QCoreApplication::translate("MainWindow", "Clustal-style");
  case AlignmentAlgorithm::Bowtie2:         return "Bowtie 2";
  case AlignmentAlgorithm::Minimap2:        return "minimap2";
  }
  return "?";
}

QString formatBytes(double b) {
  if (b >= 1024.0 * 1024 * 1024) return QString("%1 GB").arg(b / (1024.0 * 1024 * 1024), 0, 'f', 1);
  return QString("%1 MB").arg(b / (1024.0 * 1024), 0, 'f', 0);
}

// Сколько потоков можно запустить, не выходя за бюджет памяти; 0 — не помещается даже одно
// выравнивание (тогда *error заполнен).
int threadsWithinBudget(AlignmentAlgorithm algo, qint64 refLen, qint64 maxReadLen, int threads, QString *error) {
  const int T = resolveThreads(threads);
  const double per = estimateAlignmentBytes(algo, refLen, maxReadLen);
  if (per <= 0.0) return T;
  if (per > kAlignMemoryBudgetBytes) {
    if (error) {
      *error = Text::tr("The %1 algorithm needs about %2 of memory to align one read here (reference %3 bp, "
                       "longest read %4 bp), more than the %5 limit. Use the Wavefront (WFA) algorithm, "
                       "Bowtie 2 or minimap2 (they need a loaded reference), or a shorter reference.")
                 .arg(algorithmName(algo), formatBytes(per)).arg(refLen).arg(maxReadLen)
                 .arg(formatBytes(kAlignMemoryBudgetBytes));
    }
    return 0;
  }
  return std::max(1, std::min(T, (int)(kAlignMemoryBudgetBytes / per)));
}

} // namespace

double estimateAlignmentBytes(AlignmentAlgorithm algo, qint64 refLen, qint64 readLen) {
  int matrices = 1;                 // CAP3, Needleman-Wunsch, Smith-Waterman, BLAST, Banded
  if (algo == AlignmentAlgorithm::AffineGapBlock || algo == AlignmentAlgorithm::InternalClustal) matrices = 3;
  if (algo == AlignmentAlgorithm::Wavefront || isExternalAlgorithm(algo)) return 0.0;   // память — у внешней программы
  // Матрица — вектор строк: (refLen + 1) строк по (readLen + 1) int и ~40 байт служебных данных строки.
  return double(matrices) * double(refLen + 1) * (double(readLen + 1) * sizeof(int) + 40.0);
}

// ---------------------------------------------------------------------------
void reinsertDeletedBases(QString &alignedRef, QString &alignedRead, const QString &orientedRaw) {
  const std::string raw = orientedRaw.toStdString();
  if (raw.find(' ') == std::string::npos) return;
  std::string rf = alignedRef.toStdString(), rd = alignedRead.toStdString();
  size_t p = 0;
  for (char ch : raw) {
    if (ch == '-') continue;   // гэпы исходного файла (FASTA) не входили в выравнивание — см. cleanSeq()
    if (ch == ' ') {
      if (p < rd.size() && rd[p] == '-') { rd[p] = ' '; ++p; }      // занимаем соседний гэп
      else { rd.insert(p, 1, ' '); rf.insert(p, 1, '-'); ++p; }     // новая колонка
    } else {
      while (p < rd.size() && rd[p] == '-') ++p;
      ++p;
    }
  }
  alignedRef = fromStd(rf);
  alignedRead = fromStd(rd);
}

// ---------------------------------------------------------------------------
MasterAlignment buildMaster(const QString &ungappedRef, const std::vector<AlignJobTrackOut> &tracks) {
  MasterAlignment m;
  const std::string ref = ungappedRef.toStdString();
  const int N = (int)ref.size();
  const size_t K = tracks.size();
  m.masterReads.resize(K);

  // Вставки рида хранятся разреженно (позиция и буквы): с референсом в 1 млн п.н. по пустой строке
  // на каждую позицию заняли бы ~32 МБ на рид.
  struct Insertion { int at; std::string s; };   // перед основанием референса at (at == N — после последнего)
  std::vector<std::vector<Insertion>> ins(K);
  std::vector<std::string> match(K);
  std::vector<int> maxGaps(N + 1, 0);

  for (size_t k = 0; k < K; ++k) {
    if (!tracks[k].valid) continue;
    match[k].assign(N, '-');
    const std::string a = tracks[k].alignedRef.toStdString(), b = tracks[k].alignedRead.toStdString();
    size_t len = std::min(a.size(), b.size());
    int refIdx = 0;
    for (size_t p = 0; p < len; ++p) {
      char q = (char)std::toupper((unsigned char)b[p]);
      if (a[p] != '-') { if (refIdx < N) match[k][refIdx++] = q; continue; }
      const int at = std::min(refIdx, N);      // refIdx не убывает — вставки идут по возрастанию at
      if (ins[k].empty() || ins[k].back().at != at) ins[k].push_back({at, std::string()});
      ins[k].back().s.push_back(q);
    }
    for (const Insertion &x : ins[k]) maxGaps[x.at] = std::max(maxGaps[x.at], (int)x.s.size());
  }

  std::string masterRef(maxGaps[0], '-');
  for (int i = 0; i < N; ++i) { masterRef.push_back(ref[i]); masterRef.append(maxGaps[i + 1], '-'); }
  m.masterRef = fromStd(masterRef);

  for (size_t k = 0; k < K; ++k) {
    if (!tracks[k].valid) continue;
    std::string r;
    r.reserve(masterRef.size());
    size_t j = 0;
    auto putInsertion = [&](int at) {
      int used = 0;
      if (j < ins[k].size() && ins[k][j].at == at) { r += ins[k][j].s; used = (int)ins[k][j].s.size(); ++j; }
      r.append(maxGaps[at] - used, '-');
    };
    putInsertion(0);
    for (int i = 0; i < N; ++i) { r.push_back(match[k][i]); putInsertion(i + 1); }
    m.masterReads[k] = fromStd(r);
  }
  return m;
}

// ---------------------------------------------------------------------------
QString consensusFromMaster(const MasterAlignment &master, const std::vector<bool> &voter) {
  const std::string ref = master.masterRef.toStdString();
  const size_t L = ref.size();
  std::vector<std::array<int, 4>> cnt(L, std::array<int, 4>{{0, 0, 0, 0}});
  std::vector<int> gaps(L, 0);
  for (size_t k = 0; k < master.masterReads.size(); ++k) {
    if (k >= voter.size() || !voter[k] || master.masterReads[k].isEmpty()) continue;
    const std::string r = master.masterReads[k].toStdString();
    size_t first = r.find_first_not_of('-'), last = r.find_last_not_of('-');
    if (first == std::string::npos) continue;
    for (size_t c = first; c <= last && c < L; ++c) {
      switch (std::toupper((unsigned char)r[c])) {
      case 'A': cnt[c][0]++; break;
      case 'C': cnt[c][1]++; break;
      case 'G': cnt[c][2]++; break;
      case 'T': cnt[c][3]++; break;
      case '-': gaps[c]++; break;
      default: break; // N, IUPAC, ' ' — не голосуют
      }
    }
  }
  std::string out;
  for (size_t c = 0; c < L; ++c) {
    int best = 0, total = 0;
    for (int x = 0; x < 4; ++x) { best = std::max(best, cnt[c][x]); total += cnt[c][x]; }
    if (total == 0 || gaps[c] > total) continue;     // нет данных или большинство за гэп
    const char letters[4] = {'A', 'C', 'G', 'T'};
    char pick = 0;
    char refBase = (char)std::toupper((unsigned char)ref[c]);
    for (int x = 0; x < 4; ++x) if (cnt[c][x] == best && letters[x] == refBase) pick = refBase; // при ничьей — база референса
    if (!pick) for (int x = 0; x < 4; ++x) if (cnt[c][x] == best) { pick = letters[x]; break; }
    out.push_back(pick);
  }
  return fromStd(out);
}

// ---------------------------------------------------------------------------
namespace {

// Канонические k-меры рида (меньший из k-мера и его обратного комплемента) по возрастанию, без
// повторов; k-меры с N и кодами IUPAC пропускаются.
std::vector<quint32> canonicalKmers(const QString &read) {
  static_assert(kSeedKmer >= 1 && kSeedKmer <= 16, "a k-mer must fit in 32 bits");
  std::vector<quint32> out;
  if (read.length() < kSeedKmer) return out;
  out.reserve(static_cast<size_t>(read.length()));
  const quint32 mask = kSeedKmer == 16 ? 0xFFFFFFFFu : ((quint32(1) << (2 * kSeedKmer)) - 1u);
  quint32 fwd = 0, rev = 0;
  int run = 0;   // оснований ACGT подряд
  for (QChar ch : read) {
    int code = -1;
    switch (ch.toUpper().unicode()) {
    case 'A': code = 0; break;
    case 'C': code = 1; break;
    case 'G': code = 2; break;
    case 'T': code = 3; break;
    default: break;
    }
    if (code < 0) { run = 0; fwd = rev = 0; continue; }
    fwd = ((fwd << 2) | quint32(code)) & mask;
    rev = (rev >> 2) | (quint32(3 - code) << (2 * (kSeedKmer - 1)));
    if (++run >= kSeedKmer) out.push_back(std::min(fwd, rev));
  }
  std::sort(out.begin(), out.end());
  out.erase(std::unique(out.begin(), out.end()), out.end());
  return out;
}

// Есть ли у двух отсортированных наборов не меньше need общих элементов.
bool shareAtLeast(const std::vector<quint32> &a, const std::vector<quint32> &b, int need) {
  int found = 0;
  for (size_t i = 0, j = 0; i < a.size() && j < b.size();) {
    if (a[i] < b[j]) ++i;
    else if (b[j] < a[i]) ++j;
    else { if (++found >= need) return true; ++i; ++j; }
  }
  return false;
}

} // namespace

int chooseAutoSeed(const std::vector<QString> &reads) {
  const int n = static_cast<int>(reads.size());
  int longest = -1;
  double total = 0.0;
  for (int i = 0; i < n; ++i) {
    total += reads[i].length();
    if (!reads[i].isEmpty() && (longest < 0 || reads[i].length() > reads[longest].length())) longest = i;
  }
  if (longest < 0 || (n - 1) * total > kSeedMaxWork) return longest;
  std::vector<std::vector<quint32>> kmers(static_cast<size_t>(n));
  for (int i = 0; i < n; ++i) kmers[i] = canonicalKmers(reads[i]);
  std::vector<int> degree(static_cast<size_t>(n), 0);   // со сколькими ридами связан рид
  for (int i = 0; i < n; ++i)
    for (int j = i + 1; j < n; ++j)
      if (shareAtLeast(kmers[i], kmers[j], kSeedMinShared)) { ++degree[i]; ++degree[j]; }
  // Самый длинный из самых связанных; если самый длинный рид связан не хуже других — он и остаётся.
  int seed = longest;
  for (int i = 0; i < n; ++i) {
    if (reads[i].isEmpty()) continue;
    if (degree[i] > degree[seed] || (degree[i] == degree[seed] && reads[i].length() > reads[seed].length())) seed = i;
  }
  return seed;
}

namespace {

// Сколько символов строки raw (с удалёнными основаниями ' ') занимают первые bases оснований.
int rawPrefixFor(const QString &raw, int bases) {
  int p = 0;
  for (int seen = 0; p < raw.length() && seen < bases; ++p)
    if (raw[p] != QLatin1Char(' ') && raw[p] != QLatin1Char('-')) ++seen;
  return p;
}

// Выравнивание внешней программой (Bowtie 2, minimap2) к пользовательскому референсу. Риды с
// заданной ориентацией отправляются уже повёрнутыми и выравниваются только как есть; остальные — в
// той цепи, которую выбрала программа. Невыровненный рид размещается без гэпов с начала референса.
AlignJobOutput runExternalJob(const AlignJobInput &in, const std::vector<QString> &clean,
                              const std::atomic<bool> &cancel, const AlignProgressFn &progress) {
  AlignJobOutput out;
  const int n = (int)in.tracks.size();
  out.tracks.assign(n, AlignJobTrackOut());
  const bool bowtie = in.algo == AlignmentAlgorithm::Bowtie2;
  const QString name = algorithmName(in.algo);
  const QString ref = in.reference;
  if (ref.isEmpty()) {
    out.error = Text::tr("%1 aligns reads to a reference sequence: load one first (Load Reference).").arg(name);
    return out;
  }
  const Bowtie2::Tools tools{in.bowtie2Align, in.bowtie2Build};
  if (bowtie ? !tools.found() : in.minimap2.isEmpty()) {
    out.error = Text::tr("%1 was not found. Install it (Alignment → External Tools…) or choose another algorithm.").arg(name);
    return out;
  }
  if (!bowtie) {
    // minimap2: версия не ниже 2.19, у пресета может быть свой минимум (lr:hq — 2.27).
    const QString ver = Minimap2::version(in.minimap2);
    if (!Minimap2::versionAtLeast(ver, 2, Minimap2::kMinMinor)) {
      out.error = Text::tr("minimap2 %1 is too old: version 2.%2 or later is needed — update minimap2.")
                      .arg(ver.isEmpty() ? Text::tr("(unknown version)") : ver).arg(Minimap2::kMinMinor);
      return out;
    }
    for (const Minimap2::Preset &p : Minimap2::presets()) {
      if (p.id == in.minimap2Preset && !Minimap2::versionAtLeast(ver, 2, p.minMinor)) {
        out.error = Text::tr("The %1 preset needs minimap2 2.%2 or later (installed: %3).").arg(p.id).arg(p.minMinor).arg(ver);
        return out;
      }
    }
  }

  std::vector<ToolRead> autoReads, fixedReads;
  auto isFixed = [&](int i) { return !in.autoRC || in.tracks[i].fixedOrientation; };
  for (int i = 0; i < n; ++i) {
    if (clean[i].isEmpty()) continue;
    // Качество — по тем же символам, что вошли в clean (без удалённых оснований и гэпов).
    std::vector<int> q;
    const QString &raw = in.tracks[i].rawSeq;
    const std::vector<int> &qual = in.tracks[i].qual;
    if (!qual.empty())
      for (int c = 0; c < raw.length(); ++c)
        if (raw[c] != QLatin1Char(' ') && raw[c] != QLatin1Char('-')) q.push_back(c < (int)qual.size() ? qual[c] : 40);
    ToolRead r{QStringLiteral("r%1").arg(i), ToolIO::sanitizeSequence(clean[i]), std::move(q)};
    if (isFixed(i) && in.tracks[i].fixedRC) {
      r.seq = Ab1Parser::reverseComplement(r.seq);
      std::reverse(r.qual.begin(), r.qual.end());
    }
    (isFixed(i) ? fixedReads : autoReads).push_back(std::move(r));
  }

  std::map<QString, SamRecord> recs;
  QString err;
  auto stage = [&](const QString &s) { if (progress) progress(0, 0, s); };   // 0 из 0 — индикатор «занят»
  bool ran = false;
  if (bowtie) {
    Bowtie2::RunInput run;
    run.reference = ref;
    run.threads = resolveThreads(in.threads);
    run.autoReads = std::move(autoReads);
    run.fixedReads = std::move(fixedReads);
    ran = Bowtie2::run(tools, run, cancel, stage, recs, &err);
  } else {
    Minimap2::RunInput run;
    run.reference = ref;
    run.threads = resolveThreads(in.threads);
    run.preset = in.minimap2Preset;
    run.autoReads = std::move(autoReads);
    run.fixedReads = std::move(fixedReads);
    ran = Minimap2::run(in.minimap2, run, cancel, stage, recs, &err);
  }
  if (!ran) {
    if (cancel.load()) { out.cancelled = true; return out; }
    out.error = err.isEmpty() ? Text::tr("%1 failed.").arg(name) : err;
    return out;
  }

  int aligned = 0, notAligned = 0, clippedReads = 0;
  for (int i = 0; i < n; ++i) {
    if (clean[i].isEmpty()) continue;
    AlignJobTrackOut &o = out.tracks[i];
    o.valid = true;
    bool placed = false;
    int cutStart = 0, cutEnd = 0;   // основания длинного рида за краями референса, которые отрезаются
    auto it = recs.find(QStringLiteral("r%1").arg(i));
    if (it != recs.end() && !it->second.unmapped()) {
      const SamRecord &s = it->second;
      const bool rc = isFixed(i) ? in.tracks[i].fixedRC : s.reverse();
      // В паре строк — буквы самого рида (с кодами IUPAC), а не их замена на N для программы.
      const QString read = rc ? Ab1Parser::reverseComplement(clean[i]) : clean[i];
      if (Sam::toPairwise(ref, read, s.pos, s.cigar, o.alignedRef, o.alignedRead)) {
        o.isRC = rc;
        o.score = s.score;
        placed = true;
        if (read.length() > kLongReadLength) {
          // Свисающие концы длинного рида (нанопоровое прочтение плазмиды целиком, адаптеры) иначе
          // добавили бы тысячи колонок по краям.
          const int L = o.alignedRef.length();
          int lead = 0, trail = 0;
          while (lead < L && o.alignedRef[lead] == QLatin1Char('-')) ++lead;
          while (trail < L - lead && o.alignedRef[L - 1 - trail] == QLatin1Char('-')) ++trail;
          if (lead <= kMaxOverhang) lead = 0;
          if (trail <= kMaxOverhang) trail = 0;
          if (lead > 0 || trail > 0) {
            auto letters = [](const QString &s) {
              int k = 0;
              for (QChar c : s) if (c != QLatin1Char('-')) ++k;
              return k;
            };
            cutStart = letters(o.alignedRead.left(lead));
            cutEnd = letters(o.alignedRead.right(trail));
            o.alignedRef = o.alignedRef.mid(lead, L - lead - trail);
            o.alignedRead = o.alignedRead.mid(lead, L - lead - trail);
            o.clippedBases = cutStart + cutEnd;
            ++clippedReads;
          }
        }
        o.identity = AlignmentEngine::overlapIdentity(o.alignedRef, o.alignedRead);
      }
    }
    if (placed) {
      ++aligned;
    } else {
      ++notAligned;
      o.unaligned = true;
      o.identity = 0.0;
      o.score = 0;
      o.isRC = isFixed(i) && in.tracks[i].fixedRC;
      const QString read = o.isRC ? Ab1Parser::reverseComplement(clean[i]) : clean[i];
      const int len = std::max(ref.length(), read.length());
      o.alignedRef = ref + QString(len - ref.length(), QLatin1Char('-'));
      o.alignedRead = read + QString(len - read.length(), QLatin1Char('-'));
    }
    // Вернуть удалённые основания (' '), как и у встроенных алгоритмов. Отрезанные концы длинного
    // рида — без них; сколько символов рида (исходная ориентация) отрезать, узнаёт ContigWidget.
    QString orientedRaw = o.isRC ? Ab1Parser::reverseComplement(in.tracks[i].rawSeq) : in.tracks[i].rawSeq;
    if (cutStart > 0 || cutEnd > 0) {
      const int rawStart = rawPrefixFor(orientedRaw, cutStart);
      QString reversed = orientedRaw;
      std::reverse(reversed.begin(), reversed.end());
      const int rawEnd = rawPrefixFor(reversed, cutEnd);
      orientedRaw = orientedRaw.mid(rawStart, orientedRaw.length() - rawStart - rawEnd);
      o.trimLeft = o.isRC ? rawEnd : rawStart;
      o.trimRight = o.isRC ? rawStart : rawEnd;
    }
    reinsertDeletedBases(o.alignedRef, o.alignedRead, orientedRaw);
  }
  out.reference = ref;
  out.autoReference = false;
  const QString who = bowtie ? name : QString("%1 (%2)").arg(name, in.minimap2Preset);
  out.info = Text::tr("%1: %2 aligned, %3 not aligned").arg(who).arg(aligned).arg(notAligned);
  if (clippedReads > 0) out.info += Text::tr("; %n long read(s) clipped at the reference ends", nullptr, clippedReads);
  return out;
}

AlignJobOutput runAlignJobImpl(const AlignJobInput &in, const std::atomic<bool> &cancel, const AlignProgressFn &progress) {
  AlignJobOutput out;
  const int n = (int)in.tracks.size();
  out.tracks.assign(n, AlignJobTrackOut());

  std::vector<QString> clean(n);
  int nonEmpty = 0;
  for (int i = 0; i < n; ++i) { clean[i] = fromStd(cleanSeq(in.tracks[i].rawSeq)); if (!clean[i].isEmpty()) ++nonEmpty; }
  if (nonEmpty == 0) return out;
  if (isExternalAlgorithm(in.algo)) return runExternalJob(in, clean, cancel, progress);

  const bool autoRef = in.reference.isEmpty();
  const bool msaMode = (in.algo == AlignmentAlgorithm::InternalClustal);
  const int rounds = autoRef ? std::max(0, std::min(in.refineIterations, 10)) : 0;

  // Затравка автоматического референса — самый длинный из самых связанных ридов (chooseAutoSeed).
  // Её ориентация:
  // - задана у самого рида (ручной выбор или Auto RC выключен) — берётся как есть;
  // - иначе голосованием: если у других ридов ориентация задана, голосуют только они (своей
  //   ориентацией), чтобы ручной разворот рида не выбрасывал его из контига; иначе голосуют все.
  int seedIdx = -1;
  std::vector<int> voters;
  bool fixedVoters = false;
  if (autoRef) {
    seedIdx = chooseAutoSeed(clean);
    if (in.autoRC && !in.tracks[seedIdx].fixedOrientation) {
      for (int i = 0; i < n; ++i)
        if (i != seedIdx && !clean[i].isEmpty() && in.tracks[i].fixedOrientation) voters.push_back(i);
      fixedVoters = !voters.empty();
      if (!fixedVoters)
        for (int i = 0; i < n; ++i) if (i != seedIdx && !clean[i].isEmpty()) voters.push_back(i);
    }
  }

  std::atomic<int> done{0};
  int total = nonEmpty * (1 + rounds) + (int)voters.size() + (msaMode ? nonEmpty * (1 + rounds) : 0);
  auto tick = [&](const QString &stage) { int d = ++done; if (progress) progress(std::min(d, total), total, stage); };
  auto stageMsg = [&](const QString &s) { if (progress) progress(done.load(), total, s); };

  QString jobError;               // причина сбоя (не отмены) — заполняется ниже
  auto finishStopped = [&]() {
    if (cancel.load()) { out.cancelled = true; return out; }
    out.error = jobError.isEmpty() ? Text::tr("Alignment failed.") : jobError;
    return out;
  };

  qint64 maxReadLen = 0;
  for (int i = 0; i < n; ++i) maxReadLen = std::max<qint64>(maxReadLen, clean[i].length());

  // ---- референс
  QString ref = in.reference;
  if (autoRef) {
    QString seed = clean[seedIdx];
    if (!in.autoRC || in.tracks[seedIdx].fixedOrientation) {
      if (in.tracks[seedIdx].fixedRC) seed = Ab1Parser::reverseComplement(seed);
    } else if (!voters.empty()) {
      const QString seedStage = Text::tr("Choosing seed orientation");
      stageMsg(seedStage);
      const int T = threadsWithinBudget(in.algo, seed.length(), maxReadLen, in.threads, &jobError);
      if (T == 0) return finishStopped();
      std::atomic<int> fwdVotes{0}, revVotes{0};
      bool ok = parallelFor((int)voters.size(), T, cancel, [&](int v) {
        const int i = voters[v];
        const QString read = (fixedVoters && in.tracks[i].fixedRC) ? Ab1Parser::reverseComplement(clean[i]) : clean[i];
        AlignmentResult f = AlignmentEngine::alignSemiGlobal(seed, read, in.algo, AlignmentEngine::RcMode::ForceForward);
        AlignmentResult r = AlignmentEngine::alignSemiGlobal(seed, Ab1Parser::reverseComplement(read), in.algo, AlignmentEngine::RcMode::ForceForward);
        if (r.score > f.score) ++revVotes; else ++fwdVotes;
        tick(seedStage);
      }, &jobError);
      if (!ok || cancel.load()) return finishStopped();
      if (revVotes > fwdVotes) seed = Ab1Parser::reverseComplement(seed);
    }
    ref = seed;
  }
  if (ref.isEmpty()) return out;

  // ---- выравнивание всех ридов к референсу
  auto alignAll = [&](const QString &reference, const QString &stage) -> bool {
    // Память проверяется до запуска: иначе нехватка памяти обнаружилась бы посреди работы
    // (или система начала бы использовать подкачку).
    const int T = threadsWithinBudget(in.algo, reference.length(), maxReadLen, in.threads, &jobError);
    if (T == 0) return false;
    if (T < resolveThreads(in.threads) && T < nonEmpty)
      out.info = Text::tr("threads limited to %1 to fit the memory budget").arg(T);
    std::vector<QString> oriented(n);
    bool ok = parallelFor(n, T, cancel, [&](int i) {
      AlignJobTrackOut &o = out.tracks[i];
      o = AlignJobTrackOut();
      if (clean[i].isEmpty()) return;
      AlignmentEngine::RcMode mode = AlignmentEngine::RcMode::Auto;
      if (!in.autoRC || in.tracks[i].fixedOrientation)
        mode = in.tracks[i].fixedRC ? AlignmentEngine::RcMode::ForceReverse : AlignmentEngine::RcMode::ForceForward;
      AlignmentResult r = AlignmentEngine::alignSemiGlobal(reference, clean[i], in.algo, mode);
      o.valid = true; o.isRC = r.isReverseComplement; o.identity = r.identity; o.score = r.score;
      o.alignedRef = r.alignedRef; o.alignedRead = r.alignedRead;
      oriented[i] = r.isReverseComplement ? Ab1Parser::reverseComplement(clean[i]) : clean[i];
      tick(stage);
    }, &jobError);
    if (!ok || cancel.load()) return false;

    if (msaMode) {
      // Настоящее прогрессивное MSA: референс + все риды в найденной ориентации.
      std::vector<int> idx;
      std::vector<std::string> rows{reference.toStdString()};
      for (int i = 0; i < n; ++i) if (out.tracks[i].valid) { idx.push_back(i); rows.push_back(oriented[i].toStdString()); }
      stageMsg(Text::tr("Progressive multiple alignment"));
      auto cancelFn = [&]() { return cancel.load(); };
      std::vector<std::string> msa = Msa::progressiveAlign(rows, cancelFn);
      if (cancel.load()) return false;
      if (msa.empty()) { jobError = Text::tr("The progressive multiple alignment failed."); return false; }
      const std::string &r0 = msa[0];
      for (size_t k = 0; k < idx.size(); ++k) {
        const std::string &rk = msa[k + 1];
        std::string a, b;
        for (size_t c = 0; c < r0.size(); ++c) {
          if (r0[c] == '-' && rk[c] == '-') continue;
          a.push_back(r0[c]); b.push_back(rk[c]);
        }
        AlignJobTrackOut &o = out.tracks[idx[k]];
        o.alignedRef = fromStd(a); o.alignedRead = fromStd(b);
        o.identity = AlignmentEngine::overlapIdentity(o.alignedRef, o.alignedRead);
        tick(stage);
      }
    }

    // Вернуть удалённые основания (' '), чтобы не терять данные хроматограммы в середине рида.
    for (int i = 0; i < n; ++i) {
      if (!out.tracks[i].valid) continue;
      QString orientedRaw = out.tracks[i].isRC ? Ab1Parser::reverseComplement(in.tracks[i].rawSeq) : in.tracks[i].rawSeq;
      reinsertDeletedBases(out.tracks[i].alignedRef, out.tracks[i].alignedRead, orientedRaw);
    }
    return true;
  };

  if (!alignAll(ref, Text::tr("Aligning reads"))) return finishStopped();

  // ---- итеративное уточнение: консенсус становится новым референсом
  for (int round = 0; round < rounds; ++round) {
    MasterAlignment m = buildMaster(ref, out.tracks);
    std::vector<bool> consVoters(n, false);
    for (int i = 0; i < n; ++i) consVoters[i] = out.tracks[i].valid && out.tracks[i].identity >= in.minIdentity;
    QString cons = consensusFromMaster(m, consVoters);
    if (cons.isEmpty() || cons == ref) break;
    ref = cons;
    if (!alignAll(ref, Text::tr("Refining consensus (round %1)").arg(round + 1))) return finishStopped();
    out.refineRounds = round + 1;
  }

  out.reference = ref;
  out.autoReference = autoRef;
  return out;
}

} // namespace

AlignJobOutput runAlignJob(const AlignJobInput &in, const std::atomic<bool> &cancel, const AlignProgressFn &progress) {
  // Исключение не должно покинуть рабочий поток (QThread::run) — это завершило бы программу.
  try {
    return runAlignJobImpl(in, cancel, progress);
  } catch (const std::bad_alloc &) {
    AlignJobOutput out;
    out.error = QCoreApplication::translate("AlignJob", kOutOfMemory);
    return out;
  } catch (const std::exception &e) {
    AlignJobOutput out;
    out.error = Text::tr("Alignment failed: %1").arg(QString::fromLocal8Bit(e.what()));
    return out;
  }
}

ContigSplit splitIntoContigs(const AlignJobInput &input, const std::atomic<bool> &cancel, const AlignProgressFn &progress) {
  ContigSplit res;
  AlignJobInput sub = input;
  sub.reference.clear();
  sub.refineIterations = std::max(sub.refineIterations, kSplitRefineRounds);
  if (isExternalAlgorithm(sub.algo)) sub.algo = AlignmentAlgorithm::OverlapCAP3;

  std::vector<int> remaining;
  for (int i = 0; i < static_cast<int>(input.tracks.size()); ++i) {
    if (cleanSeq(input.tracks[i].rawSeq).empty()) res.unassembled.push_back(i);
    else remaining.push_back(i);
  }
  while (remaining.size() >= 2) {
    if (cancel.load()) { res.cancelled = true; return res; }
    sub.tracks.clear();
    for (int i : remaining) sub.tracks.push_back(input.tracks[i]);
    const int contigNo = static_cast<int>(res.contigs.size()) + 1;
    AlignProgressFn stepProgress;
    if (progress)
      stepProgress = [&](int done, int total, const QString &stage) {
        progress(done, total, Text::tr("Contig %1, %n read(s) left: %2", nullptr, static_cast<int>(remaining.size()))
                                  .arg(contigNo).arg(stage));
      };
    const AlignJobOutput out = runAlignJob(sub, cancel, stepProgress);
    if (out.cancelled) { res.cancelled = true; return res; }
    if (!out.error.isEmpty()) { res.error = out.error; return res; }

    std::vector<int> group, rest;
    int best = -1;                 // рид с наибольшей идентичностью (затравка) — на случай одиночки
    double bestIdentity = -1.0;
    for (size_t k = 0; k < remaining.size(); ++k) {
      const AlignJobTrackOut &o = out.tracks[k];
      const bool ok = o.valid && !o.unaligned && o.identity >= input.minIdentity;
      (ok ? group : rest).push_back(remaining[k]);
      if (o.valid && o.identity > bestIdentity) { bestIdentity = o.identity; best = static_cast<int>(k); }
    }
    if (group.size() >= 2) {
      res.contigs.push_back(std::move(group));
      remaining = std::move(rest);
    } else {
      // Ни один рид не собрался с затравкой: она остаётся одна, остальные собираются без неё.
      const int lone = remaining[static_cast<size_t>(best < 0 ? 0 : best)];
      res.unassembled.push_back(lone);
      remaining.erase(std::find(remaining.begin(), remaining.end(), lone));
    }
  }
  res.unassembled.insert(res.unassembled.end(), remaining.begin(), remaining.end());
  std::sort(res.unassembled.begin(), res.unassembled.end());
  return res;
}

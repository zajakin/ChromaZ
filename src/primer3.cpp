#include "primer3.h"
#include "apppaths.h"
#include "samalign.h"
#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFileInfo>
#include <QProcess>
#include <QRegularExpression>
#include <QStandardPaths>
#include <algorithm>

namespace {
// Сообщения для окна (контекст перевода Primer3); в пакетном режиме переводчика нет — по-английски.
struct Text {
  Q_DECLARE_TR_FUNCTIONS(Primer3)
};
} // namespace

namespace Primer3 {
namespace {

QString exeName() {
#ifdef Q_OS_WIN
  return QStringLiteral("primer3_core.exe");
#else
  return QStringLiteral("primer3_core");
#endif
}

QString withSlash(const QString &dir) {
  QString d = QDir::cleanPath(QFileInfo(dir).absoluteFilePath());
  if (!d.endsWith(QLatin1Char('/'))) d += QLatin1Char('/');
  return d;
}

// Шаблон для Primer3: A/C/G/T как есть, всё остальное — N (длина не меняется).
QString sanitizeTemplate(const QString &s) {
  QString o;
  o.reserve(s.size());
  for (QChar c : s) {
    const QChar u = c.toUpper();
    o += (u == QLatin1Char('A') || u == QLatin1Char('C') || u == QLatin1Char('G') || u == QLatin1Char('T')) ? u : QLatin1Char('N');
  }
  return o;
}

QString num(double v) { return QString::number(v, 'f', 2); }

bool validTagName(const QString &k) {
  if (k.isEmpty()) return false;
  for (QChar c : k) {
    const ushort u = c.unicode();
    if (!((u >= 'A' && u <= 'Z') || (u >= '0' && u <= '9') || u == '_')) return false;
  }
  return true;
}

void addConditions(Tags &t, const Conditions &c) {
  t.emplace_back(QStringLiteral("PRIMER_SALT_MONOVALENT"), num(std::max(0.0, c.naMM)));
  t.emplace_back(QStringLiteral("PRIMER_SALT_DIVALENT"), num(std::max(0.0, c.mgMM)));
  t.emplace_back(QStringLiteral("PRIMER_DNA_CONC"), num(std::max(0.01, c.primerNM)));
}

void addCommon(Tags &t, const Common &c) {
  QString id = c.name.simplified();
  t.emplace_back(QStringLiteral("SEQUENCE_ID"), id.isEmpty() ? QStringLiteral("template") : id);
  t.emplace_back(QStringLiteral("SEQUENCE_TEMPLATE"), sanitizeTemplate(c.templ));
  if (!c.quality.empty() && c.quality.size() == static_cast<size_t>(c.templ.size())) {
    QString q;
    q.reserve(c.quality.size() * 3);
    for (size_t i = 0; i < c.quality.size(); ++i) {
      if (i) q += QLatin1Char(' ');
      q += QString::number(std::clamp(c.quality[i], 0, 100));
    }
    t.emplace_back(QStringLiteral("SEQUENCE_QUALITY"), q);
    t.emplace_back(QStringLiteral("PRIMER_MIN_QUALITY"), QStringLiteral("20"));
    t.emplace_back(QStringLiteral("PRIMER_MIN_END_QUALITY"), QStringLiteral("20"));
  }
  const int smax = std::clamp(c.sizeMax, 1, kMaxPrimerLength), smin = std::clamp(c.sizeMin, 1, smax);
  t.emplace_back(QStringLiteral("PRIMER_MIN_SIZE"), QString::number(smin));
  t.emplace_back(QStringLiteral("PRIMER_OPT_SIZE"), QString::number(std::clamp(c.sizeOpt, smin, smax)));
  t.emplace_back(QStringLiteral("PRIMER_MAX_SIZE"), QString::number(smax));
  const double tmax = c.tmMax, tmin = std::min(c.tmMin, tmax);
  t.emplace_back(QStringLiteral("PRIMER_MIN_TM"), num(tmin));
  t.emplace_back(QStringLiteral("PRIMER_OPT_TM"), num(std::clamp(c.tmOpt, tmin, tmax)));
  t.emplace_back(QStringLiteral("PRIMER_MAX_TM"), num(tmax));
  addConditions(t, c.cond);
}

double toD(const QString &s) { return s.trimmed().toDouble(); }

constexpr int kMaxIndex = 1000;   // защита от испорченного вывода

struct PairInfo {
  bool set = false;
  int productSize = 0;
  double complAny = 0, complEnd = 0, productTm = 0, penalty = 0;
};

void finishRecord(Record &r, const std::vector<PairInfo> &info) {
  if (!r.hasTemplate) {
    for (Oligo &o : r.lefts) o.start = -1;
    for (Oligo &o : r.rights) o.start = -1;
  }
  for (size_t i = 0; i < info.size(); ++i) {
    if (!info[i].set || i >= r.lefts.size() || i >= r.rights.size()) continue;
    Pair p;
    p.left = r.lefts[i];
    p.right = r.rights[i];
    p.productSize = info[i].productSize;
    p.complAny = info[i].complAny;
    p.complEnd = info[i].complEnd;
    p.productTm = info[i].productTm;
    p.penalty = info[i].penalty;
    r.pairs.push_back(p);
  }
}

} // namespace

QStringList searchDirs(const QString &preferredDir) {
  QStringList dirs;
  if (!preferredDir.isEmpty()) dirs << preferredDir;
  const QString env = qEnvironmentVariable("CHROMAZ_PRIMER3_DIR");
  if (!env.isEmpty()) dirs << env;
  const QString data = AppPaths::dataDir();   // сюда кладёт программу кнопка «Download…» (Windows)
  if (!data.isEmpty()) dirs << QDir(data).filePath(QStringLiteral("primer3"));
  if (QCoreApplication::instance()) {
    const QString appDir = QCoreApplication::applicationDirPath();
    dirs << QDir(appDir).filePath(QStringLiteral("primer3")) << appDir;
  }
#ifdef Q_OS_MACOS
  dirs << QStringLiteral("/opt/homebrew/bin") << QStringLiteral("/usr/local/bin");
#endif
  return dirs;
}

bool isConfigDir(const QString &dir) {
  return !dir.isEmpty() && QFileInfo(QDir(dir).filePath(QStringLiteral("stack.ds"))).isFile();
}

QString findConfigDir(const QString &program) {
  QStringList cands;
  if (!program.isEmpty()) {
    const QFileInfo fi(program);
    const QDir pd = fi.absoluteDir();
    cands << pd.filePath(QStringLiteral("primer3_config")) << pd.filePath(QStringLiteral("../share/primer3/primer3_config"));
    // Ссылка (Homebrew: bin/primer3_core → Cellar/…/bin/primer3_core): рядом с настоящим файлом.
    const QString canon = fi.canonicalFilePath();
    if (!canon.isEmpty() && canon != fi.absoluteFilePath()) {
      const QDir cd = QFileInfo(canon).absoluteDir();
      cands << cd.filePath(QStringLiteral("primer3_config")) << cd.filePath(QStringLiteral("../share/primer3/primer3_config"));
    }
  }
#ifndef Q_OS_WIN
  cands << QStringLiteral("/etc/primer3_config") << QStringLiteral("/opt/primer3_config")
        << QStringLiteral("/usr/share/primer3/primer3_config") << QStringLiteral("/usr/local/share/primer3/primer3_config")
        << QStringLiteral("/opt/homebrew/share/primer3/primer3_config");
#endif
  for (const QString &c : cands)
    if (isConfigDir(c)) return withSlash(c);
  return QString();
}

Tool locate(const QString &preferredDir) {
  QStringList programs;
  for (const QString &dir : searchDirs(preferredDir)) {
    const QFileInfo fi(QDir(dir).filePath(exeName()));
    if (fi.isFile() && fi.isExecutable()) programs << fi.absoluteFilePath();
  }
  const QString inPath = QStandardPaths::findExecutable(QStringLiteral("primer3_core"));
  if (!inPath.isEmpty()) programs << inPath;
  for (const QString &p : programs) {
    const QString cfg = findConfigDir(p);
    if (!cfg.isEmpty()) return Tool{p, cfg};
  }
  return Tool{};
}

QString parseVersion(const QString &aboutLine) {
  static const QRegularExpression re(QStringLiteral("release\\s+(\\d+(?:\\.\\d+)+)"));
  const QRegularExpressionMatch m = re.match(aboutLine);
  return m.hasMatch() ? m.captured(1) : QString();
}

QString version(const QString &program) {
  if (program.isEmpty()) return QString();
  QProcess p;
  p.start(program, {QStringLiteral("--about")});
  if (!p.waitForStarted(10000) || !p.waitForFinished(10000)) { p.kill(); p.waitForFinished(2000); return QString(); }
  return parseVersion(QString::fromLocal8Bit(p.readAllStandardOutput()).section(QLatin1Char('\n'), 0, 0));
}

QByteArray input(const std::vector<Tags> &records, const QString &configPath) {
  QByteArray out;
  for (const Tags &rec : records) {
    bool hasPath = false, hasBase = false, hasExplain = false;
    for (const auto &[key, value] : rec) {
      if (!validTagName(key) || value.contains(QLatin1Char('\n')) || value.contains(QLatin1Char('\r'))) continue;
      if (key == QLatin1String("PRIMER_THERMODYNAMIC_PARAMETERS_PATH")) hasPath = true;
      else if (key == QLatin1String("PRIMER_FIRST_BASE_INDEX")) hasBase = true;
      else if (key == QLatin1String("PRIMER_EXPLAIN_FLAG")) hasExplain = true;
      out += key.toLatin1() + '=' + value.toUtf8() + '\n';
    }
    if (!hasPath && !configPath.isEmpty()) out += "PRIMER_THERMODYNAMIC_PARAMETERS_PATH=" + configPath.toUtf8() + '\n';
    if (!hasBase) out += "PRIMER_FIRST_BASE_INDEX=0\n";
    if (!hasExplain) out += "PRIMER_EXPLAIN_FLAG=1\n";
    out += "=\n";
  }
  return out;
}

std::vector<Record> parseOutput(const QByteArray &output) {
  static const QRegularExpression re(QStringLiteral("^PRIMER_(LEFT|RIGHT|PAIR)_(\\d+)(?:_([A-Z_]+))?$"));
  std::vector<Record> recs;
  Record cur;
  std::vector<PairInfo> info;
  bool any = false;
  auto oligo = [](std::vector<Oligo> &v, int i, bool reverse) -> Oligo & {
    if (static_cast<int>(v.size()) <= i) v.resize(static_cast<size_t>(i) + 1);
    v[static_cast<size_t>(i)].reverse = reverse;
    return v[static_cast<size_t>(i)];
  };
  for (QByteArray line : output.split('\n')) {
    if (line.endsWith('\r')) line.chop(1);
    if (line == "=") {
      finishRecord(cur, info);
      recs.push_back(cur);
      cur = Record();
      info.clear();
      any = false;
      continue;
    }
    const int eq = line.indexOf('=');
    if (eq <= 0) continue;
    const QString key = QString::fromLatin1(line.left(eq));
    const QString val = QString::fromUtf8(line.mid(eq + 1));
    any = true;
    if (key == QLatin1String("SEQUENCE_ID")) cur.id = val;
    else if (key == QLatin1String("SEQUENCE_TEMPLATE")) cur.hasTemplate = !val.isEmpty();
    else if (key == QLatin1String("PRIMER_ERROR")) cur.error = val.trimmed();
    else if (key == QLatin1String("PRIMER_WARNING")) {
      for (const QString &w : val.split(QLatin1Char(';')))
        if (!w.trimmed().isEmpty()) cur.warnings << w.trimmed();
    } else if (key == QLatin1String("PRIMER_LEFT_EXPLAIN")) cur.explain << QStringLiteral("Left: ") + val;
    else if (key == QLatin1String("PRIMER_RIGHT_EXPLAIN")) cur.explain << QStringLiteral("Right: ") + val;
    else if (key == QLatin1String("PRIMER_PAIR_EXPLAIN")) cur.explain << QStringLiteral("Pair: ") + val;
    else {
      const QRegularExpressionMatch m = re.match(key);
      if (!m.hasMatch()) continue;
      const QString kind = m.captured(1), field = m.captured(3);
      bool ok = false;
      const int i = m.captured(2).toInt(&ok);
      if (!ok || i < 0 || i >= kMaxIndex) continue;
      if (kind == QLatin1String("PAIR")) {
        if (static_cast<int>(info.size()) <= i) info.resize(static_cast<size_t>(i) + 1);
        PairInfo &p = info[static_cast<size_t>(i)];
        p.set = true;
        if (field == QLatin1String("PENALTY")) p.penalty = toD(val);
        else if (field == QLatin1String("COMPL_ANY_TH")) p.complAny = toD(val);
        else if (field == QLatin1String("COMPL_END_TH")) p.complEnd = toD(val);
        else if (field == QLatin1String("PRODUCT_SIZE")) p.productSize = val.trimmed().toInt();
        else if (field == QLatin1String("PRODUCT_TM")) p.productTm = toD(val);
        continue;
      }
      const bool right = kind == QLatin1String("RIGHT");
      Oligo &o = oligo(right ? cur.rights : cur.lefts, i, right);
      if (field.isEmpty()) {             // «начало,длина»; у правого — «конец,длина»
        const QStringList p = val.split(QLatin1Char(','));
        if (p.size() != 2) continue;
        const int a = p[0].trimmed().toInt(), len = p[1].trimmed().toInt();
        o.length = std::max(0, len);
        o.start = right ? a - len + 1 : a;
      } else if (field == QLatin1String("SEQUENCE")) o.seq = val.trimmed().toUpper();
      else if (field == QLatin1String("TM")) o.tm = toD(val);
      else if (field == QLatin1String("GC_PERCENT")) o.gc = toD(val);
      else if (field == QLatin1String("SELF_ANY_TH")) o.selfAny = toD(val);
      else if (field == QLatin1String("SELF_END_TH")) o.selfEnd = toD(val);
      else if (field == QLatin1String("HAIRPIN_TH")) o.hairpin = toD(val);
      else if (field == QLatin1String("END_STABILITY")) o.endStability = toD(val);
      else if (field == QLatin1String("PENALTY")) o.penalty = toD(val);
      else if (field == QLatin1String("PROBLEMS")) {
        QString pr = val.trimmed();
        while (pr.endsWith(QLatin1Char(';'))) pr.chop(1);
        o.problems = pr.trimmed();
      }
    }
  }
  if (any) {                             // запись без завершающей «=» (оборванный вывод)
    finishRecord(cur, info);
    recs.push_back(cur);
  }
  return recs;
}

bool run(const Tool &tool, const std::vector<Tags> &records, const std::atomic<bool> &cancel,
         std::vector<Record> *out, QString *error, int timeoutMs) {
  if (error) error->clear();
  if (out) out->clear();
  auto fail = [error](const QString &why) { if (error) *error = why; return false; };
  if (!tool.found()) return fail(Text::tr("Primer3 (primer3_core and its primer3_config folder) was not found."));
  if (records.empty()) return true;
  // Каталог параметров — относительным путём от рабочего каталога (ASCII не зависит от кодировки
  // путей в Windows); имя не ASCII — полным путём.
  QDir cfg(tool.configDir);
  const QString cfgName = cfg.dirName();
  bool ascii = !cfgName.isEmpty();
  for (QChar c : cfgName) if (c.unicode() < 32 || c.unicode() > 126) ascii = false;
  QDir parent = cfg;
  const bool hasParent = parent.cdUp();
  const QString cfgPath = ascii && hasParent ? cfgName + QLatin1Char('/') : QDir::toNativeSeparators(tool.configDir);

  QProcess p;
  if (ascii && hasParent) p.setWorkingDirectory(parent.absolutePath());
  p.start(tool.program, {QStringLiteral("--strict_tags")});
  if (!p.waitForStarted(30000))
    return fail(Text::tr("Primer3 could not be started (%1): %2").arg(QDir::toNativeSeparators(tool.program), p.errorString()));
  QElapsedTimer timer;
  timer.start();
  auto timedOut = [&]() { return timeoutMs > 0 && timer.elapsed() > timeoutMs; };
  QByteArray stdoutData;
  p.write(input(records, cfgPath));
  // Ввод большой (шаблон и качество): дописывать, читая вывод, чтобы обе трубы не переполнились.
  while (p.bytesToWrite() > 0 && p.state() == QProcess::Running && !cancel.load() && !timedOut()) {
    p.waitForBytesWritten(100);
    stdoutData += p.readAllStandardOutput();
  }
  p.closeWriteChannel();
  while (p.state() != QProcess::NotRunning) {
    if (cancel.load()) { p.kill(); p.waitForFinished(5000); return false; }
    if (timedOut()) {
      p.kill();
      p.waitForFinished(5000);
      return fail(Text::tr("Primer3 did not finish within %1 s.").arg(timeoutMs / 1000));
    }
    p.waitForFinished(100);
    stdoutData += p.readAllStandardOutput();
  }
  stdoutData += p.readAllStandardOutput();
  if (cancel.load()) return false;

  std::vector<Record> recs = parseOutput(stdoutData);
  const bool recordError = std::any_of(recs.begin(), recs.end(), [](const Record &r) { return !r.error.isEmpty(); });
  const QString details = ToolIO::stderrSummary(p.readAllStandardError());
  const QString tail = details.isEmpty() ? QStringLiteral(".") : QStringLiteral(":\n") + details;
  if (p.exitStatus() != QProcess::NormalExit) return fail(Text::tr("Primer3 stopped unexpectedly") + tail);
  if (!recordError) {
    if (p.exitCode() != 0) return fail(Text::tr("Primer3 failed (exit code %1)").arg(p.exitCode()) + tail);
    if (recs.size() != records.size())
      return fail(Text::tr("Primer3 returned %1 of %2 results").arg(recs.size()).arg(records.size()) + tail);
  }
  if (out) *out = std::move(recs);
  return true;
}

Tags pcrTags(const Common &c, int targetStart, int targetLength, int productMin, int productMax, int numReturn) {
  const int L = static_cast<int>(c.templ.size());
  targetStart = std::clamp(targetStart, 0, std::max(0, L - 1));
  targetLength = std::clamp(targetLength, 1, std::max(1, L - targetStart));
  if (productMin <= 0) productMin = targetLength + 40;
  if (productMax <= 0) productMax = targetLength + 400;
  if (productMax < productMin) std::swap(productMin, productMax);
  Tags t;
  t.emplace_back(QStringLiteral("PRIMER_TASK"), QStringLiteral("generic"));
  addCommon(t, c);
  t.emplace_back(QStringLiteral("PRIMER_PICK_LEFT_PRIMER"), QStringLiteral("1"));
  t.emplace_back(QStringLiteral("PRIMER_PICK_RIGHT_PRIMER"), QStringLiteral("1"));
  t.emplace_back(QStringLiteral("PRIMER_PICK_INTERNAL_OLIGO"), QStringLiteral("0"));
  t.emplace_back(QStringLiteral("SEQUENCE_TARGET"), QString("%1,%2").arg(targetStart).arg(targetLength));
  t.emplace_back(QStringLiteral("PRIMER_PRODUCT_SIZE_RANGE"), QString("%1-%2").arg(productMin).arg(productMax));
  t.emplace_back(QStringLiteral("PRIMER_NUM_RETURN"), QString::number(std::clamp(numReturn, 1, 50)));
  // Продукт не длиннее productMax: праймеры дальше от цели бесполезны (и длинный шаблон не перебирается).
  const int from = std::max(0, targetStart + targetLength - productMax), to = std::min(L, targetStart + productMax);
  t.emplace_back(QStringLiteral("SEQUENCE_INCLUDED_REGION"), QString("%1,%2").arg(from).arg(to - from));
  return t;
}

Tags sequencingTags(const Common &c, const std::vector<std::pair<int, int>> &targets, int readLength,
                    int lead, int interval, int accuracy) {
  const int L = static_cast<int>(c.templ.size());
  QStringList tg;
  for (auto [s, len] : targets) {
    s = std::clamp(s, 0, std::max(0, L - 1));
    len = std::clamp(len, 1, std::max(1, L - s));
    tg << QString("%1,%2").arg(s).arg(len);
  }
  readLength = std::max(50, readLength);
  Tags t;
  t.emplace_back(QStringLiteral("PRIMER_TASK"), QStringLiteral("pick_sequencing_primers"));
  addCommon(t, c);
  t.emplace_back(QStringLiteral("PRIMER_PICK_LEFT_PRIMER"), QStringLiteral("1"));
  t.emplace_back(QStringLiteral("PRIMER_PICK_RIGHT_PRIMER"), QStringLiteral("1"));
  t.emplace_back(QStringLiteral("PRIMER_PICK_INTERNAL_OLIGO"), QStringLiteral("0"));
  t.emplace_back(QStringLiteral("SEQUENCE_TARGET"), tg.join(QLatin1Char(' ')));
  t.emplace_back(QStringLiteral("PRIMER_SEQUENCING_LEAD"), QString::number(std::max(0, lead)));
  t.emplace_back(QStringLiteral("PRIMER_SEQUENCING_SPACING"), QString::number(readLength));
  // Встречные праймеры — не дальше половины длины прочтения (при 500 — 250, как по умолчанию в Primer3).
  t.emplace_back(QStringLiteral("PRIMER_SEQUENCING_INTERVAL"), QString::number(std::clamp(interval, 1, readLength / 2)));
  t.emplace_back(QStringLiteral("PRIMER_SEQUENCING_ACCURACY"), QString::number(std::max(1, accuracy)));
  return t;
}

QString checkProblem(const QString &primer) {
  if (primer.isEmpty()) return Text::tr("the primer has no sequence");
  if (primer.size() > kMaxPrimerLength) return Text::tr("Primer3 checks primers of up to %1 nt").arg(kMaxPrimerLength);
  for (QChar c : primer) {
    const QChar u = c.toUpper();
    if (u != QLatin1Char('A') && u != QLatin1Char('C') && u != QLatin1Char('G') && u != QLatin1Char('T') && u != QLatin1Char('N'))
      return Text::tr("Primer3 checks only primers of A, C, G, T and N (no other IUPAC codes)");
  }
  return QString();
}

std::vector<std::pair<int, int>> weakRegions(const std::vector<int> &depth, const std::vector<float> &meanQ,
                                             int minDepth, double minQ, int mergeGap) {
  std::vector<std::pair<int, int>> out;   // (начало, конец) — полуинтервалы, затем в (начало, длина)
  const int n = static_cast<int>(depth.size());
  int start = -1;
  for (int i = 0; i <= n; ++i) {
    bool weak = false;
    if (i < n) {
      const float q = i < static_cast<int>(meanQ.size()) ? meanQ[static_cast<size_t>(i)] : -1.0f;
      weak = depth[static_cast<size_t>(i)] < minDepth || (q >= 0.0f && q < minQ);
    }
    if (weak && start < 0) start = i;
    if (!weak && start >= 0) {
      if (!out.empty() && start - out.back().second < mergeGap) out.back().second = i;
      else out.emplace_back(start, i);
      start = -1;
    }
  }
  for (auto &r : out) r.second -= r.first;
  return out;
}

Tags checkTags(const QString &name, const QString &primer, const Conditions &cond) {
  const QString p = primer.toUpper();
  const int len = static_cast<int>(p.size());
  Tags t;
  t.emplace_back(QStringLiteral("SEQUENCE_ID"), name.simplified().isEmpty() ? QStringLiteral("primer") : name.simplified());
  t.emplace_back(QStringLiteral("PRIMER_TASK"), QStringLiteral("check_primers"));
  t.emplace_back(QStringLiteral("SEQUENCE_PRIMER"), p);
  t.emplace_back(QStringLiteral("PRIMER_PICK_ANYWAY"), QStringLiteral("1"));
  // Пределы длины — с длиной праймера: о ней Primer3 не предупреждает.
  const int smin = std::min(18, std::max(1, len)), smax = std::clamp(std::max(25, len), 1, kMaxPrimerLength);
  t.emplace_back(QStringLiteral("PRIMER_MIN_SIZE"), QString::number(smin));
  t.emplace_back(QStringLiteral("PRIMER_OPT_SIZE"), QString::number(std::clamp(20, smin, smax)));
  t.emplace_back(QStringLiteral("PRIMER_MAX_SIZE"), QString::number(smax));
  addConditions(t, cond);
  return t;
}

} // namespace Primer3

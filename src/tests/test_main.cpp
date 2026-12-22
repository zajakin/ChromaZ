#include <QtTest/QtTest>
#include <QJsonArray>
#include <QJsonObject>
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <map>
#include <random>
#include <set>
#include "../ab1parser.h"
#include "../alignmentengine.h"
#include "../alignjob.h"
#include "../apppaths.h"
#include "../bowtie2.h"
#include "../externaltools.h"
#include "../cli.h"
#include "../consensus.h"
#include "../heteroplasmy.h"
#include "../msa.h"
#include "../tmcalc.h"
#include "../gelmath.h"
#include "../minimap2.h"
#include "../projectio.h"
#include "../readselect.h"
#include "../samalign.h"
#include "../geneticcode.h"
#include "../proteinprops.h"
#include "../restriction.h"
#include "../seqcoords.h"
#include "../trimming.h"
#include "../seqfeature.h"
#include "../variants.h"
#include "../primers.h"
#include "../orfs.h"
#include "../phylotree.h"
#include "../seqsearch.h"
#include "../seqexport.h"
#include "../primer3.h"
#include "../labcalc.h"
#include "../i18n.h"

namespace {

void put32(QByteArray &b, quint32 v) { b.append(char(v >> 24)); b.append(char(v >> 16)); b.append(char(v >> 8)); b.append(char(v)); }
void put16(QByteArray &b, quint32 v) { b.append(char(v >> 8)); b.append(char(v)); }

// Синтетический SCF (v2: чередующиеся сэмплы и 12-байтовые базы; v3: планарные дельта-сэмплы и раздельные массивы).
struct ScfSample {
  QString bases = "ACGT";
  std::vector<int> peaks = {5, 15, 25, 35};
  std::vector<int> prob = {20, 30, 40, 50};          // вероятность вызванной базы
  std::vector<int> trace[4];                         // A, C, G, T
  ScfSample() {
    for (int ch = 0; ch < 4; ++ch)
      for (int i = 0; i < 40; ++i) trace[ch].push_back((i * 7 + ch * 13) % 200 + ch);
  }
};

// sampleSizeField — значение поля sample_size в заголовке (0 — как в старых файлах SCF 2.0,
// где поле не заполнено и отсчёты однобайтовые).
QByteArray buildScf(bool v3, const ScfSample &s, int sampleSizeField = 2) {
  const int S = 40, B = s.bases.length();
  const int bytesPerSample = (sampleSizeField == 2) ? 2 : 1;
  const quint32 samplesOff = 128, samplesBytes = S * 4 * bytesPerSample;
  const quint32 basesOff = samplesOff + samplesBytes;
  const quint32 basesBytes = B * 12;   // v2 и v3 занимают одинаковый объём
  QByteArray b;
  put32(b, 0x2e736366); put32(b, S); put32(b, samplesOff); put32(b, B);
  put32(b, 0); put32(b, 0); put32(b, basesOff);
  put32(b, 0); put32(b, basesOff + basesBytes);
  b.append(v3 ? "3.00" : "2.00");
  put32(b, sampleSizeField);         // sample_size
  while (b.size() < 128) b.append(char(0));

  if (v3) {
    for (int ch = 0; ch < 4; ++ch) {
      std::vector<int> d(S);
      int prev = 0;
      for (int i = 0; i < S; ++i) { d[i] = (s.trace[ch][i] - prev) & 0xFFFF; prev = s.trace[ch][i]; }
      int prev2 = 0;
      for (int i = 0; i < S; ++i) { int v = (d[i] - prev2) & 0xFFFF; prev2 = d[i]; put16(b, v); }
    }
    for (int p : s.peaks) put32(b, p);
    for (int ch = 0; ch < 4; ++ch)
      for (int i = 0; i < B; ++i) b.append(char("ACGT"[ch] == s.bases[i].toLatin1() ? s.prob[i] : 3));
    for (int i = 0; i < B; ++i) b.append(s.bases[i].toLatin1());
    for (int i = 0; i < 3 * B; ++i) b.append(char(0));
  } else {
    for (int i = 0; i < S; ++i)
      for (int ch = 0; ch < 4; ++ch) {
        if (bytesPerSample == 2) put16(b, s.trace[ch][i]);
        else b.append(char(s.trace[ch][i]));
      }
    for (int i = 0; i < B; ++i) {
      put32(b, s.peaks[i]);
      for (int ch = 0; ch < 4; ++ch) b.append(char("ACGT"[ch] == s.bases[i].toLatin1() ? s.prob[i] : 3));
      b.append(s.bases[i].toLatin1());
      b.append(3, char(0));
    }
  }
  return b;
}

QString writeTemp(QTemporaryDir &dir, const QString &name, const QByteArray &data) {
  QString path = dir.filePath(name);
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly)) return QString();
  f.write(data);
  return path;
}

QString randomDna(unsigned seed, int n) {
  QString s;
  unsigned x = seed;
  for (int i = 0; i < n; ++i) { x = x * 1103515245u + 12345u; s += QLatin1Char("ACGT"[(x >> 16) & 3]); }
  return s;
}

// Временный каталог процесса (QDir::tempPath() и запускаемые программы) на время теста; старое
// значение возвращается в деструкторе. Windows: TMP и TEMP через _wputenv_s (путь в Unicode — qputenv
// передал бы его в кодировке ANSI), иначе TMPDIR.
class TempDirOverride {
public:
  explicit TempDirOverride(const QString &dir) {
    for (const char *name : names()) {
      old.push_back({qEnvironmentVariableIsSet(name), qEnvironmentVariable(name)});
      set(name, QDir::toNativeSeparators(dir));
    }
  }
  ~TempDirOverride() {
    for (size_t i = 0; i < names().size(); ++i) {
      if (old[i].first) set(names()[i], old[i].second);
      else unset(names()[i]);
    }
  }
  TempDirOverride(const TempDirOverride &) = delete;
  TempDirOverride &operator=(const TempDirOverride &) = delete;

private:
  static std::vector<const char *> names() {
#ifdef Q_OS_WIN
    return {"TMP", "TEMP"};
#else
    return {"TMPDIR"};
#endif
  }
  static void set(const char *name, const QString &value) {
#ifdef Q_OS_WIN
    _wputenv_s(QString::fromLatin1(name).toStdWString().c_str(), value.toStdWString().c_str());
#else
    qputenv(name, value.toUtf8());
#endif
  }
  static void unset(const char *name) {
#ifdef Q_OS_WIN
    _wputenv_s(QString::fromLatin1(name).toStdWString().c_str(), L"");   // пустое значение удаляет переменную
#else
    qunsetenv(name);
#endif
  }
  std::vector<std::pair<bool, QString>> old;
};

std::vector<int> &phChannel(Ab1Data &d, QChar base) {
  switch (base.toLatin1()) {
  case 'A': return d.traceA;
  case 'C': return d.traceC;
  case 'G': return d.traceG;
  default: return d.traceT;
  }
}

// Синтетический рид для поиска гетероплазмии: пики через 10 отсчётов, главный канал 1000,
// фон 20 во всех каналах, качество 50.
Ab1Data makePhRead(const QString &seq) {
  Ab1Data d;
  d.sequence = seq;
  d.isValid = true;
  d.traceA.assign(static_cast<size_t>(10 * seq.length() + 10), 20);
  d.traceC = d.traceG = d.traceT = d.traceA;
  for (int i = 0; i < seq.length(); ++i) {
    const int pos = 5 + 10 * i;
    d.basePositions.push_back(pos);
    phChannel(d, seq[i])[static_cast<size_t>(pos)] = 1000;
    d.qualityScores.push_back(50);
  }
  return d;
}

// Вторичный пик высотой h в канале base у основания i.
void addSecondary(Ab1Data &d, int i, QChar base, int h) {
  phChannel(d, base)[static_cast<size_t>(d.basePositions[static_cast<size_t>(i)])] = h;
}

// 30 оснований; [15] = 'A', [16] = 'A', [14] = 'C'.
const QString kPhSeq = QStringLiteral("ACGTTGCAACGTTGCAACGTTGCAACGTTG");

// Канал для вторичного пика у основания i — любой, кроме главного.
QChar otherBase(int i) { return kPhSeq[i] == QLatin1Char('A') ? QLatin1Char('C') : QLatin1Char('A'); }

QString withoutGaps(QString s) { return s.remove(QLatin1Char('-')); }

// Пара строк из SAM: успешна, одной длины, содержит весь референс и весь рид.
bool pairOk(const QString &ref, const QString &read, int pos, const QString &cigar, QString &a, QString &b) {
  if (!Sam::toPairwise(ref, read, pos, cigar, a, b)) return false;
  return a.length() == b.length() && withoutGaps(a) == ref && withoutGaps(b) == read;
}

} // namespace

class TestChromaZ : public QObject {
  Q_OBJECT
  
  private slots:
  void testReverseComplement() {
    QString original = "ATGCAG";
    QString expected = "CTGCAT";
    QCOMPARE(Ab1Parser::reverseComplement(original), expected);
    QCOMPARE(Ab1Parser::reverseComplement("a-t-g-c"), "G-C-A-T");
  }
  
  void testOrientedDataRC() {
    Ab1Data orig;
    orig.sequence = "ATGC";
    orig.qualityScores = {10, 20, 30, 40};
    orig.traceA = {100, 0, 0, 0};
    orig.traceC = {0, 100, 0, 0};
    orig.traceG = {0, 0, 100, 0};
    orig.traceT = {0, 0, 0, 100};
    orig.basePositions = {0, 1, 2, 3};
    
    Ab1Data oriented = Ab1Parser::getOrientedData(orig, true);
    
    QCOMPARE(oriented.sequence, "GCAT");
    QCOMPARE(oriented.qualityScores[0], 40);
    QCOMPARE(oriented.qualityScores[3], 10);
  }
  
  void testAlignmentExactMatch() {
    QString ref  = "ATGCGATCGATCG";
    QString read = "ATGCGATCGATCG";
    
    AlignmentResult res = AlignmentEngine::alignSemiGlobal(ref, read);
    
    QCOMPARE(res.identity, 100.0);
    QCOMPARE(res.isReverseComplement, false);
    QCOMPARE(res.alignedRead, read);
  }
  
  void testAlignmentAutoReverseComplement() {
    QString ref  = "ATGCGATCGATCG";
    QString read = Ab1Parser::reverseComplement(ref);
    
    AlignmentResult res = AlignmentEngine::alignSemiGlobal(ref, read);
    
    QCOMPARE(res.isReverseComplement, true);
    QVERIFY(res.identity > 95.0);
  }
  
  void testFastqParsing() {
    QTemporaryFile tempFile;
    QVERIFY(tempFile.open());
    
    QTextStream out(&tempFile);
    out << "@Read1\nATGC\n+\nIIII\n"; // ASCII 'I' = 73 - 33 = 40 (Phred40)
    out.flush();
    
    auto records = SequenceFileParser::parseFastq(tempFile.fileName());
    QCOMPARE((int)records.size(), 1);
    QCOMPARE(records[0].name, "Read1");
    QCOMPARE(records[0].data.sequence, "ATGC");
    QCOMPARE(records[0].data.qualityScores[0], 40);
  }

  // ---------- SCF ----------
  void testScfV3() {
    QTemporaryDir dir; QVERIFY(dir.isValid());
    ScfSample s;
    QString path = writeTemp(dir, "t3.scf", buildScf(true, s));
    QVERIFY(!path.isEmpty());
    Ab1Data d = Ab1Parser::parse(path);
    QVERIFY2(d.isValid, qPrintable(d.errorMessage));
    QCOMPARE(d.sequence, QStringLiteral("ACGT"));
    QCOMPARE(d.basePositions, s.peaks);
    QCOMPARE(d.qualityScores, s.prob);
    QCOMPARE(d.traceA, s.trace[0]);
    QCOMPARE(d.traceC, s.trace[1]);
    QCOMPARE(d.traceG, s.trace[2]);
    QCOMPARE(d.traceT, s.trace[3]);
  }

  void testScfV2() {
    QTemporaryDir dir; QVERIFY(dir.isValid());
    ScfSample s;
    QString path = writeTemp(dir, "t2.scf", buildScf(false, s));
    Ab1Data d = Ab1Parser::parse(path);
    QVERIFY2(d.isValid, qPrintable(d.errorMessage));
    QCOMPARE(d.sequence, QStringLiteral("ACGT"));
    QCOMPARE(d.basePositions, s.peaks);
    QCOMPARE(d.qualityScores, s.prob);
    QCOMPARE(d.traceG, s.trace[2]);
  }

  void testScfV2ZeroSampleSize() {
    QTemporaryDir dir; QVERIFY(dir.isValid());
    ScfSample s;
    Ab1Data d = Ab1Parser::parse(writeTemp(dir, "t20.scf", buildScf(false, s, 0)));
    QVERIFY2(d.isValid, qPrintable(d.errorMessage));
    QCOMPARE(d.sequence, QStringLiteral("ACGT"));
    QCOMPARE(d.traceA, s.trace[0]);
    QCOMPARE(d.traceT, s.trace[3]);
  }

  void testScfTruncatedIsRejected() {
    QTemporaryDir dir; QVERIFY(dir.isValid());
    ScfSample s;
    QByteArray b = buildScf(true, s);
    b.truncate(200);
    Ab1Data d = Ab1Parser::parse(writeTemp(dir, "bad.scf", b));
    QVERIFY(!d.isValid);
  }

  // ---------- GenBank ----------
  void testGenBankWithFeatures() {
    QTemporaryDir dir; QVERIFY(dir.isValid());
    QByteArray gb =
      "LOCUS       TESTSEQ                   20 bp    DNA     linear   SYN 01-JAN-2026\n"
      "DEFINITION  Synthetic construct with FEATURES words ACGT.\n"
      "FEATURES             Location/Qualifiers\n"
      "     source          1..20\n"
      "                     /organism=\"Homo sapiens\"\n"
      "     CDS             1..18\n"
      "                     /product=\"agct protein\"\n"
      "ORIGIN\n"
      "        1 atgcatgcat gcatgcatgc\n"
      "//\n"
      "LOCUS       SECOND                    8 bp    DNA     linear   SYN 01-JAN-2026\n"
      "ORIGIN\n"
      "        1 ggggcccc\n"
      "//\n";
    auto recs = SequenceFileParser::parseFastaOrGbRecords(writeTemp(dir, "t.gb", gb));
    QCOMPARE((int)recs.size(), 2);
    QCOMPARE(recs[0].name, QStringLiteral("TESTSEQ"));
    QCOMPARE(recs[0].data.sequence, QStringLiteral("ATGCATGCATGCATGCATGC"));
    QCOMPARE(recs[1].data.sequence, QStringLiteral("GGGGCCCC"));
  }

  void testMultiFasta() {
    QTemporaryDir dir; QVERIFY(dir.isValid());
    auto recs = SequenceFileParser::parseFastaOrGbRecords(writeTemp(dir, "m.fa", ">a desc\nACGT\nAC\n>b\nGGTT\n"));
    QCOMPARE((int)recs.size(), 2);
    QCOMPARE(recs[0].name, QStringLiteral("a"));
    QCOMPARE(recs[0].data.sequence, QStringLiteral("ACGTAC"));
    QCOMPARE(recs[1].data.sequence, QStringLiteral("GGTT"));
  }

  // Не-ASCII буквы (кириллические «А», «С») и прочие символы в последовательность не попадают;
  // качество FASTQ берётся по позициям оставленных букв.
  void testParsersKeepOnlyAsciiLetters() {
    QTemporaryDir dir; QVERIFY(dir.isValid());
    auto fa = SequenceFileParser::parseFastaOrGbRecords(writeTemp(dir, "c.fa", QByteArray(">r\n\xD0\x90\xD0\xA1GT-acg\n")));
    QCOMPARE((int)fa.size(), 1);
    QCOMPARE(fa[0].data.sequence, QStringLiteral("GT-ACG"));
    auto fq = SequenceFileParser::parseFastq(writeTemp(dir, "c.fq", QByteArray("@r\nAC.GT\n+\n!+5?I\n")));
    QCOMPARE((int)fq.size(), 1);
    QCOMPARE(fq[0].data.sequence, QStringLiteral("ACGT"));
    QCOMPARE(fq[0].data.qualityScores, (std::vector<int>{0, 10, 30, 40}));
    QCOMPARE((int)fq[0].data.basePositions.size(), 4);
    auto txt = SequenceFileParser::parseTxt(writeTemp(dir, "c.txt", QByteArray("\xD0\x90TG\xC3\xA9" "C\n")));
    QCOMPARE((int)txt.size(), 1);
    QCOMPARE(txt[0].data.sequence, QStringLiteral("TGC"));
  }

  // ---------- удалённые основания: данные хроматограммы сохраняются ----------
  void testDeletedBasesSurviveRealignment() {
    const QString g = randomDna(11, 900);
    QString r1 = g.mid(0, 600), r2 = g.mid(200, 600), r3 = g.mid(300, 600);
    r2[100] = ' '; r2[101] = ' ';                          // две удалённые базы в середине рида
    QString r4 = Ab1Parser::reverseComplement(g.mid(100, 500));
    r4[250] = ' ';                                         // удаление в обратно-комплементарном риде

    for (int algo : {0, 1, 4, 6, 7}) {
      AlignJobInput in;
      in.algo = static_cast<AlignmentAlgorithm>(algo);
      in.threads = 2;
      for (const QString &s : {r1, r2, r3, r4}) { AlignJobTrackIn t; t.rawSeq = s; in.tracks.push_back(t); }
      std::atomic<bool> cancel{false};
      AlignJobOutput out = runAlignJob(in, cancel);
      QVERIFY(!out.cancelled);
      QCOMPARE((int)out.tracks.size(), 4);
      for (int k = 0; k < 4; ++k) {
        const QString raw = in.tracks[k].rawSeq;
        const QString oriented = out.tracks[k].isRC ? Ab1Parser::reverseComplement(raw) : raw;
        QString noGaps = out.tracks[k].alignedRead;
        noGaps.remove('-');
        // каждый символ рида (включая ' ') присутствует ровно один раз и в прежнем порядке
        QCOMPARE(noGaps, oriented);
        QCOMPARE(out.tracks[k].alignedRef.length(), out.tracks[k].alignedRead.length());
      }
      QVERIFY(out.tracks[3].isRC);
      MasterAlignment m = buildMaster(out.reference, out.tracks);
      for (const QString &row : m.masterReads) QCOMPARE(row.length(), m.masterRef.length());
    }
  }

  void testReinsertDeletedBasesPrefersExistingGap() {
    QString ref = "ACGTAACGT", read = "ACGT-ACGT";
    // удалённое основание после 4-й базы: должно занять существующий гэп, а не добавлять колонку
    reinsertDeletedBases(ref, read, QStringLiteral("ACGT ACGT"));
    QCOMPARE(read, QStringLiteral("ACGT ACGT"));
    QCOMPARE(ref, QStringLiteral("ACGTAACGT"));
    QString ref2 = "ACGTACGT", read2 = "ACGTACGT";
    reinsertDeletedBases(ref2, read2, QStringLiteral("ACGT ACGT"));
    QCOMPARE(read2, QStringLiteral("ACGT ACGT"));
    QCOMPARE(ref2, QStringLiteral("ACGT-ACGT"));
  }

  void testGapsInSourceSequenceDoNotShiftDeletedBases() {
    // Рид из FASTA с гэпами ('-') и удалённым основанием: гэпы не входят в выравнивание
    // и не должны сдвигать позицию пустого слота.
    const QString g = randomDna(3, 500);
    QString r = g.mid(100, 300);
    r.insert(50, QStringLiteral("--"));
    r[120] = ' ';
    AlignJobInput in;
    AlignJobTrackIn a, b;
    a.rawSeq = g; b.rawSeq = r;
    in.tracks = {a, b};
    std::atomic<bool> cancel{false};
    AlignJobOutput out = runAlignJob(in, cancel);
    QVERIFY(!out.cancelled);
    QString noGaps = out.tracks[1].alignedRead;
    noGaps.remove('-');
    QString expected = r;
    expected.remove('-');
    QCOMPARE(noGaps, expected);
    QCOMPARE(noGaps.indexOf(QLatin1Char(' ')), 118);   // позиция слота не сместилась из-за двух '-' в начале
  }

  void testRefinementProducesConsensusReference() {
    const QString g = randomDna(5, 700);
    AlignJobInput in;
    in.refineIterations = 2;
    for (int st : {0, 100, 200}) { AlignJobTrackIn t; t.rawSeq = g.mid(st, 450); in.tracks.push_back(t); }
    std::atomic<bool> cancel{false};
    AlignJobOutput out = runAlignJob(in, cancel);
    QVERIFY(out.autoReference);
    QCOMPARE(out.reference, g.mid(0, 650));
  }

  // Ручной разворот самого длинного рида (затравки) при включённом Auto RC: рид остаётся в контиге,
  // разворачивается весь контиг.
  void testFixedSeedOrientationIsKept() {
    const QString g = randomDna(21, 1200);
    const QString reads[4] = {g.mid(0, 800), g.mid(300, 600), g.mid(500, 600), g.mid(150, 500)};
    AlignJobInput in;
    in.threads = 2;
    for (const QString &s : reads) { AlignJobTrackIn t; t.rawSeq = s; in.tracks.push_back(t); }
    in.tracks[0].fixedOrientation = true;
    in.tracks[0].fixedRC = true;
    std::atomic<bool> cancel{false};
    AlignJobOutput out = runAlignJob(in, cancel);
    QVERIFY(!out.cancelled);
    QVERIFY(out.autoReference);
    QCOMPARE(out.reference, Ab1Parser::reverseComplement(reads[0]));
    for (int k = 0; k < 4; ++k) {
      QVERIFY(out.tracks[k].valid);
      QVERIFY(out.tracks[k].isRC);
      QVERIFY2(out.tracks[k].identity > 95.0, qPrintable(QString("read %1: %2%").arg(k).arg(out.tracks[k].identity)));
    }
  }

  // Ручной разворот другого рида: голосует только он, контиг разворачивается под него.
  void testFixedReadDecidesSeedOrientation() {
    const QString g = randomDna(22, 1200);
    const QString reads[4] = {g.mid(0, 800), g.mid(300, 600), g.mid(500, 600), g.mid(150, 500)};
    AlignJobInput in;
    in.threads = 2;
    for (const QString &s : reads) { AlignJobTrackIn t; t.rawSeq = s; in.tracks.push_back(t); }
    in.tracks[2].fixedOrientation = true;
    in.tracks[2].fixedRC = true;
    std::atomic<bool> cancel{false};
    AlignJobOutput out = runAlignJob(in, cancel);
    QVERIFY(!out.cancelled);
    QCOMPARE(out.reference, Ab1Parser::reverseComplement(reads[0]));
    for (int k = 0; k < 4; ++k) {
      QVERIFY(out.tracks[k].isRC);
      QVERIFY2(out.tracks[k].identity > 95.0, qPrintable(QString("read %1: %2%").arg(k).arg(out.tracks[k].identity)));
    }
  }

  // Риды нескольких клонов: прямые риды с общим участком вектора (5′) и обратный рид клона A — самый
  // длинный, но с ридами других клонов не перекрывается. Затравка — прямой рид клона A (с ним связаны
  // все), и прямые риды других клонов встают вектором к вектору, а не шумом на обратный рид.
  void testAutoSeedPrefersConnectedRead() {
    const QString v5 = randomDna(31, 120), v3 = randomDna(32, 320);
    const QString insA = randomDna(33, 700), insB = randomDna(34, 700), insC = randomDna(35, 700), insD = randomDna(36, 700);
    const QString fwdA = v5 + insA.left(600);                                   // 720
    const QString revA = Ab1Parser::reverseComplement(insA.mid(250) + v3);      // 770 — самый длинный
    const QString fwdB = v5 + insB.left(580), fwdC = v5 + insC.left(590), fwdD = v5 + insD.left(570);
    const std::vector<QString> reads{revA, fwdB, fwdA, fwdC, fwdD};
    QCOMPARE(chooseAutoSeed(reads), 2);
    // Один шаблон (прямой и обратный рид клона) и риды без перекрытий — по-прежнему самый длинный.
    QCOMPARE(chooseAutoSeed({fwdA, revA}), 1);
    QCOMPARE(chooseAutoSeed({insB.left(300), insC.left(500), insD.left(400)}), 1);
    QCOMPARE(chooseAutoSeed({QString(), QString()}), -1);

    AlignJobInput in;
    in.threads = 2;
    for (const QString &s : reads) { AlignJobTrackIn t; t.rawSeq = s; in.tracks.push_back(t); }
    std::atomic<bool> cancel{false};
    const AlignJobOutput out = runAlignJob(in, cancel);
    QVERIFY(!out.cancelled);
    QVERIFY(out.autoReference);
    QCOMPARE(out.reference, fwdA);
    QVERIFY(out.tracks[0].isRC);
    QVERIFY2(out.tracks[0].identity > 95.0, qPrintable(QString("reverse read: %1%").arg(out.tracks[0].identity)));
    for (int k : {1, 3, 4}) {   // вектор прямого рида другого клона — против вектора затравки, с первой колонки
      const AlignJobTrackOut &o = out.tracks[k];
      QVERIFY2(!o.isRC, qPrintable(QString("read %1 reverse-complemented").arg(k)));
      QCOMPARE(o.alignedRef.left(100), v5.left(100));
      QCOMPARE(o.alignedRead.left(100), v5.left(100));
    }
  }

  // «Split into Contigs»: риды двух шаблонов (один рид — обратный) и случайный рид. Получаются два
  // контига по три рида; случайный рид ни с кем не собирается. Порог задан явно: при низком пороге
  // случайный рид может лечь на контиг шумом.
  void testSplitIntoContigs() {
    const QString a = randomDna(41, 1200), b = randomDna(42, 1100);
    const std::vector<QString> reads{
        b.mid(0, 600), a.mid(0, 600), randomDna(43, 500), Ab1Parser::reverseComplement(a.mid(300, 600)),
        b.mid(250, 600), a.mid(600, 600), b.mid(500, 600)};
    AlignJobInput in;
    in.threads = 2;
    in.minIdentity = 80.0;
    in.reference = a;            // не используется: контиги строятся из самих ридов
    in.algo = AlignmentAlgorithm::Bowtie2;   // внешняя программа без референса заменяется встроенным алгоритмом
    for (const QString &r : reads) { AlignJobTrackIn t; t.rawSeq = r; in.tracks.push_back(t); }
    { AlignJobTrackIn empty; empty.rawSeq = QStringLiteral("   "); in.tracks.push_back(empty); }   // только удалённые основания
    std::atomic<bool> cancel{false};
    ContigSplit split = splitIntoContigs(in, cancel);
    QVERIFY(split.error.isEmpty());
    QVERIFY(!split.cancelled);
    QCOMPARE(int(split.contigs.size()), 2);
    for (auto &g : split.contigs) std::sort(g.begin(), g.end());
    std::sort(split.contigs.begin(), split.contigs.end());
    QVERIFY((split.contigs[0] == std::vector<int>{0, 4, 6}));
    QVERIFY((split.contigs[1] == std::vector<int>{1, 3, 5}));
    QVERIFY((split.unassembled == std::vector<int>{2, 7}));

    // Отмена до начала — ничего не собрано.
    cancel = true;
    split = splitIntoContigs(in, cancel);
    QVERIFY(split.cancelled);
    QVERIFY(split.contigs.empty());
    // Ни одна пара не собирается — все риды остаются несобранными.
    AlignJobInput lone;
    lone.minIdentity = 80.0;
    for (int seed : {51, 52, 53}) { AlignJobTrackIn t; t.rawSeq = randomDna(seed, 400); lone.tracks.push_back(t); }
    cancel = false;
    split = splitIntoContigs(lone, cancel);
    QVERIFY(split.contigs.empty());
    QVERIFY((split.unassembled == std::vector<int>{0, 1, 2}));
  }

  // Нехватка памяти — понятная ошибка задания (не «отмена»), без попытки выделить гигабайты.
  void testHugeReferenceFailsFastWithError() {
    AlignJobInput in;
    in.reference = randomDna(13, 3000000);
    AlignJobTrackIn t;
    t.rawSeq = randomDna(14, 1000);
    in.tracks.push_back(t);
    in.algo = AlignmentAlgorithm::OverlapCAP3;
    std::atomic<bool> cancel{false};
    QElapsedTimer timer;
    timer.start();
    AlignJobOutput out = runAlignJob(in, cancel);
    QVERIFY2(timer.elapsed() < 3000, qPrintable(QString("took %1 ms").arg(timer.elapsed())));
    QVERIFY(!out.cancelled);
    QVERIFY(!out.error.isEmpty());
    QVERIFY(out.error.contains("3000000"));
    QVERIFY(out.reference.isEmpty());
  }

  void testAlignmentMemoryEstimate() {
    QCOMPARE(estimateAlignmentBytes(AlignmentAlgorithm::Wavefront, 1000000, 1000), 0.0);
    const double cap3 = estimateAlignmentBytes(AlignmentAlgorithm::OverlapCAP3, 999, 999);
    QCOMPARE(cap3, 1000.0 * (1000.0 * 4 + 40.0));
    QCOMPARE(estimateAlignmentBytes(AlignmentAlgorithm::AffineGapBlock, 999, 999), 3 * cap3);
  }

  void testCancelledJob() {
    AlignJobInput in;
    for (int i = 0; i < 4; ++i) { AlignJobTrackIn t; t.rawSeq = randomDna(i + 1, 400); in.tracks.push_back(t); }
    std::atomic<bool> cancel{true};
    QVERIFY(runAlignJob(in, cancel).cancelled);
  }

  // ---------- консенсус с учётом гэпов ----------
  void testConsensusSingleInsertionBecomesGap() {
    // вставка одного рида из трёх в консенсус не попадает
    ConsensusResult r = buildConsensus({"ACG-TAC", "ACG-TAC", "ACGATAC"}, 7, false);
    QCOMPARE(r.consensus, QStringLiteral("ACG-TAC"));
    QVERIFY(r.snpColumns.empty());
  }

  void testConsensusTieKeepsLetter() {
    ConsensusResult r = buildConsensus({"ACG-TAC", "ACGATAC"}, 7, false);
    QCOMPARE(r.consensus, QStringLiteral("ACGATAC"));
  }

  void testConsensusMarginsDoNotVote() {
    // гэпы слева от начала рида — не голоса за гэп
    ConsensusResult r = buildConsensus({"ACGTACGT", "----ACGT", "----ACGT"}, 10, false);
    QCOMPARE(r.consensus, QStringLiteral("ACGTACGT--"));
  }

  void testConsensusDeletedBaseVotesAsGap() {
    ConsensusResult r = buildConsensus({"AC GT", "AC GT", "ACAGT"}, 5, false);
    QCOMPARE(r.consensus, QStringLiteral("AC-GT"));
  }

  void testConsensusIupacAndSnps() {
    const std::vector<QString> rows = {"ACGTA", "ACGCA", "ACGTG", "ACGCG"};
    ConsensusResult plain = buildConsensus(rows, 5, false);
    QCOMPARE(plain.consensus, QStringLiteral("ACGNN"));
    ConsensusResult iupac = buildConsensus(rows, 5, true);
    QCOMPARE(iupac.consensus, QStringLiteral("ACGYR"));
    QCOMPARE(iupac.snpColumns, (std::vector<int>{3, 4}));
    // большинство A против одной G: буква A, колонка — SNP; N не считается отличием
    ConsensusResult maj = buildConsensus({"A", "A", "G", "N"}, 1, false);
    QCOMPARE(maj.consensus, QStringLiteral("A"));
    QCOMPARE(maj.snpColumns, (std::vector<int>{0}));
    QVERIFY(buildConsensus({"A", "N"}, 1, false).snpColumns.empty());
  }

  // ---------- прогрессивное MSA ----------
  void testProgressiveMsa() {
    const std::string g = randomDna(7, 900).toStdString();
    std::vector<std::string> reads;
    for (int k = 0; k < 8; ++k) {
      std::string r = g.substr((k * 37) % 300, 400 + (k * 23) % 200);
      if (k % 2) r.erase(100 + k, 1);
      if (k % 3 == 0) r.insert(200, "A");
      reads.push_back(r);
    }
    auto rows = Msa::progressiveAlign(reads);
    QCOMPARE(rows.size(), reads.size());
    for (size_t i = 0; i < rows.size(); ++i) {
      QCOMPARE(rows[i].size(), rows[0].size());
      std::string ungapped;
      for (char c : rows[i]) if (c != '-') ungapped += c;
      QVERIFY(ungapped == reads[i]);
    }
  }

  // ---------- Tm ----------
  void testTmFormulas() {
    QCOMPARE(TmCalc::wallace("ATGCATGC"), 24.0);
    QVERIFY(qAbs(TmCalc::gcFormula("ATGCATGCATGCATGCATGC") - 51.78) < 0.01);
  }

  void testNearestNeighborTm() {
    const std::string p = "GCGTAACGGCTAGTCAAGCT";
    auto low = TmCalc::nearestNeighbor(p, 50, 0, 250);
    auto high = TmCalc::nearestNeighbor(p, 150, 0, 250);
    QVERIFY(low.valid && high.valid);
    QVERIFY(high.tm > low.tm);                 // больше соли — выше Tm
    QVERIFY(low.tm > 40 && low.tm < 75);
    QVERIFY(low.deltaG37 < 0);
    QVERIFY(!TmCalc::nearestNeighbor("GCGTAANCGG", 50, 0, 250).valid);   // неоднозначные основания
    QVERIFY(!TmCalc::nearestNeighbor(p, 0, 0, 250).valid);               // соль не задана
    QVERIFY(!TmCalc::nearestNeighbor(p, 50, 0, 0).valid);                // праймер не задан
    QVERIFY(TmCalc::nearestNeighbor("CGCGAATTCGCG", 50, 0, 250).selfComplementary);
  }

  // ---------- формат проекта (.ChromaZ) ----------
  void testProjectCompressedRoundTrip() {
    QByteArray json = "{\"format\":\"ChromaZ\",\"tracks\":[]}";
    for (int i = 0; i < 200; ++i) json.insert(json.size() - 12, ",\"x\":1");   // повторяющиеся данные хорошо сжимаются
    QByteArray packed = ProjectIO::pack(json, 9);
    QVERIFY(packed.size() < json.size());
    QVERIFY(packed.at(0) != '{');
    QCOMPARE(ProjectIO::unpack(packed), json);
  }

  void testProjectLegacyPlainJsonIsAccepted() {
    const QByteArray json = "{\"format\":\"ChromaZ\",\"tracks\":[]}";
    QCOMPARE(ProjectIO::unpack(json), json);
    QCOMPARE(ProjectIO::unpack("  \n\t" + json), "  \n\t" + json);
    QCOMPARE(ProjectIO::unpack("\xEF\xBB\xBF" + json), json);       // BOM
  }

  void testProjectCorruptDataIsRejected() {
    QVERIFY(ProjectIO::unpack(QByteArray()).isEmpty());
    QVERIFY(ProjectIO::unpack(QByteArray("garbage data that is not a project")).isEmpty());
    QByteArray packed = ProjectIO::pack(QByteArray(20000, 'x'), 9);
    packed.truncate(packed.size() / 2);
    QVERIFY(ProjectIO::unpack(packed).isEmpty());                      // обрезанный поток
    QByteArray bogus("\x7F\xFF\xFF\xFF\x78\x9C\x00\x00", 8);          // заявлено ~2 ГиБ — не распаковываем
    QVERIFY(ProjectIO::unpack(bogus).isEmpty());
  }

  // ---------- виртуальный гель ----------
  void testFragmentSizes() {
    QCOMPARE(fragmentSizes(1000, {300, 700}, false), (std::vector<int>{400, 300, 300}));
    QCOMPARE(fragmentSizes(1000, {300, 700}, true), (std::vector<int>{600, 400}));
    QCOMPARE(fragmentSizes(1000, {}, false), (std::vector<int>{1000}));
    QCOMPARE(fragmentSizes(1000, {500}, true), (std::vector<int>{1000}));
    QCOMPARE(fragmentSizes(1000, {0, 1000, 250}, false), (std::vector<int>{750, 250}));
  }

  // ---------- точечная гетероплазмия (метод PHFinder) ----------
  void testPhCleanSignalHasNoCalls() {
    const PhTrackResult r = detectPointHeteroplasmy(makePhRead(kPhSeq), 0, 29, PhParams());
    QCOMPARE(r.status, PhTrackResult::Analysed);
    QCOMPARE(r.meanQuality, 50.0);
    QVERIFY(r.calls.empty());
  }

  void testPhSecondaryPeakIsCalled() {
    Ab1Data d = makePhRead(kPhSeq);
    addSecondary(d, 15, 'G', 400);
    const PhTrackResult r = detectPointHeteroplasmy(d, 0, 29, PhParams());
    QCOMPARE(r.status, PhTrackResult::Analysed);
    QCOMPARE(r.calls.size(), size_t(1));
    const PhCall &c = r.calls[0];
    QCOMPARE(c.baseIndex, 15);
    QCOMPARE(c.primary, 'A');
    QCOMPARE(c.secondary, 'G');
    QCOMPARE(c.primaryHeight, 1000);
    QCOMPARE(c.secondaryHeight, 400);
    QCOMPARE(c.ratioPct, 40.0);

    // порог MR включительно: 20 % — вызов, 19.9 % — нет
    addSecondary(d, 15, 'G', 200);
    QCOMPARE(detectPointHeteroplasmy(d, 0, 29, PhParams()).calls.size(), size_t(1));
    addSecondary(d, 15, 'G', 199);
    QVERIFY(detectPointHeteroplasmy(d, 0, 29, PhParams()).calls.empty());
  }

  void testPhNoisyNeighbourSuppressesCall() {
    Ab1Data d = makePhRead(kPhSeq);
    addSecondary(d, 15, 'G', 400);
    addSecondary(d, 16, 'C', 200);           // у соседа вторичный пик выше SR · 400 = 160
    QVERIFY(detectPointHeteroplasmy(d, 0, 29, PhParams()).calls.empty());
    PhParams noSr;
    noSr.secondaryRatio = 100.0;             // SR = 100 отключает фильтр соседей
    const PhTrackResult r = detectPointHeteroplasmy(d, 0, 29, noSr);
    QCOMPARE(r.calls.size(), size_t(2));
    QCOMPARE(r.calls[0].baseIndex, 15);
    QCOMPARE(r.calls[1].baseIndex, 16);
  }

  void testPhLowQualityReadIsSkipped() {
    Ab1Data d = makePhRead(kPhSeq);
    addSecondary(d, 15, 'G', 400);
    std::fill(d.qualityScores.begin(), d.qualityScores.end(), 30);
    PhTrackResult r = detectPointHeteroplasmy(d, 0, 29, PhParams());
    QCOMPARE(r.status, PhTrackResult::LowQuality);
    QCOMPARE(r.meanQuality, 30.0);
    QVERIFY(r.calls.empty());

    d.qualityScores.clear();                 // нет данных о качестве — фильтр AQ не применяется
    r = detectPointHeteroplasmy(d, 0, 29, PhParams());
    QCOMPARE(r.status, PhTrackResult::Analysed);
    QCOMPARE(r.meanQuality, -1.0);
    QCOMPARE(r.calls.size(), size_t(1));
  }

  void testPhRangeLimitsCalls() {
    Ab1Data d = makePhRead(kPhSeq);
    addSecondary(d, 15, 'G', 400);
    QVERIFY(detectPointHeteroplasmy(d, 0, 10, PhParams()).calls.empty());
    QCOMPARE(detectPointHeteroplasmy(d, 15, 15, PhParams()).calls.size(), size_t(1));   // соседи — вне участка
    QCOMPARE(detectPointHeteroplasmy(d, 20, 10, PhParams()).status, PhTrackResult::OutsideRange);
    QCOMPARE(detectPointHeteroplasmy(d, 40, 50, PhParams()).status, PhTrackResult::OutsideRange);

    // среднее качество — только по участку: плохое начало рида не мешает анализу остального
    for (int i = 0; i < 10; ++i) d.qualityScores[static_cast<size_t>(i)] = 5;
    QCOMPARE(detectPointHeteroplasmy(d, 0, 29, PhParams()).status, PhTrackResult::LowQuality);
    const PhTrackResult r = detectPointHeteroplasmy(d, 10, 29, PhParams());
    QCOMPARE(r.status, PhTrackResult::Analysed);
    QCOMPARE(r.calls.size(), size_t(1));
  }

  void testPhReverseComplementMirrorsCall() {
    Ab1Data d = makePhRead(kPhSeq);
    addSecondary(d, 15, 'G', 400);
    const PhTrackResult r = detectPointHeteroplasmy(Ab1Parser::getOrientedData(d, true), 0, 29, PhParams());
    QCOMPARE(r.calls.size(), size_t(1));
    QCOMPARE(r.calls[0].baseIndex, 14);      // 30 − 1 − 15
    QCOMPARE(r.calls[0].primary, 'T');       // комплемент A
    QCOMPARE(r.calls[0].secondary, 'C');     // комплемент G
    QCOMPARE(r.calls[0].ratioPct, 40.0);
  }

  void testPhReadEdgesAreNotCalled() {
    for (int i : {0, 2, 27, 29}) {           // меньше трёх соседей с одной из сторон
      Ab1Data d = makePhRead(kPhSeq);
      addSecondary(d, i, otherBase(i), 400);
      QVERIFY2(detectPointHeteroplasmy(d, 0, 29, PhParams()).calls.empty(), qPrintable(QString::number(i)));
    }
    for (int i : {3, 26}) {
      Ab1Data d = makePhRead(kPhSeq);
      addSecondary(d, i, otherBase(i), 400);
      const PhTrackResult r = detectPointHeteroplasmy(d, 0, 29, PhParams());
      QCOMPARE(r.calls.size(), size_t(1));
      QCOMPARE(r.calls[0].baseIndex, i);
    }
  }

  void testPhNoTraceAndReportTsv() {
    Ab1Data fasta;
    fasta.sequence = kPhSeq;
    fasta.isValid = true;
    QCOMPARE(detectPointHeteroplasmy(fasta, 0, 29, PhParams()).status, PhTrackResult::NoTrace);

    PhReportRow call;
    call.track = "r1.ab1";
    call.refPos = 120; call.column = 131; call.readBase = 16; call.called = 'A';
    call.call.primary = 'A'; call.call.secondary = 'G'; call.call.ratioPct = 40.0;
    call.call.primaryHeight = 1000; call.call.secondaryHeight = 400;
    call.meanQuality = 50.0;
    PhReportRow low;
    low.kind = PhReportRow::LowQuality;
    low.track = "r2\tx.ab1";                 // табуляция в имени не ломает столбцы
    low.reverse = true;
    low.meanQuality = 31.5;
    PhReportRow none;                        // рид проверен, пиков нет
    none.kind = PhReportRow::NoCalls;
    none.track = "r3.ab1";
    const QStringList lines = phReportTsv({call, low, none}).split('\n');
    QCOMPARE(lines.size(), 5);               // заголовок, три строки и пустой хвост после '\n'
    QCOMPARE(lines[0].split('\t').size(), 13);
    QCOMPARE(lines[1], QString("r1.ab1\t+\tcall\t120\t131\t16\tA\tA\tG\t40.0\t1000\t400\t50.0"));
    QCOMPARE(lines[2], QString("r2 x.ab1\t-\tlow_quality") + QString(10, '\t') + "31.5");
    QCOMPARE(lines[3], QString("r3.ab1\t+\tnone") + QString(10, '\t'));   // без данных о качестве — пусто
    QVERIFY(lines[4].isEmpty());
  }

  // ---------- внешние выравниватели: SAM → пара строк ----------
  void testSamPairwiseMatchOnly() {
    QString a, b;
    QVERIFY(pairOk("ACGTACGTAC", "GTACG", 3, "5M", a, b));
    QCOMPARE(a, QString("ACGTACGTAC"));
    QCOMPARE(b, QString("--GTACG---"));
  }

  void testSamPairwiseInsertionDeletion() {
    QString a, b;
    QVERIFY(pairOk("AAAACCCCGGGGTTTT", "AATTCCCCGG", 3, "2M2I4M2D2M", a, b));
    QCOMPARE(a, QString("AAAA--CCCCGGGGTTTT"));
    QCOMPARE(b, QString("--AATTCCCC--GG----"));
  }

  void testSamPairwiseClipsInsideReference() {
    // мягко обрезанные концы ложатся на референс без гэпов
    QString a, b;
    QVERIFY(pairOk("ACGTACGTACGTACGTACGT", "TTTACGTACGGG", 8, "3S6M3S", a, b));
    QCOMPARE(a, QString("ACGTACGTACGTACGTACGT"));
    QCOMPARE(b, QString("----TTTACGTACGGG----"));
  }

  void testSamPairwiseClipsBeyondBothEdges() {
    QString a, b;
    QVERIFY(pairOk("ACGTACGTAC", "TTTTGTACGTGGGGG", 3, "4S6M5S", a, b));
    QCOMPARE(a, QString("--ACGTACGTAC---"));   // 2 основания свисают слева, 3 — справа
    QCOMPARE(b, QString("TTTTGTACGTGGGGG"));
  }

  void testSamPairwiseReadLongerThanReference() {
    QString a, b;
    QVERIFY(pairOk("ACGT", "GGGACGTCCC", 1, "3S4M3S", a, b));
    QCOMPARE(a, QString("---ACGT---"));
    QCOMPARE(b, QString("GGGACGTCCC"));
  }

  void testSamPairwiseRejectsBadInput() {
    QString a = "x", b = "y";
    QVERIFY(!Sam::toPairwise("ACGTACGT", "ACGT", 1, "5M", a, b));     // CIGAR длиннее рида
    QVERIFY(!Sam::toPairwise("ACGTACGT", "ACGT", 6, "4M", a, b));     // выходит за референс
    QVERIFY(!Sam::toPairwise("ACGTACGT", "ACGT", 0, "4M", a, b));     // позиция 0
    QVERIFY(!Sam::toPairwise("ACGTACGT", "ACGT", 1, "*", a, b));
    QVERIFY(!Sam::toPairwise("ACGTACGT", "ACGT", 1, "2H4M", a, b));   // жёсткая обрезка
    QVERIFY(!Sam::toPairwise("ACGTACGT", "ACGT", 1, "2M2S2M", a, b)); // S внутри
    QVERIFY(!Sam::toPairwise("ACGTACGT", "ACGT", 1, "M4", a, b));
    QCOMPARE(a, QString("x"));                                        // при ошибке строки не меняются
  }

  void testSamPrimaryRecords() {
    const QString sam =
        "@HD\tVN:1.0\n@SQ\tSN:ref\tLN:2000\n"
        "r0\t0\tref\t301\t44\t399M3I199M10D192M\t*\t0\t0\tACGT\tIIII\tAS:i:1523\tXN:i:0\n"
        "r0\t256\tref\t900\t0\t50M\t*\t0\t0\tACGT\tIIII\tAS:i:80\n"          // вторичная — пропуск
        "r1\t2048\tref\t10\t60\t20M\t*\t0\t0\tACGT\tIIII\tAS:i:40\n"         // дополнительная — пропуск
        "r1\t16\tref\t301\t44\t800M\t*\t0\t0\tACGT\tIIII\tAS:i:1600\r\n"
        "r3\t4\t*\t0\t0\t*\t*\t0\t0\tACGT\tIIII\tYT:Z:UU\n"
        "broken line\n";
    const auto recs = Sam::primaryRecords(sam);
    QCOMPARE(recs.size(), size_t(3));
    QCOMPARE(recs.at("r0").pos, 301);
    QCOMPARE(recs.at("r0").score, 1523);
    QCOMPARE(recs.at("r0").cigar, QString("399M3I199M10D192M"));
    QVERIFY(recs.at("r1").reverse() && !recs.at("r1").unmapped());
    QCOMPARE(recs.at("r1").score, 1600);
    QVERIFY(recs.at("r3").unmapped() && !recs.at("r3").hasScore);
  }

  void testToolFiles() {
    QCOMPARE(ToolIO::sanitizeSequence("acgtRYn*"), QString("ACGTNNNN"));
    QCOMPARE(ToolIO::fasta("ref", QString(170, 'A')), QByteArray(">ref\n") + QByteArray(80, 'A') + "\n" +
                                                         QByteArray(80, 'A') + "\n" + QByteArray(10, 'A') + "\n");
    ToolRead r{"r0", "ACGTA", {0, 40, 93, 120}};          // качество 120 → 93; пятое основание — Q40
    ToolRead noQ{"r1", "AC", {}};
    QCOMPARE(ToolIO::fastq({r, noQ}), QByteArray("@r0\nACGTA\n+\n!I~~I\n@r1\nAC\n+\nII\n"));
    QByteArray err;
    for (int i = 1; i <= 10; ++i) err += "line " + QByteArray::number(i) + "\n";
    QCOMPARE(ToolIO::stderrSummary(err), QString("line 1\nline 2\n…\nline 7\nline 8\nline 9\nline 10"));
    QCOMPARE(ToolIO::stderrSummary("only\n\n"), QString("only"));
  }

  void testBowtie2LocateAndVersion() {
    QCOMPARE(Bowtie2::parseVersion("bowtie2-align-s version 2.5.4"), QString("2.5.4"));
    QCOMPARE(Bowtie2::parseVersion("/opt/bt2/bowtie2-align-s version 2.5.5"), QString("2.5.5"));
    QVERIFY(Bowtie2::parseVersion("garbage").isEmpty());
#ifndef Q_OS_WIN
    QTemporaryDir dir;
    auto makeExe = [&](const QString &name) {
      QFile f(dir.filePath(name));
      QVERIFY(f.open(QIODevice::WriteOnly));
      f.write("#!/bin/sh\n");
      f.close();
      f.setPermissions(f.permissions() | QFileDevice::ExeOwner);
    };
    makeExe("bowtie2-align-s");
    const Bowtie2::Tools only = Bowtie2::locate(dir.path());
    QVERIFY(only.align != dir.filePath("bowtie2-align-s"));      // одной программы мало
    makeExe("bowtie2-build-s");
    const Bowtie2::Tools both = Bowtie2::locate(dir.path());
    QCOMPARE(both.align, QFileInfo(dir.filePath("bowtie2-align-s")).absoluteFilePath());
    QCOMPARE(both.build, QFileInfo(dir.filePath("bowtie2-build-s")).absoluteFilePath());
    QCOMPARE(Bowtie2::searchDirs(dir.path()).value(0), dir.path());
#endif
  }

  void testToolRunnerErrorsAndCancel() {
#ifdef Q_OS_WIN
    QSKIP("uses /bin/sh");
#else
    std::atomic<bool> cancel{false};
    QString err;
    QVERIFY(ToolIO::runProgram("/bin/sh", {"-c", "exit 0"}, QDir::tempPath(), cancel, "sh", &err));
    QVERIFY(!ToolIO::runProgram("/bin/sh", {"-c", "echo first >&2; echo last >&2; exit 3"}, QDir::tempPath(), cancel, "sh", &err));
    QVERIFY2(err.contains("exit code 3") && err.contains("first") && err.contains("last"), qPrintable(err));
    QVERIFY(!ToolIO::runProgram("/nonexistent/prog", {}, QDir::tempPath(), cancel, "prog", &err));
    QVERIFY2(err.contains("could not be started"), qPrintable(err));
    cancel = true;                           // отмена: процесс убит, ошибки нет
    QElapsedTimer t;
    t.start();
    QVERIFY(!ToolIO::runProgram("/bin/sh", {"-c", "sleep 10"}, QDir::tempPath(), cancel, "sh", &err));
    QVERIFY(err.isEmpty());
    QVERIFY(t.elapsed() < 3000);
#endif
  }

  void testBowtie2RunDirect() {
    const Bowtie2::Tools tools = Bowtie2::locate();
    if (!tools.found()) QSKIP("Bowtie 2 is not installed");
    const QString ref = randomDna(11, 2000);
    const QString frag = ref.mid(300, 800);
    Bowtie2::RunInput in;
    in.reference = ref;
    in.threads = 2;
    in.autoReads = {{"r0", frag, {}}, {"r1", Ab1Parser::reverseComplement(frag), {}}, {"r2", randomDna(99, 700), {}}};
    // заданная ориентация: r3 повёрнут верно, r4 — нет (с --norc не выравнивается)
    in.fixedReads = {{"r3", frag, {}}, {"r4", Ab1Parser::reverseComplement(frag), {}}};
    std::atomic<bool> cancel{false};
    std::map<QString, SamRecord> recs;
    QString err;
    QVERIFY2(Bowtie2::run(tools, in, cancel, {}, recs, &err), qPrintable(err));
    QCOMPARE(recs.size(), size_t(5));
    QCOMPARE(recs.at("r0").pos, 301);
    QVERIFY(!recs.at("r0").reverse());
    QCOMPARE(recs.at("r1").pos, 301);
    QVERIFY(recs.at("r1").reverse());
    QVERIFY(recs.at("r2").unmapped());
    QCOMPARE(recs.at("r3").pos, 301);
    QVERIFY(recs.at("r4").unmapped());
    QString a, b;
    QVERIFY(pairOk(ref, frag, recs.at("r0").pos, recs.at("r0").cigar, a, b));
  }

  void testBuildMasterInsertions() {
    // вставки: у первого рида — перед первым основанием, между G и T и после последнего; у второго — после C
    AlignJobTrackOut a, b, none;
    a.valid = b.valid = true;
    a.alignedRef = "-ACG-T--"; a.alignedRead = "GACGCTAA";
    b.alignedRef = "AC--GT";   b.alignedRead = "ACTTGT";
    const MasterAlignment m = buildMaster("ACGT", {a, b, none});
    QCOMPARE(m.masterRef, QString("-AC--G-T--"));
    QCOMPARE(m.masterReads[0], QString("GAC--GCTAA"));
    QCOMPARE(m.masterReads[1], QString("-ACTTG-T--"));
    QVERIFY(m.masterReads[2].isEmpty());
  }

  void testBowtie2AlignJob() {
    const Bowtie2::Tools tools = Bowtie2::locate();
    if (!tools.found()) QSKIP("Bowtie 2 is not installed");
    const QString ref = randomDna(21, 2000);
    QString frag = ref.mid(300, 800);                  // прямой: 2 замены, вставка 3 п.н., делеция 5 п.н.
    frag[100] = frag[100] == QLatin1Char('A') ? QLatin1Char('C') : QLatin1Char('A');
    frag[500] = frag[500] == QLatin1Char('G') ? QLatin1Char('T') : QLatin1Char('G');
    frag.insert(300, "GGG");
    frag.remove(600, 5);
    const QString rcFrag = Ab1Parser::reverseComplement(ref.mid(900, 700));
    const QString over = ref.mid(1600) + randomDna(77, 60);   // 60 оснований за концом референса
    const QString rnd = randomDna(55, 600);
    // заданная ориентация (обратный комплемент) и удалённое пользователем основание (' ')
    QString fixedRaw = Ab1Parser::reverseComplement(ref.mid(200, 500));
    fixedRaw[50] = QLatin1Char(' ');
    AlignJobInput in;
    in.algo = AlignmentAlgorithm::Bowtie2;
    in.reference = ref;
    in.bowtie2Align = tools.align;
    in.bowtie2Build = tools.build;
    const QString reads[5] = {frag, rcFrag, over, rnd, fixedRaw};
    for (int i = 0; i < 4; ++i) in.tracks.push_back({reads[i], false, false, {}});
    in.tracks.push_back({fixedRaw, true, true, std::vector<int>(static_cast<size_t>(fixedRaw.length()), 35)});
    std::atomic<bool> cancel{false};
    const AlignJobOutput out = runAlignJob(in, cancel);
    QVERIFY2(out.error.isEmpty(), qPrintable(out.error));
    QCOMPARE(out.info, QString("Bowtie 2: 4 aligned, 1 not aligned"));
    QCOMPARE(out.reference, ref);
    QVERIFY(!out.autoReference);
    for (int i = 0; i < 5; ++i) {
      const AlignJobTrackOut &o = out.tracks[static_cast<size_t>(i)];
      QVERIFY(o.valid);
      QCOMPARE(o.alignedRef.length(), o.alignedRead.length());
      QCOMPARE(withoutGaps(o.alignedRef), ref);   // весь референс
      const QString oriented = o.isRC ? Ab1Parser::reverseComplement(reads[i]) : reads[i];
      QCOMPARE(withoutGaps(o.alignedRead), oriented);   // весь рид в найденной ориентации (с ' ')
    }
    QVERIFY(!out.tracks[0].isRC && !out.tracks[0].unaligned && out.tracks[0].identity > 95.0);
    QVERIFY(out.tracks[1].isRC && out.tracks[1].identity > 95.0);
    QVERIFY(!out.tracks[2].unaligned && out.tracks[2].identity > 95.0);   // свисающий конец не в счёт
    QVERIFY(out.tracks[2].alignedRef.endsWith(QString(60, QLatin1Char('-'))));
    QVERIFY(out.tracks[3].unaligned && out.tracks[3].identity == 0.0);
    QVERIFY(out.tracks[4].isRC && !out.tracks[4].unaligned && out.tracks[4].identity > 95.0);
  }

  // ---------- portable-режим ----------
  void testPortableMode() {
    QTemporaryDir dir;
    QVERIFY(!AppPaths::portableIn(dir.path()));                 // без маркера — обычный режим
    QVERIFY(!QDir(dir.filePath("Data")).exists());
    QVERIFY(!writeTemp(dir, AppPaths::kPortableMarker, QByteArray()).isEmpty());
    QVERIFY(AppPaths::portableIn(dir.path()));                  // маркер и каталог доступен для записи
    QVERIFY(QDir(dir.filePath("Data")).exists());
    QVERIFY(QDir(dir.filePath("Data")).entryList(QDir::Files | QDir::Hidden).isEmpty());   // пробный файл удалён
    QVERIFY(!AppPaths::portableIn(QString()));
    // Windows, Linux: маркер и Data — в каталоге программы; macOS: рядом с ChromaZ.app, не внутри пакета
    QCOMPARE(AppPaths::portableRoot(dir.path()), dir.path());
    QTemporaryDir mac;
    const QString macos = QDir(mac.path()).filePath("ChromaZ/ChromaZ.app/Contents/MacOS");
    QVERIFY(QDir().mkpath(macos));
    QCOMPARE(AppPaths::portableRoot(macos), QDir(mac.path()).filePath("ChromaZ"));
    const QString notBundle = QDir(mac.path()).filePath("tools/Contents/MacOS");
    QVERIFY(QDir().mkpath(notBundle));
    QCOMPARE(AppPaths::portableRoot(notBundle), notBundle);            // не *.app — каталог программы
#ifndef Q_OS_WIN
    // каталог программы недоступен для записи (как Program Files) — portable-режим не включается
    QTemporaryDir ro;
    QVERIFY(!writeTemp(ro, AppPaths::kPortableMarker, QByteArray()).isEmpty());
    QFile::setPermissions(ro.path(), QFileDevice::ReadOwner | QFileDevice::ExeOwner);
    const bool portable = AppPaths::portableIn(ro.path());
    QFile::setPermissions(ro.path(), QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
    if (QFileInfo(ro.path()).isWritable() && QDir(ro.filePath("Data")).exists()) QSKIP("running as root: permissions are not enforced");
    QVERIFY(!portable);
#endif
    // у тестов маркера рядом нет: прежние настройки и каталог данных
    QVERIFY(!AppPaths::isPortable());
    QCOMPARE(AppPaths::settings()->format(), QSettings::NativeFormat);
    QCOMPARE(AppPaths::dataDir(), QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
  }

  // ---------- плагины: внешние программы из проекта ChromaZ-plugins ----------
  void testDownloadCommandLines() {
    const QStringList c = ExternalTools::curlArguments("https://example.org/a.zip", "download.zip");
    QVERIFY(c.contains("--fail"));
    const int proto = c.indexOf("--proto"), redir = c.indexOf("--proto-redir"), outIdx = c.indexOf("--output");
    QVERIFY(proto >= 0 && c.value(proto + 1) == "=https");          // только https,
    QVERIFY(redir >= 0 && c.value(redir + 1) == "=https");          // и перенаправления тоже
    QVERIFY(outIdx >= 0 && c.value(outIdx + 1) == "download.zip");
    QVERIFY(c.contains("--max-filesize"));
    QCOMPARE(c.last(), QString("https://example.org/a.zip"));
    QCOMPARE(ExternalTools::tarArguments("download.zip", "extracted"),
             QStringList({"-x", "-f", "download.zip", "-C", "extracted"}));
    QCOMPARE(ExternalTools::manifestUrl(),
             QString("https://github.com/zajakin/ChromaZ-plugins/releases/latest/download/plugins.json"));
    QCOMPARE(ExternalTools::info(ExternalTools::Tool::Bowtie2).programs, QStringList({"bowtie2-align-s", "bowtie2-build-s"}));
    QCOMPARE(ExternalTools::info(ExternalTools::Tool::Primer3).dirs, QStringList({"primer3_config"}));
#if defined(Q_OS_WIN)
    QCOMPARE(ExternalTools::platformKey(), QString("windows-x86_64"));
#elif defined(Q_OS_MACOS)
    QCOMPARE(ExternalTools::platformKey(), QString("macos-universal"));
#else
    QCOMPARE(ExternalTools::platformKey().isEmpty(), QSysInfo::currentCpuArchitecture() != "x86_64");
    // Только системные curl и tar, не из PATH.
    const ExternalTools::Programs sys = ExternalTools::systemPrograms();
    QVERIFY(sys.curl.isEmpty() || sys.curl == "/usr/bin/curl" || sys.curl == "/bin/curl");
    QVERIFY(sys.tar.isEmpty() || sys.tar == "/usr/bin/tar" || sys.tar == "/bin/tar");
#endif
    QCOMPARE(ExternalTools::canDownload(), !ExternalTools::platformKey().isEmpty());
    // каталог загрузки — сразу после каталога, выбранного вручную
    QCOMPARE(Bowtie2::searchDirs("/chosen").value(1), QDir(AppPaths::dataDir()).filePath("bowtie2"));
    QCOMPARE(ExternalTools::installDir(ExternalTools::Tool::Minimap2), QDir(AppPaths::dataDir()).filePath("minimap2"));
  }

  void testParsePluginsManifest() {
    const QString sha(64, 'a');
    auto manifest = [&](const QString &release, const QString &file, const QString &hash) {
      return QString(R"({"format": 1, "release": "%1", "plugins": [
        {"id": "minimap2", "name": "minimap2", "version": "2.31", "license": "MIT",
         "packages": {"linux-x86_64": {"file": "%2", "sha256": "%3", "size": 187478}}},
        {"id": "bowtie2", "name": "Bowtie 2", "version": "2.5.5", "license": "GPL-3.0-or-later",
         "packages": {"windows-x86_64": {"file": "bowtie2-2.5.5-windows-x86_64.zip", "sha256": "%3", "size": 5}}}]})")
          .arg(release, file, hash).toUtf8();
    };
    ExternalTools::Package p;
    QString err;
    QVERIFY2(ExternalTools::parseManifest(manifest("2026.12", "minimap2-2.31-linux-x86_64.tar.gz", sha),
                                          ExternalTools::Tool::Minimap2, "linux-x86_64", &p, &err), qPrintable(err));
    QCOMPARE(p.version, QString("2.31"));
    QCOMPARE(p.license, QString("MIT"));
    QCOMPARE(p.size, qint64(187478));
    QCOMPARE(p.sha256, sha);
    // адрес собирается из имён выпуска и файла, только в репозитории ChromaZ-plugins
    QCOMPARE(p.url, QString("https://github.com/zajakin/ChromaZ-plugins/releases/download/2026.12/"
                            "minimap2-2.31-linux-x86_64.tar.gz"));
    QVERIFY(ExternalTools::parseManifest(manifest("2026.12", "x.tar.gz", sha), ExternalTools::Tool::Bowtie2,
                                         "windows-x86_64", &p, &err));
    QVERIFY(p.url.endsWith("/2026.12/bowtie2-2.5.5-windows-x86_64.zip"));
    // нет пакета для системы, нет программы, чужие имена и хэши, неизвестный формат
    QVERIFY(!ExternalTools::parseManifest(manifest("2026.12", "x.tar.gz", sha), ExternalTools::Tool::Minimap2,
                                          "macos-universal", &p, &err));
    QVERIFY2(err.contains("no minimap2 package"), qPrintable(err));
    QVERIFY(!ExternalTools::parseManifest(manifest("2026.12", "x.tar.gz", sha), ExternalTools::Tool::Primer3,
                                          "linux-x86_64", &p, &err));
    QVERIFY(!ExternalTools::parseManifest(manifest("2026.12", "../../evil.tar.gz", sha), ExternalTools::Tool::Minimap2,
                                          "linux-x86_64", &p, &err));
    QVERIFY(!ExternalTools::parseManifest(manifest("2026.12", "a/b.tar.gz", sha), ExternalTools::Tool::Minimap2,
                                          "linux-x86_64", &p, &err));
    QVERIFY(!ExternalTools::parseManifest(manifest("../tag", "x.tar.gz", sha), ExternalTools::Tool::Minimap2,
                                          "linux-x86_64", &p, &err));
    QVERIFY(!ExternalTools::parseManifest(manifest("2026.12", "x.tar.gz", "abc"), ExternalTools::Tool::Minimap2,
                                          "linux-x86_64", &p, &err));
    QVERIFY(!ExternalTools::parseManifest(QByteArray(R"({"format": 2, "release": "x", "plugins": []})"),
                                          ExternalTools::Tool::Minimap2, "linux-x86_64", &p, &err));
    QVERIFY2(err.contains("newer version of ChromaZ"), qPrintable(err));
    QVERIFY(!ExternalTools::parseManifest("not json", ExternalTools::Tool::Minimap2, "linux-x86_64", &p, &err));
  }

  void testSha256OfFile() {
    QTemporaryDir dir;
    const QString path = writeTemp(dir, "abc.txt", "abc");
    QCOMPARE(ExternalTools::sha256OfFile(path), QString("ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
    QString err;
    QVERIFY(ExternalTools::sha256OfFile(dir.filePath("missing"), &err).isEmpty());
    QVERIFY(!err.isEmpty());
  }

  void testPlacePlugin() {
    QTemporaryDir dir;
    auto put = [&dir](const QString &name) {
      QDir(dir.path()).mkpath(QFileInfo(name).path());
      return writeTemp(dir, name, "x");
    };
#ifdef Q_OS_WIN
    const QString exe = ".exe";
#else
    const QString exe;
#endif
    // Архив плагина: верхний каталог <id>/ с программами, лицензиями и каталогом параметров.
    for (const QString &f : {"extracted/primer3/primer3_core" + exe, QString("extracted/primer3/LICENSE.txt"),
                             QString("extracted/primer3/primer3_config/stack.ds"),
                             QString("extracted/primer3/primer3_config/interpretations/stack_i.ds")})
      QVERIFY(!put(f).isEmpty());
    QVERIFY(!put("installed/old-file.txt").isEmpty());   // прежнее содержимое заменяется
    QString err;
    QVERIFY2(ExternalTools::placePlugin(dir.filePath("extracted"), ExternalTools::Tool::Primer3, dir.filePath("installed"), &err),
             qPrintable(err));
    QVERIFY(QFileInfo(dir.filePath("installed/primer3_core" + exe)).isFile());
    QVERIFY(QFileInfo(dir.filePath("installed/LICENSE.txt")).isFile());
    QVERIFY(QFileInfo(dir.filePath("installed/primer3_config/interpretations/stack_i.ds")).isFile());
    QVERIFY(!QFileInfo::exists(dir.filePath("installed/old-file.txt")));
#ifndef Q_OS_WIN
    QVERIFY(QFileInfo(dir.filePath("installed/primer3_core")).isExecutable());
#endif
    // без обязательной программы или каталога — ничего не кладётся
    QVERIFY(!ExternalTools::placePlugin(dir.filePath("extracted"), ExternalTools::Tool::Bowtie2, dir.filePath("bt"), &err));
    QVERIFY2(err.contains("bowtie2/bowtie2-align-s"), qPrintable(err));
    QVERIFY(!QDir(dir.filePath("bt")).exists());
    QVERIFY(QDir(dir.filePath("extracted/primer3/primer3_config")).removeRecursively());
    QVERIFY(!ExternalTools::placePlugin(dir.filePath("extracted"), ExternalTools::Tool::Primer3, dir.filePath("p3"), &err));
    QVERIFY2(err.contains("primer3/primer3_config"), qPrintable(err));
  }

  void testInstallWithStandInPrograms() {
#ifdef Q_OS_WIN
    QSKIP("uses shell scripts in place of curl.exe and tar.exe");
#else
    QTemporaryDir dir;
    // «curl» пишет известные байты в файл после --output; «tar» создаёт дерево архива в каталоге после -C.
    auto script = [&](const QString &name, const QByteArray &body) {
      const QString path = writeTemp(dir, name, "#!/bin/sh\n" + body);
      QFile::setPermissions(path, QFile::permissions(path) | QFileDevice::ExeOwner);
      return path;
    };
    const ExternalTools::Programs fake{
        script("curl", "while [ $# -gt 0 ]; do if [ \"$1\" = --output ]; then out=\"$2\"; shift; fi; shift; done\n"
                       "printf 'archive-bytes' > \"$out\"\n"),
        script("tar", "while [ $# -gt 0 ]; do if [ \"$1\" = -C ]; then dest=\"$2\"; shift; fi; shift; done\n"
                      "mkdir -p \"$dest/bowtie2\" && echo a > \"$dest/bowtie2/bowtie2-align-s\" && "
                      "echo b > \"$dest/bowtie2/bowtie2-build-s\" && echo l > \"$dest/bowtie2/LICENSE.txt\"\n")};
    ExternalTools::Package p;
    p.release = "2026.12";
    p.version = "2.5.5";
    p.file = "bowtie2-2.5.5-linux-x86_64.tar.gz";
    p.url = "https://github.com/zajakin/ChromaZ-plugins/releases/download/2026.12/" + p.file;
    p.size = 13;
    p.sha256 = QString::fromLatin1(QCryptographicHash::hash("archive-bytes", QCryptographicHash::Sha256).toHex());
    std::atomic<bool> cancel{false};
    QStringList stages;
    QString err;
    QVERIFY2(ExternalTools::install(ExternalTools::Tool::Bowtie2, p, dir.filePath("bowtie2"), fake, cancel,
                                    [&](const QString &s) { stages << s; }, &err), qPrintable(err));
    QStringList got = QDir(dir.filePath("bowtie2")).entryList(QDir::Files);
    got.sort();
    QCOMPARE(got, QStringList({"LICENSE.txt", "bowtie2-align-s", "bowtie2-build-s"}));
    QVERIFY(QFileInfo(dir.filePath("bowtie2/bowtie2-align-s")).isExecutable());
    QCOMPARE(stages.size(), 3);              // загрузка, проверка, распаковка
    QVERIFY(ExternalTools::locate(ExternalTools::Tool::Bowtie2, dir.filePath("bowtie2")).found);

    p.sha256 = QString(64, '0');             // хэш не совпал — ничего не устанавливается
    QVERIFY(!ExternalTools::install(ExternalTools::Tool::Bowtie2, p, dir.filePath("bad"), fake, cancel, {}, &err));
    QVERIFY2(err.contains("SHA-256"), qPrintable(err));
    QVERIFY(!QDir(dir.filePath("bad")).exists());
    QVERIFY(!ExternalTools::install(ExternalTools::Tool::Bowtie2, p, dir.filePath("bad"), ExternalTools::Programs{}, cancel, {}, &err));
    QVERIFY2(err.contains("curl and tar"), qPrintable(err));
    QByteArray json;
    QVERIFY(!ExternalTools::fetchManifest(ExternalTools::Programs{}, cancel, &json, &err));
    QVERIFY2(err.contains("curl and tar"), qPrintable(err));
    p.url = "http://example.org/x.zip";      // только https
    QVERIFY(!ExternalTools::install(ExternalTools::Tool::Bowtie2, p, dir.filePath("bad"), fake, cancel, {}, &err));
    QVERIFY2(err.contains("https"), qPrintable(err));
#endif
  }

  // Настоящие плагины последнего выпуска ChromaZ-plugins для этой системы: загрузка системными curl и
  // tar, поиск, версия и запуск программ тем же кодом, что в окне. Каталог плагинов и временный
  // каталог — с пробелом и кириллицей (профиль Windows вида C:\Users\Павел). Нужна сеть, поэтому —
  // только при CHROMAZ_NETWORK_TESTS=1 (так в CI на Windows, macOS и Ubuntu).
  void testPluginsFromGitHub() {
    if (qEnvironmentVariable("CHROMAZ_NETWORK_TESTS") != QLatin1String("1"))
      QSKIP("downloads the plugins from GitHub: set CHROMAZ_NETWORK_TESTS=1");
    if (!ExternalTools::canDownload()) QSKIP("no plugins for this system");
    const ExternalTools::Programs programs = ExternalTools::systemPrograms();
    if (!QFileInfo(programs.curl).isFile() || !QFileInfo(programs.tar).isFile()) QSKIP("no system curl or tar");
    QTemporaryDir base;
    QVERIFY(base.isValid());
    const QString root = QDir(base.path()).filePath(QString::fromUtf8("Павел ü"));
    QVERIFY(QDir().mkpath(QDir(root).filePath("tmp")));
    const TempDirOverride tempDir(QDir(root).filePath("tmp"));
    if (QDir(QDir::tempPath()) != QDir(QDir(root).filePath("tmp")))
      qWarning("the temporary folder could not be moved: %s", qPrintable(QDir::tempPath()));

    std::atomic<bool> cancel{false};
    QByteArray json;
    QString err;
    QVERIFY2(ExternalTools::fetchManifest(programs, cancel, &json, &err), qPrintable(err));
    std::map<ExternalTools::Tool, ExternalTools::Located> found;
    for (ExternalTools::Tool t : ExternalTools::supported()) {
      ExternalTools::Package p;
      QVERIFY2(ExternalTools::parseManifest(json, t, ExternalTools::platformKey(), &p, &err), qPrintable(err));
      const QString dir = QDir(root).filePath(ExternalTools::info(t).id);
      QStringList stages;
      QVERIFY2(ExternalTools::install(t, p, dir, programs, cancel, [&](const QString &s) { stages << s; }, &err),
               qPrintable(p.file + ": " + err));
      QCOMPARE(stages.size(), 3);              // загрузка, проверка, распаковка
      const ExternalTools::Located l = ExternalTools::locate(t, dir);
      QVERIFY2(l.found && QDir(l.dir) == QDir(dir), qPrintable(p.file));
      const QString v = ExternalTools::version(t, l);
      QVERIFY2(v.startsWith(p.version), qPrintable(p.file + ": version " + v));
      found[t] = l;
    }

    // Bowtie 2 и minimap2 — как при выборе алгоритма в окне: прямой рид, обратный и чужой.
    const QString ref = randomDna(41, 3000);
    const QString fwd = ref.mid(500, 700), rev = Ab1Parser::reverseComplement(ref.mid(1800, 600));
    for (AlignmentAlgorithm algo : {AlignmentAlgorithm::Bowtie2, AlignmentAlgorithm::Minimap2}) {
      AlignJobInput in;
      in.algo = algo;
      in.reference = ref;
      in.threads = 2;
      if (algo == AlignmentAlgorithm::Bowtie2) {
        in.bowtie2Align = found[ExternalTools::Tool::Bowtie2].paths.value(0);
        in.bowtie2Build = found[ExternalTools::Tool::Bowtie2].paths.value(1);
      } else {
        in.minimap2 = found[ExternalTools::Tool::Minimap2].paths.value(0);
      }
      for (const QString &r : {fwd, rev, randomDna(57, 600)}) in.tracks.push_back({r, false, false, {}});
      const AlignJobOutput out = runAlignJob(in, cancel);
      QVERIFY2(out.error.isEmpty(), qPrintable(out.error));
      QVERIFY2(out.info.contains("2 aligned, 1 not aligned"), qPrintable(out.info));
      QVERIFY(!out.tracks[0].isRC && out.tracks[0].identity > 99.0);
      QVERIFY(out.tracks[1].isRC && out.tracks[1].identity > 99.0);
      QVERIFY(out.tracks[2].unaligned);
    }

    // Primer3: пара праймеров вокруг цели, параметры — из primer3_config плагина.
    const ExternalTools::Located &p3 = found[ExternalTools::Tool::Primer3];
    const Primer3::Tool tool{p3.paths.value(0), p3.configDir};
    QVERIFY(tool.found());
    Primer3::Common c;
    c.name = "plugin";
    c.templ = randomDna(600, 600);
    std::vector<Primer3::Record> out;
    QVERIFY2(Primer3::run(tool, {Primer3::pcrTags(c, 250, 100, 0, 0, 5)}, cancel, &out, &err), qPrintable(err));
    QCOMPARE(out.size(), size_t(1));
    QVERIFY2(out[0].error.isEmpty(), qPrintable(out[0].error));
    QVERIFY2(!out[0].pairs.empty(), qPrintable(out[0].explain.join("; ")));
  }

  // ---------- minimap2 и большие наборы ридов ----------
  void testMinimap2VersionAndPresets() {
    QCOMPARE(Minimap2::parseVersion("2.31-r1302"), QString("2.31-r1302"));
    QCOMPARE(Minimap2::parseVersion("2.27-r1193\n"), QString("2.27-r1193"));
    QVERIFY(Minimap2::parseVersion("minimap2: command not found").isEmpty());
    QVERIFY(Minimap2::versionAtLeast("2.27-r1193", 2, 19) && Minimap2::versionAtLeast("2.27-r1193", 2, 27));
    QVERIFY(!Minimap2::versionAtLeast("2.26-r1175", 2, 27));    // lr:hq — с 2.27
    QVERIFY(!Minimap2::versionAtLeast("2.18-r1015", 2, 19));    // старше 2.19 — не подходит
    QVERIFY(Minimap2::versionAtLeast("3.0", 2, 27));
    QVERIFY(!Minimap2::versionAtLeast(QString(), 2, 19));
    QCOMPARE(Minimap2::defaultPreset(), QString("map-ont"));
    QVERIFY(Minimap2::isValidPreset("lr:hq") && Minimap2::isValidPreset("sr") && !Minimap2::isValidPreset("asm5"));
    QCOMPARE(Minimap2::searchDirs("/chosen").value(0), QString("/chosen"));
  }

  void testReadSelection() {
    const std::vector<bool> a = ReadSelection::random(5000, 500), b = ReadSelection::random(5000, 500);
    QVERIFY(a == b);                                             // фиксированное зерно
    QCOMPARE(static_cast<int>(std::count(a.begin(), a.end(), true)), 500);
    QVERIFY(ReadSelection::random(5000, 500, 7) != a);
    const std::vector<bool> few = ReadSelection::random(10, 50);
    QCOMPARE(static_cast<int>(std::count(few.begin(), few.end(), true)), 10);
    const std::vector<int> lengths = {5, 9, 9, 1, 9, 3};
    QVERIFY(ReadSelection::longest(lengths, 2) == (std::vector<bool>{false, true, true, false, false, false}));
    QCOMPARE(ReadSelection::estimatedBytes(lengths), qint64(360));
  }

  void testParseSelectedRecords() {
    QTemporaryDir dir;
    QByteArray fq;
    for (int i = 0; i < 5000; ++i) {
      const QByteArray seq = randomDna(1000 + static_cast<unsigned>(i), 20 + i % 50).toLatin1();
      fq += "@read" + QByteArray::number(i) + " comment\n" + seq + "\n+\n" + QByteArray(seq.size(), 'I') + "\n";
    }
    fq += "@empty\n\n+\n\n";                 // запись без оснований не считается
    const QString fqPath = writeTemp(dir, "big.fastq", fq);
    const std::vector<int> lengths = SequenceFileParser::recordLengthsFastq(fqPath);
    QCOMPARE(static_cast<int>(lengths.size()), 5000);
    QCOMPARE(lengths[7], 27);
    const auto recs = SequenceFileParser::parseFastq(fqPath, ReadSelection::longest(lengths, 100));
    QCOMPARE(static_cast<int>(recs.size()), 100);
    for (const auto &r : recs) QCOMPARE(r.data.sequence.length(), 69);   // самые длинные: i % 50 == 49
    QCOMPARE(recs.front().name, QString("read49"));                     // порядок файла
    QCOMPARE(recs.back().name, QString("read4999"));
    QCOMPARE(SequenceFileParser::parseFastq(fqPath).size(), size_t(5000));

    // FASTA: та же нумерация (пустая запись «b» не считается, «d» из одного '-' — запись без оснований)
    const QString faPath = writeTemp(dir, "x.fasta", ">a\nACGT\n>b\n\n>c\nAC\nGT\nAA\n>d\n-\n");
    QVERIFY(SequenceFileParser::recordLengthsFastaOrGb(faPath) == (std::vector<int>{4, 6, 0}));
    const auto sel = SequenceFileParser::parseFastaOrGbRecords(faPath, {false, true, false});
    QCOMPARE(sel.size(), size_t(1));
    QCOMPARE(sel[0].name, QString("c"));
    QCOMPARE(sel[0].data.sequence, QString("ACGTAA"));
  }

  void testMinimap2AlignJob() {
    const QString mm2 = Minimap2::locate();
    if (mm2.isEmpty()) QSKIP("minimap2 is not installed");
    const QString ref = randomDna(31, 4000);
    QString frag = ref.mid(300, 800);                  // 2 замены, вставка 3 п.н., делеция 5 п.н.
    frag[100] = frag[100] == QLatin1Char('A') ? QLatin1Char('C') : QLatin1Char('A');
    frag[500] = frag[500] == QLatin1Char('G') ? QLatin1Char('T') : QLatin1Char('G');
    frag.insert(300, "GGG");
    frag.remove(600, 5);
    const QString rcFrag = Ab1Parser::reverseComplement(ref.mid(1200, 700));
    const QString over = ref.mid(3600) + randomDna(77, 60);             // короткий рид: свисающий конец остаётся
    const QString rnd = randomDna(55, 600);
    const QString del200 = ref.mid(2000, 300) + ref.mid(2500, 300);      // делеция 200 п.н.
    const QString longRead = ref.mid(1500) + randomDna(91, 500);         // 3000 оснований, 500 — за концом референса
    AlignJobInput in;
    in.algo = AlignmentAlgorithm::Minimap2;
    in.reference = ref;
    in.minimap2 = mm2;
    const QString reads[6] = {frag, rcFrag, over, rnd, del200, longRead};
    for (const QString &r : reads) in.tracks.push_back({r, false, false, {}});
    std::atomic<bool> cancel{false};
    const AlignJobOutput out = runAlignJob(in, cancel);
    QVERIFY2(out.error.isEmpty(), qPrintable(out.error));
    QVERIFY2(out.info.startsWith("minimap2 (map-ont): 5 aligned, 1 not aligned") &&
             out.info.contains("1 long read(s) clipped"), qPrintable(out.info));
    for (int i = 0; i < 5; ++i) {
      const AlignJobTrackOut &o = out.tracks[static_cast<size_t>(i)];
      QCOMPARE(o.alignedRef.length(), o.alignedRead.length());
      QCOMPARE(withoutGaps(o.alignedRef), ref);
      QCOMPARE(withoutGaps(o.alignedRead), o.isRC ? Ab1Parser::reverseComplement(reads[i]) : reads[i]);
    }
    QVERIFY(!out.tracks[0].isRC && out.tracks[0].identity > 95.0);
    QVERIFY(out.tracks[1].isRC && out.tracks[1].identity > 95.0);
    QVERIFY(out.tracks[2].alignedRef.endsWith(QString(60, QLatin1Char('-'))) && out.tracks[2].clippedBases == 0);
    QVERIFY(out.tracks[3].unaligned);
    QVERIFY(out.tracks[4].alignedRead.contains(QString(200, QLatin1Char('-'))));   // делеция — гэп в риде
    const AlignJobTrackOut &lr = out.tracks[5];                                     // длинный рид: конец отрезан
    QCOMPARE(lr.trimLeft, 0);
    QCOMPARE(lr.trimRight, 500);
    QCOMPARE(lr.clippedBases, 500);
    QCOMPARE(withoutGaps(lr.alignedRef), ref);
    QVERIFY(!lr.alignedRef.endsWith(QLatin1Char('-')));                            // колонок за краем нет
    QCOMPARE(withoutGaps(lr.alignedRead), longRead.left(2500));
    QVERIFY(lr.identity > 95.0);
  }

  void testExternalJobErrors() {
    AlignJobInput in;
    in.algo = AlignmentAlgorithm::Bowtie2;
    in.tracks.push_back({randomDna(5, 300), false, false, {}});
    std::atomic<bool> cancel{false};
    AlignJobOutput out = runAlignJob(in, cancel);
    QVERIFY2(out.error.contains("reference"), qPrintable(out.error));   // без референса — понятная ошибка
    in.reference = randomDna(6, 1000);
    out = runAlignJob(in, cancel);                                     // пути к программам не заданы
    QVERIFY2(out.error.contains("not found"), qPrintable(out.error));
    QVERIFY(!out.cancelled);
  }

  void testCliAlgorithmNames() {
    QCOMPARE(Cli::parseAlgorithm("cap3"), 0);
    QCOMPARE(Cli::parseAlgorithm("overlap"), 0);
    QCOMPARE(Cli::parseAlgorithm("Seed"), 4);
    QCOMPARE(Cli::parseAlgorithm("blast"), 4);
    QCOMPARE(Cli::parseAlgorithm(" Clustal "), 7);
    QCOMPARE(Cli::parseAlgorithm("bowtie2"), 8);
    QCOMPARE(Cli::parseAlgorithm("BT2"), 8);
    QCOMPARE(Cli::parseAlgorithm("minimap2"), 9);
    QCOMPARE(Cli::parseAlgorithm("mm2"), 9);
    QCOMPARE(Cli::parseAlgorithm("9"), 9);
    QCOMPARE(Cli::parseAlgorithm("10"), -1);
    QCOMPARE(Cli::parseAlgorithm("-1"), -1);
    QCOMPARE(Cli::parseAlgorithm("bowtie"), -1);
    QVERIFY(isExternalAlgorithm(AlignmentAlgorithm::Bowtie2) && isExternalAlgorithm(AlignmentAlgorithm::Minimap2));
    QVERIFY(!isExternalAlgorithm(AlignmentAlgorithm::InternalClustal));
    QVERIFY(estimateAlignmentBytes(AlignmentAlgorithm::Bowtie2, 1000000, 1000) == 0.0);   // память — у программы
  }

  void testCliRegion() {
    int s = 0, e = 0;
    QVERIFY(Cli::parseRegion("16024-16569", s, e));
    QCOMPARE(s, 16024); QCOMPARE(e, 16569);
    QVERIFY(Cli::parseRegion(" 5 .. 5 ", s, e));
    QCOMPARE(s, 5); QCOMPARE(e, 5);
    QVERIFY(Cli::parseRegion(QString::fromUtf8("100–200"), s, e));   // длинное тире
    QVERIFY(Cli::parseRegion("1:9", s, e));
    QCOMPARE(e, 9);
    for (const char *bad : {"", "100", "200-100", "0-10", "-5-10", "a-b", "1-2-3", "1 2"}) {
      s = e = -7;
      QVERIFY2(!Cli::parseRegion(bad, s, e), bad);
      QCOMPARE(s, -7);                       // при ошибке значения не меняются
    }
  }

  // ---------- общие модули этапа 5 (шаг 6.2) ----------
  void testGeneticCodeCodons() {
    using GeneticCode::translateCodon;
    QCOMPARE(translateCodon("ATG", 0), QChar('M'));
    QCOMPARE(translateCodon("atg", 0), QChar('M'));        // регистр не важен
    QCOMPARE(translateCodon("TTT", 0), QChar('F'));
    QCOMPARE(translateCodon("GGG", 0), QChar('G'));
    for (const char *stop : {"TAA", "TAG", "TGA"}) QCOMPARE(translateCodon(stop, 0), QChar('*'));
    // Митохондриальная таблица позвоночных: TGA — Trp, AGA/AGG — стоп, ATA — Met.
    QCOMPARE(translateCodon("TGA", 1), QChar('W'));
    QCOMPARE(translateCodon("AGA", 1), QChar('*'));
    QCOMPARE(translateCodon("AGG", 1), QChar('*'));
    QCOMPARE(translateCodon("ATA", 1), QChar('M'));
    QCOMPARE(translateCodon("AGA", 0), QChar('R'));
    QCOMPARE(translateCodon("ATA", 0), QChar('I'));
    // Бактериальная таблица переводит так же, как стандартная.
    const QString bases = "TCAG";
    int same = 0, mitoDiff = 0;
    for (QChar a : bases) for (QChar b : bases) for (QChar c : bases) {
      const QString codon = QString(a) + b + c;
      if (translateCodon(codon, 2) == translateCodon(codon, 0)) ++same;
      if (translateCodon(codon, 1) != translateCodon(codon, 0)) ++mitoDiff;
    }
    QCOMPARE(same, 64);
    QCOMPARE(mitoDiff, 4);
    for (const char *bad : {"ANG", "A-G", "A G", "AT", "ATGA", "RTG", ""}) QCOMPARE(translateCodon(bad, 0), QChar(' '));
    QCOMPARE(translateCodon("ATG", 7), QChar('M'));        // неизвестная таблица — стандартная
  }

  void testGeneticCodeTranslate() {
    QCOMPARE(GeneticCode::translate("ATGAAATAG", 0, 0), QString("MK*"));
    QCOMPARE(GeneticCode::translate("ATGAAATAGC", 1, 0), QString("*NS"));   // рамка +2: TGA AAT AGC
    QCOMPARE(GeneticCode::translate("ATGNNNAA", 0, 0), QString("MX"));      // N — X, неполный кодон отброшен
    QCOMPARE(GeneticCode::translate("AT", 0, 0), QString());
    // Строка рамок: буква — в колонке среднего основания кодона, гэпы пропускаются.
    QCOMPARE(GeneticCode::alignedFrameLine("AT-GAAA", 0, 0), QString(" M   K "));
    QCOMPARE(GeneticCode::alignedFrameLine("CAT", 3, 0), QString(" M "));    // рамка −1: обратный комплемент ATG
    QCOMPARE(GeneticCode::alignedFrameLine("ATG", 1, 0), QString("   "));    // рамка +2: кодона нет
    QCOMPARE(GeneticCode::alignedFrameLine("", 0, 0), QString());
    // Стартовые кодоны.
    QCOMPARE(GeneticCode::startCodons(0), QStringList({"ATG"}));
    QCOMPARE(GeneticCode::startCodons(1), QStringList({"ATT", "ATC", "ATA", "ATG", "GTG"}));   // NCBI 2
    QCOMPARE(GeneticCode::startCodons(2).size(), 7);
    QVERIFY(GeneticCode::isStartCodon("gtg", 2));
    QVERIFY(!GeneticCode::isStartCodon("GTG", 0));
    QVERIFY(GeneticCode::isStartCodon("ATG", 1));
    QVERIFY(GeneticCode::isStartCodon("ata", 1));
    QVERIFY(!GeneticCode::isStartCodon("TTG", 1));
  }

  void testProteinProps() {
    QCOMPARE(ProteinProps::residueMass('A'), 71.08);       // M17
    QCOMPARE(ProteinProps::residueMass('w'), 186.21);
    QCOMPARE(ProteinProps::residueMass('X'), 0.0);
    QCOMPARE(ProteinProps::molecularWeight(QString()), 0.0);
    QVERIFY(qAbs(ProteinProps::molecularWeight("G") - (57.05 + 18.015)) < 1e-9);
    QVERIFY(qAbs(ProteinProps::molecularWeight("GA") - (57.05 + 71.08 + 18.015)) < 1e-9);
    QCOMPARE(ProteinProps::kyteDoolittle('I'), 4.5);
    QCOMPARE(ProteinProps::kyteDoolittle('r'), -4.5);
    QCOMPARE(ProteinProps::kyteDoolittle('*'), 0.0);
  }

  void testRestrictionParse() {
    RestEnzyme e;
    QVERIFY(Restriction::parseRebaseLine("EcoRI    G^AATTC", e));
    QCOMPARE(e.name, QString("EcoRI"));
    QCOMPARE(e.motif, QString("GAATTC"));
    QCOMPARE(e.cutIdx, 1);
    QVERIFY(e.enabled);
    QVERIFY(Restriction::parseRebaseLine("  BsaI GGTCTC(1/5) ", e));   // тип IIS: разрез через 1 после сайта
    QCOMPARE(e.motif, QString("GGTCTC"));
    QCOMPARE(e.cutIdx, 7);
    QVERIFY(Restriction::parseRebaseLine("Two Words gatc", e));       // имя из нескольких слов, без знака разреза
    QCOMPARE(e.name, QString("Two Words"));
    QCOMPARE(e.motif, QString("GATC"));
    QCOMPARE(e.cutIdx, 2);                                             // середина сайта
    QVERIFY(Restriction::parseRebaseLine("HinfI G^ANTC", e));
    QCOMPARE(e.motif, QString("GANTC"));
    e.name = "unchanged";
    for (const char *bad : {"", "# comment G^AATTC", "REBASE version 507", "Copyright (c) Dr. Richard Roberts",
                            "Short GA", "Bad GAXTC", "OnlyName", "..", "=-=-="}) {
      QVERIFY2(!Restriction::parseRebaseLine(bad, e), bad);
    }
    QCOMPARE(e.name, QString("unchanged"));                           // при отказе запись не меняется
  }

  void testRestrictionSites() {
    QVERIFY(Restriction::matchIupac('a', 'R'));
    QVERIFY(!Restriction::matchIupac('C', 'R'));
    QVERIFY(Restriction::matchIupac('T', 'N'));
    QVERIFY(Restriction::matchIupac('g', 'g'));
    QVERIFY(Restriction::matchIupac('-', 'N'));                       // N подходит под любой символ (как прежде)
    RestEnzyme ecoRI{"EcoRI", "GAATTC", 1, true};
    const QString seq = "GAATTCAAGAATTCTT";
    QCOMPARE(Restriction::siteStarts(ecoRI, seq), std::vector<int>({0, 8}));
    QCOMPARE(Restriction::cutPositions(ecoRI, seq), std::vector<int>({1, 9}));
    RestEnzyme atStart{"Edge", "GAATTC", 0, true};                    // разрез на краю — не разрез
    QCOMPARE(Restriction::cutPositions(atStart, seq), std::vector<int>({8}));
    QVERIFY(Restriction::siteStarts(ecoRI, "GAAT").empty());
    // Записи с одним именем объединяются, повторы позиций убираются, нережущие ферменты пропускаются.
    std::vector<RestEnzyme> list = {
        {"Zeta", "AAGCTT", 1, false}, {"Dual", "GGATCC", 1, false}, {"Dual", "AAGCTT", 1, true},
        {"Dual", "GGATCC", 1, false}, {"None", "CCCGGG", 3, true}};
    const QString s2 = "AAGCTTGGGGATCCAA";
    const auto byName = Restriction::cutsByName(list, s2);
    QCOMPARE(byName.size(), size_t(2));
    QCOMPARE(byName[0].name, QString("Dual"));
    QCOMPARE(byName[0].motif, QString("GGATCC"));                     // мотив первой записи
    QCOMPARE(byName[0].cuts, std::vector<int>({1, 9}));
    QVERIFY(byName[0].enabled);                                       // хотя бы одна запись включена
    QCOMPARE(byName[1].name, QString("Zeta"));
    QVERIFY(!byName[1].enabled);
  }

  void testEnzymeSiteCounts() {
    // Подборки ферментов (шаг 6.11): число разрезов по имени и длина сайта без N.
    std::vector<RestEnzyme> list = {{"EcoRI", "GAATTC", 1, true}, {"BamHI", "GGATCC", 1, true},
                                    {"HindIII", "AAGCTT", 1, true}, {"BglI", "GCCNNNNNGGC", 7, true}};
    const QString seq = "TTGAATTCAAAAGGATCCAAAAGGATCCAAAAGCCAAAAAGGCTT";
    std::map<QString, int> count;
    for (const auto &ec : Restriction::cutsByName(list, seq)) count[ec.name] = static_cast<int>(ec.cuts.size());
    QCOMPARE(count["EcoRI"], 1);       // уникальный
    QCOMPARE(count["BamHI"], 2);       // два разреза
    QCOMPARE(count.count("HindIII"), size_t(0));   // не режет
    QCOMPARE(count["BglI"], 1);
    QCOMPARE(Restriction::specificSiteLength("GCCNNNNNGGC"), 6);
    QCOMPARE(Restriction::specificSiteLength("GATC"), 4);
    QCOMPARE(Restriction::specificSiteLength("GANTC"), 4);
  }

  void testSeqCoords() {
    SeqCoords sc;
    QVERIFY(!sc.isFor(""));
    sc.build("A-C G");                       // ' ' (удалённое основание) — тоже гэп
    QVERIFY(sc.isFor("A-C G"));
    QVERIFY(!sc.isFor("A-CGG"));
    QCOMPARE(sc.ungapped, QString("ACG"));
    QCOMPARE(sc.length(), 3);
    QCOMPARE(sc.posAtCol, std::vector<int>({1, 1, 2, 2, 3}));
    QCOMPARE(sc.posAt(-1), 0);
    QCOMPARE(sc.posAt(1), 1);                // гэп — позиция основания левее
    QCOMPARE(sc.posAt(99), 3);               // правее строки — последняя позиция
    QCOMPARE(sc.colOf(1), 0);
    QCOMPARE(sc.colOf(3), 4);
    QCOMPARE(sc.colOf(0), -1);
    QCOMPARE(sc.colOf(4), -1);
    QCOMPARE(sc.ungappedRange(1, 3), std::make_pair(1, 2));   // колонки 1–3: только C
    QCOMPARE(sc.ungappedRange(3, 1), std::make_pair(1, 2));
    QCOMPARE(sc.ungappedRange(1, 1), std::make_pair(1, 1));   // только гэп — пусто
    SeqCoords lead;
    lead.build("--AC");
    QCOMPARE(lead.posAt(0), 0);              // левее первого основания
    QCOMPARE(lead.posAt(2), 1);
    SeqCoords empty;
    empty.build("");
    QCOMPARE(empty.posAt(0), 0);
    QCOMPARE(empty.colOf(1), -1);
  }

  // ---------- консенсус с учётом качества (шаг 6.3) ----------
  void testGcWindow() {
    // GC в окне: 50 % на чередовании, 100 % и 0 % на однородных участках, края — окно сдвигается.
    QString s = QString(100, 'A') + QString(100, 'G');
    const std::vector<float> g = gcWindow(s, 50);
    QCOMPARE(g.size(), size_t(200));
    QCOMPARE(g[10], 0.0f);
    QCOMPARE(g[190], 100.0f);
    QCOMPARE(g[100], 50.0f);   // окно [75, 125): 25 A и 25 G
    QCOMPARE(g[0], 0.0f);
    const std::vector<float> n = gcWindow("NNNNACGT", 4);
    QCOMPARE(n[0], -1.0f);     // только N в окне
    QCOMPARE(gcWindow("ACGT", 50)[0], 50.0f);   // окно длиннее последовательности
    QVERIFY(gcWindow("", 50).empty());
  }

  void testColumnQualities() {
    const std::vector<int> q = {30, 20, 10, 5};
    // Удалённое основание (' ') занимает позицию в исходном риде, гэп — нет.
    QCOMPARE(columnQualities("A-C G", q, false), std::vector<int>({30, -1, 20, -1, 5}));
    QCOMPARE(columnQualities("A-C G", q, true), std::vector<int>({5, -1, 10, -1, 30}));   // обратная ориентация
    QCOMPARE(columnQualities("ACG", {40}, false), std::vector<int>({40, -1, -1}));        // нет данных — -1
    QCOMPARE(columnQualities("AC", {}, false), std::vector<int>({-1, -1}));
  }

  void testQualityConsensusVotes() {
    using CM = ConsensusMode;
    // Q40 против Q15: побеждает первое основание; в режиме большинства — N.
    ConsensusResult r = buildConsensus({"A", "C"}, {{40}, {15}}, 1, false, CM::QualityWeighted);
    QCOMPARE(r.consensus, QString("A"));
    QCOMPARE(r.quality, std::vector<int>({25}));
    QCOMPARE(r.snpColumns, std::vector<int>({0}));
    QCOMPARE(buildConsensus({"A", "C"}, {{40}, {15}}, 1, false, CM::Majority).consensus, QString("N"));
    // Равные Q — N или код IUPAC пары; разность меньше 10 — тоже.
    QCOMPARE(buildConsensus({"A", "G"}, {{30}, {30}}, 1, false, CM::QualityWeighted).consensus, QString("N"));
    QCOMPARE(buildConsensus({"A", "G"}, {{30}, {30}}, 1, true, CM::QualityWeighted).consensus, QString("R"));
    QCOMPARE(buildConsensus({"A", "G"}, {{30}, {21}}, 1, false, CM::QualityWeighted).consensus, QString("N"));
    QCOMPARE(buildConsensus({"A", "G"}, {{30}, {20}}, 1, false, CM::QualityWeighted).consensus, QString("A"));
    QCOMPARE(buildConsensus({"A", "G", "C"}, {{30}, {30}, {5}}, 1, true, CM::QualityWeighted).consensus, QString("N"));   // третья буква — не пара
    QCOMPARE(buildConsensus({"A", "G"}, {{30}, {30}}, 1, false, CM::QualityWeighted).quality, std::vector<int>({0}));    // N — качество 0
    // Без противоречия буква ставится при любом Q.
    ConsensusResult low = buildConsensus({"A"}, {{3}}, 1, false, CM::QualityWeighted);
    QCOMPARE(low.consensus, QString("A"));
    QCOMPARE(low.quality, std::vector<int>({3}));
    // N и коды IUPAC не голосуют.
    QCOMPARE(buildConsensus({"A", "N", "R"}, {{20}, {40}, {40}}, 1, false, CM::QualityWeighted).consensus, QString("A"));
    // Качество не больше 93.
    QCOMPARE(buildConsensus({"A", "A", "A"}, {{60}, {60}, {60}}, 1, false, CM::QualityWeighted).quality, std::vector<int>({93}));
  }

  void testQualityConsensusGaps() {
    using CM = ConsensusMode;
    // Гэп голосует весом min(Q соседних оснований своего рида): 35 > 15 — гэп побеждает…
    ConsensusResult g1 = buildConsensus({"ACA", "A-A"}, {{40, 15, 40}, {40, -1, 35}}, 3, false, CM::QualityWeighted);
    QCOMPARE(g1.consensus, QString("A-A"));
    QCOMPARE(g1.quality[1], 0);
    // …а 10 < 15 — остаётся буква, качество — разность с весом гэпа.
    ConsensusResult g2 = buildConsensus({"ACA", "A-A"}, {{40, 15, 40}, {10, -1, 35}}, 3, false, CM::QualityWeighted);
    QCOMPARE(g2.consensus, QString("ACA"));
    QCOMPARE(g2.quality, std::vector<int>({50, 5, 75}));
    QCOMPARE(buildConsensus({"ACA", "A-A"}, {}, 3, false, CM::Majority).consensus, QString("ACA"));   // при равенстве — буква
    // Удалённое основание (' ') голосует как гэп; поля за пределами рида не голосуют.
    QCOMPARE(buildConsensus({"ACA", "A A"}, {{40, 15, 40}, {40, -1, 35}}, 3, false, CM::QualityWeighted).consensus, QString("A-A"));
    QCOMPARE(buildConsensus({"ACGT", "--GT"}, {{5, 5, 5, 5}, {40, 40, 40, 40}}, 4, false, CM::QualityWeighted).consensus, QString("ACGT"));
    // Весь отрезок гэпов голосует весом соседей по краям отрезка.
    ConsensusResult run = buildConsensus({"AGGGA", "A---A"}, {{30, 10, 10, 10, 30}, {25, -1, -1, -1, 50}}, 5, false, CM::QualityWeighted);
    QCOMPARE(run.consensus, QString("A---A"));
  }

  void testQualityConsensusWithoutQualityIsMajority() {
    // Риды без данных о качестве (Q = 20 у всех) дают тот же результат, что режим большинства.
    std::mt19937 rng(5);
    const QString alphabet = "ACGTACGTACGTN- ";
    for (int k = 0; k < 1000; ++k) {
      const int n = 1 + static_cast<int>(rng() % 6), len = 1 + static_cast<int>(rng() % 30);
      std::vector<QString> rows;
      for (int i = 0; i < n; ++i) {
        QString s;
        for (int c = 0; c < len; ++c) s += alphabet[static_cast<int>(rng() % alphabet.size())];
        rows.push_back(s);
      }
      for (bool iupac : {false, true}) {
        const ConsensusResult a = buildConsensus(rows, {}, len, iupac, ConsensusMode::Majority);
        const ConsensusResult b = buildConsensus(rows, {}, len, iupac, ConsensusMode::QualityWeighted);
        QCOMPARE(b.consensus, a.consensus);
        QCOMPARE(b.snpColumns, a.snpColumns);
        QCOMPARE(buildConsensus(rows, len, iupac).consensus, a.consensus);   // прежний вызов — большинство
      }
    }
  }

  void testQualityConsensusReverseRead() {
    // Рид в обратной ориентации: качество колонки — из соответствующей позиции исходного рида.
    const std::vector<int> q = {5, 40};                 // исходная ориентация: 1-е основание Q5, 2-е Q40
    const std::vector<int> rq = columnQualities("GT", q, true);
    QCOMPARE(rq, std::vector<int>({40, 5}));
    ConsensusResult r = buildConsensus({"GT", "CA"}, {rq, {20, 20}}, 2, false, ConsensusMode::QualityWeighted);
    QCOMPARE(r.consensus, QString("GA"));                // G40 > C20; T5 < A20
  }

  // ---------- аннотации GenBank (шаг 6.5) ----------
  void testGenBankFeatures() {
    QTemporaryDir dir;
    const QByteArray gb =
        "LOCUS       pTEST                    120 bp    DNA     circular SYN 19-NOV-2026\n"
        "DEFINITION  test plasmid.\n"
        "FEATURES             Location/Qualifiers\n"
        "     source          1..120\n"
        "                     /organism=\"synthetic construct\"\n"
        "     gene            10..40\n"
        "                     /gene=\"abcD\"\n"
        "     CDS             join(10..20,30..40)\n"
        "                     /gene=\"abcD\"\n"
        "                     /codon_start=2\n"
        "                     /transl_table=11\n"
        "                     /product=\"ABC protein with a very long product name\n"
        "                     that continues on the next line\"\n"
        "                     /translation=\"MKLVVAGG\n"
        "                     QQ\"\n"
        "     CDS             complement(join(50..60,70..80))\n"
        "                     /label=revCDS\n"
        "     promoter        complement(<90..>100)\n"
        "                     /note=\"promoter \"\"P1\"\" with quotes\"\n"
        "     misc_feature    order(1..5,8..9)\n"
        "     repeat_region   join(complement(110..115),complement(101..105))\n"
        "     misc_feature    J00194.1:100..202\n"
        "     misc_feature    5^6\n"
        "     primer_bind     join(1..2,\n"
        "                     4..6)\n"
        "     rep_origin      118\n"
        "                     /note=\"high-copy\n"
        "                     ORIGIN of replication\"\n"
        "     terminator      join(1..3,complement(5..7))\n"
        "ORIGIN\n"
        "        1 acgtacgtac gtacgtacgt acgtacgtac gtacgtacgt acgtacgtac gtacgtacgt\n"
        "       61 acgtacgtac gtacgtacgt acgtacgtac gtacgtacgt acgtacgtac gtacgtacgt\n"
        "//\n"
        ">plain linear FASTA\n"
        "ACGTACGT\n";
    const auto recs = SequenceFileParser::parseFastaOrGbRecords(writeTemp(dir, "t.gb", gb));
    QCOMPARE(recs.size(), size_t(2));
    const SequenceRecord &r = recs[0];
    QCOMPARE(r.data.sequence.size(), 120);                    // «ORIGIN» в примечании — не начало последовательности
    QVERIFY(r.circular);
    QVERIFY(!recs[1].circular);
    QVERIFY(recs[1].features.empty());
    // source, ссылка на другую запись, «5^6» и части на разных цепях пропущены.
    QCOMPARE(r.features.size(), size_t(8));
    using P = SeqFeature::Part;
    const SeqFeature &gene = r.features[0];
    QCOMPARE(gene.type, QString("gene"));
    QCOMPARE(gene.name, QString("abcD"));
    QCOMPARE(gene.parts, std::vector<P>({{9, 40}}));
    const SeqFeature &cds = r.features[1];
    QCOMPARE(cds.parts, std::vector<P>({{9, 20}, {29, 40}}));
    QVERIFY(!cds.reverse);
    QCOMPARE(cds.codonStart, 2);
    QCOMPARE(cds.translTable, 11);
    QCOMPARE(cds.qualifier("product"), QString("ABC protein with a very long product name that continues on the next line"));
    QVERIFY(cds.qualifier("translation").isEmpty());          // /translation не хранится
    QCOMPARE(cds.name, QString("abcD"));                       // /gene раньше /product
    const SeqFeature &rev = r.features[2];
    QCOMPARE(rev.name, QString("revCDS"));                     // значение без кавычек
    QVERIFY(rev.reverse);
    QCOMPARE(rev.parts, std::vector<P>({{49, 60}, {69, 80}}));
    const SeqFeature &prom = r.features[3];
    QVERIFY(prom.reverse && prom.partial5 && prom.partial3);
    QCOMPARE(prom.name, QString("promoter \"P1\" with quotes")); // «""» внутри значения — кавычка
    QCOMPARE(r.features[4].parts, std::vector<P>({{0, 5}, {7, 9}}));   // order(…)
    QCOMPARE(r.features[4].name, QString("misc_feature"));             // имя — тип
    const SeqFeature &rep = r.features[5];                    // join(complement(B), complement(A))
    QVERIFY(rep.reverse);
    QCOMPARE(rep.parts, std::vector<P>({{100, 105}, {109, 115}}));
    QCOMPARE(r.features[6].parts, std::vector<P>({{0, 2}, {3, 6}}));   // расположение на двух строках
    QCOMPARE(r.features[7].parts, std::vector<P>({{117, 118}}));       // одно основание
    QCOMPARE(r.features[7].name, QString("high-copy ORIGIN of replicatio"));   // первые 30 символов /note
    // Последовательность признака: склейка частей, обратная цепь — обратный комплемент.
    const QString seq = r.data.sequence;
    QCOMPARE(SeqFeatures::featureSequence(cds, seq), seq.mid(9, 11) + seq.mid(29, 11));
    QCOMPARE(SeqFeatures::featureSequence(rev, seq), Ab1Parser::reverseComplement(seq.mid(49, 11) + seq.mid(69, 11)));
    QCOMPARE(SeqFeatures::featureSequence(rep, seq),
             Ab1Parser::reverseComplement(seq.mid(109, 6)) + Ab1Parser::reverseComplement(seq.mid(100, 5)));
    // Расположение обратно.
    QCOMPARE(SeqFeatures::formatLocation(cds), QString("join(10..20,30..40)"));
    QCOMPARE(SeqFeatures::formatLocation(rev), QString("complement(join(50..60,70..80))"));
    QCOMPARE(SeqFeatures::formatLocation(prom), QString("complement(<90..>100)"));
    QCOMPARE(SeqFeatures::formatLocation(r.features[7]), QString("118"));
    for (const SeqFeature &f : r.features) {
      SeqFeature back;
      QVERIFY2(SeqFeatures::parseLocation(SeqFeatures::formatLocation(f), back), qPrintable(f.name));
      QVERIFY(back.parts == f.parts && back.reverse == f.reverse && back.partial5 == f.partial5 && back.partial3 == f.partial3);
    }
  }

  void testFeatureLocationsAndLimits() {
    SeqFeature f;
    QVERIFY(SeqFeatures::parseLocation("<1..>500", f));
    QVERIFY(!f.reverse && f.partial5 && f.partial3);
    QVERIFY(SeqFeatures::parseLocation("complement(join(complement(join(1..2,5..6)),9..10))", f) == false);   // разные цепи
    QVERIFY(SeqFeatures::parseLocation("complement(complement(3..4))", f));
    QVERIFY(!f.reverse);
    for (const char *bad : {"", "abc", "10..5", "0..5", "1..", "join(1..2", "1..2)", "1.5", "102.110", "join(1..2,,3..4)", "bond(1,5)"})
      QVERIFY2(!SeqFeatures::parseLocation(bad, f), bad);
    f.parts = {{0, 10}};
    QVERIFY(SeqFeatures::fitsLength(f, 10));
    QVERIFY(!SeqFeatures::fitsLength(f, 9));
    f.parts.assign(SeqFeatures::kMaxParts + 1, SeqFeature::Part{0, 1});
    QVERIFY(!SeqFeatures::fitsLength(f, 10));
    QCOMPARE(SeqFeatures::featureName("CDS", {{"note", "0123456789012345678901234567890123456789"}}), QString("012345678901234567890123456789"));
    QCOMPARE(SeqFeatures::featureName("CDS", {{"locus_tag", "b0001"}, {"product", "thr"}}), QString("thr"));
    // Признак в проекте (.ChromaZ) и обратно.
    SeqFeature g;
    QVERIFY(SeqFeatures::parseLocation("complement(join(<10..20,30..>40))", g));
    g.type = "CDS";
    g.name = "abc";
    g.codonStart = 2;
    g.translTable = 11;
    g.qualifiers = {{"gene", "abc"}, {"note", "a \"quoted\" note"}};
    SeqFeature back;
    QVERIFY(SeqFeatures::fromJson(SeqFeatures::toJson(g), back));
    QVERIFY(back.type == g.type && back.name == g.name && back.parts == g.parts && back.reverse == g.reverse);
    QVERIFY(back.partial5 == g.partial5 && back.partial3 == g.partial3 && back.codonStart == 2 && back.translTable == 11);
    QVERIFY(back.qualifiers == g.qualifiers);
    QJsonObject bad = SeqFeatures::toJson(g);
    bad["parts"] = QJsonArray{QJsonArray{5, 3}};
    QVERIFY(!SeqFeatures::fromJson(bad, back));
    bad["parts"] = QJsonArray();
    QVERIFY(!SeqFeatures::fromJson(bad, back));
    bad = SeqFeatures::toJson(g);
    bad.remove("type");
    QVERIFY(!SeqFeatures::fromJson(bad, back));
  }

  // ---------- отличия от референса (шаг 6.6) ----------
  void testVariantsTypes() {
    //            0123456789012345678901
    const QString ref  = "ATGGCC-AAATTTGGGCCCAAA";
    const QString cons = "-TGACCTAA-TTCCGGNCCA--";
    std::vector<Variants::Read> reads(2);
    reads[0].row = "-TGACCTAA-TTCCGGACCA--";
    reads[0].quality.assign(22, 30);
    reads[1].row = "-TGACCTAA-TTCCGGGCCA--";
    reads[1].quality.assign(22, 20);
    reads[1].reverse = true;
    std::vector<int> cq(22, 40);
    cq[16] = 0;
    const auto ev = Variants::find(ref, cons, cq, reads, {}, 0);
    QStringList got;
    for (const auto &e : ev) got << e.position() + " " + e.typeName() + " " + e.refAllele + ">" + e.consAllele;
    QCOMPARE(got, QStringList({"1 no coverage A>", "4 SNV G>A", "6^7 insertion >T", "9 deletion A>", "12..13 MNV TG>CC",
                               "16 ambiguous C>N", "20..21 no coverage AA>"}));
    const auto &snv = ev[1];
    QCOMPARE(snv.depth, 2);
    QCOMPARE(snv.supportFwd, 1);
    QCOMPARE(snv.supportRev, 1);
    QCOMPARE(snv.meanQ, 25.0);
    QCOMPARE(snv.consQ, 40);
    QCOMPARE(ev[3].meanQ, 25.0);                 // делеция: качество соседних оснований
    QCOMPARE(ev[3].consQ, -1);
    QCOMPARE(ev[3].supportFwd + ev[3].supportRev, 2);
    QCOMPARE(ev[5].supportFwd, -1);              // неоднозначность: поддержка неприменима
    QCOMPARE(ev[5].consQ, 0);
    QCOMPARE(ev[0].depth, 0);
    const Variants::Summary sum = Variants::summarize(ev);
    QCOMPARE(sum.differences, 5);
    QCOMPARE(sum.uncovered, 2);
    QCOMPARE(Variants::tsvLine(ev[1]), QString("4\tSNV\tG\tA\t2\t1\t1\t25.0\t40\t\t"));
    QCOMPARE(Variants::tsvLine(ev[3]).section('\t', 0, 3), QString("9\tdeletion\tA\t-"));
    QVERIFY(Variants::tsvHeader().startsWith("Position\tType\tRef\tConsensus\tDepth"));
    // Соседние замены через колонку, где гэп у референса и консенсуса, — одна MNV; рид со вставкой
    // в этой колонке аллель консенсуса не поддерживает.
    std::vector<Variants::Read> r2(2);
    r2[0].row = "TTACT";
    r2[1].row = "TT-CT";
    const auto mnv = Variants::find("AC-GT", "TT-CT", {}, r2, {}, 0);
    QCOMPARE(mnv.size(), size_t(1));
    QCOMPARE(mnv[0].position(), QString("1..3"));
    QCOMPARE(mnv[0].type, Variants::Event::MNV);
    QCOMPARE(mnv[0].consAllele, QString("TTC"));
    QCOMPARE(mnv[0].supportFwd, 1);
    // Без ридов весь референс — «no coverage», и гэп консенсуса там — не делеция.
    const auto none = Variants::find("ACGT", "----", {}, {}, {}, 0);
    QCOMPARE(none.size(), size_t(1));
    QCOMPARE(none[0].type, Variants::Event::NoCoverage);
    QCOMPARE(none[0].position(), QString("1..4"));
    // Риды, выходящие за концы референса, — не вставки.
    std::vector<Variants::Read> over(1);
    over[0].row = "GGACGTCC";
    QVERIFY(Variants::find("--ACGT--", "GGACGTCC", {}, over, {}, 0).empty());
    // N в референсе — не отличие.
    std::vector<Variants::Read> r3(1);
    r3[0].row = "ACGT";
    QVERIFY(Variants::find("ANGT", "ACGT", {}, r3, {}, 0).empty());
  }

  static Variants::Event subst(int pos, const QString &refA, const QString &consA) {
    Variants::Event e;
    e.type = refA.size() > 1 ? Variants::Event::MNV : Variants::Event::SNV;
    e.refFrom = pos;
    e.refTo = pos + static_cast<int>(refA.size()) - 1;
    e.refAllele = refA;
    e.consAllele = consA;
    return e;
  }

  void testVariantEffects() {
    // Прямая CDS: ATG GAT TGG TAA (M D W *).
    const QString ref = "ATGGATTGGTAA";
    SeqFeature cds;
    cds.type = "CDS";
    cds.parts = {{0, 12}};
    QCOMPARE(Variants::cdsEffect(cds, ref, subst(5, "A", "G"), 0), QString("D2G (GAT→GGT)"));
    QCOMPARE(Variants::cdsEffect(cds, ref, subst(6, "T", "C"), 0), QString("D2= (GAT→GAC)"));
    QCOMPARE(Variants::cdsEffect(cds, ref, subst(9, "G", "A"), 0), QString("W3* (nonsense)"));
    QCOMPARE(Variants::cdsEffect(cds, ref, subst(10, "T", "C"), 0), QString("*4Q (stop lost)"));
    QCOMPARE(Variants::cdsEffect(cds, ref, subst(3, "G", "A"), 0), QString("M1I (ATG→ATA) (start lost)"));
    QCOMPARE(Variants::cdsEffect(cds, ref, subst(3, "G", "A"), 1), QString("M1= (ATG→ATA)"));   // митохондриальная: ATA — Met
    // Позиции 5–7: два кодона — GAT→GGC и TGG→CGG.
    QCOMPARE(Variants::cdsEffect(cds, ref, subst(5, "ATT", "GCC"), 0), QString("D2G (GAT→GGC), W3R (TGG→CGG)"));
    Variants::Event del;
    del.type = Variants::Event::Deletion;
    del.refFrom = del.refTo = 5;
    del.refAllele = "A";
    QCOMPARE(Variants::cdsEffect(cds, ref, del, 0), QString("frameshift"));
    del.refTo = 7;
    del.refAllele = "ATT";
    QCOMPARE(Variants::cdsEffect(cds, ref, del, 0), QString("in-frame, −1 aa"));
    Variants::Event ins;
    ins.type = Variants::Event::Insertion;
    ins.refFrom = ins.refTo = 6;
    ins.consAllele = "CCC";
    QCOMPARE(Variants::cdsEffect(cds, ref, ins, 0), QString("in-frame, +1 aa"));
    ins.consAllele = "CC";
    QCOMPARE(Variants::cdsEffect(cds, ref, ins, 0), QString("frameshift"));
    ins.refFrom = ins.refTo = 12;                      // после последнего основания CDS — вне её
    QVERIFY(Variants::cdsEffect(cds, ref, ins, 0).isEmpty());
    // Обратная CDS: референс — обратный комплемент, кодоны те же.
    const QString rc = Ab1Parser::reverseComplement(ref);   // TTACCAATCCAT
    SeqFeature rcds = cds;
    rcds.reverse = true;
    QCOMPARE(Variants::cdsEffect(rcds, rc, subst(8, "T", "C"), 0), QString("D2G (GAT→GGT)"));
    // Позиция 3 референса — первое основание стоп-кодона TAA на обратной цепи: A→G даёт C в кодоне.
    QCOMPARE(Variants::cdsEffect(rcds, rc, subst(3, "A", "G"), 0), QString("*4Q (stop lost)"));
    Variants::Event rdel = del;
    rdel.refFrom = rdel.refTo = 8;
    rdel.refAllele = "T";
    QCOMPARE(Variants::cdsEffect(rcds, rc, rdel, 0), QString("frameshift"));
    // Через find: признак и последствие у события.
    std::vector<Variants::Read> rr(1);
    rr[0].row = "ATGGGTTGGTAA";
    cds.name = "test";
    const auto ev = Variants::find(ref, "ATGGGTTGGTAA", {}, rr, {cds}, 0);
    QCOMPARE(ev.size(), size_t(1));
    QCOMPARE(ev[0].feature, QString("test"));
    QCOMPARE(ev[0].effect, QString("D2G (GAT→GGT)"));
  }

  // ---------- праймеры (шаг 6.7) ----------
  static QString randomBases(unsigned seed, int n) {
    std::mt19937 rng(seed);
    QString s;
    s.reserve(n);
    for (int i = 0; i < n; ++i) s += QLatin1Char("ACGT"[rng() % 4]);
    return s;
  }

  void testPrimerSitesBothStrands() {
    const QString primer = "TGTAAAACGACGGCCAGT";   // M13 Forward (-21)
    const QString rc = Ab1Parser::reverseComplement(primer);
    const QString templ = randomBases(1, 200) + primer + randomBases(2, 100) + rc + randomBases(3, 100);
    const auto sites = Primers::findSites(templ, primer);
    QCOMPARE(sites.size(), size_t(2));
    QCOMPARE(sites[0].start, 200);
    QCOMPARE(sites[0].end, 218);
    QVERIFY(!sites[0].reverse);
    QVERIFY(sites[0].mismatches.empty());
    QCOMPARE(sites[1].start, 318);
    QVERIFY(sites[1].reverse);
  }

  void testPrimerMismatchesAndAnchor() {
    const QString primer = "TGTAAAACGACGGCCAGT";
    const QString pad1 = randomBases(4, 50), pad2 = randomBases(5, 50);
    auto at = [&](QString site) { return Primers::findSites(pad1 + site + pad2, primer); };
    QString two = primer;
    two[0] = 'C'; two[3] = 'G';                       // два несовпадения в 5'-части
    auto s = at(two);
    QCOMPARE(s.size(), size_t(1));
    QCOMPARE(s[0].mismatches, std::vector<int>({50, 53}));
    QString three = two;
    three[5] = 'C';                                   // три — больше предела
    QVERIFY(at(three).empty());
    QCOMPARE(Primers::findSites(pad1 + three + pad2, primer, 3).size(), size_t(1));
    QString anchorMis = primer;
    anchorMis[15] = 'T';                              // в последних 8 основаниях 3'-конца (там A)
    QVERIFY(at(anchorMis).empty());
    QCOMPARE(Primers::findSites(pad1 + anchorMis + pad2, primer, 2, 2).size(), size_t(1));   // якорь 2 — допустимо
    // Обратная цепь: якорь — левый край сайта (3'-конец праймера).
    QString rcAnchorMis = Ab1Parser::reverseComplement(primer);
    rcAnchorMis[2] = rcAnchorMis[2] == 'A' ? 'C' : 'A';
    QVERIFY(at(rcAnchorMis).empty());
    QString rcFive = Ab1Parser::reverseComplement(primer);
    rcFive[17] = rcFive[17] == 'A' ? 'C' : 'A';      // 5'-конец праймера — правый край сайта
    QCOMPARE(at(rcFive).size(), size_t(1));
  }

  void testPrimerIupacAndTemplateN() {
    const QString pad1 = randomBases(6, 40), pad2 = randomBases(7, 40);
    const QString site = "ACGTTGCAAGGCTTACGA";
    // Вырожденные основания праймера совпадают с подходящими основаниями шаблона, в том числе в якоре.
    QCOMPARE(Primers::findSites(pad1 + site + pad2, "NCGTTGCAAGGCTTACGA").size(), size_t(1));
    QCOMPARE(Primers::findSites(pad1 + site + pad2, "ACGTTGCAAGGCTTACRA").size(), size_t(1));   // R = A/G в якоре
    QVERIFY(Primers::findSites(pad1 + site + pad2, "ACGTTGCAAGGCTTACYA").empty());          // Y = C/T — нет
    // N в шаблоне — несовпадение (в якоре — сайта нет).
    QString withN = site;
    withN[2] = 'N';
    auto s = Primers::findSites(pad1 + withN + pad2, site);
    QCOMPARE(s.size(), size_t(1));
    QCOMPARE(s[0].mismatches, std::vector<int>({42}));
    withN = site;
    withN[16] = 'N';
    QVERIFY(Primers::findSites(pad1 + withN + pad2, site).empty());
  }

  void testPrimerEdgesAndPalindrome() {
    const QString primer = "TAATACGACTCACTATAGGG";   // T7
    QCOMPARE(Primers::findSites(primer + randomBases(8, 30), primer).size(), size_t(1));   // у самого края — считается
    QVERIFY(Primers::findSites(primer.mid(3) + randomBases(9, 30), primer).empty());       // за краем — нет
    QVERIFY(Primers::findSites(randomBases(10, 30) + primer.left(18), primer).empty());
    QVERIFY(Primers::findSites("", primer).empty());
    QVERIFY(Primers::findSites("ACGT", "").empty());
    // Палиндромный праймер: каждый сайт — на обеих цепях.
    const auto pal = Primers::findSites(randomBases(11, 30) + "GAATTCCGGAATTC" + randomBases(12, 30), "GAATTCCGGAATTC");
    QCOMPARE(pal.size(), size_t(2));
    QVERIFY(pal[0].reverse != pal[1].reverse);
  }

  void testPrimerSpeed() {
    // 25 праймеров на случайном шаблоне 1 млн п.н. — меньше секунды (Release).
    const QString templ = randomBases(13, 1000000);
    std::vector<QString> primers;
    for (const Primer &p : Primers::builtIn()) primers.push_back(p.seq);
    primers.push_back("ACGTNNNNACGTACGTAC");
    primers.push_back("RYACGTACGTAGGACTTW");   // вырожденные в якоре — полный перебор
    QElapsedTimer timer;
    timer.start();
    size_t total = 0;
    for (const QString &p : primers) total += Primers::findSites(templ, p).size();
    const qint64 ms = timer.elapsed();
    qInfo("25 primers on 1 Mbp: %lld ms, %zu sites", ms, total);
    QCOMPARE(primers.size(), size_t(25));
    QVERIFY2(ms < 1000, qPrintable(QString("%1 ms").arg(ms)));
  }

  void testPrimerLibraryText() {
    QCOMPARE(Primers::builtIn().size(), size_t(23));
    for (const Primer &p : Primers::builtIn()) QVERIFY2(p.builtIn && Primers::isValidSequence(p.seq), qPrintable(p.name));
    QCOMPARE(Primers::clean(" tgt aaa-acu 12"), QString("TGTAAAACT"));
    auto list = Primers::parseText("my fwd\tACGTACGTAC\nsecond primer GGGCCCAAAT\n# comment\nbad\tXYZ\n");
    QCOMPARE(list.size(), size_t(2));
    QCOMPARE(list[0].name, QString("my fwd"));
    QCOMPARE(list[1].name, QString("second primer"));
    QCOMPARE(list[1].seq, QString("GGGCCCAAAT"));
    list = Primers::parseText(">p1 first\nACGT\nACGT\n>p2\nttgg\n");
    QCOMPARE(list.size(), size_t(2));
    QCOMPARE(list[0].name, QString("p1 first"));
    QCOMPARE(list[0].seq, QString("ACGTACGT"));
    QCOMPARE(Primers::parseText(Primers::toFasta(list)).size(), size_t(2));
    list[1].show = false;
    list[1].note = "note";
    const auto back = Primers::fromSettings(Primers::toSettings(list));
    QCOMPARE(back.size(), size_t(2));
    QVERIFY(back[0].show && !back[1].show && back[1].note == "note" && back[1].seq == "TTGG");
    Primer session = list[0];
    session.sessionOnly = true;
    QVERIFY(Primers::toSettings({session, Primers::builtIn()[0]}).isEmpty());   // сеансовые и встроенные не пишутся
  }

  // ---------- ORF (шаг 6.8) ----------
  static std::vector<Orfs::Orf> orfsInFrame(const std::vector<Orfs::Orf> &all, int frame) {
    std::vector<Orfs::Orf> v;
    for (const auto &o : all) if (o.frame == frame) v.push_back(o);
    return v;
  }

  void testOrfsForwardReverse() {
    const QString seq = "CCATGGCTGCTGCTTAAGG";   // ATG GCT GCT GCT TAA с позиции 2 (рамка +3)
    auto orfs = Orfs::findOrfs(seq, 0, 3, Orfs::StartMode::Atg);
    auto f3 = orfsInFrame(orfs, 3);
    QCOMPARE(f3.size(), size_t(1));
    QCOMPARE(f3[0].start, 2);
    QCOMPARE(f3[0].end, 17);
    QCOMPARE(f3[0].aaLength, 4);
    QVERIFY(f3[0].hasStop && !f3[0].reverse);
    QCOMPARE(Orfs::orfProtein(seq, f3[0], 0), QString("MAAA"));
    QCOMPARE(Orfs::orfDna(seq, f3[0]), QString("ATGGCTGCTGCTTAA"));
    // Та же ORF на обратной цепи: координаты — по прямой цепи, рамка −3 (сдвиг 2 на обратной цепи).
    const QString rc = Ab1Parser::reverseComplement(seq);
    orfs = Orfs::findOrfs(rc, 0, 3, Orfs::StartMode::Atg);
    auto r = orfsInFrame(orfs, -3);
    QCOMPARE(r.size(), size_t(1));
    QVERIFY(r[0].reverse);
    QCOMPARE(r[0].start, 2);
    QCOMPARE(r[0].end, 17);
    QCOMPARE(Orfs::orfProtein(rc, r[0], 0), QString("MAAA"));
    QCOMPARE(Orfs::frameName(-3), QString("−3"));
    QCOMPARE(Orfs::frameName(2), QString("+2"));
  }

  void testOrfsPartialLengthTables() {
    // Без стоп-кодона у конца — partial.
    auto p = orfsInFrame(Orfs::findOrfs("ATGGCTGCTGCT", 0, 3, Orfs::StartMode::Atg), 1);
    QCOMPARE(p.size(), size_t(1));
    QVERIFY(!p[0].hasStop);
    QCOMPARE(p[0].aaLength, 4);
    QCOMPARE(p[0].end, 12);
    // Минимальная длина.
    QVERIFY(orfsInFrame(Orfs::findOrfs("ATGGCTGCTGCTTAA", 0, 5, Orfs::StartMode::Atg), 1).empty());
    QCOMPARE(orfsInFrame(Orfs::findOrfs("ATGGCTGCTGCTTAA", 0, 4, Orfs::StartMode::Atg), 1).size(), size_t(1));
    // TGA: в стандартной таблице — стоп, в митохондриальной — W.
    auto st = orfsInFrame(Orfs::findOrfs("ATGTGAGCTTAA", 0, 1, Orfs::StartMode::Atg), 1);
    QCOMPARE(st.size(), size_t(1));
    QCOMPARE(st[0].aaLength, 1);
    auto mt = orfsInFrame(Orfs::findOrfs("ATGTGAGCTTAA", 1, 1, Orfs::StartMode::Atg), 1);
    QCOMPARE(mt.size(), size_t(1));
    QCOMPARE(mt[0].aaLength, 3);
    QCOMPARE(Orfs::orfProtein("ATGTGAGCTTAA", mt[0], 1), QString("MWA"));
    // Несколько стартов перед одним стоп-кодоном — одна ORF от самого раннего.
    auto many = orfsInFrame(Orfs::findOrfs("ATGATGGCTATGTAA", 0, 1, Orfs::StartMode::Atg), 1);
    QCOMPARE(many.size(), size_t(1));
    QCOMPARE(many[0].start, 0);
    QCOMPARE(many[0].aaLength, 4);
    // От стопа до стопа.
    auto sts = orfsInFrame(Orfs::findOrfs("GCTTAAGCTGCTTAA", 0, 1, Orfs::StartMode::StopToStop), 1);
    QCOMPARE(sts.size(), size_t(2));
    QCOMPARE(sts[0].end, 6);
    QCOMPARE(sts[1].start, 6);
    QCOMPARE(sts[1].aaLength, 2);
    // Альтернативные старты бактериальной таблицы.
    QVERIFY(orfsInFrame(Orfs::findOrfs("GTGGCTGCTTAA", 2, 1, Orfs::StartMode::Atg), 1).empty());
    QCOMPARE(orfsInFrame(Orfs::findOrfs("GTGGCTGCTTAA", 2, 1, Orfs::StartMode::AtgAndAlternative), 1).size(), size_t(1));
  }

  // ---------- поиск (шаг 6.9) ----------
  static QStringList hitList(const std::vector<SeqSearch::Hit> &hits) {
    QStringList l;
    for (const auto &h : hits) l << QString("%1+%2%3%4").arg(h.start).arg(h.length).arg(h.reverse ? "r" : "").arg(h.mismatches ? QString("m%1").arg(h.mismatches) : QString());
    return l;
  }

  void testSearchDna() {
    SeqSearch::Options o;
    QCOMPARE(hitList(SeqSearch::findDna("TTACGTAAGG", "acgt", o)), QStringList({"2+4"}));     // палиндром — один раз
    QVERIFY(SeqSearch::findDna("TTACGTAAGG", "ACNT", o).empty());                              // без IUPAC N — буква
    o.iupac = true;
    QCOMPARE(hitList(SeqSearch::findDna("TTACGTAAGG", "ACNT", o)), QStringList({"2+4"}));
    QCOMPARE(hitList(SeqSearch::findDna("CAGCAACC", "CAR", o)), QStringList({"0+3", "3+3"}));   // R = A/G
    o.iupac = false;
    QVERIFY(SeqSearch::findDna("GGACGTGG", "ACCT", o).empty());
    o.mismatches = 1;
    QCOMPARE(hitList(SeqSearch::findDna("GGACGTGG", "ACCT", o)), QStringList({"2+4m1"}));
    o.mismatches = 9;                                                                              // не больше 3
    QCOMPARE(SeqSearch::findDna("AAAAAAAA", "CCCC", o).size(), size_t(0));
    // Обратная цепь: в тексте — обратный комплемент запроса.
    o = SeqSearch::Options();
    QCOMPARE(hitList(SeqSearch::findDna("GGGTTTCAGG", "CTGAAA", o)), QStringList({"3+6r"}));   // TTTCAG с позиции 3
    QCOMPARE(SeqSearch::cleanQuery(" ac-g t\n", false), QString("ACGT"));
    QCOMPARE(SeqSearch::cleanQuery("m*x 1", true), QString("M*X"));
  }

  void testSearchProtein() {
    // MAWK с позиции 2 (рамка +3).
    const QString text = "GGATGGCTTGGAAAC";
    QCOMPARE(hitList(SeqSearch::findProtein(text, "MAWK", 0, 0)), QStringList({"2+12"}));
    auto h = SeqSearch::findProtein(text, "mxwk", 0, 0);   // X — любая аминокислота
    QCOMPARE(h.size(), size_t(1));
    QCOMPARE(h[0].frame, 3);
    QVERIFY(SeqSearch::findProtein(text, "MAWR", 0, 0).empty());
    QCOMPARE(hitList(SeqSearch::findProtein(text, "MAWR", 0, 1)), QStringList({"2+12m1"}));
    // Обратная рамка: координаты по прямой цепи.
    const QString rc = Ab1Parser::reverseComplement("ATGGCTTGGAAA") + "TT";
    h = SeqSearch::findProtein(rc, "MAWK", 0, 0);
    QCOMPARE(h.size(), size_t(1));
    QVERIFY(h[0].reverse);
    QCOMPARE(h[0].start, 0);
    QCOMPARE(h[0].length, 12);
    QCOMPARE(h[0].frame, -3);
    // Код: TGA — W в митохондриальной таблице.
    QVERIFY(SeqSearch::findProtein("ATGTGA", "MW", 0, 0).empty());
    QCOMPARE(SeqSearch::findProtein("ATGTGA", "MW", 1, 0).size(), size_t(1));
  }

  // ---------- экспорт (шаг 6.12) ----------
  void testScfRoundTrip() {
    Ab1Data d;
    d.sequence = "ACGTTGCAAGT";
    std::mt19937 rng(3);
    const int samples = 400;
    for (auto *ch : {&d.traceA, &d.traceC, &d.traceG, &d.traceT}) {
      ch->resize(samples);
      for (int &v : *ch) v = static_cast<int>(rng() % 3000);
    }
    d.traceG[10] = 65535;                 // предел 16 бит
    d.traceT[20] = 0;
    for (int i = 0; i < d.sequence.size(); ++i) { d.basePositions.push_back(15 + 35 * i); d.qualityScores.push_back(10 + 3 * i); }
    QTemporaryDir dir;
    const QString path = dir.filePath("edited.scf");
    QVERIFY(SeqExport::writeFile(path, SeqExport::scfV3(d, "read 1")));
    const Ab1Data back = Ab1Parser::parse(path);
    QVERIFY2(back.isValid, qPrintable(back.errorMessage));
    QCOMPARE(back.sequence, d.sequence);
    QCOMPARE(back.basePositions, d.basePositions);
    QCOMPARE(back.qualityScores, d.qualityScores);
    QCOMPARE(back.traceA, d.traceA);
    QCOMPARE(back.traceC, d.traceC);
    QCOMPARE(back.traceG, d.traceG);
    QCOMPARE(back.traceT, d.traceT);
    // Значения больше 65535 ограничиваются; удалённые основания выбрасываются с пиком и качеством.
    Ab1Data e = d;
    e.traceA[5] = 70000;
    e.sequence[3] = ' ';
    QVERIFY(SeqExport::writeFile(path, SeqExport::scfV3(e, "read 2")));
    const Ab1Data b2 = Ab1Parser::parse(path);
    QCOMPARE(b2.traceA[5], 65535);
    QCOMPARE(b2.sequence, QString("ACGTGCAAGT"));
    QCOMPARE(b2.basePositions.size(), size_t(10));
    QCOMPARE(b2.basePositions[3], d.basePositions[4]);
    QCOMPARE(b2.qualityScores[3], d.qualityScores[4]);
    QFile f(path);
    QVERIFY(f.open(QIODevice::ReadOnly));
    const QByteArray raw = f.readAll();
    QVERIFY(raw.startsWith(".scf"));
    QCOMPARE(raw.mid(36, 4), QByteArray("3.00"));
    QVERIFY(raw.endsWith(QByteArray("NAME=read 2\n") + QByteArray(1, '\0')));
  }

  void testFastqFasta() {
    bool defaulted = false;
    const QString fq = SeqExport::fastq({{"r1", "ACGT", {0, 40, 93, 120}}, {"r2", "GGC", {}}}, &defaulted);
    const QStringList lines = fq.split('\n', Qt::SkipEmptyParts);
    QCOMPARE(lines.size(), 8);
    QCOMPARE(lines[0], QString("@r1"));
    QCOMPARE(lines[3], QString(QString(QChar(33)) + QChar(73) + QChar(126) + QChar(126)));   // 0, 40, 93, 120 → 93
    QCOMPARE(lines[3].size(), lines[1].size());   // длина качества = длина последовательности
    QCOMPARE(lines[7], QString("555"));            // без качества — Q20
    QVERIFY(defaulted);
    const QString fa = SeqExport::fasta({{"x", QString(130, 'A'), {}}}, 60);
    QCOMPARE(fa.count('\n'), 4);                   // заголовок + 60 + 60 + 10
  }

  // ---------- SnapGene .dna (шаг 6.15) ----------
  static QByteArray dnaPacket(int type, const QByteArray &data) {
    QByteArray p;
    p.append(char(type));
    const quint32 n = static_cast<quint32>(data.size());
    p.append(char((n >> 24) & 0xFF)); p.append(char((n >> 16) & 0xFF)); p.append(char((n >> 8) & 0xFF)); p.append(char(n & 0xFF));
    p.append(data);
    return p;
  }

  void testSnapGeneDna() {
    QString seq;
    for (int i = 0; i < 100; ++i) seq += QLatin1Char("ACGTTGCAAC"[i % 10]);
    QByteArray file = dnaPacket(0x09, QByteArray("SnapGene") + QByteArray("\x00\x01\x00\x0F\x00\x13", 6));
    file += dnaPacket(0x00, QByteArray(1, char(0x01)) + seq.toLatin1());   // бит 0 — кольцевая
    file += dnaPacket(0x0E, "not needed");
    file += dnaPacket(0x0A, R"(<?xml version="1.0"?><Features nextValidID="3">
<Feature recentID="0" name="twoSeg" type="CDS" directionality="1"><Segment range="11-20"/><Segment range="21-30" type="gap"/>
<Segment range="31-40"/><Q name="note"><V text="&lt;html&gt;&lt;b&gt;bold&lt;/b&gt; note&lt;/html&gt;"/></Q><Q name="codon_start"><V int="2"/></Q></Feature>
<Feature name="across" type="misc_feature" directionality="1"><Segment range="91-10"/></Feature>
<Feature name="rev" type="gene" directionality="2"><Segment range="51-60"/></Feature></Features>)");
    file += dnaPacket(0x05, R"(<Primers><Primer name="P1" sequence="ACGTTG"><BindingSite location="0-5" boundStrand="0"/></Primer>
<Primer name="P2"><BindingSite location="9-18" boundStrand="1"/></Primer></Primers>)");
    QTemporaryDir dir;
    const QString path = writeTemp(dir, "map.dna", file);
    QString why;
    const auto recs = SequenceFileParser::parseSnapGene(path, &why);
    QCOMPARE(recs.size(), size_t(1));
    const SequenceRecord &r = recs[0];
    QCOMPARE(r.data.sequence, seq);
    QVERIFY(r.circular);
    QCOMPARE(r.name, QString("map"));
    QCOMPARE(r.features.size(), size_t(3));
    using P = SeqFeature::Part;
    QCOMPARE(r.features[0].name, QString("twoSeg"));
    QCOMPARE(r.features[0].parts, std::vector<P>({{10, 20}, {30, 40}}));   // сегмент-gap пропущен
    QCOMPARE(r.features[0].qualifier("note"), QString("bold note"));        // HTML удалён
    QCOMPARE(r.features[0].codonStart, 2);
    QCOMPARE(r.features[1].parts, std::vector<P>({{90, 100}, {0, 10}}));   // через начало кольца
    QVERIFY(r.features[2].reverse && r.features[2].type == "gene");
    QCOMPARE(r.primers.size(), size_t(2));
    QCOMPARE(r.primers[0].first, QString("P1"));
    QCOMPARE(r.primers[0].second, QString("ACGTTG"));
    QCOMPARE(r.primers[1].second, Ab1Parser::reverseComplement(seq.mid(9, 10)));   // [9, 19), обратная цепь
    // Повреждённый пакет и чужой файл отвергаются без падения.
    const QString cut = writeTemp(dir, "cut.dna", file.left(file.size() - 40));
    QVERIFY(SequenceFileParser::parseSnapGene(cut, &why).empty());
    QVERIFY(why.contains("damaged"));
    const QString other = writeTemp(dir, "other.dna", dnaPacket(0x00, "\x00ACGT"));
    QVERIFY(SequenceFileParser::parseSnapGene(other, &why).empty());
    QVERIFY(why.contains("not a SnapGene"));
    QVERIFY(SequenceFileParser::parseSnapGene(writeTemp(dir, "short.dna", "\x09\x00"), &why).empty());
  }

  // ---------- Primer3 (шаг 6.16) ----------
  void testPrimer3ParseOutput() {
    // Вывод primer3_core 2.6.1 (сокращён): generic с двумя парами, check_primers, ошибка.
    const QByteArray out =
        "SEQUENCE_ID=t1\nSEQUENCE_TEMPLATE=ACGT\nPRIMER_TASK=generic\n"
        "PRIMER_WARNING=first warning; second warning\n"
        "PRIMER_LEFT_EXPLAIN=considered 10, ok 2\nPRIMER_RIGHT_EXPLAIN=considered 12, ok 3\nPRIMER_PAIR_EXPLAIN=considered 6, ok 2\n"
        "PRIMER_LEFT_NUM_RETURNED=2\nPRIMER_RIGHT_NUM_RETURNED=2\nPRIMER_PAIR_NUM_RETURNED=2\n"
        "PRIMER_PAIR_0_PENALTY=0.116866\nPRIMER_LEFT_0_PENALTY=0.096356\nPRIMER_RIGHT_0_PENALTY=0.020511\n"
        "PRIMER_LEFT_0_SEQUENCE=TCTACACTGCTCACTCCAAC\nPRIMER_RIGHT_0_SEQUENCE=ATGGGTTTTAGGTCACCGAA\n"
        "PRIMER_LEFT_0=9,20\nPRIMER_RIGHT_0=449,20\nPRIMER_LEFT_0_TM=60.096\nPRIMER_RIGHT_0_TM=60.021\n"
        "PRIMER_LEFT_0_GC_PERCENT=50.000\nPRIMER_RIGHT_0_GC_PERCENT=45.000\n"
        "PRIMER_LEFT_0_SELF_ANY_TH=0.00\nPRIMER_RIGHT_0_SELF_ANY_TH=1.50\nPRIMER_LEFT_0_SELF_END_TH=0.00\nPRIMER_RIGHT_0_SELF_END_TH=0.00\n"
        "PRIMER_LEFT_0_HAIRPIN_TH=0.00\nPRIMER_RIGHT_0_HAIRPIN_TH=33.95\nPRIMER_LEFT_0_END_STABILITY=3.7700\nPRIMER_RIGHT_0_END_STABILITY=4.3000\n"
        "PRIMER_PAIR_0_COMPL_ANY_TH=2.00\nPRIMER_PAIR_0_COMPL_END_TH=1.00\nPRIMER_PAIR_0_PRODUCT_SIZE=441\nPRIMER_PAIR_0_PRODUCT_TM=89.9\n"
        "PRIMER_PAIR_1_PENALTY=0.2\nPRIMER_LEFT_1_SEQUENCE=TCTACACTGCTCACTCCAAC\nPRIMER_RIGHT_1_SEQUENCE=AATGGGTTTTAGGTCACCGA\n"
        "PRIMER_LEFT_1=9,20\nPRIMER_RIGHT_1=450,20\nPRIMER_PAIR_1_PRODUCT_SIZE=442\n"
        "=\n"
        "SEQUENCE_ID=c1\nPRIMER_TASK=check_primers\nSEQUENCE_PRIMER=CAGGAAACAGCTATGAC\n"
        "PRIMER_LEFT_0_PROBLEMS= Temperature too low; Too short;\nPRIMER_LEFT_0_SEQUENCE=CAGGAAACAGCTATGAC\n"
        "PRIMER_LEFT_0=0,17\nPRIMER_LEFT_0_TM=52.555\n"
        "=\n"
        "SEQUENCE_ID=long\nPRIMER_ERROR=Specified left primer exceeds built-in maximum of 36\n=\n";
    const std::vector<Primer3::Record> recs = Primer3::parseOutput(out);
    QCOMPARE(recs.size(), size_t(3));
    const Primer3::Record &g = recs[0];
    QCOMPARE(g.id, QString("t1"));
    QVERIFY(g.hasTemplate);
    QCOMPARE(g.warnings, QStringList({"first warning", "second warning"}));
    QCOMPARE(g.explain.size(), 3);
    QVERIFY(g.explain[0].startsWith("Left: considered 10"));
    QCOMPARE(g.pairs.size(), size_t(2));
    const Primer3::Pair &p = g.pairs[0];
    QCOMPARE(p.left.start, 9);
    QCOMPARE(p.left.length, 20);
    QVERIFY(!p.left.reverse && p.right.reverse);
    QCOMPARE(p.right.start, 430);   // «449,20»: последнее основание 449 → начало 449 − 20 + 1
    QCOMPARE(p.right.length, 20);
    QCOMPARE(p.productSize, 441);
    QCOMPARE(p.right.start + p.right.length - p.left.start, p.productSize);
    QVERIFY(qAbs(p.left.tm - 60.096) < 1e-9 && qAbs(p.right.hairpin - 33.95) < 1e-9 && qAbs(p.right.selfAny - 1.5) < 1e-9);
    QVERIFY(qAbs(p.complAny - 2.0) < 1e-9 && qAbs(p.complEnd - 1.0) < 1e-9 && qAbs(p.productTm - 89.9) < 1e-9);
    QVERIFY(qAbs(p.penalty - 0.116866) < 1e-9 && qAbs(p.left.endStability - 3.77) < 1e-9 && qAbs(p.left.gc - 50.0) < 1e-9);
    QCOMPARE(g.pairs[1].right.start, 431);
    const Primer3::Record &c = recs[1];
    QVERIFY(!c.hasTemplate && c.pairs.empty());
    QCOMPARE(c.lefts.size(), size_t(1));
    QCOMPARE(c.lefts[0].start, -1);   // без шаблона позиции нет
    QCOMPARE(c.lefts[0].problems, QString("Temperature too low; Too short"));
    QCOMPARE(recs[2].error, QString("Specified left primer exceeds built-in maximum of 36"));
    // Оборванный вывод (без «=») разбирается; огромный номер и мусор не роняют разбор.
    const std::vector<Primer3::Record> cut = Primer3::parseOutput("SEQUENCE_ID=x\nPRIMER_LEFT_5=3,20\nPRIMER_LEFT_99999=1,2\ngarbage\n");
    QCOMPARE(cut.size(), size_t(1));
    QCOMPARE(cut[0].lefts.size(), size_t(6));
    QVERIFY(Primer3::parseOutput(QByteArray()).empty());
    QCOMPARE(Primer3::parseVersion("libprimer3 release 2.6.1"), QString("2.6.1"));
    QVERIFY(Primer3::parseVersion("something else").isEmpty());
  }

  void testPrimer3Input() {
    const Primer3::Tags t = {{"SEQUENCE_ID", "a"}, {"BAD-NAME", "1"}, {"PRIMER_TASK", "generic\nPRIMER_X=1"}, {"PRIMER_EXPLAIN_FLAG", "0"}};
    QCOMPARE(Primer3::input({t, {{"SEQUENCE_ID", "b"}}}, "primer3_config/"),
             QByteArray("SEQUENCE_ID=a\nPRIMER_EXPLAIN_FLAG=0\nPRIMER_THERMODYNAMIC_PARAMETERS_PATH=primer3_config/\nPRIMER_FIRST_BASE_INDEX=0\n=\n"
                        "SEQUENCE_ID=b\nPRIMER_THERMODYNAMIC_PARAMETERS_PATH=primer3_config/\nPRIMER_FIRST_BASE_INDEX=0\nPRIMER_EXPLAIN_FLAG=1\n=\n"));
    auto value = [](const Primer3::Tags &tags, const QString &key) {
      for (const auto &kv : tags) if (kv.first == key) return kv.second;
      return QString("<none>");
    };
    Primer3::Common c;
    c.name = "my contig";
    c.templ = QString("ACGTRYN").repeated(200);   // 1400 оснований
    c.quality = std::vector<int>(1400, 30);
    const Primer3::Tags pcr = Primer3::pcrTags(c, 600, 100, 0, 0, 5);
    QCOMPARE(value(pcr, "PRIMER_TASK"), QString("generic"));
    QCOMPARE(value(pcr, "SEQUENCE_ID"), QString("my contig"));
    QCOMPARE(value(pcr, "SEQUENCE_TARGET"), QString("600,100"));
    QCOMPARE(value(pcr, "PRIMER_PRODUCT_SIZE_RANGE"), QString("140-500"));    // цель + 40 … цель + 400
    QCOMPARE(value(pcr, "SEQUENCE_INCLUDED_REGION"), QString("200,900"));     // от 700 − 500 до 600 + 500
    QVERIFY(value(pcr, "SEQUENCE_TEMPLATE").startsWith("ACGTNNNACGT"));       // не A/C/G/T → N
    QCOMPARE(value(pcr, "SEQUENCE_QUALITY").count(' '), 1399);
    QCOMPARE(value(pcr, "PRIMER_MIN_QUALITY"), QString("20"));
    QCOMPARE(value(pcr, "PRIMER_MIN_END_QUALITY"), QString("20"));
    QCOMPARE(value(pcr, "PRIMER_SALT_MONOVALENT"), QString("50.00"));
    QCOMPARE(value(pcr, "PRIMER_SALT_DIVALENT"), QString("1.50"));
    QCOMPARE(value(pcr, "PRIMER_DNA_CONC"), QString("250.00"));
    QCOMPARE(value(pcr, "PRIMER_DNTP_CONC"), QString("<none>"));             // dNTP — по умолчанию Primer3
    QCOMPARE(value(pcr, "PRIMER_OPT_SIZE"), QString("20"));
    QCOMPARE(value(pcr, "PRIMER_MAX_TM"), QString("63.00"));
    c.quality.clear();
    const Primer3::Tags seq = Primer3::sequencingTags(c, {{0, 50}, {900, 100}}, 400);
    QCOMPARE(value(seq, "PRIMER_TASK"), QString("pick_sequencing_primers"));
    QCOMPARE(value(seq, "SEQUENCE_TARGET"), QString("0,50 900,100"));
    QCOMPARE(value(seq, "PRIMER_SEQUENCING_SPACING"), QString("400"));
    QCOMPARE(value(seq, "PRIMER_SEQUENCING_INTERVAL"), QString("200"));       // не больше половины прочтения
    QCOMPARE(value(seq, "PRIMER_SEQUENCING_LEAD"), QString("50"));
    QCOMPARE(value(seq, "SEQUENCE_QUALITY"), QString("<none>"));
    const Primer3::Tags chk = Primer3::checkTags("M13", "tgtaaaacgacggccagt", Primer3::Conditions{});
    QCOMPARE(value(chk, "PRIMER_TASK"), QString("check_primers"));
    QCOMPARE(value(chk, "SEQUENCE_PRIMER"), QString("TGTAAAACGACGGCCAGT"));
    QCOMPARE(value(chk, "PRIMER_PICK_ANYWAY"), QString("1"));
    QCOMPARE(value(chk, "SEQUENCE_TEMPLATE"), QString("<none>"));
    QVERIFY(Primer3::checkProblem("ACGTNACGT").isEmpty());
    QVERIFY(!Primer3::checkProblem("ACGTRACGT").isEmpty());
    QVERIFY(!Primer3::checkProblem(QString(37, 'A')).isEmpty());
    QVERIFY(Primer3::checkProblem(QString(36, 'A')).isEmpty());
    // Слабо прочитанные участки: глубина < 2 или средний Q < 20; близкие сливаются.
    std::vector<int> depth(100, 3);
    std::vector<float> q(100, 40.0f);
    for (int i = 0; i < 10; ++i) depth[static_cast<size_t>(i)] = 1;
    for (int i = 40; i < 45; ++i) q[static_cast<size_t>(i)] = 12.0f;
    q[70] = q[71] = 15.0f;
    q[90] = -1.0f;   // нет данных о качестве — не слабая
    using Ranges = std::vector<std::pair<int, int>>;
    QCOMPARE(Primer3::weakRegions(depth, q, 2, 20.0, 30), Ranges({{0, 10}, {40, 32}}));
    QCOMPARE(Primer3::weakRegions(depth, q, 2, 20.0, 1), Ranges({{0, 10}, {40, 5}, {70, 2}}));
    QCOMPARE(Primer3::weakRegions(depth, q), Ranges({{0, 72}}));
    QVERIFY(Primer3::weakRegions(std::vector<int>(50, 2), std::vector<float>(50, 20.0f)).empty());
  }

  void testPrimer3Locate() {
    QTemporaryDir dir;
    auto put = [&dir](const QString &name, const QByteArray &data) {
      QDir(dir.path()).mkpath(QFileInfo(name).path());
      return writeTemp(dir, name, data);
    };
    const std::vector<ExternalTools::Tool> sup = ExternalTools::supported();
    QVERIFY(std::find(sup.begin(), sup.end(), ExternalTools::Tool::Primer3) != sup.end());
#ifdef Q_OS_WIN
    QSKIP("the rest uses a shell script in place of primer3_core");
#else
    // Каталог параметров рядом с программой — раньше системных; Homebrew — ../share/primer3/primer3_config.
    const QString prog = put("p3/primer3_core", "#!/bin/sh\necho 'libprimer3 release 9.8.7'\n");
    QVERIFY(QFile::setPermissions(prog, QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner));
    QVERIFY(!put("p3/primer3_config/stack.ds", "x").isEmpty());
    const Primer3::Tool t = Primer3::locate(dir.filePath("p3"));
    QCOMPARE(t.program, QFileInfo(prog).absoluteFilePath());
    QCOMPARE(t.configDir, QDir(dir.filePath("p3/primer3_config")).absolutePath() + "/");
    QCOMPARE(Primer3::version(t.program), QString("9.8.7"));
    const QString brew = put("brew/bin/primer3_core", "#!/bin/sh\n");
    QVERIFY(!put("brew/share/primer3/primer3_config/stack.ds", "x").isEmpty());
    QCOMPARE(Primer3::findConfigDir(brew), QDir(dir.filePath("brew/share/primer3/primer3_config")).absolutePath() + "/");
    const ExternalTools::Located l = ExternalTools::locate(ExternalTools::Tool::Primer3, dir.filePath("p3"));
    QVERIFY(l.found && l.configDir == t.configDir && l.dir == QFileInfo(prog).absolutePath());
    QCOMPARE(ExternalTools::version(ExternalTools::Tool::Primer3, l), QString("9.8.7"));
#endif
  }

  void testPrimer3Run() {
    const Primer3::Tool tool = Primer3::locate();
    if (!tool.found()) QSKIP("Primer3 is not installed (sudo apt install primer3)");
    const QString templ = randomDna(600, 600);   // случайный шаблон 600 п.н., как в проверке сборки для Windows
    Primer3::Common c;
    c.name = "random600";
    c.templ = templ;
    std::vector<Primer3::Record> out;
    QString err;
    std::atomic<bool> cancel{false};
    QVERIFY2(Primer3::run(tool, {Primer3::pcrTags(c, 250, 100, 0, 0, 5)}, cancel, &out, &err), qPrintable(err));
    QCOMPARE(out.size(), size_t(1));
    QVERIFY2(out[0].error.isEmpty(), qPrintable(out[0].error));
    QVERIFY2(!out[0].pairs.empty(), qPrintable(out[0].explain.join("; ")));
    for (const Primer3::Pair &p : out[0].pairs) {
      QCOMPARE(p.left.seq, templ.mid(p.left.start, p.left.length));
      QCOMPARE(p.right.seq, Ab1Parser::reverseComplement(templ.mid(p.right.start, p.right.length)));
      QCOMPARE(p.productSize, p.right.start + p.right.length - p.left.start);
      QVERIFY(p.left.start + p.left.length <= 250 && p.right.start >= 350);   // цель — внутри продукта
      QVERIFY(p.productSize >= 140 && p.productSize <= 500);
    }
    // Tm Primer3 и ChromaZ — обе по SantaLucia 1998; Primer3 ещё учитывает 0,6 мМ dNTP, поэтому ниже.
    const Primer3::Oligo &l = out[0].pairs[0].left;
    const double ours = TmCalc::nearestNeighbor(l.seq.toStdString(), 50.0, 1.5, 250.0).tm;
    QVERIFY2(l.tm < ours && ours - l.tm < 2.0, qPrintable(QString("Primer3 %1, ChromaZ %2").arg(l.tm).arg(ours)));
    // Секвенирование с качеством: основания с Q < 20 праймеры обходят.
    c.quality = std::vector<int>(600, 40);
    for (int i = 0; i < 200; ++i) c.quality[static_cast<size_t>(i)] = 10;
    QVERIFY2(Primer3::run(tool, {Primer3::sequencingTags(c, {{300, 100}}, 500)}, cancel, &out, &err), qPrintable(err));
    QCOMPARE(out.size(), size_t(1));
    QVERIFY2(!out[0].lefts.empty() || !out[0].rights.empty(), qPrintable(out[0].explain.join("; ")));
    for (const auto *v : {&out[0].lefts, &out[0].rights})
      for (const Primer3::Oligo &o : *v) QVERIFY2(o.start >= 200, qPrintable(QString::number(o.start)));
    // Проверка праймеров: две записи за один запуск.
    QVERIFY2(Primer3::run(tool, {Primer3::checkTags("M13", "TGTAAAACGACGGCCAGT", {}), Primer3::checkTags("M13R", "CAGGAAACAGCTATGAC", {})},
                          cancel, &out, &err), qPrintable(err));
    QCOMPARE(out.size(), size_t(2));
    QCOMPARE(out[0].id, QString("M13"));
    QVERIFY(out[0].lefts.size() == 1 && out[0].lefts[0].tm > 55.0 && out[0].lefts[0].tm < 65.0);
    QVERIFY(out[1].lefts.size() == 1 && out[1].lefts[0].problems.contains("Temperature too low"));
    // Неизвестный тег (--strict_tags): программа завершается с ошибкой, причина — в записи.
    QVERIFY2(Primer3::run(tool, {{{"SEQUENCE_ID", "bad"}, {"PRIMER_NO_SUCH_TAG", "1"}}}, cancel, &out, &err), qPrintable(err));
    QVERIFY(!out.empty() && out[0].error.contains("Unrecognized tag"));
    // Отмена — false и пустая ошибка.
    cancel = true;
    QVERIFY(!Primer3::run(tool, {Primer3::pcrTags(c, 250, 100, 0, 0, 5)}, cancel, &out, &err));
    QVERIFY(err.isEmpty());
  }

  // ---------- лабораторные калькуляторы (шаг 6.17) ----------
  void testLabCalcNucleicAcids() {
    using namespace LabCalc;
    // Эталоны Biopython 1.85 (molecular_weight с массами IUPACData).
    QVERIFY(qAbs(strandMass("TGTAAAACGACGGCCAGT", Molecule::DNA, FivePrime::Phosphate) - 5612.59) < 0.01);
    QVERIFY(qAbs(strandMass("TGTAAAACGACGGCCAGT", Molecule::DNA, FivePrime::Hydroxyl) - 5532.61) < 0.01);
    QVERIFY(qAbs(strandMass("AGCGU", Molecule::RNA, FivePrime::Phosphate) - 1648.98) < 0.01);
    QVERIFY(qAbs(strandMass("AGCGU", Molecule::RNA, FivePrime::Triphosphate) - (1648.979 + 2 * kHPO3)) < 0.01);
    QVERIFY(qAbs(strandMass("AGCGT", Molecule::RNA, FivePrime::Phosphate) - 1648.98) < 0.01);   // T в РНК — как U
    // Двухцепочечная форма — цепь и комплемент; у палиндрома цепи одинаковы.
    const double ss = strandMass("GAATTC", Molecule::DNA, FivePrime::Phosphate);
    QVERIFY(qAbs(duplexMass("GAATTC", Molecule::DNA, FivePrime::Phosphate) - 2 * ss) < 1e-9);
    QVERIFY(qAbs(duplexMass("AAAC", Molecule::DNA, FivePrime::Hydroxyl) - strandMass("AAAC", Molecule::DNA, FivePrime::Hydroxyl)
                 - strandMass("GTTT", Molecule::DNA, FivePrime::Hydroxyl)) < 1e-9);
    // Вырожденные основания — среднее; пробелы, цифры и гэпы не считаются; чужой символ — -1.
    QVERIFY(qAbs(strandMass("N", Molecule::DNA, FivePrime::Phosphate) - (kDAMP + kDCMP + kDGMP + kDTMP) / 4) < 1e-9);
    QVERIFY(qAbs(strandMass("r", Molecule::DNA, FivePrime::Phosphate) - (kDAMP + kDGMP) / 2) < 1e-9);
    QCOMPARE(baseCount("ACGT acgt 10 -N\n"), 9);
    QCOMPARE(baseCount("ACGX"), -1);
    QVERIFY(strandMass("ACGX", Molecule::DNA, FivePrime::Phosphate) < 0);
    QCOMPARE(strandMass("", Molecule::DNA, FivePrime::Hydroxyl), 0.0);
    // По длине (с 5'-фосфатами).
    QVERIFY(qAbs(massFromLength(1000, Form::dsDNA) - 617926.03) < 1e-6);
    QVERIFY(qAbs(massFromLength(20, Form::ssDNA) - 6197.02) < 1e-6);
    QVERIFY(qAbs(massFromLength(100, Form::ssRNA) - 32162.02) < 1e-6);
    // ε260 по составу (пример ATDBio): AGCGT — 49 050.
    QVERIFY(qAbs(extinction260("AGCGT", Molecule::DNA) - 49050.0) < 1e-6);
    QVERIFY(qAbs(extinction260("AGCGU", Molecule::RNA) - (15.4 + 7.2 + 2 * 11.5 + 9.9) * 900.0) < 1e-6);
    QVERIFY(qAbs(extinction260("N", Molecule::DNA) - (15.4 + 7.4 + 11.5 + 8.7) / 4 * 900.0) < 1e-6);
    // Из ε и массы.
    QVERIFY(qAbs(nmolPerOD(50000) - 20.0) < 1e-9);
    QVERIFY(qAbs(ugPerOD(50000, 6000) - 120.0) < 1e-9);
    QVERIFY(qAbs(ulFor100uM(20.0) - 200.0) < 1e-9);
    // нг ↔ пмоль ↔ копии: 1 нг плазмиды 3000 п.н. ≈ 3,249·10⁸ копий.
    const double mw = massFromLength(3000, Form::dsDNA);
    QVERIFY(qAbs(pmolFromNg(1.0, mw) - 1000.0 / mw) < 1e-12);
    QVERIFY(qAbs(copiesFromNg(1.0, mw) / 3.24871e8 - 1.0) < 1e-5);
    QVERIFY(qAbs(ngFromCopies(copiesFromNg(2.5, mw), mw) - 2.5) < 1e-9);
    QVERIFY(qAbs(ngFromPmol(pmolFromNg(7.0, mw), mw) - 7.0) < 1e-9);
  }

  void testLabCalcBench() {
    using namespace LabCalc;
    // Лигирование: 50 нг вектора 3000 п.н., вставка 1000 п.н., 3 : 1 → 50 нг.
    QVERIFY(qAbs(ligationInsertNg(50, 3000, 1000, 3) - 50.0) < 1e-9);
    QCOMPARE(ligationInsertNg(50, 0, 1000, 3), 0.0);
    // Сборка: вектор 0,05 пмоль, вставки 2 : 1.
    const std::vector<FragmentAmount> am = assembly({{"vector", 5000, 100, true}, {"insert", 1000, 50, false}}, 0.05, 2.0);
    QCOMPARE(am.size(), size_t(2));
    const double mwV = massFromLength(5000, Form::dsDNA), mwI = massFromLength(1000, Form::dsDNA);
    QVERIFY(qAbs(am[0].pmolPerUl - 100.0 * 1000.0 / mwV) < 1e-12 && qAbs(am[0].pmol - 0.05) < 1e-12);
    QVERIFY(qAbs(am[0].volumeUl - 0.05 / (100.0 * 1000.0 / mwV)) < 1e-9);
    QVERIFY(qAbs(am[1].pmol - 0.1) < 1e-12 && qAbs(am[1].volumeUl - 0.1 / (50.0 * 1000.0 / mwI)) < 1e-9);
    QCOMPARE(assembly({{"no concentration", 1000, 0, false}}, 0.05, 2.0)[0].volumeUl, 0.0);
    // Поглощение: A260 0,5, дцДНК, разведение 10 → 250 мкг/мл.
    QVERIFY(qAbs(concentrationFromA260(0.5, kFactorDsDna, 10) - 250.0) < 1e-9);
    // C1·V1 = C2·V2: любое из четырёх.
    double c1 = 10, v1 = -1, c2 = 1, v2 = 100;
    QVERIFY(solveDilution(c1, v1, c2, v2) && qAbs(v1 - 10.0) < 1e-12);
    c1 = -1; v1 = 5; c2 = 2; v2 = 50;
    QVERIFY(solveDilution(c1, v1, c2, v2) && qAbs(c1 - 20.0) < 1e-12);
    c1 = 20; v1 = 5; c2 = -1; v2 = 50;
    QVERIFY(solveDilution(c1, v1, c2, v2) && qAbs(c2 - 2.0) < 1e-12);
    c1 = 20; v1 = 5; c2 = 2; v2 = -1;
    QVERIFY(solveDilution(c1, v1, c2, v2) && qAbs(v2 - 50.0) < 1e-12);
    double a = -1, b = -1, c = 1, d = 1;
    QVERIFY(!solveDilution(a, b, c, d));   // два неизвестных
    a = -1; b = 0; c = 1; d = 1;
    QVERIFY(!solveDilution(a, b, c, d) && a < 0);   // делить на 0 — значения не меняются
    // Навеска: 0,5 М NaCl (58,44 г/моль) в 0,2 л → 5,844 г; OD600 0,5 → 4·10⁸ клеток/мл.
    QVERIFY(qAbs(gramsFor(0.5, 0.2, 58.44) - 5.844) < 1e-9);
    QVERIFY(qAbs(cellsPerMl(0.5) - 4e8) < 1e-3);
  }

  void testLabCalcProtein() {
    using namespace LabCalc;
    // Эталоны Biopython 1.85 (IsoelectricPoint, ProteinAnalysis).
    const std::string p20 = "ACDEFGHIKLMNPQRSTVWY";
    QVERIFY(qAbs(isoelectricPoint(p20) - 6.785) < 0.002);
    QVERIFY(qAbs(chargeAtPh(p20, 7.0) + 0.125) < 0.001);
    QVERIFY(qAbs(isoelectricPoint("KKKK") - 10.478) < 0.002);
    QVERIFY(qAbs(chargeAtPh("KKKK", 7.0) - 3.756) < 0.001);
    QVERIFY(qAbs(chargeAtPh("kkkk", 7.0) - 3.756) < 0.001);
    const Extinction280 e20 = extinction280(p20);
    QCOMPARE(e20.cystines, 6990.0);
    QCOMPARE(e20.reduced, 6990.0);
    const Extinction280 e4 = extinction280("CCWY");
    QCOMPARE(e4.cystines, 7115.0);
    QCOMPARE(e4.reduced, 6990.0);
    QVERIFY(qAbs(abs01(6990.0, 2000.0) - 3.495) < 1e-12);
    QVERIFY(std::isnan(isoelectricPoint("")));
    const std::map<char, int> comp = composition("AAKk*w");
    QCOMPARE(comp.size(), size_t(3));
    QCOMPARE(comp.at('A'), 2);
    QCOMPARE(comp.at('K'), 2);
    QCOMPARE(comp.at('W'), 1);
  }

  // ---------- обрезка по качеству (шаг 6.4) ----------
  static std::vector<int> qRuns(std::initializer_list<std::pair<int, int>> runs) {
    std::vector<int> q;
    for (const auto &[value, count] : runs) q.insert(q.end(), static_cast<size_t>(count), value);
    return q;
  }

  void testMottTrim() {
    using Trimming::mottTrim;
    // «Плохо — хорошо — плохо» → середина.
    std::vector<int> q = qRuns({{5, 10}, {40, 20}, {5, 10}});
    Trimming::Kept k = mottTrim(q, 40, 0.05);
    QCOMPARE(k.begin, 10); QCOMPARE(k.end, 30);
    // Всё хорошее → всё; всё плохое → пусто.
    k = mottTrim(qRuns({{40, 30}}), 30, 0.05);
    QCOMPARE(k.begin, 0); QCOMPARE(k.end, 30);
    QCOMPARE(mottTrim(qRuns({{2, 20}}), 20, 0.05).length(), 0);
    QCOMPARE(mottTrim({}, 0, 0.05).length(), 0);
    // Предел ошибки: Q15 (ошибка 0,032) сохраняется при пределе 0,05 и отрезается при 0,01.
    q = qRuns({{15, 10}, {40, 20}, {15, 10}});
    k = mottTrim(q, 40, 0.05);
    QCOMPARE(k.begin, 0); QCOMPARE(k.end, 40);
    k = mottTrim(q, 40, 0.01);
    QCOMPARE(k.begin, 10); QCOMPARE(k.end, 30);
    // Одиночное плохое основание внутри хорошего отрезка не разрывает его.
    q = qRuns({{40, 20}, {8, 1}, {40, 20}});
    k = mottTrim(q, 41, 0.05);
    QCOMPARE(k.begin, 0); QCOMPARE(k.end, 41);
    // Равные суммы: более длинный отрезок (s = 0 у Q10 при пределе 0,1), затем левый.
    q = qRuns({{10, 3}, {40, 5}, {10, 3}});
    k = mottTrim(q, 11, 0.1);
    QCOMPARE(k.begin, 0); QCOMPARE(k.end, 11);
    q = qRuns({{40, 5}, {2, 10}, {40, 5}});
    k = mottTrim(q, 20, 0.05);
    QCOMPARE(k.begin, 0); QCOMPARE(k.end, 5);
    // Основания без качества — как Q0.
    k = mottTrim(qRuns({{40, 10}}), 15, 0.05);
    QCOMPARE(k.begin, 0); QCOMPARE(k.end, 10);
  }

  void testThresholdTrim() {
    using Trimming::thresholdTrim;
    Trimming::Kept k = thresholdTrim({10, 10, 30, 30, 10}, 5, 20);
    QCOMPARE(k.begin, 2); QCOMPARE(k.end, 4);
    k = thresholdTrim({10, 30}, 4, 20);              // справа — только основания с качеством
    QCOMPARE(k.begin, 1); QCOMPARE(k.end, 4);
    QCOMPARE(thresholdTrim({5, 5, 5}, 3, 20).length(), 0);
    k = thresholdTrim({30, 30}, 2, 20);
    QCOMPARE(k.begin, 0); QCOMPARE(k.end, 2);
    Trimming::Settings s;
    QCOMPARE(s.mode, Trimming::Settings::Mott);   // по умолчанию — Мотт, 0,05; порог 20; 50 оснований
    QCOMPARE(s.errorLimit, 0.05);
    QCOMPARE(s.minPhred, 20);
    QCOMPARE(s.minLength, 50);
    QVERIFY(!s.onLoad);
    s.mode = Trimming::Settings::Threshold;
    k = Trimming::keptRange({10, 10, 30, 30, 10}, 5, s);
    QCOMPARE(k.begin, 2); QCOMPARE(k.end, 4);
  }

  void testCliConsensusMode() {
    QCOMPARE(Cli::parseConsensusMode("majority"), 0);
    QCOMPARE(Cli::parseConsensusMode(" Quality "), 1);
    QCOMPARE(Cli::parseConsensusMode("quality-weighted"), 1);
    QCOMPARE(Cli::parseConsensusMode("best"), -1);
    QCOMPARE(static_cast<int>(ConsensusMode::Majority), 0);
    QCOMPARE(static_cast<int>(ConsensusMode::QualityWeighted), 1);
  }

  // ---------- язык интерфейса ----------
  void testChooseLanguage() {
    const QStringList avail{"ru"};
    QCOMPARE(I18n::chooseLanguage("auto", {"ru-RU", "en-US"}, avail), QString("ru"));
    QCOMPARE(I18n::chooseLanguage("", {"de-DE", "ru-RU"}, avail), QString("ru"));     // второй язык системы
    QCOMPARE(I18n::chooseLanguage("auto", {"en-GB", "ru-RU"}, avail), QString("en"));  // английский выше русского
    QCOMPARE(I18n::chooseLanguage("auto", {"de-DE"}, avail), QString("en"));           // перевода нет — английский
    QCOMPARE(I18n::chooseLanguage("auto", {"ru_RU"}, avail), QString("ru"));           // «_» вместо «-»
    QCOMPARE(I18n::chooseLanguage("ru", {"en-US"}, avail), QString("ru"));             // выбор пользователя важнее
    QCOMPARE(I18n::chooseLanguage(" EN ", {"ru-RU"}, avail), QString("en"));
    QCOMPARE(I18n::chooseLanguage("fr", {"fr-FR"}, avail), QString("en"));             // выбран язык без перевода
    const QStringList many{"de", "es", "hi", "lv", "pt_BR", "ru", "zh_CN"};
    QCOMPARE(I18n::chooseLanguage("auto", {"zh-CN"}, many), QString("zh_CN"));
    QCOMPARE(I18n::chooseLanguage("auto", {"zh-Hans-CN"}, many), QString("zh_CN"));
    QCOMPARE(I18n::chooseLanguage("auto", {"zh"}, many), QString("zh_CN"));
    QCOMPARE(I18n::chooseLanguage("auto", {"zh-TW", "lv-LV"}, many), QString("lv"));  // традиционные иероглифы — не zh_CN
    QCOMPARE(I18n::chooseLanguage("auto", {"de-AT"}, many), QString("de"));
    QCOMPARE(I18n::chooseLanguage("auto", {"hi-IN"}, many), QString("hi"));
    QCOMPARE(I18n::chooseLanguage("zh_cn", {"en-US"}, many), QString("zh_CN"));       // настройка — без учёта регистра
    QCOMPARE(I18n::chooseLanguage("auto", {"pt-PT"}, many), QString("pt_BR"));        // тот же язык, другой регион
    QCOMPARE(I18n::chooseLanguage("auto", {"pt-BR"}, many), QString("pt_BR"));
    QCOMPARE(I18n::nativeName("en"), QString("English"));
    QCOMPARE(I18n::nativeName("ru"), QString("Русский"));
    QCOMPARE(I18n::nativeName("de"), QString("Deutsch"));
    QCOMPARE(I18n::nativeName("lv"), QString("Latviešu"));
    QCOMPARE(I18n::nativeName("es"), QString("Español"));
    QCOMPARE(I18n::nativeName("zh_CN"), QString("简体中文"));
    QCOMPARE(I18n::nativeName("pt_BR"), QString("Português (Brasil)"));
    QCOMPARE(I18n::current(), QString("en"));   // в тестах перевод не ставится
  }

  // ---- филогенетическое дерево (вкладка «🌳 Tree») ----
  static PhyloTree::Matrix matrixOf(int n, const std::vector<double> &upper) {
    PhyloTree::Matrix m;
    m.n = n;
    m.d.assign(static_cast<size_t>(n) * n, 0.0);
    m.sites.assign(static_cast<size_t>(n) * n, 100);
    size_t k = 0;
    for (int i = 0; i < n; ++i)
      for (int j = i + 1; j < n; ++j) m.d[static_cast<size_t>(i) * n + j] = m.d[static_cast<size_t>(j) * n + i] = upper[k++];
    return m;
  }
  static std::set<int> leavesUnder(const PhyloTree::Tree &t, int node) {
    std::set<int> out;
    std::vector<int> st{node};
    while (!st.empty()) {
      const int x = st.back();
      st.pop_back();
      const PhyloTree::Node &nd = t.nodes[static_cast<size_t>(x)];
      if (nd.children.empty()) out.insert(nd.leaf);
      for (int c : nd.children) st.push_back(c);
    }
    return out;
  }

  void testPrimerSiteLabels() {
    PrimerSite f; f.start = 119; f.end = 139;
    PrimerSite r; r.start = 435; r.end = 455; r.reverse = true;
    QCOMPARE(Primers::siteLabel(f), QString("+120–139"));
    QCOMPARE(Primers::siteLabel(r), QString::fromUtf8("−436–455"));
    QCOMPARE(Primers::sitesLabel({f, r}), QString::fromUtf8("+120–139, −436–455"));
    QCOMPARE(Primers::sitesLabel({f, r, f}, 2), QString::fromUtf8("+120–139, −436–455, …"));
    QCOMPARE(Primers::sitesLabel({}), QString::fromUtf8("—"));
  }

  void testTreeDistances() {
    // Гэпы, N, пробелы и концы строк не сравниваются; регистр не важен.
    const auto m = PhyloTree::distances({"ACGTACGTAC", "acgtacgtaa", "--GTNCGTAC-", "------------TTTT"}, PhyloTree::Model::PDistance);
    QCOMPARE(m.sitesAt(0, 1), 10);
    QVERIFY(qAbs(m.at(0, 1) - 0.1) < 1e-12);
    QCOMPARE(m.sitesAt(0, 2), 7);
    QCOMPARE(m.at(0, 2), 0.0);
    QCOMPARE(m.sitesAt(0, 3), 0);
    QCOMPARE(m.at(0, 3), -1.0);
    const auto jc = PhyloTree::distances({"ACGTACGTAC", "ACGTACGTAA"}, PhyloTree::Model::JukesCantor);
    QVERIFY(qAbs(jc.at(0, 1) - (-0.75 * std::log(1 - 4.0 / 3 * 0.1))) < 1e-12);
    QCOMPARE(PhyloTree::jukesCantor(0.8), PhyloTree::kMaxJukesCantor);
    // Строка 3 ни с кем не перекрывается — выпадает; остальные остаются.
    QCOMPARE(PhyloTree::completeSubset(m, 5), (std::vector<int>{0, 1, 2}));
    QCOMPARE(PhyloTree::completeSubset(m, 8), (std::vector<int>{0, 1}));
  }

  void testTreeNeighborJoining() {
    // Аддитивные расстояния дерева ((A:1,B:2):1,(C:1,D:3)): NJ восстанавливает его точно.
    const auto m = matrixOf(4, {3, 3, 5, 4, 6, 4});
    PhyloTree::Tree t = PhyloTree::neighborJoining(m);
    double total = 0;
    for (const auto &nd : t.nodes) if (nd.parent >= 0) total += nd.length;
    QVERIFY(qAbs(total - 8.0) < 1e-9);
    bool split = false;   // есть узел, под которым ровно {A, B} или {C, D}
    for (size_t i = 0; i < t.nodes.size(); ++i) {
      const auto l = leavesUnder(t, static_cast<int>(i));
      if (l == std::set<int>{0, 1} || l == std::set<int>{2, 3}) split = true;
    }
    QVERIFY(split);
    QCOMPARE(PhyloTree::leafOrder(t).size(), size_t(4));
    // Корень по середине самого длинного пути (B–D = 6): обе ветви корня ведут к листьям на 3.
    double far0 = 0, far1 = 0;
    for (int leafNode : PhyloTree::leafOrder(t)) {
      const double d = PhyloTree::depth(t, leafNode);
      if (leavesUnder(t, t.nodes[static_cast<size_t>(t.root)].children[0]).count(t.nodes[static_cast<size_t>(leafNode)].leaf))
        far0 = std::max(far0, d);
      else far1 = std::max(far1, d);
    }
    QVERIFY(qAbs(far0 - 3) < 1e-9 && qAbs(far1 - 3) < 1e-9);
    // Корень по внешней группе: один из детей корня — лист C.
    t = PhyloTree::neighborJoining(m, 2);
    bool outgroupAtRoot = false;
    for (int c : t.nodes[static_cast<size_t>(t.root)].children)
      if (t.nodes[static_cast<size_t>(c)].leaf == 2) outgroupAtRoot = true;
    QVERIFY(outgroupAtRoot);
  }

  void testTreeUpgmaAndNewick() {
    const auto m = matrixOf(4, {2, 10, 10, 10, 10, 4});
    PhyloTree::Tree t = PhyloTree::upgma(m);
    const auto &root = t.nodes[static_cast<size_t>(t.root)];
    QCOMPARE(root.children.size(), size_t(2));
    std::set<std::set<int>> sides{leavesUnder(t, root.children[0]), leavesUnder(t, root.children[1])};
    QCOMPARE(sides, (std::set<std::set<int>>{{0, 1}, {2, 3}}));
    for (int leafNode : PhyloTree::leafOrder(t)) QVERIFY(qAbs(PhyloTree::depth(t, leafNode) - 5) < 1e-9);   // ультраметрично

    const PhyloTree::Result r = PhyloTree::build({"AAAA", "AAAT"}, PhyloTree::Model::PDistance,
                                                 PhyloTree::Method::NeighborJoining, 1);
    QCOMPARE(PhyloTree::newick(r.tree, {"A", "B"}), QString("(A:0.125,B:0.125);"));
    QCOMPARE(PhyloTree::newick(r.tree, {"read 1.ab1", "it's"}), QString("('read 1.ab1':0.125,'it''s':0.125);"));
    PhyloTree::Tree one = PhyloTree::neighborJoining(matrixOf(1, {}));
    QCOMPARE(PhyloTree::newick(one, {"X"}), QString("X;"));
  }
};

QTEST_MAIN(TestChromaZ)
#include "test_main.moc"

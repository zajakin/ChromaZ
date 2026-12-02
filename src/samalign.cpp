#include "samalign.h"
#include <QBuffer>
#include <QCoreApplication>
#include <QFile>
#include <QProcess>
#include <algorithm>

namespace {
// Сообщения для окна (контекст перевода ToolIO); в пакетном режиме переводчика нет — по-английски.
struct Text {
  Q_DECLARE_TR_FUNCTIONS(ToolIO)
};
} // namespace

namespace Sam {

bool parseLine(const QString &line, SamRecord &rec) {
  if (line.isEmpty() || line.startsWith(QLatin1Char('@'))) return false;
  const QStringList f = line.split(QLatin1Char('\t'));
  if (f.size() < 11) return false;
  bool okFlag = false, okPos = false;
  SamRecord r;
  r.qname = f[0];
  r.flag = f[1].toInt(&okFlag);
  r.pos = f[3].toInt(&okPos);
  if (!okFlag || !okPos || r.qname.isEmpty()) return false;
  r.cigar = f[5];
  for (int i = 11; i < f.size(); ++i) {
    if (!f[i].startsWith(QLatin1String("AS:i:"))) continue;
    bool ok = false;
    const int v = f[i].mid(5).toInt(&ok);
    if (ok) { r.hasScore = true; r.score = v; }
  }
  rec = std::move(r);
  return true;
}

std::map<QString, SamRecord> primaryRecords(QIODevice &samFile) {
  std::map<QString, SamRecord> out;
  while (!samFile.atEnd()) {
    QString line = QString::fromUtf8(samFile.readLine());
    while (line.endsWith(QLatin1Char('\n')) || line.endsWith(QLatin1Char('\r'))) line.chop(1);
    SamRecord r;
    if (!parseLine(line, r) || r.secondaryOrSupplementary()) continue;
    out.emplace(r.qname, std::move(r));   // emplace не заменяет уже найденную запись
  }
  return out;
}

std::map<QString, SamRecord> primaryRecords(const QString &samText) {
  QByteArray data = samText.toUtf8();
  QBuffer buf(&data);
  buf.open(QIODevice::ReadOnly);
  return primaryRecords(buf);
}

bool toPairwise(const QString &ref, const QString &read, int pos1, const QString &cigar,
                QString &alignedRef, QString &alignedRead) {
  struct Op { int len; char op; };
  std::vector<Op> ops;
  qint64 num = 0;
  bool haveNum = false;
  for (QChar c : cigar) {
    if (c.isDigit()) {
      num = num * 10 + c.digitValue();
      if (num > 1000000000) return false;
      haveNum = true;
    } else {
      if (!haveNum) return false;              // "*" или операция без длины
      ops.push_back({static_cast<int>(num), c.toLatin1()});
      num = 0;
      haveNum = false;
    }
  }
  if (haveNum || ops.empty()) return false;

  size_t first = 0, last = ops.size();
  int leftClip = 0, rightClip = 0;
  if (ops.front().op == 'S') { leftClip = ops.front().len; first = 1; }
  if (last > first && ops.back().op == 'S') { rightClip = ops.back().len; last = ops.size() - 1; }
  qint64 qCore = 0, rCore = 0;
  for (size_t i = first; i < last; ++i) {
    switch (ops[i].op) {
    case 'M': case '=': case 'X': qCore += ops[i].len; rCore += ops[i].len; break;
    case 'I': qCore += ops[i].len; break;
    case 'D': case 'N': rCore += ops[i].len; break;
    case 'P': break;
    default: return false;                     // H (жёсткая обрезка), S внутри, неизвестные операции
    }
  }
  const qint64 N = ref.length(), L = read.length();
  if (leftClip + qCore + rightClip != L) return false;
  const qint64 r0 = pos1 - 1;
  if (pos1 < 1 || r0 + rCore > N) return false;

  QString a, b;
  a.reserve(static_cast<qsizetype>(N + L));
  b.reserve(static_cast<qsizetype>(N + L));
  // Левый мягко обрезанный конец: прижат к началу выравнивания, лишнее свисает за левый край.
  const qint64 overL = std::max<qint64>(0, leftClip - r0);
  const qint64 fitL = leftClip - overL;
  for (qint64 i = 0; i < overL; ++i) { a += QLatin1Char('-'); b += read[i]; }
  for (qint64 i = 0; i < r0 - fitL; ++i) { a += ref[i]; b += QLatin1Char('-'); }
  for (qint64 i = 0; i < fitL; ++i) { a += ref[r0 - fitL + i]; b += read[overL + i]; }
  // Выровненная часть.
  qint64 ri = r0, qi = leftClip;
  for (size_t k = first; k < last; ++k) {
    const int len = ops[k].len;
    switch (ops[k].op) {
    case 'M': case '=': case 'X': for (int j = 0; j < len; ++j) { a += ref[ri++]; b += read[qi++]; } break;
    case 'I': for (int j = 0; j < len; ++j) { a += QLatin1Char('-'); b += read[qi++]; } break;
    case 'D': case 'N': for (int j = 0; j < len; ++j) { a += ref[ri++]; b += QLatin1Char('-'); } break;
    default: break;
    }
  }
  // Правый мягко обрезанный конец: прижат к концу выравнивания, лишнее свисает за правый край.
  const qint64 fitR = std::min<qint64>(rightClip, N - ri);
  for (qint64 i = 0; i < fitR; ++i) { a += ref[ri++]; b += read[qi++]; }
  for (qint64 i = fitR; i < rightClip; ++i) { a += QLatin1Char('-'); b += read[qi++]; }
  while (ri < N) { a += ref[ri++]; b += QLatin1Char('-'); }

  alignedRef = std::move(a);
  alignedRead = std::move(b);
  return true;
}

} // namespace Sam

namespace ToolIO {

QString sanitizeSequence(const QString &seq) {
  QString s(seq.length(), QLatin1Char('N'));
  for (qsizetype i = 0; i < seq.length(); ++i) {
    const char u = static_cast<char>(seq[i].toUpper().toLatin1());
    if (u == 'A' || u == 'C' || u == 'G' || u == 'T') s[i] = QLatin1Char(u);
  }
  return s;
}

QByteArray fasta(const QString &name, const QString &seq) {
  QByteArray out = ">" + name.toUtf8() + "\n";
  const QByteArray s = seq.toLatin1();
  for (qsizetype i = 0; i < s.size(); i += 80) out += s.mid(i, 80) + "\n";
  return out;
}

QByteArray fastq(const std::vector<ToolRead> &reads) {
  QByteArray out;
  for (const ToolRead &r : reads) {
    const QByteArray seq = r.seq.toLatin1();
    QByteArray qual(seq.size(), 'I');
    for (qsizetype i = 0; i < seq.size() && i < static_cast<qsizetype>(r.qual.size()); ++i)
      qual[i] = static_cast<char>(std::clamp(r.qual[static_cast<size_t>(i)], 0, 93) + 33);
    out += "@" + r.name.toUtf8() + "\n" + seq + "\n+\n" + qual + "\n";
  }
  return out;
}

QString stderrSummary(const QByteArray &stderrText, int headLines, int tailLines) {
  QStringList lines;
  for (const QString &l : QString::fromLocal8Bit(stderrText).split(QLatin1Char('\n')))
    if (!l.trimmed().isEmpty()) lines << l.trimmed();
  if (lines.size() > headLines + tailLines) {
    QStringList shortList = lines.mid(0, headLines);
    shortList << QStringLiteral("…");
    shortList << lines.mid(lines.size() - tailLines);
    lines = shortList;
  }
  return lines.join(QLatin1Char('\n'));
}

bool writeFile(const QString &path, const QByteArray &data, QString *error) {
  QFile f(path);
  if (f.open(QIODevice::WriteOnly) && f.write(data) == data.size() && f.flush()) return true;
  if (error) *error = Text::tr("Could not write %1: %2").arg(path, f.errorString());
  return false;
}

bool runProgram(const QString &program, const QStringList &args, const QString &workDir,
                const std::atomic<bool> &cancel, const QString &displayName, QString *error) {
  if (error) error->clear();
  QProcess p;
  p.setWorkingDirectory(workDir);
  p.setStandardOutputFile(QProcess::nullDevice());   // результат программы пишут в файлы (-S, -o)
  p.start(program, args);
  if (!p.waitForStarted(30000)) {
    if (error) *error = Text::tr("%1 could not be started (%2): %3").arg(displayName, program, p.errorString());
    return false;
  }
  // waitForFinished() у уже завершённого процесса возвращает false — поэтому проверяется состояние.
  while (p.state() != QProcess::NotRunning) {
    if (cancel.load()) {
      p.kill();
      p.waitForFinished(5000);
      return false;
    }
    p.waitForFinished(100);
  }
  const QString details = stderrSummary(p.readAllStandardError());
  const QString tail = details.isEmpty() ? QString() : QStringLiteral(":\n") + details;
  if (p.exitStatus() != QProcess::NormalExit) {
    if (error) *error = Text::tr("%1 stopped unexpectedly%2").arg(displayName, tail.isEmpty() ? QStringLiteral(".") : tail);
    return false;
  }
  if (p.exitCode() != 0) {
    if (error) *error = Text::tr("%1 failed (exit code %2)%3").arg(displayName).arg(p.exitCode()).arg(tail.isEmpty() ? QStringLiteral(".") : tail);
    return false;
  }
  return true;
}

} // namespace ToolIO

#include "seqexport.h"
#include <QSaveFile>
#include <algorithm>

namespace SeqExport {

QString fasta(const std::vector<Record> &records, int lineLength) {
  QString out;
  const int width = std::max(1, lineLength);
  for (const Record &r : records) {
    out += QLatin1Char('>') + r.name + QLatin1Char('\n');
    for (int i = 0; i < r.seq.size(); i += width) out += r.seq.mid(i, width) + QLatin1Char('\n');
    if (r.seq.isEmpty()) out += QLatin1Char('\n');
  }
  return out;
}

QString qualityString(const std::vector<int> &quality, int length, bool *defaultUsed) {
  QString q;
  q.reserve(length);
  for (int i = 0; i < length; ++i) {
    int v = 20;
    if (i < static_cast<int>(quality.size()) && quality[static_cast<size_t>(i)] >= 0) v = quality[static_cast<size_t>(i)];
    else if (defaultUsed) *defaultUsed = true;
    q += QChar(33 + std::clamp(v, 0, 93));
  }
  return q;
}

QString fastq(const std::vector<Record> &records, bool *defaultUsed) {
  QString out;
  for (const Record &r : records) {
    out += QLatin1Char('@') + r.name + QLatin1Char('\n') + r.seq + QStringLiteral("\n+\n");
    out += qualityString(r.quality, static_cast<int>(r.seq.size()), defaultUsed) + QLatin1Char('\n');
  }
  return out;
}

namespace {

void putU32(QByteArray &b, int off, quint32 v) {
  b[off] = char((v >> 24) & 0xFF);
  b[off + 1] = char((v >> 16) & 0xFF);
  b[off + 2] = char((v >> 8) & 0xFF);
  b[off + 3] = char(v & 0xFF);
}

void appendU32(QByteArray &b, quint32 v) {
  const char bytes[4] = {char((v >> 24) & 0xFF), char((v >> 16) & 0xFF), char((v >> 8) & 0xFF), char(v & 0xFF)};
  b.append(bytes, 4);
}

} // namespace

QByteArray scfV3(const Ab1Data &d, const QString &name) {
  // Основания без удалённых (пробел): буква, пик, качество.
  QByteArray letters;
  std::vector<quint32> peaks;
  std::vector<int> quals;
  for (int i = 0; i < d.sequence.size(); ++i) {
    const QChar c = d.sequence[i];
    if (c == QLatin1Char(' ') || c == QLatin1Char('-')) continue;
    letters.append(c.toUpper().toLatin1());
    peaks.push_back(i < static_cast<int>(d.basePositions.size()) ? static_cast<quint32>(std::max(0, d.basePositions[static_cast<size_t>(i)])) : 0u);
    quals.push_back(i < static_cast<int>(d.qualityScores.size()) ? d.qualityScores[static_cast<size_t>(i)] : 0);
  }
  const std::vector<int> *channels[4] = {&d.traceA, &d.traceC, &d.traceG, &d.traceT};
  size_t numSamples = 0;
  for (const auto *ch : channels) numSamples = std::max(numSamples, ch->size());
  const quint32 nBases = static_cast<quint32>(letters.size());
  const quint32 samplesOff = 128, basesOff = samplesOff + static_cast<quint32>(numSamples) * 4 * 2;
  const QByteArray comment = (QStringLiteral("NAME=") + name + QLatin1Char('\n')).toUtf8() + QByteArray(1, '\0');
  const quint32 commentsOff = basesOff + nBases * 12;

  QByteArray out(128, '\0');
  putU32(out, 0, 0x2e736366);   // «.scf»
  putU32(out, 4, static_cast<quint32>(numSamples));
  putU32(out, 8, samplesOff);
  putU32(out, 12, nBases);
  putU32(out, 16, 0);            // клип слева
  putU32(out, 20, 0);            // клип справа
  putU32(out, 24, basesOff);
  putU32(out, 28, static_cast<quint32>(comment.size()));
  putU32(out, 32, commentsOff);
  out.replace(36, 4, "3.00");
  putU32(out, 40, 2);            // 2 байта на отсчёт
  // Отсчёты: каналы подряд, двойное разностное кодирование (обратное декодированию в parseScf).
  for (const auto *ch : channels) {
    std::vector<quint32> x(numSamples, 0);
    for (size_t i = 0; i < numSamples && i < ch->size(); ++i) x[i] = static_cast<quint32>(std::clamp((*ch)[i], 0, 65535));
    for (int pass = 0; pass < 2; ++pass) {
      quint32 prev = 0;
      for (size_t i = 0; i < numSamples; ++i) { const quint32 cur = x[i]; x[i] = (cur - prev) & 0xFFFFu; prev = cur; }
    }
    for (size_t i = 0; i < numSamples; ++i) { out.append(char((x[i] >> 8) & 0xFF)); out.append(char(x[i] & 0xFF)); }
  }
  // Основания: пики, вероятности A, C, G, T (качество — в канале названного основания), буквы, резерв.
  for (quint32 p : peaks) appendU32(out, p);
  const char order[4] = {'A', 'C', 'G', 'T'};
  for (char base : order)
    for (quint32 i = 0; i < nBases; ++i)
      out.append(letters[static_cast<int>(i)] == base ? char(std::clamp(quals[static_cast<size_t>(i)], 0, 255)) : char(0));
  out.append(letters);
  out.append(QByteArray(static_cast<int>(nBases) * 3, '\0'));
  out.append(comment);
  return out;
}

bool writeFile(const QString &path, const QByteArray &bytes, QString *error) {
  QSaveFile f(path);
  if (!f.open(QIODevice::WriteOnly)) { if (error) *error = f.errorString(); return false; }
  if (f.write(bytes) != bytes.size()) { if (error) *error = f.errorString(); f.cancelWriting(); return false; }
  if (!f.commit()) { if (error) *error = f.errorString(); return false; }
  return true;
}

} // namespace SeqExport

#ifndef SAMALIGN_H
#define SAMALIGN_H

#include <QByteArray>
#include <QIODevice>
#include <QString>
#include <QStringList>
#include <map>
#include <vector>

// Общие части внешних выравнивателей (Bowtie 2, minimap2): разбор SAM, перевод записи SAM в пару
// строк выравнивания и файлы FASTA/FASTQ для программ. Только QtCore.

struct SamRecord {
  QString qname;
  int flag = 0;
  int pos = 0;                  // крайняя левая позиция выравнивания на референсе (с 1); 0 — нет
  QString cigar;                // "*" — нет
  bool hasScore = false;
  int score = 0;                // тег AS:i
  bool unmapped() const { return (flag & 0x4) != 0; }
  bool reverse() const { return (flag & 0x10) != 0; }
  bool secondaryOrSupplementary() const { return (flag & 0x900) != 0; }
};

namespace Sam {

// Строка записи SAM (поля через табуляцию). Заголовки '@' и повреждённые строки — false.
bool parseLine(const QString &line, SamRecord &rec);

// Первичные записи по имени рида: вторичные (0x100) и дополнительные (0x800) пропускаются, из
// нескольких первичных записей с одним именем берётся первая.
std::map<QString, SamRecord> primaryRecords(QIODevice &samFile);
std::map<QString, SamRecord> primaryRecords(const QString &samText);

// Пара строк одинаковой длины, содержащая ВЕСЬ референс ref и ВЕСЬ рид read (рид — в той
// ориентации, в которой выровнен; pos1 и cigar — из SAM):
// - M/=/X — колонка «референс/рид», I — '-' в референсе, D/N — '-' в риде;
// - мягко обрезанные концы (S) разворачиваются вдоль референса без гэпов: левый прижимается к
//   началу выравнивания, правый — к его концу; выступающее за край референса — свисающий конец
//   ('-' в референсе); остальной референс слева и справа — колонки с '-' в риде.
// false — CIGAR повреждён, не сходится с длиной рида или выходит за референс (рид не выровнен).
bool toPairwise(const QString &ref, const QString &read, int pos1, const QString &cigar,
                QString &alignedRef, QString &alignedRead);

} // namespace Sam

// Рид для внешней программы. seq — уже в нужной ориентации; qual — Phred по основаниям seq
// (пусто или короче seq — для недостающих Q40).
struct ToolRead {
  QString name;
  QString seq;
  std::vector<int> qual;
};

namespace ToolIO {

// Каждый символ — в верхний регистр; всё, кроме A/C/G/T/N, — N (длина не меняется).
QString sanitizeSequence(const QString &seq);
// FASTA с одной записью, по 80 символов в строке.
QByteArray fasta(const QString &name, const QString &seq);
// FASTQ, качество Phred+33 в пределах 0…93.
QByteArray fastq(const std::vector<ToolRead> &reads);
// Сообщение об ошибке программы: первые и последние строки stderr (справка в середине не нужна).
QString stderrSummary(const QByteArray &stderrText, int headLines = 2, int tailLines = 4);

} // namespace ToolIO

#endif // SAMALIGN_H

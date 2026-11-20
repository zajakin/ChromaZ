#ifndef AB1PARSER_H
#define AB1PARSER_H

#include <QString>
#include <vector>
#include "seqfeature.h"

struct Ab1Data {
  QString sequence;
  std::vector<int> traceA;
  std::vector<int> traceC;
  std::vector<int> traceG;
  std::vector<int> traceT;
  std::vector<int> basePositions;
  std::vector<int> qualityScores;
  bool isValid = false;
  QString errorMessage;
};

struct SequenceRecord {
  QString name;
  Ab1Data data;
  std::vector<SeqFeature> features;   // GenBank: признаки раздела FEATURES (без source)
  bool circular = false;              // GenBank: «circular» в строке LOCUS; SnapGene: флаг кольцевой молекулы
  std::vector<std::pair<QString, QString>> primers;   // SnapGene: праймеры файла (имя → 5'→3')

  SequenceRecord() = default;
  SequenceRecord(QString n, Ab1Data d) : name(std::move(n)), data(std::move(d)) {}
};

using FastqRecord = SequenceRecord;

class Ab1Parser {
public:
  static Ab1Data parse(const QString &filePath);
  static Ab1Data parseScf(const QString &filePath);
  static QString reverseComplement(const QString &seq);
  static Ab1Data getOrientedData(const Ab1Data &orig, bool isRC);
};

class SequenceFileParser {
public:
  static QString parseFastaOrGb(const QString &filePath);
  // keep[i] — загружать i-ю непустую запись (в порядке файла); пустой keep — все записи.
  static std::vector<SequenceRecord> parseFastaOrGbRecords(const QString &filePath, const std::vector<bool> &keep = {});
  static std::vector<SequenceRecord> parseFastq(const QString &filePath, const std::vector<bool> &keep = {});
  static std::vector<SequenceRecord> parseTxt(const QString &filePath);
  // Файл SnapGene .dna (шаг 6.15): последовательность, кольцевой флаг, аннотации и праймеры.
  // Пустой результат — файл не SnapGene или повреждён (причина — в error).
  static std::vector<SequenceRecord> parseSnapGene(const QString &filePath, QString *error = nullptr);
  // Длины (число оснований) непустых записей — без загрузки последовательностей в память
  // (первый проход для больших наборов ридов). Нумерация — та же, что у keep.
  static std::vector<int> recordLengthsFastaOrGb(const QString &filePath);
  static std::vector<int> recordLengthsFastq(const QString &filePath);

private:
  static std::vector<SequenceRecord> readFastaOrGb(const QString &filePath, const std::vector<bool> &keep,
                                                   std::vector<int> *lengths);
  static std::vector<SequenceRecord> readFastq(const QString &filePath, const std::vector<bool> &keep,
                                               std::vector<int> *lengths);
};

#endif // AB1PARSER_H
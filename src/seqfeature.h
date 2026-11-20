#ifndef SEQFEATURE_H
#define SEQFEATURE_H

#include <QJsonObject>
#include <QString>
#include <utility>
#include <vector>

// Признак (аннотация) последовательности из раздела FEATURES записи GenBank. Только QtCore.
struct SeqFeature {
  struct Part {
    int start = 0;   // полуоткрытый интервал [start, end), с 0, в координатах последовательности
    int end = 0;
    bool operator==(const Part &o) const { return start == o.start && end == o.end; }
  };
  QString type;                // ключ GenBank: CDS, gene, promoter, …
  QString name;                // /label, /gene, /product, /locus_tag, первые 30 символов /note или тип
  // Части в таком порядке, что последовательность признака — склейка частей (прямая цепь), а при
  // reverse — её обратный комплемент.
  std::vector<Part> parts;
  bool reverse = false;        // признак на обратной цепи
  bool partial5 = false;       // 5'-конец неполный (знак < или > в расположении)
  bool partial3 = false;
  int codonStart = 1;          // /codon_start (1–3)
  int translTable = 0;         // /transl_table (номер NCBI); 0 — не задано
  std::vector<std::pair<QString, QString>> qualifiers;   // без /translation; значения без кавычек

  int lowest() const;          // наименьшее начало части; -1 — частей нет
  int highest() const;         // наибольший конец части
  QString qualifier(const QString &key) const;   // первое значение или пустая строка
};

namespace SeqFeatures {

// Предел числа признаков записи и частей признака (лишние признаки отбрасываются).
inline constexpr int kMaxFeatures = 10000;
inline constexpr int kMaxParts = 100;

// Расположение GenBank → части, цепь, неполные концы: n, n..m, <n..m, n..>m, complement(…), join(…),
// order(…) и их вложения. false — расположение не поддерживается (ссылка на другую запись
// «J00194.1:100..202», «n^m», «n.m», части на разных цепях) или с ошибкой; f не меняется.
bool parseLocation(const QString &location, SeqFeature &f);

// Обратно: расположение GenBank (координаты с 1).
QString formatLocation(const SeqFeature &f);

// Имя признака по квалификаторам.
QString featureName(const QString &type, const std::vector<std::pair<QString, QString>> &qualifiers);

// Последовательность признака (со сплайсингом и с учётом цепи) из последовательности без гэпов;
// части за пределами последовательности обрезаются.
QString featureSequence(const SeqFeature &f, const QString &ungapped);

// Части в пределах длины последовательности, их не больше kMaxParts.
bool fitsLength(const SeqFeature &f, int length);

// Признак в проекте (.ChromaZ) и обратно; false — неверная структура или слишком много частей.
QJsonObject toJson(const SeqFeature &f);
bool fromJson(const QJsonObject &o, SeqFeature &f);

} // namespace SeqFeatures

#endif // SEQFEATURE_H

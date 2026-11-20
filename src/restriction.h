#ifndef RESTRICTION_H
#define RESTRICTION_H

#include <QString>
#include <vector>

// Ферменты рестрикции: разбор базы REBASE, поиск сайтов и разрезов. Только QtCore.
struct RestEnzyme {
  QString name;
  QString motif;       // сайт узнавания (коды IUPAC), прописные
  int cutIdx = 0;      // разрез перед основанием с этим номером от начала сайта (может выходить за сайт)
  bool enabled = true; // показывать на экране (выбор пользователя)
};

namespace Restriction {

// Строка файла REBASE (bionetc.txt: имя и сайт, например «EcoRI G^AATTC» или «BsaI GGTCTC(1/5)»)
// → фермент (enabled = true). false — строка не описывает фермент: комментарий, заголовок, короткий
// (< 3) или неверный сайт; out не меняется.
bool parseRebaseLine(const QString &line, RestEnzyme &out);

// Основание последовательности подходит под код IUPAC мотива (регистр не важен).
bool matchIupac(QChar seqChar, QChar motifChar);

// Начала (с 0) совпадений сайта в последовательности без гэпов, по возрастанию.
std::vector<int> siteStarts(const RestEnzyme &enz, const QString &ungapped);

// Разрезы: позиция «перед основанием» (с 0) для каждого сайта (начало сайта + cutIdx); только
// разрезы внутри последовательности (0 < разрез < длина), по возрастанию.
std::vector<int> cutPositions(const RestEnzyme &enz, const QString &ungapped);

// Разрезы по имени фермента. Записи с одним именем (изошизомеры, несколько сайтов) объединяются:
// позиции без повторов, по возрастанию; мотив — первой записи; enabled — хотя бы одна запись
// включена. Только ферменты, которые режут; по алфавиту имён.
struct EnzymeCuts {
  QString name;
  QString motif;
  std::vector<int> cuts;
  bool enabled = false;
};
std::vector<EnzymeCuts> cutsByName(const std::vector<RestEnzyme> &enzymes, const QString &ungapped);

// Число определённых оснований сайта (без N): «Site ≥ 6 bp» в подборках ферментов (BglI GCCNNNNNGGC — 6).
int specificSiteLength(const QString &motif);

} // namespace Restriction

#endif // RESTRICTION_H

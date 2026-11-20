#ifndef SEQSEARCH_H
#define SEQSEARCH_H

#include <QString>
#include <vector>

// Поиск в последовательностях без гэпов (шаг 6.9). Только QtCore.
namespace SeqSearch {

struct Options {
  bool iupac = false;     // коды IUPAC в запросе (N — любое основание; как в поиске сайтов рестрикции)
  int mismatches = 0;     // до 3 несовпадений, без инделов
  bool protein = false;   // белковый запрос: поиск по шести рамкам
};

struct Hit {
  int start = 0;          // в последовательности без гэпов (нуклеотиды)
  int length = 0;         // нуклеотидов
  bool reverse = false;   // найден обратный комплемент запроса / в обратной рамке
  int frame = 0;          // белковый поиск: +1…+3, −1…−3; ДНК — 0
  int mismatches = 0;
};

// ДНК: запрос и его обратный комплемент (если он другой). Порядок — по началу; одно место — один раз.
std::vector<Hit> findDna(const QString &text, const QString &query, const Options &opt);

// Белок: перевод text в шести рамкам (table — geneticcode.h); X в запросе — любая аминокислота.
// Найденное — в нуклеотидных координатах прямой цепи. Порядок — по началу.
std::vector<Hit> findProtein(const QString &text, const QString &query, int table, int mismatches);

// Запрос без пробелов и знаков: ДНК — буквы (и '-' удаляются), белок — буквы и '*'.
QString cleanQuery(const QString &query, bool protein);

} // namespace SeqSearch

#endif // SEQSEARCH_H

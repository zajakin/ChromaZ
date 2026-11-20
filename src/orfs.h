#ifndef ORFS_H
#define ORFS_H

#include <QString>
#include <vector>

// Открытые рамки считывания (шаг 6.8). Только QtCore.
namespace Orfs {

enum class StartMode {
  Atg,                // старт — ATG
  AtgAndAlternative,  // ATG и альтернативные старты таблицы (GeneticCode::startCodons)
  StopToStop,         // от стоп-кодона до стоп-кодона
};

struct Orf {
  int start = 0, end = 0;   // [start, end) в последовательности без гэпов, со стоп-кодоном
  bool reverse = false;     // на обратной цепи
  int frame = 1;            // +1…+3, −1…−3 — как строки ORF (сдвиг рамки + 1, со знаком цепи)
  int aaLength = 0;         // аминокислот (без стопа)
  bool hasStop = true;      // false — доходит до конца последовательности без стоп-кодона (partial)
};

// Все ORF не короче minAa аминокислот на обеих цепях; на один стоп-кодон — одна ORF от самого
// раннего старта. Порядок — по началу, затем по рамке.
std::vector<Orf> findOrfs(const QString &seq, int table, int minAa, StartMode mode);

// Белок ORF (без завершающего стопа) и её ДНК (5'→3' по цепи ORF).
QString orfDna(const QString &seq, const Orf &orf);
QString orfProtein(const QString &seq, const Orf &orf, int table);

QString frameName(int frame);   // «+1» … «−3»

} // namespace Orfs

#endif // ORFS_H

#ifndef VARIANTS_H
#define VARIANTS_H

#include <QString>
#include <vector>
#include "seqfeature.h"

// Отличия консенсуса от референса (шаг 6.6, как «Align to Reference» в SnapGene). Только QtCore.
namespace Variants {

struct Read {
  QString row;                 // строка выравнивания рида ('-' — гэп, ' ' — удалённое основание)
  std::vector<int> quality;    // качество по колонкам (columnQualities); -1 — нет данных
  bool reverse = false;        // рид в обратной ориентации
};

struct Event {
  enum Type { SNV, MNV, Insertion, Deletion, Ambiguous, NoCoverage };
  Type type = SNV;
  int colStart = 0, colEnd = 0;   // колонки выравнивания (включительно)
  // Позиции референса без гэпов (с 1, включительно). Вставка — между refFrom и refFrom + 1
  // (refFrom = 0 — перед первым основанием).
  int refFrom = 0, refTo = 0;
  QString refAllele;              // основания референса; вставка — пусто
  QString consAllele;             // основания консенсуса; делеция и «нет покрытия» — пусто
  int depth = 0;                  // ридов, покрывающих событие целиком
  int supportFwd = 0;             // из них с аллелем консенсуса: прямых ридов…
  int supportRev = 0;             // …и обратных; -1 — неприменимо (неоднозначность)
  double meanQ = -1.0;            // среднее качество оснований этих ридов (делеция — соседних); -1 — нет данных
  int consQ = -1;                 // наименьшее качество консенсуса по колонкам события; -1 — нет
  QString feature;                // признаки референса, в которые попадает событие (через запятую)
  QString effect;                 // последствие в CDS

  QString position() const;       // «123», «123..125», «123^124»
  QString typeName() const;       // «SNV», «MNV», «insertion», «deletion», «ambiguous», «no coverage»
};

// refRow и consRow — строки master-выравнивания с общими колонками; consQuality — качество колонок
// консенсуса (шаг 6.3); reads — риды контига; features — аннотации референса (координаты без гэпов);
// table — таблица кода (geneticcode.h) для CDS без поддерживаемого /transl_table.
// Колонки одного типа подряд (колонки, где гэп и у референса, и у консенсуса, не мешают) — одно
// событие; соседние замены — MNV. Гэп консенсуса там, где нет ни одного рида, — «no coverage».
// Части ридов за концами референса не сравниваются (это не вставки).
std::vector<Event> find(const QString &refRow, const QString &consRow, const std::vector<int> &consQuality,
                        const std::vector<Read> &reads, const std::vector<SeqFeature> &features, int table);

// Последствие события в CDS: замена — «D41G (GAT→GGT)», синонимичная — «D41= (GAT→GAC)», стоп —
// «D41* (nonsense)», «*41W (stop lost)», «(start lost)»; инделы — «frameshift» или «in-frame, ±n aa».
// Пустая строка — событие вне кодирующей части или неприменимо. refUngapped — референс без гэпов.
QString cdsEffect(const SeqFeature &cds, const QString &refUngapped, const Event &e, int table);

QString tsvHeader();
QString tsvLine(const Event &e);

struct Summary {
  int differences = 0;   // события, кроме «no coverage»
  int uncovered = 0;     // участки референса без ридов
};
Summary summarize(const std::vector<Event> &events);

} // namespace Variants

#endif // VARIANTS_H

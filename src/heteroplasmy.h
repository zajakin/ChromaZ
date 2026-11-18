#ifndef HETEROPLASMY_H
#define HETEROPLASMY_H

#include "ab1parser.h"
#include <QChar>
#include <QString>
#include <vector>

// Поиск точечной гетероплазмии (двойных пиков) в хроматограмме Сэнгера по методу PHFinder:
// Suárez Menéndez M. et al. (2023) PHFinder: assisted detection of point heteroplasmy in Sanger
// sequencing chromatograms. PeerJ 11:e16028, https://doi.org/10.7717/peerj.16028.
// Независимая реализация по описанию метода; код PHFinder (GPL-3) не использовался.

struct PhParams {
  double mainRatioPct = 20.0;    // MR: вторичный пик — не меньше MR % главного
  double secondaryRatio = 0.4;   // SR: вторичные пики трёх соседей слева и справа — не больше SR × вторичного
  double minMeanQuality = 40.0;  // AQ: минимальное среднее качество (Phred) анализируемого участка
};

struct PhCall {
  int baseIndex = -1;            // номер основания в ориентированных данных (с 0)
  char primary = 'N';            // канал с наибольшим сигналом в точке основания
  char secondary = 'N';          // канал со вторым по величине сигналом
  int primaryHeight = 0;
  int secondaryHeight = 0;
  double ratioPct = 0.0;         // 100 · secondaryHeight / primaryHeight
};

struct PhTrackResult {
  enum Status { NoTrace, OutsideRange, LowQuality, Analysed };
  Status status = NoTrace;
  double meanQuality = -1.0;     // −1 — нет данных о качестве (фильтр AQ не применялся)
  std::vector<PhCall> calls;     // по возрастанию baseIndex
};

// oriented — данные рида в ориентации отображения (после Ab1Parser::getOrientedData);
// [firstBase, lastBase] — анализируемые основания включительно (обрезаются по длине рида).
// Соседи для фильтра SR берутся из всего рида, поэтому граница участка вызову не мешает;
// основания, у которых в риде нет трёх соседей с какой-либо стороны, не рассматриваются.
PhTrackResult detectPointHeteroplasmy(const Ab1Data &oriented, int firstBase, int lastBase, const PhParams &p);

// Строка отчёта: попадание, рид без попаданий или трек, который не анализировался.
struct PhReportRow {
  enum Kind { Call, NoCalls, LowQuality, NoTrace, OutsideRegion, NotAligned, NotInContig };
  Kind kind = Call;
  QString track;
  quint64 trackUid = 0;          // для перехода из таблицы к треку (в TSV не пишется)
  bool reverse = false;          // рид показан обратным комплементом
  int refPos = 0;                // позиция референса без гэпов (с 1); 0 — левее референса или нет данных
  int column = 0;                // колонка выравнивания (с 1)
  int readBase = 0;              // номер основания рида в ориентации отображения (с 1)
  QChar called;                  // буква рида в этой колонке
  PhCall call;
  double meanQuality = -1.0;
};

// Ключ состояния для TSV: call, none, low_quality, no_trace, outside_region, not_aligned, not_in_contig.
QString phRowKindKey(PhReportRow::Kind kind);
// Таблица с заголовком, поля через табуляцию, строки через '\n'.
QString phReportTsv(const std::vector<PhReportRow> &rows);

#endif // HETEROPLASMY_H

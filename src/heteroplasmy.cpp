#include "heteroplasmy.h"
#include <QStringList>
#include <algorithm>
#include <array>

namespace {

constexpr int kNeighbours = 3;   // соседей с каждой стороны для фильтра SR

struct PeakPair {
  int h1 = 0, h2 = 0;            // наибольший и второй по величине сигнал в точке основания
  char c1 = 'N', c2 = 'N';
};

int sampleAt(const std::vector<int> &trace, int pos) {
  return (pos >= 0 && pos < static_cast<int>(trace.size())) ? trace[static_cast<size_t>(pos)] : 0;
}

PeakPair peaksAt(const Ab1Data &d, int pos) {
  // Порядок A, C, G, T; при равных значениях раньше идёт канал, стоящий раньше в этом порядке.
  std::array<std::pair<int, char>, 4> v = {{{sampleAt(d.traceA, pos), 'A'}, {sampleAt(d.traceC, pos), 'C'},
                                            {sampleAt(d.traceG, pos), 'G'}, {sampleAt(d.traceT, pos), 'T'}}};
  std::stable_sort(v.begin(), v.end(), [](const auto &a, const auto &b) { return a.first > b.first; });
  return {v[0].first, v[1].first, v[0].second, v[1].second};
}

QString tsvField(QString s) {
  s.replace('\t', ' ').replace('\n', ' ').replace('\r', ' ');
  return s;
}

} // namespace

PhTrackResult detectPointHeteroplasmy(const Ab1Data &d, int firstBase, int lastBase, const PhParams &p) {
  PhTrackResult r;
  const int n = static_cast<int>(d.basePositions.size());
  if (n == 0 || (d.traceA.empty() && d.traceC.empty() && d.traceG.empty() && d.traceT.empty())) return r;

  firstBase = std::max(firstBase, 0);
  lastBase = std::min(lastBase, n - 1);
  if (firstBase > lastBase) { r.status = PhTrackResult::OutsideRange; return r; }

  // AQ — среднее качество анализируемых оснований (если для них есть данные о качестве).
  const int qLast = std::min(lastBase, static_cast<int>(d.qualityScores.size()) - 1);
  if (qLast >= firstBase) {
    double sum = 0.0;
    for (int i = firstBase; i <= qLast; ++i) sum += d.qualityScores[static_cast<size_t>(i)];
    r.meanQuality = sum / (qLast - firstBase + 1);
    if (r.meanQuality < p.minMeanQuality) { r.status = PhTrackResult::LowQuality; return r; }
  }
  r.status = PhTrackResult::Analysed;

  // Пики нужны для участка и для трёх соседей с каждой стороны от него.
  const int from = std::max(0, firstBase - kNeighbours), to = std::min(n - 1, lastBase + kNeighbours);
  std::vector<PeakPair> peaks(static_cast<size_t>(to - from + 1));
  for (int i = from; i <= to; ++i) peaks[static_cast<size_t>(i - from)] = peaksAt(d, d.basePositions[static_cast<size_t>(i)]);

  const int candFirst = std::max(firstBase, kNeighbours), candLast = std::min(lastBase, n - 1 - kNeighbours);
  for (int i = candFirst; i <= candLast; ++i) {
    const PeakPair &pk = peaks[static_cast<size_t>(i - from)];
    if (pk.h1 <= 0 || pk.h2 <= 0) continue;
    // MR: вторичный пик не ниже MR % главного.
    if (100.0 * pk.h2 < p.mainRatioPct * pk.h1) continue;
    // SR: вторичный пик выделяется на фоне вторичных пиков соседей.
    const double limit = p.secondaryRatio * pk.h2;
    bool quiet = true;
    for (int k = i - kNeighbours; k <= i + kNeighbours && quiet; ++k)
      if (k != i && peaks[static_cast<size_t>(k - from)].h2 > limit) quiet = false;
    if (!quiet) continue;

    PhCall c;
    c.baseIndex = i;
    c.primary = pk.c1;
    c.secondary = pk.c2;
    c.primaryHeight = pk.h1;
    c.secondaryHeight = pk.h2;
    c.ratioPct = 100.0 * pk.h2 / pk.h1;
    r.calls.push_back(c);
  }
  return r;
}

QString phRowKindKey(PhReportRow::Kind kind) {
  switch (kind) {
  case PhReportRow::Call: return QStringLiteral("call");
  case PhReportRow::NoCalls: return QStringLiteral("none");
  case PhReportRow::LowQuality: return QStringLiteral("low_quality");
  case PhReportRow::NoTrace: return QStringLiteral("no_trace");
  case PhReportRow::OutsideRegion: return QStringLiteral("outside_region");
  case PhReportRow::NotAligned: return QStringLiteral("not_aligned");
  case PhReportRow::NotInContig: return QStringLiteral("not_in_contig");
  }
  return QString();
}

QString phReportTsv(const std::vector<PhReportRow> &rows) {
  QString out = QStringLiteral("track\tstrand\tstatus\tref_pos\tcolumn\tread_base\tcalled\tprimary\tsecondary\t"
                               "ratio_pct\tprimary_height\tsecondary_height\tmean_q\n");
  for (const PhReportRow &r : rows) {
    QStringList f;
    f << tsvField(r.track) << (r.reverse ? "-" : "+") << phRowKindKey(r.kind);
    if (r.kind == PhReportRow::Call) {
      f << (r.refPos > 0 ? QString::number(r.refPos) : QString()) << QString::number(r.column)
        << QString::number(r.readBase) << QString(r.called) << QString(QChar(r.call.primary))
        << QString(QChar(r.call.secondary)) << QString::number(r.call.ratioPct, 'f', 1)
        << QString::number(r.call.primaryHeight) << QString::number(r.call.secondaryHeight);
    } else {
      for (int k = 0; k < 9; ++k) f << QString();
    }
    f << (r.meanQuality >= 0 ? QString::number(r.meanQuality, 'f', 1) : QString());
    out += f.join('\t') + '\n';
  }
  return out;
}

#include "consensus.h"
#include <algorithm>

namespace {

inline bool isGapChar(QChar c) { return c == QLatin1Char('-') || c == QLatin1Char(' '); }

constexpr int kDefaultQ = 20;        // качество основания без данных
constexpr int kAmbiguityMargin = 10; // разность весов лучшей и второй буквы, ниже которой — N
constexpr int kMaxQuality = 93;

int letterIndex(QChar b) {
  switch (b.unicode()) {
  case 'A': return 0;
  case 'C': return 1;
  case 'G': return 2;
  case 'T': return 3;
  default: return -1;
  }
}

const QChar kLetters[4] = {QLatin1Char('A'), QLatin1Char('C'), QLatin1Char('G'), QLatin1Char('T')};

// Код IUPAC пары разных оснований (индексы letterIndex).
QChar iupacPair(int a, int b) {
  if (a > b) std::swap(a, b);
  if (a == 0 && b == 2) return QLatin1Char('R');   // A G
  if (a == 1 && b == 3) return QLatin1Char('Y');   // C T
  if (a == 1 && b == 2) return QLatin1Char('S');   // C G
  if (a == 0 && b == 3) return QLatin1Char('W');   // A T
  if (a == 2 && b == 3) return QLatin1Char('K');   // G T
  if (a == 0 && b == 1) return QLatin1Char('M');   // A C
  return QLatin1Char('N');
}

// Голоса одной колонки.
struct ColumnVotes {
  int count[4] = {0, 0, 0, 0};   // Majority: число букв A, C, G, T
  int active = 0;                // Majority: буквы, кроме N (и коды IUPAC)
  int gapVotes = 0;
  int weight[4] = {0, 0, 0, 0};  // QualityWeighted: сумма Q
  int gapWeight = 0;
  QChar firstLetter;             // поиск SNP: встретилась ли вторая, отличная буква
  bool differs = false;
};

QChar majorityCall(const ColumnVotes &v, bool iupac) {
  if (v.active == 0 || v.gapVotes > v.active) return QLatin1Char('-');
  const int maxCount = *std::max_element(v.count, v.count + 4);
  int top = 0, topIdx = -1;
  for (int i = 0; i < 4; ++i) if (v.count[i] == maxCount) { ++top; if (topIdx < 0) topIdx = i; }
  if (top == 1) return kLetters[topIdx];
  if (iupac) {
    // Ровно две буквы, обе лучшие, остальных нет.
    int present[4], n = 0;
    for (int i = 0; i < 4; ++i) if (v.count[i] > 0) present[n++] = i;
    if (n == 2) return iupacPair(present[0], present[1]);
  }
  return QLatin1Char('N');
}

QChar weightedCall(const ColumnVotes &v, bool iupac) {
  const int total = v.weight[0] + v.weight[1] + v.weight[2] + v.weight[3];
  if (total <= 0 || v.gapWeight > total) return QLatin1Char('-');
  int b1 = 0;
  for (int i = 1; i < 4; ++i) if (v.weight[i] > v.weight[b1]) b1 = i;
  int b2 = -1;
  for (int i = 0; i < 4; ++i) if (i != b1 && (b2 < 0 || v.weight[i] > v.weight[b2])) b2 = i;
  if (v.weight[b2] > 0 && v.weight[b1] - v.weight[b2] < kAmbiguityMargin) {
    if (iupac) {
      bool others = false;
      for (int i = 0; i < 4; ++i) if (i != b1 && i != b2 && v.weight[i] > 0) others = true;
      if (!others) return iupacPair(b1, b2);
    }
    return QLatin1Char('N');
  }
  return kLetters[b1];
}

int callQuality(const ColumnVotes &v, QChar call) {
  const int idx = letterIndex(call);
  if (idx < 0) return 0;
  int rival = v.gapWeight;
  for (int i = 0; i < 4; ++i) if (i != idx) rival = std::max(rival, v.weight[i]);
  return std::clamp(v.weight[idx] - rival, 0, kMaxQuality);
}

} // namespace

std::vector<int> columnQualities(const QString &read, const std::vector<int> &q, bool rc) {
  std::vector<int> out(static_cast<size_t>(read.length()), -1);
  const int qn = static_cast<int>(q.size());
  int raw = 0;
  for (int c = 0; c < read.length(); ++c) {
    const QChar ch = read[c];
    if (ch == QLatin1Char('-')) continue;
    if (ch != QLatin1Char(' ') && ch.isLetter()) {
      const int qi = rc ? qn - 1 - raw : raw;
      if (qi >= 0 && qi < qn) out[static_cast<size_t>(c)] = q[static_cast<size_t>(qi)];
    }
    ++raw;   // удалённое основание (' ') тоже занимает позицию в исходном риде
  }
  return out;
}

ConsensusResult buildConsensus(const std::vector<QString> &rows, const std::vector<std::vector<int>> &quals,
                               int maxCols, bool iupac, ConsensusMode mode) {
  ConsensusResult res;
  if (maxCols <= 0) return res;

  std::vector<ColumnVotes> votes(static_cast<size_t>(maxCols));
  for (size_t r = 0; r < rows.size(); ++r) {
    const QString &s = rows[r];
    const std::vector<int> *rq = r < quals.size() ? &quals[r] : nullptr;
    auto qAt = [&](int c) {
      const int v = (rq && c < static_cast<int>(rq->size())) ? (*rq)[static_cast<size_t>(c)] : -1;
      return v >= 0 ? v : kDefaultQ;
    };
    // «Пролёт» рида: первая и последняя буква.
    int first = -1, last = -1;
    for (int i = 0; i < s.length(); ++i) if (!isGapChar(s[i])) { first = i; break; }
    for (int i = s.length() - 1; i >= 0; --i) if (!isGapChar(s[i])) { last = i; break; }
    if (first < 0) continue;
    last = std::min(last, maxCols - 1);

    int prevQ = qAt(first);   // качество ближайшего основания левее (внутри пролёта оно всегда есть)
    for (int col = first; col <= last; ++col) {
      ColumnVotes &v = votes[static_cast<size_t>(col)];
      const QChar b = s[col].toUpper();
      if (isGapChar(b)) {
        v.gapVotes++;
        int next = col + 1;   // ближайшее основание правее
        while (next <= last && isGapChar(s[next])) ++next;
        const int nextQ = next <= last ? qAt(next) : prevQ;
        const int w = std::min(prevQ, nextQ);
        // Весь отрезок гэпов до next голосует одним весом.
        for (int g = col; g < next && g <= last; ++g) {
          if (g != col) votes[static_cast<size_t>(g)].gapVotes++;
          votes[static_cast<size_t>(g)].gapWeight += w;
        }
        col = next - 1;
        continue;
      }
      prevQ = qAt(col);
      if (b == QLatin1Char('N') || !b.isLetter()) continue;
      v.active++;
      const int li = letterIndex(b);
      if (li >= 0) { v.count[li]++; v.weight[li] += prevQ; }
      if (v.firstLetter.isNull()) v.firstLetter = b;
      else if (b != v.firstLetter) v.differs = true;
    }
  }

  res.consensus.reserve(maxCols);
  res.quality.assign(static_cast<size_t>(maxCols), 0);
  for (int col = 0; col < maxCols; ++col) {
    const ColumnVotes &v = votes[static_cast<size_t>(col)];
    const QChar out = mode == ConsensusMode::QualityWeighted ? weightedCall(v, iupac) : majorityCall(v, iupac);
    res.consensus += out;
    res.quality[static_cast<size_t>(col)] = callQuality(v, out);
    if (out != QLatin1Char('-') && v.active >= 2 && v.differs) res.snpColumns.push_back(col);
  }
  return res;
}

std::vector<float> gcWindow(const QString &seq, int window) {
  const int n = static_cast<int>(seq.size());
  std::vector<int> gcPrefix(static_cast<size_t>(n) + 1, 0), atPrefix(static_cast<size_t>(n) + 1, 0);
  for (int i = 0; i < n; ++i) {
    const char c = seq[i].toUpper().toLatin1();
    const bool gc = c == 'G' || c == 'C' || c == 'S', at = c == 'A' || c == 'T' || c == 'W';
    gcPrefix[static_cast<size_t>(i) + 1] = gcPrefix[static_cast<size_t>(i)] + (gc ? 1 : 0);
    atPrefix[static_cast<size_t>(i) + 1] = atPrefix[static_cast<size_t>(i)] + (at ? 1 : 0);
  }
  std::vector<float> out(static_cast<size_t>(n), -1.0f);
  const int half = std::max(1, window) / 2;
  for (int i = 0; i < n; ++i) {
    const int a = std::max(0, i - half), b = std::min(n, a + std::max(1, window));
    const int a2 = std::max(0, b - std::max(1, window));   // у правого края окно сдвигается влево
    const int g = gcPrefix[static_cast<size_t>(b)] - gcPrefix[static_cast<size_t>(a2)];
    const int t = atPrefix[static_cast<size_t>(b)] - atPrefix[static_cast<size_t>(a2)];
    if (g + t > 0) out[static_cast<size_t>(i)] = 100.0f * g / (g + t);
  }
  return out;
}

ConsensusResult buildConsensus(const std::vector<QString> &rows, int maxCols, bool iupac) {
  return buildConsensus(rows, {}, maxCols, iupac, ConsensusMode::Majority);
}

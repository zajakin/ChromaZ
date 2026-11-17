#include "consensus.h"
#include <algorithm>

namespace {

inline bool isGapChar(QChar c) { return c == QLatin1Char('-') || c == QLatin1Char(' '); }

} // namespace

ConsensusResult buildConsensus(const std::vector<QString> &rows, int maxCols, bool iupac) {
  ConsensusResult res;
  if (maxCols <= 0) return res;

  // «Пролёт» каждого рида: первая и последняя буква.
  const size_t R = rows.size();
  std::vector<int> first(R, -1), last(R, -1);
  for (size_t r = 0; r < R; ++r) {
    const QString &s = rows[r];
    for (int i = 0; i < s.length(); ++i) if (!isGapChar(s[i])) { first[r] = i; break; }
    for (int i = s.length() - 1; i >= 0; --i) if (!isGapChar(s[i])) { last[r] = i; break; }
  }

  res.consensus.reserve(maxCols);
  for (int col = 0; col < maxCols; ++col) {
    int countA = 0, countC = 0, countG = 0, countT = 0, active = 0, gapVotes = 0;
    QChar firstLetter;          // для поиска SNP: встретилась ли вторая, отличная буква
    bool differs = false;

    for (size_t r = 0; r < R; ++r) {
      if (first[r] < 0 || col < first[r] || col > last[r]) continue;
      const QChar b = rows[r][col].toUpper();
      if (isGapChar(b)) { gapVotes++; continue; }
      if (b == QLatin1Char('N') || !b.isLetter()) continue;
      active++;
      if (b == QLatin1Char('A')) countA++;
      else if (b == QLatin1Char('C')) countC++;
      else if (b == QLatin1Char('G')) countG++;
      else if (b == QLatin1Char('T')) countT++;
      if (firstLetter.isNull()) firstLetter = b;
      else if (b != firstLetter) differs = true;
    }

    if (active == 0 || gapVotes > active) { res.consensus += QLatin1Char('-'); continue; }

    const int maxCount = std::max({countA, countC, countG, countT});
    const int topCount = (countA == maxCount) + (countC == maxCount) + (countG == maxCount) + (countT == maxCount);
    QChar out = QLatin1Char('N');
    if (topCount == 1) {
      if (countA == maxCount) out = QLatin1Char('A');
      else if (countC == maxCount) out = QLatin1Char('C');
      else if (countG == maxCount) out = QLatin1Char('G');
      else out = QLatin1Char('T');
    } else if (iupac) {
      if (countA > 0 && countG > 0 && countC == 0 && countT == 0) out = QLatin1Char('R');
      else if (countC > 0 && countT > 0 && countA == 0 && countG == 0) out = QLatin1Char('Y');
      else if (countG > 0 && countC > 0 && countA == 0 && countT == 0) out = QLatin1Char('S');
      else if (countA > 0 && countT > 0 && countC == 0 && countG == 0) out = QLatin1Char('W');
      else if (countG > 0 && countT > 0 && countA == 0 && countC == 0) out = QLatin1Char('K');
      else if (countA > 0 && countC > 0 && countG == 0 && countT == 0) out = QLatin1Char('M');
    }
    res.consensus += out;
    if (active >= 2 && differs) res.snpColumns.push_back(col);
  }
  return res;
}

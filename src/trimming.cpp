#include "trimming.h"
#include <cmath>

namespace Trimming {

Kept mottTrim(const std::vector<int> &q, int n, double errorLimit) {
  constexpr double eps = 1e-9;   // суммы одинаковых слагаемых в разном порядке отличаются в последнем знаке
  const int qn = static_cast<int>(q.size());
  double prefix = 0.0;
  double minPrefix = 0.0;   // наименьшая префиксная сумма левее текущего конца
  int minIdx = 0;           // её номер (при равенстве — самый левый: отрезок длиннее)
  double best = 0.0;
  Kept kept;
  for (int e = 1; e <= n; ++e) {
    const int qv = (e - 1) < qn ? q[static_cast<size_t>(e - 1)] : 0;
    prefix += errorLimit - std::pow(10.0, -qv / 10.0);
    const double sum = prefix - minPrefix;
    const int len = e - minIdx;
    if (sum > best + eps || (sum > eps && std::fabs(sum - best) <= eps && len > kept.length())) {
      best = sum;
      kept = {minIdx, e};
    }
    if (prefix < minPrefix - eps) { minPrefix = prefix; minIdx = e; }
  }
  if (best <= eps) return {};
  return kept;
}

Kept thresholdTrim(const std::vector<int> &q, int n, int minPhred) {
  const int qn = static_cast<int>(q.size());
  int start = 0;
  while (start < n && start < qn && q[static_cast<size_t>(start)] < minPhred) start++;
  int end = n - 1;
  while (end >= start && end < qn && q[static_cast<size_t>(end)] < minPhred) end--;
  if (start >= n) return {n, n};
  return {start, end + 1};
}

Kept keptRange(const std::vector<int> &q, int n, const Settings &s) {
  return s.mode == Settings::Mott ? mottTrim(q, n, s.errorLimit) : thresholdTrim(q, n, s.minPhred);
}

} // namespace Trimming

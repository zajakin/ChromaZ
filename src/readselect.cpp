#include "readselect.h"
#include <algorithm>
#include <numeric>
#include <random>

namespace ReadSelection {

std::vector<bool> random(int total, int n, quint32 seed) {
  total = std::max(0, total);
  n = std::clamp(n, 0, total);
  std::vector<bool> keep(static_cast<size_t>(total), false);
  std::vector<int> idx(static_cast<size_t>(total));
  std::iota(idx.begin(), idx.end(), 0);
  // Частичное перемешивание Фишера — Йетса. std::shuffle и uniform_int_distribution в разных
  // стандартных библиотеках дают разные последовательности, а выход mt19937 одинаков везде.
  std::mt19937 rng(seed);
  for (int i = 0; i < n; ++i) {
    const int j = i + static_cast<int>(rng() % static_cast<quint32>(total - i));
    std::swap(idx[static_cast<size_t>(i)], idx[static_cast<size_t>(j)]);
    keep[static_cast<size_t>(idx[static_cast<size_t>(i)])] = true;
  }
  return keep;
}

std::vector<bool> longest(const std::vector<int> &lengths, int n) {
  const int total = static_cast<int>(lengths.size());
  n = std::clamp(n, 0, total);
  std::vector<int> idx(static_cast<size_t>(total));
  std::iota(idx.begin(), idx.end(), 0);
  std::stable_sort(idx.begin(), idx.end(), [&](int a, int b) {
    return lengths[static_cast<size_t>(a)] > lengths[static_cast<size_t>(b)];
  });
  std::vector<bool> keep(static_cast<size_t>(total), false);
  for (int i = 0; i < n; ++i) keep[static_cast<size_t>(idx[static_cast<size_t>(i)])] = true;
  return keep;
}

qint64 estimatedBytes(const std::vector<int> &lengths) {
  qint64 bases = 0;
  for (int l : lengths) bases += l;
  return bases * 10;
}

} // namespace ReadSelection

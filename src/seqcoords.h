#ifndef SEQCOORDS_H
#define SEQCOORDS_H

#include <QString>
#include <algorithm>
#include <utility>
#include <vector>

// Отображения «колонка ↔ позиция без гэпов» для строки выравнивания. Гэп — '-' или ' ' (удалённое
// основание рида), остальные символы — основания. Построение — O(L), запросы — O(1). Только QtCore.
struct SeqCoords {
  QString row;                 // строка, по которой построены отображения (неявно разделяемая копия)
  QString ungapped;            // основания строки подряд
  std::vector<int> posAtCol;   // колонка → позиция (с 1) основания в ней или ближайшего левее; 0 — левее первого
  std::vector<int> colOfPos;   // позиция p (с 1) → колонка: colOfPos[p - 1]
  bool built = false;

  static bool isGap(QChar c) { return c == QLatin1Char('-') || c == QLatin1Char(' '); }

  bool isFor(const QString &s) const { return built && row == s; }

  void build(const QString &s) {
    row = s;
    ungapped.clear();
    ungapped.reserve(s.size());
    posAtCol.assign(static_cast<size_t>(s.size()), 0);
    colOfPos.clear();
    int pos = 0;
    for (int c = 0; c < s.size(); ++c) {
      if (!isGap(s[c])) {
        ++pos;
        ungapped += s[c];
        colOfPos.push_back(c);
      }
      posAtCol[static_cast<size_t>(c)] = pos;
    }
    built = true;
  }

  int length() const { return static_cast<int>(colOfPos.size()); }   // число оснований

  // Позиция (с 1) для колонки: основание в ней или ближайшее левее; левее строки — 0, правее — последняя.
  int posAt(int col) const {
    if (col < 0 || posAtCol.empty()) return 0;
    if (col >= static_cast<int>(posAtCol.size())) return length();
    return posAtCol[static_cast<size_t>(col)];
  }

  // Колонка основания с позицией pos (с 1); -1 — такого основания нет.
  int colOf(int pos) const {
    if (pos < 1 || pos > length()) return -1;
    return colOfPos[static_cast<size_t>(pos - 1)];
  }

  // Основания в колонках [c0, c1] → полуинтервал индексов в ungapped [from, to) (с 0); пусто — from == to.
  std::pair<int, int> ungappedRange(int c0, int c1) const {
    if (c1 < c0) std::swap(c0, c1);
    const int from = posAt(c0 - 1);   // оснований левее c0
    const int to = posAt(c1);         // оснований до c1 включительно
    return {from, std::max(from, to)};
  }
};

#endif // SEQCOORDS_H

#ifndef TRIMMING_H
#define TRIMMING_H

#include <vector>

// Обрезка концов рида по качеству. Только стандартная библиотека.
namespace Trimming {

// Сохраняемый отрезок рида [begin, end) (номера оснований с 0); begin == end — сохранять нечего.
struct Kept {
  int begin = 0;
  int end = 0;
  int length() const { return end - begin; }
};

// Модифицированный алгоритм Мотта: каждому основанию — s = limit − 10^(−Q/10) (основание без
// качества — Q = 0); сохраняется отрезок с наибольшей суммой s (алгоритм Кадане; при равенстве
// сумм — более длинный, затем левый). Наибольшая сумма ≤ 0 — сохранять нечего.
// q — качество Phred, n — число оснований рида (q может быть короче).
Kept mottTrim(const std::vector<int> &q, int n, double errorLimit);

// Прежнее правило: с каждого конца отрезаются основания с Q < minPhred до первого основания с
// Q ≥ minPhred. Справа отрезаются только основания, для которых есть качество.
Kept thresholdTrim(const std::vector<int> &q, int n, int minPhred);

// Настройки обрезки (Edit → Trim settings…).
struct Settings {
  enum Mode { Mott, Threshold };
  Mode mode = Mott;
  double errorLimit = 0.05;   // Mott: 0.001–0.5
  int minPhred = 20;          // Threshold
  int minLength = 50;         // риды, которые стали бы короче, не обрезаются; 0 — без ограничения
  bool onLoad = false;        // обрезать риды при загрузке
};

// Отрезок по настройкам (Mott или Threshold).
Kept keptRange(const std::vector<int> &q, int n, const Settings &s);

} // namespace Trimming

#endif // TRIMMING_H

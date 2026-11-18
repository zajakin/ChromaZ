#ifndef READSELECT_H
#define READSELECT_H

#include <QtGlobal>
#include <vector>

// Выбор ридов из большого файла FASTA/FASTQ (нанопоровые и другие наборы на тысячи записей):
// маска keep по номерам записей, исходный порядок сохраняется. Без зависимостей от GUI.
namespace ReadSelection {

inline constexpr int kDefaultMaxReadsPerFile = 2000;   // больше записей — спросить, сколько загрузить
inline constexpr int kDefaultSample = 500;
inline constexpr quint32 kSeed = 20261117;              // фиксированное зерно: выборка повторяется

// n случайных записей из total (одинаково на всех платформах: свой перебор на std::mt19937).
std::vector<bool> random(int total, int n, quint32 seed = kSeed);
// n самых длинных записей; при равной длине — та, что раньше в файле.
std::vector<bool> longest(const std::vector<int> &lengths, int n);
// Оценка памяти на загрузку: ≈10 байт на основание (буква, качество, позиция пика).
qint64 estimatedBytes(const std::vector<int> &lengths);

} // namespace ReadSelection

#endif // READSELECT_H

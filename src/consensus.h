#ifndef CONSENSUS_H
#define CONSENSUS_H

#include <QString>
#include <vector>

// Консенсус по строкам выравнивания ридов контига. Не зависит от GUI.

enum class ConsensusMode {
  Majority,          // большинство букв (шаг 1.2)
  QualityWeighted,   // голоса с весом качества Phred (как CAP3 в SnapGene и UGENE)
};

struct ConsensusResult {
  QString consensus;             // длина maxCols; '-' — нет букв или гэп победил
  std::vector<int> snpColumns;   // колонки с разными буквами, по возрастанию
  // Качество на колонку consensus (0–93): для A/C/G/T — вес выбранной буквы минус наибольший вес
  // соперника (другой буквы или гэпа), с весами режима QualityWeighted; '-', N и коды IUPAC — 0.
  std::vector<int> quality;
};

// Качество основания рида в каждой колонке строки выравнивания. Номер основания в исходном риде
// считается с учётом удалённых оснований (' ' тоже занимает позицию) и ориентации (rc — качество
// читается с конца массива). -1 — гэп, удалённое основание, не буква или нет данных о качестве.
std::vector<int> columnQualities(const QString &alignedRead, const std::vector<int> &quality, bool reverseComplement);

// rows — строки выравнивания ридов контига ('-' — гэп, ' ' — удалённое основание); quals[r] — качество
// строки r по колонкам (columnQualities); нет данных (пустой вектор, -1) — Q = 20.
// Гэп (и удалённое основание) голосует только внутри «пролёта» рида — между его первой и последней
// буквой; поля слева и справа от рида не голосуют.
// Majority: если гэпов строго больше, чем букв, в консенсус идёт '-'; при равенстве остаётся буква;
// при равенстве лучших букв — N (или код IUPAC пары).
// QualityWeighted: A/C/G/T голосуют весом Q, гэп — весом min(Q соседних оснований этого рида), N и
// коды IUPAC не голосуют. Гэп побеждает, если его вес больше суммы весов букв. Если у второй буквы
// вес больше 0, а разность весов лучшей и второй меньше 10, — N (код IUPAC пары, если других букв
// нет). Без противоречия буква ставится при любом Q. Риды без качества дают тот же результат, что
// Majority.
ConsensusResult buildConsensus(const std::vector<QString> &rows, const std::vector<std::vector<int>> &quals,
                               int maxCols, bool iupac, ConsensusMode mode);

// GC % в окне window оснований вокруг каждой позиции последовательности без гэпов (у краёв окно
// сдвигается внутрь; последовательность короче окна — вся). Считаются только A, C, G, T (и S как G/C,
// W как A/T); нет таких оснований — -1.
std::vector<float> gcWindow(const QString &ungapped, int window = 50);

// Режим большинства без данных о качестве.
ConsensusResult buildConsensus(const std::vector<QString> &rows, int maxCols, bool iupac);

#endif // CONSENSUS_H

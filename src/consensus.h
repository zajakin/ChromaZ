#ifndef CONSENSUS_H
#define CONSENSUS_H

#include <QString>
#include <vector>

// Консенсус по строкам выравнивания ридов контига. Не зависит от GUI.

struct ConsensusResult {
  QString consensus;             // длина maxCols; '-' — нет букв или большинство за гэп
  std::vector<int> snpColumns;   // колонки с разными буквами, по возрастанию
};

// rows — строки выравнивания ридов контига ('-' — гэп, ' ' — удалённое основание).
// Гэп (и удалённое основание) голосует только внутри «пролёта» рида — между его первой и
// последней буквой; поля слева и справа от рида не голосуют. Если гэпов строго больше, чем букв,
// в консенсус идёт '-'; при равенстве остаётся буква.
ConsensusResult buildConsensus(const std::vector<QString> &rows, int maxCols, bool iupac);

#endif // CONSENSUS_H

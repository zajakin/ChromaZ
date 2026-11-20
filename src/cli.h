#ifndef CLI_H
#define CLI_H

#include <QCommandLineParser>
#include <QString>

namespace Cli {

// Единое описание параметров командной строки (используется и для разбора, и для справки в программе).
void setupParser(QCommandLineParser &parser);
QString helpText();

// Индекс алгоритма (0..9) по имени (cap3, gotoh, nw, sw, blast, banded, wfa, clustal, bowtie2/bt2,
// minimap2/mm2) или числу; -1 при ошибке.
int parseAlgorithm(const QString &text);
// Индекс таблицы кода (0..2) по имени (standard, mito, bacterial) или числу; -1 при ошибке.
int parseTable(const QString &text);
// Режим консенсуса по имени: 0 — majority, 1 — quality (static_cast<int>(ConsensusMode)); -1 при ошибке.
int parseConsensusMode(const QString &text);
// Участок «начало-конец» (с 1; разделитель '-', '–', ':' или '..'); false при ошибке или конце раньше начала.
bool parseRegion(const QString &text, int &start, int &end);

} // namespace Cli

#endif // CLI_H

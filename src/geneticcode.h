#ifndef GENETICCODE_H
#define GENETICCODE_H

#include <QString>
#include <QStringList>

// Генетический код: перевод кодонов и последовательностей, стартовые кодоны. Только QtCore.
// Таблицы (номер — как в списке «Code» на панели): 0 — стандартная (NCBI 1),
// 1 — митохондриальная позвоночных (NCBI 2), 2 — бактериальная и пластидная (NCBI 11).
namespace GeneticCode {

inline constexpr int kTableCount = 3;

// Аминокислота (однобуквенный код, '*' — стоп) для кодона из A, C, G, T в любом регистре.
// Кодон не из трёх букв или с другим символом (N, коды IUPAC, гэп, пробел) — ' '.
QChar translateCodon(const QString &codon, int table);

// Перевод последовательности без гэпов с позиции frame (0–2): по букве на кодон, неполный кодон в
// конце отбрасывается; кодон, который нельзя перевести, — 'X'.
QString translate(const QString &seq, int frame, int table);

// Строка шести рамок над строкой выравнивания (с гэпами '-' и удалёнными основаниями ' '):
// frame 0–2 — прямые рамки +1…+3, 3–5 — рамки −1…−3 обратного комплемента. Буква кодона стоит в
// колонке его среднего основания, остальные колонки — пробелы; длина равна длине строки.
QString alignedFrameLine(const QString &gappedRow, int frame, int table);

// Номер таблицы по номеру NCBI (/transl_table): 1 → 0, 2 → 1, 11 → 2; другие — -1 (не поддерживается).
int tableForNcbi(int ncbiTable);

// Стартовые кодоны: стандартная таблица — ATG; митохондриальная — ATT, ATC, ATA, ATG, GTG (NCBI 2);
// бактериальная — ATG, GTG, TTG, CTG, ATT, ATC, ATA (NCBI 11).
const QStringList &startCodons(int table);
bool isStartCodon(const QString &codon, int table);

} // namespace GeneticCode

#endif // GENETICCODE_H

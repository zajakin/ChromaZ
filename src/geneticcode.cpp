#include "geneticcode.h"
#include "ab1parser.h"
#include <algorithm>
#include <vector>

namespace GeneticCode {

namespace {

// Аминокислоты в порядке кодонов NCBI: первое основание T, C, A, G (медленно), затем второе и
// третье в том же порядке.
const char *const kTables[kTableCount] = {
    "FFLLSSSSYY**CC*WLLLLPPPPHHQQRRRRIIIMTTTTNNKKSSRRVVVVAAAADDEEGGGG",   // 1: стандартная
    "FFLLSSSSYY**CCWWLLLLPPPPHHQQRRRRIIMMTTTTNNKKSS**VVVVAAAADDEEGGGG",   // 2: митохондриальная позвоночных
    "FFLLSSSSYY**CC*WLLLLPPPPHHQQRRRRIIIMTTTTNNKKSSRRVVVVAAAADDEEGGGG",   // 11: бактериальная и пластидная
};

int baseIndex(QChar c) {
  switch (c.unicode()) {
  case 'T': case 't': return 0;
  case 'C': case 'c': return 1;
  case 'A': case 'a': return 2;
  case 'G': case 'g': return 3;
  default: return -1;
  }
}

int validTable(int table) { return (table >= 0 && table < kTableCount) ? table : 0; }

} // namespace

QChar translateCodon(const QString &codon, int table) {
  if (codon.length() != 3) return QLatin1Char(' ');
  const int b0 = baseIndex(codon[0]), b1 = baseIndex(codon[1]), b2 = baseIndex(codon[2]);
  if (b0 < 0 || b1 < 0 || b2 < 0) return QLatin1Char(' ');
  return QLatin1Char(kTables[validTable(table)][b0 * 16 + b1 * 4 + b2]);
}

QString translate(const QString &seq, int frame, int table) {
  QString out;
  if (frame < 0) frame = 0;
  out.reserve(std::max<qsizetype>(0, (seq.length() - frame) / 3));
  for (qsizetype i = frame; i + 2 < seq.length(); i += 3) {
    const QChar aa = translateCodon(seq.mid(i, 3), table);
    out += aa == QLatin1Char(' ') ? QLatin1Char('X') : aa;
  }
  return out;
}

QString alignedFrameLine(const QString &gappedRow, int frame, int table) {
  const bool isReverse = frame >= 3;
  const int shift = frame % 3;
  const QString working = isReverse ? Ab1Parser::reverseComplement(gappedRow) : gappedRow;
  QString result(gappedRow.length(), QLatin1Char(' '));
  std::vector<int> colOf;
  QString ungapped;
  for (int col = 0; col < working.length(); ++col) {
    if (working[col] != QLatin1Char('-') && working[col] != QLatin1Char(' ')) {
      ungapped += working[col];
      colOf.push_back(col);
    }
  }
  for (int i = shift; i + 2 < ungapped.length(); i += 3) {
    const QChar aa = translateCodon(ungapped.mid(i, 3), table);
    if (aa == QLatin1Char(' ')) continue;
    int centerCol = colOf[static_cast<size_t>(i + 1)];
    if (isReverse) centerCol = static_cast<int>(gappedRow.length()) - 1 - centerCol;
    if (centerCol >= 0 && centerCol < result.length()) result[centerCol] = aa;
  }
  return result;
}

int tableForNcbi(int ncbiTable) {
  switch (ncbiTable) {
  case 1: return 0;
  case 2: return 1;
  case 11: return 2;
  default: return -1;
  }
}

const QStringList &startCodons(int table) {
  static const QStringList atgOnly{QStringLiteral("ATG")};
  static const QStringList mito{QStringLiteral("ATT"), QStringLiteral("ATC"), QStringLiteral("ATA"),
                                QStringLiteral("ATG"), QStringLiteral("GTG")};
  static const QStringList bacterial{QStringLiteral("ATG"), QStringLiteral("GTG"), QStringLiteral("TTG"),
                                     QStringLiteral("CTG"), QStringLiteral("ATT"), QStringLiteral("ATC"),
                                     QStringLiteral("ATA")};
  switch (validTable(table)) {
  case 1: return mito;
  case 2: return bacterial;
  default: return atgOnly;
  }
}

bool isStartCodon(const QString &codon, int table) {
  return startCodons(table).contains(codon.toUpper());
}

} // namespace GeneticCode

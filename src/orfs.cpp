#include "orfs.h"
#include "ab1parser.h"
#include "geneticcode.h"
#include <algorithm>

namespace Orfs {

namespace {

bool isStart(const QString &codon, int table, StartMode mode) {
  if (mode == StartMode::Atg) return codon.compare(QLatin1String("ATG"), Qt::CaseInsensitive) == 0;
  return GeneticCode::isStartCodon(codon, table);
}

// ORF одной цепи s (координаты этой цепи); reverse — для пересчёта в координаты прямой цепи.
void scanStrand(const QString &s, int table, int minAa, StartMode mode, bool reverse, std::vector<Orf> &out) {
  const int n = static_cast<int>(s.size());
  for (int shift = 0; shift < 3; ++shift) {
    int start = mode == StartMode::StopToStop ? shift : -1;   // самый ранний старт после предыдущего стопа
    int lastCodonEnd = shift;
    auto push = [&](int from, int to, bool stop) {
      Orf o;
      o.aaLength = (to - from) / 3 - (stop ? 1 : 0);
      if (o.aaLength < minAa || o.aaLength <= 0) return;
      o.hasStop = stop;
      o.reverse = reverse;
      o.frame = reverse ? -(shift + 1) : shift + 1;
      o.start = reverse ? n - to : from;
      o.end = reverse ? n - from : to;
      out.push_back(o);
    };
    for (int i = shift; i + 3 <= n; i += 3) {
      const QString codon = s.mid(i, 3);
      lastCodonEnd = i + 3;
      if (GeneticCode::translateCodon(codon, table) == QLatin1Char('*')) {
        if (start >= 0) push(start, i + 3, true);
        start = mode == StartMode::StopToStop ? i + 3 : -1;
        continue;
      }
      if (start < 0 && isStart(codon, table, mode)) start = i;
    }
    if (start >= 0 && lastCodonEnd > start) push(start, lastCodonEnd, false);   // без стоп-кодона у конца
  }
}

} // namespace

std::vector<Orf> findOrfs(const QString &seq, int table, int minAa, StartMode mode) {
  std::vector<Orf> out;
  const QString up = seq.toUpper();
  scanStrand(up, table, minAa, mode, false, out);
  scanStrand(Ab1Parser::reverseComplement(up), table, minAa, mode, true, out);
  std::stable_sort(out.begin(), out.end(), [](const Orf &a, const Orf &b) {
    if (a.start != b.start) return a.start < b.start;
    return a.frame > b.frame;
  });
  return out;
}

QString orfDna(const QString &seq, const Orf &orf) {
  const QString dna = seq.mid(orf.start, orf.end - orf.start).toUpper();
  return orf.reverse ? Ab1Parser::reverseComplement(dna) : dna;
}

QString orfProtein(const QString &seq, const Orf &orf, int table) {
  QString p = GeneticCode::translate(orfDna(seq, orf), 0, table);
  if (orf.hasStop && p.endsWith(QLatin1Char('*'))) p.chop(1);
  return p;
}

QString frameName(int frame) {
  return QString("%1%2").arg(frame > 0 ? QStringLiteral("+") : QStringLiteral("−")).arg(std::abs(frame));
}

} // namespace Orfs

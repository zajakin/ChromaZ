#include "variants.h"
#include "geneticcode.h"
#include <QStringList>
#include <algorithm>
#include <limits>
#include <set>

namespace Variants {

namespace {

inline bool isGap(QChar c) { return c == QLatin1Char('-') || c == QLatin1Char(' '); }
inline bool isAcgt(QChar c) {
  const char l = c.toUpper().toLatin1();
  return l == 'A' || l == 'C' || l == 'G' || l == 'T';
}

QChar complementBase(QChar c) {
  switch (c.toUpper().toLatin1()) {
  case 'A': return QLatin1Char('T');
  case 'C': return QLatin1Char('G');
  case 'G': return QLatin1Char('C');
  case 'T': return QLatin1Char('A');
  default: return QLatin1Char('N');
  }
}

enum ColType { Match, Neutral, Snv, Ins, Del, Amb, NoCov };

Event::Type eventType(ColType t, int length) {
  switch (t) {
  case Snv: return length > 1 ? Event::MNV : Event::SNV;
  case Ins: return Event::Insertion;
  case Del: return Event::Deletion;
  case Amb: return Event::Ambiguous;
  default: return Event::NoCoverage;
  }
}

// Кодирующая часть CDS: позиции референса (с 0) в порядке кодонов и обратная таблица.
struct CodingMap {
  std::vector<int> refPos;      // k-е основание кодирующей последовательности → позиция референса
  int lowest = 0;
  std::vector<int> indexOf;     // позиция референса − lowest → k; -1 — не в CDS
  QString seq;                  // кодирующая последовательность (с учётом цепи)
  bool reverse = false;
  int k(int pos) const {
    const int i = pos - lowest;
    return (i >= 0 && i < static_cast<int>(indexOf.size())) ? indexOf[static_cast<size_t>(i)] : -1;
  }
};

CodingMap codingMap(const SeqFeature &cds, const QString &ref) {
  CodingMap m;
  m.reverse = cds.reverse;
  for (const SeqFeature::Part &p : cds.parts)
    for (int x = p.start; x < p.end && x < ref.size(); ++x) m.refPos.push_back(x);
  if (cds.reverse) std::reverse(m.refPos.begin(), m.refPos.end());   // склейка частей, затем обратный комплемент
  m.lowest = std::max(0, cds.lowest());
  m.indexOf.assign(static_cast<size_t>(std::max(0, cds.highest() - m.lowest)), -1);
  for (size_t k = 0; k < m.refPos.size(); ++k) {
    const int i = m.refPos[k] - m.lowest;
    if (i >= 0 && i < static_cast<int>(m.indexOf.size()) && m.indexOf[static_cast<size_t>(i)] < 0)
      m.indexOf[static_cast<size_t>(i)] = static_cast<int>(k);
    const QChar b = ref[m.refPos[k]].toUpper();
    m.seq += cds.reverse ? complementBase(b) : b;
  }
  return m;
}

bool featureContains(const SeqFeature &f, int pos) {   // позиция референса с 0
  for (const SeqFeature::Part &p : f.parts) if (pos >= p.start && pos < p.end) return true;
  return false;
}

// Событие попадает в признак: замена/делеция — хотя бы одним основанием, вставка — между двумя его основаниями.
bool eventInFeature(const SeqFeature &f, const Event &e) {
  if (e.type == Event::Insertion) return featureContains(f, e.refFrom - 1) && featureContains(f, e.refFrom);
  for (int p = e.refFrom - 1; p <= e.refTo - 1; ++p) if (featureContains(f, p)) return true;
  return false;
}

} // namespace

QString Event::position() const {
  if (type == Insertion) return QString("%1^%2").arg(refFrom).arg(refFrom + 1);
  return refFrom == refTo ? QString::number(refFrom) : QString("%1..%2").arg(refFrom).arg(refTo);
}

QString Event::typeName() const {
  switch (type) {
  case SNV: return QStringLiteral("SNV");
  case MNV: return QStringLiteral("MNV");
  case Insertion: return QStringLiteral("insertion");
  case Deletion: return QStringLiteral("deletion");
  case Ambiguous: return QStringLiteral("ambiguous");
  case NoCoverage: return QStringLiteral("no coverage");
  }
  return {};
}

QString cdsEffect(const SeqFeature &cds, const QString &ref, const Event &e, int table) {
  if (e.type == Event::Ambiguous || e.type == Event::NoCoverage) return {};
  const int ncbi = GeneticCode::tableForNcbi(cds.translTable);
  if (ncbi >= 0) table = ncbi;
  const CodingMap m = codingMap(cds, ref);
  const int offset = std::clamp(cds.codonStart, 1, 3) - 1;
  if (e.type == Event::Insertion || e.type == Event::Deletion) {
    int delta = 0;
    if (e.type == Event::Insertion) {
      if (m.k(e.refFrom - 1) < 0 || m.k(e.refFrom) < 0) return {};
      delta = static_cast<int>(e.consAllele.size());
    } else {
      for (int p = e.refFrom - 1; p <= e.refTo - 1; ++p) if (m.k(p) >= 0) --delta;
      if (delta == 0) return {};
    }
    if (delta % 3 != 0) return QStringLiteral("frameshift");
    return QString("in-frame, %1%2 aa").arg(delta > 0 ? "+" : "−").arg(std::abs(delta) / 3);
  }
  // Замены: кодоны с изменёнными основаниями.
  QString mut = m.seq;
  std::set<int> codons;
  for (int i = 0; i < e.refAllele.size() && i < e.consAllele.size(); ++i) {
    const int k = m.k(e.refFrom - 1 + i);
    if (k < 0) continue;
    const QChar b = e.consAllele[i].toUpper();
    mut[k] = m.reverse ? complementBase(b) : b;
    if (k >= offset) codons.insert((k - offset) / 3);
  }
  QStringList parts;
  for (int c : codons) {
    const int at = offset + 3 * c;
    if (at + 3 > m.seq.size()) continue;
    const QString o = m.seq.mid(at, 3), n = mut.mid(at, 3);
    const QChar aaO = GeneticCode::translateCodon(o, table), aaN = GeneticCode::translateCodon(n, table);
    if (aaO == QLatin1Char(' ') || aaN == QLatin1Char(' ')) continue;
    QString item;
    if (aaN == aaO) item = QString("%1%2= (%3→%4)").arg(aaO).arg(c + 1).arg(o, n);
    else if (aaN == QLatin1Char('*')) item = QString("%1%2* (nonsense)").arg(aaO).arg(c + 1);
    else if (aaO == QLatin1Char('*')) item = QString("*%1%2 (stop lost)").arg(c + 1).arg(aaN);
    else item = QString("%1%2%3 (%4→%5)").arg(aaO).arg(c + 1).arg(aaN).arg(o, n);
    if (c == 0 && !cds.partial5 && GeneticCode::isStartCodon(o, table) && !GeneticCode::isStartCodon(n, table))
      item += QStringLiteral(" (start lost)");
    parts << item;
  }
  return parts.join(QStringLiteral(", "));
}

std::vector<Event> find(const QString &refRow, const QString &consRow, const std::vector<int> &consQuality,
                        const std::vector<Read> &reads, const std::vector<SeqFeature> &features, int table) {
  std::vector<Event> events;
  const int ncols = static_cast<int>(std::max(refRow.size(), consRow.size()));
  if (ncols == 0) return events;
  // Пролёты ридов и глубина по колонкам (разностный массив).
  std::vector<int> first(reads.size(), -1), last(reads.size(), -1);
  std::vector<int> diff(static_cast<size_t>(ncols) + 1, 0);
  for (size_t r = 0; r < reads.size(); ++r) {
    const QString &s = reads[r].row;
    for (int i = 0; i < s.size(); ++i) if (!isGap(s[i])) { first[r] = i; break; }
    for (int i = s.size() - 1; i >= 0; --i) if (!isGap(s[i])) { last[r] = i; break; }
    if (first[r] < 0) continue;
    last[r] = std::min(last[r], ncols - 1);
    diff[static_cast<size_t>(first[r])]++;
    diff[static_cast<size_t>(last[r]) + 1]--;
  }
  std::vector<int> depth(static_cast<size_t>(ncols), 0);
  for (int c = 0, d = 0; c < ncols; ++c) { d += diff[static_cast<size_t>(c)]; depth[static_cast<size_t>(c)] = d; }
  // Позиция референса без гэпов (с 1) по колонкам; пролёт референса — от первого до последнего основания.
  std::vector<int> refPos(static_cast<size_t>(ncols), 0);
  QString refUngapped;
  int refFirst = -1, refLast = -1;
  for (int c = 0, pos = 0; c < ncols; ++c) {
    if (c < refRow.size() && !isGap(refRow[c])) {
      ++pos;
      refUngapped += refRow[c].toUpper();
      if (refFirst < 0) refFirst = c;
      refLast = c;
    }
    refPos[static_cast<size_t>(c)] = pos;
  }

  auto colType = [&](int c) {
    const QChar r = c < refRow.size() ? refRow[c].toUpper() : QLatin1Char('-');
    const QChar k = c < consRow.size() ? consRow[c].toUpper() : QLatin1Char('-');
    const bool refBase = !isGap(r), consBase = !isGap(k);
    const int d = depth[static_cast<size_t>(c)];
    if (refBase) {
      if (d == 0) return NoCov;
      if (!consBase) return Del;
      if (!isAcgt(r)) return Match;        // неизвестное основание референса (N) — не отличие
      if (!isAcgt(k)) return Amb;
      return k == r ? Match : Snv;
    }
    // Вставка — только между основаниями референса: риды, выходящие за его концы, — не вставки.
    return (consBase && d > 0 && c > refFirst && c < refLast) ? Ins : Neutral;
  };

  auto finish = [&](ColType t, int c0, int c1, int typedCols) {
    Event e;
    e.type = eventType(t, typedCols);
    e.colStart = c0;
    e.colEnd = c1;
    for (int c = c0; c <= c1; ++c) {
      if (c < refRow.size() && !isGap(refRow[c])) e.refAllele += refRow[c].toUpper();
      if (c < consRow.size() && !isGap(consRow[c])) e.consAllele += consRow[c].toUpper();
    }
    if (t == NoCov) e.consAllele.clear();
    if (t == Ins) { e.refFrom = e.refTo = refPos[static_cast<size_t>(c0)]; }
    else { e.refFrom = refPos[static_cast<size_t>(c0)]; e.refTo = refPos[static_cast<size_t>(c1)]; }
    e.depth = std::numeric_limits<int>::max();
    for (int c = c0; c <= c1; ++c) if (colType(c) == t) e.depth = std::min(e.depth, depth[static_cast<size_t>(c)]);
    if (e.depth == std::numeric_limits<int>::max()) e.depth = 0;
    // Риды, покрывающие событие целиком: поддержка аллеля консенсуса и среднее качество.
    if (t != NoCov) {
      int fwd = 0, rev = 0, qCount = 0;
      double qSum = 0.0;
      for (size_t r = 0; r < reads.size(); ++r) {
        if (first[r] < 0 || first[r] > c0 || last[r] < c1) continue;
        const QString &s = reads[r].row;
        QString allele;
        for (int c = c0; c <= c1; ++c) if (c < s.size() && !isGap(s[c])) allele += s[c].toUpper();
        if (allele != e.consAllele) continue;
        (reads[r].reverse ? rev : fwd)++;
        const std::vector<int> &q = reads[r].quality;
        auto qAt = [&](int c) { return c >= 0 && c < static_cast<int>(q.size()) ? q[static_cast<size_t>(c)] : -1; };
        if (t == Del) {   // делеция: качество соседних оснований этого рида (как вес гэпа в шаге 6.3)
          int lq = -1, rq = -1;
          for (int c = c0 - 1; c >= 0; --c) if (c < s.size() && !isGap(s[c])) { lq = qAt(c); break; }
          for (int c = c1 + 1; c < s.size(); ++c) if (!isGap(s[c])) { rq = qAt(c); break; }
          const int v = (lq >= 0 && rq >= 0) ? std::min(lq, rq) : std::max(lq, rq);
          if (v >= 0) { qSum += v; ++qCount; }
        } else {
          for (int c = c0; c <= c1; ++c) if (c < s.size() && !isGap(s[c]) && qAt(c) >= 0) { qSum += qAt(c); ++qCount; }
        }
      }
      e.supportFwd = fwd;
      e.supportRev = rev;
      if (qCount > 0) e.meanQ = qSum / qCount;
    }
    if (t == Amb) { e.supportFwd = e.supportRev = -1; }
    if (t != Del && t != NoCov) {
      for (int c = c0; c <= c1; ++c)
        if (c < consRow.size() && !isGap(consRow[c]) && c < static_cast<int>(consQuality.size()))
          e.consQ = e.consQ < 0 ? consQuality[static_cast<size_t>(c)] : std::min(e.consQ, consQuality[static_cast<size_t>(c)]);
    }
    // Признаки и последствие (первая CDS, в которую попадает событие).
    QStringList names;
    bool effectDone = false;
    for (const SeqFeature &f : features) {
      if (!eventInFeature(f, e)) continue;
      if (!names.contains(f.name)) names << f.name;
      if (!effectDone && f.type == QLatin1String("CDS")) { e.effect = cdsEffect(f, refUngapped, e, table); effectDone = true; }
    }
    e.feature = names.join(QStringLiteral(", "));
    events.push_back(std::move(e));
  };

  ColType runType = Match;
  int runStart = -1, runEnd = -1, runTyped = 0;
  for (int c = 0; c < ncols; ++c) {
    const ColType t = colType(c);
    if (t == Neutral) continue;   // гэп у референса и у консенсуса: не прерывает событие
    if (runStart >= 0 && t == runType) { runEnd = c; ++runTyped; continue; }
    if (runStart >= 0) finish(runType, runStart, runEnd, runTyped);
    runStart = -1;
    if (t != Match) { runType = t; runStart = runEnd = c; runTyped = 1; }
  }
  if (runStart >= 0) finish(runType, runStart, runEnd, runTyped);
  return events;
}

QString tsvHeader() {
  return QStringLiteral("Position\tType\tRef\tConsensus\tDepth\tSupport_fwd\tSupport_rev\tMean_Q\tCons_Q\tFeature\tEffect");
}

QString tsvLine(const Event &e) {
  QStringList f;
  f << e.position() << e.typeName() << (e.refAllele.isEmpty() ? QStringLiteral("-") : e.refAllele)
    << (e.consAllele.isEmpty() ? QStringLiteral("-") : e.consAllele) << QString::number(e.depth)
    << (e.supportFwd >= 0 ? QString::number(e.supportFwd) : QString()) << (e.supportRev >= 0 ? QString::number(e.supportRev) : QString())
    << (e.meanQ >= 0 ? QString::number(e.meanQ, 'f', 1) : QString()) << (e.consQ >= 0 ? QString::number(e.consQ) : QString())
    << e.feature << e.effect;
  return f.join(QLatin1Char('\t'));
}

Summary summarize(const std::vector<Event> &events) {
  Summary s;
  for (const Event &e : events) (e.type == Event::NoCoverage ? s.uncovered : s.differences)++;
  return s;
}

} // namespace Variants

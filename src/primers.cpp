#include <QStringList>
#include "primers.h"
#include "ab1parser.h"
#include <QRegularExpression>
#include <algorithm>

namespace Primers {

const std::vector<Primer> &builtIn() {
  // https://www.addgene.org/mol-bio-reference/sequencing-primers/ (ревизия 22.10.2025)
  static const std::vector<Primer> list = [] {
    struct Row { const char *name, *seq, *note; };
    static const Row rows[] = {
        {"M13 Forward (-21)", "TGTAAAACGACGGCCAGT", "lacZ, forward"},
        {"M13 Forward (-40)", "GTTTTCCCAGTCACGAC", "lacZ, forward"},
        {"M13/pUC Forward", "CCCAGTCACGACGTTGTAAAACG", "lacZ, forward"},
        {"M13 Reverse", "CAGGAAACAGCTATGAC", "lacZ, reverse"},
        {"M13/pUC Reverse", "AGCGGATAACAATTTCACACAGG", "lacZ, reverse"},
        {"T7", "TAATACGACTCACTATAGGG", "T7 promoter, forward"},
        {"T7 Terminal", "GCTAGTTATTGCTCAGCGG", "T7 terminator, reverse"},
        {"SP6", "ATTTAGGTGACACTATAG", "SP6 promoter, forward"},
        {"T3", "GCAATTAACCCTCACTAAAGG", "T3 promoter, forward"},
        {"pGEX 5'", "GGGCTGGCAAGCCACGTTTGGTG", "3' end of GST, forward"},
        {"pGEX 3'", "CCGGGAGCTGCATGTGTCAGAGG", "MCS of pGEX vectors, reverse"},
        {"CMV Forward", "CGCAAATGGGCGGTAGGCGTG", "CMV promoter, forward"},
        {"BGH-R", "TAGAAGGCACAGTCGAGG", "BGH terminator, reverse"},
        {"SV40pro-F", "TATTTATGCAGAGGCCGAGG", "SV40 promoter, forward"},
        {"SV40pA-R", "GAAATTTGTGATGCTATTGC", "SV40 polyadenylation signal, reverse"},
        {"EGFP-C", "CATGGTCCTGCTGGAGTTCGTG", "3' end of EGFP, forward"},
        {"EGFP-N", "CGTCGCCGTCCAGCTCGACCAG", "5' end of EGFP, reverse"},
        {"LKO.1 5'", "GACTATCATATGCTTACCGT", "human U6 promoter, forward"},
        {"pBAD Forward", "ATGCCATAGCATTTTTATCC", "araBAD promoter, forward"},
        {"pBAD Reverse", "GATTTAATCTGTATCAGG", "araBAD promoter, reverse"},
        {"WPRE-R", "CATAGCGTAAAAGGAGCAACA", "5' end of WPRE, reverse"},
        {"hGH-PA-R", "CCAGCTTGGTTCCCAATAGA", "human growth hormone terminator, reverse"},
        {"Amp-R", "ATAATACCGCGCCACATAGC", "5' end of the ampicillin resistance gene, reverse"},
    };
    std::vector<Primer> v;
    for (const Row &r : rows) {
      Primer p;
      p.name = QString::fromUtf8(r.name);
      p.seq = QString::fromLatin1(r.seq);
      p.note = QString::fromUtf8(r.note);
      p.builtIn = true;
      v.push_back(p);
    }
    return v;
  }();
  return list;
}

QString clean(const QString &seq) {
  QString s;
  for (QChar c : seq) {
    const QChar u = c.toUpper();
    if (u >= QLatin1Char('A') && u <= QLatin1Char('Z')) s += u == QLatin1Char('U') ? QLatin1Char('T') : u;
  }
  return s;
}

bool isValidSequence(const QString &seq) {
  static const QRegularExpression iupac(QStringLiteral("^[ACGTURYSWKMBDHVN]+$"));
  return iupac.match(seq).hasMatch();
}

namespace {

// Маска оснований кода IUPAC: A=1, C=2, G=4, T=8; 0 — не основание.
int baseMask(QChar c) {
  switch (c.unicode()) {
  case 'A': return 1;
  case 'C': return 2;
  case 'G': return 4;
  case 'T': case 'U': return 8;
  case 'R': return 1 | 4;
  case 'Y': return 2 | 8;
  case 'S': return 2 | 4;
  case 'W': return 1 | 8;
  case 'K': return 4 | 8;
  case 'M': return 1 | 2;
  case 'B': return 2 | 4 | 8;
  case 'D': return 1 | 4 | 8;
  case 'H': return 1 | 2 | 8;
  case 'V': return 1 | 2 | 4;
  case 'N': return 15;
  default: return 0;
  }
}

// Основание шаблона подходит под код праймера: только A, C, G, T шаблона (N в шаблоне — несовпадение).
inline bool matches(QChar templ, int primerMask) {
  const int t = baseMask(templ);
  return (t == 1 || t == 2 || t == 4 || t == 8) && (t & primerMask);
}

// Поиск сайтов праймера pat (уже в ориентации шаблона): якорь — pat[anchorFrom, anchorFrom + anchorLen).
void scan(const QString &templ, const QString &pat, int anchorFrom, int anchorLen, int maxMismatches, bool reverse,
          std::vector<PrimerSite> &out) {
  const int n = static_cast<int>(templ.size()), m = static_cast<int>(pat.size());
  if (m == 0 || n < m) return;
  std::vector<int> mask(static_cast<size_t>(m));
  for (int j = 0; j < m; ++j) mask[static_cast<size_t>(j)] = baseMask(pat[j]);
  const QString anchor = pat.mid(anchorFrom, anchorLen);
  bool exactAnchor = true;   // якорь без вырожденных оснований — точное вхождение через indexOf
  for (QChar c : anchor) if (baseMask(c) != 1 && baseMask(c) != 2 && baseMask(c) != 4 && baseMask(c) != 8) exactAnchor = false;
  auto tryAt = [&](int i) {   // i — начало сайта в шаблоне
    if (i < 0 || i + m > n) return;   // сайт за краем шаблона
    PrimerSite site;
    for (int j = 0; j < m; ++j) {
      if (matches(templ[i + j], mask[static_cast<size_t>(j)])) continue;
      if (j >= anchorFrom && j < anchorFrom + anchorLen) return;   // 3'-якорь — только точно
      site.mismatches.push_back(i + j);
      if (static_cast<int>(site.mismatches.size()) > maxMismatches) return;
    }
    site.start = i;
    site.end = i + m;
    site.reverse = reverse;
    out.push_back(std::move(site));
  };
  if (exactAnchor) {
    for (qsizetype k = templ.indexOf(anchor); k >= 0; k = templ.indexOf(anchor, k + 1)) tryAt(static_cast<int>(k) - anchorFrom);
  } else {
    for (int i = 0; i + m <= n; ++i) tryAt(i);
  }
}

} // namespace

std::vector<PrimerSite> findSites(const QString &templ, const QString &primer, int maxMismatches, int anchor3) {
  std::vector<PrimerSite> sites;
  const QString p = clean(primer);
  const int m = static_cast<int>(p.size());
  if (m == 0) return sites;
  const int anchor = std::clamp(anchor3, 0, m);
  const QString t = templ.toUpper();
  // Прямая цепь: 3'-конец праймера — правый край сайта.
  scan(t, p, m - anchor, anchor, maxMismatches, false, sites);
  // Обратная цепь: сайт — обратный комплемент праймера, 3'-конец — левый край.
  const QString rc = Ab1Parser::reverseComplement(p);
  if (rc != p) scan(t, rc, 0, anchor, maxMismatches, true, sites);
  else {
    // Палиндромный праймер садится на обе цепи в одних и тех же местах: те же сайты — и обратные.
    const size_t forward = sites.size();
    for (size_t i = 0; i < forward; ++i) { PrimerSite r = sites[i]; r.reverse = true; sites.push_back(r); }
  }
  std::stable_sort(sites.begin(), sites.end(), [](const PrimerSite &a, const PrimerSite &b) { return a.start < b.start; });
  return sites;
}

std::vector<Primer> parseText(const QString &text) {
  std::vector<Primer> out;
  const QStringList lines = text.split(QRegularExpression(QStringLiteral("[\r\n]+")), Qt::SkipEmptyParts);
  bool fasta = false;
  for (const QString &l : lines) if (l.trimmed().startsWith(QLatin1Char('>'))) fasta = true;
  if (fasta) {
    Primer cur;
    auto flush = [&]() {
      cur.seq = clean(cur.seq);
      if (!cur.name.isEmpty() && isValidSequence(cur.seq)) out.push_back(cur);
      cur = Primer();
    };
    for (const QString &raw : lines) {
      const QString l = raw.trimmed();
      if (l.startsWith(QLatin1Char('>'))) { flush(); cur.name = l.mid(1).trimmed(); }
      else cur.seq += l;
    }
    flush();
    return out;
  }
  for (const QString &raw : lines) {
    const QString l = raw.trimmed();
    if (l.isEmpty() || l.startsWith(QLatin1Char('#'))) continue;
    // «имя<TAB>последовательность»; без табуляции — последнее слово строки — последовательность.
    QString name, seq;
    const int tab = l.indexOf(QLatin1Char('\t'));
    if (tab >= 0) { name = l.left(tab).trimmed(); seq = l.mid(tab + 1).section(QLatin1Char('\t'), 0, 0); }
    else {
      const int sp = l.lastIndexOf(QLatin1Char(' '));
      if (sp < 0) continue;
      name = l.left(sp).trimmed();
      seq = l.mid(sp + 1);
    }
    Primer p;
    p.name = name;
    p.seq = clean(seq);
    if (!p.name.isEmpty() && isValidSequence(p.seq)) out.push_back(p);
  }
  return out;
}

QString toFasta(const std::vector<Primer> &primers) {
  QString s;
  for (const Primer &p : primers) s += QLatin1Char('>') + p.name + QLatin1Char('\n') + p.seq + QLatin1Char('\n');
  return s;
}

QStringList toSettings(const std::vector<Primer> &custom) {
  QStringList l;
  for (const Primer &p : custom) {
    if (p.builtIn || p.sessionOnly) continue;
    QString name = p.name, note = p.note;
    name.replace(QLatin1Char('\t'), QLatin1Char(' '));
    note.replace(QLatin1Char('\t'), QLatin1Char(' '));
    l << QStringList{name, p.seq, p.show ? QStringLiteral("1") : QStringLiteral("0"), note}.join(QLatin1Char('\t'));
  }
  return l;
}

std::vector<Primer> fromSettings(const QStringList &lines) {
  std::vector<Primer> out;
  for (const QString &line : lines) {
    const QStringList f = line.split(QLatin1Char('\t'));
    if (f.size() < 2) continue;
    Primer p;
    p.name = f[0].trimmed();
    p.seq = clean(f[1]);
    p.show = f.size() < 3 || f[2] != QLatin1String("0");
    p.note = f.size() > 3 ? f[3] : QString();
    if (!p.name.isEmpty() && isValidSequence(p.seq)) out.push_back(p);
  }
  return out;
}

} // namespace Primers

QString Primers::siteLabel(const PrimerSite &site) {
  return QString("%1%2–%3").arg(site.reverse ? QChar(0x2212) : QChar('+')).arg(site.start + 1).arg(site.end);
}

QString Primers::sitesLabel(const std::vector<PrimerSite> &sites, int maxShown) {
  if (sites.empty()) return QString(QChar(0x2014));
  QStringList parts;
  for (size_t i = 0; i < sites.size() && static_cast<int>(i) < maxShown; ++i) parts << siteLabel(sites[i]);
  if (static_cast<int>(sites.size()) > maxShown) parts << QStringLiteral("…");
  return parts.join(QStringLiteral(", "));
}

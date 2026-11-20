#include "seqsearch.h"
#include "ab1parser.h"
#include "geneticcode.h"
#include "restriction.h"
#include <algorithm>

namespace SeqSearch {

namespace {

// Совпадения pattern в text с не более чем maxMis несовпадений; match(t, p) — сравнение символов.
template <typename Match>
void scan(const QString &text, const QString &pattern, int maxMis, Match match, std::vector<std::pair<int, int>> &out) {
  const int n = static_cast<int>(text.size()), m = static_cast<int>(pattern.size());
  if (m == 0 || n < m) return;
  for (int i = 0; i + m <= n; ++i) {
    int mis = 0;
    for (int j = 0; j < m; ++j) {
      if (match(text[i + j], pattern[j])) continue;
      if (++mis > maxMis) break;
    }
    if (mis <= maxMis) out.push_back({i, mis});
  }
}

// По началу; одно и то же место (палиндром, вырожденный запрос) — один раз, прямая цепь первой.
void sortUnique(std::vector<Hit> &hits) {
  std::stable_sort(hits.begin(), hits.end(), [](const Hit &a, const Hit &b) { return a.start < b.start; });
  hits.erase(std::unique(hits.begin(), hits.end(), [](const Hit &a, const Hit &b) { return a.start == b.start && a.length == b.length; }),
             hits.end());
}

} // namespace

QString cleanQuery(const QString &query, bool protein) {
  QString s;
  for (QChar c : query) {
    const QChar u = c.toUpper();
    if ((u >= QLatin1Char('A') && u <= QLatin1Char('Z')) || (protein && u == QLatin1Char('*'))) s += u;
  }
  return s;
}

std::vector<Hit> findDna(const QString &text, const QString &query, const Options &opt) {
  std::vector<Hit> hits;
  const QString q = cleanQuery(query, false);
  if (q.isEmpty()) return hits;
  const QString t = text.toUpper();
  const int maxMis = std::clamp(opt.mismatches, 0, 3);
  auto exact = [](QChar a, QChar b) { return a == b; };
  auto iupac = [](QChar a, QChar b) { return Restriction::matchIupac(a, b); };
  const QString rc = Ab1Parser::reverseComplement(q);
  for (int strand = 0; strand < (rc == q ? 1 : 2); ++strand) {
    const QString &p = strand == 0 ? q : rc;
    std::vector<std::pair<int, int>> found;
    if (!opt.iupac && maxMis == 0) {
      for (qsizetype k = t.indexOf(p); k >= 0; k = t.indexOf(p, k + 1)) found.push_back({static_cast<int>(k), 0});
    } else if (opt.iupac) {
      scan(t, p, maxMis, iupac, found);
    } else {
      scan(t, p, maxMis, exact, found);
    }
    for (const auto &[pos, mis] : found) {
      Hit h;
      h.start = pos;
      h.length = static_cast<int>(p.size());
      h.reverse = strand == 1;
      h.mismatches = mis;
      hits.push_back(h);
    }
  }
  sortUnique(hits);
  return hits;
}

std::vector<Hit> findProtein(const QString &text, const QString &query, int table, int mismatches) {
  std::vector<Hit> hits;
  const QString q = cleanQuery(query, true);
  if (q.isEmpty()) return hits;
  const QString fwd = text.toUpper(), rev = Ab1Parser::reverseComplement(fwd);
  const int n = static_cast<int>(fwd.size()), m = static_cast<int>(q.size());
  const int maxMis = std::clamp(mismatches, 0, 3);
  auto aaMatch = [](QChar a, QChar p) { return p == QLatin1Char('X') || a == p; };
  for (int strand = 0; strand < 2; ++strand) {
    for (int shift = 0; shift < 3; ++shift) {
      const QString prot = GeneticCode::translate(strand == 0 ? fwd : rev, shift, table);
      std::vector<std::pair<int, int>> found;
      scan(prot, q, maxMis, aaMatch, found);
      for (const auto &[i, mis] : found) {
        Hit h;
        const int ntStart = shift + 3 * i, ntLen = 3 * m;
        h.start = strand == 0 ? ntStart : n - (ntStart + ntLen);
        h.length = ntLen;
        h.reverse = strand == 1;
        h.frame = strand == 0 ? shift + 1 : -(shift + 1);
        h.mismatches = mis;
        hits.push_back(h);
      }
    }
  }
  sortUnique(hits);
  return hits;
}

} // namespace SeqSearch

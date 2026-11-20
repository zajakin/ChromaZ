#include "restriction.h"
#include <QRegularExpression>
#include <QStringList>
#include <algorithm>
#include <map>

namespace Restriction {

bool parseRebaseLine(const QString &rawLine, RestEnzyme &enz) {
  static const QRegularExpression iisRegex(R"(^([A-Za-z]+)\((-?\d+)/(-?\d+)\)$)");
  static const QRegularExpression validIupacRegex(R"(^[ACGTURYMKWSBDHVN]+$)", QRegularExpression::CaseInsensitiveOption);
  static const QRegularExpression spaces(R"(\s+)");
  static const QRegularExpression nonLetters(R"([^A-Za-z])");

  const QString line = rawLine.trimmed();
  if (line.isEmpty()) return false;
  if (line.startsWith('#') || line.startsWith("..") || line.startsWith("=-=") ||
      line.startsWith("REBASE", Qt::CaseInsensitive) ||
      line.contains("Copyright", Qt::CaseInsensitive) ||
      line.contains("Rich Roberts", Qt::CaseInsensitive) ||
      line.contains("http://", Qt::CaseInsensitive)) {
    return false;
  }

  QStringList parts = line.split(spaces, Qt::SkipEmptyParts);
  if (parts.size() < 2) return false;
  const QString rawSite = parts.takeLast();
  const QString name = parts.join(" ");

  QString cleanMotif = rawSite;
  cleanMotif.remove(nonLetters);
  if (cleanMotif.length() < 3) return false;
  if (!validIupacRegex.match(cleanMotif).hasMatch()) return false;

  RestEnzyme e;
  e.name = name;
  const auto match = iisRegex.match(rawSite);
  if (match.hasMatch()) {
    // Тип IIS: «сайт(n/m)» — разрез верхней цепи через n оснований после сайта.
    e.motif = match.captured(1).toUpper();
    e.cutIdx = static_cast<int>(e.motif.length()) + match.captured(2).toInt();
  } else {
    int cut = static_cast<int>(rawSite.indexOf('^'));
    if (cut == -1) cut = static_cast<int>(rawSite.indexOf('\''));
    if (cut == -1) cut = static_cast<int>(rawSite.indexOf('_'));
    e.cutIdx = cut != -1 ? cut : static_cast<int>(cleanMotif.length()) / 2;
    e.motif = cleanMotif.toUpper();
  }
  if (e.motif.isEmpty()) return false;
  enz = e;
  return true;
}

bool matchIupac(QChar seqChar, QChar motifChar) {
  seqChar = seqChar.toUpper();
  motifChar = motifChar.toUpper();
  if (motifChar == seqChar || motifChar == 'N') return true;
  if (motifChar == 'R') return (seqChar == 'A' || seqChar == 'G');
  if (motifChar == 'Y') return (seqChar == 'C' || seqChar == 'T');
  if (motifChar == 'S') return (seqChar == 'G' || seqChar == 'C');
  if (motifChar == 'W') return (seqChar == 'A' || seqChar == 'T');
  if (motifChar == 'K') return (seqChar == 'G' || seqChar == 'T');
  if (motifChar == 'M') return (seqChar == 'A' || seqChar == 'C');
  if (motifChar == 'B') return (seqChar == 'C' || seqChar == 'G' || seqChar == 'T');
  if (motifChar == 'D') return (seqChar == 'A' || seqChar == 'G' || seqChar == 'T');
  if (motifChar == 'H') return (seqChar == 'A' || seqChar == 'C' || seqChar == 'T');
  if (motifChar == 'V') return (seqChar == 'A' || seqChar == 'C' || seqChar == 'G');
  return false;
}

std::vector<int> siteStarts(const RestEnzyme &enz, const QString &seq) {
  std::vector<int> starts;
  const int m = static_cast<int>(enz.motif.length()), n = static_cast<int>(seq.length());
  if (m == 0 || n < m) return starts;
  for (int i = 0; i + m <= n; ++i) {
    bool ok = true;
    for (int j = 0; j < m && ok; ++j) if (!matchIupac(seq[i + j], enz.motif[j])) ok = false;
    if (ok) starts.push_back(i);
  }
  return starts;
}

std::vector<int> cutPositions(const RestEnzyme &enz, const QString &seq) {
  std::vector<int> cuts;
  const int n = static_cast<int>(seq.length());
  for (int i : siteStarts(enz, seq)) {
    const int cut = i + enz.cutIdx;
    if (cut > 0 && cut < n) cuts.push_back(cut);
  }
  return cuts;
}

std::vector<EnzymeCuts> cutsByName(const std::vector<RestEnzyme> &enzymes, const QString &seq) {
  std::map<QString, EnzymeCuts> byName;
  for (const RestEnzyme &enz : enzymes) {
    std::vector<int> cuts = cutPositions(enz, seq);
    if (cuts.empty()) continue;
    EnzymeCuts &ec = byName[enz.name];
    if (ec.name.isEmpty()) { ec.name = enz.name; ec.motif = enz.motif; }
    ec.cuts.insert(ec.cuts.end(), cuts.begin(), cuts.end());
    if (enz.enabled) ec.enabled = true;
  }
  std::vector<EnzymeCuts> out;
  out.reserve(byName.size());
  for (auto &kv : byName) {
    std::sort(kv.second.cuts.begin(), kv.second.cuts.end());
    kv.second.cuts.erase(std::unique(kv.second.cuts.begin(), kv.second.cuts.end()), kv.second.cuts.end());
    out.push_back(std::move(kv.second));
  }
  return out;
}

int specificSiteLength(const QString &motif) {
  int n = 0;
  for (QChar c : motif) if (c.isLetter() && c.toUpper() != QLatin1Char('N')) ++n;
  return n;
}

} // namespace Restriction

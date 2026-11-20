#include "seqfeature.h"
#include "ab1parser.h"
#include <QJsonArray>
#include <QStringList>
#include <algorithm>

int SeqFeature::lowest() const {
  int lo = -1;
  for (const Part &p : parts) if (lo < 0 || p.start < lo) lo = p.start;
  return lo;
}

int SeqFeature::highest() const {
  int hi = -1;
  for (const Part &p : parts) hi = std::max(hi, p.end);
  return hi;
}

QString SeqFeature::qualifier(const QString &key) const {
  for (const auto &q : qualifiers) if (q.first == key) return q.second;
  return {};
}

namespace SeqFeatures {

namespace {

// Часть в порядке транскрипции, со своей цепью.
struct SignedPart {
  int start = 0, end = 0;
  bool minus = false;
  bool lowPartial = false, highPartial = false;
};

bool readNumber(const QString &s, int &i, int &value) {
  const int from = i;
  long long v = 0;
  while (i < s.size() && s[i].isDigit()) {
    v = v * 10 + s[i].digitValue();
    if (v > 2000000000LL) return false;
    ++i;
  }
  if (i == from) return false;
  value = static_cast<int>(v);
  return true;
}

bool parseList(const QString &s, int &i, std::vector<SignedPart> &out, int depth);

bool parseOne(const QString &s, int &i, std::vector<SignedPart> &out, int depth) {
  if (depth > 20) return false;
  auto opens = [&](const char *word) {
    const QLatin1String w(word);
    if (s.mid(i, w.size()).compare(w, Qt::CaseInsensitive) != 0) return false;
    i += static_cast<int>(w.size());
    return true;
  };
  if (opens("complement(")) {
    std::vector<SignedPart> inner;
    if (!parseOne(s, i, inner, depth + 1) || i >= s.size() || s[i] != QLatin1Char(')')) return false;
    ++i;
    std::reverse(inner.begin(), inner.end());   // обратная цепь: части читаются в обратном порядке
    for (SignedPart &p : inner) { p.minus = !p.minus; out.push_back(p); }
    return true;
  }
  if (opens("join(") || opens("order(")) {
    if (!parseList(s, i, out, depth + 1) || i >= s.size() || s[i] != QLatin1Char(')')) return false;
    ++i;
    return true;
  }
  // Простое расположение: [<]n[..[>]m]
  SignedPart p;
  if (i < s.size() && s[i] == QLatin1Char('<')) { p.lowPartial = true; ++i; }
  int a = 0;
  if (!readNumber(s, i, a)) return false;
  int b = a;
  if (s.mid(i, 2) == QLatin1String("..")) {
    i += 2;
    if (i < s.size() && s[i] == QLatin1Char('>')) { p.highPartial = true; ++i; }
    if (!readNumber(s, i, b)) return false;
  }
  if (i < s.size() && (s[i] == QLatin1Char('^') || s[i] == QLatin1Char('.') || s[i] == QLatin1Char(':'))) return false;
  if (a < 1 || b < a) return false;
  p.start = a - 1;
  p.end = b;
  out.push_back(p);
  return true;
}

bool parseList(const QString &s, int &i, std::vector<SignedPart> &out, int depth) {
  if (!parseOne(s, i, out, depth)) return false;
  while (i < s.size() && s[i] == QLatin1Char(',')) {
    ++i;
    if (!parseOne(s, i, out, depth)) return false;
  }
  return true;
}

} // namespace

bool parseLocation(const QString &location, SeqFeature &f) {
  QString s = location;
  s.remove(QLatin1Char(' ')).remove(QLatin1Char('\t'));
  std::vector<SignedPart> parts;
  int i = 0;
  if (s.isEmpty() || !parseOne(s, i, parts, 0) || i != s.size() || parts.empty()) return false;
  if (static_cast<int>(parts.size()) > kMaxParts) return false;
  int minus = 0;
  for (const SignedPart &p : parts) if (p.minus) ++minus;
  if (minus != 0 && minus != static_cast<int>(parts.size())) return false;   // части на разных цепях
  const bool reverse = minus > 0;
  // Последовательность — склейка частей с учётом цепи каждой: для обратной цепи это обратный
  // комплемент склейки частей в обратном порядке.
  if (reverse) std::reverse(parts.begin(), parts.end());
  bool low = false, high = false;
  for (const SignedPart &p : parts) { low = low || p.lowPartial; high = high || p.highPartial; }
  f.parts.clear();
  for (const SignedPart &p : parts) f.parts.push_back({p.start, p.end});
  f.reverse = reverse;
  f.partial5 = reverse ? high : low;
  f.partial3 = reverse ? low : high;
  return true;
}

QString formatLocation(const SeqFeature &f) {
  if (f.parts.empty()) return {};
  // Знаки неполноты — на крайних частях: на прямой цепи 5' — начало первой части; на обратной
  // 5' — конец последней (наибольшая координата).
  const bool lowMark = f.reverse ? f.partial3 : f.partial5;
  const bool highMark = f.reverse ? f.partial5 : f.partial3;
  QStringList items;
  for (size_t k = 0; k < f.parts.size(); ++k) {
    const SeqFeature::Part &p = f.parts[k];
    const bool first = k == 0, last = k + 1 == f.parts.size();
    QString item = (first && lowMark ? QStringLiteral("<") : QString()) + QString::number(p.start + 1);
    if (p.end != p.start + 1 || (last && highMark))
      item += QStringLiteral("..") + (last && highMark ? QStringLiteral(">") : QString()) + QString::number(p.end);
    items << item;
  }
  QString loc = items.size() == 1 ? items.front() : QStringLiteral("join(%1)").arg(items.join(QLatin1Char(',')));
  return f.reverse ? QStringLiteral("complement(%1)").arg(loc) : loc;
}

QString featureName(const QString &type, const std::vector<std::pair<QString, QString>> &qualifiers) {
  for (const char *key : {"label", "gene", "product", "locus_tag"})
    for (const auto &q : qualifiers)
      if (q.first == QLatin1String(key) && !q.second.trimmed().isEmpty()) return q.second.trimmed();
  for (const auto &q : qualifiers)
    if (q.first == QLatin1String("note") && !q.second.trimmed().isEmpty()) return q.second.trimmed().left(30);
  return type;
}

QString featureSequence(const SeqFeature &f, const QString &ungapped) {
  QString s;
  for (const SeqFeature::Part &p : f.parts) {
    const int a = std::clamp(p.start, 0, static_cast<int>(ungapped.size()));
    const int b = std::clamp(p.end, a, static_cast<int>(ungapped.size()));
    s += ungapped.mid(a, b - a);
  }
  return f.reverse ? Ab1Parser::reverseComplement(s) : s;
}

QJsonObject toJson(const SeqFeature &f) {
  QJsonObject o;
  o["type"] = f.type;
  o["name"] = f.name;
  QJsonArray parts;
  for (const SeqFeature::Part &p : f.parts) parts.append(QJsonArray{p.start, p.end});
  o["parts"] = parts;
  o["reverse"] = f.reverse;
  if (f.partial5) o["partial5"] = true;
  if (f.partial3) o["partial3"] = true;
  if (f.codonStart != 1) o["codonStart"] = f.codonStart;
  if (f.translTable != 0) o["translTable"] = f.translTable;
  QJsonArray quals;
  for (const auto &q : f.qualifiers) quals.append(QJsonArray{q.first, q.second});
  o["qualifiers"] = quals;
  return o;
}

bool fromJson(const QJsonObject &o, SeqFeature &f) {
  if (!o.value("type").isString() || !o.value("parts").isArray()) return false;
  SeqFeature r;
  r.type = o.value("type").toString().left(64);
  r.name = o.value("name").toString().left(200);
  const QJsonArray parts = o.value("parts").toArray();
  if (parts.isEmpty() || parts.size() > kMaxParts) return false;
  for (const QJsonValue &v : parts) {
    const QJsonArray a = v.toArray();
    if (a.size() != 2 || !a[0].isDouble() || !a[1].isDouble()) return false;
    const double s = a[0].toDouble(), e = a[1].toDouble();
    if (s < 0 || e <= s || e > 2.0e9) return false;
    r.parts.push_back({static_cast<int>(s), static_cast<int>(e)});
  }
  r.reverse = o.value("reverse").toBool(false);
  r.partial5 = o.value("partial5").toBool(false);
  r.partial3 = o.value("partial3").toBool(false);
  r.codonStart = std::clamp(o.value("codonStart").toInt(1), 1, 3);
  r.translTable = std::max(0, o.value("translTable").toInt(0));
  const QJsonArray quals = o.value("qualifiers").toArray();
  if (quals.size() > 1000) return false;
  for (const QJsonValue &v : quals) {
    const QJsonArray a = v.toArray();
    if (a.size() != 2 || !a[0].isString() || !a[1].isString()) return false;
    r.qualifiers.emplace_back(a[0].toString(), a[1].toString());
  }
  if (r.name.isEmpty()) r.name = featureName(r.type, r.qualifiers);
  f = std::move(r);
  return true;
}

bool fitsLength(const SeqFeature &f, int length) {
  if (f.parts.empty() || static_cast<int>(f.parts.size()) > kMaxParts) return false;
  for (const SeqFeature::Part &p : f.parts)
    if (p.start < 0 || p.end <= p.start || p.end > length) return false;
  return true;
}

} // namespace SeqFeatures

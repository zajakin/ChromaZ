#include "phylotree.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <tuple>

namespace PhyloTree {

namespace {

struct Coded {
  std::vector<uint8_t> code;   // 0..3 — A, C, G, T; 255 — не сравнивается
  int first = 0, last = -1;    // первая и последняя сравнимые колонки
};

Coded encode(const QString &s) {
  Coded c;
  c.code.resize(static_cast<size_t>(s.size()), 255);
  for (int i = 0; i < s.size(); ++i) {
    uint8_t v = 255;
    switch (s[i].toUpper().unicode()) {
    case 'A': v = 0; break;
    case 'C': v = 1; break;
    case 'G': v = 2; break;
    case 'T': case 'U': v = 3; break;
    default: break;
    }
    c.code[static_cast<size_t>(i)] = v;
    if (v != 255) {
      if (c.last < 0) c.first = i;
      c.last = i;
    }
  }
  return c;
}

struct Edge { int a, b; double len; };

// Неукоренённое дерево из рёбер → укоренённое: корень на ребре (a, b) на расстоянии fromA от a.
Tree rootOnEdge(int leaves, int nodeCount, const std::vector<Edge> &edges, int edgeIdx, double fromA) {
  std::vector<std::vector<std::pair<int, double>>> adj(static_cast<size_t>(nodeCount));
  for (size_t i = 0; i < edges.size(); ++i) {
    if (static_cast<int>(i) == edgeIdx) continue;
    adj[static_cast<size_t>(edges[i].a)].push_back({edges[i].b, edges[i].len});
    adj[static_cast<size_t>(edges[i].b)].push_back({edges[i].a, edges[i].len});
  }
  Tree t;
  t.nodes.push_back(Node());
  t.root = 0;
  std::vector<int> map(static_cast<size_t>(nodeCount), -1);
  // Обход без рекурсии: (исходный узел, новый родитель, длина ветви).
  const Edge &e = edges[static_cast<size_t>(edgeIdx)];
  std::vector<std::tuple<int, int, double>> stack{{e.b, 0, std::max(0.0, e.len - fromA)}, {e.a, 0, std::max(0.0, fromA)}};
  while (!stack.empty()) {
    auto [orig, parent, len] = stack.back();
    stack.pop_back();
    Node nd;
    nd.parent = parent;
    nd.length = len;
    nd.leaf = orig < leaves ? orig : -1;
    const int id = static_cast<int>(t.nodes.size());
    t.nodes.push_back(nd);
    t.nodes[static_cast<size_t>(parent)].children.push_back(id);
    map[static_cast<size_t>(orig)] = id;
    for (auto it = adj[static_cast<size_t>(orig)].rbegin(); it != adj[static_cast<size_t>(orig)].rend(); ++it)
      if (map[static_cast<size_t>(it->first)] < 0) stack.push_back({it->first, id, it->second});
  }
  return t;
}

Tree singleLeaf() {
  Tree t;
  Node nd;
  nd.leaf = 0;
  t.nodes.push_back(nd);
  t.root = 0;
  return t;
}

} // namespace

double jukesCantor(double p) {
  if (p <= 0) return 0;
  const double x = 1.0 - 4.0 / 3.0 * p;
  if (x <= 0) return kMaxJukesCantor;
  return std::min(kMaxJukesCantor, -0.75 * std::log(x));
}

Matrix distances(const std::vector<QString> &rows, Model model) {
  Matrix m;
  m.n = static_cast<int>(rows.size());
  m.d.assign(static_cast<size_t>(m.n) * m.n, 0.0);
  m.sites.assign(static_cast<size_t>(m.n) * m.n, 0);
  std::vector<Coded> c;
  c.reserve(rows.size());
  for (const QString &r : rows) c.push_back(encode(r));
  for (int i = 0; i < m.n; ++i) {
    m.sites[static_cast<size_t>(i) * m.n + i] = c[static_cast<size_t>(i)].last - c[static_cast<size_t>(i)].first + 1;
    for (int j = i + 1; j < m.n; ++j) {
      const Coded &a = c[static_cast<size_t>(i)], &b = c[static_cast<size_t>(j)];
      const int lo = std::max(a.first, b.first), hi = std::min(a.last, b.last);
      int sites = 0, diff = 0;
      for (int k = lo; k <= hi; ++k) {
        const uint8_t x = a.code[static_cast<size_t>(k)], y = b.code[static_cast<size_t>(k)];
        if (x == 255 || y == 255) continue;
        ++sites;
        if (x != y) ++diff;
      }
      double d = -1;
      if (sites > 0) {
        const double p = static_cast<double>(diff) / sites;
        d = model == Model::JukesCantor ? jukesCantor(p) : p;
      }
      m.d[static_cast<size_t>(i) * m.n + j] = m.d[static_cast<size_t>(j) * m.n + i] = d;
      m.sites[static_cast<size_t>(i) * m.n + j] = m.sites[static_cast<size_t>(j) * m.n + i] = sites;
    }
  }
  return m;
}

std::vector<int> completeSubset(const Matrix &m, int minSites) {
  minSites = std::max(1, minSites);
  std::vector<int> keep;
  for (int i = 0; i < m.n; ++i)
    if (m.sitesAt(i, i) > 0) keep.push_back(i);   // строка без единого основания A/C/G/T
  while (keep.size() > 1) {
    int worst = -1, worstMissing = 0;
    long long worstSites = 0;
    for (int i : keep) {
      int missing = 0;
      long long total = 0;
      for (int j : keep) {
        if (i == j) continue;
        if (m.sitesAt(i, j) < minSites) ++missing;
        total += m.sitesAt(i, j);
      }
      if (missing > worstMissing || (missing == worstMissing && missing > 0 && total < worstSites)) {
        worst = i;
        worstMissing = missing;
        worstSites = total;
      }
    }
    if (worst < 0) break;
    keep.erase(std::find(keep.begin(), keep.end(), worst));
  }
  return keep;
}

Matrix subMatrix(const Matrix &m, const std::vector<int> &keep) {
  Matrix s;
  s.n = static_cast<int>(keep.size());
  s.d.resize(static_cast<size_t>(s.n) * s.n);
  s.sites.resize(static_cast<size_t>(s.n) * s.n);
  for (int i = 0; i < s.n; ++i)
    for (int j = 0; j < s.n; ++j) {
      s.d[static_cast<size_t>(i) * s.n + j] = m.at(keep[static_cast<size_t>(i)], keep[static_cast<size_t>(j)]);
      s.sites[static_cast<size_t>(i) * s.n + j] = m.sitesAt(keep[static_cast<size_t>(i)], keep[static_cast<size_t>(j)]);
    }
  return s;
}

Tree neighborJoining(const Matrix &m, int outgroup) {
  const int n = m.n;
  if (n <= 0) return Tree();
  if (n == 1) return singleLeaf();
  const int total = 2 * n;
  std::vector<double> D(static_cast<size_t>(total) * total, 0.0);
  auto at = [&](int i, int j) -> double & { return D[static_cast<size_t>(i) * total + j]; };
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j) at(i, j) = std::max(0.0, m.at(i, j));
  std::vector<int> act(static_cast<size_t>(n));
  for (int i = 0; i < n; ++i) act[static_cast<size_t>(i)] = i;
  std::vector<Edge> edges;
  int next = n;
  std::vector<double> r(static_cast<size_t>(total));
  while (act.size() > 2) {
    const int k = static_cast<int>(act.size());
    for (int a : act) {
      double s = 0;
      for (int b : act) s += at(a, b);
      r[static_cast<size_t>(a)] = s;
    }
    double best = std::numeric_limits<double>::infinity();
    int bi = -1, bj = -1;
    for (size_t x = 0; x < act.size(); ++x)
      for (size_t y = x + 1; y < act.size(); ++y) {
        const int i = act[x], j = act[y];
        const double q = (k - 2) * at(i, j) - r[static_cast<size_t>(i)] - r[static_cast<size_t>(j)];
        if (q < best - 1e-12) { best = q; bi = i; bj = j; }
      }
    const double dij = at(bi, bj);
    double li = 0.5 * dij + (r[static_cast<size_t>(bi)] - r[static_cast<size_t>(bj)]) / (2.0 * (k - 2));
    li = std::clamp(li, 0.0, dij);
    const double lj = dij - li;
    const int u = next++;
    edges.push_back({bi, u, li});
    edges.push_back({bj, u, lj});
    for (int a : act) {
      if (a == bi || a == bj) continue;
      at(u, a) = at(a, u) = std::max(0.0, 0.5 * (at(bi, a) + at(bj, a) - dij));
    }
    act.erase(std::remove_if(act.begin(), act.end(), [&](int a) { return a == bi || a == bj; }), act.end());
    act.push_back(u);
  }
  edges.push_back({act[0], act[1], at(act[0], act[1])});
  const int nodeCount = next;

  if (outgroup >= 0 && outgroup < n) {
    for (size_t i = 0; i < edges.size(); ++i)
      if (edges[i].a == outgroup || edges[i].b == outgroup)
        return rootOnEdge(n, nodeCount, edges, static_cast<int>(i), edges[i].len / 2);
  }

  // Середина самого длинного пути между листьями.
  std::vector<std::vector<std::pair<int, int>>> adj(static_cast<size_t>(nodeCount));   // (сосед, ребро)
  for (size_t i = 0; i < edges.size(); ++i) {
    adj[static_cast<size_t>(edges[i].a)].push_back({edges[i].b, static_cast<int>(i)});
    adj[static_cast<size_t>(edges[i].b)].push_back({edges[i].a, static_cast<int>(i)});
  }
  auto walk = [&](int from, std::vector<double> &dist, std::vector<int> &viaEdge) {
    dist.assign(static_cast<size_t>(nodeCount), -1.0);
    viaEdge.assign(static_cast<size_t>(nodeCount), -1);
    std::vector<int> stack{from};
    dist[static_cast<size_t>(from)] = 0;
    while (!stack.empty()) {
      const int x = stack.back();
      stack.pop_back();
      for (auto [y, e] : adj[static_cast<size_t>(x)])
        if (dist[static_cast<size_t>(y)] < 0) {
          dist[static_cast<size_t>(y)] = dist[static_cast<size_t>(x)] + edges[static_cast<size_t>(e)].len;
          viaEdge[static_cast<size_t>(y)] = e;
          stack.push_back(y);
        }
    }
  };
  std::vector<double> dist;
  std::vector<int> via;
  double longest = -1;
  int li = 0, lj = 1;
  for (int i = 0; i < n; ++i) {
    walk(i, dist, via);
    for (int j = i + 1; j < n; ++j)
      if (dist[static_cast<size_t>(j)] > longest + 1e-12) { longest = dist[static_cast<size_t>(j)]; li = i; lj = j; }
  }
  walk(li, dist, via);
  const double half = longest / 2;
  int x = lj;
  while (x != li) {
    const Edge &e = edges[static_cast<size_t>(via[static_cast<size_t>(x)])];
    const int p = e.a == x ? e.b : e.a;   // ближе к li
    if (dist[static_cast<size_t>(p)] <= half + 1e-12) {
      const double fromP = half - dist[static_cast<size_t>(p)];
      return rootOnEdge(n, nodeCount, edges, via[static_cast<size_t>(x)], e.a == p ? fromP : e.len - fromP);
    }
    x = p;
  }
  return rootOnEdge(n, nodeCount, edges, static_cast<int>(edges.size()) - 1, edges.back().len / 2);
}

Tree upgma(const Matrix &m) {
  const int n = m.n;
  if (n <= 0) return Tree();
  if (n == 1) return singleLeaf();
  Tree t;
  std::vector<int> nodeOf(static_cast<size_t>(n)), size(static_cast<size_t>(n), 1);
  std::vector<double> height(static_cast<size_t>(n), 0.0);
  std::vector<double> D(static_cast<size_t>(n) * n);
  for (int i = 0; i < n; ++i) {
    Node nd;
    nd.leaf = i;
    t.nodes.push_back(nd);
    nodeOf[static_cast<size_t>(i)] = i;
    for (int j = 0; j < n; ++j) D[static_cast<size_t>(i) * n + j] = std::max(0.0, m.at(i, j));
  }
  std::vector<int> act(static_cast<size_t>(n));
  for (int i = 0; i < n; ++i) act[static_cast<size_t>(i)] = i;
  while (act.size() > 1) {
    double best = std::numeric_limits<double>::infinity();
    size_t bx = 0, by = 1;
    for (size_t x = 0; x < act.size(); ++x)
      for (size_t y = x + 1; y < act.size(); ++y) {
        const double d = D[static_cast<size_t>(act[x]) * n + act[y]];
        if (d < best - 1e-12) { best = d; bx = x; by = y; }
      }
    const int i = act[bx], j = act[by];
    const double h = best / 2;
    Node nd;
    const int id = static_cast<int>(t.nodes.size());
    for (int c : {i, j}) {
      Node &child = t.nodes[static_cast<size_t>(nodeOf[static_cast<size_t>(c)])];
      child.parent = id;
      child.length = std::max(0.0, h - height[static_cast<size_t>(c)]);
      nd.children.push_back(nodeOf[static_cast<size_t>(c)]);
    }
    t.nodes.push_back(nd);
    // Кластер i заменяет оба: расстояния — средние, взвешенные числом листьев.
    for (int k : act) {
      if (k == i || k == j) continue;
      const double v = (size[static_cast<size_t>(i)] * D[static_cast<size_t>(i) * n + k] +
                        size[static_cast<size_t>(j)] * D[static_cast<size_t>(j) * n + k]) /
                       (size[static_cast<size_t>(i)] + size[static_cast<size_t>(j)]);
      D[static_cast<size_t>(i) * n + k] = D[static_cast<size_t>(k) * n + i] = v;
    }
    size[static_cast<size_t>(i)] += size[static_cast<size_t>(j)];
    height[static_cast<size_t>(i)] = h;
    nodeOf[static_cast<size_t>(i)] = id;
    act.erase(act.begin() + static_cast<long>(by));
  }
  t.root = nodeOf[static_cast<size_t>(act[0])];
  return t;
}

int leafCount(const Tree &t, int node) {
  const Node &nd = t.nodes[static_cast<size_t>(node)];
  if (nd.children.empty()) return 1;
  int c = 0;
  for (int ch : nd.children) c += leafCount(t, ch);
  return c;
}

void ladderize(Tree &t) {
  if (t.empty()) return;
  std::vector<int> count(t.nodes.size(), 0);
  std::function<int(int)> fill = [&](int x) {
    Node &nd = t.nodes[static_cast<size_t>(x)];
    int c = nd.children.empty() ? 1 : 0;
    for (int ch : nd.children) c += fill(ch);
    return count[static_cast<size_t>(x)] = c;
  };
  fill(t.root);
  for (Node &nd : t.nodes)
    std::stable_sort(nd.children.begin(), nd.children.end(),
                     [&](int a, int b) { return count[static_cast<size_t>(a)] < count[static_cast<size_t>(b)]; });
}

std::vector<int> leafOrder(const Tree &t) {
  std::vector<int> out;
  if (t.empty()) return out;
  std::vector<int> stack{t.root};
  while (!stack.empty()) {
    const int x = stack.back();
    stack.pop_back();
    const Node &nd = t.nodes[static_cast<size_t>(x)];
    if (nd.children.empty()) out.push_back(x);
    for (auto it = nd.children.rbegin(); it != nd.children.rend(); ++it) stack.push_back(*it);
  }
  return out;
}

double depth(const Tree &t, int node) {
  double d = 0;
  for (int x = node; x >= 0 && x != t.root; x = t.nodes[static_cast<size_t>(x)].parent)
    d += t.nodes[static_cast<size_t>(x)].length;
  return d;
}

double maxDepth(const Tree &t) {
  double m = 0;
  for (int leaf : leafOrder(t)) m = std::max(m, depth(t, leaf));
  return m;
}

Result build(const std::vector<QString> &rows, Model model, Method method, int minSites, int outgroupRow) {
  Result r;
  r.all = distances(rows, model);
  r.kept = completeSubset(r.all, minSites);
  const Matrix sub = subMatrix(r.all, r.kept);
  int outgroup = -1;
  for (size_t i = 0; i < r.kept.size(); ++i)
    if (r.kept[i] == outgroupRow) outgroup = static_cast<int>(i);
  r.tree = method == Method::Upgma ? upgma(sub) : neighborJoining(sub, outgroup);
  ladderize(r.tree);
  return r;
}

QString newick(const Tree &t, const QStringList &names) {
  if (t.empty()) return QStringLiteral(";");
  auto quoted = [](const QString &name) {
    static const QString special = QStringLiteral("()[]':;,");
    bool need = name.isEmpty();
    for (QChar ch : name)
      if (ch.isSpace() || special.contains(ch)) { need = true; break; }
    if (!need) return name;
    QString q = name;
    q.replace(QLatin1Char('\''), QStringLiteral("''"));
    return QLatin1Char('\'') + q + QLatin1Char('\'');
  };
  std::function<QString(int)> rec = [&](int x) {
    const Node &nd = t.nodes[static_cast<size_t>(x)];
    QString s;
    if (nd.children.empty()) {
      s = quoted(nd.leaf >= 0 && nd.leaf < names.size() ? names[nd.leaf] : QString());
    } else {
      QStringList parts;
      for (int ch : nd.children) parts << rec(ch);
      s = QLatin1Char('(') + parts.join(QLatin1Char(',')) + QLatin1Char(')');
    }
    if (x != t.root) s += QLatin1Char(':') + QString::number(nd.length, 'g', 6);
    return s;
  };
  return rec(t.root) + QLatin1Char(';');
}

} // namespace PhyloTree

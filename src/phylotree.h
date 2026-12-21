#ifndef PHYLOTREE_H
#define PHYLOTREE_H

#include <QString>
#include <QStringList>
#include <vector>

// Филогенетическое дерево последовательностей одного выравнивания (вкладка «🌳 Tree» нижней панели):
// попарные расстояния по общим колонкам, Neighbor-Joining (Saitou, Nei 1987) или UPGMA, Newick.
namespace PhyloTree {

enum class Model { PDistance, JukesCantor };
enum class Method { NeighborJoining, Upgma };

// Попарные расстояния. sites — число сравнимых колонок пары (в обеих строках A/C/G/T); пара без
// сравнимых колонок получает расстояние −1.
struct Matrix {
  int n = 0;
  std::vector<double> d;
  std::vector<int> sites;
  double at(int i, int j) const { return d[static_cast<size_t>(i) * n + j]; }
  int sitesAt(int i, int j) const { return sites[static_cast<size_t>(i) * n + j]; }
};

// Строки — в колонках одного выравнивания (разной длины: недостающие колонки не сравниваются).
// Сравниваются только колонки, где в обеих строках A, C, G или T (без учёта регистра, U = T):
// гэпы, неоднозначные основания и концы рида пропускаются попарно (pairwise deletion).
Matrix distances(const std::vector<QString> &rows, Model model);

// Расстояние Джукса — Кантора для доли несовпадений p (при p ≥ 0.75 — предел kMaxJukesCantor).
constexpr double kMaxJukesCantor = 5.0;
double jukesCantor(double p);

// Номера строк, у которых каждая пара сравнивается не меньше чем по minSites колонкам: пока есть
// неполные пары, убирается строка с наибольшим их числом (при равенстве — с меньшим числом колонок).
std::vector<int> completeSubset(const Matrix &m, int minSites);
Matrix subMatrix(const Matrix &m, const std::vector<int> &keep);

struct Node {
  int parent = -1;
  std::vector<int> children;
  double length = 0;   // длина ветви к родителю
  int leaf = -1;       // номер строки матрицы для листа, −1 — внутренний узел
};

struct Tree {
  std::vector<Node> nodes;
  int root = -1;
  bool empty() const { return root < 0; }
};

// Neighbor-Joining даёт неукоренённое дерево: корень — посередине ветви outgroup (номер листа) или,
// без него, в середине самого длинного пути между листьями (midpoint rooting). Отрицательные длины
// ветвей заменяются нулём.
Tree neighborJoining(const Matrix &m, int outgroup = -1);
Tree upgma(const Matrix &m);

// Дети каждого узла — по возрастанию числа листьев (маленькие клады сверху), порядок листьев сверху вниз.
void ladderize(Tree &t);
std::vector<int> leafOrder(const Tree &t);   // номера узлов-листьев
int leafCount(const Tree &t, int node);
double depth(const Tree &t, int node);       // расстояние от корня
double maxDepth(const Tree &t);

// Всё вместе: расстояния по всем строкам, строки с достаточным перекрытием (kept), дерево по ним
// (листья — номера в kept), ladderize. outgroupRow — номер строки в rows или −1 (только для NJ).
struct Result {
  Matrix all;
  std::vector<int> kept;
  Tree tree;
};
constexpr int kDefaultMinOverlap = 50;
Result build(const std::vector<QString> &rows, Model model, Method method, int minSites, int outgroupRow = -1);

// Newick с длинами ветвей; имена с пробелами и знаками Newick — в одинарных кавычках.
QString newick(const Tree &t, const QStringList &names);

} // namespace PhyloTree

#endif // PHYLOTREE_H

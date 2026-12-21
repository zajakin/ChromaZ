#ifndef TREETAB_H
#define TREETAB_H

#include "contigwidget.h"
#include "phylotree.h"
#include <QWidget>

class QCheckBox;
class QComboBox;
class QLabel;
class QSpinBox;

// Рисунок дерева: прямоугольная филограмма, длина ветви — по горизонтали, шкала внизу; щелчок по имени
// листа — сигнал leafClicked (номер строки).
class TreeView : public QWidget {
  Q_OBJECT
public:
  explicit TreeView(QWidget *parent = nullptr);
  void setTree(const PhyloTree::Tree &tree, const QStringList &names, const std::vector<int> &kinds, const QString &message);
  void paintTree(QPainter &p, int width) const;   // и для экспорта картинки
  int contentHeight() const;
  bool hasTree() const { return !tree.empty(); }

signals:
  void leafClicked(int leaf);

protected:
  void paintEvent(QPaintEvent *event) override;
  void mousePressEvent(QMouseEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;

private:
  int leafAt(const QPoint &pos) const;
  int rowHeight() const;
  PhyloTree::Tree tree;
  QStringList names;
  std::vector<int> kinds;   // ContigWidget::TreeRow::Kind по номеру листа
  QString message;          // вместо дерева (мало последовательностей и т. п.)
  mutable std::vector<QRect> labelRects;   // по номеру листа, после последней отрисовки
};

// Вкладка «🌳 Tree» нижней панели: дерево ридов контига по попарным расстояниям в колонках выравнивания.
// Строится, только когда вкладка видна.
class TreeTab : public QWidget {
  Q_OBJECT
public:
  explicit TreeTab(ContigWidget *contig, QWidget *parent = nullptr);
  void markStale();
  QString newickText() const;
  bool saveNewick(const QString &path) const;

public slots:
  void copyNewick();
  void saveNewickDialog();
  void copyDistances();
  void saveImageDialog();

protected:
  void showEvent(QShowEvent *event) override;

private:
  void rebuild();
  void saveSettings() const;
  ContigWidget *contig = nullptr;
  QComboBox *method = nullptr;
  QComboBox *model = nullptr;
  QSpinBox *minOverlap = nullptr;
  QCheckBox *withReference = nullptr;
  QCheckBox *withExcluded = nullptr;
  QLabel *summary = nullptr;
  TreeView *view = nullptr;
  std::vector<ContigWidget::TreeRow> rows;   // все строки
  PhyloTree::Matrix matrix;                  // по всем строкам
  std::vector<int> kept;                     // строки дерева (номера в rows)
  PhyloTree::Tree tree;                      // листья — номера в kept
  bool stale = true;
};

#endif // TREETAB_H

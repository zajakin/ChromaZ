#include "treetab.h"
#include "apppaths.h"
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPageSize>
#include <QPainter>
#include <QPdfWriter>
#include <QSaveFile>
#include <QScrollArea>
#include <QSettings>
#include <QSpinBox>
#include <QToolButton>
#include <QVBoxLayout>
#include <cmath>
#include <functional>

namespace {

constexpr int kMaxTreeSequences = 500;   // NJ — O(n³): больше строк окно строило бы заметно долго
constexpr int kMargin = 10;

QColor kindColor(int kind) {
  switch (kind) {
  case ContigWidget::TreeRow::ExcludedRead: return Qt::red;
  case ContigWidget::TreeRow::Reference: return QColor(Qt::darkGreen);
  default: return QColor(Qt::darkBlue);
  }
}

// «Круглая» длина шкалы: 1, 2 или 5 × 10^k, около пятой части глубины дерева.
double niceScale(double maxDepth) {
  if (maxDepth <= 0) return 0;
  const double target = maxDepth / 5;
  const double p = std::pow(10.0, std::floor(std::log10(target)));
  for (double m : {1.0, 2.0, 5.0, 10.0})
    if (m * p >= target) return m * p;
  return 10 * p;
}

} // namespace

TreeView::TreeView(QWidget *parent) : QWidget(parent) {
  setMouseTracking(true);
  setBackgroundRole(QPalette::Base);
  setAutoFillBackground(true);
}

int TreeView::rowHeight() const { return fontMetrics().height() + 4; }

int TreeView::contentHeight() const {
  if (tree.empty()) return 40;
  return kMargin + static_cast<int>(PhyloTree::leafOrder(tree).size()) * rowHeight() + 2 * rowHeight() + kMargin;
}

void TreeView::setTree(const PhyloTree::Tree &t, const QStringList &n, const std::vector<int> &k, const QString &msg) {
  tree = t;
  names = n;
  kinds = k;
  message = msg;
  labelRects.clear();
  setMinimumHeight(contentHeight());
  update();
}

void TreeView::paintTree(QPainter &p, int width) const {
  p.setRenderHint(QPainter::Antialiasing);
  p.setFont(font());
  const QFontMetrics fm(font());
  labelRects.assign(static_cast<size_t>(names.size()), QRect());
  if (tree.empty()) {
    p.setPen(palette().color(QPalette::PlaceholderText));
    p.drawText(QRect(kMargin, kMargin, width - 2 * kMargin, 24), Qt::AlignLeft | Qt::AlignVCenter, message);
    return;
  }
  const std::vector<int> order = PhyloTree::leafOrder(tree);
  const int rowH = rowHeight();
  int labelW = 0;
  for (const QString &n : names) labelW = std::max(labelW, fm.horizontalAdvance(n));
  labelW = std::min(labelW, std::max(120, width / 2));
  const int treeW = std::max(80, width - 2 * kMargin - labelW - 8);
  const double maxD = PhyloTree::maxDepth(tree);
  const double xs = maxD > 0 ? treeW / maxD : 0;

  // Координаты узлов: x — по расстоянию от корня, y листьев — по порядку, внутренних — середина детей.
  std::vector<double> x(tree.nodes.size()), y(tree.nodes.size());
  for (size_t i = 0; i < order.size(); ++i) y[static_cast<size_t>(order[i])] = kMargin + (i + 0.5) * rowH;
  std::function<void(int, double)> place = [&](int node, double d) {
    const PhyloTree::Node &nd = tree.nodes[static_cast<size_t>(node)];
    x[static_cast<size_t>(node)] = kMargin + d * xs;
    if (nd.children.empty()) return;
    for (int ch : nd.children) place(ch, d + tree.nodes[static_cast<size_t>(ch)].length);
    y[static_cast<size_t>(node)] = (y[static_cast<size_t>(nd.children.front())] + y[static_cast<size_t>(nd.children.back())]) / 2;
  };
  place(tree.root, 0);

  p.setPen(QPen(QColor(60, 60, 60), 1.5));
  for (size_t i = 0; i < tree.nodes.size(); ++i) {
    const PhyloTree::Node &nd = tree.nodes[i];
    if (nd.parent >= 0)
      p.drawLine(QPointF(x[static_cast<size_t>(nd.parent)], y[i]), QPointF(x[i], y[i]));
    if (!nd.children.empty())
      p.drawLine(QPointF(x[i], y[static_cast<size_t>(nd.children.front())]), QPointF(x[i], y[static_cast<size_t>(nd.children.back())]));
  }
  for (int leafNode : order) {
    const int leaf = tree.nodes[static_cast<size_t>(leafNode)].leaf;
    if (leaf < 0 || leaf >= names.size()) continue;
    const QString text = fm.elidedText(names[leaf], Qt::ElideMiddle, labelW);
    const QRect r(qRound(x[static_cast<size_t>(leafNode)]) + 6, qRound(y[static_cast<size_t>(leafNode)] - rowH / 2.0),
                  fm.horizontalAdvance(text) + 2, rowH);
    p.setPen(kindColor(leaf < static_cast<int>(kinds.size()) ? kinds[static_cast<size_t>(leaf)] : 0));
    p.drawText(r, Qt::AlignLeft | Qt::AlignVCenter, text);
    labelRects[static_cast<size_t>(leaf)] = r;
  }

  // Шкала длины ветвей.
  const double scale = niceScale(maxD);
  if (scale > 0) {
    const double y0 = kMargin + order.size() * rowH + rowH;
    const double len = scale * xs;
    p.setPen(QPen(QColor(60, 60, 60), 1.5));
    p.drawLine(QPointF(kMargin, y0), QPointF(kMargin + len, y0));
    p.drawLine(QPointF(kMargin, y0 - 3), QPointF(kMargin, y0 + 3));
    p.drawLine(QPointF(kMargin + len, y0 - 3), QPointF(kMargin + len, y0 + 3));
    p.setPen(palette().color(QPalette::Text));
    p.drawText(QPointF(kMargin + len + 6, y0 + fm.ascent() / 2.0 - 1), QString::number(scale, 'g', 3));
  }
}

void TreeView::paintEvent(QPaintEvent *) {
  QPainter p(this);
  paintTree(p, width());
}

int TreeView::leafAt(const QPoint &pos) const {
  for (size_t i = 0; i < labelRects.size(); ++i)
    if (labelRects[i].contains(pos)) return static_cast<int>(i);
  return -1;
}

void TreeView::mousePressEvent(QMouseEvent *event) {
  const int leaf = event->button() == Qt::LeftButton ? leafAt(event->position().toPoint()) : -1;
  if (leaf >= 0) emit leafClicked(leaf);
  else QWidget::mousePressEvent(event);
}

void TreeView::mouseMoveEvent(QMouseEvent *event) {
  const int leaf = leafAt(event->position().toPoint());
  setCursor(leaf >= 0 ? Qt::PointingHandCursor : Qt::ArrowCursor);
  setToolTip(leaf >= 0 ? names[leaf] + QLatin1Char('\n') + tr("Click to show the sequence in the alignment") : QString());
  QWidget::mouseMoveEvent(event);
}

TreeTab::TreeTab(ContigWidget *c, QWidget *parent) : QWidget(parent), contig(c) {
  auto *layout = new QVBoxLayout(this);
  layout->setContentsMargins(4, 2, 4, 2);
  layout->setSpacing(2);
  auto *bar = new QHBoxLayout();
  method = new QComboBox(this);
  method->addItem(tr("Neighbor-Joining"), static_cast<int>(PhyloTree::Method::NeighborJoining));
  method->addItem("UPGMA", static_cast<int>(PhyloTree::Method::Upgma));
  method->setToolTip(tr("Neighbor-Joining: unrooted tree, rooted at the reference or at the midpoint; "
                        "UPGMA: rooted tree that assumes a constant rate"));
  bar->addWidget(method);
  model = new QComboBox(this);
  model->addItem(tr("Jukes–Cantor"), static_cast<int>(PhyloTree::Model::JukesCantor));
  model->addItem(tr("p-distance"), static_cast<int>(PhyloTree::Model::PDistance));
  model->setToolTip(tr("Distance: share of differing bases (p-distance) or its Jukes–Cantor correction "
                       "for multiple substitutions. Only columns where both sequences have A, C, G or T are compared"));
  bar->addWidget(model);
  bar->addWidget(new QLabel(tr(" Min overlap:"), this));
  minOverlap = new QSpinBox(this);
  minOverlap->setRange(1, 100000);
  minOverlap->setSuffix(tr(" bp"));
  minOverlap->setToolTip(tr("Fewest compared columns for a pair of sequences; sequences that overlap less are left out of the tree"));
  bar->addWidget(minOverlap);
  withReference = new QCheckBox(tr("Reference"), this);
  withReference->setToolTip(tr("Add the reference to the tree and root the Neighbor-Joining tree at it"));
  bar->addWidget(withReference);
  withExcluded = new QCheckBox(tr("Reads below the line"), this);
  withExcluded->setToolTip(tr("Add the reads below the red line (not in the contig), in red"));
  bar->addWidget(withExcluded);
  bar->addStretch(1);
  auto *exportButton = new QToolButton(this);
  exportButton->setText(tr("📤 Export"));
  exportButton->setPopupMode(QToolButton::InstantPopup);
  exportButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
  auto *menu = new QMenu(exportButton);
  menu->addAction(tr("Copy Newick"), this, &TreeTab::copyNewick);
  menu->addAction(tr("Save Newick..."), this, &TreeTab::saveNewickDialog);
  menu->addAction(tr("Save Image (PNG, PDF)..."), this, &TreeTab::saveImageDialog);
  menu->addAction(tr("Copy Distance Matrix"), this, &TreeTab::copyDistances);
  exportButton->setMenu(menu);
  bar->addWidget(exportButton);
  layout->addLayout(bar);
  summary = new QLabel(this);
  summary->setWordWrap(true);
  layout->addWidget(summary);
  view = new TreeView(this);
  auto *scroll = new QScrollArea(this);
  scroll->setWidgetResizable(true);
  scroll->setWidget(view);
  layout->addWidget(scroll, 1);

  {
    std::unique_ptr<QSettings> s = AppPaths::settings();
    method->setCurrentIndex(std::max(0, method->findData(s->value("tree/method", 0).toInt())));
    model->setCurrentIndex(std::max(0, model->findData(s->value("tree/model", static_cast<int>(PhyloTree::Model::JukesCantor)).toInt())));
    minOverlap->setValue(s->value("tree/minOverlap", PhyloTree::kDefaultMinOverlap).toInt());
    withReference->setChecked(s->value("tree/reference", true).toBool());
    withExcluded->setChecked(s->value("tree/excluded", false).toBool());
  }
  auto changed = [this]() {
    saveSettings();
    markStale();
  };
  connect(method, &QComboBox::currentIndexChanged, this, changed);
  connect(model, &QComboBox::currentIndexChanged, this, changed);
  connect(minOverlap, &QSpinBox::valueChanged, this, changed);
  connect(withReference, &QCheckBox::toggled, this, changed);
  connect(withExcluded, &QCheckBox::toggled, this, changed);
  connect(view, &TreeView::leafClicked, this, [this](int leaf) {
    if (leaf < 0 || leaf >= static_cast<int>(kept.size())) return;
    const ContigWidget::TreeRow &r = rows[static_cast<size_t>(kept[static_cast<size_t>(leaf)])];
    contig->showColumnInTrack(r.firstColumn, r.uid);
  });
}

void TreeTab::saveSettings() const {
  std::unique_ptr<QSettings> s = AppPaths::settings();
  s->setValue("tree/method", method->currentData().toInt());
  s->setValue("tree/model", model->currentData().toInt());
  s->setValue("tree/minOverlap", minOverlap->value());
  s->setValue("tree/reference", withReference->isChecked());
  s->setValue("tree/excluded", withExcluded->isChecked());
}

void TreeTab::markStale() {
  stale = true;
  if (isVisible()) rebuild();
}

void TreeTab::showEvent(QShowEvent *event) {
  QWidget::showEvent(event);
  if (stale) rebuild();
}

void TreeTab::rebuild() {
  stale = false;
  withReference->setEnabled(contig->hasUserReference());   // без своего референса флажок не действует
  rows = contig->treeRows(withReference->isChecked(), withExcluded->isChecked());
  kept.clear();
  tree = PhyloTree::Tree();
  matrix = PhyloTree::Matrix();
  QString message;
  if (rows.size() > static_cast<size_t>(kMaxTreeSequences)) {
    message = tr("Too many sequences for a tree: %1 (at most %2)").arg(rows.size()).arg(kMaxTreeSequences);
  } else {
    std::vector<QString> seqs;
    int outgroup = -1;
    for (size_t i = 0; i < rows.size(); ++i) {
      seqs.push_back(rows[i].row);
      if (rows[i].kind == ContigWidget::TreeRow::Reference) outgroup = static_cast<int>(i);
    }
    const auto m = static_cast<PhyloTree::Method>(method->currentData().toInt());
    PhyloTree::Result res = PhyloTree::build(seqs, static_cast<PhyloTree::Model>(model->currentData().toInt()), m,
                                             minOverlap->value(), outgroup);
    matrix = res.all;
    kept = res.kept;
    if (kept.size() >= 2) tree = res.tree;
    else message = tr("A tree needs at least 2 sequences that overlap by %n column(s) or more", nullptr, minOverlap->value());
  }
  QStringList names;
  std::vector<int> kinds;
  for (int k : kept) {
    names << rows[static_cast<size_t>(k)].name;
    kinds.push_back(rows[static_cast<size_t>(k)].kind);
  }
  view->setTree(tree, names, kinds, message);

  QString text;
  if (!tree.empty()) {
    text = tr("%n sequence(s)", nullptr, static_cast<int>(kept.size()));
    if (method->currentData().toInt() == static_cast<int>(PhyloTree::Method::NeighborJoining))
      text += QStringLiteral(" · ") + (withReference->isChecked() && contig->hasUserReference()
                                           ? tr("rooted at the reference") : tr("midpoint root"));
    text += QStringLiteral(" · ") + (model->currentData().toInt() == static_cast<int>(PhyloTree::Model::PDistance)
                                         ? tr("scale: differences per site") : tr("scale: substitutions per site"));
  }
  QStringList left;
  for (size_t i = 0; i < rows.size(); ++i)
    if (std::find(kept.begin(), kept.end(), static_cast<int>(i)) == kept.end()) left << rows[i].name;
  if (!left.isEmpty() && rows.size() <= static_cast<size_t>(kMaxTreeSequences)) {
    if (!text.isEmpty()) text += QStringLiteral(" · ");
    text += tr("not in the tree (overlap < %1 bp): %2").arg(minOverlap->value()).arg(left.join(QStringLiteral(", ")));
  }
  summary->setText(text);
  summary->setVisible(!text.isEmpty());
}

QString TreeTab::newickText() const {
  if (tree.empty()) return QString();
  QStringList names;
  for (int k : kept) names << rows[static_cast<size_t>(k)].name;
  return PhyloTree::newick(tree, names);
}

void TreeTab::copyNewick() {
  if (stale) rebuild();
  const QString t = newickText();
  if (t.isEmpty()) return;
  QApplication::clipboard()->setText(t + QLatin1Char('\n'));
}

bool TreeTab::saveNewick(const QString &path) const {
  QSaveFile f(path);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
  f.write((newickText() + QLatin1Char('\n')).toUtf8());
  return f.commit();
}

void TreeTab::saveNewickDialog() {
  if (stale) rebuild();
  if (tree.empty()) return;
  const QString path = QFileDialog::getSaveFileName(this, tr("Save Tree (Newick)"), "tree.nwk",
                                                    tr("Newick (*.nwk *.newick *.tree);;All Files (*)"));
  if (path.isEmpty()) return;
  if (!saveNewick(path)) QMessageBox::warning(this, tr("Save Tree"), tr("Could not write %1").arg(path));
}

void TreeTab::copyDistances() {
  if (stale) rebuild();
  if (matrix.n == 0) return;
  // Все строки, и не попавшие в дерево: пара без сравнимых колонок — «NA».
  QString out = QStringLiteral("\t");
  QStringList head;
  for (const auto &r : rows) head << r.name;
  out += head.join(QLatin1Char('\t')) + QLatin1Char('\n');
  for (int i = 0; i < matrix.n; ++i) {
    QStringList line{rows[static_cast<size_t>(i)].name};
    for (int j = 0; j < matrix.n; ++j)
      line << (matrix.at(i, j) < 0 ? QStringLiteral("NA") : QString::number(matrix.at(i, j), 'f', 5));
    out += line.join(QLatin1Char('\t')) + QLatin1Char('\n');
  }
  QApplication::clipboard()->setText(out);
}

void TreeTab::saveImageDialog() {
  if (stale) rebuild();
  if (tree.empty()) return;
  QString selected;
  const QString path = QFileDialog::getSaveFileName(this, tr("Save Tree Image"), "tree.png",
                                                    tr("PNG Image (*.png);;PDF (*.pdf)"), &selected);
  if (path.isEmpty()) return;
  const int w = std::max(600, view->width()), h = view->contentHeight();
  bool ok = false;
  if (path.endsWith(".pdf", Qt::CaseInsensitive)) {
    QPdfWriter pdf(path);
    pdf.setResolution(72);
    pdf.setPageSize(QPageSize(QSizeF(w, h), QPageSize::Point));
    pdf.setPageMargins(QMarginsF(0, 0, 0, 0));
    QPainter p;
    if (p.begin(&pdf)) {
      view->paintTree(p, w);
      ok = p.end();
    }
  } else {
    QImage img(w * 2, h * 2, QImage::Format_ARGB32);
    img.setDevicePixelRatio(2);
    img.fill(Qt::white);
    QPainter p(&img);
    view->paintTree(p, w);
    p.end();
    ok = img.save(path);
  }
  view->update();   // рисунок для файла сдвинул места имён: перерисовать вкладку
  if (!ok) QMessageBox::warning(this, tr("Save Tree"), tr("Could not write %1").arg(path));
}

#include "differencestab.h"
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSaveFile>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTextStream>
#include <QVBoxLayout>
#include <map>

namespace {

// Ячейка с числовым ключом сортировки (Qt::UserRole).
class SortItem : public QTableWidgetItem {
public:
  SortItem(const QString &text, double key) : QTableWidgetItem(text) { setData(Qt::UserRole, key); }
  bool operator<(const QTableWidgetItem &other) const override {
    return data(Qt::UserRole).toDouble() < other.data(Qt::UserRole).toDouble();
  }
};

constexpr int kEventRole = Qt::UserRole + 1;   // номер события в evs (в ячейке позиции)

QString numberOrDash(int v) { return v >= 0 ? QString::number(v) : QStringLiteral("–"); }

// Аллель в таблице: длинный — сокращён (полностью — в подсказке и в TSV).
QTableWidgetItem *alleleItem(const QString &allele) {
  if (allele.isEmpty()) return new QTableWidgetItem(QStringLiteral("-"));
  if (allele.size() <= 20) return new QTableWidgetItem(allele);
  auto *item = new QTableWidgetItem(QString("%1… (%2)").arg(allele.left(14)).arg(allele.size()));
  item->setToolTip(allele.size() > 2000 ? allele.left(2000) + QStringLiteral("…") : allele);
  return item;
}

} // namespace

DifferencesTab::DifferencesTab(QWidget *parent) : QWidget(parent) {
  auto *layout = new QVBoxLayout(this);
  layout->setContentsMargins(4, 2, 4, 2);
  layout->setSpacing(2);
  auto *bar = new QHBoxLayout();
  summary = new QLabel(this);
  hideNoCoverage = new QCheckBox("Hide no-coverage", this);
  hideNoCoverage->setToolTip("Hide the regions of the reference that no read covers");
  onlyInFeatures = new QCheckBox("Only in features", this);
  onlyInFeatures->setToolTip("Show only differences inside the annotated features of the reference");
  exportButton = new QPushButton("Export TSV...", this);
  copyButton = new QPushButton("Copy", this);
  copyButton->setToolTip("Copy the selected rows (or all shown rows) as tab-separated text");
  bar->addWidget(summary, 1);
  bar->addWidget(hideNoCoverage);
  bar->addWidget(onlyInFeatures);
  bar->addWidget(exportButton);
  bar->addWidget(copyButton);
  layout->addLayout(bar);

  stack = new QStackedWidget(this);
  auto *hint = new QLabel("Load a reference sequence (📂 Load Reference Sequence) to see where the consensus differs from it: "
                          "substitutions, insertions, deletions, ambiguous bases and regions without reads.", stack);
  hint->setWordWrap(true);
  hint->setAlignment(Qt::AlignCenter);
  hint->setObjectName("DifferencesHint");
  table = new QTableWidget(stack);
  table->setObjectName("DifferencesTable");
  table->setColumnCount(11);
  table->setHorizontalHeaderLabels({"Position", "Type", "Ref", "Consensus", "Depth", "Support +", "Support −", "Mean Q",
                                    "Cons Q", "Feature", "Effect"});
  table->horizontalHeaderItem(5)->setToolTip("Reads in forward orientation that show the consensus allele");
  table->horizontalHeaderItem(6)->setToolTip("Reads in reverse orientation that show the consensus allele");
  table->horizontalHeaderItem(7)->setToolTip("Mean Phred quality of these bases (deletion: of the neighbouring bases)");
  table->horizontalHeaderItem(8)->setToolTip("Consensus quality (step 6.3: weight of the call minus its strongest rival)");
  table->setEditTriggers(QAbstractItemView::NoEditTriggers);
  table->setSelectionBehavior(QAbstractItemView::SelectRows);
  table->verticalHeader()->setVisible(false);
  table->horizontalHeader()->setStretchLastSection(true);
  table->setSortingEnabled(true);
  stack->addWidget(hint);
  stack->addWidget(table);
  layout->addWidget(stack, 1);

  connect(hideNoCoverage, &QCheckBox::toggled, this, [this]() { applyFilters(); });
  connect(onlyInFeatures, &QCheckBox::toggled, this, [this]() { applyFilters(); });
  connect(exportButton, &QPushButton::clicked, this, &DifferencesTab::exportTsvDialog);
  connect(copyButton, &QPushButton::clicked, this, &DifferencesTab::copyRows);
  connect(table, &QTableWidget::itemDoubleClicked, this, [this](QTableWidgetItem *item) {
    const QTableWidgetItem *pos = table->item(item->row(), 0);
    const int i = pos ? pos->data(kEventRole).toInt() : -1;
    if (i >= 0 && i < static_cast<int>(evs.size())) emit rangeActivated(evs[static_cast<size_t>(i)].colStart, evs[static_cast<size_t>(i)].colEnd);
  });
  setEvents({}, false);
}

void DifferencesTab::setEvents(std::vector<Variants::Event> events, bool hasReference) {
  evs = std::move(events);
  hasRef = hasReference;
  stale = true;
  exportButton->setEnabled(hasRef);
  copyButton->setEnabled(hasRef);
  if (isVisible()) populate();
  else summary->setText(summaryText());
}

QString DifferencesTab::summaryText() const {
  if (!hasRef) return {};
  const Variants::Summary s = Variants::summarize(evs);
  return QString("%1 difference%2, %3 uncovered region%4").arg(s.differences).arg(s.differences == 1 ? "" : "s")
      .arg(s.uncovered).arg(s.uncovered == 1 ? "" : "s");
}

bool DifferencesTab::passes(const Variants::Event &e) const {
  if (hideNoCoverage->isChecked() && e.type == Variants::Event::NoCoverage) return false;
  if (onlyInFeatures->isChecked() && e.feature.isEmpty()) return false;
  return true;
}

void DifferencesTab::showEvent(QShowEvent *event) {
  QWidget::showEvent(event);
  if (stale) populate();
}

void DifferencesTab::populate() {
  stale = false;
  stack->setCurrentIndex(hasRef ? 1 : 0);
  table->setSortingEnabled(false);
  table->clearContents();
  table->setRowCount(static_cast<int>(evs.size()));
  for (int r = 0; r < static_cast<int>(evs.size()); ++r) {
    const Variants::Event &e = evs[static_cast<size_t>(r)];
    auto *pos = new SortItem(e.position(), e.refFrom + (e.type == Variants::Event::Insertion ? 0.5 : 0.0));
    pos->setData(kEventRole, r);
    table->setItem(r, 0, pos);
    table->setItem(r, 1, new QTableWidgetItem(e.typeName()));
    table->setItem(r, 2, alleleItem(e.refAllele));
    table->setItem(r, 3, alleleItem(e.consAllele));
    table->setItem(r, 4, new SortItem(QString::number(e.depth), e.depth));
    table->setItem(r, 5, new SortItem(numberOrDash(e.supportFwd), e.supportFwd));
    table->setItem(r, 6, new SortItem(numberOrDash(e.supportRev), e.supportRev));
    table->setItem(r, 7, new SortItem(e.meanQ >= 0 ? QString::number(e.meanQ, 'f', 1) : QStringLiteral("–"), e.meanQ));
    table->setItem(r, 8, new SortItem(numberOrDash(e.consQ), e.consQ));
    table->setItem(r, 9, new QTableWidgetItem(e.feature));
    table->setItem(r, 10, new QTableWidgetItem(e.effect));
    if (e.type == Variants::Event::NoCoverage)
      for (int c = 0; c < table->columnCount(); ++c) table->item(r, c)->setForeground(Qt::gray);
  }
  table->setSortingEnabled(true);
  table->resizeColumnsToContents();
  applyFilters();
}

void DifferencesTab::applyFilters() {
  int shown = 0;
  for (int r = 0; r < table->rowCount(); ++r) {
    const QTableWidgetItem *pos = table->item(r, 0);
    const int i = pos ? pos->data(kEventRole).toInt() : -1;
    const bool ok = i >= 0 && i < static_cast<int>(evs.size()) && passes(evs[static_cast<size_t>(i)]);
    table->setRowHidden(r, !ok);
    if (ok) ++shown;
  }
  QString text = summaryText();
  if (hasRef && shown < static_cast<int>(evs.size())) text += QString(" · %1 shown").arg(shown);
  summary->setText(text);
}

bool DifferencesTab::exportTsv(const QString &path) const {
  QSaveFile f(path);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
  QTextStream out(&f);
  out << Variants::tsvHeader() << "\n";
  for (const Variants::Event &e : evs) if (passes(e)) out << Variants::tsvLine(e) << "\n";
  out.flush();
  return f.commit();
}

void DifferencesTab::exportTsvDialog() {
  if (!hasRef) return;
  const QString path = QFileDialog::getSaveFileName(this, "Export Differences", "differences.tsv", "TSV (*.tsv *.txt)");
  if (path.isEmpty()) return;
  if (!exportTsv(path)) QMessageBox::warning(this, "Export Differences", "The file could not be written:\n" + path);
}

void DifferencesTab::copyRows() {
  if (stale) populate();
  std::map<int, int> rows;   // строка таблицы → событие, в порядке строк
  const auto selected = table->selectionModel() ? table->selectionModel()->selectedRows() : QModelIndexList();
  for (int r = 0; r < table->rowCount(); ++r) {
    if (table->isRowHidden(r)) continue;
    bool sel = selected.isEmpty();
    for (const QModelIndex &ix : selected) if (ix.row() == r) sel = true;
    if (sel) rows[r] = table->item(r, 0)->data(kEventRole).toInt();
  }
  QString text = Variants::tsvHeader() + "\n";
  for (const auto &[row, i] : rows) text += Variants::tsvLine(evs[static_cast<size_t>(i)]) + "\n";
  QApplication::clipboard()->setText(text);
}

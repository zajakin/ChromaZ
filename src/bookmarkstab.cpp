#include "bookmarkstab.h"
#include "contigwidget.h"
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QShortcut>
#include <QTableWidget>
#include <QVBoxLayout>
#include <set>

namespace {
constexpr int kIndexRole = Qt::UserRole + 1;   // номер закладки
}

BookmarksTab::BookmarksTab(ContigWidget *c, QWidget *parent) : QWidget(parent), contig(c) {
  auto *layout = new QVBoxLayout(this);
  layout->setContentsMargins(4, 2, 4, 2);
  layout->setSpacing(2);
  auto *bar = new QHBoxLayout();
  summary = new QLabel(this);
  bar->addWidget(summary, 1);
  auto *del = new QPushButton("Delete", this);
  del->setToolTip("Delete the selected bookmarks (Delete)");
  connect(del, &QPushButton::clicked, this, &BookmarksTab::deleteSelected);
  bar->addWidget(del);
  layout->addLayout(bar);
  table = new QTableWidget(this);
  table->setObjectName("BookmarksTable");
  table->setColumnCount(3);
  table->setHorizontalHeaderLabels({"Position", "Length", "Note"});
  table->setSelectionBehavior(QAbstractItemView::SelectRows);
  table->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed | QAbstractItemView::AnyKeyPressed);
  table->verticalHeader()->setVisible(false);
  table->horizontalHeader()->setStretchLastSection(true);
  layout->addWidget(table, 1);
  auto *hint = new QLabel("With a user reference a bookmark follows its reference positions after re-alignment; "
                          "with the automatic contig it stays in its column and may move. "
                          "Ctrl+B — set or remove, F2 — note, Ctrl+Alt+→ / ← — next and previous.", this);
  hint->setWordWrap(true);
  hint->setStyleSheet("color: gray;");
  layout->addWidget(hint);
  connect(table, &QTableWidget::itemChanged, this, &BookmarksTab::onItemChanged);
  connect(table, &QTableWidget::itemDoubleClicked, this, [this](QTableWidgetItem *item) {
    if (item->column() == 2) return;   // заметка редактируется на месте
    const QTableWidgetItem *pos = table->item(item->row(), 0);
    if (pos) contig->gotoBookmark(pos->data(kIndexRole).toInt());
  });
  auto *delKey = new QShortcut(QKeySequence::Delete, table, nullptr, nullptr, Qt::WidgetWithChildrenShortcut);
  connect(delKey, &QShortcut::activated, this, &BookmarksTab::deleteSelected);
}

void BookmarksTab::markStale() {
  stale = true;
  if (isVisible()) populate();
}

void BookmarksTab::showEvent(QShowEvent *event) {
  QWidget::showEvent(event);
  if (stale) populate();
}

void BookmarksTab::populate() {
  stale = false;
  populating = true;
  const std::vector<Bookmark> &list = contig->getBookmarks();
  table->clearContents();
  table->setRowCount(static_cast<int>(list.size()));
  for (int r = 0; r < static_cast<int>(list.size()); ++r) {
    const Bookmark &b = list[static_cast<size_t>(r)];
    auto *pos = new QTableWidgetItem(contig->bookmarkPosition(b));
    pos->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    pos->setData(kIndexRole, r);
    table->setItem(r, 0, pos);
    auto *len = new QTableWidgetItem(QString::number(b.length));
    len->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    table->setItem(r, 1, len);
    table->setItem(r, 2, new QTableWidgetItem(b.note));
  }
  table->resizeColumnToContents(0);
  summary->setText(list.empty() ? QStringLiteral("No bookmarks (Ctrl+B sets one on the selection)")
                                : QString("%1 bookmark%2").arg(list.size()).arg(list.size() == 1 ? "" : "s"));
  populating = false;
}

void BookmarksTab::onItemChanged(QTableWidgetItem *item) {
  if (populating || item->column() != 2) return;
  const QTableWidgetItem *pos = table->item(item->row(), 0);
  if (pos) contig->setBookmarkNote(pos->data(kIndexRole).toInt(), item->text());
}

void BookmarksTab::deleteSelected() {
  std::set<int, std::greater<int>> rows;   // с конца: номера оставшихся не сдвигаются
  if (table->selectionModel())
    for (const QModelIndex &ix : table->selectionModel()->selectedRows())
      if (const QTableWidgetItem *pos = table->item(ix.row(), 0)) rows.insert(pos->data(kIndexRole).toInt());
  for (int i : rows) contig->removeBookmark(i);
}

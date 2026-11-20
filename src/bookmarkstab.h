#ifndef BOOKMARKSTAB_H
#define BOOKMARKSTAB_H

#include <QWidget>

class ContigWidget;
class QLabel;
class QTableWidget;
class QTableWidgetItem;

// Вкладка «Bookmarks» нижней панели (шаг 6.10): позиция, длина, заметка (редактируется).
// Двойной щелчок — переход, Delete — удаление.
class BookmarksTab : public QWidget {
  Q_OBJECT
public:
  explicit BookmarksTab(ContigWidget *contig, QWidget *parent = nullptr);
  void markStale();

public slots:
  void deleteSelected();

protected:
  void showEvent(QShowEvent *event) override;

private:
  void populate();
  void onItemChanged(QTableWidgetItem *item);
  ContigWidget *contig = nullptr;
  QTableWidget *table = nullptr;
  QLabel *summary = nullptr;
  bool stale = true;
  bool populating = false;
};

#endif // BOOKMARKSTAB_H

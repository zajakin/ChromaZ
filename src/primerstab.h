#ifndef PRIMERSTAB_H
#define PRIMERSTAB_H

#include <QWidget>
#include <vector>
#include "primers.h"

class ContigWidget;
class QLabel;
class QTableWidget;
class QTableWidgetItem;
class QHBoxLayout;

// Вкладка «Primers» нижней панели (шаг 6.7): библиотека праймеров (общая для всех проектов) и
// число сайтов на референсе и на консенсусе. Таблица заполняется, только когда вкладка видна.
class PrimersTab : public QWidget {
  Q_OBJECT
public:
  explicit PrimersTab(ContigWidget *contig, QWidget *parent = nullptr);
  void markStale();
  // Добавить свои праймеры (повторы по имени и последовательности пропускаются); число добавленных.
  int addPrimers(std::vector<Primer> list);
  QHBoxLayout *buttonRow() const { return buttons; }   // для кнопок шага 6.16
  std::vector<int> selectedPrimers() const;            // номера в библиотеке выбранных строк

public slots:
  void addPrimerDialog();
  void pasteFromClipboard();
  void importFastaDialog();
  void exportFastaDialog();
  void removeSelected();

protected:
  void showEvent(QShowEvent *event) override;

private:
  void populate();
  void onItemChanged(QTableWidgetItem *item);
  ContigWidget *contig = nullptr;
  QTableWidget *table = nullptr;
  QLabel *summary = nullptr;
  QHBoxLayout *buttons = nullptr;
  bool stale = true;
  bool populating = false;
};

#endif // PRIMERSTAB_H

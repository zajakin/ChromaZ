#ifndef DIFFERENCESTAB_H
#define DIFFERENCESTAB_H

#include <QWidget>
#include <vector>
#include "variants.h"

class QCheckBox;
class QLabel;
class QPushButton;
class QStackedWidget;
class QTableWidget;

// Вкладка «Differences» нижней панели (шаг 6.6): отличия консенсуса от пользовательского референса.
// Таблица заполняется, только когда вкладка видна (до этого — флаг «устарело»).
class DifferencesTab : public QWidget {
  Q_OBJECT
public:
  explicit DifferencesTab(QWidget *parent = nullptr);
  void setEvents(std::vector<Variants::Event> events, bool hasReference);
  const std::vector<Variants::Event> &events() const { return evs; }
  // «12 differences, 2 uncovered regions»; пусто без пользовательского референса.
  QString summaryText() const;
  // Видимые (с учётом флажков) события в порядке позиций; false — файл не записан.
  bool exportTsv(const QString &path) const;

public slots:
  void exportTsvDialog();
  void copyRows();   // выделенные строки или все видимые — TSV с заголовком в буфер обмена

signals:
  void rangeActivated(int colStart, int colEnd);   // двойной щелчок: показать колонки события

protected:
  void showEvent(QShowEvent *event) override;

private:
  void populate();
  void applyFilters();
  bool passes(const Variants::Event &e) const;
  std::vector<Variants::Event> evs;
  bool hasRef = false;
  bool stale = true;
  QStackedWidget *stack = nullptr;
  QTableWidget *table = nullptr;
  QLabel *summary = nullptr;
  QCheckBox *hideNoCoverage = nullptr;
  QCheckBox *onlyInFeatures = nullptr;
  QPushButton *exportButton = nullptr;
  QPushButton *copyButton = nullptr;
};

#endif // DIFFERENCESTAB_H

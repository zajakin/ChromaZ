#ifndef HETEROPLASMYDIALOGS_H
#define HETEROPLASMYDIALOGS_H

#include <QDialog>
#include <vector>
#include "heteroplasmy.h"

class ContigWidget;
class QCheckBox;
class QDoubleSpinBox;
class QLabel;
class QSpinBox;
class QTableWidget;

// Параметры поиска гетероплазмии: переключатель, пороги MR, SR, AQ и участок в позициях референса.
class PhSettingsDialog : public QDialog {
  Q_OBJECT
public:
  PhSettingsDialog(bool enabled, const PhParams &params, int regionStart, int regionEnd, QWidget *parent = nullptr);
  bool isDetectionEnabled() const;
  PhParams params() const;
  int regionStart() const;
  int regionEnd() const;

private:
  void setValues(const PhParams &p, int start, int end);
  QCheckBox *enableBox = nullptr;
  QDoubleSpinBox *mrSpin = nullptr;
  QDoubleSpinBox *srSpin = nullptr;
  QDoubleSpinBox *aqSpin = nullptr;
  QSpinBox *startSpin = nullptr;
  QSpinBox *endSpin = nullptr;
};

// Таблица попаданий и пропущенных треков. Обновляется вместе с результатами поиска;
// двойной щелчок по попаданию — переход к колонке в треке.
class PhReportDialog : public QDialog {
  Q_OBJECT
public:
  explicit PhReportDialog(ContigWidget *contig, QWidget *parent = nullptr);

private:
  void refresh();
  void exportTsv();
  ContigWidget *contig = nullptr;
  QTableWidget *table = nullptr;
  QLabel *summary = nullptr;
  std::vector<PhReportRow> rows;
};

#endif // HETEROPLASMYDIALOGS_H

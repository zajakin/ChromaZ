#ifndef TRIMSETTINGSDIALOG_H
#define TRIMSETTINGSDIALOG_H

#include <QDialog>
#include "trimming.h"

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QSpinBox;

// Edit → Trim Settings…: способ обрезки концов ридов по качеству и обрезка при загрузке.
class TrimSettingsDialog : public QDialog {
  Q_OBJECT
public:
  explicit TrimSettingsDialog(const Trimming::Settings &s, QWidget *parent = nullptr);
  Trimming::Settings settings() const;

private:
  void updateEnabled();
  QComboBox *modeCombo = nullptr;
  QDoubleSpinBox *limitSpin = nullptr;
  QSpinBox *phredSpin = nullptr;
  QSpinBox *minLengthSpin = nullptr;
  QCheckBox *onLoadBox = nullptr;
};

#endif // TRIMSETTINGSDIALOG_H

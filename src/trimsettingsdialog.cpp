#include "trimsettingsdialog.h"
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>
#include <QVBoxLayout>

TrimSettingsDialog::TrimSettingsDialog(const Trimming::Settings &s, QWidget *parent) : QDialog(parent) {
  setWindowTitle(tr("Trim Settings"));
  auto *layout = new QVBoxLayout(this);
  auto *intro = new QLabel(tr("«✂ Trim Low Quality» trims the low-quality ends of all reads at once with these settings."), this);
  intro->setWordWrap(true);
  layout->addWidget(intro);

  auto *form = new QFormLayout();
  modeCombo = new QComboBox(this);
  modeCombo->addItem(tr("Mott (error limit)"), static_cast<int>(Trimming::Settings::Mott));
  modeCombo->addItem(tr("Phred threshold"), static_cast<int>(Trimming::Settings::Threshold));
  modeCombo->setToolTip(tr("Mott keeps the stretch of the read with the best balance of quality (modified Mott algorithm);\n"
                        "Phred threshold cuts bases below the threshold from both ends"));
  form->addRow(tr("Method:"), modeCombo);

  limitSpin = new QDoubleSpinBox(this);
  limitSpin->setRange(0.001, 0.5);
  limitSpin->setDecimals(3);
  limitSpin->setSingleStep(0.01);
  limitSpin->setToolTip(tr("Bases with an error probability above this limit count against the kept stretch (0.05 ≈ Phred 13)"));
  form->addRow(tr("Error limit:"), limitSpin);

  phredSpin = new QSpinBox(this);
  phredSpin->setRange(1, 60);
  form->addRow(tr("Minimum Phred:"), phredSpin);

  minLengthSpin = new QSpinBox(this);
  minLengthSpin->setRange(0, 100000);
  minLengthSpin->setSuffix(tr(" bases"));
  minLengthSpin->setSpecialValueText(tr("no limit"));
  minLengthSpin->setToolTip(tr("Reads that would become shorter are not trimmed; they are listed in the status bar"));
  form->addRow(tr("Keep reads whole if shorter than:"), minLengthSpin);
  layout->addLayout(form);

  onLoadBox = new QCheckBox(tr("Trim reads when loading"), this);
  onLoadBox->setToolTip(tr("New reads are trimmed with these settings before they are aligned (one Undo step with the loading)"));
  layout->addWidget(onLoadBox);

  auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
  connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
  connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
  layout->addWidget(buttons);

  modeCombo->setCurrentIndex(modeCombo->findData(static_cast<int>(s.mode)));
  limitSpin->setValue(s.errorLimit);
  phredSpin->setValue(s.minPhred);
  minLengthSpin->setValue(s.minLength);
  onLoadBox->setChecked(s.onLoad);
  connect(modeCombo, &QComboBox::currentIndexChanged, this, [this](int) { updateEnabled(); });
  updateEnabled();
}

void TrimSettingsDialog::updateEnabled() {
  const bool mott = modeCombo->currentData().toInt() == static_cast<int>(Trimming::Settings::Mott);
  limitSpin->setEnabled(mott);
  phredSpin->setEnabled(!mott);
}

Trimming::Settings TrimSettingsDialog::settings() const {
  Trimming::Settings s;
  s.mode = static_cast<Trimming::Settings::Mode>(modeCombo->currentData().toInt());
  s.errorLimit = limitSpin->value();
  s.minPhred = phredSpin->value();
  s.minLength = minLengthSpin->value();
  s.onLoad = onLoadBox->isChecked();
  return s;
}

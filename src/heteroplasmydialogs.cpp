#include "heteroplasmydialogs.h"
#include "contigwidget.h"
#include <QCheckBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSaveFile>
#include <QSet>
#include <QSpinBox>
#include <QStandardPaths>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {

constexpr int kMaxRegion = 1000000000;

QString statusText(const PhReportRow &r, const PhParams &p) {
  switch (r.kind) {
  case PhReportRow::Call: return PhReportDialog::tr("Double peak");
  case PhReportRow::NoCalls: return PhReportDialog::tr("No double peaks");
  case PhReportRow::LowQuality:
    return PhReportDialog::tr("Skipped: mean quality %1 < %2").arg(r.meanQuality, 0, 'f', 1).arg(p.minMeanQuality, 0, 'f', 1);
  case PhReportRow::NoTrace: return PhReportDialog::tr("Skipped: no chromatogram");
  case PhReportRow::OutsideRegion: return PhReportDialog::tr("Skipped: the read does not cover the region");
  case PhReportRow::NotAligned: return PhReportDialog::tr("Skipped: not aligned yet");
  case PhReportRow::NotInContig: return PhReportDialog::tr("Skipped: not in the contig");
  }
  return QString();
}

QTableWidgetItem *textItem(const QString &text) {
  auto *it = new QTableWidgetItem(text);
  it->setFlags(it->flags() & ~Qt::ItemIsEditable);
  return it;
}

// Числа сортируются как числа; пустая ячейка — для строк без значения.
QTableWidgetItem *numberItem(double value, int decimals = 0, bool show = true) {
  auto *it = new QTableWidgetItem;
  if (show) {
    if (decimals == 0) it->setData(Qt::DisplayRole, static_cast<qlonglong>(value));
    else it->setData(Qt::DisplayRole, QString::number(value, 'f', decimals).toDouble());
  }
  it->setFlags(it->flags() & ~Qt::ItemIsEditable);
  return it;
}

} // namespace

// ---------------------------------------------------------------------------
// Параметры

PhSettingsDialog::PhSettingsDialog(bool enabled, const PhParams &params, int regionStart, int regionEnd, QWidget *parent)
    : QDialog(parent) {
  setWindowTitle(tr("Point Heteroplasmy Settings"));
  auto *layout = new QVBoxLayout(this);

  enableBox = new QCheckBox(tr("Find and highlight double peaks (point heteroplasmy)"), this);
  enableBox->setChecked(enabled);
  layout->addWidget(enableBox);

  auto *form = new QFormLayout;
  mrSpin = new QDoubleSpinBox(this);
  mrSpin->setRange(1.0, 100.0);
  mrSpin->setDecimals(1);
  mrSpin->setSuffix(" %");
  mrSpin->setToolTip(tr("MR: a base is reported when its secondary peak is at least this percentage of the main peak."));
  form->addRow(tr("Main ratio (MR):"), mrSpin);

  srSpin = new QDoubleSpinBox(this);
  srSpin->setRange(0.01, 100.0);
  srSpin->setDecimals(2);
  srSpin->setSingleStep(0.05);
  srSpin->setToolTip(tr("SR: secondary peaks of the three neighbouring bases on each side must not exceed SR × the "
                     "secondary peak, so that a real double peak stands out of the background noise. 100 turns this filter off."));
  form->addRow(tr("Secondary ratio (SR):"), srSpin);

  aqSpin = new QDoubleSpinBox(this);
  aqSpin->setRange(0.0, 99.0);
  aqSpin->setDecimals(1);
  aqSpin->setToolTip(tr("AQ: reads whose mean Phred quality in the analysed region is lower are skipped "
                     "(reads without quality values are always analysed). 0 turns this filter off."));
  form->addRow(tr("Minimum mean quality (AQ):"), aqSpin);

  startSpin = new QSpinBox(this);
  startSpin->setRange(0, kMaxRegion);
  startSpin->setSpecialValueText(tr("start of each read"));
  startSpin->setToolTip(tr("First reference position to analyse (1-based, gaps not counted); 0 — no limit."));
  form->addRow(tr("Region from:"), startSpin);

  endSpin = new QSpinBox(this);
  endSpin->setRange(0, kMaxRegion);
  endSpin->setSpecialValueText(tr("end of each read"));
  endSpin->setToolTip(tr("Last reference position to analyse (1-based, gaps not counted); 0 — no limit."));
  form->addRow(tr("Region to:"), endSpin);
  layout->addLayout(form);

  auto *note = new QLabel(tr("Method: PHFinder (Suárez Menéndez et al., PeerJ 2023, %1). "
                             "Defaults MR 20 %, SR 0.4, AQ 40. The region is kept for this session only.")
                              .arg(QStringLiteral("<a href=\"https://doi.org/10.7717/peerj.16028\">doi:10.7717/peerj.16028</a>")),
                          this);
  note->setWordWrap(true);
  note->setOpenExternalLinks(true);
  layout->addWidget(note);

  auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::RestoreDefaults, this);
  connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
  connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
  connect(buttons->button(QDialogButtonBox::RestoreDefaults), &QPushButton::clicked, this, [this]() {
    setValues(PhParams(), 0, 0);
  });
  layout->addWidget(buttons);

  setValues(params, regionStart, regionEnd);
}

void PhSettingsDialog::setValues(const PhParams &p, int start, int end) {
  mrSpin->setValue(p.mainRatioPct);
  srSpin->setValue(p.secondaryRatio);
  aqSpin->setValue(p.minMeanQuality);
  startSpin->setValue(start);
  endSpin->setValue(end);
}

bool PhSettingsDialog::isDetectionEnabled() const { return enableBox->isChecked(); }

PhParams PhSettingsDialog::params() const {
  PhParams p;
  p.mainRatioPct = mrSpin->value();
  p.secondaryRatio = srSpin->value();
  p.minMeanQuality = aqSpin->value();
  return p;
}

int PhSettingsDialog::regionStart() const { return startSpin->value(); }
int PhSettingsDialog::regionEnd() const { return endSpin->value(); }

// ---------------------------------------------------------------------------
// Отчёт

PhReportDialog::PhReportDialog(ContigWidget *c, QWidget *parent) : QDialog(parent), contig(c) {
  setWindowTitle(tr("Point Heteroplasmy Report"));
  resize(1000, 420);
  auto *layout = new QVBoxLayout(this);

  summary = new QLabel(this);
  summary->setWordWrap(true);
  layout->addWidget(summary);

  table = new QTableWidget(this);
  table->setColumnCount(13);
  table->setHorizontalHeaderLabels({tr("Track"), tr("Strand"), tr("Ref pos"), tr("Column"), tr("Read base"), tr("Called"), tr("Main"), tr("Secondary"),
                                    tr("Ratio %"), tr("Main height"), tr("Secondary height"), tr("Mean Q"), tr("Status")});
  table->setSelectionBehavior(QAbstractItemView::SelectRows);
  table->setSelectionMode(QAbstractItemView::SingleSelection);
  table->verticalHeader()->setVisible(false);
  table->horizontalHeader()->setStretchLastSection(true);
  table->setToolTip(tr("Double-click a double peak to show it in the alignment"));
  layout->addWidget(table);
  connect(table, &QTableWidget::cellDoubleClicked, this, [this](int row, int) {
    const QTableWidgetItem *first = table->item(row, 0);
    if (!first) return;
    const int idx = first->data(Qt::UserRole).toInt();
    if (idx < 0 || idx >= static_cast<int>(rows.size())) return;
    const PhReportRow &r = rows[static_cast<size_t>(idx)];
    if (r.kind == PhReportRow::Call) contig->showColumnInTrack(r.column - 1, r.trackUid);
  });

  auto *buttons = new QHBoxLayout;
  auto *exportBtn = new QPushButton(tr("💾 Export TSV..."), this);
  auto *closeBtn = new QPushButton(tr("Close"), this);
  buttons->addWidget(exportBtn);
  buttons->addStretch(1);
  buttons->addWidget(closeBtn);
  layout->addLayout(buttons);
  connect(exportBtn, &QPushButton::clicked, this, [this]() { exportTsv(); });
  connect(closeBtn, &QPushButton::clicked, this, &QDialog::close);

  // Таблица следует за результатами: правки, перевыравнивание, смена параметров.
  connect(contig, &ContigWidget::heteroplasmyChanged, this, [this]() { refresh(); });
  refresh();
}

void PhReportDialog::refresh() {
  rows = contig->heteroplasmyReport();
  const PhParams &p = contig->heteroplasmyParams();

  table->setSortingEnabled(false);
  table->clearContents();
  table->setRowCount(static_cast<int>(rows.size()));
  int calls = 0;
  QSet<quint64> readsWithCalls, analysedReads;
  for (size_t i = 0; i < rows.size(); ++i) {
    const PhReportRow &r = rows[i];
    const int row = static_cast<int>(i);
    const bool call = r.kind == PhReportRow::Call;
    const bool skipped = !call && r.kind != PhReportRow::NoCalls;
    if (call) { ++calls; readsWithCalls.insert(r.trackUid); }
    if (!skipped) analysedReads.insert(r.trackUid);
    auto *name = textItem(r.track);
    name->setData(Qt::UserRole, row);
    table->setItem(row, 0, name);
    table->setItem(row, 1, textItem(r.reverse ? "−" : "+"));
    table->setItem(row, 2, numberItem(r.refPos, 0, call && r.refPos > 0));
    table->setItem(row, 3, numberItem(r.column, 0, call));
    table->setItem(row, 4, numberItem(r.readBase, 0, call));
    table->setItem(row, 5, textItem(call ? QString(r.called) : QString()));
    table->setItem(row, 6, textItem(call ? QString(QChar(r.call.primary)) : QString()));
    table->setItem(row, 7, textItem(call ? QString(QChar(r.call.secondary)) : QString()));
    table->setItem(row, 8, numberItem(r.call.ratioPct, 1, call));
    table->setItem(row, 9, numberItem(r.call.primaryHeight, 0, call));
    table->setItem(row, 10, numberItem(r.call.secondaryHeight, 0, call));
    table->setItem(row, 11, numberItem(r.meanQuality, 1, r.meanQuality >= 0));
    table->setItem(row, 12, textItem(statusText(r, p)));
    if (skipped) for (int c = 0; c < table->columnCount(); ++c) if (auto *it = table->item(row, c)) it->setForeground(Qt::gray);
  }
  table->setSortingEnabled(true);
  table->resizeColumnsToContents();

  QString text = tr("%n double peak(s)", nullptr, calls) +
                 tr(" in %1 of %n analysed read(s)", nullptr, static_cast<int>(analysedReads.size())).arg(readsWithCalls.size()) +
                 tr(". MR %1 %, SR %2, AQ %3").arg(p.mainRatioPct, 0, 'f', 1).arg(p.secondaryRatio, 0, 'f', 2).arg(p.minMeanQuality, 0, 'f', 1);
  const int from = contig->heteroplasmyRegionStart(), to = contig->heteroplasmyRegionEnd();
  if (from > 0 && to > 0) text += tr(", region %1–%2").arg(from).arg(to);
  else if (from > 0) text += tr(", region from %1").arg(from);
  else if (to > 0) text += tr(", region up to %1").arg(to);
  text += ".";
  if (!contig->isHeteroplasmyEnabled()) text += tr(" Highlighting in the alignment is off (🔵 Heteroplasmy).");
  summary->setText(text);
}

void PhReportDialog::exportTsv() {
  const QString dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
  const QString path = QFileDialog::getSaveFileName(this, tr("Export Heteroplasmy Report"), QDir(dir).filePath("heteroplasmy.tsv"),
                                                    tr("Tab-separated values (*.tsv);;All files (*)"));
  if (path.isEmpty()) return;
  QSaveFile file(path);
  const QByteArray data = phReportTsv(rows).toUtf8();
  if (!file.open(QIODevice::WriteOnly) || file.write(data) != data.size() || !file.commit()) {
    QMessageBox::warning(this, tr("Export Heteroplasmy Report"), tr("Could not write %1: %2").arg(path, file.errorString()));
  }
}

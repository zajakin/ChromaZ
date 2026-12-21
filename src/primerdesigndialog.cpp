#include "primerdesigndialog.h"
#include "ab1parser.h"
#include "contigwidget.h"
#include <QApplication>
#include <QClipboard>
#include <QCloseEvent>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTableWidget>
#include <QThread>
#include <QVBoxLayout>
#include <algorithm>
#include <atomic>
#include <map>
#include <set>

// Задание для рабочего потока: что запускается и что вернул Primer3.
struct PrimerDesignDialog::Job {
  Primer3::Tool tool;
  std::vector<Primer3::Tags> records;
  std::atomic<bool> cancel{false};
  std::vector<Primer3::Record> out;
  QString error;
  bool ok = false;
  Mode mode = Pcr;
  int source = -1;
  QString templ, base;
  std::vector<QString> checkKeys;   // режим проверки: CheckItem::key() для каждой записи
};

namespace {

QString f1(double v) { return QString::number(v, 'f', 1); }

QString range1(const Primer3::Oligo &o) {   // «10–29» с 1
  return o.start < 0 ? QStringLiteral("—") : QString("%1–%2").arg(o.start + 1).arg(o.start + o.length);
}

const char *kTmTip = QT_TRANSLATE_NOOP(
    "PrimerDesignDialog",
    "Calculated by Primer3 (SantaLucia 1998, like ChromaZ) with the salt and primer concentrations of «Tm Conditions»; "
    "Primer3 also counts 0.6 mM dNTPs, which bind Mg²⁺, so its Tm is usually 1–2 °C lower than ChromaZ's Tm of the same primer.");
const char *kThTip = QT_TRANSLATE_NOOP(
    "PrimerDesignDialog",
    "Melting temperature of the predicted structure (Primer3 *_TH values): the lower, the better; "
    "well below the annealing temperature is safe.");

} // namespace

PrimerDesignDialog::PrimerDesignDialog(ContigWidget *c, Hooks h, QWidget *parent)
    : QDialog(parent), contig(c), hooks(std::move(h)) {
  setWindowTitle(tr("Design Primers (Primer3)"));
  setObjectName("PrimerDesignDialog");
  auto *lay = new QVBoxLayout(this);

  auto *form = new QFormLayout;
  templateCombo = new QComboBox(this);
  templateCombo->setObjectName("PrimerTemplate");
  templateCombo->setToolTip(tr("The consensus (bases below Q20 are avoided) or the loaded reference, without gaps"));
  form->addRow(tr("Template:"), templateCombo);
  modeCombo = new QComboBox(this);
  modeCombo->setObjectName("PrimerTask");
  modeCombo->addItem(tr("PCR primers around the target"), Pcr);
  modeCombo->addItem(tr("Sequencing primers to cover the target"), Sequencing);
  modeCombo->addItem(tr("Check library primers"), Check);
  form->addRow(tr("Task:"), modeCombo);
  auto *targetRow = new QHBoxLayout;
  targetEdit = new QLineEdit(this);
  targetEdit->setObjectName("PrimerTarget");
  targetEdit->setPlaceholderText(tr("e.g. 120-480; several for sequencing: 1-120, 860-1230"));
  targetEdit->setToolTip(tr("Positions in the template without gaps, from 1"));
  selectionBtn = new QPushButton(tr("Use Selection"), this);
  selectionBtn->setToolTip(tr("Take the target from the selection in the alignment"));
  targetRow->addWidget(targetEdit, 1);
  targetRow->addWidget(selectionBtn);
  form->addRow(tr("Target:"), targetRow);
  lay->addLayout(form);

  options = new QStackedWidget(this);
  auto *pcrBox = new QWidget(options);
  auto *pcrForm = new QFormLayout(pcrBox);
  pcrForm->setContentsMargins(0, 0, 0, 0);
  auto productSpin = [pcrBox](const QString &tip) {
    auto *s = new QSpinBox(pcrBox);
    s->setRange(0, 100000);
    s->setSpecialValueText(tr("auto"));
    s->setSuffix(" bp");
    s->setToolTip(tip);
    return s;
  };
  productMin = productSpin(tr("auto: the target length + 40"));
  productMax = productSpin(tr("auto: the target length + 400"));
  auto *prodRow = new QHBoxLayout;
  prodRow->addWidget(productMin);
  prodRow->addWidget(new QLabel(tr("to"), pcrBox));
  prodRow->addWidget(productMax);
  prodRow->addStretch();
  pcrForm->addRow(tr("Product size:"), prodRow);
  pairCount = new QSpinBox(pcrBox);
  pairCount->setRange(1, 20);
  pairCount->setValue(5);
  pcrForm->addRow(tr("Pairs to return:"), pairCount);
  options->addWidget(pcrBox);

  auto *seqBox = new QWidget(options);
  auto *seqForm = new QFormLayout(seqBox);
  seqForm->setContentsMargins(0, 0, 0, 0);
  readLength = new QSpinBox(seqBox);
  readLength->setRange(100, 2000);
  readLength->setValue(500);
  readLength->setSuffix(" bp");
  readLength->setToolTip(tr("Distance between primers on the same strand (PRIMER_SEQUENCING_SPACING); the first 50 bases "
                         "after a primer are not counted"));
  seqForm->addRow(tr("Usable read length:"), readLength);
  options->addWidget(seqBox);

  auto *chkBox = new QWidget(options);
  auto *chkLay = new QVBoxLayout(chkBox);
  chkLay->setContentsMargins(0, 0, 0, 0);
  auto *chkRow = new QHBoxLayout;
  checkInfo = new QLabel(chkBox);
  checkInfo->setWordWrap(true);
  chkRow->addWidget(checkInfo, 1);
  tickAllBtn = new QPushButton(tr("Tick All"), chkBox);
  tickNoneBtn = new QPushButton(tr("Untick All"), chkBox);
  chkRow->addWidget(tickAllBtn);
  chkRow->addWidget(tickNoneBtn);
  chkLay->addLayout(chkRow);
  options->addWidget(chkBox);
  lay->addWidget(options);

  sharedBox = new QWidget(this);
  auto *sharedForm = new QFormLayout(sharedBox);
  sharedForm->setContentsMargins(0, 0, 0, 0);
  auto intSpin = [this](int value) {
    auto *s = new QSpinBox(sharedBox);
    s->setRange(1, Primer3::kMaxPrimerLength);
    s->setValue(value);
    return s;
  };
  sizeMin = intSpin(18);
  sizeOpt = intSpin(20);
  sizeMax = intSpin(25);
  auto *sizeRow = new QHBoxLayout;
  for (auto [label, spin] : {std::pair<const char *, QSpinBox *>{QT_TR_NOOP("min"), sizeMin}, {QT_TR_NOOP("opt"), sizeOpt},
                             {QT_TR_NOOP("max"), sizeMax}}) {
    sizeRow->addWidget(new QLabel(tr(label), sharedBox));
    sizeRow->addWidget(spin);
  }
  sizeRow->addStretch();
  sharedForm->addRow(tr("Primer length (nt):"), sizeRow);
  auto tmSpin = [this](double value) {
    auto *s = new QDoubleSpinBox(sharedBox);
    s->setRange(30.0, 90.0);
    s->setDecimals(1);
    s->setSuffix(" °C");
    s->setValue(value);
    return s;
  };
  tmMin = tmSpin(57.0);
  tmOpt = tmSpin(60.0);
  tmMax = tmSpin(63.0);
  auto *tmRow = new QHBoxLayout;
  for (auto [label, spin] : {std::pair<const char *, QDoubleSpinBox *>{QT_TR_NOOP("min"), tmMin}, {QT_TR_NOOP("opt"), tmOpt},
                             {QT_TR_NOOP("max"), tmMax}}) {
    tmRow->addWidget(new QLabel(tr(label), sharedBox));
    tmRow->addWidget(spin);
  }
  tmRow->addStretch();
  sharedForm->addRow(tr("Primer Tm:"), tmRow);
  lay->addWidget(sharedBox);

  auto *condRow = new QHBoxLayout;
  condLabel = new QLabel(this);
  condLabel->setWordWrap(true);
  auto *tmBtn = new QPushButton(tr("🌡 Tm Conditions..."), this);
  condRow->addWidget(condLabel, 1);
  condRow->addWidget(tmBtn);
  lay->addLayout(condRow);

  auto *runRow = new QHBoxLayout;
  runBtn = new QPushButton(this);
  runBtn->setObjectName("PrimerRun");
  runBtn->setDefault(true);
  cancelBtn = new QPushButton(tr("Cancel"), this);
  cancelBtn->setEnabled(false);
  status = new QLabel(this);
  status->setObjectName("PrimerStatus");
  status->setWordWrap(true);
  status->setTextInteractionFlags(Qt::TextSelectableByMouse);
  runRow->addWidget(runBtn);
  runRow->addWidget(cancelBtn);
  runRow->addWidget(status, 1);
  lay->addLayout(runRow);

  table = new QTableWidget(this);
  table->setObjectName("PrimerResults");
  table->setSelectionBehavior(QAbstractItemView::SelectRows);
  table->setEditTriggers(QAbstractItemView::NoEditTriggers);
  table->verticalHeader()->setVisible(false);
  table->setMinimumHeight(160);
  table->setToolTip(tr("Select rows to see the primers as dashed arrows in the «Primer sites» row"));
  lay->addWidget(table, 1);

  auto *bottom = new QHBoxLayout;
  addBtn = new QPushButton(tr("🎯 Add to Library"), this);
  addBtn->setToolTip(tr("Add the selected primers (all, when no row is selected) to the primer library as «<name>_F1», «<name>_R1», …"));
  copyBtn = new QPushButton(tr("📋 Copy Table"), this);
  auto *closeBtn = new QPushButton(tr("Close"), this);
  bottom->addWidget(addBtn);
  bottom->addWidget(copyBtn);
  bottom->addStretch();
  bottom->addWidget(closeBtn);
  lay->addLayout(bottom);

  connect(modeCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) { onModeChanged(); });
  connect(templateCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) {
    if (mode() == Check && !isRunning()) { rebuildCheckList(); showResults(); }
  });
  auto tickAll = [this](bool on) {
    for (CheckItem &it : checkItems) it.ticked = on;
    showResults();
    updateModeUi();
  };
  connect(tickAllBtn, &QPushButton::clicked, this, [tickAll]() { tickAll(true); });
  connect(tickNoneBtn, &QPushButton::clicked, this, [tickAll]() { tickAll(false); });
  connect(table, &QTableWidget::itemChanged, this, [this](QTableWidgetItem *item) {
    if (resultMode != Check || item->column() != 0) return;
    const int row = item->row();
    if (row < 0 || row >= static_cast<int>(rowRefs.size())) return;
    const int ci = rowRefs[static_cast<size_t>(row)].check;
    if (ci < 0 || ci >= static_cast<int>(checkItems.size())) return;
    checkItems[static_cast<size_t>(ci)].ticked = item->checkState() == Qt::Checked;
    updateModeUi();
  });
  connect(selectionBtn, &QPushButton::clicked, this, [this]() {
    if (!useSelection()) setStatus(tr("Select a region in the alignment first."), true);
  });
  connect(tmBtn, &QPushButton::clicked, this, [this]() {
    if (hooks.showTmConditions) hooks.showTmConditions();
    updateConditions();
  });
  connect(runBtn, &QPushButton::clicked, this, &PrimerDesignDialog::startDesign);
  connect(cancelBtn, &QPushButton::clicked, this, [this]() {
    if (job) job->cancel = true;
    status->setText(tr("Cancelling…"));
  });
  connect(table, &QTableWidget::itemSelectionChanged, this, &PrimerDesignDialog::updatePreview);
  connect(addBtn, &QPushButton::clicked, this, &PrimerDesignDialog::addSelectedToLibrary);
  connect(copyBtn, &QPushButton::clicked, this, &PrimerDesignDialog::copyTable);
  connect(closeBtn, &QPushButton::clicked, this, &QDialog::close);
  connect(contig, &ContigWidget::consensusUpdated, this, &PrimerDesignDialog::onTemplateChanged);
  connect(contig, &ContigWidget::userReferenceChanged, this, &PrimerDesignDialog::onTemplateChanged);
  connect(contig, &ContigWidget::primersChanged, this, [this]() {
    updateConditions();
    if (mode() == Check && !isRunning()) { rebuildCheckList(); showResults(); }
    updateModeUi();
  });

  resize(860, 600);
  refreshTemplates();
  updateModeUi();
  updateConditions();
  clearResults(QString());
  if (mode() == Check) { rebuildCheckList(); showResults(); }
}

PrimerDesignDialog::~PrimerDesignDialog() {
  if (worker) {
    if (job) job->cancel = true;
    worker->wait();
    delete worker;
    worker = nullptr;
  }
}

void PrimerDesignDialog::setMode(Mode m) {
  const int i = modeCombo->findData(m);
  if (i >= 0) modeCombo->setCurrentIndex(i);
  updateModeUi();
}

PrimerDesignDialog::Mode PrimerDesignDialog::mode() const { return static_cast<Mode>(modeCombo->currentData().toInt()); }

int PrimerDesignDialog::templateSource() const {
  return templateCombo->count() > 0 ? templateCombo->currentData().toInt() : -1;
}

int PrimerDesignDialog::resultRows() const { return table->rowCount(); }

void PrimerDesignDialog::refreshTemplates() {
  const int cur = templateCombo->count() > 0 ? templateCombo->currentData().toInt() : 1;
  {
    QSignalBlocker block(templateCombo);
    templateCombo->clear();
    const QString cons = contig->templateSequence(1), ref = contig->templateSequence(0);
    if (!cons.isEmpty()) templateCombo->addItem(tr("Consensus (%1 bp)").arg(QLocale().toString(cons.size())), 1);
    if (!ref.isEmpty()) templateCombo->addItem(tr("Reference (%1 bp)").arg(QLocale().toString(ref.size())), 0);
    const int idx = templateCombo->findData(cur);
    templateCombo->setCurrentIndex(idx >= 0 ? idx : 0);
  }
  runBtn->setEnabled(!isRunning() && (templateCombo->count() > 0 || mode() == Check));
}

void PrimerDesignDialog::updateModeUi() {
  const Mode m = mode();
  options->setCurrentIndex(static_cast<int>(m));
  sharedBox->setVisible(m != Check);
  targetEdit->setEnabled(m != Check);
  selectionBtn->setEnabled(m != Check);
  runBtn->setText(m == Check ? tr("🔍 Check") : tr("🛠 Design"));
  runBtn->setEnabled(!isRunning() && (templateCombo->count() > 0 || m == Check));
  if (m == Check) {
    int ticked = 0;
    for (const CheckItem &it : checkItems) if (it.ticked) ++ticked;
    checkInfo->setText(tr("Tick the library primers to check with Primer3 (Tm, GC, self-dimers, hairpin, 3' end stability); "
                          "%n ticked. Binding sites on the template are shown at once; select rows to see them in the alignment.",
                          nullptr, ticked));
    runBtn->setText(tr("🔍 Check Ticked"));
    runBtn->setEnabled(!isRunning() && ticked > 0);
  }
}

void PrimerDesignDialog::setStatus(const QString &text, bool error) {
  status->setStyleSheet(error ? QStringLiteral("color: #c62828;") : QString());
  status->setText(text);
}

void PrimerDesignDialog::onModeChanged() {
  updateModeUi();
  if (isRunning()) return;
  if (mode() == Check) {
    rebuildCheckList();
    showResults();
  } else if (resultMode != mode()) {
    clearResults(mode() == Pcr ? tr("Enter the target and press «Design» for PCR primer pairs.")
                               : tr("Enter the target(s) and press «Design» for sequencing primers."));
  }
}

void PrimerDesignDialog::rebuildCheckList() {
  if (!contig) return;
  std::map<QString, CheckItem> old;
  for (const CheckItem &it : checkItems) old[it.key()] = it;
  const bool first = checkItems.empty();
  const int src = templateSource();
  resultSource = src;
  resultTemplate = src >= 0 ? contig->templateSequence(src) : QString();
  resultMode = Check;
  checkItems.clear();
  const std::vector<Primer> &lib = contig->primers();
  for (size_t i = 0; i < lib.size(); ++i) {
    CheckItem it;
    it.name = lib[i].name;
    it.seq = lib[i].seq;
    const auto o = old.find(it.key());
    if (o != old.end()) it = o->second;
    else it.ticked = first;
    it.library = static_cast<int>(i);
    it.problem = Primer3::checkProblem(it.seq);
    it.sites = resultTemplate.isEmpty() ? std::vector<PrimerSite>() : Primers::findSites(resultTemplate, it.seq);
    checkItems.push_back(it);
  }
}

void PrimerDesignDialog::setCheckedPrimers(const std::vector<int> &libraryIndexes) {
  if (isRunning()) return;
  if (mode() != Check) setMode(Check);
  rebuildCheckList();
  const std::set<int> want(libraryIndexes.begin(), libraryIndexes.end());
  for (CheckItem &it : checkItems) it.ticked = want.empty() || want.count(it.library) > 0;
  showResults();
  updateModeUi();
}

void PrimerDesignDialog::updateConditions() {
  const TmConditions &tc = contig->tmConditions();
  condLabel->setText(tr("Na⁺ %1 mM, Mg²⁺ %2 mM, primer %3 nM — from «Tm Conditions»; Tm and secondary structures "
                             "are calculated by Primer3.").arg(tc.naMM).arg(tc.mgMM).arg(tc.primerNM));
  condLabel->setToolTip(tr(kTmTip));
}

bool PrimerDesignDialog::useSelection() {
  int c0 = 0, c1 = 0;
  const int src = templateSource();
  if (src < 0 || !contig->selectedColumns(c0, c1)) return false;
  const auto [from, to] = contig->templateRange(src, c0, c1);
  if (to <= from) return false;
  setTargets({{from, to - from}});
  return true;
}

void PrimerDesignDialog::setTargets(const std::vector<std::pair<int, int>> &list) {
  QStringList parts;
  for (const auto &[s, len] : list) parts << QString("%1-%2").arg(s + 1).arg(s + len);
  targetEdit->setText(parts.join(QStringLiteral(", ")));
}

std::vector<std::pair<int, int>> PrimerDesignDialog::targets(QString *error) const {
  std::vector<std::pair<int, int>> out;
  if (error) error->clear();
  const int src = templateSource();
  const int L = src >= 0 ? static_cast<int>(contig->templateSequence(src).size()) : 0;
  QString text = targetEdit->text();
  static const QRegularExpression dash(QStringLiteral("\\s*(?:-|–|\\.\\.)\\s*"));
  static const QRegularExpression sep(QStringLiteral("[,;\\s]+"));
  static const QRegularExpression item(QStringLiteral("^(\\d+)(?:-(\\d+))?$"));
  text.replace(dash, QStringLiteral("-"));
  for (const QString &tok : text.split(sep, Qt::SkipEmptyParts)) {
    const QRegularExpressionMatch m = item.match(tok);
    if (!m.hasMatch()) {
      if (error) *error = tr("Cannot read the target «%1»: use ranges like 120-480.").arg(tok);
      return {};
    }
    int a = m.captured(1).toInt(), b = m.captured(2).isEmpty() ? a : m.captured(2).toInt();
    if (a > b) std::swap(a, b);
    if (a < 1 || b > L) {
      if (error) *error = tr("The target %1-%2 is outside the template (1-%3).").arg(a).arg(b).arg(L);
      return {};
    }
    out.emplace_back(a - 1, b - a + 1);
  }
  return out;
}

QString PrimerDesignDialog::baseName() const {
  QString n = hooks.projectName ? hooks.projectName() : QString();
  if (n.trimmed().isEmpty()) n = templateSource() == 0 ? QStringLiteral("Reference") : QStringLiteral("Consensus");
  static const QRegularExpression spaces(QStringLiteral("\\s+"));
  return n.trimmed().replace(spaces, QStringLiteral("_"));
}

void PrimerDesignDialog::startDesign() {
  if (isRunning()) return;
  const Mode m = mode();
  const int src = templateSource();
  auto j = std::make_shared<Job>();
  j->mode = m;
  j->source = src;
  j->templ = src >= 0 ? contig->templateSequence(src) : QString();
  j->base = baseName();
  const TmConditions &tc = contig->tmConditions();
  const Primer3::Conditions cond{tc.naMM, tc.mgMM, tc.primerNM};
  if (m == Check) {
    rebuildCheckList();
    int ticked = 0;
    for (CheckItem &it : checkItems) {
      if (!it.ticked) continue;
      ++ticked;
      it.done = false;
      it.error.clear();
      it.oligo = Primer3::Oligo();
      if (!it.problem.isEmpty()) {   // Primer3 такой праймер не примет: причина — в «Notes»
        it.done = true;
        it.error = it.problem;
        continue;
      }
      j->checkKeys.push_back(it.key());
      j->records.push_back(Primer3::checkTags(it.name, it.seq, cond));
    }
    if (ticked == 0) {
      showResults();
      setStatus(tr("Tick the primers to check in the first column."), true);
      return;
    }
  } else {
    if (src < 0) { clearResults(QString()); setStatus(tr("There is no template: align reads or load a reference first."), true); return; }
    QString why;
    const std::vector<std::pair<int, int>> tg = targets(&why);
    if (!why.isEmpty() || tg.empty()) {
      clearResults(QString());
      setStatus(why.isEmpty() ? tr("Enter a target (for example 120-480) or use the selection.") : why, true);
      return;
    }
    if (m == Pcr && tg.size() != 1) {
      clearResults(QString());
      setStatus(tr("PCR primers are designed around one target: enter a single range."), true);
      return;
    }
    Primer3::Common c;
    c.name = j->base;
    c.templ = j->templ;
    c.quality = contig->templateQuality(src);
    c.sizeMin = sizeMin->value();
    c.sizeOpt = sizeOpt->value();
    c.sizeMax = sizeMax->value();
    c.tmMin = tmMin->value();
    c.tmOpt = tmOpt->value();
    c.tmMax = tmMax->value();
    c.cond = cond;
    if (m == Pcr)
      j->records.push_back(Primer3::pcrTags(c, tg[0].first, tg[0].second, productMin->value(), productMax->value(), pairCount->value()));
    else
      j->records.push_back(Primer3::sequencingTags(c, tg, readLength->value()));
  }
  if (!j->records.empty()) {
    j->tool = hooks.locate ? hooks.locate() : Primer3::locate();
    if (!j->tool.found()) {
      QMessageBox box(QMessageBox::Information, tr("Design Primers"), tr("Primer3 was not found."), QMessageBox::NoButton, this);
      box.setInformativeText(tr("Primer3 (GPL-2.0-or-later) is a separate program that ChromaZ runs but does not include. "
                             "Linux: sudo apt install primer3; macOS: brew install primer3; Windows: download it in "
                             "Alignment → External Tools, or choose its folder there."));
      QPushButton *open = box.addButton(tr("External Tools..."), QMessageBox::AcceptRole);
      box.addButton(QMessageBox::Close);
      box.exec();
      if (box.clickedButton() == open && hooks.showExternalTools) hooks.showExternalTools();
      return;
    }
  }
  job = j;
  runBtn->setEnabled(false);
  if (j->records.empty()) {   // все праймеры отклонены заранее — Primer3 не нужен
    j->ok = true;
    onFinished();
    return;
  }
  cancelBtn->setEnabled(true);
  setStatus(tr("Running Primer3…"));
  worker = QThread::create([j]() { j->ok = Primer3::run(j->tool, j->records, j->cancel, &j->out, &j->error); });
  connect(worker, &QThread::finished, this, &PrimerDesignDialog::onFinished);
  worker->start();
}

void PrimerDesignDialog::onFinished() {
  if (worker) {
    worker->wait();
    worker->deleteLater();
    worker = nullptr;
  }
  const std::shared_ptr<Job> j = job;
  job.reset();
  cancelBtn->setEnabled(false);
  runBtn->setEnabled(templateCombo->count() > 0 || mode() == Check);
  if (!j) return;
  if (j->cancel.load()) { setStatus(tr("Cancelled.")); emit designFinished(false); return; }
  if (!j->ok) {
    if (j->mode != Check) clearResults(QString());
    setStatus(j->error, true);
    emit designFinished(false);
    return;
  }
  records = std::move(j->out);
  if (j->mode == Check) {
    std::map<QString, size_t> byKey;
    for (size_t i = 0; i < checkItems.size(); ++i) byKey[checkItems[i].key()] = i;
    for (size_t k = 0; k < j->checkKeys.size(); ++k) {
      const auto it = byKey.find(j->checkKeys[k]);
      if (it == byKey.end()) continue;   // праймер убран из библиотеки, пока работал Primer3
      CheckItem &ci = checkItems[it->second];
      ci.done = true;
      const Primer3::Record *r = k < records.size() ? &records[k] : nullptr;
      if (!r) ci.error = tr("not checked (Primer3 stopped earlier)");
      else if (!r->error.isEmpty()) ci.error = tr("Primer3: %1").arg(r->error);
      else if (r->lefts.empty()) ci.error = tr("no result");
      else ci.oligo = r->lefts.front();
    }
  }
  resultMode = j->mode;
  resultSource = j->source;
  resultTemplate = j->templ;
  resultBase = j->base;
  showResults();
  emit designFinished(true);
}

void PrimerDesignDialog::clearResults(const QString &message) {
  if (!contig) return;
  records.clear();
  rowRefs.clear();
  {
    QSignalBlocker block(table);
    table->clear();
    table->setRowCount(0);
    table->setColumnCount(0);
  }
  resultSource = -1;
  resultTemplate.clear();
  contig->setPrimerPreview({});
  setStatus(message);
  addBtn->setEnabled(false);
  copyBtn->setEnabled(false);
}

void PrimerDesignDialog::onTemplateChanged() {
  refreshTemplates();
  if (mode() == Check) {
    if (!isRunning()) { rebuildCheckList(); showResults(); }
    return;
  }
  if (resultSource >= 0 && contig->templateSequence(resultSource) != resultTemplate)
    clearResults(tr("The template has changed: run the design again."));
}

void PrimerDesignDialog::showResults() {
  QSignalBlocker block(table);
  table->clear();
  rowRefs.clear();
  const Primer3::Record *rec = records.empty() ? nullptr : &records.front();
  QStringList headers;
  int tmCol = -1, thFrom = -1, thTo = -1;
  QList<int> seqCols;   // колонки с последовательностями (моноширинный шрифт)
  std::vector<QStringList> cells;
  std::vector<QString> tips;
  QStringList notes;
  if (resultMode == Pcr) {
    headers = {"#", tr("Left primer (5'→3')"), tr("Right primer (5'→3')"), tr("Tm L / R (°C)"), tr("GC L / R (%)"), tr("Product (bp)"),
               tr("Dimers L / R / pair (°C)"), tr("Hairpins L / R (°C)"), tr("Penalty")};
    tmCol = 3; thFrom = 6; thTo = 7;
    seqCols = {1, 2};
    if (rec) {
      for (size_t k = 0; k < rec->pairs.size(); ++k) {
        const Primer3::Pair &p = rec->pairs[k];
        cells.push_back({QString::number(k + 1), p.left.seq, p.right.seq, f1(p.left.tm) + " / " + f1(p.right.tm),
                         QString::number(p.left.gc, 'f', 0) + " / " + QString::number(p.right.gc, 'f', 0),
                         QString::number(p.productSize),
                         f1(std::max(p.left.selfAny, p.left.selfEnd)) + " / " + f1(std::max(p.right.selfAny, p.right.selfEnd)) +
                             " / " + f1(std::max(p.complAny, p.complEnd)),
                         f1(p.left.hairpin) + " / " + f1(p.right.hairpin), QString::number(p.penalty, 'f', 2)});
        tips.push_back(tr("Left %1 (+), right %2 (−); product %3 bp, product Tm %4 °C\n"
                               "Self-dimers L any %5 / 3' %6, R any %7 / 3' %8; pair any %9 / 3' %10 °C\n"
                               "3' end ΔG L %11, R %12 kcal/mol; penalties L %13, R %14")
                           .arg(range1(p.left), range1(p.right)).arg(p.productSize).arg(f1(p.productTm))
                           .arg(f1(p.left.selfAny), f1(p.left.selfEnd), f1(p.right.selfAny), f1(p.right.selfEnd),
                                f1(p.complAny), f1(p.complEnd))
                           .arg(QString::number(p.left.endStability, 'f', 2), QString::number(p.right.endStability, 'f', 2),
                                QString::number(p.left.penalty, 'f', 2), QString::number(p.right.penalty, 'f', 2)));
        RowRef r;
        r.pair = static_cast<int>(k);
        r.number = static_cast<int>(k) + 1;
        rowRefs.push_back(r);
      }
      notes << (rec->pairs.empty() ? tr("Primer3 found no primer pairs.")
                                   : tr("%n primer pair(s) (best first).", nullptr, static_cast<int>(rec->pairs.size())));
    }
  } else if (resultMode == Sequencing) {
    headers = {"#", tr("Primer (5'→3')"), tr("Strand"), tr("Position"), tr("Tm (°C)"), tr("GC (%)"), tr("Dimers any / 3' (°C)"),
               tr("Hairpin (°C)"), tr("Penalty")};
    tmCol = 4; thFrom = 6; thTo = 7;
    seqCols = {1};
    if (rec) {
      std::vector<RowRef> refs;
      for (size_t i = 0; i < rec->lefts.size(); ++i) { RowRef r; r.oligo = static_cast<int>(i); refs.push_back(r); }
      for (size_t i = 0; i < rec->rights.size(); ++i) { RowRef r; r.oligo = static_cast<int>(i); r.right = true; refs.push_back(r); }
      std::stable_sort(refs.begin(), refs.end(), [rec](const RowRef &a, const RowRef &b) {
        const Primer3::Oligo &oa = (a.right ? rec->rights : rec->lefts)[static_cast<size_t>(a.oligo)];
        const Primer3::Oligo &ob = (b.right ? rec->rights : rec->lefts)[static_cast<size_t>(b.oligo)];
        return oa.start < ob.start;
      });
      int nf = 0, nr = 0;
      for (RowRef r : refs) {
        r.number = r.right ? ++nr : ++nf;
        const Primer3::Oligo &o = (r.right ? rec->rights : rec->lefts)[static_cast<size_t>(r.oligo)];
        cells.push_back({QString("%1%2").arg(r.right ? "R" : "F").arg(r.number), o.seq, r.right ? "−" : "+", range1(o),
                         f1(o.tm), QString::number(o.gc, 'f', 0), f1(o.selfAny) + " / " + f1(o.selfEnd), f1(o.hairpin),
                         QString::number(o.penalty, 'f', 2)});
        tips.push_back(tr("Reads %1 from %2; 3' end ΔG %3 kcal/mol")
                           .arg(r.right ? tr("leftwards (reverse strand)") : tr("rightwards (forward strand)"),
                                QString::number(r.right ? o.start + 1 : o.start + o.length))
                           .arg(QString::number(o.endStability, 'f', 2)));
        rowRefs.push_back(r);
      }
      notes << (refs.empty() ? tr("Primer3 found no sequencing primers.")
                             : tr("%n sequencing primer(s) (forward reads rightwards, reverse leftwards).", nullptr,
                                  static_cast<int>(refs.size())));
    }
  } else {
    headers = {tr("Primer"), tr("Sequence (5'→3')"), tr("Sites (strand, position)"), tr("Tm (°C)"), tr("GC (%)"),
               tr("Dimers any / 3' (°C)"), tr("Hairpin (°C)"), tr("3' end ΔG (kcal/mol)"), tr("Notes")};
    tmCol = 3; thFrom = 5; thTo = 6;
    seqCols = {1};
    int checked = 0, failed = 0, ticked = 0;
    for (size_t i = 0; i < checkItems.size(); ++i) {
      const CheckItem &it = checkItems[i];
      if (it.ticked) ++ticked;
      const QString sites = resultTemplate.isEmpty() ? QStringLiteral("—") : Primers::sitesLabel(it.sites);
      QString tip;
      if (!resultTemplate.isEmpty()) {
        QStringList lines;
        for (const PrimerSite &site : it.sites)
          lines << tr("%1 (%2 strand), %n mismatch(es)", nullptr, static_cast<int>(site.mismatches.size()))
                       .arg(Primers::siteLabel(site), site.reverse ? tr("reverse") : tr("forward"));
        tip = lines.isEmpty() ? tr("No binding site on the template (up to 2 mismatches, the last 8 bases exact)")
                              : lines.join(QLatin1Char('\n'));
      }
      if (!it.done) {
        cells.push_back({it.name, it.seq, sites, "", "", "", "", "", it.problem.isEmpty() ? QString() : it.problem});
      } else if (!it.error.isEmpty()) {
        cells.push_back({it.name, it.seq, sites, "—", "—", "—", "—", "—", it.error});
        ++failed;
      } else {
        const Primer3::Oligo &o = it.oligo;
        cells.push_back({it.name, it.seq, sites, f1(o.tm), QString::number(o.gc, 'f', 0), f1(o.selfAny) + " / " + f1(o.selfEnd),
                         f1(o.hairpin), QString::number(o.endStability, 'f', 2), o.problems});
        ++checked;
      }
      tips.push_back(tip);
      RowRef ref;
      ref.check = static_cast<int>(i);
      rowRefs.push_back(ref);
    }
    if (checked + failed > 0)
      notes << tr("%n primer(s) checked", nullptr, checked) + (failed ? tr(", %n not checked (see Notes)", nullptr, failed) : QString()) +
                   QStringLiteral(".");
    else
      notes << tr("%n of %1 primer(s) ticked: press «Check Ticked».", nullptr, ticked).arg(checkItems.size());
    if (resultSource == 0) notes << tr("Sites: on the reference, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).");
    else if (resultSource == 1) notes << tr("Sites: on the consensus, + forward and − reverse strand, positions from 1 (up to 2 mismatches, the last 8 bases exact).");
    else notes << tr("No template: binding sites are not searched.");
  }
  if (rec && resultMode != Check) {
    if (!rec->error.isEmpty()) notes.prepend(tr("Primer3: %1").arg(rec->error));
    if (rowRefs.empty() && !rec->explain.isEmpty()) notes << rec->explain.join(QStringLiteral("; "));
  }
  for (const Primer3::Record &r : records)
    for (const QString &w : r.warnings) {
      const QString note = tr("Warning: %1").arg(w);
      if (!notes.contains(note)) notes << note;
    }

  table->setColumnCount(headers.size());
  table->setHorizontalHeaderLabels(headers);
  if (tmCol >= 0 && table->horizontalHeaderItem(tmCol)) table->horizontalHeaderItem(tmCol)->setToolTip(tr(kTmTip));
  for (int c = thFrom; c >= 0 && c <= thTo; ++c)
    if (table->horizontalHeaderItem(c)) table->horizontalHeaderItem(c)->setToolTip(tr(kThTip));
  table->setRowCount(static_cast<int>(cells.size()));
  for (size_t r = 0; r < cells.size(); ++r) {
    for (int c = 0; c < cells[r].size(); ++c) {
      auto *item = new QTableWidgetItem(cells[r][c]);
      if (!tips[r].isEmpty() && (resultMode != Check || c == 2)) item->setToolTip(tips[r]);
      if (resultMode == Check && c == 0) {
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(checkItems[r].ticked ? Qt::Checked : Qt::Unchecked);
        item->setToolTip(tr("Tick to check this primer with Primer3"));
      }
      if (seqCols.contains(c)) item->setFont(QFont(QStringLiteral("Monospace")));
      table->setItem(static_cast<int>(r), c, item);
    }
  }
  table->resizeColumnsToContents();
  setStatus(notes.join(QLatin1Char(' ')));
  addBtn->setEnabled(resultMode != Check && !rowRefs.empty());
  copyBtn->setEnabled(!rowRefs.empty());
  contig->setPrimerPreview({});
}

const Primer3::Oligo *PrimerDesignDialog::oligoForRow(int row) const {
  if (row < 0 || row >= static_cast<int>(rowRefs.size()) || records.empty() || resultMode != Sequencing) return nullptr;
  const RowRef &r = rowRefs[static_cast<size_t>(row)];
  const std::vector<Primer3::Oligo> &v = r.right ? records.front().rights : records.front().lefts;
  return r.oligo >= 0 && r.oligo < static_cast<int>(v.size()) ? &v[static_cast<size_t>(r.oligo)] : nullptr;
}

void PrimerDesignDialog::updatePreview() {
  std::vector<ContigWidget::PrimerPreview> prev;
  if (resultSource < 0 || !isVisible() || contig->templateSequence(resultSource) != resultTemplate) {
    contig->setPrimerPreview({});
    return;
  }
  std::set<int> rows;
  for (const QTableWidgetItem *it : table->selectedItems()) rows.insert(it->row());
  auto add = [&](const Primer3::Oligo &o, const QString &label) {
    if (o.start < 0 || o.length <= 0) return;
    const int a = contig->templateColumn(resultSource, o.start), b = contig->templateColumn(resultSource, o.start + o.length - 1);
    if (a < 0 || b < a) return;
    ContigWidget::PrimerPreview p;
    p.c0 = a;
    p.c1 = b;
    p.reverse = o.reverse;
    p.label = label;
    prev.push_back(p);
  };
  for (int row : rows) {
    if (row < 0 || row >= static_cast<int>(rowRefs.size())) continue;
    const RowRef &r = rowRefs[static_cast<size_t>(row)];
    if (resultMode == Pcr && !records.empty() && r.pair >= 0 && r.pair < static_cast<int>(records.front().pairs.size())) {
      const Primer3::Pair &p = records.front().pairs[static_cast<size_t>(r.pair)];
      add(p.left, QString("F%1").arg(r.number));
      add(p.right, QString("R%1").arg(r.number));
    } else if (resultMode == Sequencing) {
      if (const Primer3::Oligo *o = oligoForRow(row)) add(*o, QString("%1%2").arg(r.right ? "R" : "F").arg(r.number));
    } else if (resultMode == Check && r.check >= 0 && r.check < static_cast<int>(checkItems.size())) {
      const CheckItem &it = checkItems[static_cast<size_t>(r.check)];
      int shown = 0;
      for (const PrimerSite &s : it.sites) {
        if (++shown > 20) break;
        Primer3::Oligo o;
        o.start = s.start;
        o.length = s.end - s.start;
        o.reverse = s.reverse;
        add(o, it.name);
      }
    }
  }
  contig->setPrimerPreview(std::move(prev));
}

void PrimerDesignDialog::addSelectedToLibrary() {
  if (resultMode == Check || rowRefs.empty() || records.empty()) return;
  std::set<int> rows;
  for (const QTableWidgetItem *it : table->selectedItems()) rows.insert(it->row());
  if (rows.empty()) for (int r = 0; r < static_cast<int>(rowRefs.size()); ++r) rows.insert(r);
  std::set<QString> taken;
  for (const Primer &p : contig->primers()) taken.insert(p.name);
  auto unique = [&taken](const QString &name) {
    QString u = name;
    for (int k = 2; taken.count(u); ++k) u = QString("%1-%2").arg(name).arg(k);
    taken.insert(u);
    return u;
  };
  const QString where = resultSource == 0 ? tr("reference") : tr("consensus");
  std::vector<Primer> add;
  auto make = [&](const Primer3::Oligo &o, const QString &suffix, const QString &what) {
    Primer p;
    p.name = unique(resultBase + QLatin1Char('_') + suffix);
    p.seq = o.seq;
    p.note = tr("Primer3 %1, %2 %3 (%4), Tm %5 °C").arg(what, where, range1(o), QString(o.reverse ? "−" : "+"), f1(o.tm));
    add.push_back(p);
  };
  for (int row : rows) {
    const RowRef &r = rowRefs[static_cast<size_t>(row)];
    if (resultMode == Pcr && r.pair >= 0 && r.pair < static_cast<int>(records.front().pairs.size())) {
      const Primer3::Pair &p = records.front().pairs[static_cast<size_t>(r.pair)];
      const QString what = tr("PCR pair %1, product %2 bp").arg(r.number).arg(p.productSize);
      make(p.left, QString("F%1").arg(r.number), what);
      make(p.right, QString("R%1").arg(r.number), what);
    } else if (const Primer3::Oligo *o = oligoForRow(row)) {
      make(*o, QString("%1%2").arg(r.right ? "R" : "F").arg(r.number), tr("sequencing primer"));
    }
  }
  const int n = hooks.addToLibrary ? hooks.addToLibrary(add) : 0;
  status->setText(n > 0 ? tr("%n primer(s) added to the library (%1).", nullptr, n).arg(add.front().name + (n > 1 ? QStringLiteral(", …") : QString()))
                        : tr("These primers are already in the library."));
}

void PrimerDesignDialog::copyTable() {
  QStringList lines;
  QStringList head;
  for (int c = 0; c < table->columnCount(); ++c) head << (table->horizontalHeaderItem(c) ? table->horizontalHeaderItem(c)->text() : QString());
  lines << head.join(QLatin1Char('\t'));
  for (int r = 0; r < table->rowCount(); ++r) {
    QStringList row;
    for (int c = 0; c < table->columnCount(); ++c) row << (table->item(r, c) ? table->item(r, c)->text() : QString());
    lines << row.join(QLatin1Char('\t'));
  }
  QApplication::clipboard()->setText(lines.join(QLatin1Char('\n')) + QLatin1Char('\n'));
  status->setText(tr("%n row(s) copied as tab-separated text.", nullptr, table->rowCount()));
}

void PrimerDesignDialog::closeEvent(QCloseEvent *event) {
  if (job) job->cancel = true;
  QDialog::closeEvent(event);
}

void PrimerDesignDialog::showEvent(QShowEvent *event) {
  QDialog::showEvent(event);
  refreshTemplates();
  updateModeUi();
  updateConditions();
  updatePreview();
}

void PrimerDesignDialog::hideEvent(QHideEvent *event) {
  QDialog::hideEvent(event);
  if (contig) contig->setPrimerPreview({});
}

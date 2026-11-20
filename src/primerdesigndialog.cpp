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
  std::vector<CheckItem> checkItems;
};

namespace {

QString f1(double v) { return QString::number(v, 'f', 1); }

QString range1(const Primer3::Oligo &o) {   // «10–29» с 1
  return o.start < 0 ? QStringLiteral("—") : QString("%1–%2").arg(o.start + 1).arg(o.start + o.length);
}

const char *kTmTip =
    "Calculated by Primer3 (SantaLucia 1998, like ChromaZ) with the salt and primer concentrations of «Tm Conditions»; "
    "Primer3 also counts 0.6 mM dNTPs, which bind Mg²⁺, so its Tm is usually 1–2 °C lower than ChromaZ's Tm of the same primer.";
const char *kThTip =
    "Melting temperature of the predicted structure (Primer3 *_TH values): the lower, the better; "
    "well below the annealing temperature is safe.";

} // namespace

PrimerDesignDialog::PrimerDesignDialog(ContigWidget *c, Hooks h, QWidget *parent)
    : QDialog(parent), contig(c), hooks(std::move(h)) {
  setWindowTitle("Design Primers (Primer3)");
  setObjectName("PrimerDesignDialog");
  auto *lay = new QVBoxLayout(this);

  auto *form = new QFormLayout;
  templateCombo = new QComboBox(this);
  templateCombo->setObjectName("PrimerTemplate");
  templateCombo->setToolTip("The consensus (bases below Q20 are avoided) or the loaded reference, without gaps");
  form->addRow("Template:", templateCombo);
  modeCombo = new QComboBox(this);
  modeCombo->setObjectName("PrimerTask");
  modeCombo->addItem("PCR primers around the target", Pcr);
  modeCombo->addItem("Sequencing primers to cover the target", Sequencing);
  modeCombo->addItem("Check library primers", Check);
  form->addRow("Task:", modeCombo);
  auto *targetRow = new QHBoxLayout;
  targetEdit = new QLineEdit(this);
  targetEdit->setObjectName("PrimerTarget");
  targetEdit->setPlaceholderText("e.g. 120-480; several for sequencing: 1-120, 860-1230");
  targetEdit->setToolTip("Positions in the template without gaps, from 1");
  selectionBtn = new QPushButton("Use Selection", this);
  selectionBtn->setToolTip("Take the target from the selection in the alignment");
  targetRow->addWidget(targetEdit, 1);
  targetRow->addWidget(selectionBtn);
  form->addRow("Target:", targetRow);
  lay->addLayout(form);

  options = new QStackedWidget(this);
  auto *pcrBox = new QWidget(options);
  auto *pcrForm = new QFormLayout(pcrBox);
  pcrForm->setContentsMargins(0, 0, 0, 0);
  auto productSpin = [pcrBox](const QString &tip) {
    auto *s = new QSpinBox(pcrBox);
    s->setRange(0, 100000);
    s->setSpecialValueText("auto");
    s->setSuffix(" bp");
    s->setToolTip(tip);
    return s;
  };
  productMin = productSpin("auto: the target length + 40");
  productMax = productSpin("auto: the target length + 400");
  auto *prodRow = new QHBoxLayout;
  prodRow->addWidget(productMin);
  prodRow->addWidget(new QLabel("to", pcrBox));
  prodRow->addWidget(productMax);
  prodRow->addStretch();
  pcrForm->addRow("Product size:", prodRow);
  pairCount = new QSpinBox(pcrBox);
  pairCount->setRange(1, 20);
  pairCount->setValue(5);
  pcrForm->addRow("Pairs to return:", pairCount);
  options->addWidget(pcrBox);

  auto *seqBox = new QWidget(options);
  auto *seqForm = new QFormLayout(seqBox);
  seqForm->setContentsMargins(0, 0, 0, 0);
  readLength = new QSpinBox(seqBox);
  readLength->setRange(100, 2000);
  readLength->setValue(500);
  readLength->setSuffix(" bp");
  readLength->setToolTip("Distance between primers on the same strand (PRIMER_SEQUENCING_SPACING); the first 50 bases "
                         "after a primer are not counted");
  seqForm->addRow("Usable read length:", readLength);
  options->addWidget(seqBox);

  auto *chkBox = new QWidget(options);
  auto *chkLay = new QVBoxLayout(chkBox);
  chkLay->setContentsMargins(0, 0, 0, 0);
  checkInfo = new QLabel(chkBox);
  checkInfo->setWordWrap(true);
  chkLay->addWidget(checkInfo);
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
  for (auto [label, spin] : {std::pair<const char *, QSpinBox *>{"min", sizeMin}, {"opt", sizeOpt}, {"max", sizeMax}}) {
    sizeRow->addWidget(new QLabel(label, sharedBox));
    sizeRow->addWidget(spin);
  }
  sizeRow->addStretch();
  sharedForm->addRow("Primer length (nt):", sizeRow);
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
  for (auto [label, spin] : {std::pair<const char *, QDoubleSpinBox *>{"min", tmMin}, {"opt", tmOpt}, {"max", tmMax}}) {
    tmRow->addWidget(new QLabel(label, sharedBox));
    tmRow->addWidget(spin);
  }
  tmRow->addStretch();
  sharedForm->addRow("Primer Tm:", tmRow);
  lay->addWidget(sharedBox);

  auto *condRow = new QHBoxLayout;
  condLabel = new QLabel(this);
  condLabel->setWordWrap(true);
  auto *tmBtn = new QPushButton("🌡 Tm Conditions...", this);
  condRow->addWidget(condLabel, 1);
  condRow->addWidget(tmBtn);
  lay->addLayout(condRow);

  auto *runRow = new QHBoxLayout;
  runBtn = new QPushButton(this);
  runBtn->setObjectName("PrimerRun");
  runBtn->setDefault(true);
  cancelBtn = new QPushButton("Cancel", this);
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
  table->setToolTip("Select rows to see the primers as dashed arrows in the «Primer sites» row");
  lay->addWidget(table, 1);

  auto *bottom = new QHBoxLayout;
  addBtn = new QPushButton("🎯 Add to Library", this);
  addBtn->setToolTip("Add the selected primers (all, when no row is selected) to the primer library as «<name>_F1», «<name>_R1», …");
  copyBtn = new QPushButton("📋 Copy Table", this);
  auto *closeBtn = new QPushButton("Close", this);
  bottom->addWidget(addBtn);
  bottom->addWidget(copyBtn);
  bottom->addStretch();
  bottom->addWidget(closeBtn);
  lay->addLayout(bottom);

  connect(modeCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) { updateModeUi(); });
  connect(selectionBtn, &QPushButton::clicked, this, [this]() {
    if (!useSelection()) status->setText("Select a region in the alignment first.");
  });
  connect(tmBtn, &QPushButton::clicked, this, [this]() {
    if (hooks.showTmConditions) hooks.showTmConditions();
    updateConditions();
  });
  connect(runBtn, &QPushButton::clicked, this, &PrimerDesignDialog::startDesign);
  connect(cancelBtn, &QPushButton::clicked, this, [this]() {
    if (job) job->cancel = true;
    status->setText("Cancelling…");
  });
  connect(table, &QTableWidget::itemSelectionChanged, this, &PrimerDesignDialog::updatePreview);
  connect(addBtn, &QPushButton::clicked, this, &PrimerDesignDialog::addSelectedToLibrary);
  connect(copyBtn, &QPushButton::clicked, this, &PrimerDesignDialog::copyTable);
  connect(closeBtn, &QPushButton::clicked, this, &QDialog::close);
  connect(contig, &ContigWidget::consensusUpdated, this, &PrimerDesignDialog::onTemplateChanged);
  connect(contig, &ContigWidget::userReferenceChanged, this, &PrimerDesignDialog::onTemplateChanged);
  connect(contig, &ContigWidget::primersChanged, this, [this]() { updateConditions(); updateModeUi(); });

  resize(860, 600);
  refreshTemplates();
  updateModeUi();
  updateConditions();
  clearResults(QString());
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
    if (!cons.isEmpty()) templateCombo->addItem(QString("Consensus (%1 bp)").arg(QLocale().toString(cons.size())), 1);
    if (!ref.isEmpty()) templateCombo->addItem(QString("Reference (%1 bp)").arg(QLocale().toString(ref.size())), 0);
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
  runBtn->setText(m == Check ? "🔍 Check" : "🛠 Design");
  runBtn->setEnabled(!isRunning() && (templateCombo->count() > 0 || m == Check));
  if (m == Check) {
    const size_t sel = hooks.selectedLibraryPrimers ? hooks.selectedLibraryPrimers().size() : 0;
    int shown = 0;
    for (const Primer &p : contig->primers()) if (p.show) ++shown;
    checkInfo->setText(sel > 0 ? QString("Checks the %1 primer%2 selected on the «Primers» tab: Tm, GC, self-dimers, hairpin "
                                         "and 3' end stability; sites are counted on the template.")
                                     .arg(sel).arg(sel == 1 ? "" : "s")
                               : QString("No primers are selected on the «Primers» tab: all %1 shown primers of the library "
                                         "will be checked (Tm, GC, self-dimers, hairpin, 3' end stability, sites on the template).")
                                     .arg(shown));
  }
}

void PrimerDesignDialog::updateConditions() {
  const TmConditions &tc = contig->tmConditions();
  condLabel->setText(QString("Na⁺ %1 mM, Mg²⁺ %2 mM, primer %3 nM — from «Tm Conditions»; Tm and secondary structures "
                             "are calculated by Primer3.").arg(tc.naMM).arg(tc.mgMM).arg(tc.primerNM));
  condLabel->setToolTip(kTmTip);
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
      if (error) *error = QString("Cannot read the target «%1»: use ranges like 120-480.").arg(tok);
      return {};
    }
    int a = m.captured(1).toInt(), b = m.captured(2).isEmpty() ? a : m.captured(2).toInt();
    if (a > b) std::swap(a, b);
    if (a < 1 || b > L) {
      if (error) *error = QString("The target %1-%2 is outside the template (1-%3).").arg(a).arg(b).arg(L);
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
    std::vector<int> sel = hooks.selectedLibraryPrimers ? hooks.selectedLibraryPrimers() : std::vector<int>();
    const std::vector<Primer> &lib = contig->primers();
    if (sel.empty())
      for (size_t i = 0; i < lib.size(); ++i) if (lib[i].show) sel.push_back(static_cast<int>(i));
    if (sel.empty()) { status->setText("The primer library has no shown primers to check."); return; }
    for (int i : sel) {
      if (i < 0 || i >= static_cast<int>(lib.size())) continue;
      CheckItem it;
      it.name = lib[static_cast<size_t>(i)].name;
      it.seq = lib[static_cast<size_t>(i)].seq;
      it.problem = Primer3::checkProblem(it.seq);
      it.sites = j->templ.isEmpty() ? -1 : static_cast<int>(Primers::findSites(j->templ, it.seq).size());
      if (it.problem.isEmpty()) {
        it.record = static_cast<int>(j->records.size());
        j->records.push_back(Primer3::checkTags(it.name, it.seq, cond));
      }
      j->checkItems.push_back(it);
    }
  } else {
    if (src < 0) { status->setText("There is no template: align reads or load a reference first."); return; }
    QString why;
    const std::vector<std::pair<int, int>> tg = targets(&why);
    if (!why.isEmpty() || tg.empty()) {
      status->setText(why.isEmpty() ? QStringLiteral("Enter a target (for example 120-480) or use the selection.") : why);
      return;
    }
    if (m == Pcr && tg.size() != 1) { status->setText("PCR primers are designed around one target: enter a single range."); return; }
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
      QMessageBox box(QMessageBox::Information, "Design Primers", "Primer3 was not found.", QMessageBox::NoButton, this);
      box.setInformativeText("Primer3 (GPL-2.0-or-later) is a separate program that ChromaZ runs but does not include. "
                             "Linux: sudo apt install primer3; macOS: brew install primer3; Windows: download it in "
                             "Alignment → External Tools, or choose its folder there.");
      QPushButton *open = box.addButton("External Tools...", QMessageBox::AcceptRole);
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
  status->setText("Running Primer3…");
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
  if (j->cancel.load()) { status->setText("Cancelled."); emit designFinished(false); return; }
  if (!j->ok) { status->setText(j->error); emit designFinished(false); return; }
  records = std::move(j->out);
  checkItems = j->checkItems;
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
  checkItems.clear();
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
  status->setText(message);
  addBtn->setEnabled(false);
  copyBtn->setEnabled(false);
}

void PrimerDesignDialog::onTemplateChanged() {
  refreshTemplates();
  if (resultSource >= 0 && contig->templateSequence(resultSource) != resultTemplate)
    clearResults("The template has changed: run the design again.");
}

void PrimerDesignDialog::showResults() {
  QSignalBlocker block(table);
  table->clear();
  rowRefs.clear();
  const Primer3::Record *rec = records.empty() ? nullptr : &records.front();
  QStringList headers;
  int tmCol = -1, thFrom = -1, thTo = -1;
  std::vector<QStringList> cells;
  std::vector<QString> tips;
  QStringList notes;
  if (resultMode == Pcr) {
    headers = {"#", "Left primer (5'→3')", "Right primer (5'→3')", "Tm L / R (°C)", "GC L / R (%)", "Product (bp)",
               "Dimers L / R / pair (°C)", "Hairpins L / R (°C)", "Penalty"};
    tmCol = 3; thFrom = 6; thTo = 7;
    if (rec) {
      for (size_t k = 0; k < rec->pairs.size(); ++k) {
        const Primer3::Pair &p = rec->pairs[k];
        cells.push_back({QString::number(k + 1), p.left.seq, p.right.seq, f1(p.left.tm) + " / " + f1(p.right.tm),
                         QString::number(p.left.gc, 'f', 0) + " / " + QString::number(p.right.gc, 'f', 0),
                         QString::number(p.productSize),
                         f1(std::max(p.left.selfAny, p.left.selfEnd)) + " / " + f1(std::max(p.right.selfAny, p.right.selfEnd)) +
                             " / " + f1(std::max(p.complAny, p.complEnd)),
                         f1(p.left.hairpin) + " / " + f1(p.right.hairpin), QString::number(p.penalty, 'f', 2)});
        tips.push_back(QString("Left %1 (+), right %2 (−); product %3 bp, product Tm %4 °C\n"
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
      notes << (rec->pairs.empty() ? QStringLiteral("Primer3 found no primer pairs.")
                                   : QString("%1 primer pair%2 (best first).").arg(rec->pairs.size()).arg(rec->pairs.size() == 1 ? "" : "s"));
    }
  } else if (resultMode == Sequencing) {
    headers = {"#", "Primer (5'→3')", "Strand", "Position", "Tm (°C)", "GC (%)", "Dimers any / 3' (°C)", "Hairpin (°C)", "Penalty"};
    tmCol = 4; thFrom = 6; thTo = 7;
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
        tips.push_back(QString("Reads %1 from %2; 3' end ΔG %3 kcal/mol")
                           .arg(QString(r.right ? "leftwards (reverse strand)" : "rightwards (forward strand)"),
                                QString::number(r.right ? o.start + 1 : o.start + o.length))
                           .arg(QString::number(o.endStability, 'f', 2)));
        rowRefs.push_back(r);
      }
      notes << (refs.empty() ? QStringLiteral("Primer3 found no sequencing primers.")
                             : QString("%1 sequencing primer%2 (forward reads rightwards, reverse leftwards).")
                                   .arg(refs.size()).arg(refs.size() == 1 ? "" : "s"));
    }
  } else {
    headers = {"Primer", "Sequence (5'→3')", "Tm (°C)", "GC (%)", "Dimers any / 3' (°C)", "Hairpin (°C)",
               "3' end ΔG (kcal/mol)", "Sites", "Notes"};
    tmCol = 2; thFrom = 4; thTo = 5;
    int checked = 0, skipped = 0;
    for (size_t i = 0; i < checkItems.size(); ++i) {
      const CheckItem &it = checkItems[i];
      const QString sites = it.sites < 0 ? QStringLiteral("—") : QString::number(it.sites);
      const Primer3::Record *r = it.record >= 0 && it.record < static_cast<int>(records.size()) ? &records[static_cast<size_t>(it.record)] : nullptr;
      if (!it.problem.isEmpty() || !r || !r->error.isEmpty() || r->lefts.empty()) {
        const QString why = !it.problem.isEmpty() ? it.problem
                            : !r ? QStringLiteral("not checked (Primer3 stopped earlier)")
                            : !r->error.isEmpty() ? QStringLiteral("Primer3: ") + r->error
                                                  : QStringLiteral("no result");
        cells.push_back({it.name, it.seq, "—", "—", "—", "—", "—", sites, why});
        ++skipped;
      } else {
        const Primer3::Oligo &o = r->lefts.front();
        cells.push_back({it.name, it.seq, f1(o.tm), QString::number(o.gc, 'f', 0), f1(o.selfAny) + " / " + f1(o.selfEnd),
                         f1(o.hairpin), QString::number(o.endStability, 'f', 2), sites, o.problems});
        ++checked;
      }
      tips.push_back(QString());
      RowRef ref;
      ref.check = static_cast<int>(i);
      rowRefs.push_back(ref);
    }
    notes << QString("%1 primer%2 checked").arg(checked).arg(checked == 1 ? "" : "s")
                 + (skipped ? QString(", %1 not checked (see Notes)").arg(skipped) : QString()) + QStringLiteral(".");
    if (resultSource >= 0) notes << QString("Sites: binding sites on the %1 (up to 2 mismatches, the last 8 bases exact).")
                                        .arg(resultSource == 0 ? "reference" : "consensus");
  }
  if (rec && resultMode != Check) {
    if (!rec->error.isEmpty()) notes.prepend(QStringLiteral("Primer3: ") + rec->error);
    if (rowRefs.empty() && !rec->explain.isEmpty()) notes << rec->explain.join(QStringLiteral("; "));
  }
  for (const Primer3::Record &r : records)
    for (const QString &w : r.warnings) if (!notes.contains(QStringLiteral("Warning: ") + w)) notes << QStringLiteral("Warning: ") + w;

  table->setColumnCount(headers.size());
  table->setHorizontalHeaderLabels(headers);
  if (tmCol >= 0 && table->horizontalHeaderItem(tmCol)) table->horizontalHeaderItem(tmCol)->setToolTip(kTmTip);
  for (int c = thFrom; c >= 0 && c <= thTo; ++c)
    if (table->horizontalHeaderItem(c)) table->horizontalHeaderItem(c)->setToolTip(kThTip);
  table->setRowCount(static_cast<int>(cells.size()));
  for (size_t r = 0; r < cells.size(); ++r) {
    for (int c = 0; c < cells[r].size(); ++c) {
      auto *item = new QTableWidgetItem(cells[r][c]);
      if (!tips[r].isEmpty()) item->setToolTip(tips[r]);
      if (headers[c].contains(QStringLiteral("5'→3'"))) item->setFont(QFont(QStringLiteral("Monospace")));
      table->setItem(static_cast<int>(r), c, item);
    }
  }
  table->resizeColumnsToContents();
  status->setText(notes.join(QLatin1Char(' ')));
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
      for (const PrimerSite &s : Primers::findSites(resultTemplate, it.seq)) {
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
  const QString where = resultSource == 0 ? QStringLiteral("reference") : QStringLiteral("consensus");
  std::vector<Primer> add;
  auto make = [&](const Primer3::Oligo &o, const QString &suffix, const QString &what) {
    Primer p;
    p.name = unique(resultBase + QLatin1Char('_') + suffix);
    p.seq = o.seq;
    p.note = QString("Primer3 %1, %2 %3 (%4), Tm %5 °C").arg(what, where, range1(o), QString(o.reverse ? "−" : "+"), f1(o.tm));
    add.push_back(p);
  };
  for (int row : rows) {
    const RowRef &r = rowRefs[static_cast<size_t>(row)];
    if (resultMode == Pcr && r.pair >= 0 && r.pair < static_cast<int>(records.front().pairs.size())) {
      const Primer3::Pair &p = records.front().pairs[static_cast<size_t>(r.pair)];
      const QString what = QString("PCR pair %1, product %2 bp").arg(r.number).arg(p.productSize);
      make(p.left, QString("F%1").arg(r.number), what);
      make(p.right, QString("R%1").arg(r.number), what);
    } else if (const Primer3::Oligo *o = oligoForRow(row)) {
      make(*o, QString("%1%2").arg(r.right ? "R" : "F").arg(r.number), QStringLiteral("sequencing primer"));
    }
  }
  const int n = hooks.addToLibrary ? hooks.addToLibrary(add) : 0;
  status->setText(n > 0 ? QString("%1 primer%2 added to the library (%3).").arg(n).arg(n == 1 ? "" : "s").arg(add.front().name + (n > 1 ? QStringLiteral(", …") : QString()))
                        : QStringLiteral("These primers are already in the library."));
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
  status->setText(QString("%1 rows copied as tab-separated text.").arg(table->rowCount()));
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

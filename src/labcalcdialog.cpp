#include "labcalcdialog.h"
#include "apppaths.h"
#include "labcalc.h"
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QHideEvent>
#include <QLabel>
#include <QLocale>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSettings>
#include <QSignalBlocker>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>
#include <memory>

namespace {

QString superscript(int e) {
  static const QString digits = QStringLiteral("⁰¹²³⁴⁵⁶⁷⁸⁹");
  QString s;
  for (QChar c : QString::number(e)) s += c == QLatin1Char('-') ? QStringLiteral("⁻") : QString(digits[c.digitValue()]);
  return s;
}

// До 4 значащих цифр; очень большие и малые — «3.249 × 10⁸».
QString num(double v, int significant = 4) {
  if (std::isnan(v) || std::isinf(v)) return QStringLiteral("—");
  if (v == 0.0) return QStringLiteral("0");
  const double a = std::fabs(v);
  const int e = static_cast<int>(std::floor(std::log10(a)));
  if (a >= 1e6 || a < 1e-3)
    return QString("%1 × 10%2").arg(QString::number(v / std::pow(10.0, e), 'f', significant - 1), superscript(e));
  return QString::number(v, 'f', std::max(0, significant - 1 - e));
}

QString fixed(double v, int decimals) { return std::isnan(v) ? QStringLiteral("—") : QString::number(v, 'f', decimals); }

QDoubleSpinBox *spin(QWidget *parent, double lo, double hi, int decimals, double value, const QString &suffix = QString()) {
  auto *s = new QDoubleSpinBox(parent);
  s->setRange(lo, hi);
  s->setDecimals(decimals);
  s->setValue(value);
  if (!suffix.isEmpty()) s->setSuffix(suffix);
  return s;
}

QLabel *note(QWidget *parent, const QString &text) {
  auto *l = new QLabel(text, parent);
  l->setWordWrap(true);
  l->setStyleSheet(QStringLiteral("color: gray;"));
  l->setTextInteractionFlags(Qt::TextBrowserInteraction);
  l->setOpenExternalLinks(true);
  return l;
}

QLabel *output(QWidget *parent, const QString &name) {
  auto *l = new QLabel(parent);
  l->setObjectName(name);
  l->setTextFormat(Qt::RichText);
  l->setTextInteractionFlags(Qt::TextSelectableByMouse);
  l->setWordWrap(true);
  return l;
}

std::string latin(const QString &s) { return s.toLatin1().toStdString(); }

} // namespace

LabCalcDialog::LabCalcDialog(QWidget *parent) : QDialog(parent) {
  setWindowTitle(tr("Lab Calculators"));
  setObjectName("LabCalcDialog");
  auto *lay = new QVBoxLayout(this);
  tabs = new QTabWidget(this);
  lay->addWidget(tabs, 1);

  // ---- Amount & Copies ----
  {
    auto *page = new QWidget(tabs);
    auto *form = new QFormLayout(page);
    seqEdit = new QPlainTextEdit(page);
    seqEdit->setObjectName("CalcSequence");
    seqEdit->setPlaceholderText(tr("Sequence (optional): without it the mass is estimated from the length"));
    seqEdit->setMaximumHeight(70);
    form->addRow(tr("Sequence:"), seqEdit);
    lengthSpin = spin(page, 1, 1e9, 0, 1000, " nt / bp");
    lengthSpin->setObjectName("CalcLength");
    lengthSpin->setToolTip(tr("Used when no sequence is entered"));
    form->addRow(tr("Length:"), lengthSpin);
    formCombo = new QComboBox(page);
    formCombo->setObjectName("CalcForm");
    formCombo->addItems({tr("Single-stranded DNA"), tr("Double-stranded DNA"), tr("Single-stranded RNA")});
    form->addRow(tr("Molecule:"), formCombo);
    endCombo = new QComboBox(page);
    endCombo->setObjectName("CalcFivePrime");
    endCombo->addItems({tr("5'-OH (synthetic oligo)"), tr("5'-phosphate"), tr("5'-triphosphate (transcribed RNA)")});
    endCombo->setToolTip(tr("Only with a sequence; the estimate from the length assumes 5'-phosphates"));
    form->addRow(tr("5' end:"), endCombo);
    epsMode = new QComboBox(page);
    epsMode->setObjectName("CalcEpsMode");
    epsMode->addItems({tr("ε260 by base composition (single strands)"), tr("38 µg per OD (ssDNA; Cavaluzzi & Borer 2004)"),
                       tr("Average: 50 / 33 / 40 µg per OD (dsDNA / ssDNA / RNA)"), tr("ε260 from the spec sheet")});
    form->addRow("OD260:", epsMode);
    epsSpec = spin(page, 0, 1e9, 0, 0, " L/(mol·cm)");
    epsSpec->setObjectName("CalcEpsSpec");
    epsSpec->setToolTip(tr("ε260 from the oligonucleotide's spec sheet (nearest-neighbour values are not calculated here)"));
    form->addRow(tr("ε260 from the spec sheet:"), epsSpec);
    auto *amountRow = new QHBoxLayout;
    amountValue = spin(page, 0, 1e15, 3, 1.0);
    amountValue->setObjectName("CalcAmount");
    amountUnit = new QComboBox(page);
    amountUnit->setObjectName("CalcAmountUnit");
    amountUnit->addItems({"ng", "pmol", tr("copies")});
    amountRow->addWidget(amountValue, 1);
    amountRow->addWidget(amountUnit);
    form->addRow(tr("Convert:"), amountRow);
    amountOut = output(page, "CalcAmountOut");
    form->addRow(amountOut);
    form->addRow(note(page, tr("Mass: average nucleoside monophosphate masses (as in Biopython and the Thermo Fisher table "
                            "«DNA and RNA Molecular Weights and Conversions»): Σ NMP − (n − 1)·18.0153; 5'-OH: − 79.9799, "
                            "5'-triphosphate: + 2·79.9799; double strand = both strands; ambiguous bases — the mean. "
                            "From the length: ssDNA 308.95·N + 18.02, dsDNA 617.89·N + 36.03, RNA 321.44·N + 18.02. "
                            "ε260 by composition (ATDBio): DNA (15.4·A + 7.4·C + 11.5·G + 8.7·T)·0.9·1000, RNA with "
                            "7.2·C and 9.9·U. 1 OD = 10⁶/ε nmol; copies = ng·10⁻⁹·6.02214076·10²³ / M.")));
    tabs->addTab(page, tr("Amount && Copies"));
  }
  // ---- Ligation ----
  {
    auto *page = new QWidget(tabs);
    auto *form = new QFormLayout(page);
    ligVectorNg = spin(page, 0, 1e6, 1, 50, " ng");
    ligVectorLen = spin(page, 1, 1e9, 0, 3000, " bp");
    ligInsertLen = spin(page, 1, 1e9, 0, 1000, " bp");
    ligRatio = spin(page, 0.01, 1000, 2, 3);
    ligRatio->setToolTip(tr("Insert : vector molar ratio"));
    ligInsertLen->setObjectName("CalcInsertLength");
    form->addRow(tr("Vector:"), ligVectorNg);
    form->addRow(tr("Vector length:"), ligVectorLen);
    form->addRow(tr("Insert length:"), ligInsertLen);
    form->addRow(tr("Insert : vector:"), ligRatio);
    ligOut = output(page, "CalcLigationOut");
    form->addRow(ligOut);
    form->addRow(note(page, tr("ng insert = ng vector · (insert length / vector length) · (insert : vector). "
                               "Use the amounts recommended for your ligase kit.")));
    tabs->addTab(page, tr("Ligation"));
  }
  // ---- Assembly ----
  {
    auto *page = new QWidget(tabs);
    auto *v = new QVBoxLayout(page);
    asmTable = new QTableWidget(0, 7, page);
    asmTable->setObjectName("CalcFragments");
    asmTable->setHorizontalHeaderLabels({tr("Fragment"), tr("Length (bp)"), tr("ng/µl"), tr("Vector"), tr("pmol/µl"), tr("pmol"), tr("Volume (µl)")});
    asmTable->verticalHeader()->setVisible(false);
    asmTable->horizontalHeader()->setStretchLastSection(true);
    v->addWidget(asmTable, 1);
    auto *row = new QHBoxLayout;
    auto *add = new QPushButton(tr("Add Fragment"), page);
    auto *remove = new QPushButton(tr("Remove"), page);
    row->addWidget(add);
    row->addWidget(remove);
    row->addStretch();
    v->addLayout(row);
    auto *form = new QFormLayout;
    asmVectorPmol = spin(page, 0, 100, 3, 0.05, " pmol");
    asmRatio = spin(page, 0.01, 100, 2, 2);
    form->addRow(tr("Vector:"), asmVectorPmol);
    form->addRow(tr("Insert : vector:"), asmRatio);
    v->addLayout(form);
    asmOut = output(page, "CalcAssemblyOut");
    v->addWidget(asmOut);
    v->addWidget(note(page, tr("pmol/µl = (ng/µl) · 1000 / (617.89·bp + 36.03); each insert gets the vector amount × the "
                               "ratio. The defaults are editable numbers, not the recommendations of a particular kit.")));
    connect(add, &QPushButton::clicked, this, [this]() { addFragmentRow(tr("Insert %1").arg(asmTable->rowCount()), 1000, 50, false); recalcAssembly(); });
    connect(remove, &QPushButton::clicked, this, [this]() {
      const int r = asmTable->currentRow();
      if (r >= 0) asmTable->removeRow(r);
      recalcAssembly();
    });
    connect(asmTable, &QTableWidget::itemChanged, this, [this](QTableWidgetItem *) { if (!asmUpdating) recalcAssembly(); });
    tabs->addTab(page, tr("Assembly"));
  }
  // ---- Absorbance ----
  {
    auto *page = new QWidget(tabs);
    auto *form = new QFormLayout(page);
    a260 = spin(page, 0, 1000, 3, 0.5);
    a280 = spin(page, 0, 1000, 3, 0.0);
    a230 = spin(page, 0, 1000, 3, 0.0);
    a260->setObjectName("CalcA260");
    a280->setSpecialValueText("—");
    a230->setSpecialValueText("—");
    absDilution = spin(page, 1, 1e6, 1, 1);
    absType = new QComboBox(page);
    absType->addItems({tr("dsDNA (50 µg/ml per A260)"), tr("RNA (40)"), tr("ssDNA (33)"), tr("Other")});
    absFactor = spin(page, 0.1, 1000, 1, LabCalc::kFactorDsDna, " µg/ml");
    absFactor->setToolTip(tr("The Thermo Fisher reference table gives 37 for ssDNA; NanoDrop software uses 33"));
    form->addRow("A260:", a260);
    form->addRow("A280:", a280);
    form->addRow("A230:", a230);
    form->addRow(tr("Dilution factor:"), absDilution);
    form->addRow(tr("Nucleic acid:"), absType);
    form->addRow(tr("Factor:"), absFactor);
    absOut = output(page, "CalcAbsorbanceOut");
    form->addRow(absOut);
    form->addRow(note(page, tr("Concentration = A260 · factor · dilution (1 cm path). Purity: 260/280 ≈ 1.8 — pure DNA, "
                               "≈ 2.0 — RNA; 260/230 is usually 2.0–2.2.")));
    connect(absType, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int i) {
      const double f[] = {LabCalc::kFactorDsDna, LabCalc::kFactorRna, LabCalc::kFactorSsDna};
      if (i >= 0 && i < 3) absFactor->setValue(f[i]);
      absFactor->setEnabled(i == 3);
    });
    absFactor->setEnabled(false);
    tabs->addTab(page, tr("Absorbance"));
  }
  // ---- Dilution & Molarity ----
  {
    auto *page = new QWidget(tabs);
    auto *v = new QVBoxLayout(page);
    auto *dForm = new QFormLayout;
    dUnknown = new QComboBox(page);
    dUnknown->setObjectName("CalcDilutionUnknown");
    dUnknown->addItems({tr("C1 (stock)"), tr("V1 (stock volume)"), tr("C2 (final)"), tr("V2 (final volume)")});
    dUnknown->setCurrentIndex(1);
    dC1 = spin(page, 0, 1e12, 4, 10);
    dV1 = spin(page, 0, 1e12, 4, 0);
    dC2 = spin(page, 0, 1e12, 4, 1);
    dV2 = spin(page, 0, 1e12, 4, 100);
    dForm->addRow(tr("Calculate:"), dUnknown);
    dForm->addRow("C1:", dC1);
    dForm->addRow("V1:", dV1);
    dForm->addRow("C2:", dC2);
    dForm->addRow("V2:", dV2);
    v->addLayout(dForm);
    dOut = output(page, "CalcDilutionOut");
    v->addWidget(dOut);
    v->addWidget(note(page, tr("C1·V1 = C2·V2: C1 and C2 in the same units, V1 and V2 in the same units.")));
    auto *mForm = new QFormLayout;
    auto *concRow = new QHBoxLayout;
    mConc = spin(page, 0, 1e9, 4, 100);
    mConcUnit = new QComboBox(page);
    mConcUnit->addItems({"nM", "µM", "mM", "M"});
    mConcUnit->setCurrentIndex(2);
    concRow->addWidget(mConc, 1);
    concRow->addWidget(mConcUnit);
    auto *volRow = new QHBoxLayout;
    mVol = spin(page, 0, 1e9, 3, 100);
    mVolUnit = new QComboBox(page);
    mVolUnit->addItems({"µl", "ml", "l"});
    mVolUnit->setCurrentIndex(1);
    volRow->addWidget(mVol, 1);
    volRow->addWidget(mVolUnit);
    mMw = spin(page, 0, 1e9, 3, 58.44, " g/mol");
    mForm->addRow(tr("Concentration:"), concRow);
    mForm->addRow(tr("Volume:"), volRow);
    mForm->addRow(tr("Molecular weight:"), mMw);
    v->addLayout(mForm);
    mOut = output(page, "CalcMolarityOut");
    v->addWidget(mOut);
    v->addWidget(note(page, tr("Mass to weigh: g = M (mol/l) · V (l) · MW (g/mol).")));
    v->addStretch();
    connect(dUnknown, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) { recalcDilution(); });
    tabs->addTab(page, tr("Dilution && Molarity"));
  }
  // ---- OD600 ----
  {
    auto *page = new QWidget(tabs);
    auto *form = new QFormLayout(page);
    od = spin(page, 0, 100, 3, 0.5);
    odFactor = spin(page, 1, 1e12, 0, LabCalc::kCellsPerOD600, tr(" cells/ml per OD"));
    form->addRow("OD600:", od);
    form->addRow(tr("Cells per OD600:"), odFactor);
    odOut = output(page, "CalcOdOut");
    form->addRow(odOut);
    form->addRow(note(page, tr("E. coli: about 8·10⁸ cells/ml at OD600 = 1. The factor is approximate and depends on the "
                               "spectrophotometer and the strain: calibrate it with plate counts.")));
    tabs->addTab(page, "OD600");
  }

  auto *bottom = new QHBoxLayout;
  auto *copy = new QPushButton(tr("📋 Copy Results"), this);
  copy->setToolTip(tr("Copy the results of this tab as tab-separated text"));
  auto *close = new QPushButton(tr("Close"), this);
  bottom->addWidget(copy);
  bottom->addStretch();
  bottom->addWidget(close);
  lay->addLayout(bottom);
  connect(copy, &QPushButton::clicked, this, [this]() { QApplication::clipboard()->setText(resultsText()); });
  connect(close, &QPushButton::clicked, this, &QDialog::close);

  loadSettings();
  // Пересчёт при каждом изменении.
  for (QDoubleSpinBox *s : {lengthSpin, epsSpec, amountValue})
    connect(s, &QDoubleSpinBox::valueChanged, this, [this](double) { recalcAmount(); });
  for (QComboBox *c : {formCombo, endCombo, epsMode, amountUnit})
    connect(c, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) { recalcAmount(); });
  connect(seqEdit, &QPlainTextEdit::textChanged, this, &LabCalcDialog::recalcAmount);
  for (QDoubleSpinBox *s : {ligVectorNg, ligVectorLen, ligInsertLen, ligRatio})
    connect(s, &QDoubleSpinBox::valueChanged, this, [this](double) { recalcLigation(); });
  for (QDoubleSpinBox *s : {asmVectorPmol, asmRatio})
    connect(s, &QDoubleSpinBox::valueChanged, this, [this](double) { recalcAssembly(); });
  for (QDoubleSpinBox *s : {a260, a280, a230, absDilution, absFactor})
    connect(s, &QDoubleSpinBox::valueChanged, this, [this](double) { recalcAbsorbance(); });
  for (QDoubleSpinBox *s : {dC1, dV1, dC2, dV2})
    connect(s, &QDoubleSpinBox::valueChanged, this, [this](double) { recalcDilution(); });
  for (QDoubleSpinBox *s : {mConc, mVol, mMw})
    connect(s, &QDoubleSpinBox::valueChanged, this, [this](double) { recalcMolarity(); });
  for (QComboBox *c : {mConcUnit, mVolUnit})
    connect(c, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) { recalcMolarity(); });
  for (QDoubleSpinBox *s : {od, odFactor})
    connect(s, &QDoubleSpinBox::valueChanged, this, [this](double) { recalcOd(); });
  recalcAmount();
  recalcLigation();
  recalcAssembly();
  recalcAbsorbance();
  recalcDilution();
  recalcMolarity();
  recalcOd();
  resize(620, 640);
}

LabCalcDialog::~LabCalcDialog() { saveSettings(); }   // и при выходе из программы с открытым окном

void LabCalcDialog::showRows(QLabel *out, Rows &store, const Rows &rows, const QString &extra) {
  store = rows;
  QString html = QStringLiteral("<table cellspacing=\"2\">");
  for (const auto &[name, value] : rows)
    html += QString("<tr><td>%1</td><td>&nbsp;&nbsp;<b>%2</b></td></tr>").arg(name.toHtmlEscaped(), value.toHtmlEscaped());
  html += QStringLiteral("</table>");
  if (!extra.isEmpty()) html += QStringLiteral("<p style=\"color:#a65e00\">") + extra.toHtmlEscaped() + QStringLiteral("</p>");
  out->setText(html);
}

void LabCalcDialog::recalcAmount() {
  const QString seq = seqEdit->toPlainText();
  const int form = formCombo->currentIndex();   // 0 оцДНК, 1 дцДНК, 2 РНК
  const LabCalc::Molecule mol = form == 2 ? LabCalc::Molecule::RNA : LabCalc::Molecule::DNA;
  const LabCalc::FivePrime end = static_cast<LabCalc::FivePrime>(endCombo->currentIndex());
  const std::string s = latin(seq);
  const int n = seq.trimmed().isEmpty() ? 0 : LabCalc::baseCount(s);
  const bool bySeq = n > 0;
  endCombo->setEnabled(bySeq);
  lengthSpin->setEnabled(!bySeq);
  epsSpec->setEnabled(epsMode->currentIndex() == 3);
  Rows rows;
  if (n < 0) {
    showRows(amountOut, amountRows, {}, tr("The sequence has characters that are not IUPAC nucleotide codes."));
    return;
  }
  const double length = bySeq ? n : lengthSpin->value();
  double mw = 0;
  if (bySeq) mw = form == 1 ? LabCalc::duplexMass(s, mol, end) : LabCalc::strandMass(s, mol, end);
  else mw = LabCalc::massFromLength(length, form == 0 ? LabCalc::Form::ssDNA : form == 1 ? LabCalc::Form::dsDNA : LabCalc::Form::ssRNA);
  rows.emplace_back(bySeq ? tr("Length (from the sequence)") : tr("Length"), QString::number(length, 'f', 0) + (form == 1 ? " bp" : " nt"));
  rows.emplace_back(tr("Molecular weight"), QString::number(mw, 'f', 2) + " g/mol" + (bySeq ? QString() : tr(" (estimate)")));
  // OD260.
  QString warn;
  double eps = 0, ugOD = 0;
  switch (epsMode->currentIndex()) {
  case 0:
    if (!bySeq || form == 1) warn = tr("ε260 by composition needs the sequence of a single strand; choose another OD260 method.");
    else eps = LabCalc::extinction260(s, mol);
    break;
  case 1:
    if (form != 0) warn = tr("38 µg per OD applies to single-stranded DNA.");
    else ugOD = LabCalc::kSsDnaUgPerOD;
    break;
  case 2: ugOD = form == 1 ? LabCalc::kFactorDsDna : form == 0 ? LabCalc::kFactorSsDna : LabCalc::kFactorRna; break;
  default:
    if (epsSpec->value() <= 0) warn = tr("Enter ε260 from the spec sheet.");
    else eps = epsSpec->value();
  }
  if (eps <= 0 && ugOD > 0 && mw > 0) eps = 1e6 / (ugOD * 1000.0 / mw);   // мкг в 1 OD → нмоль → ε
  if (eps > 0 && mw > 0) {
    const double nmol = LabCalc::nmolPerOD(eps);
    rows.emplace_back("ε260", num(eps, 5) + " L/(mol·cm)");
    rows.emplace_back("1 OD260 =", num(nmol) + " nmol = " + num(LabCalc::ugPerOD(eps, mw)) + " µg");
    rows.emplace_back(tr("For 100 µM, per OD260"), num(LabCalc::ulFor100uM(nmol)) + " µl");
  }
  // Пересчёт количества.
  if (mw > 0) {
    const double v = amountValue->value();
    double ng = v;
    if (amountUnit->currentIndex() == 1) ng = LabCalc::ngFromPmol(v, mw);
    else if (amountUnit->currentIndex() == 2) ng = LabCalc::ngFromCopies(v, mw);
    rows.emplace_back(tr("Mass"), num(ng) + " ng");
    rows.emplace_back(tr("Amount"), num(LabCalc::pmolFromNg(ng, mw)) + " pmol");
    rows.emplace_back(tr("Copies (molecules)"), num(LabCalc::copiesFromNg(ng, mw)));
  }
  showRows(amountOut, amountRows, rows, warn);
}

void LabCalcDialog::recalcLigation() {
  const double ng = LabCalc::ligationInsertNg(ligVectorNg->value(), ligVectorLen->value(), ligInsertLen->value(), ligRatio->value());
  showRows(ligOut, ligRows, {{tr("Insert needed"), num(ng) + " ng"},
                             {tr("Vector : insert by mass"), tr("%1 ng : %2 ng").arg(num(ligVectorNg->value()), num(ng))}});
}

void LabCalcDialog::addFragmentRow(const QString &name, double length, double ngPerUl, bool vector) {
  asmUpdating = true;
  const int r = asmTable->rowCount();
  asmTable->insertRow(r);
  asmTable->setItem(r, 0, new QTableWidgetItem(name));
  asmTable->setItem(r, 1, new QTableWidgetItem(QString::number(length, 'f', 0)));
  asmTable->setItem(r, 2, new QTableWidgetItem(QString::number(ngPerUl)));
  auto *v = new QTableWidgetItem;
  v->setFlags(Qt::ItemIsUserCheckable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
  v->setCheckState(vector ? Qt::Checked : Qt::Unchecked);
  asmTable->setItem(r, 3, v);
  for (int c = 4; c < 7; ++c) {
    auto *it = new QTableWidgetItem;
    it->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    asmTable->setItem(r, c, it);
  }
  asmUpdating = false;
}

void LabCalcDialog::recalcAssembly() {
  std::vector<LabCalc::Fragment> frags;
  for (int r = 0; r < asmTable->rowCount(); ++r) {
    LabCalc::Fragment f;
    f.name = asmTable->item(r, 0) ? asmTable->item(r, 0)->text().toStdString() : std::string();
    f.length = asmTable->item(r, 1) ? asmTable->item(r, 1)->text().toDouble() : 0;
    f.ngPerUl = asmTable->item(r, 2) ? asmTable->item(r, 2)->text().toDouble() : 0;
    f.isVector = asmTable->item(r, 3) && asmTable->item(r, 3)->checkState() == Qt::Checked;
    frags.push_back(f);
  }
  const std::vector<LabCalc::FragmentAmount> am = LabCalc::assembly(frags, asmVectorPmol->value(), asmRatio->value());
  asmUpdating = true;
  double pmol = 0, volume = 0;
  Rows rows;
  for (int r = 0; r < static_cast<int>(am.size()); ++r) {
    const QString a = num(am[static_cast<size_t>(r)].pmolPerUl), b = num(am[static_cast<size_t>(r)].pmol),
                  c = am[static_cast<size_t>(r)].volumeUl > 0 ? num(am[static_cast<size_t>(r)].volumeUl) : QStringLiteral("—");
    if (asmTable->item(r, 4)) asmTable->item(r, 4)->setText(a);
    if (asmTable->item(r, 5)) asmTable->item(r, 5)->setText(b);
    if (asmTable->item(r, 6)) asmTable->item(r, 6)->setText(c);
    pmol += am[static_cast<size_t>(r)].pmol;
    volume += am[static_cast<size_t>(r)].volumeUl;
    rows.emplace_back(QString::fromStdString(frags[static_cast<size_t>(r)].name), tr("%1 pmol in %2 µl").arg(b, c));
  }
  asmUpdating = false;
  int vectors = 0;
  for (const LabCalc::Fragment &f : frags) vectors += f.isVector ? 1 : 0;
  rows.emplace_back(tr("Total"), tr("%1 pmol in %2 µl").arg(num(pmol), num(volume)));
  showRows(asmOut, asmRows, rows, vectors == 1 ? QString() : tr("Mark exactly one fragment as the vector."));
}

void LabCalcDialog::recalcAbsorbance() {
  const double c = LabCalc::concentrationFromA260(a260->value(), absFactor->value(), absDilution->value());
  Rows rows{{tr("Concentration"), num(c) + " µg/ml (= ng/µl)"}};
  if (a280->value() > 0) rows.emplace_back("A260/A280", fixed(a260->value() / a280->value(), 2) + tr("  (≈ 1.8 pure DNA, ≈ 2.0 RNA)"));
  if (a230->value() > 0) rows.emplace_back("A260/A230", fixed(a260->value() / a230->value(), 2) + tr("  (usually 2.0–2.2)"));
  showRows(absOut, absRows, rows);
}

void LabCalcDialog::recalcDilution() {
  QDoubleSpinBox *fields[] = {dC1, dV1, dC2, dV2};
  const int unknown = dUnknown->currentIndex();
  for (int i = 0; i < 4; ++i) fields[i]->setEnabled(i != unknown);
  double v[4] = {dC1->value(), dV1->value(), dC2->value(), dV2->value()};
  v[unknown] = -1;
  if (!LabCalc::solveDilution(v[0], v[1], v[2], v[3])) {
    showRows(dOut, dRows, {}, tr("Fill in the other three values (the divisor must not be 0)."));
    return;
  }
  {
    const QSignalBlocker block(fields[unknown]);
    fields[unknown]->setValue(v[unknown]);
  }
  static const char *names[] = {"C1", "V1", "C2", "V2"};
  showRows(dOut, dRows, {{QString::fromLatin1(names[unknown]), num(v[unknown])}});
}

void LabCalcDialog::recalcMolarity() {
  static const double concScale[] = {1e-9, 1e-6, 1e-3, 1.0}, volScale[] = {1e-6, 1e-3, 1.0};
  const double g = LabCalc::gramsFor(mConc->value() * concScale[mConcUnit->currentIndex()],
                                     mVol->value() * volScale[mVolUnit->currentIndex()], mMw->value());
  QString shown;
  if (g >= 1.0 || g == 0.0) shown = num(g) + " g";
  else if (g >= 1e-3) shown = num(g * 1e3) + " mg";
  else if (g >= 1e-6) shown = num(g * 1e6) + " µg";
  else shown = num(g * 1e9) + " ng";
  showRows(mOut, mRows, {{tr("Weigh"), shown}});
}

void LabCalcDialog::recalcOd() {
  showRows(odOut, odRows, {{tr("Cells"), num(LabCalc::cellsPerMl(od->value(), odFactor->value())) + tr(" per ml")}});
}

void LabCalcDialog::setSequence(const QString &seq) {
  QString clean;
  for (QChar c : seq) if (c.isLetter()) clean += c.toUpper();
  if (clean.isEmpty()) return;
  const bool rna = clean.contains(QLatin1Char('U')) && !clean.contains(QLatin1Char('T'));
  // Короткий участок — олигонуклеотид, длинный — продукт ПЦР или фрагмент.
  formCombo->setCurrentIndex(rna ? 2 : clean.size() <= 100 ? 0 : 1);
  seqEdit->setPlainText(clean);
  lengthSpin->setValue(clean.size());
  ligInsertLen->setValue(clean.size());
  tabs->setCurrentIndex(0);
  recalcAmount();
}

QString LabCalcDialog::resultsText() const {
  const Rows *sets[] = {&amountRows, &ligRows, &asmRows, &absRows, nullptr, &odRows};
  QStringList lines;
  lines << tabs->tabText(tabs->currentIndex()).replace(QStringLiteral("&&"), QStringLiteral("&"));
  auto add = [&lines](const Rows &rows) { for (const auto &[a, b] : rows) lines << a + QLatin1Char('\t') + b; };
  const int i = tabs->currentIndex();
  if (i == 4) { add(dRows); add(mRows); }
  else if (i >= 0 && i < 6 && sets[i]) add(*sets[i]);
  return lines.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

void LabCalcDialog::hideEvent(QHideEvent *event) {
  saveSettings();
  QDialog::hideEvent(event);
}

void LabCalcDialog::loadSettings() {
  std::unique_ptr<QSettings> st = AppPaths::settings();
  st->beginGroup(QStringLiteral("labCalc"));
  auto load = [&st](QDoubleSpinBox *s, const char *key) { s->setValue(st->value(QLatin1String(key), s->value()).toDouble()); };
  auto loadCombo = [&st](QComboBox *c, const char *key) {
    const int i = st->value(QLatin1String(key), c->currentIndex()).toInt();
    if (i >= 0 && i < c->count()) c->setCurrentIndex(i);
  };
  load(lengthSpin, "length");
  load(epsSpec, "epsSpec");
  load(amountValue, "amount");
  loadCombo(formCombo, "form");
  loadCombo(endCombo, "fivePrime");
  loadCombo(epsMode, "epsMode");
  loadCombo(amountUnit, "amountUnit");
  load(ligVectorNg, "ligVectorNg");
  load(ligVectorLen, "ligVectorLength");
  load(ligInsertLen, "ligInsertLength");
  load(ligRatio, "ligRatio");
  load(asmVectorPmol, "asmVectorPmol");
  load(asmRatio, "asmRatio");
  loadCombo(absType, "absType");
  load(absFactor, "absFactor");
  absFactor->setEnabled(absType->currentIndex() == 3);
  load(a260, "a260");
  load(a280, "a280");
  load(a230, "a230");
  load(absDilution, "absDilution");
  loadCombo(dUnknown, "dilUnknown");
  load(dC1, "dilC1");
  load(dV1, "dilV1");
  load(dC2, "dilC2");
  load(dV2, "dilV2");
  load(mConc, "molConc");
  loadCombo(mConcUnit, "molConcUnit");
  load(mVol, "molVol");
  loadCombo(mVolUnit, "molVolUnit");
  load(mMw, "molMw");
  load(od, "od600");
  load(odFactor, "od600Factor");
  // Фрагменты сборки: «имя<TAB>длина<TAB>нг/мкл<TAB>вектор».
  const QStringList frags = st->value(QStringLiteral("fragments")).toStringList();
  for (const QString &line : frags) {
    const QStringList f = line.split(QLatin1Char('\t'));
    if (f.size() == 4) addFragmentRow(f[0], f[1].toDouble(), f[2].toDouble(), f[3] == QLatin1String("1"));
  }
  if (asmTable->rowCount() == 0) {
    addFragmentRow(tr("Vector"), 5000, 100, true);
    addFragmentRow(tr("Insert %1").arg(1), 1000, 50, false);
  }
  tabs->setCurrentIndex(std::clamp(st->value(QStringLiteral("tab"), 0).toInt(), 0, tabs->count() - 1));
  st->endGroup();
}

void LabCalcDialog::saveSettings() const {
  std::unique_ptr<QSettings> st = AppPaths::settings();
  st->beginGroup(QStringLiteral("labCalc"));
  auto save = [&st](const QDoubleSpinBox *s, const char *key) { st->setValue(QLatin1String(key), s->value()); };
  auto saveCombo = [&st](const QComboBox *c, const char *key) { st->setValue(QLatin1String(key), c->currentIndex()); };
  save(lengthSpin, "length");
  save(epsSpec, "epsSpec");
  save(amountValue, "amount");
  saveCombo(formCombo, "form");
  saveCombo(endCombo, "fivePrime");
  saveCombo(epsMode, "epsMode");
  saveCombo(amountUnit, "amountUnit");
  save(ligVectorNg, "ligVectorNg");
  save(ligVectorLen, "ligVectorLength");
  save(ligInsertLen, "ligInsertLength");
  save(ligRatio, "ligRatio");
  save(asmVectorPmol, "asmVectorPmol");
  save(asmRatio, "asmRatio");
  saveCombo(absType, "absType");
  save(absFactor, "absFactor");
  save(a260, "a260");
  save(a280, "a280");
  save(a230, "a230");
  save(absDilution, "absDilution");
  saveCombo(dUnknown, "dilUnknown");
  save(dC1, "dilC1");
  save(dV1, "dilV1");
  save(dC2, "dilC2");
  save(dV2, "dilV2");
  save(mConc, "molConc");
  saveCombo(mConcUnit, "molConcUnit");
  save(mVol, "molVol");
  saveCombo(mVolUnit, "molVolUnit");
  save(mMw, "molMw");
  save(od, "od600");
  save(odFactor, "od600Factor");
  QStringList frags;
  for (int r = 0; r < asmTable->rowCount(); ++r) {
    auto text = [this, r](int c) { return asmTable->item(r, c) ? asmTable->item(r, c)->text() : QString(); };
    QString name = text(0);
    name.replace(QLatin1Char('\t'), QLatin1Char(' '));
    frags << QStringList({name, text(1), text(2),
                          asmTable->item(r, 3) && asmTable->item(r, 3)->checkState() == Qt::Checked ? "1" : "0"}).join(QLatin1Char('\t'));
  }
  st->setValue(QStringLiteral("fragments"), frags);
  st->setValue(QStringLiteral("tab"), tabs->currentIndex());
  st->endGroup();
}

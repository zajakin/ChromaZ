#include "orfstab.h"
#include "contigwidget.h"
#include "proteinprops.h"
#include <QApplication>
#include <QClipboard>
#include <QComboBox>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSaveFile>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {

constexpr int kSourceRole = Qt::UserRole + 1;   // 0 — референс, 1 — консенсус
constexpr int kIndexRole = Qt::UserRole + 2;    // номер ORF в списке ContigWidget::orfs(source)

class NumberItem : public QTableWidgetItem {
public:
  NumberItem(const QString &text, double key) : QTableWidgetItem(text) { setData(Qt::UserRole, key); }
  bool operator<(const QTableWidgetItem &other) const override {
    return data(Qt::UserRole).toDouble() < other.data(Qt::UserRole).toDouble();
  }
};

// Название ORF: для заголовков FASTA — всегда по-английски (содержимое файла), для окон — переведённое.
QString orfTitle(int source, const Orfs::Orf &o) {
  return QString("%1 ORF %2 %3..%4").arg(source == 0 ? "Ref" : "Cons", Orfs::frameName(o.frame)).arg(o.start + 1).arg(o.end);
}

QString orfDisplayTitle(int source, const Orfs::Orf &o) {
  return OrfsTab::tr("%1 ORF %2 %3..%4")
      .arg(source == 0 ? OrfsTab::tr("Ref") : OrfsTab::tr("Cons"), Orfs::frameName(o.frame))
      .arg(o.start + 1)
      .arg(o.end);
}

} // namespace

OrfsTab::OrfsTab(ContigWidget *c, QWidget *parent) : QWidget(parent), contig(c) {
  auto *layout = new QVBoxLayout(this);
  layout->setContentsMargins(4, 2, 4, 2);
  layout->setSpacing(2);
  auto *bar = new QHBoxLayout();
  bar->addWidget(new QLabel(tr("Min length:"), this));
  minLength = new QSpinBox(this);
  minLength->setRange(1, 100000);
  minLength->setSuffix(" aa");
  minLength->setToolTip(tr("Shortest ORF to list and to draw (amino acids, without the stop codon)"));
  bar->addWidget(minLength);
  bar->addWidget(new QLabel(tr(" Starts:"), this));
  starts = new QComboBox(this);
  starts->addItem("ATG", static_cast<int>(Orfs::StartMode::Atg));
  starts->addItem(tr("ATG + alternative"), static_cast<int>(Orfs::StartMode::AtgAndAlternative));
  starts->addItem(tr("Stop to stop"), static_cast<int>(Orfs::StartMode::StopToStop));
  starts->setToolTip(tr("Start codons: ATG; ATG and the alternative starts of the genetic code (toolbar «Code»); or any codon after a stop"));
  bar->addWidget(starts);
  summary = new QLabel(this);
  bar->addWidget(summary, 1);
  auto addButton = [&](const QString &text, const QString &tip, void (OrfsTab::*slot)()) {
    auto *b = new QPushButton(text, this);
    b->setToolTip(tip);
    connect(b, &QPushButton::clicked, this, slot);
    bar->addWidget(b);
  };
  addButton(tr("Copy Protein"), tr("Copy the protein of the selected ORF"), &OrfsTab::copyProtein);
  addButton(tr("Copy DNA"), tr("Copy the DNA of the selected ORF (5'→3' on its strand)"), &OrfsTab::copyDna);
  addButton(tr("Protein Properties..."), tr("Mass, composition and hydrophobicity of the selected ORF protein"), &OrfsTab::showProperties);
  addButton(tr("Export Proteins (FASTA)..."), tr("Save the proteins of all listed ORFs"), &OrfsTab::exportProteinsDialog);
  layout->addLayout(bar);

  table = new QTableWidget(this);
  table->setObjectName("OrfsTable");
  table->setColumnCount(8);
  table->setHorizontalHeaderLabels({tr("Sequence"), tr("Frame"), tr("Start"), tr("End"), tr("Strand"), tr("Length (aa)"), tr("Partial"), tr("Mass (kDa)")});
  table->horizontalHeaderItem(6)->setToolTip(tr("No stop codon before the end of the sequence"));
  table->setEditTriggers(QAbstractItemView::NoEditTriggers);
  table->setSelectionBehavior(QAbstractItemView::SelectRows);
  table->setSelectionMode(QAbstractItemView::SingleSelection);
  table->verticalHeader()->setVisible(false);
  table->horizontalHeader()->setStretchLastSection(true);
  table->setSortingEnabled(true);
  layout->addWidget(table, 1);

  connect(table, &QTableWidget::itemDoubleClicked, this, [this](QTableWidgetItem *) {
    int s, i;
    if (selectedOrf(s, i)) contig->selectOrf(s, i);
  });
  auto apply = [this]() {
    if (syncing) return;
    contig->setOrfSettings(minLength->value(), static_cast<Orfs::StartMode>(starts->currentData().toInt()));
    emit settingsChanged();
  };
  connect(minLength, &QSpinBox::valueChanged, this, apply);
  connect(starts, &QComboBox::currentIndexChanged, this, apply);
  syncSettings();
}

void OrfsTab::syncSettings() {
  syncing = true;
  minLength->setValue(contig->orfMinLength());
  starts->setCurrentIndex(starts->findData(static_cast<int>(contig->orfStartMode())));
  syncing = false;
}

void OrfsTab::markStale() {
  stale = true;
  if (isVisible()) populate();
}

void OrfsTab::showEvent(QShowEvent *event) {
  QWidget::showEvent(event);
  if (stale) populate();
}

void OrfsTab::populate() {
  stale = false;
  table->setSortingEnabled(false);
  table->clearContents();
  int rows = 0;
  const bool hasRef = !contig->orfSequence(0).isEmpty();
  const int table0 = contig->getTranslationTable();
  std::vector<std::pair<int, int>> list;   // (source, index)
  for (int s = hasRef ? 0 : 1; s < 2; ++s)
    for (int i = 0; i < static_cast<int>(contig->orfs(s).size()); ++i) list.push_back({s, i});
  table->setRowCount(static_cast<int>(list.size()));
  for (const auto &[s, i] : list) {
    const Orfs::Orf &o = contig->orfs(s)[static_cast<size_t>(i)];
    const QString protein = Orfs::orfProtein(contig->orfSequence(s), o, table0);
    const double kda = ProteinProps::molecularWeight(protein) / 1000.0;
    auto *src = new QTableWidgetItem(s == 0 ? (contig->hasUserReference() ? tr("Reference") : tr("Contig")) : tr("Consensus"));
    src->setData(kSourceRole, s);
    src->setData(kIndexRole, i);
    table->setItem(rows, 0, src);
    table->setItem(rows, 1, new NumberItem(Orfs::frameName(o.frame), o.frame));
    table->setItem(rows, 2, new NumberItem(QString::number(o.start + 1), o.start + 1));
    table->setItem(rows, 3, new NumberItem(QString::number(o.end), o.end));
    table->setItem(rows, 4, new QTableWidgetItem(o.reverse ? "−" : "+"));
    table->setItem(rows, 5, new NumberItem(QString::number(o.aaLength), o.aaLength));
    table->setItem(rows, 6, new QTableWidgetItem(o.hasStop ? QString() : tr("partial")));
    table->setItem(rows, 7, new NumberItem(QString::number(kda, 'f', 1), kda));
    ++rows;
  }
  table->setSortingEnabled(true);
  table->resizeColumnsToContents();
  int ref = 0, cons = 0;
  for (const auto &e : list) (e.first == 0 ? ref : cons)++;
  summary->setText(hasRef ? tr("  %n ORF(s) on the reference, %1 on the consensus", nullptr, ref).arg(cons)
                          : tr("  %n ORF(s) on the consensus", nullptr, cons));
}

bool OrfsTab::selectedOrf(int &source, int &index) const {
  const int row = table->currentRow();
  const QTableWidgetItem *it = row >= 0 ? table->item(row, 0) : nullptr;
  if (!it) return false;
  source = it->data(kSourceRole).toInt();
  index = it->data(kIndexRole).toInt();
  return index >= 0 && index < static_cast<int>(contig->orfs(source).size());
}

void OrfsTab::copyProtein() {
  int s, i;
  if (!selectedOrf(s, i)) return;
  QApplication::clipboard()->setText(Orfs::orfProtein(contig->orfSequence(s), contig->orfs(s)[static_cast<size_t>(i)], contig->getTranslationTable()));
}

void OrfsTab::copyDna() {
  int s, i;
  if (!selectedOrf(s, i)) return;
  QApplication::clipboard()->setText(Orfs::orfDna(contig->orfSequence(s), contig->orfs(s)[static_cast<size_t>(i)]));
}

void OrfsTab::showProperties() {
  int s, i;
  if (!selectedOrf(s, i)) return;
  const Orfs::Orf &o = contig->orfs(s)[static_cast<size_t>(i)];
  contig->showSequencePropertiesFor(Orfs::orfProtein(contig->orfSequence(s), o, contig->getTranslationTable()), true, orfDisplayTitle(s, o));
}

bool OrfsTab::exportProteins(const QString &path) const {
  QSaveFile f(path);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
  QString text;
  for (int s = contig->orfSequence(0).isEmpty() ? 1 : 0; s < 2; ++s)
    for (const Orfs::Orf &o : contig->orfs(s)) {
      const QString protein = Orfs::orfProtein(contig->orfSequence(s), o, contig->getTranslationTable());
      text += QString(">%1 %2 aa%3\n").arg(QString(orfTitle(s, o)).replace(' ', '_')).arg(o.aaLength).arg(o.hasStop ? "" : " partial");
      for (int k = 0; k < protein.size(); k += 60) text += protein.mid(k, 60) + "\n";
    }
  return f.write(text.toUtf8()) >= 0 && f.commit();
}

void OrfsTab::exportProteinsDialog() {
  const QString path = QFileDialog::getSaveFileName(this, tr("Export ORF Proteins"), "orf_proteins.fasta", "FASTA (*.fasta *.fa *.faa)");
  if (path.isEmpty()) return;
  if (!exportProteins(path)) QMessageBox::warning(this, tr("Export ORF Proteins"), tr("The file could not be written:\n%1").arg(path));
}

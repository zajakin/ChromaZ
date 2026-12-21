#include "primerstab.h"
#include "contigwidget.h"
#include <QApplication>
#include <QClipboard>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFile>
#include <QFileDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSaveFile>
#include <QTableWidget>
#include <QVBoxLayout>
#include <cmath>
#include <set>

namespace {

constexpr int kPrimerRole = Qt::UserRole + 1;   // номер праймера в библиотеке

class NumberItem : public QTableWidgetItem {
public:
  NumberItem(const QString &text, double key) : QTableWidgetItem(text) { setData(Qt::UserRole, key); }
  bool operator<(const QTableWidgetItem &other) const override {
    return data(Qt::UserRole).toDouble() < other.data(Qt::UserRole).toDouble();
  }
};

double gcPercent(const QString &seq) {
  int gc = 0;
  for (QChar c : seq) if (c == QLatin1Char('G') || c == QLatin1Char('C') || c == QLatin1Char('S')) ++gc;
  return seq.isEmpty() ? 0.0 : 100.0 * gc / seq.size();
}

} // namespace

PrimersTab::PrimersTab(ContigWidget *c, QWidget *parent) : QWidget(parent), contig(c) {
  auto *layout = new QVBoxLayout(this);
  layout->setContentsMargins(4, 2, 4, 2);
  layout->setSpacing(2);
  buttons = new QHBoxLayout();
  summary = new QLabel(this);
  buttons->addWidget(summary, 1);
  auto addButton = [&](const QString &text, const QString &tip, void (PrimersTab::*slot)()) {
    auto *b = new QPushButton(text, this);
    b->setToolTip(tip);
    connect(b, &QPushButton::clicked, this, slot);
    buttons->addWidget(b);
  };
  addButton(tr("Add..."), tr("Add a primer by name and sequence"), &PrimersTab::addPrimerDialog);
  addButton(tr("Paste"), tr("Add primers from the clipboard: lines «name<TAB>sequence» or FASTA"), &PrimersTab::pasteFromClipboard);
  addButton(tr("Import FASTA..."), tr("Add primers from a FASTA file"), &PrimersTab::importFastaDialog);
  addButton(tr("Export FASTA..."), tr("Save the selected primers (or all) as FASTA"), &PrimersTab::exportFastaDialog);
  addButton(tr("Remove"), tr("Remove the selected own primers (built-in primers can only be hidden)"), &PrimersTab::removeSelected);
  layout->addLayout(buttons);

  table = new QTableWidget(this);
  table->setObjectName("PrimersTable");
  table->setColumnCount(9);
  table->setHorizontalHeaderLabels({tr("Show"), tr("Name"), tr("Sequence (5'→3')"), tr("Length"), tr("Tm °C"), tr("GC %"), tr("Sites (Ref)"), tr("Sites (Cons)"), tr("Note")});
  table->horizontalHeaderItem(0)->setToolTip(tr("Show the binding sites in the «Primer sites» row and use the primer for vector "
                                                "trimming (the Primer3 check uses the selected rows instead)"));
  for (int c : {6, 7})
    table->horizontalHeaderItem(c)->setToolTip(tr("Binding sites: + forward and − reverse strand, positions from 1 (up to 2 "
                                                  "mismatches, the last 8 bases exact); double-click a row to show its first site"));
  table->horizontalHeaderItem(4)->setToolTip(tr("Nearest-neighbor Tm with the «Tm conditions» (🎯 Primers menu)"));
  table->setEditTriggers(QAbstractItemView::NoEditTriggers);
  table->setSelectionBehavior(QAbstractItemView::SelectRows);
  table->verticalHeader()->setVisible(false);
  table->horizontalHeader()->setStretchLastSection(true);
  table->setSortingEnabled(true);
  layout->addWidget(table, 1);
  connect(table, &QTableWidget::itemChanged, this, &PrimersTab::onItemChanged);
  // Двойной щелчок: первый сайт праймера (на консенсусе, без него — на референсе) в выравнивании.
  connect(table, &QTableWidget::itemDoubleClicked, this, [this](QTableWidgetItem *item) {
    if (!item || item->column() == 0) return;
    const QTableWidgetItem *first = table->item(item->row(), 0);
    if (!first) return;
    const int idx = first->data(kPrimerRole).toInt();
    int src = item->column() == 6 ? 0 : 1;
    std::vector<PrimerSite> sites = contig->primerSitesOf(idx, src);
    if (sites.empty()) sites = contig->primerSitesOf(idx, src = 1 - src);
    if (sites.empty()) return;
    const int c0 = contig->templateColumn(src, sites.front().start), c1 = contig->templateColumn(src, sites.front().end - 1);
    if (c0 >= 0 && c1 >= c0) contig->showConsensusRange(c0, c1);
  });
}

void PrimersTab::markStale() {
  stale = true;
  if (isVisible()) populate();
}

void PrimersTab::showEvent(QShowEvent *event) {
  QWidget::showEvent(event);
  if (stale) populate();
}

void PrimersTab::populate() {
  stale = false;
  populating = true;
  const std::vector<Primer> &lib = contig->primers();
  table->setSortingEnabled(false);
  table->clearContents();
  table->setRowCount(static_cast<int>(lib.size()));
  int shown = 0;
  for (int r = 0; r < static_cast<int>(lib.size()); ++r) {
    const Primer &p = lib[static_cast<size_t>(r)];
    auto *show = new NumberItem(QString(), p.show ? 1 : 0);
    show->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable);
    show->setCheckState(p.show ? Qt::Checked : Qt::Unchecked);
    show->setData(kPrimerRole, r);
    table->setItem(r, 0, show);
    auto *name = new QTableWidgetItem(p.name);
    if (p.builtIn) name->setToolTip(tr("Built-in primer (Addgene sequencing primers list): can be hidden, not removed"));
    if (p.sessionOnly) name->setToolTip(tr("Added for this session (--primers): not saved"));
    table->setItem(r, 1, name);
    table->setItem(r, 2, new QTableWidgetItem(p.seq));
    table->setItem(r, 3, new NumberItem(QString::number(p.seq.size()), p.seq.size()));
    const double tm = contig->primerTm(r);
    table->setItem(r, 4, new NumberItem(std::isnan(tm) ? QStringLiteral("–") : QString::number(tm, 'f', 1), std::isnan(tm) ? -1 : tm));
    const double gc = gcPercent(p.seq);
    table->setItem(r, 5, new NumberItem(QString::number(gc, 'f', 0), gc));
    for (int src = 0; src < 2; ++src) {
      const bool hasTemplate = !contig->templateSequence(src).isEmpty();
      const std::vector<PrimerSite> sites = contig->primerSitesOf(r, src);
      const int n = hasTemplate ? static_cast<int>(sites.size()) : -1;
      QString text = QStringLiteral("–");
      if (n == 0) text = QStringLiteral("0");
      else if (n > 0) text = QString("%1: %2").arg(n).arg(Primers::sitesLabel(sites, 2));
      auto *item = new NumberItem(text, n);
      if (n > 0) {
        QStringList lines;
        for (const PrimerSite &site : sites)
          lines << tr("%1 (%2 strand), %n mismatch(es)", nullptr, static_cast<int>(site.mismatches.size()))
                       .arg(Primers::siteLabel(site), site.reverse ? tr("reverse") : tr("forward"));
        item->setToolTip(lines.join(QLatin1Char('\n')));
      }
      table->setItem(r, 6 + src, item);
    }
    QString note = p.note;
    if (p.builtIn) note = note.isEmpty() ? tr("built-in") : tr("built-in: %1").arg(note);
    if (p.sessionOnly) note = tr("this session: %1").arg(note);
    table->setItem(r, 8, new QTableWidgetItem(note));
    if (p.show) ++shown;
  }
  table->setSortingEnabled(true);
  table->resizeColumnsToContents();
  summary->setText(tr("%n primer(s), %1 shown", nullptr, static_cast<int>(lib.size())).arg(shown));
  populating = false;
}

void PrimersTab::onItemChanged(QTableWidgetItem *item) {
  if (populating || item->column() != 0) return;
  const int i = item->data(kPrimerRole).toInt();
  std::vector<Primer> lib = contig->primers();
  if (i < 0 || i >= static_cast<int>(lib.size())) return;
  const bool show = item->checkState() == Qt::Checked;
  if (lib[static_cast<size_t>(i)].show == show) return;
  lib[static_cast<size_t>(i)].show = show;
  contig->setPrimers(std::move(lib));   // primersChanged → вкладка устаревает и заполняется заново
}

std::vector<int> PrimersTab::selectedPrimers() const {
  std::set<int> rows;
  if (table->selectionModel())
    for (const QModelIndex &ix : table->selectionModel()->selectedRows()) rows.insert(ix.row());
  std::vector<int> out;
  for (int r : rows) if (const QTableWidgetItem *it = table->item(r, 0)) out.push_back(it->data(kPrimerRole).toInt());
  return out;
}

int PrimersTab::addPrimers(std::vector<Primer> list) {
  std::vector<Primer> lib = contig->primers();
  int added = 0;
  for (Primer &p : list) {
    p.seq = Primers::clean(p.seq);
    if (p.name.isEmpty() || !Primers::isValidSequence(p.seq)) continue;
    bool dup = false;
    for (const Primer &q : lib) if (q.name == p.name && q.seq == p.seq) dup = true;
    if (dup) continue;
    p.builtIn = false;
    lib.push_back(std::move(p));
    ++added;
  }
  if (added > 0) contig->setPrimers(std::move(lib));
  return added;
}

void PrimersTab::addPrimerDialog() {
  QDialog dlg(this);
  dlg.setWindowTitle(tr("Add Primer"));
  auto *form = new QFormLayout(&dlg);
  auto *name = new QLineEdit(&dlg);
  auto *seq = new QLineEdit(&dlg);
  seq->setPlaceholderText(tr("5'→3', IUPAC codes allowed"));
  auto *note = new QLineEdit(&dlg);
  form->addRow(tr("Name:"), name);
  form->addRow(tr("Sequence:"), seq);
  form->addRow(tr("Note:"), note);
  auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
  form->addRow(box);
  connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
  connect(box, &QDialogButtonBox::accepted, &dlg, [&]() {
    if (name->text().trimmed().isEmpty() || !Primers::isValidSequence(Primers::clean(seq->text()))) {
      QMessageBox::warning(&dlg, tr("Add Primer"), tr("Enter a name and a sequence of IUPAC nucleotide codes (A C G T R Y S W K M B D H V N)."));
      return;
    }
    dlg.accept();
  });
  if (dlg.exec() != QDialog::Accepted) return;
  Primer p;
  p.name = name->text().trimmed();
  p.seq = Primers::clean(seq->text());
  p.note = note->text().trimmed();
  if (addPrimers({p}) == 0) QMessageBox::information(this, tr("Add Primer"), tr("This primer is already in the library."));
}

void PrimersTab::pasteFromClipboard() {
  const std::vector<Primer> list = Primers::parseText(QApplication::clipboard()->text());
  if (list.empty()) {
    QMessageBox::information(this, tr("Paste Primers"), tr("The clipboard has no primers: expected lines «name<TAB>sequence» or FASTA."));
    return;
  }
  const int added = addPrimers(list);
  summary->setText(summary->text() + tr(" · %1 pasted").arg(added));
}

void PrimersTab::importFastaDialog() {
  const QString path = QFileDialog::getOpenFileName(this, tr("Import Primers"), QString(), tr("FASTA (*.fasta *.fa *.fas *.txt);;All Files (*)"));
  if (path.isEmpty()) return;
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
    QMessageBox::warning(this, tr("Import Primers"), tr("The file could not be read:\n") + path);
    return;
  }
  const std::vector<Primer> list = Primers::parseText(QString::fromUtf8(f.readAll()));
  if (list.empty()) { QMessageBox::information(this, tr("Import Primers"), tr("No primers were found in the file.")); return; }
  const int added = addPrimers(list);
  QMessageBox::information(this, tr("Import Primers"), tr("%1 of %2 primers added (the others are already in the library).").arg(added).arg(list.size()));
}

void PrimersTab::exportFastaDialog() {
  std::vector<int> sel = selectedPrimers();
  const std::vector<Primer> &lib = contig->primers();
  std::vector<Primer> list;
  if (sel.empty()) list = lib;
  else for (int i : sel) if (i >= 0 && i < static_cast<int>(lib.size())) list.push_back(lib[static_cast<size_t>(i)]);
  const QString path = QFileDialog::getSaveFileName(this, tr("Export Primers"), "primers.fasta", "FASTA (*.fasta *.fa)");
  if (path.isEmpty()) return;
  QSaveFile f(path);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Text) || f.write(Primers::toFasta(list).toUtf8()) < 0 || !f.commit())
    QMessageBox::warning(this, tr("Export Primers"), tr("The file could not be written:\n") + path);
}

void PrimersTab::removeSelected() {
  const std::vector<int> sel = selectedPrimers();
  if (sel.empty()) return;
  std::vector<Primer> lib = contig->primers();
  std::set<int> drop;
  int builtIn = 0;
  for (int i : sel) {
    if (i < 0 || i >= static_cast<int>(lib.size())) continue;
    if (lib[static_cast<size_t>(i)].builtIn) ++builtIn;
    else drop.insert(i);
  }
  if (!drop.empty()) {
    std::vector<Primer> kept;
    for (int i = 0; i < static_cast<int>(lib.size()); ++i) if (!drop.count(i)) kept.push_back(lib[static_cast<size_t>(i)]);
    contig->setPrimers(std::move(kept));
  }
  if (builtIn > 0)
    QMessageBox::information(this, tr("Remove Primers"), tr("Built-in primers cannot be removed; untick «Show» to hide them."));
}

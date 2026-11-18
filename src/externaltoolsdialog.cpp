#include "externaltoolsdialog.h"
#include <QDialogButtonBox>
#include <QDir>
#include <QFileDialog>
#include <QFrame>
#include <QGridLayout>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

ExternalToolsDialog::ExternalToolsDialog(const QMap<QString, QString> &d, const QString &focusId, QWidget *parent)
    : QDialog(parent), dirs(d) {
  setWindowTitle("External Tools");
  auto *layout = new QVBoxLayout(this);
  auto *intro = new QLabel("ChromaZ can run these programs, but does not include them: they are separate "
                           "third-party software under their own licences.", this);
  intro->setWordWrap(true);
  layout->addWidget(intro);

  auto *grid = new QGridLayout;
  grid->setHorizontalSpacing(12);
  grid->setColumnStretch(2, 1);
  int gridRow = 0;
  for (ExternalTools::Tool tool : ExternalTools::supported()) {
    const ExternalTools::Info &inf = ExternalTools::info(tool);
    const bool focused = inf.id == focusId;
    if (gridRow > 0) {
      auto *line = new QFrame(this);
      line->setFrameShape(QFrame::HLine);
      line->setFrameShadow(QFrame::Sunken);
      grid->addWidget(line, gridRow++, 0, 1, 4);
    }
    auto *name = new QLabel(QString("<b>%1</b><br><small>%2 · <a href=\"%3\">home page</a></small>")
                                .arg(inf.name, inf.license, inf.homepage), this);
    name->setOpenExternalLinks(true);
    if (focused) {
      // Программа нужна для выбранного алгоритма — строка выделена.
      name->setAutoFillBackground(true);
      QPalette pal = name->palette();
      pal.setColor(QPalette::Window, QColor(255, 243, 205));
      name->setPalette(pal);
    }
    grid->addWidget(name, gridRow, 0);

    Row row{tool, new QLabel(this), new QLabel(this), new QPushButton("Reset", this)};
    row.path->setTextInteractionFlags(Qt::TextSelectableByMouse);
    row.path->setMinimumWidth(140);   // путь — одной строкой, колонка растягивается
    grid->addWidget(row.status, gridRow, 1);
    grid->addWidget(row.path, gridRow, 2);

    auto *buttons = new QHBoxLayout;
    auto *browseBtn = new QPushButton("Browse...", this);
    browseBtn->setToolTip(QString("Choose the folder that contains %1").arg(inf.files));
    row.reset->setToolTip("Forget the chosen folder and search the usual places again");
    buttons->addWidget(browseBtn);
    buttons->addWidget(row.reset);
    grid->addLayout(buttons, gridRow, 3);
    ++gridRow;

#if defined(Q_OS_WIN)
    const QString hint = QString("Download the Windows version from the <a href=\"%1\">home page</a> and choose its "
                                 "folder with Browse.").arg(inf.homepage);
#elif defined(Q_OS_MACOS)
    const QString hint = QString("Install with Homebrew: <code>%1</code>").arg(inf.brewHint);
#else
    const QString hint = QString("Install with the package manager: <code>%1</code>").arg(inf.aptHint);
#endif
    auto *hintLabel = new QLabel(hint, this);
    hintLabel->setOpenExternalLinks(true);
    hintLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    grid->addWidget(hintLabel, gridRow++, 1, 1, 3);

    const size_t i = rows.size();
    rows.push_back(row);
    connect(browseBtn, &QPushButton::clicked, this, [this, i]() { browse(i); });
    connect(row.reset, &QPushButton::clicked, this, [this, i]() {
      dirs.remove(ExternalTools::info(rows[i].tool).id);
      refreshRow(i);
    });
    if (focused) {
      auto *note = new QLabel(QString("<b>%1 is needed for the selected alignment algorithm.</b>").arg(inf.name), this);
      note->setWordWrap(true);
      layout->addWidget(note);
    }
  }
  layout->addLayout(grid);

  auto *box = new QDialogButtonBox(QDialogButtonBox::Close, this);
  connect(box, &QDialogButtonBox::rejected, this, &QDialog::accept);
  layout->addWidget(box);

  for (size_t i = 0; i < rows.size(); ++i) refreshRow(i);
}

void ExternalToolsDialog::refreshRow(size_t i) {
  Row &row = rows[i];
  const ExternalTools::Info &inf = ExternalTools::info(row.tool);
  const QString chosen = dirs.value(inf.id);
  QGuiApplication::setOverrideCursor(Qt::WaitCursor);   // версия — запуск программы
  const ExternalTools::Located where = ExternalTools::locate(row.tool, chosen);
  const QString ver = ExternalTools::version(row.tool, where);
  QGuiApplication::restoreOverrideCursor();
  if (where.found) {
    row.status->setText(QString("<span style=\"color:#2e7d32\">✔ Installed%1</span>")
                            .arg(ver.isEmpty() ? QString() : QStringLiteral(" — version ") + ver.toHtmlEscaped()));
    row.path->setText(QDir::toNativeSeparators(where.dir));
  } else {
    row.status->setText(QStringLiteral("<span style=\"color:#c62828\">✖ Not found</span>"));
    row.path->setText(QString("%1 not found").arg(inf.files));
  }
  row.reset->setEnabled(!chosen.isEmpty());
}

void ExternalToolsDialog::browse(size_t i) {
  const ExternalTools::Info &inf = ExternalTools::info(rows[i].tool);
  const QString dir = QFileDialog::getExistingDirectory(this, QString("Folder with %1").arg(inf.name), dirs.value(inf.id));
  if (dir.isEmpty()) return;
  const ExternalTools::Located where = ExternalTools::locate(rows[i].tool, dir);
  if (!where.found || QDir(where.dir) != QDir(dir)) {
    QMessageBox::warning(this, "External Tools",
                         QString("%1 not found in %2.").arg(inf.files, QDir::toNativeSeparators(dir)));
    return;
  }
  dirs[inf.id] = dir;
  refreshRow(i);
}

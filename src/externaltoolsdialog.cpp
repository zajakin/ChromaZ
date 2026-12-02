#include "externaltoolsdialog.h"
#include <QDialogButtonBox>
#include <QDir>
#include <QEventLoop>
#include <QFileDialog>
#include <QFrame>
#include <QGridLayout>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QProgressDialog>
#include <QPushButton>
#include <QThread>
#include <QVBoxLayout>
#include <atomic>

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
    const size_t i = rows.size();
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

    if (ExternalTools::canDownload(tool)) {
      // Windows: архив по кнопке — официальный или собранный проектом ChromaZ из неизменённых
      // исходников (с подтверждением и проверкой SHA-256).
      const ExternalTools::Download &dl = inf.windows;
      auto *downloadBtn = new QPushButton(QString("⬇ Download %1...").arg(inf.name), this);
      downloadBtn->setToolTip(QString("Download %1 (about %2 MB) and keep %3")
                                  .arg(ExternalTools::downloadWhat(tool)).arg(dl.approxBytes / (1024 * 1024))
                                  .arg(ExternalTools::keptItems(dl, false)));
      grid->addWidget(downloadBtn, gridRow, 1);
      auto *note = new QLabel(QString("%1, about %2 MB").arg(ExternalTools::downloadWhat(tool, true))
                                  .arg(dl.approxBytes / (1024 * 1024)), this);
      grid->addWidget(note, gridRow++, 2, 1, 2);
      connect(downloadBtn, &QPushButton::clicked, this, [this, i]() { download(i); });
    } else {
#if defined(Q_OS_WIN)
      // Сборка для Windows ещё не опубликована (нет хэша) — ссылка на страницу программы.
      const QString hint = !inf.windows.url.isEmpty()
          ? QString("A Windows build will be offered here by a later version of ChromaZ. If you already have %1, "
                    "choose its folder with Browse (<a href=\"%2\">home page</a>).").arg(inf.files, inf.homepage)
          : QString("Download the Windows version from the <a href=\"%1\">home page</a> and choose its "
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
    }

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
  const QString problem = where.found ? ExternalTools::versionProblem(row.tool, ver) : QString();
  if (where.found && !problem.isEmpty()) {
    row.status->setText(QString("<span style=\"color:#e65100\">⚠ Version %1: %2</span>")
                            .arg(ver.isEmpty() ? QStringLiteral("unknown") : ver.toHtmlEscaped(), problem.toHtmlEscaped()));
    row.path->setText(QDir::toNativeSeparators(where.dir));
  } else if (where.found) {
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

void ExternalToolsDialog::download(size_t i) {
  const ExternalTools::Info &inf = ExternalTools::info(rows[i].tool);
  const ExternalTools::Download &dl = inf.windows;
  const QString target = ExternalTools::installDir(rows[i].tool);

  // Подтверждение: что скачивается, откуда, лицензия и что это сторонняя программа.
  QMessageBox ask(QMessageBox::Question, QString("Download %1").arg(inf.name),
                  QString("Download %1?").arg(ExternalTools::downloadWhat(rows[i].tool)), QMessageBox::NoButton, this);
  ask.setInformativeText(QString("About %1 MB from\n%2\n\n%3 is third-party software, not part of ChromaZ, "
                                 "licensed under %4. Only %5 will be kept, in\n%6")
                             .arg(dl.approxBytes / (1024 * 1024))
                             .arg(dl.url, inf.name, inf.license, ExternalTools::keptItems(dl, true),
                                  QDir::toNativeSeparators(target)));
  QPushButton *go = ask.addButton("Download", QMessageBox::AcceptRole);
  ask.addButton(QMessageBox::Cancel);
  ask.exec();
  if (ask.clickedButton() != go) return;

  std::atomic<bool> cancel{false};
  QString error;
  bool ok = false;
  QProgressDialog progress(QString("Downloading %1…").arg(inf.name), "Cancel", 0, 0, this);
  progress.setWindowTitle(QString("Download %1").arg(inf.name));
  progress.setWindowModality(Qt::WindowModal);
  progress.setMinimumDuration(0);
  progress.setAutoClose(false);
  progress.setAutoReset(false);
  QThread *worker = QThread::create([&]() {
    ok = ExternalTools::install(inf.name, dl, target, ExternalTools::systemPrograms(), cancel,
                                [&progress](const QString &stage) {
                                  QMetaObject::invokeMethod(&progress, [&progress, stage]() { progress.setLabelText(stage); },
                                                            Qt::QueuedConnection);
                                },
                                &error);
  });
  QEventLoop loop;
  connect(worker, &QThread::finished, &loop, &QEventLoop::quit);
  connect(&progress, &QProgressDialog::canceled, &loop, [&]() {
    cancel = true;
    progress.setLabelText("Cancelling…");
  });
  worker->start();
  progress.show();
  loop.exec();
  worker->wait();
  delete worker;
  progress.close();

  if (cancel.load()) { refreshRow(i); return; }
  if (!ok) {
    QMessageBox::warning(this, QString("Download %1").arg(inf.name), error);
    refreshRow(i);
    return;
  }
  dirs.remove(inf.id);   // скачанная программа находится сама: каталог загрузки — в порядке поиска
  refreshRow(i);
  QMessageBox::information(this, QString("Download %1").arg(inf.name),
                           QString("%1 %2 is installed in\n%3").arg(inf.name, dl.version, QDir::toNativeSeparators(target)));
}

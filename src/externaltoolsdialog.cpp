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
#include <algorithm>
#include <atomic>

ExternalToolsDialog::ExternalToolsDialog(const QMap<QString, QString> &d, const QString &focusId, QWidget *parent)
    : QDialog(parent), dirs(d) {
  setWindowTitle(tr("External Tools"));
  auto *layout = new QVBoxLayout(this);
  auto *intro = new QLabel(tr("ChromaZ can run these programs, but does not include them: they are separate "
                           "third-party software under their own licences."), this);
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
    auto *name = new QLabel(tr("<b>%1</b><br><small>%2 · <a href=\"%3\">home page</a></small>")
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

    Row row{tool, new QLabel(this), new QLabel(this), new QPushButton(tr("Reset"), this)};
    row.path->setTextInteractionFlags(Qt::TextSelectableByMouse);
    row.path->setMinimumWidth(140);   // путь — одной строкой, колонка растягивается
    grid->addWidget(row.status, gridRow, 1);
    grid->addWidget(row.path, gridRow, 2);

    auto *buttons = new QHBoxLayout;
    auto *browseBtn = new QPushButton(tr("Browse..."), this);
    browseBtn->setToolTip(tr("Choose the folder that contains %1").arg(inf.files));
    row.reset->setToolTip(tr("Forget the chosen folder and search the usual places again"));
    buttons->addWidget(browseBtn);
    buttons->addWidget(row.reset);
    grid->addLayout(buttons, gridRow, 3);
    ++gridRow;

    // Команда установки — одной строкой.
    [[maybe_unused]] const QString brew = QStringLiteral("<nobr>%1</nobr>").arg(inf.brewHint);
    [[maybe_unused]] const QString apt = QStringLiteral("<nobr>%1</nobr>").arg(inf.aptHint);
    // Плагин: сборка из неизменённых исходников (проект ChromaZ-plugins) по кнопке, с подтверждением и
    // проверкой SHA-256; рядом — обычная установка через менеджер пакетов.
#if defined(Q_OS_WIN)
    const QString hint = tr("Built by the ChromaZ-plugins project from the unmodified sources, unpacked into the "
                            "ChromaZ data folder. Or choose the folder that contains %1 with Browse.").arg(inf.files);
#elif defined(Q_OS_MACOS)
    const QString hint = ExternalTools::canDownload()
        ? tr("Built by the ChromaZ-plugins project from the unmodified sources. Or install with Homebrew: "
             "<code>%1</code>").arg(brew)
        : tr("Install with Homebrew: <code>%1</code>").arg(brew);
#else
    const QString hint = ExternalTools::canDownload()
        ? tr("Built by the ChromaZ-plugins project from the unmodified sources. Or install with the package "
             "manager: <code>%1</code>").arg(apt)
        : tr("Install with the package manager: <code>%1</code>").arg(apt);
#endif
    int hintColumn = 1;
    if (ExternalTools::canDownload()) {
      auto *downloadBtn = new QPushButton(tr("⬇ Download %1...").arg(inf.name), this);
      downloadBtn->setToolTip(tr("Download the %1 plugin for this system from the ChromaZ-plugins project and "
                                 "unpack it into\n%2").arg(inf.name, QDir::toNativeSeparators(ExternalTools::installDir(tool))));
      grid->addWidget(downloadBtn, gridRow, 1);
      connect(downloadBtn, &QPushButton::clicked, this, [this, i]() { download(i); });
      hintColumn = 2;
    }
    auto *hintLabel = new QLabel(hint, this);
    hintLabel->setWordWrap(true);
    hintLabel->setMinimumWidth(360);
    hintLabel->setOpenExternalLinks(true);
    hintLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    grid->addWidget(hintLabel, gridRow++, hintColumn, 1, 4 - hintColumn);

    rows.push_back(row);
    connect(browseBtn, &QPushButton::clicked, this, [this, i]() { browse(i); });
    connect(row.reset, &QPushButton::clicked, this, [this, i]() {
      dirs.remove(ExternalTools::info(rows[i].tool).id);
      refreshRow(i);
    });
    if (focused) {
      auto *note = new QLabel(tr("<b>%1 is needed for the selected alignment algorithm.</b>").arg(inf.name), this);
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
    row.status->setText(tr("<span style=\"color:#e65100\">⚠ Version %1: %2</span>")
                            .arg(ver.isEmpty() ? tr("unknown") : ver.toHtmlEscaped(), problem.toHtmlEscaped()));
    row.path->setText(QDir::toNativeSeparators(where.dir));
  } else if (where.found) {
    row.status->setText(tr("<span style=\"color:#2e7d32\">✔ Installed%1</span>")
                            .arg(ver.isEmpty() ? QString() : tr(" — version %1").arg(ver.toHtmlEscaped())));
    row.path->setText(QDir::toNativeSeparators(where.dir));
  } else {
    row.status->setText(tr("<span style=\"color:#c62828\">✖ Not found</span>"));
    row.path->setText(tr("%1 not found").arg(inf.files));
  }
  row.reset->setEnabled(!chosen.isEmpty());
}

void ExternalToolsDialog::browse(size_t i) {
  const ExternalTools::Info &inf = ExternalTools::info(rows[i].tool);
  const QString dir = QFileDialog::getExistingDirectory(this, tr("Folder with %1").arg(inf.name), dirs.value(inf.id));
  if (dir.isEmpty()) return;
  const ExternalTools::Located where = ExternalTools::locate(rows[i].tool, dir);
  if (!where.found || QDir(where.dir) != QDir(dir)) {
    QMessageBox::warning(this, tr("External Tools"),
                         tr("%1 not found in %2.").arg(inf.files, QDir::toNativeSeparators(dir)));
    return;
  }
  dirs[inf.id] = dir;
  refreshRow(i);
}

// Задача в рабочем потоке с окном хода и кнопкой отмены; true — задача вернула true.
bool ExternalToolsDialog::runWithProgress(const QString &title, const QString &label,
                                          const std::function<bool(const std::atomic<bool> &,
                                                                   const std::function<void(const QString &)> &)> &task,
                                          bool *cancelled) {
  std::atomic<bool> cancel{false};
  bool ok = false;
  QProgressDialog progress(label, tr("Cancel"), 0, 0, this);
  progress.setWindowTitle(title);
  progress.setWindowModality(Qt::WindowModal);
  progress.setMinimumDuration(0);
  progress.setAutoClose(false);
  progress.setAutoReset(false);
  QThread *worker = QThread::create([&]() {
    ok = task(cancel, [&progress](const QString &stage) {
      QMetaObject::invokeMethod(&progress, [&progress, stage]() { progress.setLabelText(stage); }, Qt::QueuedConnection);
    });
  });
  QEventLoop loop;
  connect(worker, &QThread::finished, &loop, &QEventLoop::quit);
  connect(&progress, &QProgressDialog::canceled, &loop, [&]() {
    cancel = true;
    progress.setLabelText(tr("Cancelling…"));
  });
  worker->start();
  progress.show();
  loop.exec();
  worker->wait();
  delete worker;
  progress.close();
  if (cancelled) *cancelled = cancel.load();
  return ok && !cancel.load();
}

void ExternalToolsDialog::download(size_t i) {
  const ExternalTools::Tool tool = rows[i].tool;
  const ExternalTools::Info &inf = ExternalTools::info(tool);
  const QString target = ExternalTools::installDir(tool);
  const QString title = tr("Download %1").arg(inf.name);
  const ExternalTools::Programs programs = ExternalTools::systemPrograms();

  // 1. Список плагинов последнего выпуска: версия, размер и хэш пакета.
  QByteArray json;
  QString error;
  bool cancelled = false;
  if (!runWithProgress(title, tr("Looking for the latest %1 plugin…").arg(inf.name),
                       [&](const std::atomic<bool> &cancel, const std::function<void(const QString &)> &) {
                         return ExternalTools::fetchManifest(programs, cancel, &json, &error);
                       }, &cancelled)) {
    if (!cancelled) QMessageBox::warning(this, title, error);
    return;
  }
  ExternalTools::Package pkg;
  if (!ExternalTools::parseManifest(json, tool, ExternalTools::platformKey(), &pkg, &error)) {
    QMessageBox::warning(this, title, error);
    return;
  }

  // 2. Подтверждение: что скачивается, откуда, лицензия и что это сторонняя программа.
  const QString mb = QString::number(std::max(0.1, pkg.size / (1024.0 * 1024.0)), 'f', 1);
  QMessageBox ask(QMessageBox::Question, title, tr("Download %1 %2 (%3 MB)?").arg(inf.name, pkg.version, mb),
                  QMessageBox::NoButton, this);
  ask.setInformativeText(tr("From\n%1\n\n%2 is third-party software, not part of ChromaZ, licensed under %3. "
                            "This build was made by the ChromaZ-plugins project from the unmodified sources, which are "
                            "published in the same release. It will be put into\n%4")
                             .arg(pkg.url, inf.name, pkg.license.isEmpty() ? inf.license : pkg.license,
                                  QDir::toNativeSeparators(target)));
  QPushButton *go = ask.addButton(tr("Download"), QMessageBox::AcceptRole);
  ask.addButton(QMessageBox::Cancel);
  ask.exec();
  if (ask.clickedButton() != go) return;

  // 3. Загрузка, проверка SHA-256, распаковка.
  const bool ok = runWithProgress(title, tr("Downloading %1…").arg(inf.name),
                                  [&](const std::atomic<bool> &cancel, const std::function<void(const QString &)> &stage) {
                                    return ExternalTools::install(tool, pkg, target, programs, cancel, stage, &error);
                                  }, &cancelled);
  if (cancelled) { refreshRow(i); return; }
  if (!ok) {
    QMessageBox::warning(this, title, error);
    refreshRow(i);
    return;
  }
  dirs.remove(inf.id);   // скачанная программа находится сама: каталог загрузки — в порядке поиска
  refreshRow(i);
  QMessageBox::information(this, title, tr("%1 %2 is installed in\n%3").arg(inf.name, pkg.version, QDir::toNativeSeparators(target)));
}

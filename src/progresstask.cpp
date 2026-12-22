#include "progresstask.h"
#include <QCoreApplication>
#include <QEventLoop>
#include <QProgressDialog>
#include <QThread>

namespace ProgressTask {

bool run(QWidget *parent, const QString &title, const QString &label, const QString &cancelText,
         const QString &cancellingText, const Task &task, bool *cancelled) {
  std::atomic<bool> cancel{false};
  bool ok = false;
  QProgressDialog progress(label, cancelText, 0, 0, parent);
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
  QObject::connect(worker, &QThread::finished, &loop, &QEventLoop::quit);
  QObject::connect(&progress, &QProgressDialog::canceled, &loop, [&]() {
    cancel = true;
    progress.setLabelText(cancellingText);
  });
  worker->start();
  progress.show();
  loop.exec();
  worker->wait();
  delete worker;
  // Отмену читаем до close(): QProgressDialog::closeEvent сам посылает canceled(), и иначе каждая
  // законченная задача выглядела бы отменённой (окно External Tools молча закрывалось после списка
  // плагинов, ничего не скачав).
  const bool wasCancelled = cancel.load();
  QObject::disconnect(&progress, &QProgressDialog::canceled, nullptr, nullptr);
  progress.close();
  QCoreApplication::removePostedEvents(&progress);   // обновления текста, не дошедшие до окна
  if (cancelled) *cancelled = wasCancelled;
  return ok && !wasCancelled;
}

} // namespace ProgressTask

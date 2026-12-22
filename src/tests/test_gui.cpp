// Окна, которые нельзя проверить в ChromaZTests (там только QtCore). Платформа offscreen.
#include <QtTest/QtTest>
#include <QApplication>
#include <QProgressDialog>
#include <QPushButton>
#include <QThread>
#include <atomic>
#include "../progresstask.h"

namespace {
QProgressDialog *openProgressDialog() {
  for (QWidget *w : QApplication::topLevelWidgets())
    if (auto *p = qobject_cast<QProgressDialog *>(w); p && p->isVisible()) return p;
  return nullptr;
}
} // namespace

class TestGui : public QObject {
  Q_OBJECT

private slots:
  // Законченная задача — не отменённая, даже когда окно хода успело появиться и закрывается в конце
  // (QProgressDialog::closeEvent посылает canceled(): из-за этого в 1.2.0 загрузка плагинов молча
  // обрывалась после списка).
  void testFinishedTaskIsNotCancelled() {
    for (int sleepMs : {0, 300}) {
      bool cancelled = true;
      const bool ok = ProgressTask::run(
          nullptr, "Title", "Working", "Cancel", "Cancelling", [&](const std::atomic<bool> &, const ProgressTask::Stage &stage) {
            stage("Step 2");
            QThread::msleep(static_cast<unsigned long>(sleepMs));
            return true;
          },
          &cancelled);
      QVERIFY2(ok, qPrintable(QString("sleep %1 ms").arg(sleepMs)));
      QVERIFY2(!cancelled, qPrintable(QString("sleep %1 ms").arg(sleepMs)));
      QVERIFY(!openProgressDialog());        // окно хода закрыто
    }
  }

  void testFailedTask() {
    bool cancelled = true;
    QVERIFY(!ProgressTask::run(nullptr, "Title", "Working", "Cancel", "Cancelling",
                               [](const std::atomic<bool> &, const ProgressTask::Stage &) { return false; }, &cancelled));
    QVERIFY(!cancelled);
  }

  // Кнопка отмены: задача видит флаг и заканчивается, результат — отмена.
  void testCancel() {
    QString labelAfterCancel;
    QTimer::singleShot(200, [&]() {
      QProgressDialog *p = openProgressDialog();
      QVERIFY(p);
      auto *button = p->findChild<QPushButton *>();   // кнопка отмены — как её нажимает пользователь
      QVERIFY(button);
      button->click();
      labelAfterCancel = p->labelText();
    });
    bool cancelled = false;
    const bool ok = ProgressTask::run(
        nullptr, "Title", "Working", "Cancel", "Cancelling", [](const std::atomic<bool> &cancel, const ProgressTask::Stage &) {
          for (int i = 0; i < 500 && !cancel.load(); ++i) QThread::msleep(10);
          return cancel.load() ? false : true;
        },
        &cancelled);
    QVERIFY(!ok);
    QVERIFY(cancelled);
    QCOMPARE(labelAfterCancel, QString("Cancelling"));
  }
};

QTEST_MAIN(TestGui)
#include "test_gui.moc"

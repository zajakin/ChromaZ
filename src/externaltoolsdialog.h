#ifndef EXTERNALTOOLSDIALOG_H
#define EXTERNALTOOLSDIALOG_H

#include <QDialog>
#include <QMap>
#include <atomic>
#include <functional>
#include <vector>
#include "externaltools.h"

class QLabel;
class QPushButton;

// «External tools…»: строка на каждую внешнюю программу — состояние, версия, путь, выбор каталога,
// загрузка плагина (сборка проекта ChromaZ-plugins) и подсказка по установке менеджером пакетов.
// Выбранные каталоги применяются сразу (кнопка одна — Close).
class ExternalToolsDialog : public QDialog {
  Q_OBJECT
public:
  // dirs — каталоги, выбранные пользователем (ключ — Info::id); focusId — строка, которую выделить
  // (программа нужна для выбранного алгоритма).
  ExternalToolsDialog(const QMap<QString, QString> &dirs, const QString &focusId, QWidget *parent = nullptr);
  QMap<QString, QString> directories() const { return dirs; }

private:
  struct Row {
    ExternalTools::Tool tool;
    QLabel *status = nullptr;
    QLabel *path = nullptr;
    QPushButton *reset = nullptr;
  };
  void refreshRow(size_t i);
  void browse(size_t i);
  void download(size_t i);      // плагин ChromaZ-plugins: список, подтверждение, загрузка, проверка SHA-256
  bool runWithProgress(const QString &title, const QString &label,
                       const std::function<bool(const std::atomic<bool> &, const std::function<void(const QString &)> &)> &task,
                       bool *cancelled);
  std::vector<Row> rows;
  QMap<QString, QString> dirs;
};

#endif // EXTERNALTOOLSDIALOG_H

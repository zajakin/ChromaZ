#ifndef PROGRESSTASK_H
#define PROGRESSTASK_H

#include <QString>
#include <atomic>
#include <functional>

class QWidget;

// Долгая задача в рабочем потоке с окном хода: кнопка отмены, текст окна — из stage().
namespace ProgressTask {

using Stage = std::function<void(const QString &)>;
using Task = std::function<bool(const std::atomic<bool> &cancel, const Stage &stage)>;

// true — задача вернула true и её не отменили. *cancelled — нажата ли кнопка отмены (закрытие окна
// после конца задачи отменой не считается). Тексты кнопки и надписи при отмене — от вызывающего кода
// (переведённые в его контексте).
bool run(QWidget *parent, const QString &title, const QString &label, const QString &cancelText,
         const QString &cancellingText, const Task &task, bool *cancelled = nullptr);

} // namespace ProgressTask

#endif // PROGRESSTASK_H

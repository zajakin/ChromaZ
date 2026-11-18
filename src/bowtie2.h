#ifndef BOWTIE2_H
#define BOWTIE2_H

#include <QString>
#include <QStringList>
#include <atomic>
#include <functional>
#include <map>
#include <vector>
#include "samalign.h"

// Bowtie 2 (Langmead & Salzberg, GPL-3) — внешняя программа, в пакеты ChromaZ не входит.
// Вызываются сами программы bowtie2-align-s и bowtie2-build-s: обёртки bowtie2 и bowtie2-build
// написаны на Perl/Python, которых на Windows нет. Только QtCore.
namespace Bowtie2 {

struct Tools {
  QString align;                // bowtie2-align-s
  QString build;                // bowtie2-build-s
  bool found() const { return !align.isEmpty() && !build.isEmpty(); }
};

// Каталоги поиска по порядку: preferredDir → <каталог данных>/bowtie2 (туда скачивает кнопка
// «Download…») → $CHROMAZ_BOWTIE2_DIR → <каталог приложения>/bowtie2 и сам каталог приложения →
// на macOS /opt/homebrew/bin и /usr/local/bin (приложение не наследует PATH оболочки).
// Если нигде нет обеих программ — поиск в PATH.
QStringList searchDirs(const QString &preferredDir = QString());
Tools locate(const QString &preferredDir = QString());

// Версия из первой строки «bowtie2-align-s --version» («… version 2.5.4»); пусто — не удалось.
// Запускает программу: вызывать по требованию, не при старте.
QString version(const Tools &tools);
// Разбор той же строки (для тестов).
QString parseVersion(const QString &firstLine);

struct RunInput {
  QString reference;                    // без гэпов
  std::vector<ToolRead> autoReads;      // ориентацию выбирает Bowtie 2 (флаг 16 — обратный комплемент)
  std::vector<ToolRead> fixedReads;     // уже повёрнутые; выравниваются только как есть (--norc)
  int threads = 1;
};

// Строит индекс и выравнивает риды в режиме --local --very-sensitive-local во временном каталоге.
// records — первичные записи SAM по имени рида. false — ошибка (причина в *error) или отмена
// (*error пуст). stage — сообщения о ходе работы.
bool run(const Tools &tools, const RunInput &in, const std::atomic<bool> &cancel,
         const std::function<void(const QString &)> &stage, std::map<QString, SamRecord> &records, QString *error);

} // namespace Bowtie2

#endif // BOWTIE2_H

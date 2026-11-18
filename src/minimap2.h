#ifndef MINIMAP2_H
#define MINIMAP2_H

#include <QString>
#include <QStringList>
#include <atomic>
#include <functional>
#include <map>
#include <vector>
#include "samalign.h"

// minimap2 (Heng Li, MIT) — внешняя программа, в пакеты ChromaZ не входит. Одна программа, индекс
// строится на лету. Только QtCore.
namespace Minimap2 {

// Каталоги поиска по порядку: preferredDir → $CHROMAZ_MINIMAP2_DIR → <каталог данных>/minimap2 →
// <каталог приложения>/minimap2 и сам каталог приложения → на macOS /opt/homebrew/bin и
// /usr/local/bin. Если нигде нет — поиск в PATH.
QStringList searchDirs(const QString &preferredDir = QString());
QString locate(const QString &preferredDir = QString());   // путь к программе или пусто

// Первая строка «minimap2 --version» («2.31-r1302»); пусто — не удалось. Запускает программу.
QString version(const QString &program);
QString parseVersion(const QString &firstLine);
// Версия не ниже major.minor (по началу строки «2.27-r1193»).
bool versionAtLeast(const QString &version, int major, int minor);
inline constexpr int kMinMinor = 19;   // поддерживается minimap2 2.19 и новее

struct Preset {
  QString id;                   // значение -x
  QString label;                // для списка и меню
  int minMinor;                 // минимальная версия 2.<minMinor>
};
const std::vector<Preset> &presets();
bool isValidPreset(const QString &id);
QString defaultPreset();        // map-ont: и для ридов Сэнгера, и для нанопоровых (см. план, 4.2)

struct RunInput {
  QString reference;                    // без гэпов
  std::vector<ToolRead> autoReads;      // цепь выбирает minimap2 (флаг 16 — обратный комплемент)
  std::vector<ToolRead> fixedReads;     // уже повёрнутые; только прямая цепь референса (--for-only)
  int threads = 1;
  QString preset = defaultPreset();
};

// Выравнивает риды во временном каталоге. records — первичные записи SAM по имени рида.
// false — ошибка (причина в *error) или отмена (*error пуст).
bool run(const QString &program, const RunInput &in, const std::atomic<bool> &cancel,
         const std::function<void(const QString &)> &stage, std::map<QString, SamRecord> &records, QString *error);

} // namespace Minimap2

#endif // MINIMAP2_H

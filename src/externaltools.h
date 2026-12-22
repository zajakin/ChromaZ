#ifndef EXTERNALTOOLS_H
#define EXTERNALTOOLS_H

#include <QByteArray>
#include <QString>
#include <QStringList>
#include <atomic>
#include <functional>
#include <vector>

// Внешние программы, которые ChromaZ запускает, но не включает в свои пакеты: описание, поиск,
// версия и загрузка плагина — сборки программы из неизменённых исходников, которую публикует
// отдельный проект ChromaZ-plugins (Windows, Linux x86_64, macOS universal). Только QtCore.
namespace ExternalTools {

enum class Tool { Bowtie2, Minimap2, Primer3 };

struct Info {
  Tool tool;
  QString id;                   // ключ настроек «<id>Dir», имя каталога плагина и его id в plugins.json
  QString name;
  QString files;                // какие файлы ищутся (для сообщений)
  QString license;
  QString homepage;
  QString aptHint;              // установка на Linux
  QString brewHint;             // установка на macOS
  QStringList programs;         // программы плагина (без .exe)
  QStringList dirs;             // обязательные каталоги плагина (primer3_config)
};

const Info &info(Tool t);
// Программы, которые сейчас поддерживаются, в порядке показа.
std::vector<Tool> supported();

struct Located {
  bool found = false;
  QString dir;                  // каталог найденных программ
  QStringList paths;            // исполняемые файлы
  QString configDir;            // Primer3: каталог термодинамических параметров
};
// preferredDir — каталог, выбранный пользователем (пусто — обычный порядок поиска).
Located locate(Tool t, const QString &preferredDir);
// Запускает программу (--version): вызывать по требованию, не при старте.
QString version(Tool t, const Located &where);
// Почему найденная версия не подходит (minimap2 старше 2.19); пусто — подходит.
QString versionProblem(Tool t, const QString &version);

// ---- плагины (ChromaZ-plugins: системные curl и tar) ----

// Список плагинов последнего выпуска ChromaZ-plugins.
QString manifestUrl();
// Пакет для этой системы: «windows-x86_64», «linux-x86_64», «macos-universal»; пусто — пакетов нет
// (Linux не на x86_64).
QString platformKey();
// Кнопка «Download…» показывается: для системы есть пакеты.
bool canDownload();

// Пакет плагина из plugins.json.
struct Package {
  QString release;              // выпуск ChromaZ-plugins (2026.12)
  QString version;              // версия программы
  QString license;
  QString file;                 // имя архива
  QString url;                  // https://github.com/zajakin/ChromaZ-plugins/releases/download/<release>/<file>
  QString sha256;
  qint64 size = 0;
};
// Разбирает plugins.json и выбирает пакет программы t для системы platform. Имена выпуска и файла
// проверяются (адрес собирается здесь, из json берутся только имена). false — причина в *error.
bool parseManifest(const QByteArray &json, Tool t, const QString &platform, Package *out, QString *error);
// Куда кладётся плагин: <каталог данных>/<id> (portable — Data/<id> рядом с программой).
QString installDir(Tool t);

struct Programs {
  QString curl;
  QString tar;
};
// Полные пути системных curl и tar (не из PATH): Windows — %SystemRoot%\System32\curl.exe и tar.exe
// (Windows 10 1803+), иначе /usr/bin или /bin. Нет программы — пустая строка.
Programs systemPrograms();

// Аргументы для запуска в рабочем каталоге загрузки (относительные имена файлов).
QStringList curlArguments(const QString &url, const QString &outFile);
QStringList tarArguments(const QString &archive, const QString &destDir);
// SHA-256 файла в нижнем регистре; пусто — файл не прочитан (причина в *error).
QString sha256OfFile(const QString &path, QString *error = nullptr);

// Скачивает plugins.json. false — ошибка (причина в *error) или отмена (*error пуст).
bool fetchManifest(const Programs &programs, const std::atomic<bool> &cancel, QByteArray *json, QString *error);
// Кладёт распакованный плагин (каталог <extractedRoot>/<id> с программами и Info::dirs) в targetDir,
// заменяя прежнее содержимое; программам ставится право на запуск. false — причина в *error.
bool placePlugin(const QString &extractedRoot, Tool t, const QString &targetDir, QString *error);
// Скачивает пакет (только https), сверяет размер и SHA-256, распаковывает во временный каталог и
// кладёт плагин в targetDir. false — ошибка (причина в *error) или отмена (*error пуст).
bool install(Tool t, const Package &p, const QString &targetDir, const Programs &programs,
             const std::atomic<bool> &cancel, const std::function<void(const QString &)> &stage, QString *error);

} // namespace ExternalTools

#endif // EXTERNALTOOLS_H

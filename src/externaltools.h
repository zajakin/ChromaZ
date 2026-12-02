#ifndef EXTERNALTOOLS_H
#define EXTERNALTOOLS_H

#include <QString>
#include <QStringList>
#include <atomic>
#include <functional>
#include <vector>

// Внешние программы, которые ChromaZ запускает, но не распространяет (в пакеты не входят):
// описание, поиск, версия и загрузка архива для Windows (официального или собранного проектом
// ChromaZ из неизменённых исходников). Только QtCore.
namespace ExternalTools {

enum class Tool { Bowtie2, Minimap2, Primer3 };

// Загрузка готовой программы для Windows. Адрес, версия и хэш — только здесь (externaltools.cpp).
struct Download {
  QString version;
  QString url;                  // только https
  QString sha256;               // закреплённый хэш архива; пусто — загрузка не предлагается
  qint64 approxBytes = 0;
  QStringList files;            // обязательные файлы из архива (имена без каталогов)
  QStringList optionalFiles;    // копируются, если есть (лицензия)
  QStringList dirs;             // обязательные каталоги из архива — копируются целиком (primer3_config)
  bool builtByChromaZ = false;  // zip собран проектом ChromaZ (tools.yml) из неизменённых исходников
};

struct Info {
  Tool tool;
  QString id;                   // ключ настроек «<id>Dir» и имя каталога загрузки
  QString name;
  QString files;                // какие файлы ищутся (для сообщений)
  QString license;
  QString homepage;
  QString aptHint;              // установка на Linux
  QString brewHint;             // установка на macOS
  Download windows;             // загрузка для Windows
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

// ---- загрузка (Windows 10 1803+: системные curl.exe и tar.exe) ----

// Кнопка «Download…» показывается: Windows и известен хэш архива.
bool canDownload(Tool t);
// Что скачивается — для окна External Tools: «the official Bowtie 2 2.5.5 archive» или «minimap2 2.31
// built by the ChromaZ project from the unmodified sources»; brief — короткий вид для строки окна.
QString downloadWhat(Tool t, bool brief = false);
// Что останется после загрузки: обязательные файлы, каталоги (Download::dirs) и, если withOptional,
// необязательные файлы.
QString keptItems(const Download &d, bool withOptional);
// Куда кладётся скачанная программа: <каталог данных>/<id>.
QString installDir(Tool t);

struct Programs {
  QString curl;
  QString tar;
};
// Полные пути %SystemRoot%\System32\curl.exe и tar.exe (не из PATH); на других системах — пусто.
Programs systemPrograms();

// Аргументы для запуска в рабочем каталоге загрузки (относительные имена файлов).
QStringList curlArguments(const QString &url, const QString &outFile);
QStringList tarArguments(const QString &archive, const QString &destDir);
// SHA-256 файла в нижнем регистре; пусто — файл не прочитан (причина в *error).
QString sha256OfFile(const QString &path, QString *error = nullptr);
// Находит в распакованном дереве обязательные и необязательные файлы, а также DLL из каталога
// первой обязательной программы, и копирует их в targetDir (с заменой); обязательные каталоги
// (Download::dirs) копируются целиком, прежнее содержимое заменяется.
bool collectFiles(const QString &extractedRoot, const Download &d, const QString &targetDir, QString *error);

// Скачивает архив (только https), сверяет SHA-256, распаковывает во временный каталог и копирует
// нужные файлы в targetDir. false — ошибка (причина в *error) или отмена (*error пуст).
bool install(const QString &name, const Download &d, const QString &targetDir, const Programs &programs,
             const std::atomic<bool> &cancel, const std::function<void(const QString &)> &stage, QString *error);

} // namespace ExternalTools

#endif // EXTERNALTOOLS_H

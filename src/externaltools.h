#ifndef EXTERNALTOOLS_H
#define EXTERNALTOOLS_H

#include <QString>
#include <QStringList>
#include <vector>

// Внешние программы, которые ChromaZ запускает, но не распространяет (в пакеты не входят):
// описание, поиск и версия. Только QtCore.
namespace ExternalTools {

enum class Tool { Bowtie2, Minimap2 };

struct Info {
  Tool tool;
  QString id;                   // ключ настроек «<id>Dir»
  QString name;
  QString files;                // какие файлы ищутся (для сообщений)
  QString license;
  QString homepage;
  QString aptHint;              // установка на Linux
  QString brewHint;             // установка на macOS
};

const Info &info(Tool t);
// Программы, которые сейчас поддерживаются, в порядке показа.
std::vector<Tool> supported();

struct Located {
  bool found = false;
  QString dir;                  // каталог найденных программ
  QStringList paths;            // исполняемые файлы
};
// preferredDir — каталог, выбранный пользователем (пусто — обычный порядок поиска).
Located locate(Tool t, const QString &preferredDir);
// Запускает программу (--version): вызывать по требованию, не при старте.
QString version(Tool t, const Located &where);

} // namespace ExternalTools

#endif // EXTERNALTOOLS_H

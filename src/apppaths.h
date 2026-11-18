#ifndef APPPATHS_H
#define APPPATHS_H

#include <QString>

// Каталоги данных приложения. Только QtCore.
// Шаг 5.2 (portable-режим) добавит сюда isPortable() и фабрику настроек.
namespace AppPaths {

// Каталог данных: скачанные внешние программы, автосохранение и т. п. (QStandardPaths::AppDataLocation).
QString dataDir();

} // namespace AppPaths

#endif // APPPATHS_H

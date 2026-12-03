#ifndef APPPATHS_H
#define APPPATHS_H

#include <QSettings>
#include <QString>
#include <memory>

// Каталоги и настройки приложения. Только QtCore.
// Portable-режим: рядом с исполняемым файлом (на macOS — рядом с ChromaZ.app) лежит файл-маркер
// ChromaZ.portable и каталог доступен для записи — тогда настройки (INI) и данные хранятся в
// <этот каталог>/Data, а не в реестре (HKCU\Software\ChromaZ) и не в профиле пользователя. Без маркера
// поведение прежнее.
namespace AppPaths {

inline constexpr const char *kPortableMarker = "ChromaZ.portable";

// Каталог, где ищется маркер и создаётся Data: каталог программы appDir, а для пакета macOS
// (…/ChromaZ.app/Contents/MacOS) — каталог, где лежит ChromaZ.app: в подписанный пакет писать нельзя.
QString portableRoot(const QString &appDir);
// Portable-режим для каталога dir (portableRoot): маркер есть, а <dir>/Data можно создать и записать в
// него (проверка пробным файлом).
bool portableIn(const QString &dir);
// Portable-режим этой программы (определяется один раз, после создания QCoreApplication).
bool isPortable();
// Каталог данных: portable — <portableRoot>/Data, иначе QStandardPaths::AppDataLocation.
QString dataDir();
// Настройки: portable — Data/ChromaZ.ini, иначе прежние QSettings("ChromaZ", "ChromaZ").
std::unique_ptr<QSettings> settings();

} // namespace AppPaths

#endif // APPPATHS_H

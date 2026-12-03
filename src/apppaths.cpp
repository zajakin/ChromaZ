#include "apppaths.h"
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <QTemporaryFile>

namespace AppPaths {

namespace {

QString appDir() {
  return QCoreApplication::instance() ? QCoreApplication::applicationDirPath() : QString();
}

} // namespace

QString portableRoot(const QString &appDir) {
  if (appDir.isEmpty()) return appDir;
  QDir d(appDir);
  if (d.dirName() == QLatin1String("MacOS") && d.cdUp() && d.dirName() == QLatin1String("Contents") && d.cdUp() &&
      d.dirName().endsWith(QLatin1String(".app"), Qt::CaseInsensitive) && d.cdUp())
    return d.absolutePath();
  return appDir;
}

bool portableIn(const QString &dir) {
  if (dir.isEmpty() || !QFileInfo(QDir(dir).filePath(QString::fromLatin1(kPortableMarker))).isFile()) return false;
  // Каталог программы должен быть доступен для записи (а не, например, Program Files).
  const QString data = QDir(dir).filePath(QStringLiteral("Data"));
  if (!QDir().mkpath(data)) return false;
  QTemporaryFile probe(QDir(data).filePath(QStringLiteral("write-test-XXXXXX")));
  return probe.open();
}

bool isPortable() {
  static const bool portable = portableIn(portableRoot(appDir()));
  return portable;
}

QString dataDir() {
  if (isPortable()) return QDir(portableRoot(appDir())).filePath(QStringLiteral("Data"));
  return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
}

std::unique_ptr<QSettings> settings() {
  if (isPortable())
    return std::make_unique<QSettings>(QDir(dataDir()).filePath(QStringLiteral("ChromaZ.ini")), QSettings::IniFormat);
  return std::make_unique<QSettings>(QStringLiteral("ChromaZ"), QStringLiteral("ChromaZ"));
}

} // namespace AppPaths

#include "bowtie2.h"
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QRegularExpression>
#include <QStandardPaths>

namespace Bowtie2 {

namespace {

QString exeName(const char *base) {
#ifdef Q_OS_WIN
  return QString::fromLatin1(base) + QStringLiteral(".exe");
#else
  return QString::fromLatin1(base);
#endif
}

QString executableIn(const QString &dir, const QString &name) {
  if (dir.isEmpty()) return QString();
  const QFileInfo fi(QDir(dir).filePath(name));
  return (fi.isFile() && fi.isExecutable()) ? fi.absoluteFilePath() : QString();
}

} // namespace

QStringList searchDirs(const QString &preferredDir) {
  QStringList dirs;
  if (!preferredDir.isEmpty()) dirs << preferredDir;
  const QString env = qEnvironmentVariable("CHROMAZ_BOWTIE2_DIR");
  if (!env.isEmpty()) dirs << env;
  if (QCoreApplication::instance()) {
    const QString appDir = QCoreApplication::applicationDirPath();
    dirs << QDir(appDir).filePath(QStringLiteral("bowtie2")) << appDir;
  }
#ifdef Q_OS_MACOS
  dirs << QStringLiteral("/opt/homebrew/bin") << QStringLiteral("/usr/local/bin");
#endif
  return dirs;
}

Tools locate(const QString &preferredDir) {
  const QString alignName = exeName("bowtie2-align-s"), buildName = exeName("bowtie2-build-s");
  for (const QString &dir : searchDirs(preferredDir)) {
    Tools t{executableIn(dir, alignName), executableIn(dir, buildName)};
    if (t.found()) return t;     // обе программы — из одного каталога
  }
  return Tools{QStandardPaths::findExecutable(QStringLiteral("bowtie2-align-s")),
               QStandardPaths::findExecutable(QStringLiteral("bowtie2-build-s"))};
}

QString parseVersion(const QString &firstLine) {
  static const QRegularExpression re(QStringLiteral("version\\s+(\\S+)"));
  const QRegularExpressionMatch m = re.match(firstLine);
  return m.hasMatch() ? m.captured(1) : QString();
}

QString version(const Tools &tools) {
  if (tools.align.isEmpty()) return QString();
  QProcess p;
  p.start(tools.align, {QStringLiteral("--version")});
  if (!p.waitForStarted(10000) || !p.waitForFinished(10000)) { p.kill(); p.waitForFinished(2000); return QString(); }
  const QString out = QString::fromLocal8Bit(p.readAllStandardOutput());
  return parseVersion(out.section(QLatin1Char('\n'), 0, 0));
}

} // namespace Bowtie2

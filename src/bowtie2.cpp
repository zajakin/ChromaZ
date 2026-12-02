#include "bowtie2.h"
#include "apppaths.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <algorithm>

namespace {
// Сообщения для окна (контекст перевода Bowtie2); в пакетном режиме переводчика нет — по-английски.
struct Text {
  Q_DECLARE_TR_FUNCTIONS(Bowtie2)
};
} // namespace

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
  const QString data = AppPaths::dataDir();   // сюда кладёт программу кнопка «Download…» (Windows)
  if (!data.isEmpty()) dirs << QDir(data).filePath(QStringLiteral("bowtie2"));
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

bool run(const Tools &tools, const RunInput &in, const std::atomic<bool> &cancel,
         const std::function<void(const QString &)> &stage, std::map<QString, SamRecord> &records, QString *error) {
  records.clear();
  if (!tools.found()) {
    if (error) *error = Text::tr("Bowtie 2 was not found (bowtie2-align-s and bowtie2-build-s).");
    return false;
  }
  // Рабочий каталог — временный; в командной строке только относительные ASCII-имена, поэтому
  // пробелы и кириллица в путях пользователя программе не мешают.
  QTemporaryDir tmp;
  if (!tmp.isValid()) {
    if (error) *error = Text::tr("Could not create a temporary folder for Bowtie 2: %1").arg(tmp.errorString());
    return false;
  }
  if (qEnvironmentVariableIsSet("CHROMAZ_KEEP_TOOL_FILES")) {   // отладка: оставить файлы запуска
    tmp.setAutoRemove(false);
    qInfo("Bowtie 2 files: %s", qPrintable(tmp.path()));
  }
  const QDir dir(tmp.path());
  if (!ToolIO::writeFile(dir.filePath("ref.fa"), ToolIO::fasta("ref", ToolIO::sanitizeSequence(in.reference)), error))
    return false;

  if (stage) stage(Text::tr("Bowtie 2: building index"));
  if (!ToolIO::runProgram(tools.build, {"--wrapper", "basic-0", "--quiet", "-f", "ref.fa", "idx"}, dir.path(), cancel,
                          QStringLiteral("bowtie2-build-s"), error))
    return false;

  if (stage) stage(Text::tr("Bowtie 2: aligning reads"));
  auto alignSet = [&](const std::vector<ToolRead> &reads, const QString &fq, const QString &sam, bool norc) -> bool {
    if (reads.empty()) return true;
    if (!ToolIO::writeFile(dir.filePath(fq), ToolIO::fastq(reads), error)) return false;
    QStringList args{"--wrapper", "basic-0", "--local", "--very-sensitive-local", "--reorder",
                     "-p", QString::number(std::max(1, in.threads)), "--quiet"};
    if (norc) args << "--norc";
    args << "-x" << "idx" << "-U" << fq << "-S" << sam;
    if (!ToolIO::runProgram(tools.align, args, dir.path(), cancel, QStringLiteral("bowtie2-align-s"), error)) return false;
    QFile f(dir.filePath(sam));
    if (!f.open(QIODevice::ReadOnly)) {
      if (error) *error = Text::tr("Bowtie 2 did not write its result (%1).").arg(sam);
      return false;
    }
    for (auto &kv : Sam::primaryRecords(f)) records.insert(std::move(kv));   // имена ридов уникальны
    return true;
  };
  return alignSet(in.autoReads, "auto.fq", "auto.sam", false) && alignSet(in.fixedReads, "fixed.fq", "fixed.sam", true);
}

} // namespace Bowtie2

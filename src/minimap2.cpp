#include "minimap2.h"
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
// Сообщения для окна (контекст перевода Minimap2); в пакетном режиме переводчика нет — по-английски.
struct Text {
  Q_DECLARE_TR_FUNCTIONS(Minimap2)
};
} // namespace

namespace Minimap2 {

namespace {

QString exeName() {
#ifdef Q_OS_WIN
  return QStringLiteral("minimap2.exe");
#else
  return QStringLiteral("minimap2");
#endif
}

} // namespace

QStringList searchDirs(const QString &preferredDir) {
  QStringList dirs;
  if (!preferredDir.isEmpty()) dirs << preferredDir;
  const QString env = qEnvironmentVariable("CHROMAZ_MINIMAP2_DIR");
  if (!env.isEmpty()) dirs << env;
  const QString data = AppPaths::dataDir();   // сюда кладёт программу кнопка «Download…» (Windows)
  if (!data.isEmpty()) dirs << QDir(data).filePath(QStringLiteral("minimap2"));
  if (QCoreApplication::instance()) {
    const QString appDir = QCoreApplication::applicationDirPath();
    dirs << QDir(appDir).filePath(QStringLiteral("minimap2")) << appDir;
  }
#ifdef Q_OS_MACOS
  dirs << QStringLiteral("/opt/homebrew/bin") << QStringLiteral("/usr/local/bin");
#endif
  return dirs;
}

QString locate(const QString &preferredDir) {
  for (const QString &dir : searchDirs(preferredDir)) {
    const QFileInfo fi(QDir(dir).filePath(exeName()));
    if (fi.isFile() && fi.isExecutable()) return fi.absoluteFilePath();
  }
  return QStandardPaths::findExecutable(QStringLiteral("minimap2"));
}

QString parseVersion(const QString &firstLine) {
  static const QRegularExpression re(QStringLiteral("^\\s*(\\d+\\.\\d+\\S*)"));
  const QRegularExpressionMatch m = re.match(firstLine);
  return m.hasMatch() ? m.captured(1) : QString();
}

QString version(const QString &program) {
  if (program.isEmpty()) return QString();
  QProcess p;
  p.start(program, {QStringLiteral("--version")});
  if (!p.waitForStarted(10000) || !p.waitForFinished(10000)) { p.kill(); p.waitForFinished(2000); return QString(); }
  return parseVersion(QString::fromLocal8Bit(p.readAllStandardOutput()).section(QLatin1Char('\n'), 0, 0));
}

bool versionAtLeast(const QString &version, int major, int minor) {
  static const QRegularExpression re(QStringLiteral("^(\\d+)\\.(\\d+)"));
  const QRegularExpressionMatch m = re.match(version);
  if (!m.hasMatch()) return false;
  const int ma = m.captured(1).toInt(), mi = m.captured(2).toInt();
  return ma > major || (ma == major && mi >= minor);
}

const std::vector<Preset> &presets() {
  static const std::vector<Preset> list = {
    {QStringLiteral("map-ont"), QStringLiteral("map-ont — Sanger / Nanopore"), 19},
    {QStringLiteral("lr:hq"), Text::tr("lr:hq — accurate long reads (Q20+)"), 27},
    {QStringLiteral("map-hifi"), QStringLiteral("map-hifi — PacBio HiFi"), 19},
    {QStringLiteral("sr"), Text::tr("sr — short reads"), 19},
  };
  return list;
}

bool isValidPreset(const QString &id) {
  return std::any_of(presets().begin(), presets().end(), [&](const Preset &p) { return p.id == id; });
}

QString defaultPreset() { return QStringLiteral("map-ont"); }

bool run(const QString &program, const RunInput &in, const std::atomic<bool> &cancel,
         const std::function<void(const QString &)> &stage, std::map<QString, SamRecord> &records, QString *error) {
  records.clear();
  if (program.isEmpty()) {
    if (error) *error = Text::tr("minimap2 was not found.");
    return false;
  }
  if (!isValidPreset(in.preset)) {
    if (error) *error = Text::tr("Unknown minimap2 preset: %1").arg(in.preset);
    return false;
  }
  // Рабочий каталог — временный; в командной строке только относительные ASCII-имена.
  QTemporaryDir tmp;
  if (!tmp.isValid()) {
    if (error) *error = Text::tr("Could not create a temporary folder for minimap2: %1").arg(tmp.errorString());
    return false;
  }
  if (qEnvironmentVariableIsSet("CHROMAZ_KEEP_TOOL_FILES")) {   // отладка: оставить файлы запуска
    tmp.setAutoRemove(false);
    qInfo("minimap2 files: %s", qPrintable(tmp.path()));
  }
  const QDir dir(tmp.path());
  if (!ToolIO::writeFile(dir.filePath("ref.fa"), ToolIO::fasta("ref", ToolIO::sanitizeSequence(in.reference)), error))
    return false;

  if (stage) stage(Text::tr("minimap2: aligning reads"));
  auto alignSet = [&](const std::vector<ToolRead> &reads, const QString &fq, const QString &sam, bool forwardOnly) -> bool {
    if (reads.empty()) return true;
    if (!ToolIO::writeFile(dir.filePath(fq), ToolIO::fastq(reads), error)) return false;
    QStringList args{"-a", "-x", in.preset, "--secondary=no", "-t", QString::number(std::max(1, in.threads))};
    if (forwardOnly) args << "--for-only";
    args << "-o" << sam << "ref.fa" << fq;
    if (!ToolIO::runProgram(program, args, dir.path(), cancel, QStringLiteral("minimap2"), error)) return false;
    QFile f(dir.filePath(sam));
    if (!f.open(QIODevice::ReadOnly)) {
      if (error) *error = Text::tr("minimap2 did not write its result (%1).").arg(sam);
      return false;
    }
    for (auto &kv : Sam::primaryRecords(f)) records.insert(std::move(kv));   // имена ридов уникальны
    return true;
  };
  return alignSet(in.autoReads, "auto.fq", "auto.sam", false) && alignSet(in.fixedReads, "fixed.fq", "fixed.sam", true);
}

} // namespace Minimap2

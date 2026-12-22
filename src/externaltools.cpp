#include "externaltools.h"
#include "apppaths.h"
#include "bowtie2.h"
#include "minimap2.h"
#include "primer3.h"
#include "samalign.h"
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSysInfo>
#include <QTemporaryDir>

namespace {
// Сообщения для окна (контекст перевода ExternalTools); в пакетном режиме переводчика нет — по-английски.
struct Text {
  Q_DECLARE_TR_FUNCTIONS(ExternalTools)
};
} // namespace

namespace ExternalTools {

const Info &info(Tool t) {
  // Пакеты всех трёх программ собирает из неизменённых исходников проект ChromaZ-plugins
  // (https://github.com/zajakin/ChromaZ-plugins); в пакеты ChromaZ программы не входят.
  static const Info bowtie2{Tool::Bowtie2, QStringLiteral("bowtie2"), QStringLiteral("Bowtie 2"),
                            Text::tr("bowtie2-align-s and bowtie2-build-s"), QStringLiteral("GPL-3.0"),
                            QStringLiteral("https://github.com/BenLangmead/bowtie2"),
                            QStringLiteral("sudo apt install bowtie2"), QStringLiteral("brew install bowtie2"),
                            {QStringLiteral("bowtie2-align-s"), QStringLiteral("bowtie2-build-s")}, {}};
  static const Info minimap2{Tool::Minimap2, QStringLiteral("minimap2"), QStringLiteral("minimap2"),
                             QStringLiteral("minimap2"), QStringLiteral("MIT"),
                             QStringLiteral("https://github.com/lh3/minimap2"),
                             QStringLiteral("sudo apt install minimap2"), QStringLiteral("brew install minimap2"),
                             {QStringLiteral("minimap2")}, {}};
  // Вместе с программой нужен каталог термодинамических параметров primer3_config/.
  static const Info primer3{Tool::Primer3, QStringLiteral("primer3"), QStringLiteral("Primer3"),
                            Text::tr("primer3_core and its primer3_config folder"), QStringLiteral("GPL-2.0-or-later"),
                            QStringLiteral("https://github.com/primer3-org/primer3"),
                            QStringLiteral("sudo apt install primer3"), QStringLiteral("brew install primer3"),
                            {QStringLiteral("primer3_core")}, {QStringLiteral("primer3_config")}};
  switch (t) {
  case Tool::Bowtie2: return bowtie2;
  case Tool::Minimap2: return minimap2;
  case Tool::Primer3: return primer3;
  }
  return bowtie2;
}

std::vector<Tool> supported() { return {Tool::Bowtie2, Tool::Minimap2, Tool::Primer3}; }

Located locate(Tool t, const QString &preferredDir) {
  Located l;
  if (t == Tool::Bowtie2) {
    const Bowtie2::Tools bt = Bowtie2::locate(preferredDir);
    if (bt.found()) {
      l.found = true;
      l.paths = {bt.align, bt.build};
      l.dir = QFileInfo(bt.align).absolutePath();
    }
  } else if (t == Tool::Minimap2) {
    const QString mm = Minimap2::locate(preferredDir);
    if (!mm.isEmpty()) {
      l.found = true;
      l.paths = {mm};
      l.dir = QFileInfo(mm).absolutePath();
    }
  } else {
    const Primer3::Tool p3 = Primer3::locate(preferredDir);   // найдена — только вместе с primer3_config
    if (p3.found()) {
      l.found = true;
      l.paths = {p3.program};
      l.dir = QFileInfo(p3.program).absolutePath();
      l.configDir = p3.configDir;
    }
  }
  return l;
}

QString version(Tool t, const Located &where) {
  if (!where.found) return QString();
  if (t == Tool::Bowtie2) return Bowtie2::version(Bowtie2::Tools{where.paths.value(0), where.paths.value(1)});
  if (t == Tool::Primer3) return Primer3::version(where.paths.value(0));
  return Minimap2::version(where.paths.value(0));
}

QString versionProblem(Tool t, const QString &ver) {
  if (t == Tool::Minimap2 && !Minimap2::versionAtLeast(ver, 2, Minimap2::kMinMinor))
    return Text::tr("version 2.%1 or later is needed — update minimap2").arg(Minimap2::kMinMinor);
  return QString();
}

// ---------------------------------------------------------------------------
// Плагины

namespace {
const char *const kPluginsRepo = "https://github.com/zajakin/ChromaZ-plugins/releases/";
// Предел размера любой загрузки (самый большой пакет — несколько МБ).
const char *const kMaxBytes = "209715200";

QString exeName(const QString &program) {
#ifdef Q_OS_WIN
  return program + QStringLiteral(".exe");
#else
  return program;
#endif
}

// Имена выпуска и файла из plugins.json становятся частью адреса и имени файла: только простые имена.
bool plainName(const QString &s) {
  static const QRegularExpression re(QStringLiteral("^[A-Za-z0-9][A-Za-z0-9._+-]{0,127}$"));
  return re.match(s).hasMatch() && !s.contains(QStringLiteral(".."));
}

// Каталог целиком (с подкаталогами); прежний каталог с тем же именем удаляется.
bool copyDirReplacing(const QString &from, const QString &to, QString *error) {
  QDir old(to);
  if (old.exists() && !old.removeRecursively()) {
    if (error) *error = Text::tr("Could not replace %1 (is the program running?)").arg(QDir::toNativeSeparators(to));
    return false;
  }
  if (!QDir().mkpath(to)) {
    if (error) *error = Text::tr("Could not create %1").arg(QDir::toNativeSeparators(to));
    return false;
  }
  QDirIterator it(from, QDir::Files | QDir::Hidden, QDirIterator::Subdirectories);
  const QDir src(from);
  while (it.hasNext()) {
    const QString path = it.next();
    const QString dest = QDir(to).filePath(src.relativeFilePath(path));
    if (!QDir().mkpath(QFileInfo(dest).absolutePath()) || !QFile::copy(path, dest)) {
      if (error) *error = Text::tr("Could not copy %1 to %2").arg(src.relativeFilePath(path), QDir::toNativeSeparators(to));
      return false;
    }
  }
  return true;
}

// Запуск curl с отменой; сообщение — для пользователя.
bool download(const Programs &programs, const QString &url, const QString &workDir, const QString &outFile,
              const std::atomic<bool> &cancel, QString *error) {
  QString why;
  if (ToolIO::runProgram(programs.curl, curlArguments(url, outFile), workDir, cancel, QStringLiteral("curl"), &why))
    return true;
  if (error) *error = cancel.load() ? QString() : Text::tr("The download failed. Check the internet connection.\n%1").arg(why);
  return false;
}

bool programsAvailable(const Programs &programs, QString *error) {
  if (!programs.curl.isEmpty() && QFileInfo(programs.curl).isFile() && !programs.tar.isEmpty() &&
      QFileInfo(programs.tar).isFile())
    return true;
#ifdef Q_OS_WIN
  if (error) *error = Text::tr("The download needs curl.exe and tar.exe from Windows (Windows 10 version 1803 or later). "
                               "Download the package in a browser from %1 instead, unpack it and choose its folder "
                               "with Browse.").arg(QString::fromLatin1(kPluginsRepo));
#else
  if (error) *error = Text::tr("The download needs the curl and tar programs of the system. Install them, or download "
                               "the package in a browser from %1, unpack it and choose its folder with Browse.")
                          .arg(QString::fromLatin1(kPluginsRepo));
#endif
  return false;
}
} // namespace

QString manifestUrl() { return QString::fromLatin1(kPluginsRepo) + QStringLiteral("latest/download/plugins.json"); }

QString platformKey() {
#if defined(Q_OS_WIN)
  return QStringLiteral("windows-x86_64");   // ChromaZ для Windows — x86_64 (на ARM64 — через эмуляцию)
#elif defined(Q_OS_MACOS)
  return QStringLiteral("macos-universal");
#elif defined(Q_OS_LINUX)
  return QSysInfo::currentCpuArchitecture() == QLatin1String("x86_64") ? QStringLiteral("linux-x86_64") : QString();
#else
  return QString();
#endif
}

bool canDownload() { return !platformKey().isEmpty(); }

bool parseManifest(const QByteArray &json, Tool t, const QString &platform, Package *out, QString *error) {
  auto fail = [&](const QString &why) {
    if (error) *error = Text::tr("The list of plugins could not be read: %1").arg(why);
    return false;
  };
  QJsonParseError pe;
  const QJsonDocument doc = QJsonDocument::fromJson(json, &pe);
  if (!doc.isObject()) return fail(pe.errorString());
  const QJsonObject root = doc.object();
  if (root.value(QStringLiteral("format")).toInt() != 1)
    return fail(Text::tr("unknown format — a newer version of ChromaZ is needed"));
  const QString release = root.value(QStringLiteral("release")).toString();
  if (!plainName(release)) return fail(Text::tr("bad release name"));
  const QString id = info(t).id;
  const QJsonArray plugins = root.value(QStringLiteral("plugins")).toArray();
  for (const QJsonValue &v : plugins) {
    const QJsonObject plugin = v.toObject();
    if (plugin.value(QStringLiteral("id")).toString() != id) continue;
    const QJsonObject pkg = plugin.value(QStringLiteral("packages")).toObject().value(platform).toObject();
    if (pkg.isEmpty()) return fail(Text::tr("no %1 package for this system").arg(info(t).name));
    Package p;
    p.release = release;
    p.version = plugin.value(QStringLiteral("version")).toString();
    p.license = plugin.value(QStringLiteral("license")).toString();
    p.file = pkg.value(QStringLiteral("file")).toString();
    p.sha256 = pkg.value(QStringLiteral("sha256")).toString().toLower();
    p.size = static_cast<qint64>(pkg.value(QStringLiteral("size")).toDouble());
    static const QRegularExpression hex(QStringLiteral("^[0-9a-f]{64}$"));
    if (!plainName(p.file) || !hex.match(p.sha256).hasMatch() || p.size <= 0 || p.version.isEmpty())
      return fail(Text::tr("bad entry for %1").arg(info(t).name));
    p.url = QString::fromLatin1(kPluginsRepo) + QStringLiteral("download/") + release + QLatin1Char('/') + p.file;
    if (out) *out = p;
    return true;
  }
  return fail(Text::tr("%1 is not in the list").arg(info(t).name));
}

QString installDir(Tool t) {
  const QString data = AppPaths::dataDir();
  return data.isEmpty() ? QString() : QDir(data).filePath(info(t).id);
}

Programs systemPrograms() {
  // Только полные системные пути: программа с тем же именем в PATH или в рабочем каталоге не должна
  // подменить загрузчик.
#ifdef Q_OS_WIN
  const QString root = qEnvironmentVariable("SystemRoot", QStringLiteral("C:\\Windows"));
  const QDir sys(QDir(root).filePath(QStringLiteral("System32")));
  return Programs{sys.filePath(QStringLiteral("curl.exe")), sys.filePath(QStringLiteral("tar.exe"))};
#else
  auto first = [](const QString &name) {
    for (const char *dir : {"/usr/bin/", "/bin/"}) {
      const QString path = QString::fromLatin1(dir) + name;
      if (QFileInfo(path).isExecutable()) return path;
    }
    return QString();
  };
  return Programs{first(QStringLiteral("curl")), first(QStringLiteral("tar"))};
#endif
}

QStringList curlArguments(const QString &url, const QString &outFile) {
  // --fail: ошибка HTTP — ненулевой код; только https, перенаправления — тоже только на https.
  return {QStringLiteral("--fail"), QStringLiteral("--location"), QStringLiteral("--silent"),
          QStringLiteral("--show-error"), QStringLiteral("--proto"), QStringLiteral("=https"),
          QStringLiteral("--proto-redir"), QStringLiteral("=https"), QStringLiteral("--retry"), QStringLiteral("2"),
          QStringLiteral("--connect-timeout"), QStringLiteral("30"), QStringLiteral("--max-filesize"),
          QString::fromLatin1(kMaxBytes), QStringLiteral("--output"), outFile, url};
}

QStringList tarArguments(const QString &archive, const QString &destDir) {
  // Сжатие (zip, gzip) tar распознаёт сам: bsdtar Windows и macOS, GNU tar.
  return {QStringLiteral("-x"), QStringLiteral("-f"), archive, QStringLiteral("-C"), destDir};
}

QString sha256OfFile(const QString &path, QString *error) {
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) {
    if (error) *error = Text::tr("Could not read %1: %2").arg(QDir::toNativeSeparators(path), f.errorString());
    return QString();
  }
  QCryptographicHash hash(QCryptographicHash::Sha256);
  if (!hash.addData(&f)) {
    if (error) *error = Text::tr("Could not read %1").arg(QDir::toNativeSeparators(path));
    return QString();
  }
  return QString::fromLatin1(hash.result().toHex());
}

bool fetchManifest(const Programs &programs, const std::atomic<bool> &cancel, QByteArray *json, QString *error) {
  if (error) error->clear();
  if (!programsAvailable(programs, error)) return false;
  QTemporaryDir tmp;
  if (!tmp.isValid()) {
    if (error) *error = Text::tr("Could not create a temporary folder: %1").arg(tmp.errorString());
    return false;
  }
  if (!download(programs, manifestUrl(), tmp.path(), QStringLiteral("plugins.json"), cancel, error)) return false;
  QFile f(QDir(tmp.path()).filePath(QStringLiteral("plugins.json")));
  if (!f.open(QIODevice::ReadOnly)) {
    if (error) *error = Text::tr("Could not read %1: %2").arg(QStringLiteral("plugins.json"), f.errorString());
    return false;
  }
  if (json) *json = f.read(1024 * 1024);
  return true;
}

bool placePlugin(const QString &extractedRoot, Tool t, const QString &targetDir, QString *error) {
  const Info &inf = info(t);
  const QDir from(QDir(extractedRoot).filePath(inf.id));
  for (const QString &program : inf.programs) {
    if (!QFileInfo(from.filePath(exeName(program))).isFile()) {
      if (error) *error = Text::tr("The downloaded archive does not contain %1.").arg(inf.id + QLatin1Char('/') + exeName(program));
      return false;
    }
  }
  for (const QString &dir : inf.dirs) {
    if (!QFileInfo(from.filePath(dir)).isDir()) {
      if (error) *error = Text::tr("The downloaded archive does not contain the folder %1.").arg(inf.id + QLatin1Char('/') + dir);
      return false;
    }
  }
  if (!copyDirReplacing(from.path(), targetDir, error)) return false;
  for (const QString &program : inf.programs) {   // право на запуск (tar его сохраняет, но вдруг нет)
    const QString path = QDir(targetDir).filePath(exeName(program));
    QFile::setPermissions(path, QFile::permissions(path) | QFileDevice::ExeOwner | QFileDevice::ExeUser |
                                    QFileDevice::ExeGroup | QFileDevice::ExeOther);
  }
  return true;
}

bool install(Tool t, const Package &p, const QString &targetDir, const Programs &programs,
             const std::atomic<bool> &cancel, const std::function<void(const QString &)> &stage, QString *error) {
  if (error) error->clear();
  const QString name = info(t).name;
  auto fail = [&](const QString &why) { if (error) *error = why; return false; };
  if (p.url.isEmpty() || p.sha256.isEmpty() || !plainName(p.file))
    return fail(Text::tr("No download is available for %1.").arg(name));
  if (!p.url.startsWith(QStringLiteral("https://"))) return fail(Text::tr("Only https downloads are allowed."));
  if (targetDir.isEmpty()) return fail(Text::tr("The data folder of ChromaZ is not available."));
  if (!programsAvailable(programs, error)) return false;

  // Рабочий каталог — временный, в аргументах только относительные ASCII-имена.
  QTemporaryDir tmp;
  if (!tmp.isValid()) return fail(Text::tr("Could not create a temporary folder: %1").arg(tmp.errorString()));
  const QDir work(tmp.path());
  QString why;

  if (stage) stage(Text::tr("Downloading %1 %2…").arg(name, p.version));
  if (!download(programs, p.url, work.path(), p.file, cancel, error)) return false;

  if (stage) stage(Text::tr("Checking the downloaded file…"));
  const QString actual = sha256OfFile(work.filePath(p.file), &why);
  if (actual.isEmpty()) return fail(why);
  if (actual.compare(p.sha256, Qt::CaseInsensitive) != 0) {
    QFile::remove(work.filePath(p.file));
    return fail(Text::tr("The downloaded file is damaged or not the expected one (SHA-256 %1 instead of %2). "
                        "Nothing was installed.").arg(actual, p.sha256));
  }
  if (cancel.load()) return false;

  if (stage) stage(Text::tr("Unpacking…"));
  if (!work.mkdir(QStringLiteral("extracted"))) return fail(Text::tr("Could not create a temporary folder."));
  if (!ToolIO::runProgram(programs.tar, tarArguments(p.file, QStringLiteral("extracted")), work.path(), cancel,
                          QStringLiteral("tar"), &why)) {
    if (cancel.load()) return false;
    return fail(Text::tr("Could not unpack the archive.\n%1").arg(why));
  }
  return placePlugin(work.filePath(QStringLiteral("extracted")), t, targetDir, error);
}

} // namespace ExternalTools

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
#include <QTemporaryDir>

namespace {
// Сообщения для окна (контекст перевода ExternalTools); в пакетном режиме переводчика нет — по-английски.
struct Text {
  Q_DECLARE_TR_FUNCTIONS(ExternalTools)
};
} // namespace

namespace ExternalTools {

const Info &info(Tool t) {
  // Bowtie 2 v2.5.5 — официальный архив для Windows (mingw, x86_64). GPL-3.0: программа не входит в
  // пакеты ChromaZ, пользователь скачивает её сам по кнопке.
  static const Info bowtie2{Tool::Bowtie2, QStringLiteral("bowtie2"), QStringLiteral("Bowtie 2"),
                            Text::tr("bowtie2-align-s and bowtie2-build-s"), QStringLiteral("GPL-3.0"),
                            QStringLiteral("https://github.com/BenLangmead/bowtie2"),
                            QStringLiteral("sudo apt install bowtie2"), QStringLiteral("brew install bowtie2"),
                            Download{QStringLiteral("2.5.5"),
                                     QStringLiteral("https://github.com/BenLangmead/bowtie2/releases/download/v2.5.5/"
                                                    "bowtie2-2.5.5-mingw-x86_64.zip"),
                                     QStringLiteral("77bfac3a84c54f4032ee851c19917802decc1b28083ce17a5f92a0c4d729bdba"),
                                     57LL * 1024 * 1024,
                                     {QStringLiteral("bowtie2-align-s.exe"), QStringLiteral("bowtie2-build-s.exe")},
                                     {QStringLiteral("LICENSE")},
                                     {},
                                     false}};
  // minimap2 для Windows (статическая сборка mingw-w64 из неизменённых исходников) собирает проект
  // ChromaZ: workflow .github/workflows/tools.yml, предрелиз tools-minimap2-<версия>. SHA-256 zip
  // вносится сюда после первого запуска workflow; пока его нет, кнопка «Download…» скрыта.
  static const Info minimap2{Tool::Minimap2, QStringLiteral("minimap2"), QStringLiteral("minimap2"),
                             QStringLiteral("minimap2"), QStringLiteral("MIT"),
                             QStringLiteral("https://github.com/lh3/minimap2"),
                             QStringLiteral("sudo apt install minimap2"), QStringLiteral("brew install minimap2"),
                             Download{QStringLiteral("2.31"),
                                      QStringLiteral("https://github.com/zajakin/ChromaZ/releases/download/"
                                                     "tools-minimap2-2.31/minimap2-2.31-win64.zip"),
                                      QString(),   // SHA-256 zip — после запуска tools.yml
                                      1LL * 1024 * 1024,
                                      {QStringLiteral("minimap2.exe")},
                                      {QStringLiteral("LICENSE.txt"), QStringLiteral("THIRD-PARTY-zlib.txt"),
                                       QStringLiteral("THIRD-PARTY-mingw-w64.txt"), QStringLiteral("README.txt")},
                                      {},
                                      true}};
  // Primer3 для Windows — тоже собственная статическая сборка из неизменённых исходников (официальный
  // primer3_core.exe требует DLL MinGW, которых нет в архиве): tools.yml, предрелиз
  // tools-primer3-<версия>. Вместе с программой нужен каталог параметров primer3_config/.
  static const Info primer3{Tool::Primer3, QStringLiteral("primer3"), QStringLiteral("Primer3"),
                            Text::tr("primer3_core and its primer3_config folder"), QStringLiteral("GPL-2.0-or-later"),
                            QStringLiteral("https://github.com/primer3-org/primer3"),
                            QStringLiteral("sudo apt install primer3"), QStringLiteral("brew install primer3"),
                            Download{QStringLiteral("2.6.1"),
                                     QStringLiteral("https://github.com/zajakin/ChromaZ/releases/download/"
                                                    "tools-primer3-2.6.1/primer3-2.6.1-win64.zip"),
                                     QString(),   // SHA-256 zip — после запуска tools.yml
                                     1LL * 1024 * 1024,
                                     {QStringLiteral("primer3_core.exe")},
                                     {QStringLiteral("LICENSE"), QStringLiteral("LICENSE_GPL3_for_Amplicon3"),
                                      QStringLiteral("THIRD-PARTY-mingw-w64.txt"), QStringLiteral("README.txt")},
                                     {QStringLiteral("primer3_config")},
                                     true}};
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
// Загрузка

bool canDownload(Tool t) {
#ifdef Q_OS_WIN
  const Download &d = info(t).windows;
  return !d.url.isEmpty() && !d.sha256.isEmpty();
#else
  Q_UNUSED(t);
  return false;
#endif
}

QString downloadWhat(Tool t, bool brief) {
  const Info &inf = info(t);
  const Download &d = inf.windows;
  if (d.builtByChromaZ)   // не официальный архив программы: так и говорим
    return brief ? Text::tr("%1, built by ChromaZ from the unmodified sources").arg(d.version)
                 : Text::tr("%1 %2 built by the ChromaZ project from the unmodified sources").arg(inf.name, d.version);
  return brief ? Text::tr("official %1 archive").arg(d.version)
               : Text::tr("the official %1 %2 archive").arg(inf.name, d.version);
}

QString keptItems(const Download &d, bool withOptional) {
  QStringList items = d.files;
  for (const QString &dir : d.dirs) items << Text::tr("the %1 folder").arg(dir);
  if (withOptional) items += d.optionalFiles;
  return items.join(QStringLiteral(", "));
}

QString installDir(Tool t) {
  const QString data = AppPaths::dataDir();
  return data.isEmpty() ? QString() : QDir(data).filePath(info(t).id);
}

Programs systemPrograms() {
#ifdef Q_OS_WIN
  // Только полные пути из System32: программа с тем же именем в PATH или в рабочем каталоге не
  // должна подменить загрузчик.
  const QString root = qEnvironmentVariable("SystemRoot", QStringLiteral("C:\\Windows"));
  const QDir sys(QDir(root).filePath(QStringLiteral("System32")));
  return Programs{sys.filePath(QStringLiteral("curl.exe")), sys.filePath(QStringLiteral("tar.exe"))};
#else
  return Programs{};
#endif
}

QStringList curlArguments(const QString &url, const QString &outFile) {
  // --fail: ошибка HTTP — ненулевой код; только https, перенаправления — тоже только на https.
  return {QStringLiteral("--fail"), QStringLiteral("--location"), QStringLiteral("--silent"),
          QStringLiteral("--show-error"), QStringLiteral("--proto"), QStringLiteral("=https"),
          QStringLiteral("--proto-redir"), QStringLiteral("=https"), QStringLiteral("--retry"), QStringLiteral("2"),
          QStringLiteral("--connect-timeout"), QStringLiteral("30"), QStringLiteral("--output"), outFile, url};
}

QStringList tarArguments(const QString &archive, const QString &destDir) {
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

namespace {

QString findDir(const QString &root, const QString &name) {
  QDirIterator it(root, QDir::Dirs | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
  while (it.hasNext()) {
    const QString path = it.next();
    if (QFileInfo(path).fileName().compare(name, Qt::CaseInsensitive) == 0) return path;
  }
  return QString();
}

// Каталог целиком (с подкаталогами); прежний каталог с тем же именем удаляется.
bool copyDirReplacing(const QString &from, const QString &to, QString *error) {
  QDir old(to);
  if (old.exists() && !old.removeRecursively()) {
    if (error) *error = Text::tr("Could not replace %1 (is the program running?)").arg(QDir::toNativeSeparators(to));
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

QString findFile(const QString &root, const QString &name) {
  QDirIterator it(root, QDir::Files | QDir::Hidden, QDirIterator::Subdirectories);
  while (it.hasNext()) {
    const QString path = it.next();
    if (QFileInfo(path).fileName().compare(name, Qt::CaseInsensitive) == 0) return path;
  }
  return QString();
}

bool copyReplacing(const QString &from, const QString &to, QString *error) {
  if (QFileInfo::exists(to) && !QFile::remove(to)) {
    if (error) *error = Text::tr("Could not replace %1 (is the program running?)").arg(QDir::toNativeSeparators(to));
    return false;
  }
  if (!QFile::copy(from, to)) {
    if (error) *error = Text::tr("Could not copy %1 to %2").arg(QFileInfo(from).fileName(), QDir::toNativeSeparators(to));
    return false;
  }
  return true;
}

} // namespace

bool collectFiles(const QString &extractedRoot, const Download &d, const QString &targetDir, QString *error) {
  std::vector<std::pair<QString, QString>> plan;   // откуда → имя в targetDir
  QString programDir;
  for (const QString &name : d.files) {
    const QString path = findFile(extractedRoot, name);
    if (path.isEmpty()) {
      if (error) *error = Text::tr("The downloaded archive does not contain %1.").arg(name);
      return false;
    }
    if (programDir.isEmpty()) programDir = QFileInfo(path).absolutePath();
    plan.emplace_back(path, QFileInfo(path).fileName());
  }
  for (const QString &name : d.optionalFiles) {
    const QString path = findFile(extractedRoot, name);
    if (!path.isEmpty()) plan.emplace_back(path, QFileInfo(path).fileName());
  }
  std::vector<std::pair<QString, QString>> dirPlan;   // каталоги: откуда → имя в targetDir
  for (const QString &name : d.dirs) {
    const QString path = findDir(extractedRoot, name);
    if (path.isEmpty()) {
      if (error) *error = Text::tr("The downloaded archive does not contain the folder %1.").arg(name);
      return false;
    }
    dirPlan.emplace_back(path, QFileInfo(path).fileName());
  }
  // Библиотеки рядом с программой (если сборка не статическая) — иначе она не запустится.
  if (!programDir.isEmpty()) {
    const QFileInfoList dlls = QDir(programDir).entryInfoList({QStringLiteral("*.dll")}, QDir::Files);
    for (const QFileInfo &dll : dlls) plan.emplace_back(dll.absoluteFilePath(), dll.fileName());
  }
  if (!QDir().mkpath(targetDir)) {
    if (error) *error = Text::tr("Could not create %1").arg(QDir::toNativeSeparators(targetDir));
    return false;
  }
  for (const auto &[from, name] : plan)
    if (!copyReplacing(from, QDir(targetDir).filePath(name), error)) return false;
  for (const auto &[from, name] : dirPlan)
    if (!copyDirReplacing(from, QDir(targetDir).filePath(name), error)) return false;
  return true;
}

bool install(const QString &name, const Download &d, const QString &targetDir, const Programs &programs,
             const std::atomic<bool> &cancel, const std::function<void(const QString &)> &stage, QString *error) {
  if (error) error->clear();
  auto fail = [&](const QString &why) { if (error) *error = why; return false; };
  if (d.url.isEmpty() || d.sha256.isEmpty()) return fail(Text::tr("No download is available for %1.").arg(name));
  if (!d.url.startsWith(QStringLiteral("https://"))) return fail(Text::tr("Only https downloads are allowed."));
  if (targetDir.isEmpty()) return fail(Text::tr("The data folder of ChromaZ is not available."));
  if (programs.curl.isEmpty() || !QFileInfo(programs.curl).isFile() || programs.tar.isEmpty() || !QFileInfo(programs.tar).isFile())
    return fail(Text::tr("The download needs curl.exe and tar.exe from Windows (Windows 10 version 1803 or later). "
                               "Download the archive in a browser instead and choose its folder with Browse."));

  // Рабочий каталог — временный, в аргументах только относительные ASCII-имена.
  QTemporaryDir tmp;
  if (!tmp.isValid()) return fail(Text::tr("Could not create a temporary folder: %1").arg(tmp.errorString()));
  const QDir work(tmp.path());
  QString why;

  if (stage) stage(Text::tr("Downloading %1 %2…").arg(name, d.version));
  if (!ToolIO::runProgram(programs.curl, curlArguments(d.url, QStringLiteral("download.zip")), work.path(), cancel,
                          QStringLiteral("curl"), &why)) {
    if (cancel.load()) return false;
    return fail(Text::tr("The download failed. Check the internet connection.\n%1").arg(why));
  }

  if (stage) stage(Text::tr("Checking the downloaded file…"));
  const QString actual = sha256OfFile(work.filePath(QStringLiteral("download.zip")), &why);
  if (actual.isEmpty()) return fail(why);
  if (actual.compare(d.sha256, Qt::CaseInsensitive) != 0) {
    QFile::remove(work.filePath(QStringLiteral("download.zip")));
    return fail(Text::tr("The downloaded file is damaged or not the expected one (SHA-256 %1 instead of %2). "
                        "Nothing was installed.").arg(actual, d.sha256));
  }
  if (cancel.load()) return false;

  if (stage) stage(Text::tr("Unpacking…"));
  if (!work.mkdir(QStringLiteral("extracted"))) return fail(Text::tr("Could not create a temporary folder."));
  if (!ToolIO::runProgram(programs.tar, tarArguments(QStringLiteral("download.zip"), QStringLiteral("extracted")), work.path(),
                          cancel, QStringLiteral("tar"), &why)) {
    if (cancel.load()) return false;
    return fail(Text::tr("Could not unpack the archive.\n%1").arg(why));
  }
  if (!collectFiles(work.filePath(QStringLiteral("extracted")), d, targetDir, &why)) return fail(why);
  return true;
}

} // namespace ExternalTools

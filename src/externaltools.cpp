#include "externaltools.h"
#include "bowtie2.h"
#include <QFileInfo>

namespace ExternalTools {

const Info &info(Tool t) {
  static const Info bowtie2{Tool::Bowtie2, QStringLiteral("bowtie2"), QStringLiteral("Bowtie 2"),
                            QStringLiteral("bowtie2-align-s and bowtie2-build-s"), QStringLiteral("GPL-3.0"),
                            QStringLiteral("https://github.com/BenLangmead/bowtie2"),
                            QStringLiteral("sudo apt install bowtie2"), QStringLiteral("brew install bowtie2")};
  static const Info minimap2{Tool::Minimap2, QStringLiteral("minimap2"), QStringLiteral("minimap2"),
                             QStringLiteral("minimap2"), QStringLiteral("MIT"),
                             QStringLiteral("https://github.com/lh3/minimap2"),
                             QStringLiteral("sudo apt install minimap2"), QStringLiteral("brew install minimap2")};
  return t == Tool::Bowtie2 ? bowtie2 : minimap2;
}

std::vector<Tool> supported() { return {Tool::Bowtie2}; }

Located locate(Tool t, const QString &preferredDir) {
  Located l;
  if (t == Tool::Bowtie2) {
    const Bowtie2::Tools bt = Bowtie2::locate(preferredDir);
    if (bt.found()) {
      l.found = true;
      l.paths = {bt.align, bt.build};
      l.dir = QFileInfo(bt.align).absolutePath();
    }
  }
  return l;
}

QString version(Tool t, const Located &where) {
  if (!where.found) return QString();
  if (t == Tool::Bowtie2) return Bowtie2::version(Bowtie2::Tools{where.paths.value(0), where.paths.value(1)});
  return QString();
}

} // namespace ExternalTools

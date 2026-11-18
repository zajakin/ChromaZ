#include "apppaths.h"
#include <QStandardPaths>

namespace AppPaths {

QString dataDir() {
  return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
}

} // namespace AppPaths

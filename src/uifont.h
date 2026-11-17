#ifndef UIFONT_H
#define UIFONT_H

#include <QFont>
#include <QFontDatabase>

// Системный моноширинный шрифт нужного размера. Семейства «Monospace» нет на Windows и macOS:
// QFont("Monospace") там подменялся пропорциональным шрифтом, и колонки последовательностей
// и таблиц, выровненные пробелами, разъезжались.
inline QFont monoFont(int pointSize, QFont::Weight weight = QFont::Normal) {
  QFont f = QFontDatabase::systemFont(QFontDatabase::FixedFont);
  f.setPointSize(pointSize);
  f.setWeight(weight);
  return f;
}

#endif // UIFONT_H

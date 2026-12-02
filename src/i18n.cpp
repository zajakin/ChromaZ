#include "i18n.h"
#include <QCoreApplication>
#include <QDir>
#include <QLocale>
#include <QTranslator>

namespace I18n {

namespace {
QString g_current = QStringLiteral("en");
}

QString current() { return g_current; }

QStringList availableLanguages() {
  QStringList codes;
  const QStringList files = QDir(QStringLiteral(":/i18n")).entryList({QStringLiteral("chromaz_*.qm")}, QDir::Files, QDir::Name);
  for (const QString &f : files) {
    const QString code = f.mid(8, f.length() - 8 - 3);   // chromaz_ru.qm → ru
    if (code != QLatin1String("en")) codes << code;      // chromaz_en.qm — только формы множественного числа
  }
  return codes;
}

namespace {
// Перевод для языка системы code: точное совпадение («zh_CN», «pt_BR»), язык без региона («ru-RU» → «ru»),
// затем вариант того же языка с той же письменностью («zh», «zh-Hans-CN» → «zh_CN»; «zh-TW» — нет:
// традиционные иероглифы). Пусто — перевода нет.
QString matchAvailable(const QString &code, const QStringList &available) {
  QString full = code.trimmed();
  full.replace(QLatin1Char('-'), QLatin1Char('_'));
  for (const QString &a : available)
    if (a.compare(full, Qt::CaseInsensitive) == 0) return a;
  const QString lang = full.section(QLatin1Char('_'), 0, 0).toLower();
  if (available.contains(lang)) return lang;
  const QLocale::Script script = QLocale(full).script();
  for (const QString &a : available)
    if (a.section(QLatin1Char('_'), 0, 0).toLower() == lang && QLocale(a).script() == script) return a;
  return QString();
}
} // namespace

QString chooseLanguage(const QString &setting, const QStringList &uiLanguages, const QStringList &available) {
  const QString s = setting.trimmed();
  if (!s.isEmpty() && s.compare(QLatin1String("auto"), Qt::CaseInsensitive) != 0) {
    for (const QString &a : available)
      if (a.compare(s, Qt::CaseInsensitive) == 0) return a;
    return QStringLiteral("en");
  }
  for (const QString &ui : uiLanguages) {
    const QString lang = QString(ui).replace(QLatin1Char('-'), QLatin1Char('_')).section(QLatin1Char('_'), 0, 0).toLower();
    if (lang == QLatin1String("en")) break;   // английский выше в списке — переводить не нужно
    const QString code = matchAvailable(ui, available);
    if (!code.isEmpty()) return code;
  }
  return QStringLiteral("en");
}

bool install(QCoreApplication &app, const QString &code) {
  const QString lang = code.isEmpty() ? QStringLiteral("en") : code;
  auto *own = new QTranslator(&app);
  if (!own->load(QStringLiteral(":/i18n/chromaz_%1.qm").arg(lang))) {
    delete own;
    if (lang != QLatin1String("en")) install(app, QStringLiteral("en"));   // хотя бы английские формы
    return false;
  }
  if (lang != QLatin1String("en")) {
    auto *qt = new QTranslator(&app);
    if (qt->load(QStringLiteral(":/i18n/qtbase_%1.qm").arg(lang))) app.installTranslator(qt);
    else delete qt;
  }
  app.installTranslator(own);
  g_current = lang;
  return true;
}

QString nativeName(const QString &code) {
  if (code == QLatin1String("en")) return QStringLiteral("English");
  // Названия, которые данные локалей Qt дают неудобными: испанский — «español de España»; у китайского
  // название языка одно, а письменности две — в меню видно, какая.
  if (code == QLatin1String("es")) return QStringLiteral("Español");
  if (code.compare(QLatin1String("zh_CN"), Qt::CaseInsensitive) == 0) return QStringLiteral("简体中文");
  if (code.compare(QLatin1String("zh_TW"), Qt::CaseInsensitive) == 0) return QStringLiteral("繁體中文");
  const QLocale locale(code);
  QString name = locale.nativeLanguageName();
  if (name.isEmpty()) return code;
  name[0] = name[0].toUpper();
  if (code.contains(QLatin1Char('_')) && !locale.nativeTerritoryName().isEmpty())
    name += QStringLiteral(" (%1)").arg(locale.nativeTerritoryName());   // «Português (Brasil)»
  return name;
}

} // namespace I18n

#ifndef I18N_H
#define I18N_H

#include <QString>
#include <QStringList>

class QCoreApplication;

// Перевод интерфейса (Qt Linguist): в ресурсах :/i18n/ лежат chromaz_<код>.qm (из translations/*.ts) и
// qtbase_<код>.qm из установки Qt (стандартные окна и кнопки). Английский — язык исходного текста.
// Только QtCore.
namespace I18n {

// Ключ настройки языка: «auto» (по умолчанию) или код языка.
inline constexpr const char *kSettingKey = "language";

// Коды языков, для которых в ресурсах есть перевод ChromaZ («ru», …), по алфавиту; без «en».
QStringList availableLanguages();

// Язык интерфейса. setting — «auto» (или пусто) либо код языка; uiLanguages — предпочтения системы по
// порядку (QLocale::system().uiLanguages(): «ru-RU», «ru», «en-US»…); available — коды с переводом.
// «auto» — первый язык системы, который есть в available или английский; результат — код из
// available или «en».
QString chooseLanguage(const QString &setting, const QStringList &uiLanguages, const QStringList &available);

// Ставит переводчики ChromaZ и Qt для языка code (true — поставлен). Для «en» — только английские формы
// множественного числа (chromaz_en.qm); для языка без перевода — тоже они (false).
bool install(QCoreApplication &app, const QString &code);

// Язык интерфейса после install; «en» — английский.
QString current();

// Название языка на нём самом, с прописной буквы: «English», «Русский».
QString nativeName(const QString &code);

} // namespace I18n

#endif // I18N_H

#ifndef PRIMERS_H
#define PRIMERS_H

#include <QString>
#include <QStringList>
#include <vector>

// Библиотека праймеров и поиск сайтов посадки (шаг 6.7). Только QtCore.
struct Primer {
  QString name;
  QString seq;              // 5'→3', прописные; коды IUPAC допускаются
  QString note;             // где садится (у встроенных)
  bool show = true;         // сайты на шапке и обрезка векторных праймеров
  bool builtIn = false;     // встроенный: можно скрыть, нельзя удалить
  bool sessionOnly = false; // добавлен на сеанс (--primers): в настройки не пишется
};

struct PrimerSite {
  int primer = -1;              // номер праймера в списке, переданном в поиск
  int start = 0, end = 0;       // [start, end) в шаблоне без гэпов
  bool reverse = false;         // праймер садится на обратную цепь (сайт — его обратный комплемент)
  std::vector<int> mismatches;  // позиции несовпадений в шаблоне (с 0), по возрастанию
};

namespace Primers {

// Встроенный набор — по списку Addgene https://www.addgene.org/mol-bio-reference/sequencing-primers/
// (ревизия страницы от 22.10.2025).
const std::vector<Primer> &builtIn();

// Последовательность праймера: прописные буквы IUPAC, без пробелов, цифр и знаков.
QString clean(const QString &seq);
// Только коды IUPAC (A C G T U R Y S W K M B D H V N), не пусто.
bool isValidSequence(const QString &seq);

// Сайты праймера в шаблоне без гэпов на обеих цепях. Последние anchor3 оснований 3'-конца должны
// совпадать точно, в остальной части — не больше maxMismatches несовпадений. N (и другие коды
// IUPAC) в праймере совпадают с подходящими основаниями; N в шаблоне — несовпадение. Сайты за
// краями шаблона не считаются. Порядок — по началу сайта.
std::vector<PrimerSite> findSites(const QString &templ, const QString &primer, int maxMismatches = 2, int anchor3 = 8);

// Сайт для таблиц: «+120–139» (прямая цепь) или «−436–455» (обратная), позиции с 1.
QString siteLabel(const PrimerSite &site);
// Список сайтов: «+120–139, −436–455», после maxShown — «, …»; пусто — «—».
QString sitesLabel(const std::vector<PrimerSite> &sites, int maxShown = 3);

// Текст из буфера обмена: строки «имя<TAB>последовательность» (или «имя последовательность») либо FASTA.
std::vector<Primer> parseText(const QString &text);
QString toFasta(const std::vector<Primer> &primers);

// Хранение своих праймеров в настройках: «имя<TAB>последовательность<TAB>показ<TAB>примечание».
QStringList toSettings(const std::vector<Primer> &custom);
std::vector<Primer> fromSettings(const QStringList &lines);

} // namespace Primers

#endif // PRIMERS_H

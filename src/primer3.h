#ifndef PRIMER3_H
#define PRIMER3_H

#include <QByteArray>
#include <QString>
#include <QStringList>
#include <atomic>
#include <utility>
#include <vector>

// Primer3 (primer3_core, GPL-2.0-or-later) — внешняя программа подбора праймеров, в пакеты ChromaZ
// не входит (шаг 6.16). Ввод и вывод — Boulder-IO («ТЕГ=значение», запись кончается строкой «=»)
// через stdin и stdout. Только QtCore.
namespace Primer3 {

struct Tool {
  QString program;      // primer3_core
  QString configDir;    // каталог термодинамических параметров primer3_config/, с завершающим «/»
  bool found() const { return !program.isEmpty() && !configDir.isEmpty(); }
};

// Каталоги поиска программы по порядку: preferredDir → $CHROMAZ_PRIMER3_DIR → <каталог данных>/primer3
// → <каталог приложения>/primer3 и сам каталог приложения → на macOS /opt/homebrew/bin и
// /usr/local/bin. Если нигде нет — поиск в PATH.
QStringList searchDirs(const QString &preferredDir = QString());
// Программа считается найденной, только если найден и её каталог параметров.
Tool locate(const QString &preferredDir = QString());
// Каталог параметров (в нём есть stack.ds) для программы: рядом с ней primer3_config/, затем
// ../share/primer3/primer3_config/, /etc/primer3_config/, /opt/primer3_config/,
// /usr/share/primer3/primer3_config/, /usr/local/share/primer3/primer3_config/,
// /opt/homebrew/share/primer3/primer3_config/. Пусто — не найден.
QString findConfigDir(const QString &program);
bool isConfigDir(const QString &dir);
// «2.6.1» из строки «libprimer3 release 2.6.1» (primer3_core --about); пусто — не удалось.
QString version(const QString &program);
QString parseVersion(const QString &aboutLine);

using Tags = std::vector<std::pair<QString, QString>>;

struct Oligo {
  QString seq;              // 5'→3'
  int start = -1;           // [start, start + length) на прямой цепи шаблона (с 0); -1 — без шаблона
  int length = 0;
  bool reverse = false;     // правый праймер: его сайт — обратный комплемент, читает влево
  double tm = 0, gc = 0;
  double selfAny = 0, selfEnd = 0, hairpin = 0;   // Tm вторичных структур, °C (*_TH)
  double endStability = 0;  // ΔG 5 оснований 3'-конца, ккал/моль
  double penalty = 0;
  QString problems;         // PRIMER_*_PROBLEMS (check_primers), без завершающей «;»
};

struct Pair {
  Oligo left, right;
  int productSize = 0;
  double complAny = 0, complEnd = 0, productTm = 0, penalty = 0;
};

struct Record {
  QString id;                        // SEQUENCE_ID
  bool hasTemplate = false;          // во вводе был SEQUENCE_TEMPLATE
  std::vector<Oligo> lefts, rights;  // PRIMER_LEFT_i и PRIMER_RIGHT_i по порядку i
  std::vector<Pair> pairs;           // PRIMER_PAIR_i (generic): левый и правый с тем же i
  QString error;                     // PRIMER_ERROR
  QStringList warnings;              // PRIMER_WARNING, по одному предупреждению
  QStringList explain;               // «Left: considered 100, …», «Right: …», «Pair: …»
};

// Ввод для primer3_core: записи по порядку; к тегам каждой добавляются
// PRIMER_THERMODYNAMIC_PARAMETERS_PATH=<configPath>, PRIMER_FIRST_BASE_INDEX=0 и
// PRIMER_EXPLAIN_FLAG=1 (если их нет), запись кончается строкой «=». Тег с переводом строки в
// значении или с именем не из [A-Z0-9_] пропускается.
QByteArray input(const std::vector<Tags> &records, const QString &configPath);
// Разбор вывода: по записи на каждую строку «=». Правый праймер «PRIMER_RIGHT_i=конец,длина» —
// индекс последнего (самого правого) основания, его начало — конец − длина + 1.
std::vector<Record> parseOutput(const QByteArray &output);

// Запуск «primer3_core --strict_tags» (рабочий каталог — родитель каталога параметров, путь к нему
// передаётся относительным, чтобы не зависеть от кодировки пути). Можно вызывать из рабочего потока.
// false — сбой запуска или программы (причина в *error) либо отмена (*error пуст). Ошибки отдельных
// записей (PRIMER_ERROR) — в Record::error, результат при этом true.
bool run(const Tool &tool, const std::vector<Tags> &records, const std::atomic<bool> &cancel,
         std::vector<Record> *out, QString *error, int timeoutMs = 300000);

// ---- задания ----

struct Conditions {               // окно «Tm Conditions» ChromaZ; dNTP — по умолчанию Primer3 (0,6 мМ)
  double naMM = 50.0, mgMM = 1.5, primerNM = 250.0;
};

struct Common {
  QString name;                   // SEQUENCE_ID
  QString templ;                  // шаблон без гэпов; всё, кроме A/C/G/T, передаётся как N
  std::vector<int> quality;       // Phred по основаниям шаблона (или пусто): праймеры — только по Q ≥ 20
  int sizeMin = 18, sizeOpt = 20, sizeMax = 25;
  double tmMin = 57.0, tmOpt = 60.0, tmMax = 63.0;
  Conditions cond;
};

// Пары праймеров для ПЦР вокруг цели [targetStart, targetStart + targetLength) (generic).
// productMin/productMax ≤ 0 — от длины цели + 40 до длины цели + 400. Праймеры ищутся только в
// участке, из которого продукт ещё может получиться (SEQUENCE_INCLUDED_REGION).
Tags pcrTags(const Common &c, int targetStart, int targetLength, int productMin, int productMax, int numReturn);
// Праймеры для секвенирования, покрывающие цели (начало, длина) (pick_sequencing_primers);
// readLength — PRIMER_SEQUENCING_SPACING.
Tags sequencingTags(const Common &c, const std::vector<std::pair<int, int>> &targets, int readLength,
                    int lead = 50, int interval = 250, int accuracy = 20);
// Проверка одного праймера без шаблона (check_primers, PRIMER_PICK_ANYWAY): Tm, GC, димеры, шпилька,
// стабильность 3'-конца и замечания Primer3. Сайты на шаблоне ищет ChromaZ (Primers::findSites).
Tags checkTags(const QString &name, const QString &primer, const Conditions &cond);
// Почему праймер нельзя передать Primer3 (пусто — можно): только A/C/G/T/N и не длиннее
// kMaxPrimerLength. Ошибка в одной записи останавливает primer3_core на ней (следующие записи не
// обрабатываются), поэтому праймеры проверяются заранее.
QString checkProblem(const QString &primer);
inline constexpr int kMaxPrimerLength = 36;   // встроенный предел длины праймера в Primer3 2.6

// Слабо прочитанные участки шаблона (для «Design sequencing primers for weak regions»): позиции с
// глубиной меньше minDepth или средним качеством меньше minQ (meanQ < 0 — нет данных, не слабая).
// Участки, между которыми меньше mergeGap оснований, сливаются. Результат — (начало, длина) с 0.
std::vector<std::pair<int, int>> weakRegions(const std::vector<int> &depth, const std::vector<float> &meanQ,
                                             int minDepth = 2, double minQ = 20.0, int mergeGap = 50);

} // namespace Primer3

#endif // PRIMER3_H

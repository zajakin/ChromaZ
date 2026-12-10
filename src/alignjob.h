#ifndef ALIGNJOB_H
#define ALIGNJOB_H

#include <atomic>
#include <functional>
#include <vector>
#include <QString>
#include "alignmentengine.h"

// Вычислительное ядро выравнивания ридов. Не зависит от GUI и может выполняться в любом потоке.

struct AlignJobTrackIn {
  QString rawSeq;                 // последовательность рида; ' ' — удалённые пользователем основания
  bool fixedOrientation = false;  // ориентация задана вручную / Auto RC выключен
  bool fixedRC = false;           // при fixedOrientation: true — использовать обратный комплемент
  std::vector<int> qual;          // Phred по символам rawSeq — только для внешних программ (FASTQ)
};

struct AlignJobInput {
  std::vector<AlignJobTrackIn> tracks;
  QString reference;              // референс без гэпов; пусто — автоматический (затравка — chooseAutoSeed)
  AlignmentAlgorithm algo = AlignmentAlgorithm::OverlapCAP3;
  bool autoRC = true;
  int refineIterations = 0;       // число итераций уточнения (только для автоматического референса)
  int threads = 0;                // 0 — по числу ядер
  double minIdentity = 45.0;      // риды ниже порога не участвуют в уточнении консенсуса
  // Внешние программы (algo == Bowtie2 / Minimap2) находит вызывающий код; пусто — не найдены.
  QString bowtie2Align;           // bowtie2-align-s
  QString bowtie2Build;           // bowtie2-build-s
  QString minimap2;
  QString minimap2Preset = QStringLiteral("map-ont");
};

// Длинные риды (нанопоровые, PacBio): свисающий за край референса конец длиннее kMaxOverhang
// оснований не разворачивается в колонки, а отрезается от рида (как обрезка по качеству).
inline constexpr int kLongReadLength = 2000;   // риды Сэнгера короче — не затрагиваются
inline constexpr int kMaxOverhang = 100;

struct AlignJobTrackOut {
  bool valid = false;             // false — у рида нет последовательности
  bool unaligned = false;         // внешняя программа рид не выровняла: он размещён без гэпов с начала референса
  int trimLeft = 0;               // длинный рид: отрезать столько символов rawSeq слева (исходная ориентация)
  int trimRight = 0;              // … и справа; выравнивание уже без них
  int clippedBases = 0;           // сколько оснований отрезано за краями референса
  bool isRC = false;
  double identity = 0.0;
  int score = 0;
  QString alignedRef;             // попарное выравнивание с референсом (без master-колонок)
  QString alignedRead;            // удалённые основания возвращены как ' '
};

struct AlignJobOutput {
  bool cancelled = false;
  QString error;                  // непусто — задание не выполнено (нехватка памяти и т. п.)
  QString info;                   // сводка для строки состояния (может быть пустой)
  QString reference;              // итоговый референс без гэпов
  bool autoReference = false;
  int refineRounds = 0;
  std::vector<AlignJobTrackOut> tracks;
};

using AlignProgressFn = std::function<void(int done, int total, const QString &stage)>;

// Бюджет памяти на матрицы динамического программирования всех потоков задания.
inline constexpr double kAlignMemoryBudgetBytes = 2.0 * 1024 * 1024 * 1024;

// Оценка памяти одного попарного выравнивания (референс refLen против рида readLen); 0 — алгоритм
// не хранит полную матрицу (Wavefront) или выравнивает внешняя программа, и не проверяется.
double estimateAlignmentBytes(AlignmentAlgorithm algo, qint64 refLen, qint64 readLen);

AlignJobOutput runAlignJob(const AlignJobInput &input, const std::atomic<bool> &cancel,
                           const AlignProgressFn &progress = {});

// Затравка автоматического референса: номер рида в reads (без гэпов), −1 — все пустые. Обычно это
// самый длинный рид. Но если с другим ридом связано больше ридов (общих канонических k-меров длины
// kSeedKmer — не меньше kSeedMinShared, в любой цепи), затравка — самый длинный из самых связанных.
// Так в наборе ридов нескольких клонов (прямые риды с общим участком вектора и обратный рид одного
// клона) затравкой не становится обратный рид, с которым остальные не перекрываются: они легли бы на
// него шумом (около 55 % идентичности при штрафах перекрытия) и прошли бы порог Min Id%. С одним
// шаблоном все риды связаны одинаково — затравка прежняя.
inline constexpr int kSeedKmer = 16;
inline constexpr int kSeedMinShared = 8;
inline constexpr double kSeedMaxWork = 3e8;   // (число ридов − 1) × сумма длин; больше — самый длинный рид
int chooseAutoSeed(const std::vector<QString> &reads);

// Общий "master"-референс: референс плюс все вставки ридов; masterReads[k] — строка рида k
// той же длины (для невалидных ридов — пустая).
struct MasterAlignment {
  QString masterRef;
  std::vector<QString> masterReads;
};
MasterAlignment buildMaster(const QString &ungappedRef, const std::vector<AlignJobTrackOut> &tracks);

// Консенсус (без гэпов) по master-выравниванию; голосуют только риды с voter[k] == true.
QString consensusFromMaster(const MasterAlignment &master, const std::vector<bool> &voter);

// Возвращает в выровненный рид удалённые основания (' '), сохраняя порядок символов исходного рида.
// Пустой слот переиспользует соседний гэп, иначе добавляется новая колонка (' ' в риде, '-' в референсе).
void reinsertDeletedBases(QString &alignedRef, QString &alignedRead, const QString &orientedRaw);


// Разделение ридов на контиги (кнопка «Split into Contigs»). Из ридов собирается автоматический контиг
// (референс input.reference не используется); риды с идентичностью не ниже input.minIdentity образуют
// контиг, если их не меньше двух, и с остальными сборка повторяется. Рид, с которым ни один другой не
// прошёл порог (обычно затравка), уходит в несобранные, и сборка повторяется без него. Уточнение — не
// меньше kSplitRefineRounds раундов. Внешние программы
// (Bowtie 2, minimap2) без референса не работают — вместо них используется алгоритм по умолчанию.
// Номера — индексы input.tracks; риды без последовательности — в unassembled.
// Раунды уточнения при разделении (не меньше): без них контиг — один рид-затравка, и рид, который
// перекрывается только с другими ридами контига, а не с затравкой, в контиг не попал бы.
inline constexpr int kSplitRefineRounds = 3;
struct ContigSplit {
  std::vector<std::vector<int>> contigs;   // в порядке сборки; в каждом не меньше двух ридов
  std::vector<int> unassembled;            // по возрастанию
  bool cancelled = false;
  QString error;                           // непусто — сборка не выполнена (нехватка памяти и т. п.)
};
ContigSplit splitIntoContigs(const AlignJobInput &input, const std::atomic<bool> &cancel,
                             const AlignProgressFn &progress = {});

#endif // ALIGNJOB_H

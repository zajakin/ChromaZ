#ifndef CONTIGWIDGET_H
#define CONTIGWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QContextMenuEvent>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QEvent>
#include <vector>
#include <map>
#include <memory>
#include <QtGlobal>
#include <QStringList>
#include <QtTextToSpeech/QTextToSpeech>
#include <QtTextToSpeech/QVoice>
#include <QPagedPaintDevice>
#include <QRegion>
#include "ab1parser.h"
#include "alignmentengine.h"
#include "consensus.h"
#include "heteroplasmy.h"
#include "restriction.h"
#include "seqcoords.h"
#include "trimming.h"
#include "variants.h"
#include "primers.h"
#include "orfs.h"
#include "seqsearch.h"
#include "seqexport.h"
#include "alignjob.h"

class AlignWorker;
class QScrollArea;
struct AlignJobOutput;

// Статистика по колонкам выравнивания (для миникарты и панели покрытия).
struct ColumnStats {
  std::vector<int> depth;      // число ридов контига, покрывающих колонку
  std::vector<float> meanQ;    // средний Phred по колонке; -1 — нет данных о качестве
  int maxDepth = 0;
  double meanDepth = 0.0;      // среднее по покрытым колонкам
  int totalCols = 0;
  int coveredCols = 0;
  int multiCols = 0;           // колонки с глубиной >= 2
  int lowQualCols = 0;         // колонки со средним Phred < 20
  std::vector<float> gc;       // GC % в окне 50 оснований (по консенсусу, без него — по референсу); -1 — нет данных
  double totalGc = -1.0;       // GC % всей последовательности
};

static const int SEL_NONE = -100;
static const int SEL_REF = -1;
static const int SEL_CONSENSUS = -2;
static const int SEL_ORF1 = -3;
static const int SEL_ORF2 = -4;
static const int SEL_ORF3 = -5;
static const int SEL_ORF_REV1 = -6;
static const int SEL_ORF_REV2 = -7;
static const int SEL_ORF_REV3 = -8;
static const int SEL_ORF_B1 = -9;
static const int SEL_ORF_B2 = -10;
static const int SEL_ORF_B3 = -11;
static const int SEL_ORF_BREV1 = -12;
static const int SEL_ORF_BREV2 = -13;
static const int SEL_ORF_BREV3 = -14;
static const int SEL_FEATURES = -15;   // строка аннотаций референса (попадание мышью; не выделяется)
static const int SEL_PRIMERS = -16;    // строка сайтов праймеров (попадание мышью; не выделяется)
static const int SEL_ORF_ARROWS = -17; // строки стрелок ORF (попадание мышью; не выделяется)

// Условия расчёта Tm (шаг 6.7): одна группа настроек для библиотеки праймеров и окна «Properties».
struct TmConditions {
  double naMM = 50.0;       // Na⁺/K⁺, мМ
  double mgMM = 1.5;        // Mg²⁺, мМ
  double primerNM = 250.0;  // праймер, нМ
};

// Результат поиска точечной гетероплазмии в треке (пересчитывается вместе с консенсусом,
// в проект не пишется).
struct TrackHeteroplasmy {
  enum State { Off, NotInContig, NotAligned, NoTrace, OutsideRegion, LowQuality, Analysed };
  struct Hit {
    int column = -1;            // колонка выравнивания
    int refPos = 0;             // позиция референса без гэпов (с 1); 0 — левее референса
    PhCall call;                // call.baseIndex — номер основания в ориентации отображения (с 0)
  };
  State state = Off;
  double meanQuality = -1.0;
  std::vector<Hit> hits;        // по возрастанию колонки
  bool hasHitAt(int column) const;
};

struct AlignedTrack {
  QString filePath;
  QString fileName;
  Ab1Data originalData;
  AlignmentResult alignment;
  bool inContig = true;
  bool overrideRC = false;
  quint64 uid = 0;              // идентификатор в пределах сессии; в проект не пишется
  TrackHeteroplasmy ph;         // переезжает вместе с треком при сортировке и перетаскивании
  bool placedUnaligned = false; // внешняя программа рид не выровняла: размещён без гэпов, вне контига
  int clippedBeyondReference = 0;   // длинный рид: сколько оснований отрезано за краями референса
};

struct SearchMatch {
  int trackId;
  int startCol;
  int length;
};

// Закладка с заметкой (шаг 6.10). С пользовательским референсом закладка привязана к его позициям и
// после перевыравнивания переводится в колонки; с автоматическим контигом — к колонке (может сместиться).
struct Bookmark {
  int refPos = -1;   // первая позиция референса без гэпов (с 1); -1 — закладка в колонке
  int refEnd = -1;   // последняя позиция референса (с 1)
  int col = 0;       // первая колонка
  int length = 1;    // колонок, не меньше 1
  QString note;
};

struct WidgetState {
  QString referenceSeq;
  QString consensusSeq;
  std::vector<SeqFeature> referenceFeatures;
  bool referenceCircular = false;
  std::vector<AlignedTrack> tracks;
  int selTrack;
  int selStartCol;
  int selEndCol;
  bool autoRCEnabled;
  bool showOrfA;
  bool showOrfB;
  bool isAutoReference = false;
  AlignmentAlgorithm currentAlgorithm = AlignmentAlgorithm::OverlapCAP3;
  QString minimap2Preset;
  double minIdentityThreshold = 45.0;
  std::map<int, QChar> consensusOverrides;
  std::vector<Bookmark> bookmarks;
  qint64 bytes = 0;             // оценка занимаемой памяти (для лимита стека отмены)
};

struct PrintExportOptions {
  enum OutputType { PdfFile, SystemPrinter };
  OutputType outputType = PdfFile;
  QString pdfPath = "ChromaZ_Alignment.pdf";
  int basesPerLine = 60;
  bool includeTraces = true;
  bool includeQuality = true;
  bool includeOrfA = true;
  bool includeOrfB = true;
  bool includeRef = true;
  bool includeConsensus = true;
};

class ContigWidget : public QWidget {
  Q_OBJECT
  
public:
  explicit ContigWidget(QWidget *parent = nullptr);
  ~ContigWidget() override;
  
  bool isAligning() const { return worker != nullptr; }
  const ColumnStats &columnStats() const { return stats; }
  const std::vector<int> &snpColumnList() const { return snpColumns; }
  // Колонки, где хотя бы у одного рида контига найдена гетероплазмия (по возрастанию; пусто, если поиск выключен).
  const std::vector<int> &phColumnList() const { return phColumns; }
  bool isHeteroplasmyEnabled() const { return showHeteroplasmy; }
  const PhParams &heteroplasmyParams() const { return phParams; }
  int heteroplasmyRegionStart() const { return phRegionStart; }
  int heteroplasmyRegionEnd() const { return phRegionEnd; }
  void setHeteroplasmyParams(const PhParams &p);
  // Участок поиска в позициях референса без гэпов (с 1); 0 — без ограничения с этой стороны.
  void setHeteroplasmyRegion(int start, int end);
  // Отчёт по текущим параметрам: попадания всех треков и строки для пропущенных треков
  // (считается заново, даже если подсветка выключена).
  std::vector<PhReportRow> heteroplasmyReport() const;
  bool exportHeteroplasmyTsv(const QString &filePath) const;
  // Выделить колонку в треке с этим uid (или в консенсусе, если трека нет) и показать её.
  void showColumnInTrack(int column, quint64 trackUid);
  int leftMargin() const { return leftMarginWidth; }
  double columnWidth() const { return scaleX; }
  bool hasTracks() const { return !tracks.empty(); }
  bool isModified() const { return modifiedFlag; }
  void setModified(bool m);
  int getRefineIterations() const { return refineIterations; }
  // Каталоги с Bowtie 2 и minimap2, выбранные пользователем (пусто — искать в обычных местах).
  void setBowtie2Dir(const QString &dir) { bowtie2Dir = dir; }
  QString getBowtie2Dir() const { return bowtie2Dir; }
  void setMinimap2Dir(const QString &dir) { minimap2Dir = dir; }
  QString getMinimap2Dir() const { return minimap2Dir; }
  QString getMinimap2Preset() const { return minimap2Preset; }
  // Сводка последнего выполненного задания выравнивания для строки состояния (может быть пустой).
  QString lastAlignmentInfo() const { return lastJobInfo; }
  int getThreadCount() const { return threadCount; }
  // Настройки обрезки по качеству (кнопка «✂ Trim Low Quality» и обрезка при загрузке).
  const Trimming::Settings &getTrimSettings() const { return trimSettings; }
  void setTrimSettings(const Trimming::Settings &s) { trimSettings = s; }
  void centerOnColumn(int col);
  bool exportPdfReport(const QString &path, int basesPerLine = 60);
  
  // Предел длины пользовательского референса, п.н.
  static constexpr int kMaxReferenceLength = 1000000;
  // realign == true: после установки референса сразу перевыровнять риды (одно действие отмены).
  // false — референс пустой или длиннее kMaxReferenceLength (ничего не меняется).
  // features — аннотации референса (координаты без гэпов; части за пределами отбрасываются),
  // circular — кольцевая молекула (GenBank).
  bool setReference(const QString &seq, bool realign = false, const std::vector<SeqFeature> &features = {},
                    bool circular = false);
  const std::vector<SeqFeature> &getReferenceFeatures() const { return referenceFeatures; }
  bool isReferenceCircular() const { return referenceCircular; }
  bool hasReferenceFeatures() const { return !referenceFeatures.empty(); }
  bool isFeaturesRowEnabled() const { return showFeatures; }
  // Отличия консенсуса от пользовательского референса (шаг 6.6); без него — пусто.
  std::vector<Variants::Event> differences() const;
  // Строки для филогенетического дерева (вкладка «🌳 Tree»): риды контига в колонках выравнивания,
  // по желанию — риды ниже красной линии и референс.
  struct TreeRow {
    enum Kind { ContigRead, ExcludedRead, Reference };
    QString name;
    QString row;          // в колонках выравнивания
    quint64 uid = 0;      // трек (0 — референс)
    Kind kind = ContigRead;
    int firstColumn = 0;  // первая колонка с основанием
  };
  std::vector<TreeRow> treeRows(bool withReference, bool withExcluded) const;
  bool exportDifferencesTsv(const QString &filePath) const;
  // Выделить колонки [c0, c1] на строке консенсуса и показать их.
  void showConsensusRange(int c0, int c1);
  // Библиотека праймеров (шаг 6.7): встроенные, свои и сеансовые; сайты показанных праймеров —
  // на пользовательском референсе, без него — на консенсусе.
  const std::vector<Primer> &primers() const { return primerLibrary; }
  void setPrimers(std::vector<Primer> list);
  const TmConditions &tmConditions() const { return tmCond; }
  void setTmConditions(const TmConditions &c);
  double primerTm(int index) const;              // Tm по ближайшим соседям; NaN — не рассчитывается
  bool isPrimerSitesRowEnabled() const { return showPrimerSites; }
  int primerSitesSource() const;                 // 0 — референс, 1 — консенсус
  const std::vector<PrimerSite> &primerSites() const { return primerSiteCache.sites; }
  int countPrimerSites(int primerIndex, int source) const;   // -1 — нет шаблона
  // Сайты праймера библиотеки на шаблоне source (без гэпов); пусто — нет сайтов или шаблона.
  std::vector<PrimerSite> primerSitesOf(int primerIndex, int source) const;
  // Подбор праймеров (шаг 6.16). Шаблон: source 1 — консенсус, 0 — пользовательский референс; без гэпов.
  QString templateSequence(int source) const;
  // Качество оснований консенсуса (ConsensusResult::quality по его основаниям); у референса — пусто.
  std::vector<int> templateQuality(int source) const;
  // Колонки [c0, c1] → основания шаблона [from, to) (с 0); позиция (с 0) → колонка (-1 — нет).
  std::pair<int, int> templateRange(int source, int c0, int c1) const;
  int templateColumn(int source, int pos) const;
  // Выделение в колонках [c0, c1] (c0 ≤ c1); false — ничего не выделено.
  bool selectedColumns(int &c0, int &c1) const;
  // Пунктирные сайты подобранных праймеров в строке «Primer sites» (по колонкам; видны, даже если
  // сайты библиотеки скрыты); пустой список — убрать.
  struct PrimerPreview {
    int c0 = 0, c1 = 0;           // колонки сайта
    bool reverse = false;         // праймер на обратной цепи (стрелка влево)
    QString label;
  };
  void setPrimerPreview(std::vector<PrimerPreview> list);
  const std::vector<PrimerPreview> &primerPreview() const { return previewSites; }
  // ORF (шаг 6.8) референса (source 0) и консенсуса (1): последовательности без гэпов, общий код.
  const std::vector<Orfs::Orf> &orfs(int source) const;
  QString orfSequence(int source) const;          // последовательность без гэпов, в которой искались ORF
  int orfMinLength() const { return orfMinAa; }
  Orfs::StartMode orfStartMode() const { return orfMode; }
  void setOrfSettings(int minAa, Orfs::StartMode mode);
  bool isOrfArrowsEnabled(int source) const { return showOrfArrows[source == 0 ? 0 : 1]; }
  void setShowOrfArrows(int source, bool visible);
  void selectOrf(int source, int index);          // выделить ORF на строке последовательности и показать
  // Поиск (шаг 6.9): коды IUPAC, несовпадения, белок по шести рамкам референса и консенсуса.
  const SeqSearch::Options &searchOptions() const { return searchOpts; }
  void setSearchOptions(const SeqSearch::Options &o);
  // «Go to»: число — позиция в референсе без гэпов (при пользовательском референсе) или в
  // консенсусе; «c1234» — колонка; иначе — имя признака референса. false — не найдено (error — почему).
  bool goToPosition(const QString &text, QString *error = nullptr);
  QStringList featureNames() const;
  // Закладки (шаг 6.10); порядок — по колонке.
  const std::vector<Bookmark> &getBookmarks() const { return bookmarks; }
  bool addBookmark(int c0, int c1, const QString &note = QString());   // шаг отмены
  void removeBookmark(int index);
  void setBookmarkNote(int index, const QString &note);
  void gotoBookmark(int index);
  int bookmarkAt(int column) const;   // закладка, в которую попадает колонка; -1 — нет
  QString bookmarkPosition(const Bookmark &b) const;   // «Ref 123..130» или «col 456»
  // Экспорт (шаг 6.12). Риды — текущие (после обрезки и правок, без удалённых оснований).
  bool exportAlignedFasta(const QString &path, bool includeExcluded) const;   // строки master-выравнивания
  // asAligned — в ориентации выравнивания, иначе как прочитаны; warning — у ридов без качества Q20.
  bool exportReads(const QString &path, bool fastq, bool asAligned, QString *warning = nullptr) const;
  bool exportConsensusFastq(const QString &path) const;
  bool exportTraceScf(int track, const QString &path) const;   // SCF v3, исходная ориентация
  int exportAllTracesScf(const QString &dir) const;             // число записанных файлов
  int selectedTrack() const { return (selTrack >= 0 && selTrack < static_cast<int>(tracks.size())) ? selTrack : -1; }
  int trackCount() const { return static_cast<int>(tracks.size()); }
  int excludedReadCount() const;
  // «Split into Contigs»: копии ридов ниже линии контига (с правками) и задание для splitIntoContigs
  // (риды в том же порядке, автоматический референс, текущие алгоритм, порог и Auto RC).
  AlignJobInput excludedReadsJob(std::vector<AlignedTrack> &excluded) const;
  // Убрать риды ниже линии контига (один шаг отмены) и перевыровнять оставшиеся.
  void removeExcludedTracks();
  // Окно нового контига: риды другого окна (с правками), автоматический контиг, выравнивание.
  void adoptTracks(std::vector<AlignedTrack> reads);
  // Фрагмент выравнивания (шаг 6.13): колонки c0..c1 (с 0); onlyTrack >= 0 — шапка и один трек.
  // PDF — векторный (текст и кривые), страница по размеру содержимого; PNG — dpi точек на дюйм.
  bool exportFragmentPdf(const QString &path, int c0, int c1, int onlyTrack = -1, QString *error = nullptr);
  bool exportFragmentPng(const QString &path, int c0, int c1, int onlyTrack = -1, double dpi = 300.0, QString *error = nullptr);
  int columnCount() const { return getMaxCols(); }
  // Загружен пользовательский референс (а не контиг, собранный автоматически).
  bool hasUserReference() const { return !isAutoReference && !referenceSeq.isEmpty(); }
  // Добавляет риды одним шагом отмены; SequenceRecord::name — идентификатор трека (путь к файлу
  // или «путь [запись]»). Уже загруженные идентификаторы пропускаются. Возвращает число добавленных.
  // realign == true: затем выровнять (без второго шага отмены).
  int addTracks(const std::vector<SequenceRecord> &records, bool realign);
  bool addAb1Track(const QString &filePath, const Ab1Data &data);
  bool isFileLoaded(const QString &filePath) const;
  void fitToWindowHeight(int viewportHeight = -1);
  void clearAll();
  
  QString getConsensusSequence() const { return consensusSeq; }
  // Качество колонок консенсуса (0–93, см. ConsensusResult::quality); длина — как у консенсуса.
  const std::vector<int> &consensusQuality() const { return consensusQual; }
  ConsensusMode getConsensusMode() const { return consensusMode; }
  bool isIupacConsensusEnabled() const { return useIupacConsensus; }
  bool isAutoRCEnabled() const { return autoRCEnabled; }
  bool isOrfAEnabled() const { return showOrfA; }
  bool isOrfBEnabled() const { return showOrfB; }
  bool isRestrictionSitesVisible() const { return showRestrictionSites; }
  AlignmentAlgorithm getAlignmentAlgorithm() const { return currentAlgorithm; }
  int getTranslationTable() const { return translationTable; }
  
  // compressionLevel: 0..9 (9 — максимальное сжатие для ручного сохранения; автосохранение использует меньший)
  // error (если задан) получает причину отказа.
  bool saveProject(const QString &filePath, int compressionLevel = 9, QString *error = nullptr);
  bool loadProject(const QString &filePath);
  
  QList<QVoice> getAvailableVoices() const;
  QVoice getCurrentVoice() const;
  double getSpeechRate() const { return speechRate; }
  
signals:
  void projectLoaded(const QString &filePath);
  void autoRCChanged(bool enabled);
  void restrictionSitesToggled(bool visible);
  void showOrfAChanged(bool enabled);
  void showOrfBChanged(bool enabled);
  void consensusIupacChanged(bool enabled);
  void consensusModeChanged(int mode);   // static_cast<int>(ConsensusMode)
  void alignmentAlgorithmChanged(int algorithmIndex);
  void translationTableChanged(int tableIndex);
  void minIdentityThresholdChanged(double threshold);
  void speechRateChanged(double rate);
  void voiceChanged(const QVoice &voice);
  void alignmentStarted();
  void alignmentProgress(int done, int total, const QString &stage);
  void alignmentFinished(bool applied);
  void alignmentFailed(const QString &message);  // задание не выполнено (испускается после alignmentFinished)
  void statsChanged();
  void modifiedChanged(bool modified);
  void filesDropped(const QStringList &files);   // открытие файлов обрабатывает MainWindow
  void heteroplasmyToggled(bool enabled);
  void heteroplasmyChanged();   // результаты поиска гетероплазмии пересчитаны
  void userReferenceChanged(bool hasReference);
  void minimap2PresetChanged(const QString &preset);
  void referenceFeaturesChanged(bool hasFeatures);   // аннотации референса заданы или сброшены
  void showFeaturesChanged(bool visible);
  void statusMessage(const QString &message);         // для строки состояния (в пакетном режиме — в stdout)
  void consensusUpdated();                            // консенсус пересчитан (выравнивание, правка, режим)
  void primersChanged();                              // библиотека праймеров или условия Tm изменились
  void showPrimerSitesChanged(bool visible);
  void orfsChanged();                                 // список ORF пересчитан (последовательность, код, настройки)
  void showOrfArrowsChanged(int source, bool visible);
  void searchProgress(int current, int total);        // после поиска: номер найденного (с 1) и всего
  void bookmarksChanged();
  void trimReport(const QString &message);   // итог обрезки по качеству (для строки состояния)
  void designPrimersRequested();             // пункт контекстного меню «Design Primers…» (окно — в MainWindow)
  void labCalculatorsRequested(const QString &sequence);   // «Open in Calculators» из окна «Properties»

public slots:
  void undo();
  void redo();
  void runAlignment();
  void setAutoRC(bool enable);
  void setShowOrfA(bool enable);
  void setShowOrfB(bool enable);
  void setShowFeatures(bool visible);
  void setShowPrimerSites(bool visible);
  void toggleBookmark();       // на выделении или на колонке под курсором (Ctrl+B)
  void editBookmarkNote();     // заметка закладки на выделении или текущей (F2)
  void nextBookmark();
  void prevBookmark();
  // false — алгоритм недоступен: Bowtie 2 / minimap2 без пользовательского референса или без программы.
  bool setAlignmentAlgorithm(int algoIdx);
  // Вернуться к автоматическому референсу (один шаг отмены) и перевыровнять риды.
  void removeReference();
  // Пресет minimap2 (-x); при выбранном minimap2 — перевыравнивание (один шаг отмены).
  void setMinimap2Preset(const QString &preset);
  void setTranslationTable(int tableIdx);
  void setConsensusIupac(bool enable);
  void setConsensusMode(ConsensusMode mode);
  void setMinIdentityThreshold(double val);
  
  void trimLowQualityEnds(int minPhred = 20);
  void trimReads();                                   // по сохранённым настройкам, без диалога
  void trimReadsWith(const Trimming::Settings &s);    // один шаг отмены, затем перевыравнивание
  void trimVectors();
  void toggleRestrictionSites(bool enable);
  void showEnzymeSelectionDialog();
  void showVirtualGelDialog();
  void cancelAlignment();
  void setRefineIterations(int n);
  void setThreadCount(int n);
  
  void readSelectionAloud();
  void stopReading();
  void setSpeechRate(double rate);
  void setVoice(const QVoice &voice);
  
  void openInNcbiBlast();
  void showSequenceProperties();
  // Окно свойств для заданной последовательности; source — откуда она (для подписей, пусто — выделение).
  void showSequencePropertiesFor(const QString &seq, bool proteinOnly, const QString &source);
  bool exportConsensusGenBank(const QString &filePath);
  void exportConsensusGenBankPrompt();
  
  void showPrintExportDialog();
  // false — устройство не удалось открыть для рисования (например, PDF-файл недоступен для записи)
  bool renderAlignmentToDevice(QPagedPaintDevice *device, const PrintExportOptions &opt);
  
  void jumpNextSNP();
  void jumpPrevSNP();
  void setHeteroplasmyEnabled(bool enable);
  void jumpNextPH();
  void jumpPrevPH();
  void findSequence(const QString &query, bool forward = true);
  bool exportConsensusFasta(const QString &filePath);
  bool exportViewImage(const QString &filePath);
  void zoomInX(); void zoomOutX();
  void zoomInY(); void zoomOutY();
  void increaseTrackHeight(); void decreaseTrackHeight();
  void resetZoom();
  // Хроматограммы видны (по умолчанию) или скрыты: тогда строка рида — только буквы и качество.
  void setTracesVisible(bool visible);
  bool tracesVisible() const { return showTraces; }
  void copySelectedToClipboard();
  // Выделить всю строку (рид, консенсус, референс, рамку ORF) от первого до последнего основания:
  // строку с выделением, а без выделения — консенсус (без него — референс).
  void selectAll();
  void copySelectionAsImageToClipboard();
  void exportSelectionPdfDialog();   // «Export Selection as PDF…»
  void exportSelectionPngDialog();   // «Export Selection as PNG (300 dpi)…»
  
protected:
  bool event(QEvent *event) override;   // подсказка над панелью имён
  void paintEvent(QPaintEvent *event) override;
  void wheelEvent(QWheelEvent *event) override;
  void mousePressEvent(QMouseEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;
  void mouseReleaseEvent(QMouseEvent *event) override;
  void keyPressEvent(QKeyEvent *event) override;
  void contextMenuEvent(QContextMenuEvent *event) override;
  void dragEnterEvent(QDragEnterEvent *event) override;
  void dropEvent(QDropEvent *event) override;
  void leaveEvent(QEvent *event) override;
  
private:
  struct PaintCache;            // кэши отрисовки (индексы строк, рамки ORF, сайты рестрикции)
  std::unique_ptr<PaintCache> paintCache;
  quint64 enzymeRevision = 1;   // меняется при изменении набора включённых ферментов
  const QString &cachedOrfLine(int which, int frame);   // which: 0 — референс, 1 — консенсус
  const std::map<int, QStringList> &cachedCutsByColumn();

  // Раскладка шапки (над треками), строки сверху вниз. Все вертикальные координаты шапки —
  // отрисовка, попадание мышью, выделение, переход к найденному — берутся только отсюда.
  struct HeaderRow {
    // Sequence — блок референса или консенсуса (линейка и буквы); Features — дорожка аннотаций.
    enum Kind { Sequence, OrfLetters, Features, PrimerSites, OrfArrows };
    Kind kind = Sequence;
    int source = 0;         // 0 — референс, 1 — консенсус
    int frame = -1;         // строка ORF: 0–5 (+1, +2, +3, −1, −2, −3)
    int lane = 0;           // дорожка строки из нескольких дорожек
    int y = 0;              // верх полосы попадания мышью
    int height = 0;         // высота полосы попадания
    int baseline = 0;       // базовая линия букв и подписи слева
    int ruler = 0;          // Sequence: базовая линия координат
    int selY = 0;           // прямоугольник выделения строки
    int selHeight = 0;
    int selId = SEL_NONE;   // SEL_REF, SEL_CONSENSUS, SEL_ORF1…
  };
  std::vector<HeaderRow> headerRows;
  int headerHeight = 0;
  // Пересчитать раскладку: при переключении строк шапки (и, в следующих шагах, при изменении числа
  // дорожек строк).
  void rebuildHeaderLayout();
  const HeaderRow *headerRowFor(int selId) const;   // nullptr — такой строки сейчас нет

  void updateLayoutGeometry();
  double maxScaleX() const;
  void updateUserReferenceState();
  bool externalAlgorithmAvailable(AlignmentAlgorithm a) const;
  void calculateConsensusAndSNPs();
  void computeHeteroplasmy();   // по флагу showHeteroplasmy: заполняет tracks[].ph и phColumns
  std::vector<TrackHeteroplasmy> detectHeteroplasmyAll() const;   // по текущим параметрам, для всех треков
  void jumpToPh(int direction);
  int getScrollX() const;
  QScrollArea *enclosingScrollArea() const;
  double visibleCenterX() const;
  void setScaleXAnchored(double newScale, double anchorX);
  void renderForExport(QPaintDevice *target, const QRegion &source, int panelX);
  // Отрисовка фрагмента на painter в пикселях виджета: шапка и все треки или шапка и один трек.
  QSize fragmentSize(int c0, int c1, int onlyTrack) const;
  void paintFragment(QPainter &painter, int c0, int c1, int onlyTrack);
  bool selectionExportDialog(bool pdf, QString &path, bool &onlyRead);
  bool exportPdfReportWith(const PrintExportOptions &opt);
  int getColFromX(int x) const;
  // Выделение протягиванием: конец выделения — колонка под x (в пределах видимой области), а у края
  // окна или за ним область прокручивается таймером.
  void dragSelectionTo(int x);
  void autoScrollSelection();
  QTimer *autoScrollTimer = nullptr;
  // Стрелка: курсор (selEndCol) на delta колонок; extend (Shift) — начало выделения остаётся на месте.
  void moveSelectionCursor(int delta, bool extend);
  void ensureColumnVisible(int col);
  void selectRow(int selId);
  QString rowSequence(int selId) const;   // выровненная строка (с гэпами) рида, консенсуса, референса или ORF
  int getTrackFromY(int y) const;
  int getMaxCols() const;
  int getNumInContig() const;
  int getTrackY(int trackIdx) const;
  int calculateHeaderHeight() const;
  // «Колонка ↔ позиция без гэпов» для референса и консенсуса; пересчёт при изменении строки.
  const SeqCoords &refCoords() const;
  const SeqCoords &consCoords() const;
  mutable SeqCoords refCoordsCache, consCoordsCache;
  void pushUndoState();
  WidgetState captureState() const;
  void restoreFromState(WidgetState state);
  void applyTrimToTrack(AlignedTrack &tr, int trimLeftCount, int trimRightCount);
  struct TrimReport {
    int withQuality = 0;    // треков с данными о качестве
    int trimmed = 0;
    QStringList tooShort;   // не обрезаны: стали бы короче minLength
  };
  TrimReport trimTracks(const Trimming::Settings &s, size_t firstTrack);
  static QString trimReportText(const TrimReport &rep, const Trimming::Settings &s);
  Trimming::Settings trimSettings;
  static void clearTrackAlignment(AlignedTrack &tr);
  int findFuzzyMatch(const QString& text, const QString& pattern, int maxMismatches);
  void loadRestrictionEnzymes();
  QString getSelectedSequence() const;   // без гэпов; для строки ORF — белок от N- к C-концу
  bool isOrfSelection() const;
  bool isReverseOrfSelection() const;
  void computeColumnStats();
  void markModified();
  bool handleKey(QKeyEvent *event);
  void startAlignmentJob(bool pushUndo, bool rerun = false);
  AlignJobTrackIn jobTrackIn(const AlignedTrack &tr, bool external) const;
  bool jobTracksUnchanged() const;
  int trackIndexByUid(quint64 uid) const;
  void onAlignmentFinished();
  void applyAlignmentResult(AlignJobOutput &out);
  void abortAlignment();
  
  QString referenceSeq;
  QString consensusSeq;
  // Аннотации пользовательского референса (шаг 6.5): координаты референса без гэпов.
  std::vector<SeqFeature> referenceFeatures;
  bool referenceCircular = false;
  bool showFeatures = true;
  static constexpr int kMaxFeatureLanes = 3;
  std::vector<int> featureLane;        // дорожка каждого признака
  std::vector<char> featureOverflow;   // не поместился: в последней дорожке, полупрозрачно
  int featureLaneCount = 0;
  void layoutFeatures();               // дорожки — жадная упаковка по началу
  bool featurePartColumns(const SeqFeature::Part &p, int &c0, int &c1) const;
  int featureAt(int x, int y) const;   // индекс признака под точкой; -1 — нет
  QString featureTooltip(const SeqFeature &f) const;
  void selectFeature(int index);
  void copyFeatureSequence(int index);
  void translateFeature(int index);
  int featureTable(const SeqFeature &f) const;   // /transl_table или текущая таблица
  bool mapFeatureToConsensus(const SeqFeature &f, SeqFeature &out) const;
  // Праймеры (шаг 6.7).
  std::vector<Primer> primerLibrary = Primers::builtIn();
  quint64 primerRevision = 1;
  TmConditions tmCond;
  mutable std::vector<double> primerTmCache;   // по номерам библиотеки
  bool showPrimerSites = true;
  static constexpr int kMaxPrimerLanes = 2;
  struct PrimerSiteCache {
    int source = -1;
    quint64 revision = 0;
    QString templ;
    std::vector<PrimerSite> sites;     // сайты показанных праймеров, по началу
    std::vector<int> lane;
    std::vector<char> overflow;
    int laneCount = 0;
  } primerSiteCache;
  int primerRowsLanes = 0, primerRowsSource = -1;   // раскладка шапки, по которой построены строки
  std::vector<PrimerPreview> previewSites;   // подобранные праймеры (шаг 6.16) — после дорожек библиотеки
  std::vector<int> previewLane;
  int previewLaneCount = 0;
  int libraryPrimerLanes() const { return showPrimerSites ? primerSiteCache.laneCount : 0; }
  void refreshPrimerSites();           // пересчёт сайтов и раскладки шапки при изменении шаблона или библиотеки
  int primerSiteAt(int x, int y) const;
  QString primerSiteTooltip(const PrimerSite &s) const;
  bool primerSiteColumns(const PrimerSite &s, int &c0, int &c1) const;
  void selectPrimerSite(int index);
  // ORF (шаг 6.8).
  int orfMinAa = 75;
  Orfs::StartMode orfMode = Orfs::StartMode::Atg;
  bool showOrfArrows[2] = {false, false};
  static constexpr int kMaxOrfLanes = 3;
  struct OrfCache {
    QString seq;
    int table = -1, minAa = -1;
    Orfs::StartMode mode = Orfs::StartMode::Atg;
    bool valid = false;
    std::vector<Orfs::Orf> orfs;
    std::vector<int> lane;
    std::vector<char> overflow;
    int laneCount = 0;
  };
  mutable OrfCache orfCache[2];
  int orfRowsLanes[2] = {0, 0};        // раскладка шапки, по которой построены строки стрелок
  bool updateOrfCache(int source) const;   // true — список пересчитан
  void refreshOrfs();
  bool orfColumns(int source, const Orfs::Orf &o, int &c0, int &c1) const;
  bool orfAt(int x, int y, int &source, int &index) const;
  QString orfTooltip(int source, const Orfs::Orf &o) const;
  std::vector<int> consensusQual;   // качество колонок консенсуса (ConsensusResult::quality)
  // Ручные правки консенсуса (колонка → символ): накладываются после каждого пересчёта;
  // сбрасываются новым выравниванием, так как колонки меняются.
  std::map<int, QChar> consensusOverrides;
  std::vector<int> snpColumns;
  int currentSnpIdx = -1;

  // Точечная гетероплазмия (метод PHFinder). Участок — только на сессию.
  bool showHeteroplasmy = false;
  PhParams phParams;
  int phRegionStart = 0;
  int phRegionEnd = 0;
  std::vector<int> phColumns;
  int currentPhIdx = -1;

  std::vector<SearchMatch> searchMatches;
  SeqSearch::Options searchOpts;
  std::vector<Bookmark> bookmarks;
  int currentBookmark = -1;
  void resolveBookmarks();     // закладки на позициях референса — в колонки текущего выравнивания
  int currentMatchIdx = -1;
  QString lastSearchQuery;
  
  bool isAutoReference = false;
  bool userReferenceState = false;   // последнее значение, о котором сообщил userReferenceChanged
  bool suppressUndo = false;
  AlignWorker *worker = nullptr;
  quint64 jobGeneration = 0;
  bool pendingRerun = false;
  bool jobPushedUndo = false;
  std::vector<quint64> jobTrackUids;   // треки задания в порядке AlignJobInput::tracks
  QString lastJobInfo;
  quint64 nextTrackUid = 1;
  int refineIterations = 0;
  int threadCount = 0;
  QString bowtie2Dir;
  QString minimap2Dir;
  QString minimap2Preset = QStringLiteral("map-ont");   // Minimap2::defaultPreset()
  bool modifiedFlag = false;
  ColumnStats stats;
  std::vector<AlignedTrack> tracks;
  
  std::vector<WidgetState> undoStack;
  std::vector<WidgetState> redoStack;
  
  AlignmentAlgorithm currentAlgorithm = AlignmentAlgorithm::OverlapCAP3;
  bool useIupacConsensus = false;
  ConsensusMode consensusMode = ConsensusMode::QualityWeighted;
  bool autoRCEnabled = true;
  bool showOrfA = true;
  bool showOrfB = true;
  int translationTable = 0;
  double minIdentityThreshold = 45.0;
  int leftMarginWidth = 220;
  bool isResizingMargin = false;
  int dragSourceTrackIdx = -2;
  bool dragUndoPushed = false;  // снимок для отмены уже сделан в текущем перетаскивании
  
  int hoverCol = -1;
  int scrollXOverride = -1;     // >= 0 — положение закреплённой панели при экспорте (вместо прокрутки)
  int wheelAccum = 0;           // накопленная дельта колеса: шаг масштаба на каждые 120 единиц
  bool wheelAccumCtrl = false;

  double scaleX = 14.0;
  double scaleY = 0.05;
  int trackHeight = 120;
  bool manualTrackHeight = false;   // высота задана вручную или из проекта: fitToWindowHeight её не меняет
  bool showTraces = true;
  static constexpr int kCompactTrackHeight = 34;   // строка рида без хроматограммы
  int rowHeight() const { return showTraces ? trackHeight : kCompactTrackHeight; }
  
  int selTrack = SEL_NONE;      
  int selStartCol = -1;   
  int selEndCol = -1;     
  bool isSelecting = false;
  
  QTextToSpeech *tts = nullptr;
  double speechRate = 0.0;
  bool showRestrictionSites = false;
  std::vector<RestEnzyme> restrictionEnzymes;
};

#endif // CONTIGWIDGET_H

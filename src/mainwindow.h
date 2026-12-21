#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QKeySequence>
#include <QScrollArea>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSlider>
#include <QLineEdit>
#include <QLabel>
#include <QAction>
#include <QActionGroup>
#include <QMenu>
#include <QCloseEvent>
#include <vector>
#include <functional>
#include <QStringList>
#include <QCommandLineParser>
#include <QProgressBar>
#include <QPushButton>
#include <QSpinBox>
#include <QDockWidget>
#include <QTimer>
#include <QDialog>
#include <QPointer>
#include <QTabWidget>
#include <QToolBar>
#include <QToolButton>
#include "contigwidget.h"

class MiniMapWidget;

class MainWindow : public QMainWindow {
  Q_OBJECT
  
public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override;
  
  // Загрузка файлов секвенирования (запускает выравнивание); возвращает true, если все файлы прочитаны.
  bool loadFiles(const QStringList &files);
  // Применяет параметры командной строки (см. cli.h) и выполняет запрошенные шаги.
  void applyCommandLine(const QCommandLineParser &parser);
  // Предлагает восстановить автосохранённую сессию (после аварийного завершения).
  void maybeRestoreAutosave();
  // Окно нового контига («Split into Contigs»): риды из другого окна, подпись в заголовке.
  void adoptReads(std::vector<AlignedTrack> reads, const QString &label, bool unassembled = false);
  
private slots:
  void openFiles();
  void loadReference();
  void clearWorkspace();
  void openProject();
  void saveProject();
  void findSequenceDialog();
  void updateVoiceActions();
  void showAboutDialog();
  void showThirdPartyLicenses();
  void saveProjectAs();
  void showCliHelpDialog();
  void openDroppedFiles(const QStringList &files);
  void showHeteroplasmySettings();
  void showHeteroplasmyReport();
  void updateHeteroplasmyActions();
  void selectAlgorithm(int index);
  void syncAlgorithmUi(int index);
  void syncPresetUi(const QString &preset);
  void updatePresetUi();
  void updateAlgorithmAvailability();
  void syncConsensusUi(int mode);
  void showTrimSettings();
  void updateFeaturesAction(bool hasFeatures);
  void updateDifferencesActions(bool hasReference);
  void updateStatsLabel();
  void showDifferencesTab();
  void showPrimersTab();
  void showTmConditions();
  // «Design Primers» (шаг 6.16): mode — PrimerDesignDialog::Mode; fromSelection — цель из выделения.
  void showPrimerDesign(int mode, bool fromSelection);
  void designPrimersForWeakRegions();
  // «Lab Calculators» (шаг 6.17): одно немодальное окно; sequence — подставить выделение.
  void showLabCalculators(const QString &sequence = QString());
  void showOrfsTab();
  void syncOrfArrowActions();
  void applySearchOptions();     // меню параметров поиска → ContigWidget и подсказка поля поиска
  void showGoToDialog();
  void showBookmarksTab();
  void exportAlignedReads();
  void exportReadsDialog(bool fastq);
  void exportConsensusFastqDialog();
  void exportScfDialog();
  void updateTrimTooltip();   // режим консенсуса → пункты меню и кнопка на панели
  // focusId — id программы (ExternalTools::Info::id), строку которой выделить; пусто — без выделения.
  void showExternalTools(const QString &focusId);
  // «Split into Contigs»: риды ниже линии контига собираются в контиги, каждый — в новом окне.
  void splitExcludedReads();
  void updateSplitAction();
  
protected:
  void closeEvent(QCloseEvent *event) override;
  
private:
  void createActions();
  void createMenus();
  void createLanguageMenu();
  void createToolBars();
  void readSettings();
  void writeSettings();
  void createAnalysisDock();
  bool openProjectPath(const QString &path);
  bool doSaveProject(const QString &path);
  bool maybeSave();
  void updateWindowTitle();
  void addRecent(const QString &path);
  void openRecent(const QString &path);
  void updateRecentMenu();
  void clearRecent();
  QString autosavePath() const;
  void reportError(const QString &title, const QString &message);
  void runNextCliStep();
  bool externalToolFound(AlignmentAlgorithm algo) const;
  // Большой файл FASTA/FASTQ: какие записи загружать (пустая маска — все); false — файл не загружать.
  bool chooseRecords(const QString &file, bool fastq, std::vector<bool> &keep);
  int maxReadsPerFile = 2000;   // ReadSelection::kDefaultMaxReadsPerFile; настройка и --max-reads
  QString minimap2VersionPath;  // для какой программы запомнена версия
  QString minimap2Version;
  QString pendingTrimMessage;   // итог обрезки или разделения на контиги до окончания следующего перевыравнивания
  
  bool loadingSettings = false; // true во время readSettings(): игнорируем writeSettings()
  bool settingsLocked = false;  // параметры командной строки не переписывают сохранённые настройки
  bool batchMode = false;       // --quit: без диалогов, ошибки в stderr
  bool cliFailed = false;
  std::vector<std::function<void()>> cliSteps;
  QString currentProjectPath;
  QTimer *autosaveTimer = nullptr;
  
  QMenu *menuRecent = nullptr;
  QProgressBar *progressBar = nullptr;
  QLabel *progressLabel = nullptr;
  QPushButton *btnCancelAlign = nullptr;
  QDockWidget *analysisDock = nullptr;     // нижняя панель анализа (objectName «CoverageDock»)
  QTabWidget *analysisTabs = nullptr;      // её вкладки: Coverage и вкладки шагов 6.6–6.10
  QToolBar *resultsBar = nullptr;          // панель «Results & Annotations»
  QMenu *menuExport = nullptr;             // File → Export
  QMenu *menuHeaderRows = nullptr;         // View → Header Rows
  QMenu *menuLanguage = nullptr;           // View → Language и кнопка 🌐 на панели «File & Project»
  class DifferencesTab *diffTab = nullptr;   // вкладка «Differences» (шаг 6.6)
  QTimer *diffTimer = nullptr;             // пересчёт отличий после изменения консенсуса
  QAction *actDifferences = nullptr;
  class PrimersTab *primersTab = nullptr;    // вкладка «Primers» (шаг 6.7)
  QAction *actTogglePrimerSites = nullptr;
  QAction *actPrimersTab = nullptr;
  QAction *actImportPrimers = nullptr;
  QAction *actTmConditions = nullptr;
  QAction *actDesignPrimers = nullptr;       // «🛠 Design Primers…» (шаг 6.16)
  QAction *actWeakRegionPrimers = nullptr;   // праймеры секвенирования для слабо прочитанных участков
  class PrimerDesignDialog *primerDesign = nullptr;
  QAction *actLabCalc = nullptr;            // «🧮 Calculators» (шаг 6.17)
  class LabCalcDialog *labCalc = nullptr;
  QString primer3Dir;                        // каталог Primer3, выбранный в «External Tools» (пусто — искать)
  class TreeTab *treeTab = nullptr;          // вкладка «🌳 Tree»
  class OrfsTab *orfsTab = nullptr;          // вкладка «ORFs» (шаг 6.8)
  QAction *actToggleOrfArrows = nullptr;
  QAction *actOrfArrowsRef = nullptr;
  QAction *actOrfArrowsCons = nullptr;
  QAction *actOrfsTab = nullptr;
  QAction *actTreeTab = nullptr;
  QAction *actOrfMinLength = nullptr;
  QAction *actExportDiff = nullptr;
  MiniMapWidget *miniMap = nullptr;
  QLabel *statsLabel = nullptr;
  QSpinBox *refineSpin = nullptr;
  QSpinBox *threadsSpin = nullptr;
  QAction *actSaveProjAs = nullptr;
  QAction *actVirtualGel = nullptr;
  QAction *actCliHelp = nullptr;
  
  ContigWidget *contigWidget = nullptr;
  QScrollArea *scrollArea = nullptr;
  
  // Виджеты на тулбарах
  QComboBox *algoCombo = nullptr;
  QDoubleSpinBox *identitySpin = nullptr;
  QComboBox *tableCombo = nullptr;
  QLineEdit *searchEdit = nullptr;
  QComboBox *voiceCombo = nullptr;
  QSlider *speedSlider = nullptr;
  QLabel *speedLabel = nullptr;
  
  // Действия файлов
  QAction *actOpen = nullptr;
  QAction *actLoadRef = nullptr;
  QAction *actRemoveRef = nullptr;
  QAction *actSplitContigs = nullptr;
  QAction *actSelectAll = nullptr;
  QString windowLabel;          // «Contig 2», «Unassembled reads» — окна, созданные «Split into Contigs»
  bool unassembledWindow = false; // окно «Unassembled reads»: риды без контига второй раз не переносятся
  bool refineFromSplit = false; // Refine задан разделением на контиги — в настройки не пишется
  int autosaveSlot = 0;         // 0 — autosave.ChromaZ, N — autosave-N.ChromaZ (у каждого окна свой файл)
  MainWindow *openContigWindow(std::vector<AlignedTrack> reads, const QString &label, int cascade, bool unassembled);
  bool restoreAutosaveFile(const QString &path);
  QAction *actExternalTools = nullptr;
  QComboBox *presetCombo = nullptr;          // пресет minimap2 на панели
  QAction *presetLabelAction = nullptr;
  QAction *presetComboAction = nullptr;
  QActionGroup *presetGroup = nullptr;
  std::vector<QAction*> presetActions;       // подменю Alignment → minimap2 Preset
  QAction *actClear = nullptr;
  QAction *actOpenProj = nullptr;
  QAction *actSaveProj = nullptr;
  QAction *actExportFasta = nullptr;
  QAction *actExportGenBank = nullptr;
  QAction *actExportImage = nullptr;
  QAction *actExportAligned = nullptr;       // шаг 6.12
  QAction *actExportReadsFasta = nullptr;
  QAction *actExportReadsFastq = nullptr;
  QAction *actExportConsFastq = nullptr;
  QAction *actExportScf = nullptr;
  QAction *actExportSelPdf = nullptr;       // шаг 6.13
  QAction *actExportSelPng = nullptr;
  QAction *actPrintExport = nullptr;
  QAction *actExit = nullptr;
  
  // Правка и навигация
  QAction *actUndo = nullptr;
  QAction *actRedo = nullptr;
  QAction *actCopySeq = nullptr;
  QAction *actCopyImg = nullptr;
  QAction *actFind = nullptr;
  QAction *actFindPrev = nullptr;
  QAction *actFindNext = nullptr;
  QAction *actSearchIupac = nullptr;          // параметры поиска (шаг 6.9)
  QAction *actSearchProtein = nullptr;
  QActionGroup *searchMismatchGroup = nullptr;
  QAction *actGoTo = nullptr;
  class BookmarksTab *bookmarksTab = nullptr;   // вкладка «Bookmarks» (шаг 6.10)
  QAction *actToggleBookmark = nullptr;
  QAction *actBookmarkNote = nullptr;
  QAction *actNextBookmark = nullptr;
  QAction *actPrevBookmark = nullptr;
  QAction *actBookmarksTab = nullptr;
  QAction *actNextSnp = nullptr;
  QAction *actPrevSnp = nullptr;
  // Точечная гетероплазмия
  QAction *actToggleHeteroplasmy = nullptr;
  QAction *actPhSettings = nullptr;
  QAction *actPhReport = nullptr;
  QAction *actNextPh = nullptr;
  QAction *actPrevPh = nullptr;
  QPointer<QDialog> phReportDialog;
  
  // Тримминг и анализ
  QAction *actTrimQuality = nullptr;
  QAction *actTrimVectors = nullptr;
  QAction *actTrimSettings = nullptr;
  QAction *actBlast = nullptr;
  QAction *actProps = nullptr;
  
  // Масштабирование и отображение
  QAction *actZoomInX = nullptr;
  QAction *actZoomOutX = nullptr;
  QAction *actZoomInY = nullptr;
  QAction *actZoomOutY = nullptr;
  QAction *actTrackHeightUp = nullptr;
  QAction *actTrackHeightDown = nullptr;
  QAction *actResetZoom = nullptr;
  QAction *actBasesOnly = nullptr;
  QAction *actToggleFeatures = nullptr;
  QAction *actToggleOrfA = nullptr;
  QAction *actToggleOrfB = nullptr;
  QAction *actToggleRestr = nullptr;
  QAction *actSelectEnzymes = nullptr;
  QAction *actToggleIupac = nullptr;
  QActionGroup *consensusGroup = nullptr;    // Alignment → Consensus
  QAction *actConsensusQuality = nullptr;
  QAction *actConsensusMajority = nullptr;
  QToolButton *consensusButton = nullptr;    // панель «View & Zoom»
  QAction *actToggleAutoRc = nullptr;
  
  QActionGroup *algoGroup = nullptr;
  std::vector<QAction*> algoActions;
  
  // Диктовка и справка
  QAction *actReadAloud = nullptr;
  QAction *actStopRead = nullptr;
  QAction *actAbout = nullptr;
  QAction *actAboutQt = nullptr;
  
  QMenu *menuVoice = nullptr;
  QMenu *menuSpeed = nullptr;
};

#endif // MAINWINDOW_H

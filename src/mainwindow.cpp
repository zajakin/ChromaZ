#include "mainwindow.h"
#include <QMenuBar>
#include <QToolBar>
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QApplication>
#include <QHBoxLayout>
#include <QFileInfo>
#include <QLineEdit>
#include <QPushButton>
#include <QLocale>
#include <QSaveFile>
#include <QSettings>
#include <QSignalBlocker>
#include <QDir>
#include <QFile>
#include <QStandardPaths>
#include <QDateTime>
#include <QDialog>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QStatusBar>
#include <QHash>
#include <QScrollBar>
#include <QToolButton>
#include <QProgressDialog>
#include <QThread>
#include <QEventLoop>
#include <QRegularExpression>
#include <atomic>
#include <set>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <utility>
#include <QStandardItemModel>
#include <QAbstractItemView>
#include "minimapwidget.h"
#include "cli.h"
#include "externaltools.h"
#include "externaltoolsdialog.h"
#include "heteroplasmydialogs.h"
#include "minimap2.h"
#include "readselect.h"
#include <QDialogButtonBox>
#include <QCompleter>
#include <QFormLayout>
#include <QDoubleSpinBox>
#include "apppaths.h"
#include "trimsettingsdialog.h"
#include "differencestab.h"
#include "primerstab.h"
#include "primerdesigndialog.h"
#include "labcalcdialog.h"
#include "primer3.h"
#include "orfstab.h"
#include "treetab.h"
#include "bookmarkstab.h"
#include "i18n.h"
#include "uifont.h"
#include <QActionGroup>

// Версия сохранённого состояния окна. При смене раскладки панелей увеличивать: старое состояние
// иначе перекрыло бы новую раскладку (5 — шесть строк панелей, шаг 6.18).
static const int kWindowStateVersion = 5;

// Номера файлов автосохранения, занятые открытыми окнами (у каждого окна свой файл).
static std::set<int> &usedAutosaveSlots() {
  static std::set<int> used;
  return used;
}

namespace {
// Алгоритмы выравнивания: код (он же индекс в меню и в списке на панели), имя в меню, имя в списке.
struct AlgorithmName { AlignmentAlgorithm algo; const char *menu; const char *combo; };
constexpr AlgorithmName kAlgorithmNames[] = {
  {AlignmentAlgorithm::OverlapCAP3,     QT_TRANSLATE_NOOP("MainWindow", "Overlap (CAP3-style, Sanger default)"), QT_TRANSLATE_NOOP("MainWindow", "Overlap (CAP3-style)")},
  {AlignmentAlgorithm::AffineGapBlock,  QT_TRANSLATE_NOOP("MainWindow", "Affine-Gap Block (Gotoh)"),    QT_TRANSLATE_NOOP("MainWindow", "Gotoh (Affine)")},
  {AlignmentAlgorithm::NeedlemanWunsch, QT_TRANSLATE_NOOP("MainWindow", "Needleman-Wunsch (Global)"),   QT_TRANSLATE_NOOP("MainWindow", "Needleman-Wunsch")},
  {AlignmentAlgorithm::SmithWaterman,   QT_TRANSLATE_NOOP("MainWindow", "Smith-Waterman (Local)"),      QT_TRANSLATE_NOOP("MainWindow", "Smith-Waterman")},
  {AlignmentAlgorithm::BlastSeedExtend, QT_TRANSLATE_NOOP("MainWindow", "Seed && Extend (BLAST-like)"), QT_TRANSLATE_NOOP("MainWindow", "Seed & Extend (BLAST-like)")},
  {AlignmentAlgorithm::BandedGlobal,    QT_TRANSLATE_NOOP("MainWindow", "Banded DP (Global)"),          QT_TRANSLATE_NOOP("MainWindow", "Banded DP")},
  {AlignmentAlgorithm::Wavefront,       QT_TRANSLATE_NOOP("MainWindow", "Wavefront (WFA)"),             QT_TRANSLATE_NOOP("MainWindow", "Wavefront (WFA)")},
  {AlignmentAlgorithm::InternalClustal, QT_TRANSLATE_NOOP("MainWindow", "Internal Clustal-style"),      QT_TRANSLATE_NOOP("MainWindow", "Clustal-style")},
  {AlignmentAlgorithm::Bowtie2,         QT_TRANSLATE_NOOP("MainWindow", "Bowtie 2 (reference)"),        QT_TRANSLATE_NOOP("MainWindow", "Bowtie 2 (reference)")},
  {AlignmentAlgorithm::Minimap2,        QT_TRANSLATE_NOOP("MainWindow", "minimap2 (reference)"),        QT_TRANSLATE_NOOP("MainWindow", "minimap2 (reference)")},
};

// Внешняя программа, которая выполняет алгоритм (только для isExternalAlgorithm).
ExternalTools::Tool toolFor(AlignmentAlgorithm a) {
  return a == AlignmentAlgorithm::Minimap2 ? ExternalTools::Tool::Minimap2 : ExternalTools::Tool::Bowtie2;
}
constexpr bool algorithmTableInOrder() {
  for (size_t i = 0; i < std::size(kAlgorithmNames); ++i)
    if (static_cast<size_t>(kAlgorithmNames[i].algo) != i) return false;
  return true;
}
static_assert(algorithmTableInOrder(), "kAlgorithmNames: index must equal the algorithm code");

// Референс из файла («Load Reference…» и --reference): .txt — все строки подряд, .dna — SnapGene
// (с аннотациями и праймерами), иначе — первая запись FASTA / GenBank. Пустая последовательность —
// файл не прочитан (причина, если известна, — в error).
SequenceRecord readReferenceFile(const QString &path, QString *error) {
  SequenceRecord ref;
  if (path.endsWith(QLatin1String(".txt"), Qt::CaseInsensitive)) {
    // Простой текст: последовательность может быть разбита на несколько строк — склеиваем все.
    for (const auto &rec : SequenceFileParser::parseTxt(path)) ref.data.sequence += rec.data.sequence;
  } else {
    auto records = path.endsWith(QLatin1String(".dna"), Qt::CaseInsensitive) ? SequenceFileParser::parseSnapGene(path, error)
                                                                              : SequenceFileParser::parseFastaOrGbRecords(path);
    if (!records.empty()) ref = std::move(records.front());
  }
  ref.data.sequence.remove(QLatin1Char('-'));
  return ref;
}

// Праймеры файла SnapGene → в библиотеку с заметкой «from <файл>» (план, решение 13). Праймер,
// чья последовательность в библиотеке уже есть (под любым именем), не добавляется: повторная
// загрузка того же файла и стандартные праймеры не дают двойных сайтов. Возвращает число добавленных.
int addReferencePrimers(ContigWidget *contig, const SequenceRecord &ref, const QString &path, bool sessionOnly) {
  if (ref.primers.empty()) return 0;
  std::vector<Primer> lib = contig->primers();
  int added = 0;
  for (const auto &[name, seq] : ref.primers) {
    Primer p;
    p.name = name.trimmed();
    p.seq = Primers::clean(seq);
    if (p.name.isEmpty() || !Primers::isValidSequence(p.seq)) continue;
    if (std::any_of(lib.begin(), lib.end(), [&p](const Primer &q) { return q.seq == p.seq; })) continue;
    p.note = MainWindow::tr("from %1").arg(QFileInfo(path).fileName());
    p.sessionOnly = sessionOnly;
    lib.push_back(std::move(p));
    ++added;
  }
  if (added > 0) contig->setPrimers(std::move(lib));
  return added;
}
} // namespace

#ifndef CHROMAZ_VERSION
#define CHROMAZ_VERSION "1.0.0"
#endif

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  while (usedAutosaveSlots().count(autosaveSlot)) ++autosaveSlot;
  usedAutosaveSlots().insert(autosaveSlot);
  setWindowTitle(tr("ChromaZ — Sanger Alignment & Contig Editor"));
  resize(1400, 850);
  
  contigWidget = new ContigWidget(this);
  scrollArea = new QScrollArea(this);
  scrollArea->setWidget(contigWidget);
  scrollArea->setWidgetResizable(false);
  setCentralWidget(scrollArea);
  // Закреплённая панель имён рисуется в точке прокрутки: при прокрутке Qt сдвигает уже
  // нарисованные пиксели, и без полной перерисовки панель «уезжала» бы вместе с ними.
  connect(scrollArea->horizontalScrollBar(), &QScrollBar::valueChanged, contigWidget, qOverload<>(&QWidget::update));
  connect(scrollArea->verticalScrollBar(), &QScrollBar::valueChanged, contigWidget, qOverload<>(&QWidget::update));
  
  createActions();
  createAnalysisDock();
  createMenus();
  createToolBars();
  
  connect(contigWidget, &ContigWidget::restrictionSitesToggled, actToggleRestr, &QAction::setChecked);
  connect(contigWidget, &ContigWidget::autoRCChanged, actToggleAutoRc, &QAction::setChecked);
  connect(contigWidget, &ContigWidget::showOrfAChanged, actToggleOrfA, &QAction::setChecked);
  connect(contigWidget, &ContigWidget::showOrfBChanged, actToggleOrfB, &QAction::setChecked);
  connect(contigWidget, &ContigWidget::consensusIupacChanged, actToggleIupac, &QAction::setChecked);
  connect(contigWidget, &ContigWidget::consensusModeChanged, this, &MainWindow::syncConsensusUi);
  connect(contigWidget, &ContigWidget::referenceFeaturesChanged, this, &MainWindow::updateFeaturesAction);
  connect(contigWidget, &ContigWidget::userReferenceChanged, this, &MainWindow::updateDifferencesActions);
  connect(contigWidget, &ContigWidget::primersChanged, this, &MainWindow::writeSettings);
  connect(contigWidget, &ContigWidget::showPrimerSitesChanged, actTogglePrimerSites, &QAction::setChecked);
  connect(contigWidget, &ContigWidget::showOrfArrowsChanged, this, &MainWindow::syncOrfArrowActions);
  connect(contigWidget, &ContigWidget::searchProgress, this, [this](int current, int total) {
    statusBar()->showMessage(total > 0 ? tr("Match %1 of %2").arg(current).arg(total) : tr("No matches"), 6000);
  });
  connect(contigWidget, &ContigWidget::showFeaturesChanged, actToggleFeatures, &QAction::setChecked);
  connect(contigWidget, &ContigWidget::statusMessage, this, [this](const QString &message) {
    if (batchMode) std::printf("ChromaZ: %s\n", message.toLocal8Bit().constData());
    else statusBar()->showMessage(message, 10000);
  });
  connect(contigWidget, &ContigWidget::alignmentAlgorithmChanged, this, &MainWindow::syncAlgorithmUi);
  connect(contigWidget, &ContigWidget::userReferenceChanged, this, &MainWindow::updateAlgorithmAvailability);
  connect(contigWidget, &ContigWidget::minimap2PresetChanged, this, &MainWindow::syncPresetUi);
  updatePresetUi();
  updateAlgorithmAvailability();
  connect(contigWidget, &ContigWidget::translationTableChanged, this, [this](int index) {
    if (tableCombo) { QSignalBlocker blocker(tableCombo); tableCombo->setCurrentIndex(index); }
  });
  connect(contigWidget, &ContigWidget::minIdentityThresholdChanged, this, [this](double threshold) {
    if (identitySpin) { QSignalBlocker blocker(identitySpin); identitySpin->setValue(threshold); }
  });
  connect(contigWidget, &ContigWidget::speechRateChanged, this, [this](double rate) {
    if (speedSlider) {
      int val = std::round((rate + 1.0) * 50.0);
      if (speedSlider->value() != val) speedSlider->setValue(val);
    }
  });
  connect(contigWidget, &ContigWidget::heteroplasmyToggled, actToggleHeteroplasmy, &QAction::setChecked);
  connect(contigWidget, &ContigWidget::heteroplasmyChanged, this, &MainWindow::updateHeteroplasmyActions);
  updateHeteroplasmyActions();
  connect(contigWidget, &ContigWidget::consensusUpdated, this, &MainWindow::updateSplitAction);
  connect(contigWidget, &ContigWidget::alignmentStarted, this, &MainWindow::updateSplitAction);
  connect(contigWidget, &ContigWidget::alignmentFinished, this, &MainWindow::updateSplitAction);
  connect(contigWidget, &ContigWidget::minIdentityThresholdChanged, this, &MainWindow::updateSplitAction);
  updateSplitAction();

  // Индикатор фонового выравнивания в строке состояния
  progressLabel = new QLabel(this);
  progressBar = new QProgressBar(this);
  progressBar->setMaximumWidth(220);
  progressBar->setTextVisible(true);
  btnCancelAlign = new QPushButton(tr("Cancel"), this);
  statusBar()->addPermanentWidget(progressLabel);
  statusBar()->addPermanentWidget(progressBar);
  statusBar()->addPermanentWidget(btnCancelAlign);
  progressLabel->hide(); progressBar->hide(); btnCancelAlign->hide();
  connect(btnCancelAlign, &QPushButton::clicked, contigWidget, &ContigWidget::cancelAlignment);
  connect(contigWidget, &ContigWidget::alignmentStarted, this, [this]() {
    progressLabel->setText(tr("Aligning…"));
    progressBar->setRange(0, 0);   // "занят", пока не пришёл первый прогресс
    progressLabel->show(); progressBar->show(); btnCancelAlign->show();
  });
  connect(contigWidget, &ContigWidget::alignmentProgress, this, [this](int done, int total, const QString &stage) {
    if (total > 0) { progressBar->setRange(0, total); progressBar->setValue(done); }
    progressLabel->setText(stage);
  });
  connect(contigWidget, &ContigWidget::alignmentFinished, this, [this](bool applied) {
    progressLabel->hide(); progressBar->hide(); btnCancelAlign->hide();
    const QString info = contigWidget->lastAlignmentInfo();
    // Итог обрезки по качеству (перед этим перевыравниванием) не затирается сообщением о выравнивании.
    const QString trim = std::exchange(pendingTrimMessage, QString());
    if (!applied) statusBar()->showMessage(trim.isEmpty() ? tr("Alignment cancelled") : trim + tr(" · alignment cancelled"), trim.isEmpty() ? 4000 : 15000);
    else if (!trim.isEmpty()) statusBar()->showMessage(trim + tr(" · alignment complete"), 15000);
    else statusBar()->showMessage(info.isEmpty() ? tr("Alignment complete") : tr("Alignment complete: ") + info, 6000);
    updateWindowTitle();
    QTimer::singleShot(0, this, [this]() { runNextCliStep(); });
  });
  connect(contigWidget, &ContigWidget::alignmentFailed, this, [this](const QString &message) {
    statusBar()->showMessage(tr("Alignment failed"), 6000);
    reportError(tr("Alignment"), message);   // в пакетном режиме — stderr и код возврата 1
  });
  connect(contigWidget, &ContigWidget::modifiedChanged, this, [this](bool) { updateWindowTitle(); });
  connect(contigWidget, &ContigWidget::trimReport, this, [this](const QString &message) {
    if (batchMode) { std::printf("ChromaZ: %s\n", message.toLocal8Bit().constData()); return; }
    statusBar()->showMessage(message, 15000);
    pendingTrimMessage = message;   // показать и после перевыравнивания, которое начнётся следом
  });
  // Очередь: диалоги (несохранённый проект, ошибки) не должны открываться внутри обработчика
  // перетаскивания — на Windows это блокирует Проводник до закрытия диалога.
  connect(contigWidget, &ContigWidget::filesDropped, this, &MainWindow::openDroppedFiles, Qt::QueuedConnection);
  connect(contigWidget, &ContigWidget::projectLoaded, this, [this](const QString &path) {
    if (QFileInfo(path).absoluteFilePath() == QFileInfo(autosavePath()).absoluteFilePath()) { currentProjectPath.clear(); }
    else { currentProjectPath = path; addRecent(path); }
    updateWindowTitle();
  });

  // Автосохранение сессии (раз в 2 минуты при наличии несохранённых изменений)
  autosaveTimer = new QTimer(this);
  autosaveTimer->setInterval(120000);
  connect(autosaveTimer, &QTimer::timeout, this, [this]() {
    if (batchMode || !contigWidget->hasTracks() || !contigWidget->isModified()) return;
    QString why;
    if (contigWidget->saveProject(autosavePath(), 3, &why)) statusBar()->showMessage(tr("Session autosaved"), 2000);
    else statusBar()->showMessage(tr("Autosave failed: ") + why, 10000);   // без диалога: не прерываем работу
  });
  autosaveTimer->start();

  readSettings();
  updateWindowTitle();
}

MainWindow::~MainWindow() {
  usedAutosaveSlots().erase(autosaveSlot);
}

void MainWindow::closeEvent(QCloseEvent *event) {
  if (!maybeSave()) { event->ignore(); return; }
  writeSettings();
  QFile::remove(autosavePath());   // чистое завершение — автосохранение больше не нужно
  QMainWindow::closeEvent(event);
}

void MainWindow::writeSettings() {
  if (loadingSettings || settingsLocked) return;
  std::unique_ptr<QSettings> settingsHolder = AppPaths::settings();   // portable-режим — INI в Data/
  QSettings &settings = *settingsHolder;
  settings.setValue("geometry", saveGeometry());
  settings.setValue("windowState", saveState(kWindowStateVersion));
  settings.setValue("speechRate", contigWidget->getSpeechRate());
  if (analysisTabs && analysisTabs->currentWidget())   // по имени вкладки: порядок вкладок может меняться
    settings.setValue("analysisTab", analysisTabs->currentWidget()->objectName());

  QString vName = contigWidget->getCurrentVoice().name();
  if (!vName.isEmpty()) {
    settings.setValue("speechVoice", vName);
  }
  
  settings.setValue("alignmentAlgorithm", static_cast<int>(contigWidget->getAlignmentAlgorithm()));
  settings.setValue("bowtie2Dir", contigWidget->getBowtie2Dir());
  settings.setValue("minimap2Dir", contigWidget->getMinimap2Dir());
  settings.setValue("primer3Dir", primer3Dir);
  settings.setValue("minimap2Preset", contigWidget->getMinimap2Preset());
  settings.setValue("maxReadsPerFile", maxReadsPerFile);
  if (identitySpin) {
    settings.setValue("minIdentityThreshold", identitySpin->value());
  }
  settings.setValue("translationTable", contigWidget->getTranslationTable());
  settings.setValue("autoRC", contigWidget->isAutoRCEnabled());
  settings.setValue("orfA", contigWidget->isOrfAEnabled());
  settings.setValue("orfB", contigWidget->isOrfBEnabled());
  settings.setValue("showFeatures", contigWidget->isFeaturesRowEnabled());
  // Библиотека праймеров — общая для всех проектов: свои праймеры и скрытые встроенные.
  {
    QStringList hidden;
    std::vector<Primer> custom;
    for (const Primer &p : contigWidget->primers()) {
      if (p.builtIn) { if (!p.show) hidden << p.name; }
      else if (!p.sessionOnly) custom.push_back(p);
    }
    settings.setValue("primers/hiddenBuiltIn", hidden);
    settings.setValue("primers/custom", Primers::toSettings(custom));
    settings.setValue("showPrimerSites", contigWidget->isPrimerSitesRowEnabled());
    settings.setValue("searchIupac", contigWidget->searchOptions().iupac);
    settings.setValue("searchMismatches", contigWidget->searchOptions().mismatches);
    settings.setValue("searchProtein", contigWidget->searchOptions().protein);
    settings.setValue("orfMinLength", contigWidget->orfMinLength());
    static const char *modes[] = {"atg", "alternative", "stop"};
    settings.setValue("orfStartMode", modes[static_cast<int>(contigWidget->orfStartMode())]);
    settings.setValue("orfArrowsRef", contigWidget->isOrfArrowsEnabled(0));
    settings.setValue("orfArrowsCons", contigWidget->isOrfArrowsEnabled(1));
    const TmConditions &tm = contigWidget->tmConditions();
    settings.setValue("tmNa", tm.naMM);
    settings.setValue("tmMg", tm.mgMM);
    settings.setValue("tmPrimer", tm.primerNM);
  }
  settings.setValue("restrictionSites", contigWidget->isRestrictionSitesVisible());
  settings.setValue("iupacConsensus", contigWidget->isIupacConsensusEnabled());
  settings.setValue("consensusMode", contigWidget->getConsensusMode() == ConsensusMode::Majority ? "majority" : "quality");
  const Trimming::Settings &trim = contigWidget->getTrimSettings();
  settings.setValue("trimMode", trim.mode == Trimming::Settings::Mott ? "mott" : "threshold");
  settings.setValue("trimErrorLimit", trim.errorLimit);
  settings.setValue("trimMinPhred", trim.minPhred);
  settings.setValue("trimMinLength", trim.minLength);
  settings.setValue("trimOnLoad", trim.onLoad);
  if (!refineFromSplit) settings.setValue("refineIterations", contigWidget->getRefineIterations());
  settings.setValue("alignThreads", contigWidget->getThreadCount());
  settings.setValue("heteroplasmy", contigWidget->isHeteroplasmyEnabled());
  const PhParams &ph = contigWidget->heteroplasmyParams();   // участок поиска — только на сессию
  settings.setValue("phMainRatio", ph.mainRatioPct);
  settings.setValue("phSecondaryRatio", ph.secondaryRatio);
  settings.setValue("phMinQuality", ph.minMeanQuality);
}

void MainWindow::readSettings() {
  // Каждое восстановленное значение переключает QAction/QComboBox, а их обработчики вызывают
  // writeSettings() — без этого флага ещё не прочитанные ключи затирались бы значениями по умолчанию.
  loadingSettings = true;
  std::unique_ptr<QSettings> settingsHolder = AppPaths::settings();   // portable-режим — INI в Data/
  QSettings &settings = *settingsHolder;
  if (settings.contains("geometry")) {
    restoreGeometry(settings.value("geometry").toByteArray());
  }
  if (settings.contains("windowState")) {
    restoreState(settings.value("windowState").toByteArray(), kWindowStateVersion);
  }
  if (analysisTabs && settings.contains("analysisTab")) {
    const QString tab = settings.value("analysisTab").toString();
    for (int i = 0; i < analysisTabs->count(); ++i)
      if (analysisTabs->widget(i)->objectName() == tab) analysisTabs->setCurrentIndex(i);
  }

  if (settings.contains("speechRate")) {
    double rate = settings.value("speechRate", 0.0).toDouble();
    contigWidget->setSpeechRate(rate);
    if (speedSlider) {
      int val = std::round((rate + 1.0) * 50.0);
      speedSlider->setValue(val);
    }
  }
  
  if (settings.contains("speechVoice")) {
    QString vName = settings.value("speechVoice").toString();
    for (const auto &v : contigWidget->getAvailableVoices()) {
      if (v.name() == vName) {
        contigWidget->setVoice(v);
        if (voiceCombo) {
          int idx = voiceCombo->findData(v.name());
          if (idx >= 0) voiceCombo->setCurrentIndex(idx);
        }
        break;
      }
    }
  }
  
  contigWidget->setBowtie2Dir(settings.value("bowtie2Dir").toString());
  contigWidget->setMinimap2Dir(settings.value("minimap2Dir").toString());
  primer3Dir = settings.value("primer3Dir").toString();
  contigWidget->setMinimap2Preset(settings.value("minimap2Preset", Minimap2::defaultPreset()).toString());
  {
    bool ok = false;
    const int v = settings.value("maxReadsPerFile", ReadSelection::kDefaultMaxReadsPerFile).toInt(&ok);
    maxReadsPerFile = ok && v >= 0 ? v : ReadSelection::kDefaultMaxReadsPerFile;
  }
  if (settings.contains("alignmentAlgorithm")) {
    int algo = settings.value("alignmentAlgorithm", 0).toInt();
    // Bowtie 2 и minimap2 при старте не восстанавливаются: референса ещё нет.
    if (algo < 0 || algo >= kAlgorithmCount || isExternalAlgorithm(static_cast<AlignmentAlgorithm>(algo))) algo = 0;
    contigWidget->setAlignmentAlgorithm(algo);
    if (algoCombo && algo >= 0 && algo < algoCombo->count()) {
      algoCombo->setCurrentIndex(algo);
    }
    if (algo >= 0 && algo < static_cast<int>(algoActions.size())) {
      algoActions[algo]->setChecked(true);
    }
  }
  
  if (settings.contains("minIdentityThreshold")) {
    double val = settings.value("minIdentityThreshold", 45.0).toDouble();
    contigWidget->setMinIdentityThreshold(val);
    if (identitySpin) {
      identitySpin->setValue(val);
    }
  }
  
  if (settings.contains("translationTable")) {
    int tableIdx = settings.value("translationTable", 0).toInt();
    contigWidget->setTranslationTable(tableIdx);
    if (tableCombo && tableIdx >= 0 && tableIdx < tableCombo->count()) {
      tableCombo->setCurrentIndex(tableIdx);
    }
  }
  
  if (settings.contains("autoRC")) {
    bool v = settings.value("autoRC", true).toBool();
    contigWidget->setAutoRC(v);
    if (actToggleAutoRc) actToggleAutoRc->setChecked(v);
  }
  
  if (settings.contains("orfA")) {
    bool v = settings.value("orfA", true).toBool();
    contigWidget->setShowOrfA(v);
    if (actToggleOrfA) actToggleOrfA->setChecked(v);
  }
  
  if (settings.contains("orfB")) {
    bool v = settings.value("orfB", true).toBool();
    contigWidget->setShowOrfB(v);
    if (actToggleOrfB) actToggleOrfB->setChecked(v);
  }
  
  if (settings.contains("restrictionSites")) {
    bool v = settings.value("restrictionSites", false).toBool();
    contigWidget->toggleRestrictionSites(v);
    if (actToggleRestr) actToggleRestr->setChecked(v);
  }
  
  if (settings.contains("iupacConsensus")) {
    bool v = settings.value("iupacConsensus", false).toBool();
    contigWidget->setConsensusIupac(v);
    if (actToggleIupac) actToggleIupac->setChecked(v);
  }
  {
    Trimming::Settings trim = contigWidget->getTrimSettings();
    if (settings.contains("trimMode")) trim.mode = settings.value("trimMode").toString() == "threshold" ? Trimming::Settings::Threshold : Trimming::Settings::Mott;
    trim.errorLimit = std::clamp(settings.value("trimErrorLimit", trim.errorLimit).toDouble(), 0.001, 0.5);
    trim.minPhred = std::clamp(settings.value("trimMinPhred", trim.minPhred).toInt(), 1, 60);
    trim.minLength = std::clamp(settings.value("trimMinLength", trim.minLength).toInt(), 0, 100000);
    trim.onLoad = settings.value("trimOnLoad", trim.onLoad).toBool();
    contigWidget->setTrimSettings(trim);
    updateTrimTooltip();
  }
  {
    const QStringList hidden = settings.value("primers/hiddenBuiltIn").toStringList();
    std::vector<Primer> lib;
    for (Primer p : Primers::builtIn()) { p.show = !hidden.contains(p.name); lib.push_back(p); }
    for (Primer &p : Primers::fromSettings(settings.value("primers/custom").toStringList())) lib.push_back(p);
    contigWidget->setPrimers(std::move(lib));
    TmConditions tm;
    tm.naMM = std::clamp(settings.value("tmNa", tm.naMM).toDouble(), 0.0, 2000.0);
    tm.mgMM = std::clamp(settings.value("tmMg", tm.mgMM).toDouble(), 0.0, 100.0);
    tm.primerNM = std::clamp(settings.value("tmPrimer", tm.primerNM).toDouble(), 1.0, 100000.0);
    contigWidget->setTmConditions(tm);
    {
      const QString m = settings.value("orfStartMode", "atg").toString();
      const Orfs::StartMode mode = m == "alternative" ? Orfs::StartMode::AtgAndAlternative
                                   : m == "stop" ? Orfs::StartMode::StopToStop : Orfs::StartMode::Atg;
      contigWidget->setOrfSettings(std::clamp(settings.value("orfMinLength", 75).toInt(), 1, 100000), mode);
      if (orfsTab) orfsTab->syncSettings();
      contigWidget->setShowOrfArrows(0, settings.value("orfArrowsRef", false).toBool());
      contigWidget->setShowOrfArrows(1, settings.value("orfArrowsCons", false).toBool());
    }
    {
      const QSignalBlocker b1(actSearchIupac), b2(actSearchProtein);
      actSearchIupac->setChecked(settings.value("searchIupac", false).toBool());
      actSearchProtein->setChecked(settings.value("searchProtein", false).toBool());
      const int mis = std::clamp(settings.value("searchMismatches", 0).toInt(), 0, 3);
      for (QAction *a : searchMismatchGroup->actions()) if (a->data().toInt() == mis) a->setChecked(true);
      applySearchOptions();
    }
    if (settings.contains("showPrimerSites")) {
      const bool v = settings.value("showPrimerSites", true).toBool();
      contigWidget->setShowPrimerSites(v);
      if (actTogglePrimerSites) actTogglePrimerSites->setChecked(v);
    }
  }
  if (settings.contains("showFeatures")) {
    const bool v = settings.value("showFeatures", true).toBool();
    contigWidget->setShowFeatures(v);
    if (actToggleFeatures) actToggleFeatures->setChecked(v);
  }
  if (settings.contains("consensusMode")) {
    const int m = Cli::parseConsensusMode(settings.value("consensusMode").toString());
    if (m >= 0) contigWidget->setConsensusMode(static_cast<ConsensusMode>(m));
  }
  if (settings.contains("refineIterations")) {
    int v = settings.value("refineIterations", 0).toInt();
    if (refineSpin) refineSpin->setValue(v);
    contigWidget->setRefineIterations(v);
  }
  if (settings.contains("alignThreads")) {
    int v = settings.value("alignThreads", 0).toInt();
    if (threadsSpin) threadsSpin->setValue(v);
    contigWidget->setThreadCount(v);
  }
  {
    PhParams ph = contigWidget->heteroplasmyParams();
    auto readDouble = [&settings](const char *key, double &value) {
      bool ok = false;
      const double v = settings.value(key).toDouble(&ok);
      if (ok) value = v;           // повреждённое значение — остаётся значение по умолчанию
    };
    readDouble("phMainRatio", ph.mainRatioPct);
    readDouble("phSecondaryRatio", ph.secondaryRatio);
    readDouble("phMinQuality", ph.minMeanQuality);
    contigWidget->setHeteroplasmyParams(ph);
  }
  if (settings.contains("heteroplasmy")) {
    bool v = settings.value("heteroplasmy", false).toBool();
    contigWidget->setHeteroplasmyEnabled(v);
    if (actToggleHeteroplasmy) actToggleHeteroplasmy->setChecked(v);
  }
  loadingSettings = false;
}

void MainWindow::createActions() {
  actOpen = new QAction(tr("📂 Open Sequencing Files..."), this);
  actOpen->setShortcut(QKeySequence::Open);
  connect(actOpen, &QAction::triggered, this, &MainWindow::openFiles);

  actLoadRef = new QAction(tr("🎯 Load Reference Sequence..."), this);
  actLoadRef->setToolTip(tr("Set a custom reference sequence from FASTA/GenBank/SnapGene/TXT"));
  connect(actLoadRef, &QAction::triggered, this, &MainWindow::loadReference);
  
  actClear = new QAction(tr("🗑 Clear Workspace"), this);
  actClear->setToolTip(tr("Remove all loaded tracks and sequences, reset workspace"));
  connect(actClear, &QAction::triggered, this, &MainWindow::clearWorkspace);
  
  actOpenProj = new QAction(tr("📁 Open Project (.ChromaZ)..."), this);
  connect(actOpenProj, &QAction::triggered, this, &MainWindow::openProject);
  
  actSaveProj = new QAction(tr("💾 Save Project (.ChromaZ)"), this);
  actSaveProj->setShortcut(QKeySequence::Save);
  connect(actSaveProj, &QAction::triggered, this, &MainWindow::saveProject);
  
  actExportFasta = new QAction(tr("📄 Export Consensus FASTA..."), this);
  connect(actExportFasta, &QAction::triggered, this, [this]() {
    QString p = QFileDialog::getSaveFileName(this, tr("Export Consensus FASTA"), "consensus.fasta", "FASTA (*.fasta *.fa)");
    if (!p.isEmpty() && !contigWidget->exportConsensusFasta(p))
      QMessageBox::warning(this, tr("Export FASTA"), tr("Nothing was exported: there is no consensus sequence or the file could not be written:\n") + p);
  });
  
  actExportGenBank = new QAction(tr("📥 Export Annotated GenBank (.gbk)..."), this);
  connect(actExportGenBank, &QAction::triggered, contigWidget, &ContigWidget::exportConsensusGenBankPrompt);
  
  actExportImage = new QAction(tr("🖼 Export View PNG..."), this);
  connect(actExportImage, &QAction::triggered, this, [this]() {
    QString p = QFileDialog::getSaveFileName(this, tr("Export View Image"), "alignment.png", "PNG (*.png)");
    if (!p.isEmpty() && !contigWidget->exportViewImage(p))
      QMessageBox::warning(this, tr("Export View PNG"), tr("The view could not be exported (the image may be too large — zoom out and try again):\n") + p);
  });
  
  // Экспорт выравнивания, ридов, консенсуса с качеством и отредактированных хроматограмм (шаг 6.12).
  actExportAligned = new QAction(tr("🧬 Export Aligned Reads (gapped FASTA)..."), this);
  connect(actExportAligned, &QAction::triggered, this, &MainWindow::exportAlignedReads);
  actExportReadsFasta = new QAction(tr("📄 Export Reads (FASTA)..."), this);
  connect(actExportReadsFasta, &QAction::triggered, this, [this]() { exportReadsDialog(false); });
  actExportReadsFastq = new QAction(tr("📄 Export Reads (FASTQ)..."), this);
  connect(actExportReadsFastq, &QAction::triggered, this, [this]() { exportReadsDialog(true); });
  actExportConsFastq = new QAction(tr("📄 Export Consensus (FASTQ)..."), this);
  actExportConsFastq->setToolTip(tr("The consensus without gaps, with the quality of each base (quality-weighted consensus)"));
  connect(actExportConsFastq, &QAction::triggered, this, &MainWindow::exportConsensusFastqDialog);
  actExportScf = new QAction(tr("📈 Export Edited Trace (SCF)..."), this);
  actExportScf->setToolTip(tr("The selected read (or all reads into a folder) as SCF v3 with the edits and trimming"));
  connect(actExportScf, &QAction::triggered, this, &MainWindow::exportScfDialog);

  // Фрагмент выравнивания — векторный PDF и PNG 300 dpi (шаг 6.13).
  actExportSelPdf = new QAction(tr("📄 Export Selection as PDF..."), this);
  actExportSelPdf->setToolTip(tr("The selected columns (or the whole alignment) as a vector PDF"));
  connect(actExportSelPdf, &QAction::triggered, contigWidget, &ContigWidget::exportSelectionPdfDialog);
  actExportSelPng = new QAction(tr("🖼 Export Selection as PNG (300 dpi)..."), this);
  connect(actExportSelPng, &QAction::triggered, contigWidget, &ContigWidget::exportSelectionPngDialog);

  actPrintExport = new QAction(tr("🖨 Print && Export PDF Report..."), this);
  actPrintExport->setShortcut(QKeySequence::Print);
  connect(actPrintExport, &QAction::triggered, contigWidget, &ContigWidget::showPrintExportDialog);
  
  actExit = new QAction(tr("❌ Exit"), this);
  connect(actExit, &QAction::triggered, this, &QWidget::close);
  
  actUndo = new QAction(tr("↩ Undo"), this);
  actUndo->setShortcut(QKeySequence::Undo);
  connect(actUndo, &QAction::triggered, contigWidget, &ContigWidget::undo);
  
  actRedo = new QAction(tr("↪ Redo"), this);
  actRedo->setShortcut(QKeySequence::Redo);
  connect(actRedo, &QAction::triggered, contigWidget, &ContigWidget::redo);
  
  actCopySeq = new QAction(tr("📋 Copy Sequence"), this);
  actCopySeq->setShortcut(QKeySequence::Copy);
  connect(actCopySeq, &QAction::triggered, contigWidget, &ContigWidget::copySelectedToClipboard);
  
  // Ctrl+A — только в области выравнивания: в полях ввода (поиск, Min Id%) оно выделяет их текст.
  actSelectAll = new QAction(tr("▭ Select Whole Sequence"), this);
  actSelectAll->setShortcut(QKeySequence::SelectAll);
  actSelectAll->setShortcutContext(Qt::WidgetWithChildrenShortcut);
  actSelectAll->setToolTip(tr("Select the whole read, consensus or reference with the selection (without a selection, the consensus)"));
  scrollArea->addAction(actSelectAll);
  connect(actSelectAll, &QAction::triggered, contigWidget, &ContigWidget::selectAll);

  actCopyImg = new QAction(tr("🖼 Copy Selection as Image"), this);
  connect(actCopyImg, &QAction::triggered, contigWidget, &ContigWidget::copySelectionAsImageToClipboard);
  
  actFind = new QAction(tr("🔍 Find Sequence..."), this);
  actFind->setShortcut(QKeySequence::Find);
  connect(actFind, &QAction::triggered, this, &MainWindow::findSequenceDialog);
  
  actFindPrev = new QAction(tr("◀ Find"), this);
  actFindPrev->setToolTip(tr("Find previous occurrence"));
  connect(actFindPrev, &QAction::triggered, this, [this]() {
    if (searchEdit && !searchEdit->text().isEmpty()) {
      contigWidget->findSequence(searchEdit->text(), false);
    }
  });
  
  // Параметры поиска (шаг 6.9): кнопка-меню рядом с полем поиска.
  actSearchIupac = new QAction(tr("Match IUPAC codes"), this);
  actSearchIupac->setCheckable(true);
  actSearchIupac->setToolTip(tr("Codes such as R, Y or N in the query match the bases they stand for"));
  actSearchProtein = new QAction(tr("Protein (translated)"), this);
  actSearchProtein->setCheckable(true);
  actSearchProtein->setToolTip(tr("Find an amino-acid sequence in the six frames of the reference and the consensus (X — any amino acid)"));
  searchMismatchGroup = new QActionGroup(this);
  for (int k = 0; k <= 3; ++k) {
    QAction *a = searchMismatchGroup->addAction(tr("Mismatches: %1").arg(k));
    a->setCheckable(true);
    a->setData(k);
    if (k == 0) a->setChecked(true);
  }
  for (QAction *a : {actSearchIupac, actSearchProtein}) connect(a, &QAction::toggled, this, [this]() { applySearchOptions(); writeSettings(); });
  connect(searchMismatchGroup, &QActionGroup::triggered, this, [this]() { applySearchOptions(); writeSettings(); });
  actGoTo = new QAction(tr("⤵ Go to..."), this);
  actGoTo->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_G));
  actGoTo->setToolTip(tr("Go to a position of the reference (or of the consensus), a column (c1234) or a feature (Ctrl+G)"));
  connect(actGoTo, &QAction::triggered, this, &MainWindow::showGoToDialog);

  // Закладки (шаг 6.10).
  actToggleBookmark = new QAction(tr("🔖 Bookmark"), this);
  actToggleBookmark->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_B));
  actToggleBookmark->setToolTip(tr("Set or remove a bookmark on the selection or on the column under the cursor (Ctrl+B)"));
  connect(actToggleBookmark, &QAction::triggered, contigWidget, &ContigWidget::toggleBookmark);
  actBookmarkNote = new QAction(tr("📝 Edit Bookmark Note..."), this);
  actBookmarkNote->setShortcut(QKeySequence(Qt::Key_F2));
  connect(actBookmarkNote, &QAction::triggered, contigWidget, &ContigWidget::editBookmarkNote);
  actNextBookmark = new QAction(tr("Next Bookmark"), this);
  actNextBookmark->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_Right));
  connect(actNextBookmark, &QAction::triggered, contigWidget, &ContigWidget::nextBookmark);
  actPrevBookmark = new QAction(tr("Previous Bookmark"), this);
  actPrevBookmark->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_Left));
  connect(actPrevBookmark, &QAction::triggered, contigWidget, &ContigWidget::prevBookmark);
  actBookmarksTab = new QAction(tr("🔖 Bookmarks Tab"), this);
  connect(actBookmarksTab, &QAction::triggered, this, &MainWindow::showBookmarksTab);

  actFindNext = new QAction(tr("Find ▶"), this);
  actFindNext->setToolTip(tr("Find next occurrence"));
  connect(actFindNext, &QAction::triggered, this, [this]() {
    if (searchEdit && !searchEdit->text().isEmpty()) {
      contigWidget->findSequence(searchEdit->text(), true);
    }
  });
  
  actNextSnp = new QAction(tr("SNP ▶"), this);
  actNextSnp->setToolTip(tr("Jump to next Single Nucleotide Polymorphism"));
  connect(actNextSnp, &QAction::triggered, contigWidget, &ContigWidget::jumpNextSNP);
  
  actPrevSnp = new QAction(tr("◀ SNP"), this);
  actPrevSnp->setToolTip(tr("Jump to previous Single Nucleotide Polymorphism"));
  connect(actPrevSnp, &QAction::triggered, contigWidget, &ContigWidget::jumpPrevSNP);

  // Точечная гетероплазмия (метод PHFinder): в меню — полное название, на панели — iconText.
  actToggleHeteroplasmy = new QAction(tr("🔵 Point Heteroplasmy (Double Peaks)"), this);
  actToggleHeteroplasmy->setIconText(tr("🔵 Heteroplasmy"));
  actToggleHeteroplasmy->setCheckable(true);
  actToggleHeteroplasmy->setToolTip(tr("Find double peaks (point heteroplasmy) in the chromatograms and mark them in cyan "
                                    "(PHFinder method); the arrow opens settings and the report"));
  connect(actToggleHeteroplasmy, &QAction::toggled, this, [this](bool val) {
    contigWidget->setHeteroplasmyEnabled(val);
    writeSettings();
    if (val) statusBar()->showMessage(tr("Heteroplasmy: double peaks in %n column(s)", nullptr, static_cast<int>(contigWidget->phColumnList().size())), 5000);
  });

  actPhSettings = new QAction(tr("⚙ Heteroplasmy Settings..."), this);
  actPhSettings->setToolTip(tr("Detection thresholds (MR, SR, AQ) and the reference region to analyse"));
  connect(actPhSettings, &QAction::triggered, this, &MainWindow::showHeteroplasmySettings);

  actPhReport = new QAction(tr("📋 Heteroplasmy Report..."), this);
  actPhReport->setToolTip(tr("Table of double peaks per read, with TSV export"));
  connect(actPhReport, &QAction::triggered, this, &MainWindow::showHeteroplasmyReport);

  actNextPh = new QAction(tr("PH ▶"), this);
  connect(actNextPh, &QAction::triggered, contigWidget, &ContigWidget::jumpNextPH);
  actPrevPh = new QAction(tr("◀ PH"), this);
  connect(actPrevPh, &QAction::triggered, contigWidget, &ContigWidget::jumpPrevPH);

  // Обрезка по качеству одним щелчком (шаг 6.4): настройки — в «Trim Settings…» (стрелка у кнопки).
  actTrimQuality = new QAction(tr("✂ Trim Low Quality"), this);
  connect(actTrimQuality, &QAction::triggered, contigWidget, &ContigWidget::trimReads);
  actTrimSettings = new QAction(tr("⚙ Trim Settings..."), this);
  actTrimSettings->setToolTip(tr("How «Trim Low Quality» trims read ends; trimming of reads when loading"));
  connect(actTrimSettings, &QAction::triggered, this, &MainWindow::showTrimSettings);
  updateTrimTooltip();
  
  actTrimVectors = new QAction(tr("✂ Trim Vector Primers"), this);
  actTrimVectors->setToolTip(tr("Trim the primers shown in the primer library (M13, T7, SP6, pGEX…) from the read ends"));
  connect(actTrimVectors, &QAction::triggered, contigWidget, &ContigWidget::trimVectors);
  
  actZoomInX = new QAction(tr("🔍+ Bases"), this);
  actZoomInX->setToolTip(tr("Increase nucleotide base width spacing"));
  connect(actZoomInX, &QAction::triggered, contigWidget, &ContigWidget::zoomInX);
  
  actZoomOutX = new QAction(tr("🔍- Bases"), this);
  actZoomOutX->setToolTip(tr("Decrease nucleotide base width spacing"));
  connect(actZoomOutX, &QAction::triggered, contigWidget, &ContigWidget::zoomOutX);
  
  actZoomInY = new QAction(tr("📈+ Peaks"), this);
  actZoomInY->setToolTip(tr("Increase chromatogram peak height amplitude"));
  connect(actZoomInY, &QAction::triggered, contigWidget, &ContigWidget::zoomInY);
  
  actZoomOutY = new QAction(tr("📉- Peaks"), this);
  actZoomOutY->setToolTip(tr("Decrease chromatogram peak height amplitude"));
  connect(actZoomOutY, &QAction::triggered, contigWidget, &ContigWidget::zoomOutY);
  
  actTrackHeightUp = new QAction(tr("↕+ Row Height"), this);
  actTrackHeightUp->setToolTip(tr("Increase the vertical row height of each track"));
  connect(actTrackHeightUp, &QAction::triggered, contigWidget, &ContigWidget::increaseTrackHeight);
  
  actTrackHeightDown = new QAction(tr("↕- Row Height"), this);
  actTrackHeightDown->setToolTip(tr("Decrease the vertical row height of each track"));
  connect(actTrackHeightDown, &QAction::triggered, contigWidget, &ContigWidget::decreaseTrackHeight);
  
  actResetZoom = new QAction(tr("🔄 Reset Zoom"), this);
  actResetZoom->setToolTip(tr("Reset peak height, row height, and horizontal spacing to defaults"));
  connect(actResetZoom, &QAction::triggered, contigWidget, &ContigWidget::resetZoom);

  // Нажатая кнопка прячет хроматограммы: остаются буквы оснований и качество, различия видны лучше.
  actBasesOnly = new QAction(tr("🔤 Bases Only"), this);
  actBasesOnly->setCheckable(true);
  actBasesOnly->setToolTip(tr("Hide the chromatograms and show only the base letters; press again to show them"));
  connect(actBasesOnly, &QAction::toggled, this, [this](bool on) {
    contigWidget->setTracesVisible(!on);
    for (QAction *a : {actZoomInY, actZoomOutY, actTrackHeightUp, actTrackHeightDown}) a->setEnabled(!on);
  });
  
  // Строка аннотаций референса (шаг 6.5): включена по умолчанию, видна, когда аннотации есть.
  actToggleFeatures = new QAction(tr("🏷 Features"), this);
  actToggleFeatures->setCheckable(true);
  actToggleFeatures->setChecked(true);
  connect(actToggleFeatures, &QAction::toggled, this, [this](bool on) {
    contigWidget->setShowFeatures(on);
    writeSettings();
  });
  updateFeaturesAction(false);

  // Отличия от референса (шаг 6.6): кнопка открывает вкладку, стрелка — экспорт TSV.
  actDifferences = new QAction(tr("📋 Differences"), this);
  connect(actDifferences, &QAction::triggered, this, &MainWindow::showDifferencesTab);
  actExportDiff = new QAction(tr("📋 Export Differences TSV..."), this);
  connect(actExportDiff, &QAction::triggered, this, [this]() { if (diffTab) diffTab->exportTsvDialog(); });
  updateDifferencesActions(false);

  // Праймеры (шаг 6.7): щелчок — строка «Primer sites», меню — вкладка, импорт, условия Tm.
  actTogglePrimerSites = new QAction(tr("🎯 Primers"), this);
  actTogglePrimerSites->setCheckable(true);
  actTogglePrimerSites->setChecked(true);
  actTogglePrimerSites->setToolTip(tr("Show or hide the binding sites of the library primers (on the reference, or on the consensus without one)"));
  connect(actTogglePrimerSites, &QAction::toggled, this, [this](bool on) {
    contigWidget->setShowPrimerSites(on);
    writeSettings();
  });
  actPrimersTab = new QAction(tr("🎯 Primers Tab"), this);
  connect(actPrimersTab, &QAction::triggered, this, &MainWindow::showPrimersTab);
  actImportPrimers = new QAction(tr("📥 Import Primers FASTA..."), this);
  connect(actImportPrimers, &QAction::triggered, this, [this]() { if (primersTab) primersTab->importFastaDialog(); });
  actTmConditions = new QAction(tr("🌡 Tm Conditions..."), this);
  actTmConditions->setToolTip(tr("Salt and primer concentrations for the nearest-neighbor Tm"));
  connect(actTmConditions, &QAction::triggered, this, &MainWindow::showTmConditions);
  // Подбор праймеров Primer3 (шаг 6.16): окно — немодальное, цель — из выделения.
  actDesignPrimers = new QAction(tr("🛠 Design Primers..."), this);
  actDesignPrimers->setToolTip(tr("Design PCR or sequencing primers for the selection, or check library primers, with Primer3 "
                               "(a separate program: Alignment → External Tools)"));
  connect(actDesignPrimers, &QAction::triggered, this, [this]() { showPrimerDesign(-1, true); });
  actWeakRegionPrimers = new QAction(tr("🛠 Sequencing Primers for Weak Regions..."), this);
  actWeakRegionPrimers->setToolTip(tr("Design sequencing primers (Primer3) to cover the consensus regions read by fewer than "
                                   "2 reads or with a mean quality below Q20"));
  connect(actWeakRegionPrimers, &QAction::triggered, this, &MainWindow::designPrimersForWeakRegions);
  connect(contigWidget, &ContigWidget::designPrimersRequested, this, [this]() { showPrimerDesign(-1, true); });
  // Лабораторные калькуляторы (шаг 6.17): без данных тоже работают; выделение подставляется.
  actLabCalc = new QAction(tr("🧮 Calculators"), this);
  actLabCalc->setToolTip(tr("Lab calculators: nucleic acid amount and copies, ligation, assembly, absorbance, dilution and "
                         "molarity, OD600 (the selected sequence is filled in)"));
  connect(actLabCalc, &QAction::triggered, this, [this]() {
    int c0 = 0, c1 = 0;
    QString seq;
    if (contigWidget->selectedColumns(c0, c1)) {
      const int src = contigWidget->hasUserReference() ? 0 : 1;
      const auto [from, to] = contigWidget->templateRange(src, c0, c1);
      seq = contigWidget->templateSequence(src).mid(from, to - from);
    }
    showLabCalculators(seq);
  });
  connect(contigWidget, &ContigWidget::labCalculatorsRequested, this, [this](const QString &seq) { showLabCalculators(seq); });

  // ORF (шаг 6.8): щелчок — строки стрелок ORF референса и консенсуса; меню — вкладка и мин. длина.
  actToggleOrfArrows = new QAction(tr("➡ ORFs"), this);
  actToggleOrfArrows->setCheckable(true);
  actToggleOrfArrows->setToolTip(tr("Show or hide the ORF arrows of the reference and the consensus (the letter rows ORF A and ORF B stay)"));
  connect(actToggleOrfArrows, &QAction::toggled, this, [this](bool on) {
    contigWidget->setShowOrfArrows(0, on);
    contigWidget->setShowOrfArrows(1, on);
    writeSettings();
  });
  actOrfArrowsRef = new QAction(tr("➡ ORF Arrows (Ref)"), this);
  actOrfArrowsCons = new QAction(tr("➡ ORF Arrows (Cons)"), this);
  for (int s = 0; s < 2; ++s) {
    QAction *a = s == 0 ? actOrfArrowsRef : actOrfArrowsCons;
    a->setCheckable(true);
    connect(a, &QAction::toggled, this, [this, s](bool on) { contigWidget->setShowOrfArrows(s, on); writeSettings(); });
  }
  actTreeTab = new QAction(tr("🌳 Tree"), this);
  actTreeTab->setToolTip(tr("Phylogenetic tree of the contig reads (Neighbor-Joining or UPGMA) in the analysis panel"));
  connect(actTreeTab, &QAction::triggered, this, [this]() {
    if (!analysisDock || !treeTab) return;
    analysisDock->show();
    analysisDock->raise();
    analysisTabs->setCurrentWidget(treeTab);
  });
  actOrfsTab = new QAction(tr("➡ ORFs Tab"), this);
  connect(actOrfsTab, &QAction::triggered, this, &MainWindow::showOrfsTab);
  actOrfMinLength = new QAction(tr("Min ORF Length..."), this);
  connect(actOrfMinLength, &QAction::triggered, this, [this]() {
    bool ok = false;
    const int v = QInputDialog::getInt(this, tr("Minimum ORF Length"), tr("Shortest ORF to list and draw (amino acids):"),
                                       contigWidget->orfMinLength(), 1, 100000, 1, &ok);
    if (!ok) return;
    contigWidget->setOrfSettings(v, contigWidget->orfStartMode());
    if (orfsTab) orfsTab->syncSettings();
    writeSettings();
  });

  actToggleOrfA = new QAction(tr("ORF A (Ref)"), this);
  actToggleOrfA->setCheckable(true);
  actToggleOrfA->setChecked(true);
  connect(actToggleOrfA, &QAction::toggled, this, [this](bool val) {
    contigWidget->setShowOrfA(val);
    writeSettings();
  });
  
  actToggleOrfB = new QAction(tr("ORF B (Cons)"), this);
  actToggleOrfB->setCheckable(true);
  actToggleOrfB->setChecked(true);
  connect(actToggleOrfB, &QAction::toggled, this, [this](bool val) {
    contigWidget->setShowOrfB(val);
    writeSettings();
  });
  
  actToggleRestr = new QAction(tr("✂ Restriction Sites"), this);
  actToggleRestr->setCheckable(true);
  actToggleRestr->setChecked(false);
  connect(actToggleRestr, &QAction::toggled, this, [this](bool val) {
    contigWidget->toggleRestrictionSites(val);
    writeSettings();
  });
  
  actSelectEnzymes = new QAction(tr("⚙ Select Enzymes..."), this);
  actSelectEnzymes->setToolTip(tr("Choose which restriction enzymes to show or hide"));
  connect(actSelectEnzymes, &QAction::triggered, contigWidget, &ContigWidget::showEnzymeSelectionDialog);
  
  actToggleIupac = new QAction(tr("IUPAC Ambiguity"), this);
  actToggleIupac->setCheckable(true);
  actToggleIupac->setChecked(false);
  connect(actToggleIupac, &QAction::toggled, this, [this](bool val) {
    contigWidget->setConsensusIupac(val);
    writeSettings();
  });
  
  // Режим консенсуса (шаг 6.3): Alignment → Consensus и кнопка на панели «View & Zoom».
  consensusGroup = new QActionGroup(this);
  actConsensusQuality = new QAction(tr("Quality-weighted"), this);
  actConsensusQuality->setToolTip(tr("Read bases vote with their Phred quality; close calls become N (like CAP3)"));
  actConsensusMajority = new QAction(tr("Majority"), this);
  actConsensusMajority->setToolTip(tr("Each read base is one vote"));
  for (QAction *a : {actConsensusQuality, actConsensusMajority}) { a->setCheckable(true); consensusGroup->addAction(a); }
  actConsensusQuality->setChecked(true);
  connect(consensusGroup, &QActionGroup::triggered, this, [this](QAction *a) {
    contigWidget->setConsensusMode(a == actConsensusMajority ? ConsensusMode::Majority : ConsensusMode::QualityWeighted);
    writeSettings();
  });

  actToggleAutoRc = new QAction(tr("🔄 Auto RC"), this);
  actToggleAutoRc->setToolTip(tr("Automatically orient complementary reads to match reference strand"));
  actToggleAutoRc->setCheckable(true);
  actToggleAutoRc->setChecked(true);
  connect(actToggleAutoRc, &QAction::toggled, this, [this](bool val) {
    contigWidget->setAutoRC(val);
    writeSettings();
  });
  
  algoGroup = new QActionGroup(this);
  for (int i = 0; i < static_cast<int>(std::size(kAlgorithmNames)); ++i) {
    QAction *a = new QAction(tr(kAlgorithmNames[i].menu), algoGroup);
    a->setCheckable(true);
    if (i == 0) a->setChecked(true);
    connect(a, &QAction::triggered, this, [this, i]() { selectAlgorithm(i); });
    algoActions.push_back(a);
  }

  actRemoveRef = new QAction(tr("✖ Remove Reference (Auto Contig)"), this);
  actRemoveRef->setIconText(tr("✖ Remove Reference"));
  connect(actRemoveRef, &QAction::triggered, contigWidget, &ContigWidget::removeReference);

  actSplitContigs = new QAction(tr("🧩 Split into Contigs"), this);
  actSplitContigs->setIconText(tr("🧩 Split"));
  connect(actSplitContigs, &QAction::triggered, this, &MainWindow::splitExcludedReads);

  actExternalTools = new QAction(tr("🧰 External Tools..."), this);
  actExternalTools->setIconText(tr("🧰 External Tools", "toolbar: shorter if needed"));   // панель выравнивания тесная
  actExternalTools->setToolTip(tr("Bowtie 2, minimap2 and Primer3: status, location and how to install them"));

  // Пресет minimap2 (-x): подменю Alignment и список на панели (виден только при выбранном minimap2).
  presetGroup = new QActionGroup(this);
  for (const Minimap2::Preset &p : Minimap2::presets()) {
    QAction *a = new QAction(p.label, presetGroup);
    a->setCheckable(true);
    a->setData(p.id);
    a->setChecked(p.id == Minimap2::defaultPreset());
    connect(a, &QAction::triggered, this, [this, id = p.id]() {
      contigWidget->setMinimap2Preset(id);
      writeSettings();
    });
    presetActions.push_back(a);
  }
  connect(actExternalTools, &QAction::triggered, this, [this]() { showExternalTools(QString()); });
  
  actBlast = new QAction(tr("🌐 BLASTn"), this);
  actBlast->setToolTip(tr("Send selected region to NCBI BLASTn in web browser"));
  connect(actBlast, &QAction::triggered, contigWidget, &ContigWidget::openInNcbiBlast);
  
  actProps = new QAction(tr("📊 Properties"), this);
  actProps->setToolTip(tr("Show GC Profile, estimated Tm, MW, and Kyte-Doolittle Hydrophobicity"));
  connect(actProps, &QAction::triggered, contigWidget, &ContigWidget::showSequenceProperties);
  
  actReadAloud = new QAction(tr("🔊 Read Aloud"), this);
  connect(actReadAloud, &QAction::triggered, contigWidget, &ContigWidget::readSelectionAloud);
  
  actStopRead = new QAction(tr("🔇 Stop"), this);
  connect(actStopRead, &QAction::triggered, contigWidget, &ContigWidget::stopReading);
  
  actSaveProjAs = new QAction(tr("💾 Save Project As..."), this);
  actSaveProjAs->setShortcut(QKeySequence::SaveAs);
  connect(actSaveProjAs, &QAction::triggered, this, &MainWindow::saveProjectAs);
  
  actVirtualGel = new QAction(tr("🧫 Virtual Gel..."), this);
  actVirtualGel->setToolTip(tr("Simulate an agarose gel of the consensus digested with the selected restriction enzymes"));
  connect(actVirtualGel, &QAction::triggered, contigWidget, &ContigWidget::showVirtualGelDialog);
  
  actCliHelp = new QAction(tr("⌨ Command-line options..."), this);
  connect(actCliHelp, &QAction::triggered, this, &MainWindow::showCliHelpDialog);
  
  actAbout = new QAction(tr("ℹ About ChromaZ..."), this);
  connect(actAbout, &QAction::triggered, this, &MainWindow::showAboutDialog);
  actAboutQt = new QAction(tr("About Qt..."), this);
  connect(actAboutQt, &QAction::triggered, qApp, &QApplication::aboutQt);
}

void MainWindow::createMenus() {
  QMenu *fileMenu = menuBar()->addMenu(tr("&File"));
  fileMenu->addAction(actOpen);
  fileMenu->addAction(actLoadRef);
  fileMenu->addAction(actRemoveRef);
  menuRecent = fileMenu->addMenu(tr("🕘 Open Recent"));
  connect(menuRecent, &QMenu::aboutToShow, this, &MainWindow::updateRecentMenu);
  fileMenu->addAction(actClear);
  fileMenu->addSeparator();
  fileMenu->addAction(actOpenProj);
  fileMenu->addAction(actSaveProj);
  fileMenu->addAction(actSaveProjAs);
  fileMenu->addSeparator();
  menuExport = fileMenu->addMenu(tr("📤 Export"));
  menuExport->addAction(actExportFasta);
  menuExport->addAction(actExportGenBank);
  menuExport->addAction(actExportImage);
  menuExport->addAction(actExportSelPdf);
  menuExport->addAction(actExportSelPng);
  menuExport->addSeparator();
  menuExport->addAction(actExportAligned);
  menuExport->addAction(actExportReadsFasta);
  menuExport->addAction(actExportReadsFastq);
  menuExport->addAction(actExportConsFastq);
  menuExport->addAction(actExportScf);
  menuExport->addSeparator();
  menuExport->addAction(actExportDiff);
  fileMenu->addSeparator();
  fileMenu->addAction(actPrintExport);
  fileMenu->addSeparator();
  fileMenu->addAction(actExit);
  
  QMenu *editMenu = menuBar()->addMenu(tr("&Edit"));
  editMenu->addAction(actUndo);
  editMenu->addAction(actRedo);
  editMenu->addSeparator();
  editMenu->addAction(actSelectAll);
  editMenu->addAction(actCopySeq);
  editMenu->addAction(actCopyImg);
  editMenu->addSeparator();
  editMenu->addAction(actFind);
  editMenu->addAction(actFindPrev);
  editMenu->addAction(actFindNext);
  QMenu *searchMenu = editMenu->addMenu(tr("🔧 Search Options"));
  searchMenu->setToolTipsVisible(true);
  searchMenu->addAction(actSearchIupac);
  for (QAction *a : searchMismatchGroup->actions()) searchMenu->addAction(a);
  searchMenu->addAction(actSearchProtein);
  editMenu->addAction(actGoTo);
  editMenu->addSeparator();
  editMenu->addAction(actToggleBookmark);
  editMenu->addAction(actBookmarkNote);
  editMenu->addAction(actPrevBookmark);
  editMenu->addAction(actNextBookmark);
  editMenu->addAction(actBookmarksTab);
  editMenu->addSeparator();
  editMenu->addAction(actTrimQuality);
  editMenu->addAction(actTrimSettings);
  editMenu->addAction(actTrimVectors);
  
  QMenu *viewMenu = menuBar()->addMenu(tr("&View"));
  viewMenu->addAction(actBasesOnly);
  viewMenu->addAction(actZoomInY);
  viewMenu->addAction(actZoomOutY);
  viewMenu->addAction(actTrackHeightUp);
  viewMenu->addAction(actTrackHeightDown);
  viewMenu->addAction(actZoomInX);
  viewMenu->addAction(actZoomOutX);
  viewMenu->addAction(actResetZoom);
  viewMenu->addSeparator();
  // Строки шапки над треками (кнопки ORF A и ORF B остаются на панели «View & Zoom»).
  menuHeaderRows = viewMenu->addMenu(tr("☰ Header Rows"));
  menuHeaderRows->setToolTipsVisible(true);
  menuHeaderRows->addAction(actToggleFeatures);
  menuHeaderRows->addAction(actTogglePrimerSites);
  menuHeaderRows->addAction(actOrfArrowsRef);
  menuHeaderRows->addAction(actOrfArrowsCons);
  menuHeaderRows->addAction(actToggleOrfA);
  menuHeaderRows->addAction(actToggleOrfB);
  viewMenu->addAction(actToggleRestr);
  viewMenu->addAction(actSelectEnzymes);
  viewMenu->addAction(actToggleIupac);
  viewMenu->addSeparator();
  viewMenu->addAction(analysisDock->toggleViewAction());
  createLanguageMenu();
  viewMenu->addSeparator();
  viewMenu->addMenu(menuLanguage);

  QMenu *alignMenu = menuBar()->addMenu(tr("&Alignment"));
  QMenu *algoSub = alignMenu->addMenu(tr("🧬 Algorithm"));
  algoSub->setToolTipsVisible(true);   // подсказка у отключённых пунктов внешних программ
  for (QAction *a : algoActions) {
    algoSub->addAction(a);
  }
  QMenu *presetMenu = alignMenu->addMenu(tr("⚙ minimap2 Preset"));
  presetMenu->setToolTipsVisible(true);
  for (QAction *a : presetActions) presetMenu->addAction(a);
  alignMenu->addAction(actToggleAutoRc);
  alignMenu->addAction(actSplitContigs);
  QMenu *consensusMenu = alignMenu->addMenu(tr("⚖ Consensus"));
  consensusMenu->setToolTipsVisible(true);
  consensusMenu->addAction(actConsensusQuality);
  consensusMenu->addAction(actConsensusMajority);
  alignMenu->addSeparator();
  alignMenu->addAction(actExternalTools);
  
  QMenu *analysisMenu = menuBar()->addMenu(tr("&Analysis"));
  analysisMenu->addAction(actSelectEnzymes);
  analysisMenu->addAction(actBlast);
  analysisMenu->addAction(actProps);
  analysisMenu->addAction(actVirtualGel);
  analysisMenu->addAction(actLabCalc);
  analysisMenu->addSeparator();
  analysisMenu->addAction(actDifferences);
  analysisMenu->addAction(actExportDiff);
  QMenu *primersMenu = analysisMenu->addMenu(tr("🎯 Primers"));
  primersMenu->addAction(actPrimersTab);
  primersMenu->addAction(actImportPrimers);
  primersMenu->addAction(actTmConditions);
  primersMenu->addSeparator();
  primersMenu->addAction(actDesignPrimers);
  primersMenu->addAction(actWeakRegionPrimers);
  QMenu *orfsMenu = analysisMenu->addMenu(tr("➡ ORFs"));
  orfsMenu->addAction(actOrfsTab);
  orfsMenu->addAction(actOrfMinLength);
  analysisMenu->addAction(actTreeTab);
  analysisMenu->addSeparator();
  analysisMenu->addAction(actPrevSnp);
  analysisMenu->addAction(actNextSnp);
  analysisMenu->addSeparator();
  analysisMenu->addAction(actToggleHeteroplasmy);
  analysisMenu->addAction(actPhSettings);
  analysisMenu->addAction(actPhReport);
  analysisMenu->addAction(actPrevPh);
  analysisMenu->addAction(actNextPh);

  QMenu *speechMenu = menuBar()->addMenu(tr("&Speech"));
  speechMenu->addAction(actReadAloud);
  speechMenu->addAction(actStopRead);
  speechMenu->addSeparator();
  
  menuVoice = speechMenu->addMenu(tr("🎙 Select Voice"));
  connect(menuVoice, &QMenu::aboutToShow, this, &MainWindow::updateVoiceActions);
  
  menuSpeed = speechMenu->addMenu(tr("⏱ Speed Presets"));
  struct SpeedPreset { QString label; double rate; };
  const std::vector<SpeedPreset> speeds = {
      {tr("0.5x (Very Slow)"), -1.0},
      {tr("0.75x (Slow)"), -0.5},
      {tr("1.0x (Normal)"), 0.0},
      {tr("1.25x (Fast)"), 0.25},
      {tr("1.5x (Faster)"), 0.5},
      {tr("1.75x (Very Fast)"), 0.75},
      {tr("2.0x (Double Speed)"), 1.0}
  };
  for (const auto &sp : speeds) {
      QAction *spAct = menuSpeed->addAction(sp.label);
      connect(spAct, &QAction::triggered, this, [this, r = sp.rate]() {
        contigWidget->setSpeechRate(r);
        writeSettings();
      });
  }
  
  QMenu *helpMenu = menuBar()->addMenu(tr("&Help"));
  helpMenu->addAction(actCliHelp);
  helpMenu->addSeparator();
  helpMenu->addAction(actAbout);
  helpMenu->addAction(actAboutQt);
}

void MainWindow::updateVoiceActions() {
  menuVoice->clear();
  const auto voices = contigWidget->getAvailableVoices();
  QVoice curVoice = contigWidget->getCurrentVoice();
  
  for (const QVoice &v : voices) {
      QString label = QString("%1 (%2)").arg(v.name()).arg(QLocale::languageToString(v.locale().language()));
      QAction *vAct = menuVoice->addAction(label);
      vAct->setCheckable(true);
      if (v.name() == curVoice.name()) vAct->setChecked(true);
      connect(vAct, &QAction::triggered, this, [this, v]() {
          contigWidget->setVoice(v);
          if (voiceCombo) {
            int idx = voiceCombo->findData(v.name());
            if (idx >= 0) voiceCombo->setCurrentIndex(idx);
          }
          writeSettings();
      });
  }
}

// Язык интерфейса: «как в системе», English и языки с переводом в ресурсах. Выбор сохраняется сразу
// (и при блокировке настроек параметрами командной строки — это явное действие пользователя), новый
// язык — после перезапуска: окна строятся один раз при запуске.
void MainWindow::createLanguageMenu() {
  menuLanguage = new QMenu(tr("🌐 Language"), this);
  auto *group = new QActionGroup(menuLanguage);
  group->setExclusive(true);
  const QStringList codes = I18n::availableLanguages();
  const QString saved = AppPaths::settings()->value(I18n::kSettingKey, QStringLiteral("auto")).toString();
  const QString systemLang = I18n::chooseLanguage(QStringLiteral("auto"), QLocale::system().uiLanguages(), codes);
  auto add = [&](const QString &code, const QString &label) {
    QAction *a = menuLanguage->addAction(label);
    a->setCheckable(true);
    a->setData(code);
    a->setChecked(code == saved || (code == QLatin1String("auto") && !codes.contains(saved) && saved != QLatin1String("en")));
    group->addAction(a);
  };
  add(QStringLiteral("auto"), tr("System default (%1)").arg(I18n::nativeName(systemLang)));
  menuLanguage->addSeparator();
  add(QStringLiteral("en"), I18n::nativeName(QStringLiteral("en")));
  for (const QString &code : codes) add(code, I18n::nativeName(code));
  connect(group, &QActionGroup::triggered, this, [this](QAction *a) {
    const QString code = a->data().toString();
    auto settings = AppPaths::settings();
    if (settings->value(I18n::kSettingKey, QStringLiteral("auto")).toString() == code) return;
    settings->setValue(I18n::kSettingKey, code);
    QMessageBox::information(this, tr("Language"), tr("The new language of the interface is used after ChromaZ is restarted."));
  });
}

void MainWindow::createToolBars() {
  // 1. Панель файлов и проекта
  QToolBar *fileBar = addToolBar(tr("File & Project"));
  fileBar->setObjectName("FileToolBar");
  fileBar->addAction(actOpen);
  fileBar->addAction(actLoadRef);
  fileBar->addAction(actRemoveRef);
  fileBar->addAction(actClear);
  fileBar->addAction(actSaveProj);
  fileBar->addAction(actPrintExport);
  // «📤 Export» — все пункты File → Export (правило 6.0).
  auto *exportButton = new QToolButton(this);
  exportButton->setText(tr("📤 Export"));
  exportButton->setToolTip(tr("Export the consensus, the alignment, the reads, traces, images and tables"));
  exportButton->setPopupMode(QToolButton::InstantPopup);
  exportButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
  exportButton->setAutoRaise(true);
  exportButton->setMenu(menuExport);
  fileBar->addWidget(exportButton);
  // «🌐 <язык>» — выбор языка интерфейса (то же меню, что View → Language); название — на самом языке.
  auto *languageButton = new QToolButton(this);
  languageButton->setText(QStringLiteral("🌐 ") + I18n::nativeName(I18n::current()));
  languageButton->setToolTip(tr("Language of the interface (the new language is used after a restart)"));
  languageButton->setPopupMode(QToolButton::InstantPopup);
  languageButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
  languageButton->setAutoRaise(true);
  languageButton->setMenu(menuLanguage);
  fileBar->addWidget(languageButton);

  // Раскладка (шаг 6.18): при окне 1280×800 все кнопки видны, ничего не уходит в скрытое продолжение
  // панели. Строки: 1) файлы; 2) выравнивание; 3) вид; 4) правка и навигация + голос; 5) анализ;
  // 6) результаты и аннотации (своей строкой — правило 6.0).
  addToolBarBreak(Qt::TopToolBarArea);

  // 2. Панель выравнивания и параметров сборки
  QToolBar *alignBar = addToolBar(tr("Alignment & Assembly"));
  alignBar->setObjectName("AlignToolBar");
  
  alignBar->addWidget(new QLabel(tr(" Algo: "), this));
  algoCombo = new QComboBox(this);
  algoCombo->setToolTip(tr("Select pairwise alignment algorithm"));
  for (const AlgorithmName &n : kAlgorithmNames) algoCombo->addItem(tr(n.combo));
  alignBar->addWidget(algoCombo);
  presetLabelAction = alignBar->addWidget(new QLabel(tr(" Preset: "), this));
  presetCombo = new QComboBox(this);
  presetCombo->setToolTip(tr("minimap2 preset (-x): map-ont suits both Sanger and Nanopore reads"));
  for (const Minimap2::Preset &p : Minimap2::presets()) presetCombo->addItem(p.label, p.id);
  // Поле узкое (строка панелей и так тесная), раскрывающийся список — с полными подписями.
  presetCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
  presetCombo->setMinimumContentsLength(10);
  presetCombo->view()->setMinimumWidth(presetCombo->view()->sizeHintForColumn(0) + 24);
  presetCombo->setCurrentIndex(presetCombo->findData(Minimap2::defaultPreset()));
  presetComboAction = alignBar->addWidget(presetCombo);
  connect(presetCombo, &QComboBox::currentIndexChanged, this, [this](int idx) {
    if (idx < 0) return;
    contigWidget->setMinimap2Preset(presetCombo->itemData(idx).toString());
    writeSettings();
  });
  alignBar->addAction(actExternalTools);

  connect(algoCombo, &QComboBox::currentIndexChanged, this, [this](int idx) { if (idx >= 0) selectAlgorithm(idx); });
  
  alignBar->addWidget(new QLabel(tr(" Min Id%: "), this));
  identitySpin = new QDoubleSpinBox(this);
  identitySpin->setToolTip(tr("Minimum identity threshold to include read into contig"));
  identitySpin->setRange(0.0, 100.0);
  identitySpin->setDecimals(1);
  identitySpin->setSingleStep(1.0);
  identitySpin->setValue(45.0);
  identitySpin->setSuffix("%");
  alignBar->addWidget(identitySpin);
  alignBar->addAction(actSplitContigs);
  
  connect(identitySpin, &QDoubleSpinBox::valueChanged, this, [this](double val) {
    contigWidget->setMinIdentityThreshold(val);
    writeSettings();
  });
  
  alignBar->addAction(actToggleAutoRc);
  
  alignBar->addWidget(new QLabel(tr(" Code: "), this));
  tableCombo = new QComboBox(this);
  tableCombo->setToolTip(tr("Genetic Code Translation Table"));
  tableCombo->addItem(tr("Standard"));
  tableCombo->addItem(tr("Vertebrate Mito"));
  tableCombo->addItem(tr("Bacterial/Plastid"));
  alignBar->addWidget(tableCombo);
  
  connect(tableCombo, &QComboBox::currentIndexChanged, this, [this](int idx) {
    if (idx < 0) return;
    contigWidget->setTranslationTable(idx);
    writeSettings();
  });
  
  alignBar->addWidget(new QLabel(tr(" Refine: "), this));
  refineSpin = new QSpinBox(this);
  refineSpin->setRange(0, 10);
  refineSpin->setToolTip(tr("Consensus refinement rounds: re-align all reads to the consensus built from the previous round (0 = off)"));
  alignBar->addWidget(refineSpin);
  connect(refineSpin, &QSpinBox::valueChanged, this, [this](int v) {
    refineFromSplit = false;   // выбрано пользователем — сохраняется как обычно
    contigWidget->setRefineIterations(v);
    writeSettings();
  });
  
  alignBar->addWidget(new QLabel(tr(" Threads: "), this));
  threadsSpin = new QSpinBox(this);
  threadsSpin->setRange(0, 64);
  threadsSpin->setSpecialValueText(tr("auto"));
  threadsSpin->setToolTip(tr("Worker threads for read alignment (auto = number of CPU cores)"));
  alignBar->addWidget(threadsSpin);
  connect(threadsSpin, &QSpinBox::valueChanged, this, [this](int v) {
    contigWidget->setThreadCount(v);
    writeSettings();
  });

  addToolBarBreak(Qt::TopToolBarArea);
  
  // 3. Панель масштабирования и отображения
  QToolBar *viewBar = addToolBar(tr("View & Zoom"));
  viewBar->setObjectName("ViewToolBar");
  viewBar->addAction(actZoomInY);
  viewBar->addAction(actZoomOutY);
  viewBar->addAction(actTrackHeightUp);
  viewBar->addAction(actTrackHeightDown);
  viewBar->addAction(actZoomInX);
  viewBar->addAction(actZoomOutX);
  viewBar->addAction(actResetZoom);
  viewBar->addSeparator();
  viewBar->addAction(actToggleOrfA);
  viewBar->addAction(actToggleOrfB);
  viewBar->addAction(actToggleRestr);
  viewBar->addAction(actToggleIupac);
  // Режим консенсуса: щелчок открывает выбор (тот же, что Alignment → Consensus).
  consensusButton = new QToolButton(this);
  consensusButton->setPopupMode(QToolButton::InstantPopup);
  consensusButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
  consensusButton->setAutoRaise(true);
  auto *consensusPopup = new QMenu(consensusButton);
  consensusPopup->setToolTipsVisible(true);
  consensusPopup->addAction(actConsensusQuality);
  consensusPopup->addAction(actConsensusMajority);
  consensusButton->setMenu(consensusPopup);
  viewBar->addWidget(consensusButton);
  syncConsensusUi(static_cast<int>(contigWidget->getConsensusMode()));

  addToolBarBreak(Qt::TopToolBarArea);
  
  // 4. Панель редактирования, поиска и SNP
  QToolBar *editBar = addToolBar(tr("Edit & Navigation"));
  editBar->setObjectName("EditToolBar");
  editBar->addAction(actUndo);
  editBar->addAction(actRedo);
  editBar->addSeparator();
  
  searchEdit = new QLineEdit(this);
  searchEdit->setPlaceholderText(tr("Find bases..."));
  searchEdit->setMaximumWidth(120);
  searchEdit->setClearButtonEnabled(true);
  connect(searchEdit, &QLineEdit::returnPressed, this, [this]() {
    if (searchEdit && !searchEdit->text().isEmpty()) {
      contigWidget->findSequence(searchEdit->text(), true);
    }
  });
  editBar->addWidget(searchEdit);
  auto *searchOptButton = new QToolButton(this);
  searchOptButton->setText("🔧");
  searchOptButton->setToolTip(tr("Search options: IUPAC codes, mismatches, protein"));
  searchOptButton->setPopupMode(QToolButton::InstantPopup);
  searchOptButton->setAutoRaise(true);
  auto *searchOptMenu = new QMenu(searchOptButton);
  searchOptMenu->setToolTipsVisible(true);
  searchOptMenu->addAction(actSearchIupac);
  for (QAction *a : searchMismatchGroup->actions()) searchOptMenu->addAction(a);
  searchOptMenu->addAction(actSearchProtein);
  searchOptButton->setMenu(searchOptMenu);
  editBar->addWidget(searchOptButton);
  editBar->addAction(actFindPrev);
  editBar->addAction(actFindNext);
  editBar->addAction(actGoTo);
  editBar->addSeparator();
  editBar->addAction(actPrevSnp);
  editBar->addAction(actNextSnp);
  editBar->addAction(actPrevPh);
  editBar->addAction(actNextPh);

  // 5. Панель анализа и тримминга
  QToolBar *analysisBar = addToolBar(tr("Analysis & Tools"));
  analysisBar->setObjectName("AnalysisToolBar");
  analysisBar->addAction(actSelectEnzymes);
  analysisBar->addAction(actTrimVectors);
  // Щелчок — обрезка с сохранёнными настройками, стрелка — «Trim Settings…».
  auto *trimButton = new QToolButton(this);
  trimButton->setDefaultAction(actTrimQuality);
  trimButton->setPopupMode(QToolButton::MenuButtonPopup);
  trimButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
  trimButton->setAutoRaise(true);
  auto *trimMenu = new QMenu(trimButton);
  trimMenu->addAction(actTrimSettings);
  trimButton->setMenu(trimMenu);
  analysisBar->addWidget(trimButton);
  analysisBar->addSeparator();
  analysisBar->addAction(actBlast);
  analysisBar->addAction(actProps);
  analysisBar->addAction(actVirtualGel);
  analysisBar->addAction(actLabCalc);
  analysisBar->addSeparator();
  // Щелчок включает и выключает поиск гетероплазмии, стрелка — параметры и отчёт.
  auto *phButton = new QToolButton(this);
  phButton->setDefaultAction(actToggleHeteroplasmy);
  phButton->setPopupMode(QToolButton::MenuButtonPopup);
  phButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
  phButton->setAutoRaise(true);
  auto *phMenu = new QMenu(phButton);
  phMenu->addAction(actPhSettings);
  phMenu->addAction(actPhReport);
  phButton->setMenu(phMenu);
  analysisBar->addWidget(phButton);

  addToolBarBreak(Qt::TopToolBarArea);

  // 6. Панель результатов и аннотаций — своей строкой, чтобы на узком окне её кнопки не уходили в
  // скрытое продолжение панели. Кнопки функций этапа 5 добавляются сюда (правило 6.0 плана).
  resultsBar = addToolBar(tr("Results & Annotations"));
  resultsBar->setObjectName("ResultsToolBar");
  resultsBar->addAction(actBasesOnly);   // на «View & Zoom» нет места при 1280 px
  resultsBar->addAction(analysisDock->toggleViewAction());
  resultsBar->addAction(actToggleFeatures);
  auto *diffButton = new QToolButton(this);
  diffButton->setDefaultAction(actDifferences);
  diffButton->setPopupMode(QToolButton::MenuButtonPopup);
  diffButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
  diffButton->setAutoRaise(true);
  auto *diffMenu = new QMenu(diffButton);
  diffMenu->addAction(actExportDiff);
  diffButton->setMenu(diffMenu);
  resultsBar->addWidget(diffButton);
  auto *primerButton = new QToolButton(this);
  primerButton->setDefaultAction(actTogglePrimerSites);
  primerButton->setPopupMode(QToolButton::MenuButtonPopup);
  primerButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
  primerButton->setAutoRaise(true);
  auto *primerMenu = new QMenu(primerButton);
  primerMenu->addAction(actPrimersTab);
  primerMenu->addAction(actImportPrimers);
  primerMenu->addAction(actTmConditions);
  primerMenu->addSeparator();
  primerMenu->addAction(actWeakRegionPrimers);
  primerButton->setMenu(primerMenu);
  resultsBar->addWidget(primerButton);
  resultsBar->addAction(actDesignPrimers);
  auto *orfButton = new QToolButton(this);
  orfButton->setDefaultAction(actToggleOrfArrows);
  orfButton->setPopupMode(QToolButton::MenuButtonPopup);
  orfButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
  orfButton->setAutoRaise(true);
  auto *orfMenu = new QMenu(orfButton);
  orfMenu->addAction(actOrfsTab);
  orfMenu->addAction(actOrfMinLength);
  orfButton->setMenu(orfMenu);
  resultsBar->addWidget(orfButton);
  resultsBar->addAction(actTreeTab);
  auto *bookmarkButton = new QToolButton(this);
  bookmarkButton->setDefaultAction(actToggleBookmark);
  bookmarkButton->setPopupMode(QToolButton::MenuButtonPopup);
  bookmarkButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
  bookmarkButton->setAutoRaise(true);
  auto *bookmarkMenu = new QMenu(bookmarkButton);
  bookmarkMenu->addAction(actPrevBookmark);
  bookmarkMenu->addAction(actNextBookmark);
  bookmarkMenu->addAction(actBookmarkNote);
  bookmarkMenu->addAction(actBookmarksTab);
  bookmarkButton->setMenu(bookmarkMenu);
  resultsBar->addWidget(bookmarkButton);

  // 7. Панель голосовой диктовки — в строке правки и навигации (после неё), анализ — своей строкой.
  QToolBar *speechBar = addToolBar(tr("Text-to-Speech Controls"));
  speechBar->setObjectName("SpeechToolBar");
  insertToolBar(analysisBar, speechBar);
  insertToolBarBreak(analysisBar);
  speechBar->addAction(actReadAloud);
  speechBar->addAction(actStopRead);
  
  voiceCombo = new QComboBox(this);
  voiceCombo->setMinimumWidth(150);
  speechBar->addWidget(new QLabel(" 🎙 ", this));
  speechBar->addWidget(voiceCombo);
  
  auto populateVoiceCombo = [this]() {
    voiceCombo->clear();
    const auto voices = contigWidget->getAvailableVoices();
    QVoice cur = contigWidget->getCurrentVoice();
    int curIdx = 0;
    for (int i = 0; i < voices.size(); ++i) {
      voiceCombo->addItem(voices[i].name(), voices[i].name());
      if (voices[i].name() == cur.name()) curIdx = i;
    }
    if (!voices.empty()) voiceCombo->setCurrentIndex(curIdx);
  };
  populateVoiceCombo();
  
  connect(voiceCombo, &QComboBox::currentIndexChanged, this, [this](int idx) {
    if (idx < 0) return;
    const auto voices = contigWidget->getAvailableVoices();
    if (idx < voices.size()) {
      contigWidget->setVoice(voices[idx]);
      writeSettings();
    }
  });
  
  speechBar->addWidget(new QLabel(" ⏱ ", this));
  speedSlider = new QSlider(Qt::Horizontal, this);
  speedSlider->setRange(0, 100);
  speedSlider->setValue(50);
  speedSlider->setMaximumWidth(90);
  speechBar->addWidget(speedSlider);
  
  speedLabel = new QLabel(" 1.0x ", this);
  speechBar->addWidget(speedLabel);
  
  connect(speedSlider, &QSlider::valueChanged, this, [this](int val) {
    double rate = (val - 50.0) / 50.0;
    double multiplier = (rate >= 0.0) ? (1.0 + rate) : (1.0 + rate * 0.5);
    speedLabel->setText(QString(" %1x ").arg(multiplier, 0, 'f', 2));
    contigWidget->setSpeechRate(rate);
  });
}

void MainWindow::loadReference() {
  QString path = QFileDialog::getOpenFileName(
      this, tr("Load Reference Sequence"), "",
      tr("Sequence Files (*.fasta *.fa *.gb *.gbk *.dna *.txt);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;"
         "SnapGene (*.dna);;Text (*.txt);;All Files (*)"));
  if (path.isEmpty()) return;

  QString error;
  const SequenceRecord ref = readReferenceFile(path, &error);   // аннотации и кольцевой флаг — из GenBank и SnapGene
  const QString &refSeq = ref.data.sequence;
  const bool refCircular = ref.circular;
  if (refSeq.isEmpty()) {
    QMessageBox::warning(this, tr("Load Reference"), error.isEmpty() ? tr("Could not extract a valid sequence from the selected file.")
                                                                 : tr("Could not read the reference file:\n") + error);
    return;
  }
  if (refSeq.length() > ContigWidget::kMaxReferenceLength) {
    QMessageBox::warning(this, tr("Load Reference"),
                         tr("The reference is %1 bp long; ChromaZ supports references up to %2 bp.")
                             .arg(QLocale().toString(refSeq.length()), QLocale().toString(ContigWidget::kMaxReferenceLength)));
    return;
  }

  // Одно действие отмены: смена референса + перевыравнивание.
  contigWidget->setReference(refSeq, true, ref.features, refCircular);
  // Праймеры SnapGene — в общую библиотеку (не в отмену: библиотека не часть проекта).
  const int nPrimers = addReferencePrimers(contigWidget, ref, path, false);
  // В «Open Recent» не добавляем: оттуда файл открылся бы как рид, а не как референс.
  const int nFeatures = static_cast<int>(contigWidget->getReferenceFeatures().size());
  statusBar()->showMessage(tr("Reference loaded: %1 (%2 bp%3%4%5)").arg(QFileInfo(path).fileName()).arg(refSeq.length())
                               .arg(refCircular ? tr(", circular") : QString())
                               .arg(nFeatures > 0 ? tr(", %1 features").arg(nFeatures) : QString())
                               .arg(nPrimers > 0 ? tr(", %n primer(s) added to the library", nullptr, nPrimers)
                                                 : QString()), 5000);
}

void MainWindow::clearWorkspace() {
  if (QMessageBox::question(this, tr("Clear Workspace"),
                            tr("Are you sure you want to remove all loaded tracks and reset the alignment view?"),
                            QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes) {
    contigWidget->clearAll();
    currentProjectPath.clear();   // новая сессия: "Save" спросит имя файла, а не перезапишет прежний проект
    updateWindowTitle();
  }
}

void MainWindow::showAboutDialog() {
  QMessageBox box(this);
  box.setWindowTitle(tr("About ChromaZ"));
  box.setIconPixmap(QPixmap(":/chromaz.png").scaled(96, 96, Qt::KeepAspectRatio, Qt::SmoothTransformation));
  box.setTextFormat(Qt::RichText);
  box.setTextInteractionFlags(Qt::TextBrowserInteraction);
  box.setText(tr("<h3>ChromaZ v%1</h3>"
                      "<p><b>Sanger Chromatogram Alignment & Contig Editor</b></p>"
                      "<p>High-performance cross-platform application for Sanger trace inspection, "
                      "contig assembly, restriction mapping, and sequence analysis.</p>"
                      "<p><b>Author:</b> Pawel Zayakin (&lt;pz@magisters.net&gt;)</p>"
                      "<p><b>GitHub:</b> <a href=\"https://github.com/zajakin/ChromaZ\">https://github.com/zajakin/ChromaZ</a></p>"
                      "<p>Released under the MIT License.</p><hr>"
                      // Обязательства лицензий и условий использования данных (L1, L6), см. licenses/.
                      "<p>Built with <b>Qt %2</b> (LGPL-3.0, see Help → About Qt).</p>"
                      "<p>Restriction enzyme data: <a href=\"http://rebase.neb.com\">REBASE</a>, a free and independent "
                      "resource; no charge is made for the REBASE data (Roberts R.J. et al., Nucleic Acids Res. 2023, "
                      "<a href=\"https://doi.org/10.1093/nar/gkac975\">doi:10.1093/nar/gkac975</a>).</p>"
                      "<p>Point heteroplasmy: the method of PHFinder (Suárez Menéndez M. et al., PeerJ 2023, "
                      "<a href=\"https://doi.org/10.7717/peerj.16028\">doi:10.7717/peerj.16028</a>).</p>"
                      "<p>Bowtie 2 (GPL-3.0), minimap2 (MIT) and Primer3 (GPL-2.0-or-later) are separate programs "
                      "that ChromaZ only runs; they are not part of ChromaZ.</p>")
                  .arg(CHROMAZ_VERSION, QString::fromLatin1(qVersion())));
  QPushButton *licenses = box.addButton(tr("Third-Party Licenses..."), QMessageBox::ActionRole);
  box.addButton(QMessageBox::Ok);
  box.exec();
  if (box.clickedButton() == licenses) showThirdPartyLicenses();
}

// Текст встроенного licenses/THIRD-PARTY-NOTICES.txt (ресурс :/THIRD-PARTY-NOTICES.txt).
void MainWindow::showThirdPartyLicenses() {
  QFile f(":/THIRD-PARTY-NOTICES.txt");
  const QString text = f.open(QIODevice::ReadOnly) ? QString::fromUtf8(f.readAll())
                                                   : tr("The third-party notices could not be read.");
  QDialog dlg(this);
  dlg.setWindowTitle(tr("Third-Party Licenses"));
  auto *layout = new QVBoxLayout(&dlg);
  auto *view = new QPlainTextEdit(text, &dlg);
  view->setReadOnly(true);
  view->setFont(monoFont(9));
  view->setLineWrapMode(QPlainTextEdit::NoWrap);
  layout->addWidget(view);
  auto *note = new QLabel("The full licence texts (LGPL-3.0, GPL-3.0) and the notices of the third-party code inside Qt "
                          "(Qt-6.7.2-third-party.txt) are in the <i>licenses</i> folder of the Windows and macOS installations.", &dlg);
  note->setWordWrap(true);
  layout->addWidget(note);
  auto *buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dlg);
  connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
  layout->addWidget(buttons);
  dlg.resize(760, 560);
  dlg.exec();
}

void MainWindow::reportError(const QString &title, const QString &message) {
  if (batchMode) {
    std::fprintf(stderr, "ChromaZ: %s: %s\n", title.toLocal8Bit().constData(), message.toLocal8Bit().constData());
    cliFailed = true;
  } else {
    QMessageBox::warning(this, title, message);
  }
}

void MainWindow::openFiles() {
  QStringList files = QFileDialog::getOpenFileNames(
    this, tr("Open Sequencing / Alignment Files"), "",
    tr("All Supported Files (*.ab1 *.scf *.fasta *.fa *.gb *.gbk *.fastq *.fq *.txt);;AB1 / SCF (*.ab1 *.scf);;FASTA / GenBank (*.fasta *.fa *.gb *.gbk);;FASTQ (*.fastq *.fq);;Text (*.txt);;All Files (*)"));
  if (files.isEmpty()) return;
  loadFiles(files);
}

bool MainWindow::loadFiles(const QStringList &files) {
  if (!contigWidget->hasTracks() && !contigWidget->isAligning()) currentProjectPath.clear();
  QStringList failed;
  std::vector<SequenceRecord> batch;   // все записи всех файлов — один шаг отмены

  auto addRecords = [&](const QString &file, const std::vector<SequenceRecord> &recs) {
    if (recs.empty()) { failed << QFileInfo(file).fileName(); return; }
    QHash<QString, int> seen;          // одинаковые имена записей в одном файле: «имя #2», «имя #3»
    for (const auto &r : recs) {
      QString id = file;
      if (recs.size() > 1) {
        const int k = ++seen[r.name];
        id = file + " [" + r.name + (k > 1 ? QString(" #%1").arg(k) : QString()) + "]";
      }
      batch.push_back({id, r.data});
    }
    addRecent(file);
  };

  for (const QString &file : files) {
    auto has = [&](const char *ext) { return file.endsWith(ext, Qt::CaseInsensitive); };
    if (has(".ab1") || has(".scf")) {
      Ab1Data d = Ab1Parser::parse(file);
      if (d.isValid) { batch.push_back({file, d}); addRecent(file); }
      else failed << QFileInfo(file).fileName() + (d.errorMessage.isEmpty() ? QString() : " (" + d.errorMessage + ")");
    } else if (has(".fasta") || has(".fa") || has(".gb") || has(".gbk")) {
      std::vector<bool> keep;
      if (!chooseRecords(file, false, keep)) continue;   // большой набор ридов: пользователь отказался
      addRecords(file, SequenceFileParser::parseFastaOrGbRecords(file, keep));
    } else if (has(".fastq") || has(".fq")) {
      std::vector<bool> keep;
      if (!chooseRecords(file, true, keep)) continue;
      addRecords(file, SequenceFileParser::parseFastq(file, keep));
    } else if (has(".txt")) {
      addRecords(file, SequenceFileParser::parseTxt(file));
    } else {
      failed << tr("%1 (unsupported format)").arg(QFileInfo(file).fileName());
    }
  }

  contigWidget->addTracks(batch, true);   // выравнивание запускается, если что-то добавлено
  if (!failed.isEmpty()) reportError(tr("Open Files"), tr("Could not load:\n%1").arg(failed.join("\n")));
  updateWindowTitle();
  return failed.isEmpty();
}

void MainWindow::openDroppedFiles(const QStringList &files) {
  QString project;
  QStringList sequences;
  for (const QString &f : files) {
    if (f.endsWith(".ChromaZ", Qt::CaseInsensitive)) { if (project.isEmpty()) project = f; }
    else sequences << f;
  }
  if (!project.isEmpty() && (!maybeSave() || !openProjectPath(project))) return;
  if (!sequences.isEmpty()) loadFiles(sequences);
}

bool MainWindow::openProjectPath(const QString &path) {
  if (!contigWidget->loadProject(path)) {
    reportError(tr("Open Project"), tr("The project could not be loaded. The file may be unreadable, corrupted, or not a ChromaZ project:\n%1").arg(path));
    return false;
  }
  return true;   // currentProjectPath и список недавних обновит сигнал projectLoaded
}

void MainWindow::openProject() {
  if (!maybeSave()) return;
  const QString path = QFileDialog::getOpenFileName(
      this, tr("Open ChromaZ Project"), QString(), tr("ChromaZ Project (*.ChromaZ)"));
  if (!path.isEmpty()) openProjectPath(path);
}

bool MainWindow::doSaveProject(const QString &path) {
  QString why;
  if (!contigWidget->saveProject(path, 9, &why)) {
    reportError(tr("Save Project"), tr("The project could not be saved to:\n%1\n\n%2").arg(QDir::toNativeSeparators(path), why));
    return false;
  }
  currentProjectPath = path;
  contigWidget->setModified(false);
  addRecent(path);
  updateWindowTitle();
  return true;
}

void MainWindow::saveProject() {
  if (currentProjectPath.isEmpty()) { saveProjectAs(); return; }
  doSaveProject(currentProjectPath);
}

void MainWindow::saveProjectAs() {
  const QString suggested = currentProjectPath.isEmpty() ? QString("project.ChromaZ") : currentProjectPath;
  QString path = QFileDialog::getSaveFileName(this, tr("Save ChromaZ Project"), suggested, tr("ChromaZ Project (*.ChromaZ)"));
  if (path.isEmpty()) return;
  if (!path.endsWith(".ChromaZ", Qt::CaseInsensitive)) path += ".ChromaZ";
  doSaveProject(path);
}

bool MainWindow::maybeSave() {
  if (batchMode || !contigWidget->isModified() || !contigWidget->hasTracks()) return true;
  const auto r = QMessageBox::question(this, tr("Unsaved changes"),
      tr("The workspace has unsaved changes. Save the project before continuing?"),
      QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Save);
  if (r == QMessageBox::Cancel) return false;
  if (r == QMessageBox::Save) { saveProject(); return !contigWidget->isModified(); }
  return true;
}

void MainWindow::updateWindowTitle() {
  QString t = tr("ChromaZ — Sanger Alignment & Contig Editor");
  if (!currentProjectPath.isEmpty()) t = QFileInfo(currentProjectPath).fileName() + " — ChromaZ";
  else if (!windowLabel.isEmpty()) t = windowLabel + " — ChromaZ";
  if (contigWidget && contigWidget->isModified() && contigWidget->hasTracks()) t = "* " + t;
  setWindowTitle(t);
}

// ---- недавние файлы ----
void MainWindow::addRecent(const QString &path) {
  if (settingsLocked || path.isEmpty()) return;
  std::unique_ptr<QSettings> settingsHolder = AppPaths::settings();   // portable-режим — INI в Data/
  QSettings &settings = *settingsHolder;
  QStringList list = settings.value("recentFiles").toStringList();
  list.removeAll(path);
  list.prepend(path);
  while (list.size() > 10) list.removeLast();
  settings.setValue("recentFiles", list);
}

void MainWindow::updateRecentMenu() {
  menuRecent->clear();
  std::unique_ptr<QSettings> settingsHolder = AppPaths::settings();   // portable-режим — INI в Data/
  QSettings &settings = *settingsHolder;
  const QStringList list = settings.value("recentFiles").toStringList();
  if (list.isEmpty()) {
    QAction *empty = menuRecent->addAction("(empty)");
    empty->setEnabled(false);
    return;
  }
  for (const QString &path : list) {
    QAction *a = menuRecent->addAction(QFileInfo(path).fileName() + "   —   " + QDir::toNativeSeparators(path));
    connect(a, &QAction::triggered, this, [this, path]() { openRecent(path); });
  }
  menuRecent->addSeparator();
  connect(menuRecent->addAction(tr("Clear list")), &QAction::triggered, this, &MainWindow::clearRecent);
}

void MainWindow::clearRecent() {
  std::unique_ptr<QSettings> settingsHolder = AppPaths::settings();   // portable-режим — INI в Data/
  QSettings &settings = *settingsHolder;
  settings.remove("recentFiles");
}

void MainWindow::openRecent(const QString &path) {
  if (!QFileInfo::exists(path)) {
    std::unique_ptr<QSettings> settingsHolder = AppPaths::settings();   // portable-режим — INI в Data/
    QSettings &settings = *settingsHolder;
    QStringList list = settings.value("recentFiles").toStringList();
    list.removeAll(path);
    settings.setValue("recentFiles", list);
    reportError(tr("Open Recent"), tr("The file no longer exists:\n%1").arg(path));
    return;
  }
  if (path.endsWith(".ChromaZ", Qt::CaseInsensitive)) {
    if (maybeSave()) openProjectPath(path);
  } else {
    loadFiles(QStringList() << path);
  }
}

// ---- автосохранение ----
QString MainWindow::autosavePath() const {
  QString dir = AppPaths::dataDir();   // portable-режим — Data/ рядом с программой
  if (dir.isEmpty()) dir = QDir::tempPath();
  QDir().mkpath(dir);
  return autosaveSlot == 0 ? dir + "/autosave.ChromaZ" : dir + QStringLiteral("/autosave-%1.ChromaZ").arg(autosaveSlot);
}

void MainWindow::maybeRestoreAutosave() {
  // Файлы автосохранения всех окон прошлого сеанса: autosave.ChromaZ и autosave-N.ChromaZ.
  const QDir dir = QFileInfo(autosavePath()).absoluteDir();
  QFileInfoList found;
  const QRegularExpression slotName(QStringLiteral("^autosave(-[0-9]+)?\\.ChromaZ$"));
  for (const QFileInfo &fi : dir.entryInfoList({QStringLiteral("autosave*.ChromaZ")}, QDir::Files, QDir::Name))
    if (slotName.match(fi.fileName()).hasMatch() && fi.size() > 0) found << fi;
  if (found.isEmpty()) return;
  std::sort(found.begin(), found.end(), [](const QFileInfo &a, const QFileInfo &b) {
    auto slot = [](const QFileInfo &f) { const QString n = f.completeBaseName(); return n == "autosave" ? 0 : n.mid(9).toInt(); };
    return slot(a) < slot(b);
  });
  QDateTime newest = found.first().lastModified();
  for (const QFileInfo &fi : found) newest = std::max(newest, fi.lastModified());
  const QString when = QLocale().toString(newest, QLocale::ShortFormat);
  const auto r = QMessageBox::question(this, tr("Restore session"),
      found.size() == 1
          ? tr("An autosaved session from %1 was found (ChromaZ may have closed unexpectedly).\nRestore it?").arg(when)
          : tr("Autosaved sessions of %n window(s) from %1 were found (ChromaZ may have closed unexpectedly).\nRestore them?",
               nullptr, static_cast<int>(found.size())).arg(when),
      QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
  if (r != QMessageBox::Yes) {
    for (const QFileInfo &fi : found) QFile::remove(fi.absoluteFilePath());
    return;
  }
  int k = 0;
  for (const QFileInfo &fi : found) {
    MainWindow *w = this;
    if (k > 0) {
      w = new MainWindow;
      w->setAttribute(Qt::WA_DeleteOnClose);
      w->move(pos() + QPoint(30 * k, 30 * k));
      w->show();
    }
    ++k;
    // Файл переходит к окну, которое его открыло: следующее автосохранение пишется туда же.
    QString path = fi.absoluteFilePath();
    const QString own = w->autosavePath();
    if (QFileInfo(own).absoluteFilePath() != path && !QFileInfo::exists(own) && QFile::rename(path, own)) path = own;
    if (!w->restoreAutosaveFile(path) && w != this) w->close();
  }
}

bool MainWindow::restoreAutosaveFile(const QString &path) {
  if (contigWidget->loadProject(path)) {
    currentProjectPath.clear();
    contigWidget->setModified(true);   // восстановленная сессия не сохранена в обычный проект
    updateWindowTitle();
    return true;
  }
  // Файл не удаляем: его ещё можно попытаться открыть новой версией программы или вручную.
  const QFileInfo fi(path);
  const QString failedPath = fi.absoluteDir().filePath(
      "autosave-failed-" + QDateTime::currentDateTime().toString("yyyyMMdd-HHmmss") + ".ChromaZ");
  if (QFile::rename(fi.absoluteFilePath(), failedPath)) {
    reportError(tr("Restore session"),
                tr("The autosaved session could not be loaded. The file was kept as:\n%1").arg(QDir::toNativeSeparators(failedPath)));
  } else {
    reportError(tr("Restore session"),
                tr("The autosaved session could not be loaded. The file was left in place:\n%1")
                    .arg(QDir::toNativeSeparators(fi.absoluteFilePath())));
  }
  return false;
}

// ---- «Split into Contigs» ----
void MainWindow::updateSplitAction() {
  if (!actSplitContigs) return;
  const int excluded = contigWidget->excludedReadCount();
  actSplitContigs->setEnabled(excluded > 0 && !contigWidget->isAligning());
  actSplitContigs->setToolTip(excluded > 0
      ? tr("Move the %n read(s) below the red line into new windows: they are assembled into contigs "
           "(Min Id%), one window per contig; reads that join no contig go to one more window", nullptr, excluded)
      : tr("All reads are in the contig: nothing to split"));
}

MainWindow *MainWindow::openContigWindow(std::vector<AlignedTrack> reads, const QString &label, int cascade, bool unassembled) {
  auto *w = new MainWindow;
  w->setAttribute(Qt::WA_DeleteOnClose);
  w->move(pos() + QPoint(30 * cascade, 30 * cascade));
  w->show();
  // Остальные настройки окно прочитало из QSettings; порог — явно: по нему риды и разделены.
  if (identitySpin && w->identitySpin) w->identitySpin->setValue(identitySpin->value());
  // Контиги собраны с уточнением (kSplitRefineRounds): с меньшим числом раундов часть ридов окна снова
  // оказалась бы ниже линии. Только в этом окне: в настройки не пишется, пока пользователь его не изменит.
  const int refine = std::max(contigWidget->getRefineIterations(), kSplitRefineRounds);
  if (w->refineSpin) { const QSignalBlocker blocker(w->refineSpin); w->refineSpin->setValue(refine); }
  w->contigWidget->setRefineIterations(refine);
  w->refineFromSplit = true;
  w->adoptReads(std::move(reads), label, unassembled);
  return w;
}

void MainWindow::adoptReads(std::vector<AlignedTrack> reads, const QString &label, bool unassembled) {
  windowLabel = label;
  unassembledWindow = unassembled;
  contigWidget->adoptTracks(std::move(reads));
  updateWindowTitle();
}

void MainWindow::splitExcludedReads() {
  if (contigWidget->isAligning()) {
    statusBar()->showMessage(tr("Wait until the alignment is finished"), 6000);
    return;
  }
  std::vector<AlignedTrack> excluded;
  const AlignJobInput job = contigWidget->excludedReadsJob(excluded);
  if (excluded.empty()) {
    statusBar()->showMessage(tr("All reads are in the contig: nothing to split"), 6000);
    return;
  }

  ContigSplit split;
  if (excluded.size() == 1) {
    split.unassembled = {0};
  } else {
    QProgressDialog dlg(tr("Assembling contigs from the reads below the line…"), tr("Cancel"), 0, 0, this);
    dlg.setWindowTitle(tr("Split into Contigs"));
    dlg.setWindowModality(Qt::WindowModal);
    dlg.setAutoReset(false);
    dlg.setAutoClose(false);
    dlg.setMinimumDuration(0);
    std::atomic<bool> cancel{false};
    connect(&dlg, &QProgressDialog::canceled, this, [&cancel]() { cancel = true; });
    QThread *thread = QThread::create([&]() {
      split = ::splitIntoContigs(job, cancel, [&dlg](int done, int total, const QString &stage) {
        QMetaObject::invokeMethod(&dlg, [&dlg, done, total, stage]() {
          dlg.setMaximum(total);
          dlg.setValue(std::min(done, total));
          dlg.setLabelText(stage);
        }, Qt::QueuedConnection);
      });
    });
    QEventLoop loop;
    connect(thread, &QThread::finished, &loop, &QEventLoop::quit);
    thread->start();
    dlg.show();
    loop.exec();
    thread->wait();
    delete thread;
    QCoreApplication::removePostedEvents(&dlg);   // обновления прогресса, не дошедшие до окна
  }
  if (split.cancelled) { statusBar()->showMessage(tr("Splitting cancelled"), 6000); return; }
  if (!split.error.isEmpty()) { reportError(tr("Split into Contigs"), split.error); return; }
  if (unassembledWindow && split.contigs.empty()) {
    // Здесь уже несобранные риды: новое такое же окно ничего бы не дало.
    statusBar()->showMessage(tr("The reads below the line form no contig at Min Id% = %1%")
                                 .arg(QLocale().toString(identitySpin ? identitySpin->value() : 0.0)), 10000);
    return;
  }

  contigWidget->removeExcludedTracks();
  int cascade = 1;
  for (const std::vector<int> &group : split.contigs) {
    std::vector<AlignedTrack> reads;
    for (int k : group) reads.push_back(excluded[static_cast<size_t>(k)]);
    openContigWindow(std::move(reads), tr("Contig %1").arg(cascade + 1), cascade, false);
    ++cascade;
  }
  if (!split.unassembled.empty()) {
    std::vector<AlignedTrack> reads;
    for (int k : split.unassembled) reads.push_back(excluded[static_cast<size_t>(k)]);
    openContigWindow(std::move(reads), tr("Unassembled reads"), cascade, true);
  }
  const int contigs = static_cast<int>(split.contigs.size());
  const int lone = static_cast<int>(split.unassembled.size());
  QString msg;
  if (contigs == 0) {
    msg = tr("%n read(s) form no contig: moved to a new window", nullptr, lone);
  } else {
    msg = tr("%n new contig window(s)", nullptr, contigs);
    if (lone > 0) msg += tr("; %n read(s) joined no contig", nullptr, lone);
  }
  statusBar()->showMessage(msg, 15000);
  if (contigWidget->isAligning()) pendingTrimMessage = msg;   // не затирается сообщением о перевыравнивании
}

// Кнопка «🏷 Features» не прячется: без аннотаций у референса она отключена и объясняет почему.
void MainWindow::updateFeaturesAction(bool hasFeatures) {
  if (!actToggleFeatures) return;
  actToggleFeatures->setEnabled(hasFeatures);
  actToggleFeatures->setToolTip(hasFeatures ? tr("Show or hide the annotations (features) of the reference")
                                            : tr("The reference has no annotations: load a GenBank (.gb, .gbk) reference to see its features"));
}

void MainWindow::updateDifferencesActions(bool hasReference) {
  for (QAction *a : {actDifferences, actExportDiff}) if (a) a->setEnabled(hasReference);
  if (actDifferences)
    actDifferences->setToolTip(hasReference ? tr("Differences of the consensus from the reference (the arrow exports them as TSV)")
                                            : tr("Load a reference sequence to see differences"));
}

void MainWindow::showDifferencesTab() {
  if (!analysisDock || !diffTab) return;
  analysisDock->show();
  analysisDock->raise();
  analysisTabs->setCurrentWidget(diffTab);
}

// Строка статистики вкладки «Coverage» и сводка отличий от референса.
void MainWindow::updateStatsLabel() {
  const ColumnStats &s = contigWidget->columnStats();
  if (s.totalCols == 0 || s.maxDepth == 0) { statsLabel->setText(tr("No alignment")); return; }
  QString text = tr("Columns: %1   |   Covered: %2 (%3%)   |   Mean depth: %4   |   Max depth: %5   |   Depth ≥ 2: %6%   |   Low-quality columns (Q<20): %7")
      .arg(s.totalCols).arg(s.coveredCols).arg(100.0 * s.coveredCols / s.totalCols, 0, 'f', 1)
      .arg(s.meanDepth, 0, 'f', 1).arg(s.maxDepth).arg(100.0 * s.multiCols / s.totalCols, 0, 'f', 1).arg(s.lowQualCols);
  if (s.totalGc >= 0) text += tr("   |   GC: %1%").arg(s.totalGc, 0, 'f', 1);
  const QString diff = diffTab ? diffTab->summaryText() : QString();
  if (!diff.isEmpty() && contigWidget->hasUserReference()) text += "   |   " + diff;
  statsLabel->setText(text);
}

void MainWindow::showPrimersTab() {
  if (!analysisDock || !primersTab) return;
  analysisDock->show();
  analysisDock->raise();
  analysisTabs->setCurrentWidget(primersTab);
}

// «Design Primers» (шаг 6.16): одно немодальное окно; Primer3 ищется с каталогом из «External Tools».
void MainWindow::showPrimerDesign(int mode, bool fromSelection) {
  if (!primerDesign) {
    PrimerDesignDialog::Hooks hooks;
    hooks.locate = [this]() { return Primer3::locate(primer3Dir); };
    hooks.addToLibrary = [this](std::vector<Primer> list) {
      const int n = primersTab ? primersTab->addPrimers(std::move(list)) : 0;
      if (n > 0) writeSettings();
      return n;
    };
    hooks.projectName = [this]() { return currentProjectPath.isEmpty() ? QString() : QFileInfo(currentProjectPath).completeBaseName(); };
    hooks.showExternalTools = [this]() { showExternalTools(ExternalTools::info(ExternalTools::Tool::Primer3).id); };
    hooks.showTmConditions = [this]() { showTmConditions(); };
    primerDesign = new PrimerDesignDialog(contigWidget, hooks, this);
  }
  if (mode >= 0) primerDesign->setMode(static_cast<PrimerDesignDialog::Mode>(mode));
  if (fromSelection) primerDesign->useSelection();
  primerDesign->show();
  primerDesign->raise();
  primerDesign->activateWindow();
}

void MainWindow::showLabCalculators(const QString &sequence) {
  if (!labCalc) labCalc = new LabCalcDialog(this);
  if (!sequence.isEmpty()) labCalc->setSequence(sequence);
  labCalc->show();
  labCalc->raise();
  labCalc->activateWindow();
}

// Праймеры секвенирования для участков консенсуса с глубиной меньше 2 или средним Q меньше 20.
void MainWindow::designPrimersForWeakRegions() {
  const QString cons = contigWidget->templateSequence(1);
  if (cons.isEmpty()) {
    QMessageBox::information(this, tr("Sequencing Primers for Weak Regions"), tr("There is no consensus yet: open and align reads first."));
    return;
  }
  const ColumnStats &st = contigWidget->columnStats();
  std::vector<int> depth;
  std::vector<float> meanQ;
  depth.reserve(static_cast<size_t>(cons.size()));
  for (int pos = 0; pos < cons.size(); ++pos) {
    const int col = contigWidget->templateColumn(1, pos);
    const bool ok = col >= 0 && col < static_cast<int>(st.depth.size());
    depth.push_back(ok ? st.depth[static_cast<size_t>(col)] : 0);
    meanQ.push_back(ok && col < static_cast<int>(st.meanQ.size()) ? st.meanQ[static_cast<size_t>(col)] : -1.0f);
  }
  const std::vector<std::pair<int, int>> weak = Primer3::weakRegions(depth, meanQ);
  if (weak.empty()) {
    QMessageBox::information(this, tr("Sequencing Primers for Weak Regions"),
                             tr("Every consensus base is read by at least 2 reads with a mean quality of Q20 or more."));
    return;
  }
  showPrimerDesign(PrimerDesignDialog::Sequencing, false);
  primerDesign->setTargets(weak);
  int bases = 0;
  for (const auto &w : weak) bases += w.second;
  statusBar()->showMessage(tr("%n weak region(s) (%1 bp): press «Design» for sequencing primers", nullptr, static_cast<int>(weak.size()))
                               .arg(bases), 8000);
}

// Условия расчёта Tm: для праймеров библиотеки и для окна «Properties».
void MainWindow::showTmConditions() {
  QDialog dlg(this);
  dlg.setWindowTitle(tr("Tm Conditions"));
  auto *form = new QFormLayout(&dlg);
  auto *intro = new QLabel(tr("Nearest-neighbor Tm (SantaLucia 1998) of the library primers and of the selection in «Properties»."), &dlg);
  intro->setWordWrap(true);
  form->addRow(intro);
  const TmConditions cur = contigWidget->tmConditions();
  auto spin = [&](double lo, double hi, int decimals, const QString &suffix, double value) {
    auto *s = new QDoubleSpinBox(&dlg);
    s->setRange(lo, hi);
    s->setDecimals(decimals);
    s->setSuffix(suffix);
    s->setValue(value);
    return s;
  };
  QDoubleSpinBox *na = spin(0.0, 2000.0, 1, " mM", cur.naMM);
  QDoubleSpinBox *mg = spin(0.0, 100.0, 2, " mM", cur.mgMM);
  QDoubleSpinBox *pr = spin(1.0, 100000.0, 1, " nM", cur.primerNM);
  form->addRow(tr("Na⁺ / K⁺:"), na);
  form->addRow(tr("Mg²⁺:"), mg);
  form->addRow(tr("Primer:"), pr);
  auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::RestoreDefaults, &dlg);
  form->addRow(box);
  connect(box, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
  connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
  connect(box->button(QDialogButtonBox::RestoreDefaults), &QPushButton::clicked, &dlg, [=]() {
    const TmConditions d;
    na->setValue(d.naMM); mg->setValue(d.mgMM); pr->setValue(d.primerNM);
  });
  if (dlg.exec() != QDialog::Accepted) return;
  TmConditions c;
  c.naMM = na->value();
  c.mgMM = mg->value();
  c.primerNM = pr->value();
  contigWidget->setTmConditions(c);
  writeSettings();
}

void MainWindow::showOrfsTab() {
  if (!analysisDock || !orfsTab) return;
  analysisDock->show();
  analysisDock->raise();
  analysisTabs->setCurrentWidget(orfsTab);
}

// Кнопка «➡ ORFs» включена, если показана хотя бы одна строка стрелок; пункты меню — по строкам.
void MainWindow::syncOrfArrowActions() {
  const bool ref = contigWidget->isOrfArrowsEnabled(0), cons = contigWidget->isOrfArrowsEnabled(1);
  const QSignalBlocker b1(actToggleOrfArrows), b2(actOrfArrowsRef), b3(actOrfArrowsCons);
  actToggleOrfArrows->setChecked(ref || cons);
  actOrfArrowsRef->setChecked(ref);
  actOrfArrowsCons->setChecked(cons);
}

void MainWindow::applySearchOptions() {
  SeqSearch::Options o;
  o.iupac = actSearchIupac->isChecked();
  o.protein = actSearchProtein->isChecked();
  o.mismatches = searchMismatchGroup->checkedAction() ? searchMismatchGroup->checkedAction()->data().toInt() : 0;
  contigWidget->setSearchOptions(o);
  if (searchEdit) searchEdit->setPlaceholderText(o.protein ? tr("Find protein...") : tr("Find bases..."));
}

// Edit → Go to position: позиция, колонка «c1234» или имя признака (с автодополнением).
void MainWindow::showGoToDialog() {
  QDialog dlg(this);
  dlg.setWindowTitle(tr("Go to"));
  auto *form = new QFormLayout(&dlg);
  auto *edit = new QLineEdit(&dlg);
  edit->setPlaceholderText(contigWidget->hasUserReference() ? tr("position in the reference, c1234 or a feature name")
                                                            : tr("position in the consensus or c1234 (column)"));
  auto *completer = new QCompleter(contigWidget->featureNames(), edit);
  completer->setCaseSensitivity(Qt::CaseInsensitive);
  completer->setFilterMode(Qt::MatchContains);
  edit->setCompleter(completer);
  form->addRow(tr("Go to:"), edit);
  auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
  form->addRow(box);
  connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
  connect(box, &QDialogButtonBox::accepted, &dlg, [&]() {
    QString why;
    if (contigWidget->goToPosition(edit->text(), &why)) dlg.accept();
    else QMessageBox::information(&dlg, tr("Go to"), why);
  });
  dlg.exec();
}

void MainWindow::showBookmarksTab() {
  if (!analysisDock || !bookmarksTab) return;
  analysisDock->show();
  analysisDock->raise();
  analysisTabs->setCurrentWidget(bookmarksTab);
}

// ---- экспорт (шаг 6.12) ----
void MainWindow::exportAlignedReads() {
  if (!contigWidget->hasTracks()) { QMessageBox::information(this, tr("Export Aligned Reads"), tr("There are no reads to export.")); return; }
  const QString path = QFileDialog::getSaveFileName(this, tr("Export Aligned Reads"), "aligned_reads.fasta", "FASTA (*.fasta *.fa)");
  if (path.isEmpty()) return;
  bool withExcluded = false;
  if (const int n = contigWidget->excludedReadCount(); n > 0)
    withExcluded = QMessageBox::question(this, tr("Export Aligned Reads"), tr("Include the %1 reads excluded from the contig?").arg(n)) == QMessageBox::Yes;
  if (!contigWidget->exportAlignedFasta(path, withExcluded)) QMessageBox::warning(this, tr("Export Aligned Reads"), tr("The file could not be written:\n") + path);
  else statusBar()->showMessage(tr("Aligned reads written: ") + QDir::toNativeSeparators(path), 6000);
}

void MainWindow::exportReadsDialog(bool fastq) {
  if (!contigWidget->hasTracks()) { QMessageBox::information(this, tr("Export Reads"), tr("There are no reads to export.")); return; }
  bool ok = false;
  const QStringList orientations{tr("As aligned (reverse reads reverse-complemented)"), tr("Original (as read)")};
  const QString orientation = QInputDialog::getItem(this, tr("Export Reads"), tr("Orientation of the reads:"),
                                                    orientations, 0, false, &ok);
  if (!ok) return;
  const QString path = QFileDialog::getSaveFileName(this, tr("Export Reads"), fastq ? "reads.fastq" : "reads.fasta",
                                                    fastq ? "FASTQ (*.fastq *.fq)" : "FASTA (*.fasta *.fa)");
  if (path.isEmpty()) return;
  QString warning;
  if (!contigWidget->exportReads(path, fastq, orientation == orientations.first(), &warning))
    QMessageBox::warning(this, tr("Export Reads"), tr("The file could not be written:\n") + path);
  else statusBar()->showMessage(warning.isEmpty() ? tr("Reads written: ") + QDir::toNativeSeparators(path) : warning, 10000);
}

void MainWindow::exportConsensusFastqDialog() {
  const QString path = QFileDialog::getSaveFileName(this, tr("Export Consensus FASTQ"), "consensus.fastq", "FASTQ (*.fastq *.fq)");
  if (path.isEmpty()) return;
  if (!contigWidget->exportConsensusFastq(path))
    QMessageBox::warning(this, tr("Export Consensus FASTQ"), tr("Nothing was exported: there is no consensus sequence or the file could not be written:\n") + path);
}

void MainWindow::exportScfDialog() {
  if (!contigWidget->hasTracks()) { QMessageBox::information(this, tr("Export Edited Trace"), tr("There are no reads to export.")); return; }
  const int t = contigWidget->selectedTrack();
  if (t >= 0) {
    const QString path = QFileDialog::getSaveFileName(this, tr("Export Edited Trace (SCF)"), "edited.scf", "SCF (*.scf)");
    if (path.isEmpty()) return;
    if (!contigWidget->exportTraceScf(t, path))
      QMessageBox::warning(this, tr("Export Edited Trace"), tr("The read has no trace data, or the file could not be written:\n") + path);
    return;
  }
  const QString dir = QFileDialog::getExistingDirectory(this, tr("Folder for the edited traces of all reads (SCF)"));
  if (dir.isEmpty()) return;
  const int written = contigWidget->exportAllTracesScf(dir);
  statusBar()->showMessage(tr("%1 of %2 reads written as SCF to %3").arg(written).arg(contigWidget->trackCount()).arg(QDir::toNativeSeparators(dir)), 10000);
}

void MainWindow::updateTrimTooltip() {
  if (!actTrimQuality) return;
  const Trimming::Settings &s = contigWidget->getTrimSettings();
  QString how = s.mode == Trimming::Settings::Mott ? tr("Mott, error limit %1").arg(s.errorLimit)
                                                    : tr("bases below Phred %1").arg(s.minPhred);
  if (s.minLength > 0) how += tr("; reads that would become shorter than %1 bases stay whole").arg(s.minLength);
  actTrimQuality->setToolTip(tr("Trim the low-quality ends of all reads now (%1).\nThe arrow opens Trim Settings.").arg(how));
}

void MainWindow::showTrimSettings() {
  TrimSettingsDialog dlg(contigWidget->getTrimSettings(), this);
  if (dlg.exec() != QDialog::Accepted) return;
  contigWidget->setTrimSettings(dlg.settings());
  updateTrimTooltip();
  writeSettings();
}

void MainWindow::syncConsensusUi(int mode) {
  const bool majority = mode == static_cast<int>(ConsensusMode::Majority);
  if (actConsensusMajority) (majority ? actConsensusMajority : actConsensusQuality)->setChecked(true);
  if (consensusButton) {
    consensusButton->setText(majority ? tr("⚖ Consensus: Majority") : tr("⚖ Consensus: Quality"));
    consensusButton->setToolTip(majority ? tr("Consensus: each read base is one vote (click to change)")
                                         : tr("Consensus: read bases vote with their Phred quality (click to change)"));
  }
}

// ---- нижняя панель анализа: вкладки «Coverage» (миникарта и статистика) и вкладки шагов 6.6–6.10 ----
void MainWindow::createAnalysisDock() {
  analysisDock = new QDockWidget(tr("Analysis Panel"), this);
  analysisDock->setObjectName("CoverageDock");   // прежнее имя: сохранённая раскладка окна восстанавливается
  analysisTabs = new QTabWidget(analysisDock);
  analysisTabs->setDocumentMode(true);
  QWidget *box = new QWidget(analysisTabs);
  box->setObjectName("CoverageTab");   // имя вкладки — для запоминания активной вкладки
  QVBoxLayout *lay = new QVBoxLayout(box);
  lay->setContentsMargins(4, 2, 4, 2);
  lay->setSpacing(2);
  miniMap = new MiniMapWidget(contigWidget, scrollArea, box);
  statsLabel = new QLabel(tr("No alignment"), box);
  lay->addWidget(miniMap, 1);
  auto *statsRow = new QHBoxLayout;
  statsRow->addWidget(statsLabel, 1);
  auto *weakBtn = new QToolButton(box);
  weakBtn->setDefaultAction(actWeakRegionPrimers);
  weakBtn->setToolButtonStyle(Qt::ToolButtonTextOnly);
  weakBtn->setAutoRaise(true);
  statsRow->addWidget(weakBtn);
  lay->addLayout(statsRow);
  analysisTabs->addTab(box, tr("🗺 Coverage"));
  diffTab = new DifferencesTab(analysisTabs);
  diffTab->setObjectName("DifferencesTab");
  analysisTabs->addTab(diffTab, tr("📋 Differences"));
  primersTab = new PrimersTab(contigWidget, analysisTabs);
  primersTab->setObjectName("PrimersTab");
  analysisTabs->addTab(primersTab, tr("🎯 Primers"));
  {
    auto *design = new QPushButton(tr("🛠 Design..."), primersTab);
    design->setToolTip(actDesignPrimers->toolTip());
    connect(design, &QPushButton::clicked, this, [this]() { showPrimerDesign(PrimerDesignDialog::Pcr, true); });
    auto *check = new QPushButton(tr("🔍 Check with Primer3"), primersTab);
    check->setToolTip(tr("Tm, GC, self-dimers, hairpin and 3' end stability by Primer3 for the primers selected in this table "
                         "(all primers when no row is selected); they are ticked in the «Design Primers» window"));
    connect(check, &QPushButton::clicked, this, [this]() {
      showPrimerDesign(PrimerDesignDialog::Check, false);
      if (!primerDesign) return;
      primerDesign->setCheckedPrimers(primersTab->selectedPrimers());
      primerDesign->startDesign();
    });
    primersTab->buttonRow()->addWidget(design);
    primersTab->buttonRow()->addWidget(check);
  }
  // Число сайтов на вкладке зависит от библиотеки, консенсуса и референса.
  connect(contigWidget, &ContigWidget::primersChanged, primersTab, &PrimersTab::markStale);
  connect(contigWidget, &ContigWidget::consensusUpdated, primersTab, &PrimersTab::markStale);
  connect(contigWidget, &ContigWidget::userReferenceChanged, primersTab, &PrimersTab::markStale);
  orfsTab = new OrfsTab(contigWidget, analysisTabs);
  orfsTab->setObjectName("OrfsTab");
  analysisTabs->addTab(orfsTab, tr("➡ ORFs"));
  connect(contigWidget, &ContigWidget::orfsChanged, orfsTab, &OrfsTab::markStale);
  connect(orfsTab, &OrfsTab::settingsChanged, this, &MainWindow::writeSettings);
  treeTab = new TreeTab(contigWidget, analysisTabs);
  treeTab->setObjectName("TreeTab");
  analysisTabs->addTab(treeTab, tr("🌳 Tree"));
  connect(contigWidget, &ContigWidget::consensusUpdated, treeTab, &TreeTab::markStale);
  connect(contigWidget, &ContigWidget::userReferenceChanged, treeTab, &TreeTab::markStale);
  connect(contigWidget, &ContigWidget::minIdentityThresholdChanged, treeTab, &TreeTab::markStale);
  bookmarksTab = new BookmarksTab(contigWidget, analysisTabs);
  bookmarksTab->setObjectName("BookmarksTab");
  analysisTabs->addTab(bookmarksTab, tr("🔖 Bookmarks"));
  connect(contigWidget, &ContigWidget::bookmarksChanged, bookmarksTab, &BookmarksTab::markStale);
  connect(diffTab, &DifferencesTab::rangeActivated, contigWidget, &ContigWidget::showConsensusRange);
  // Отличия пересчитываются после изменения консенсуса, референса, аннотаций или кода (с задержкой:
  // правки идут сериями); таблица заполняется, только когда вкладка видна.
  diffTimer = new QTimer(this);
  diffTimer->setSingleShot(true);
  diffTimer->setInterval(250);
  connect(diffTimer, &QTimer::timeout, this, [this]() {
    const bool hasRef = contigWidget->hasUserReference();
    diffTab->setEvents(hasRef ? contigWidget->differences() : std::vector<Variants::Event>(), hasRef);
    updateStatsLabel();
  });
  connect(contigWidget, &ContigWidget::consensusUpdated, diffTimer, qOverload<>(&QTimer::start));
  connect(contigWidget, &ContigWidget::userReferenceChanged, diffTimer, qOverload<>(&QTimer::start));
  connect(contigWidget, &ContigWidget::referenceFeaturesChanged, diffTimer, qOverload<>(&QTimer::start));
  connect(contigWidget, &ContigWidget::translationTableChanged, diffTimer, qOverload<>(&QTimer::start));
  analysisDock->setWidget(analysisTabs);
  addDockWidget(Qt::BottomDockWidgetArea, analysisDock);
  analysisDock->toggleViewAction()->setText(tr("🗂 Analysis Panel"));
  analysisDock->toggleViewAction()->setToolTip(tr("Show or hide the analysis panel at the bottom of the window"));
  // Подключать после добавления вкладок: первая вкладка меняет текущую, а writeSettings() до
  // readSettings() затёр бы сохранённые настройки.
  connect(analysisTabs, &QTabWidget::currentChanged, this, [this](int) { writeSettings(); });

  connect(contigWidget, &ContigWidget::statsChanged, this, &MainWindow::updateStatsLabel);
}

// ---- командная строка ----
void MainWindow::showCliHelpDialog() {
  QDialog dlg(this);
  dlg.setWindowTitle(tr("Command-line options"));
  dlg.resize(860, 640);
  QVBoxLayout *l = new QVBoxLayout(&dlg);
  QPlainTextEdit *edit = new QPlainTextEdit(Cli::helpText());
  edit->setReadOnly(true);
  edit->setFont(monoFont(9));
  edit->setLineWrapMode(QPlainTextEdit::NoWrap);
  l->addWidget(edit);
  QPushButton *btn = new QPushButton(tr("Close"));
  connect(btn, &QPushButton::clicked, &dlg, &QDialog::accept);
  l->addWidget(btn, 0, Qt::AlignRight);
  dlg.exec();
}

void MainWindow::runNextCliStep() {
  while (!cliSteps.empty()) {
    if (contigWidget->isAligning()) return;       // продолжим по окончании выравнивания
    auto step = cliSteps.front();
    cliSteps.erase(cliSteps.begin());
    step();
  }
}

void MainWindow::applyCommandLine(const QCommandLineParser &p) {
  const QStringList positional = p.positionalArguments();
  bool any = !positional.isEmpty();
  for (const QString &name : p.optionNames()) if (name != "help" && name != "h" && name != "version" && name != "v") any = true;
  if (!any) return;

  // Сохранённые настройки не трогаем в пакетном режиме и при параметрах, меняющих настройки
  // (иначе разовый запуск переписал бы их). Простое «Открыть с помощью» (ChromaZ file.ab1)
  // по-прежнему запоминает окно и недавние файлы.
  static const char *settingOptions[] = {"algorithm", "min-identity", "table", "no-auto-rc", "iupac", "consensus", "refine",
                                         "threads", "no-orf-a", "no-orf-b", "restriction", "heteroplasmy",
                                         "ph-main-ratio", "ph-secondary-ratio", "ph-min-quality", "bowtie2-dir",
                                         "minimap2-dir", "minimap2-preset", "max-reads"};
  bool changesSettings = false;
  for (const char *name : settingOptions) if (p.isSet(name)) changesSettings = true;
  settingsLocked = p.isSet("quit") || changesSettings;
  batchMode = p.isSet("quit");
  loadingSettings = true;

  if (p.isSet("bowtie2-dir")) contigWidget->setBowtie2Dir(p.value("bowtie2-dir"));
  if (p.isSet("minimap2-dir")) contigWidget->setMinimap2Dir(p.value("minimap2-dir"));
  if (p.isSet("minimap2-preset")) {
    const QString preset = p.value("minimap2-preset").trimmed();
    if (Minimap2::isValidPreset(preset)) contigWidget->setMinimap2Preset(preset);
    else reportError("Command line", "Unknown --minimap2-preset (use map-ont, lr:hq, map-hifi or sr): " + preset);
  }
  if (p.isSet("max-reads")) {
    bool ok = false;
    const int v = p.value("max-reads").toInt(&ok);
    if (!ok || v < 0) reportError("Command line", "Invalid --max-reads value (a number, 0 = no limit): " + p.value("max-reads"));
    else maxReadsPerFile = v;
  }
  if (p.isSet("primers")) {   // праймеры на время сеанса (в настройки не пишутся)
    QFile pf(p.value("primers"));
    if (!pf.open(QIODevice::ReadOnly | QIODevice::Text)) reportError("Command line", "Could not read the primers file: " + p.value("primers"));
    else {
      std::vector<Primer> extra = Primers::parseText(QString::fromUtf8(pf.readAll()));
      if (extra.empty()) reportError("Command line", "No primers were found in " + p.value("primers") + " (FASTA or «name<TAB>sequence» lines).");
      std::vector<Primer> lib = contigWidget->primers();
      for (Primer &x : extra) { x.sessionOnly = true; lib.push_back(std::move(x)); }
      contigWidget->setPrimers(std::move(lib));
    }
  }
  int externalAlgorithm = -1;   // Bowtie 2 / minimap2 — отдельным шагом, когда референс уже загружен
  if (p.isSet("algorithm")) {
    int a = Cli::parseAlgorithm(p.value("algorithm"));
    if (a < 0) reportError("Command line", "Unknown algorithm: " + p.value("algorithm"));
    else if (isExternalAlgorithm(static_cast<AlignmentAlgorithm>(a))) externalAlgorithm = a;
    else algoCombo->setCurrentIndex(a);
  }
  if (p.isSet("min-identity")) {
    bool ok = false; double v = p.value("min-identity").toDouble(&ok);
    if (!ok || v < 0 || v > 100) reportError("Command line", "Invalid --min-identity value"); else identitySpin->setValue(v);
  }
  if (p.isSet("table")) {
    int t = Cli::parseTable(p.value("table"));
    if (t < 0) reportError("Command line", "Unknown genetic code: " + p.value("table")); else tableCombo->setCurrentIndex(t);
  }
  if (p.isSet("no-auto-rc")) actToggleAutoRc->setChecked(false);
  if (p.isSet("iupac")) actToggleIupac->setChecked(true);
  if (p.isSet("consensus")) {
    const int m = Cli::parseConsensusMode(p.value("consensus"));
    if (m < 0) reportError("Command line", "Unknown --consensus mode (use quality or majority): " + p.value("consensus"));
    else contigWidget->setConsensusMode(static_cast<ConsensusMode>(m));
  }
  if (p.isSet("refine")) { bool ok = false; int v = p.value("refine").toInt(&ok); if (ok) refineSpin->setValue(v); else reportError("Command line", "Invalid --refine value"); }
  if (p.isSet("threads")) { bool ok = false; int v = p.value("threads").toInt(&ok); if (ok) threadsSpin->setValue(v); else reportError("Command line", "Invalid --threads value"); }
  if (p.isSet("no-orf-a")) actToggleOrfA->setChecked(false);
  if (p.isSet("no-orf-b")) actToggleOrfB->setChecked(false);
  if (p.isSet("restriction")) actToggleRestr->setChecked(true);
  {
    PhParams ph = contigWidget->heteroplasmyParams();
    auto readPh = [&](const char *name, double lo, double hi, double &value) {
      if (!p.isSet(name)) return;
      bool ok = false;
      const double v = p.value(name).toDouble(&ok);
      if (!ok || v < lo || v > hi) reportError("Command line", QString("Invalid --%1 value: %2").arg(name, p.value(name)));
      else value = v;
    };
    readPh("ph-main-ratio", 1.0, 100.0, ph.mainRatioPct);
    readPh("ph-secondary-ratio", 0.01, 100.0, ph.secondaryRatio);
    readPh("ph-min-quality", 0.0, 99.0, ph.minMeanQuality);
    contigWidget->setHeteroplasmyParams(ph);
  }
  if (p.isSet("ph-region")) {
    int start = 0, end = 0;
    if (Cli::parseRegion(p.value("ph-region"), start, end)) contigWidget->setHeteroplasmyRegion(start, end);
    else reportError("Command line", "Invalid --ph-region value (expected start-end, e.g. 16024-16569): " + p.value("ph-region"));
  }
  if (p.isSet("heteroplasmy")) actToggleHeteroplasmy->setChecked(true);
  loadingSettings = false;

  // Шаги выполняются по очереди; каждый, запускающий выравнивание, дожидается его окончания.
  QString projectPath = p.value("project");
  QStringList seqFiles;
  for (const QString &f : positional) {
    if (f.endsWith(".ChromaZ", Qt::CaseInsensitive)) { if (projectPath.isEmpty()) projectPath = f; }
    else seqFiles << f;
  }

  if (!projectPath.isEmpty()) {
    cliSteps.push_back([this, projectPath]() { openProjectPath(projectPath); });
  } else if (p.isSet("reference")) {
    const QString refPath = p.value("reference");
    cliSteps.push_back([this, refPath]() {
      QString error;
      const SequenceRecord ref = readReferenceFile(refPath, &error);
      if (ref.data.sequence.isEmpty())
        reportError("Command line", "Could not read the reference file: " + refPath + (error.isEmpty() ? QString() : ". " + error));
      else if (!contigWidget->setReference(ref.data.sequence, false, ref.features, ref.circular))
        reportError("Command line", QString("The reference in %1 is longer than %2 bp (or empty).")
                                        .arg(refPath).arg(ContigWidget::kMaxReferenceLength));
      else addReferencePrimers(contigWidget, ref, refPath, true);   // как --primers: только на сеанс
    });
  }
  if (externalAlgorithm >= 0) {
    // После проекта или референса: без пользовательского референса внешние программы недоступны.
    cliSteps.push_back([this, externalAlgorithm]() {
      const auto algo = static_cast<AlignmentAlgorithm>(externalAlgorithm);
      const ExternalTools::Info &tool = ExternalTools::info(toolFor(algo));
      if (!contigWidget->hasUserReference()) {
        reportError("Command line", QString("%1 aligns reads to a reference: add --reference <file> "
                                            "(or open a project that has a reference).").arg(tool.name));
      } else if (!externalToolFound(algo)) {
#if defined(Q_OS_WIN)
        const QString install = QStringLiteral("Alignment > External Tools > Download");
#elif defined(Q_OS_MACOS)
        const QString install = QStringLiteral("Alignment > External Tools > Download, or %1").arg(tool.brewHint);
#else
        const QString install = ExternalTools::canDownload()   // плагины — только для Linux x86_64
            ? QStringLiteral("Alignment > External Tools > Download, or %1").arg(tool.aptHint) : tool.aptHint;
#endif
        reportError("Command line", QString("%1 was not found (%2). Install it (%3) or give its folder with --%4-dir.")
                                        .arg(tool.name, tool.files, install, tool.id));
      } else if (contigWidget->setAlignmentAlgorithm(externalAlgorithm)) {
        syncAlgorithmUi(externalAlgorithm);
      }
    });
  }
  if (!seqFiles.isEmpty()) cliSteps.push_back([this, seqFiles]() { loadFiles(seqFiles); });

  if (p.isSet("trim-mott")) {
    bool ok = false; const double limit = p.value("trim-mott").toDouble(&ok);
    if (!ok || limit < 0.001 || limit > 0.5) reportError("Command line", "Invalid --trim-mott value (an error limit from 0.001 to 0.5)");
    else cliSteps.push_back([this, limit]() {
      Trimming::Settings st = contigWidget->getTrimSettings();
      st.mode = Trimming::Settings::Mott;
      st.errorLimit = limit;
      contigWidget->trimReadsWith(st);
    });
  }
  if (p.isSet("trim-quality")) {
    bool ok = false; int q = p.value("trim-quality").toInt(&ok);
    if (!ok || q < 1 || q > 60) reportError("Command line", "Invalid --trim-quality value");
    else cliSteps.push_back([this, q]() { contigWidget->trimLowQualityEnds(q); });
  }
  if (p.isSet("trim-vectors")) cliSteps.push_back([this]() { contigWidget->trimVectors(); });

  auto reportOutput = [this](bool ok, const QString &path, const char *what) {
    if (ok) std::printf("ChromaZ: wrote %s: %s\n", what, path.toLocal8Bit().constData());
    else reportError("Export", QString("Could not write ") + what + ": " + path + " (is there a consensus, and is the location writable?)");
  };
  if (p.isSet("export-fasta")) { const QString f = p.value("export-fasta"); cliSteps.push_back([this, f, reportOutput]() { reportOutput(contigWidget->exportConsensusFasta(f), f, "FASTA"); }); }
  if (p.isSet("export-gbk"))   { const QString f = p.value("export-gbk");   cliSteps.push_back([this, f, reportOutput]() { reportOutput(contigWidget->exportConsensusGenBank(f), f, "GenBank"); }); }
  if (p.isSet("export-png"))   { const QString f = p.value("export-png");   cliSteps.push_back([this, f, reportOutput]() { reportOutput(contigWidget->exportViewImage(f), f, "PNG"); }); }
  if (p.isSet("export-pdf")) {
    const QString f = p.value("export-pdf");
    int bases = p.isSet("pdf-bases") ? p.value("pdf-bases").toInt() : 60;
    cliSteps.push_back([this, f, bases, reportOutput]() { reportOutput(contigWidget->exportPdfReport(f, bases), f, "PDF"); });
  }
  if (p.isSet("export-view-pdf")) {
    const QString f = p.value("export-view-pdf");
    int a = 0, b = 0;
    const bool range = p.isSet("view-columns");
    if (range && !Cli::parseRegion(p.value("view-columns"), a, b)) reportError("Command line", "Invalid --view-columns value (start-end, 1-based): " + p.value("view-columns"));
    else cliSteps.push_back([this, f, range, a, b, reportOutput]() {
      QString why;
      const int c0 = range ? a - 1 : 0, c1 = range ? b - 1 : contigWidget->columnCount() - 1;
      const bool ok = contigWidget->exportFragmentPdf(f, c0, c1, -1, &why);
      reportOutput(ok, f, "view PDF");
    });
  }
  if (p.isSet("export-aligned")) { const QString f = p.value("export-aligned"); cliSteps.push_back([this, f, reportOutput]() { reportOutput(contigWidget->exportAlignedFasta(f, false), f, "aligned reads"); }); }
  if (p.isSet("export-reads")) {
    const QString f = p.value("export-reads");
    cliSteps.push_back([this, f, reportOutput]() {
      const bool fq = f.endsWith(".fastq", Qt::CaseInsensitive) || f.endsWith(".fq", Qt::CaseInsensitive);
      QString warning;
      reportOutput(contigWidget->exportReads(f, fq, true, &warning), f, fq ? "reads (FASTQ)" : "reads (FASTA)");
      if (!warning.isEmpty()) std::printf("ChromaZ: %s\n", warning.toLocal8Bit().constData());
    });
  }
  if (p.isSet("export-consensus-fastq")) { const QString f = p.value("export-consensus-fastq"); cliSteps.push_back([this, f, reportOutput]() { reportOutput(contigWidget->exportConsensusFastq(f), f, "consensus FASTQ"); }); }
  if (p.isSet("export-diff")) {
    const QString f = p.value("export-diff");
    cliSteps.push_back([this, f, reportOutput]() {
      if (!contigWidget->hasUserReference())
        reportError("Export", "--export-diff compares the consensus with a reference: add --reference <file> (or open a project with a reference).");
      else reportOutput(contigWidget->exportDifferencesTsv(f), f, "differences");
    });
  }
  if (p.isSet("export-tree")) {
    const QString f = p.value("export-tree");
    cliSteps.push_back([this, f, reportOutput]() {
      // Как вкладка «🌳 Tree» по умолчанию: NJ, Джукс — Кантор, перекрытие ≥ 50, корень — референс.
      const std::vector<ContigWidget::TreeRow> rows = contigWidget->treeRows(true, false);
      std::vector<QString> seqs;
      QStringList names;
      int outgroup = -1;
      for (size_t i = 0; i < rows.size(); ++i) {
        seqs.push_back(rows[i].row);
        if (rows[i].kind == ContigWidget::TreeRow::Reference) outgroup = static_cast<int>(i);
      }
      const PhyloTree::Result res = PhyloTree::build(seqs, PhyloTree::Model::JukesCantor, PhyloTree::Method::NeighborJoining,
                                                     PhyloTree::kDefaultMinOverlap, outgroup);
      if (res.kept.size() < 2) {
        reportError("Export", "--export-tree needs at least 2 sequences that overlap by 50 columns or more.");
        return;
      }
      for (int k : res.kept) names << (rows[static_cast<size_t>(k)].kind == ContigWidget::TreeRow::Reference
                                           ? QStringLiteral("Reference") : rows[static_cast<size_t>(k)].name);
      QSaveFile out(f);
      bool ok = out.open(QIODevice::WriteOnly | QIODevice::Text);
      if (ok) {
        out.write((PhyloTree::newick(res.tree, names) + QLatin1Char('\n')).toUtf8());
        ok = out.commit();
      }
      reportOutput(ok, f, "tree (Newick)");
      QStringList left;
      for (size_t i = 0; i < rows.size(); ++i)
        if (std::find(res.kept.begin(), res.kept.end(), static_cast<int>(i)) == res.kept.end())
          left << (rows[i].kind == ContigWidget::TreeRow::Reference ? QStringLiteral("Reference") : rows[i].name);
      if (!left.isEmpty())
        std::printf("ChromaZ: not in the tree (overlap with the others < 50 columns): %s\n",
                    left.join(QStringLiteral(", ")).toLocal8Bit().constData());
    });
  }
  if (p.isSet("export-ph")) {
    const QString f = p.value("export-ph");
    cliSteps.push_back([this, f, reportOutput]() { reportOutput(contigWidget->exportHeteroplasmyTsv(f), f, "heteroplasmy report"); });
  }
  if (p.isSet("save-project")) {
    const QString f = p.value("save-project");
    cliSteps.push_back([this, f]() {
      QString why;
      if (contigWidget->saveProject(f, 9, &why)) std::printf("ChromaZ: wrote project: %s\n", f.toLocal8Bit().constData());
      else reportError("Save Project", "Could not save " + f + ": " + why);
    });
  }
  if (batchMode) cliSteps.push_back([this]() { qApp->exit(cliFailed ? 1 : 0); });

  QTimer::singleShot(0, this, [this]() { runNextCliStep(); });
}

void MainWindow::findSequenceDialog() {
  bool ok;
  QString q = QInputDialog::getText(this, tr("Find Sequence"), tr("Nucleotide query string:"), QLineEdit::Normal, "", &ok);
  if (ok && !q.isEmpty()) {
    if (searchEdit) searchEdit->setText(q);
    contigWidget->findSequence(q, true);
  }
}

// ---------- алгоритмы и внешние программы ----------

bool MainWindow::externalToolFound(AlignmentAlgorithm algo) const {
  if (algo == AlignmentAlgorithm::Bowtie2)
    return ExternalTools::locate(ExternalTools::Tool::Bowtie2, contigWidget->getBowtie2Dir()).found;
  if (algo == AlignmentAlgorithm::Minimap2)
    return ExternalTools::locate(ExternalTools::Tool::Minimap2, contigWidget->getMinimap2Dir()).found;
  return false;
}

void MainWindow::syncAlgorithmUi(int index) {
  if (algoCombo) { QSignalBlocker blocker(algoCombo); algoCombo->setCurrentIndex(index); }
  if (index >= 0 && index < static_cast<int>(algoActions.size())) {
    QSignalBlocker blocker(algoActions[static_cast<size_t>(index)]);
    algoActions[static_cast<size_t>(index)]->setChecked(true);
  }
  updatePresetUi();
}

void MainWindow::syncPresetUi(const QString &preset) {
  if (presetCombo) {
    QSignalBlocker blocker(presetCombo);
    const int i = presetCombo->findData(preset);
    if (i >= 0) presetCombo->setCurrentIndex(i);
  }
  for (QAction *a : presetActions) {
    QSignalBlocker blocker(a);
    a->setChecked(a->data().toString() == preset);
  }
}

// Список пресетов minimap2 на панели виден только при выбранном minimap2; пресеты, которых нет в
// установленной версии (lr:hq — с 2.27), отключены с подсказкой.
void MainWindow::updatePresetUi() {
  const bool mm2 = contigWidget->getAlignmentAlgorithm() == AlignmentAlgorithm::Minimap2;
  if (presetLabelAction) presetLabelAction->setVisible(mm2);
  if (presetComboAction) presetComboAction->setVisible(mm2);
  if (!mm2 || !presetCombo) return;
  const QString exe = Minimap2::locate(contigWidget->getMinimap2Dir());
  if (exe != minimap2VersionPath) {     // версия — запуск программы: только при смене пути
    minimap2VersionPath = exe;
    minimap2Version = Minimap2::version(exe);
  }
  auto *model = qobject_cast<QStandardItemModel *>(presetCombo->model());
  const std::vector<Minimap2::Preset> &list = Minimap2::presets();
  for (size_t i = 0; i < list.size(); ++i) {
    const bool ok = exe.isEmpty() || Minimap2::versionAtLeast(minimap2Version, 2, list[i].minMinor);
    const QString tip = ok ? tr("minimap2 -x %1").arg(list[i].id)
                           : tr("Needs minimap2 2.%1 or later (installed: %2)").arg(list[i].minMinor).arg(minimap2Version);
    if (QStandardItem *item = model ? model->item(static_cast<int>(i)) : nullptr) {
      item->setEnabled(ok);
      item->setToolTip(tip);
    }
    if (i < presetActions.size()) {
      presetActions[i]->setEnabled(ok);
      presetActions[i]->setToolTip(tip);
    }
  }
}

// Выбор алгоритма в списке или меню. Внешняя программа, которой ещё нет, — окно «External Tools»
// с её строкой; закрыли без установки — выбор возвращается к прежнему алгоритму.
void MainWindow::selectAlgorithm(int index) {
  if (index < 0 || index >= static_cast<int>(std::size(kAlgorithmNames))) return;
  const AlignmentAlgorithm algo = kAlgorithmNames[index].algo;
  const int previous = static_cast<int>(contigWidget->getAlignmentAlgorithm());
  if (isExternalAlgorithm(algo) && contigWidget->hasUserReference() && !externalToolFound(algo) && !batchMode) {
    showExternalTools(ExternalTools::info(toolFor(algo)).id);
    if (!externalToolFound(algo)) { syncAlgorithmUi(previous); return; }
  }
  if (contigWidget->setAlignmentAlgorithm(index)) syncAlgorithmUi(index);   // при отказе виджет сам вернёт выбор
  writeSettings();
}

// Пункты Bowtie 2 и minimap2 видны всегда; без пользовательского референса они отключены с подсказкой.
void MainWindow::updateAlgorithmAvailability() {
  const bool hasRef = contigWidget->hasUserReference();
  auto *model = algoCombo ? qobject_cast<QStandardItemModel *>(algoCombo->model()) : nullptr;
  for (int i = 0; i < static_cast<int>(std::size(kAlgorithmNames)); ++i) {
    const AlignmentAlgorithm algo = kAlgorithmNames[i].algo;
    if (!isExternalAlgorithm(algo)) continue;
    const QString name = ExternalTools::info(toolFor(algo)).name;
    const QString tip = hasRef ? tr("Align the reads to the reference with %1 (external program)").arg(name)
                               : tr("Load a reference sequence to enable %1").arg(name);
    if (QStandardItem *item = model ? model->item(i) : nullptr) {
      item->setEnabled(hasRef);
      item->setToolTip(tip);
    }
    if (i < static_cast<int>(algoActions.size())) {
      algoActions[static_cast<size_t>(i)]->setEnabled(hasRef);
      algoActions[static_cast<size_t>(i)]->setToolTip(tip);
    }
  }
  if (actRemoveRef) {
    actRemoveRef->setEnabled(hasRef);
    actRemoveRef->setToolTip(hasRef ? tr("Forget the loaded reference: build the contig from the reads again and re-align")
                                    : tr("No reference is loaded: the contig is built from the reads"));
  }
}

void MainWindow::showExternalTools(const QString &focusId) {
  const QString bt2 = ExternalTools::info(ExternalTools::Tool::Bowtie2).id;
  const QString mm2 = ExternalTools::info(ExternalTools::Tool::Minimap2).id;
  const QString p3 = ExternalTools::info(ExternalTools::Tool::Primer3).id;
  QMap<QString, QString> dirs;
  dirs.insert(bt2, contigWidget->getBowtie2Dir());
  dirs.insert(mm2, contigWidget->getMinimap2Dir());
  dirs.insert(p3, primer3Dir);
  ExternalToolsDialog dlg(dirs, focusId, this);
  dlg.exec();
  contigWidget->setBowtie2Dir(dlg.directories().value(bt2));
  contigWidget->setMinimap2Dir(dlg.directories().value(mm2));
  primer3Dir = dlg.directories().value(p3);
  writeSettings();
  updateAlgorithmAvailability();
  updatePresetUi();
}

// Файл FASTA/FASTQ с множеством записей (нанопоровые и другие наборы ридов): загрузить все,
// случайные или самые длинные N. Первый проход читает только длины записей — весь файл в память
// не загружается. false — файл не загружать.
bool MainWindow::chooseRecords(const QString &file, bool fastq, std::vector<bool> &keep) {
  keep.clear();
  if (maxReadsPerFile <= 0) return true;
  const std::vector<int> lengths = fastq ? SequenceFileParser::recordLengthsFastq(file)
                                         : SequenceFileParser::recordLengthsFastaOrGb(file);
  const int total = static_cast<int>(lengths.size());
  if (total <= maxReadsPerFile) return true;
  const QString name = QFileInfo(file).fileName();
  if (batchMode) {                      // --max-reads: случайная выборка
    keep = ReadSelection::random(total, maxReadsPerFile);
    std::printf("ChromaZ: %s: loading a random sample of %d of %d reads (--max-reads)\n",
                name.toLocal8Bit().constData(), maxReadsPerFile, total);
    return true;
  }
  qint64 bases = 0;
  for (int l : lengths) bases += l;
  const double mb = ReadSelection::estimatedBytes(lengths) / (1024.0 * 1024.0);
  const QString memory = mb >= 1024 ? tr("%1 GB").arg(mb / 1024.0, 0, 'f', 1) : tr("%1 MB").arg(mb, 0, 'f', 0);

  QDialog dlg(this);
  dlg.setWindowTitle(tr("Large Read Set"));
  auto *layout = new QVBoxLayout(&dlg);
  auto *text = new QLabel(tr("<b>%1</b> contains %2 reads (%3 bases). Loading all of them needs about %4 of "
                                  "memory and makes the alignment slow.")
                              .arg(name.toHtmlEscaped(), QLocale().toString(total), QLocale().toString(bases), memory), &dlg);
  text->setWordWrap(true);
  layout->addWidget(text);
  auto *row = new QHBoxLayout;
  row->addWidget(new QLabel(tr("Reads to load:"), &dlg));
  auto *spin = new QSpinBox(&dlg);
  spin->setRange(1, total);
  spin->setValue(std::min(ReadSelection::kDefaultSample, total));
  row->addWidget(spin);
  row->addStretch(1);
  layout->addLayout(row);
  auto *buttons = new QDialogButtonBox(&dlg);
  QPushButton *all = buttons->addButton(tr("Load All"), QDialogButtonBox::AcceptRole);
  QPushButton *random = buttons->addButton(QString(), QDialogButtonBox::AcceptRole);
  QPushButton *longest = buttons->addButton(QString(), QDialogButtonBox::AcceptRole);
  buttons->addButton(QDialogButtonBox::Cancel);
  random->setToolTip(tr("A random sample (always the same for the same file), in the original order"));
  longest->setToolTip(tr("The longest reads, in the original order"));
  auto relabel = [=]() {
    random->setText(tr("Random %1").arg(spin->value()));
    longest->setText(tr("Longest %1").arg(spin->value()));
  };
  relabel();
  connect(spin, &QSpinBox::valueChanged, &dlg, relabel);
  QAbstractButton *clicked = nullptr;
  connect(buttons, &QDialogButtonBox::clicked, &dlg, [&clicked](QAbstractButton *b) { clicked = b; });
  connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
  connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
  random->setDefault(true);
  layout->addWidget(buttons);
  if (dlg.exec() != QDialog::Accepted || !clicked) return false;
  if (clicked == all) return true;
  keep = clicked == longest ? ReadSelection::longest(lengths, spin->value()) : ReadSelection::random(total, spin->value());
  return true;
}

void MainWindow::showHeteroplasmySettings() {
  PhSettingsDialog dlg(contigWidget->isHeteroplasmyEnabled(), contigWidget->heteroplasmyParams(),
                       contigWidget->heteroplasmyRegionStart(), contigWidget->heteroplasmyRegionEnd(), this);
  if (dlg.exec() != QDialog::Accepted) return;
  contigWidget->setHeteroplasmyParams(dlg.params());
  contigWidget->setHeteroplasmyRegion(dlg.regionStart(), dlg.regionEnd());
  actToggleHeteroplasmy->setChecked(dlg.isDetectionEnabled());   // включает поиск и сохраняет настройки
  writeSettings();
}

void MainWindow::showHeteroplasmyReport() {
  if (!phReportDialog) {
    phReportDialog = new PhReportDialog(contigWidget, this);   // немодальное: можно смотреть выравнивание
    phReportDialog->setAttribute(Qt::WA_DeleteOnClose);
  }
  phReportDialog->show();
  phReportDialog->raise();
  phReportDialog->activateWindow();
}

// Переход по гетероплазмии доступен, когда поиск включён и что-то найдено; иначе кнопки
// не прячутся, а отключаются с подсказкой.
void MainWindow::updateHeteroplasmyActions() {
  if (!actNextPh || !actPrevPh) return;
  const bool on = contigWidget->isHeteroplasmyEnabled();
  const bool found = !contigWidget->phColumnList().empty();
  const QString why = !on ? tr("Turn on 🔵 Heteroplasmy to find double peaks")
                    : (!found ? tr("No double peaks found with the current settings") : QString());
  actNextPh->setEnabled(on && found);
  actPrevPh->setEnabled(on && found);
  actNextPh->setToolTip(why.isEmpty() ? tr("Jump to the next double peak (point heteroplasmy)") : why);
  actPrevPh->setToolTip(why.isEmpty() ? tr("Jump to the previous double peak (point heteroplasmy)") : why);
}

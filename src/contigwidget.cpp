#include <QCursor>
#include <QTimer>
#include "contigwidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QWheelEvent>
#include <QFileInfo>
#include <QFontMetrics>
#include <QGuiApplication>
#include <QClipboard>
#include <QMenu>
#include <QFile>
#include <QTextStream>
#include <QMimeData>
#include <QScrollArea>
#include <QScrollBar>
#include <QPdfWriter>
#include <QPageSize>
#include <QPageLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QByteArray>
#include <QSaveFile>
#include "projectio.h"
#include <QLocale>
#include <QCoreApplication>
#include <QRegularExpression>
#include <QKeySequence>
#include <QJsonParseError>
#include <utility>
#include <iterator>
#include <QDesktopServices>
#include <QUrl>
#include <QUrlQuery>
#include <QMessageBox>
#include <QInputDialog>
#include <QPrintDialog>
#include <QPrinter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTabWidget>
#include <QDialog>
#include <QDateTime>
#include <QFileDialog>
#include <QPlainTextEdit>
#include <QRadioButton>
#include <QCheckBox>
#include <QSpinBox>
#include <QLineEdit>
#include <QPushButton>
#include <QGroupBox>
#include <QImage>
#include <QListView>
#include <QSignalBlocker>
#include <functional>
#include <QComboBox>
#include "labcalc.h"
#include <QHeaderView>
#include <QTableView>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QSettings>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QSet>
#include <QDir>
#include <QStandardPaths>
#include <unordered_map>
#include "alignjob.h"
#include "alignworker.h"
#include "bowtie2.h"
#include "minimap2.h"
#include "consensus.h"
#include <QToolTip>
#include "apppaths.h"
#include "uifont.h"
#include "tmcalc.h"
#include "virtualgel.h"
#include "geneticcode.h"
#include "proteinprops.h"
#include "trimming.h"
#include "primers.h"
#include "orfs.h"
#include <map>
#include <cmath>
#include <limits>
#include <algorithm>
#include <cctype>

namespace {
struct CursorGuard {
  CursorGuard() { QGuiApplication::setOverrideCursor(Qt::WaitCursor); }
  ~CursorGuard() { QGuiApplication::restoreOverrideCursor(); }
};

// Причины, по которым TmCalc (модуль без Qt) не считает Tm: здесь — только чтобы lupdate взял их в
// перевод; переводятся в окне свойств последовательности (tr(r.reason.c_str())).
[[maybe_unused]] const char *const kTmReasons[] = {
    QT_TRANSLATE_NOOP("ContigWidget", "sequence is too short"),
    QT_TRANSLATE_NOOP("ContigWidget", "only unambiguous A/C/G/T bases are supported"),
    QT_TRANSLATE_NOOP("ContigWidget", "primer concentration is not set"),
    QT_TRANSLATE_NOOP("ContigWidget", "salt concentration is not set"),
    QT_TRANSLATE_NOOP("ContigWidget", "unsupported dinucleotide"),
    QT_TRANSLATE_NOOP("ContigWidget", "thermodynamic model is not applicable"),
};

// Гетероплазмия — циан: отличается от жёлтого (совпадение), персикового (SNP) и синего
// (выделение, линия наведения).
const QColor kPhMain(0, 188, 212);
const QColor kPhHeaderFill(128, 222, 234, 200);
const QColor kPhTrackFill(0, 188, 212, 70);
const QColor kPhActive(0, 188, 212, 45);

  // Цвета аннотаций по типу (шаг 6.5).
  QColor featureColor(const QString &type) {
    if (type == QLatin1String("CDS")) return QColor(0x5C, 0x6B, 0xC0);
    if (type == QLatin1String("gene")) return QColor(0x39, 0x49, 0xAB);
    if (type == QLatin1String("promoter")) return QColor(0x43, 0xA0, 0x47);
    if (type == QLatin1String("terminator")) return QColor(0xE5, 0x39, 0x35);
    if (type == QLatin1String("rep_origin")) return QColor(0xFB, 0x8C, 0x00);
    if (type == QLatin1String("primer_bind")) return QColor(0x00, 0x89, 0x7B);
    return QColor(0x75, 0x75, 0x75);
  }

  // Строки длиннее 79 символов переносятся: продолжение — с колонки 22.
  void writeGenBankLines(QTextStream &out, const QString &first, const QString &text, QChar breakAfter) {
    constexpr int kWidth = 79 - 21;
    QString rest = text;
    QString prefix = first;
    while (rest.size() > kWidth) {
      int cut = rest.lastIndexOf(breakAfter, kWidth - 1);
      cut = cut > 0 ? cut + 1 : kWidth;
      out << prefix << rest.left(cut).trimmed() << "\n";
      rest = rest.mid(cut);
      prefix = QString(21, QLatin1Char(' '));
    }
    out << prefix << rest << "\n";
  }

  void writeGenBankFeature(QTextStream &out, const SeqFeature &f) {
    writeGenBankLines(out, QString("     %1").arg(f.type.left(15), -16), SeqFeatures::formatLocation(f), QLatin1Char(','));
    bool hasLabel = false;
    for (const auto &q : f.qualifiers) {
      if (q.first == QLatin1String("label")) hasLabel = true;
      static const QStringList numeric{"codon_start", "transl_table"};
      QString v = q.second;
      const QString item = numeric.contains(q.first) ? QString("/%1=%2").arg(q.first, v)
                                                      : QString("/%1=\"%2\"").arg(q.first, v.replace(QLatin1String("\""), QLatin1String("\"\"")));
      writeGenBankLines(out, QString(21, QLatin1Char(' ')), item, QLatin1Char(' '));
    }
    if (!hasLabel && f.name != f.type) writeGenBankLines(out, QString(21, QLatin1Char(' ')), QString("/label=\"%1\"").arg(f.name), QLatin1Char(' '));
  }

  QString formatSequenceWithCoordinates(const QString &seq, int lineLength = 60, int blockSize = 10) {
    QString out;
    int n = seq.length();
    int maxCoordDigits = QString::number(n).length();
    int labelWidth = std::max(6, maxCoordDigits + 2);
    
    for (int i = 0; i < n; i += lineLength) {
      int coord = i + 1;
      out += QString("%1 ").arg(coord, labelWidth, 10, QChar(' '));
      for (int j = 0; j < lineLength && i + j < n; j += blockSize) {
        out += seq.mid(i + j, blockSize) + " ";
      }
      out.chop(1);
      out += "\n";
    }
    return out;
  }
  
  class SequenceGraphWidget : public QWidget {
  public:
    QVector<double> values;
    QString sequence;
    QColor lineColor;
    double minV = 0.0, maxV = 1.0;
    double baselineVal = 0.0;
    bool showBaseline = true;
    QString topLabel;
    QString bottomLabel;
    double baseStepX = 18.0;
    
    SequenceGraphWidget(QColor color, QWidget *parent = nullptr)
      : QWidget(parent), lineColor(color) {
      setMinimumHeight(180);
    }
    
    void updateDimensions(int availableWidth) {
      if (values.isEmpty()) {
        resize(availableWidth, 180);
        return;
      }
      double neededWidth = 60 + values.size() * baseStepX + 40;
      int finalWidth = std::max((int)neededWidth, availableWidth);
      setMinimumWidth(finalWidth);
      resize(finalWidth, 180);
    }
    
    void paintEvent(QPaintEvent *) override {
      QPainter p(this);
      p.setRenderHint(QPainter::Antialiasing);
      p.fillRect(rect(), Qt::white);
      
      if (values.isEmpty()) return;
      
      int leftM = 50;
      int rightM = 30;
      int topM = 20;
      int bottomM = 40;
      int plotH = height() - topM - bottomM;
      int plotW = width() - leftM - rightM;
      
      if (plotH <= 10 || plotW <= 10) return;
      
      double range = maxV - minV;
      if (range <= 0.0) range = 1.0;
      
      auto toY = [&](double v) -> double {
        double norm = (v - minV) / range;
        return topM + plotH - norm * plotH;
      };
      
      double step = double(plotW) / std::max(1, (int)values.size());
      
      p.setPen(QColor(230, 230, 230));
      p.drawRect(leftM, topM, plotW, plotH);
      
      if (showBaseline && baselineVal >= minV && baselineVal <= maxV) {
        double baseLineY = toY(baselineVal);
        p.setPen(QPen(QColor(180, 180, 180), 1, Qt::DashLine));
        p.drawLine(leftM, baseLineY, leftM + plotW, baseLineY);
      }
      
      QFont fontSmall("SansSerif", 7);
      p.setFont(fontSmall);
      p.setPen(Qt::darkGray);
      p.drawText(5, toY(maxV) + 4, QString::number(maxV, 'f', 1));
      p.drawText(5, toY(minV) + 4, QString::number(minV, 'f', 1));
      if (showBaseline) {
        p.drawText(5, toY(baselineVal) + 4, QString::number(baselineVal, 'f', 1));
      }
      if (!topLabel.isEmpty()) {
        p.setPen(QColor(100, 100, 100));
        p.drawText(leftM + 5, topM - 5, topLabel);
      }
      if (!bottomLabel.isEmpty()) {
        p.setPen(QColor(100, 100, 100));
        p.drawText(leftM + 5, topM + plotH - 5, bottomLabel);
      }
      
      QFont seqFont = monoFont(8, QFont::Bold);
      QFont tickFont("SansSerif", 6);
      double seqY = topM + plotH + 18;
      double tickY = topM + plotH + 32;
      
      for (int i = 0; i < values.size(); ++i) {
        double x = leftM + (i + 0.5) * step;
        
        p.setPen(QColor(210, 210, 210));
        p.drawLine(x, topM + plotH, x, topM + plotH + 4);
        
        if (!sequence.isEmpty() && i < sequence.length()) {
          p.setFont(seqFont);
          QChar ch = sequence[i].toUpper();
          if (ch == 'R' || ch == 'K' || ch == 'D' || ch == 'E' || ch == 'H') {
            p.setPen(QColor(33, 150, 243));
          } else if (ch == 'I' || ch == 'V' || ch == 'L' || ch == 'F' || ch == 'W' || ch == 'M' || ch == 'A') {
            p.setPen(QColor(230, 81, 0));
          } else {
            p.setPen(Qt::darkGray);
          }
          QRect charRect(x - step / 2, seqY - 12, step, 16);
          p.drawText(charRect, Qt::AlignCenter, QString(ch));
        }
        
        int pos = i + 1;
        bool drawNum = (pos == 1) || (step >= 12 && pos % 5 == 0) || (pos % 10 == 0);
        if (drawNum) {
          p.setFont(tickFont);
          p.setPen(Qt::gray);
          QRect numRect(x - 20, tickY - 10, 40, 12);
          p.drawText(numRect, Qt::AlignCenter, QString::number(pos));
        }
      }
      
      QPainterPath path;
      for (int i = 0; i < values.size(); ++i) {
        double x = leftM + (i + 0.5) * step;
        double y = toY(values[i]);
        if (i == 0) path.moveTo(x, y);
        else path.lineTo(x, y);
      }
      
      p.setPen(QPen(lineColor, 2));
      p.drawPath(path);
      
      if (step >= 8.0) {
        p.setBrush(lineColor);
        for (int i = 0; i < values.size(); ++i) {
          double x = leftM + (i + 0.5) * step;
          double y = toY(values[i]);
          p.drawEllipse(QPointF(x, y), 2.5, 2.5);
        }
      }
    }
  };
} // namespace

namespace {

// Индекс строки выравнивания для отрисовки видимой части без прохода по всей строке:
// пролёт (первая и последняя буква) и счётчики оснований по блокам колонок.
struct RowIndex {
  static constexpr int kBlock = 1024;
  QString str;                    // строка, по которой построен индекс (неявно разделяемая копия)
  int firstLetter = -1, lastLetter = -1;     // не '-' и не ' '
  int firstNonDash = -1, lastNonDash = -1;   // не '-'
  std::vector<int> letterBlocks;  // букв левее колонки b·kBlock; последний элемент — всего
  std::vector<int> nonDashBlocks; // символов не '-' левее колонки b·kBlock; последний — всего

  bool isFor(const QString &s) const { return !letterBlocks.empty() && str == s; }

  void build(const QString &s) {
    str = s;
    firstLetter = lastLetter = firstNonDash = lastNonDash = -1;
    const int n = s.size();
    const int nb = (n + kBlock - 1) / kBlock;
    letterBlocks.assign(static_cast<size_t>(nb) + 1, 0);
    nonDashBlocks.assign(static_cast<size_t>(nb) + 1, 0);
    const QChar *d = s.constData();
    int letters = 0, nonDash = 0;
    for (int b = 0; b < nb; ++b) {
      letterBlocks[b] = letters;
      nonDashBlocks[b] = nonDash;
      const int end = std::min(n, (b + 1) * kBlock);
      for (int i = b * kBlock; i < end; ++i) {
        if (d[i] == QLatin1Char('-')) continue;
        ++nonDash;
        if (firstNonDash < 0) firstNonDash = i;
        lastNonDash = i;
        if (d[i] == QLatin1Char(' ')) continue;
        ++letters;
        if (firstLetter < 0) firstLetter = i;
        lastLetter = i;
      }
    }
    letterBlocks[nb] = letters;
    nonDashBlocks[nb] = nonDash;
  }

  int totalNonDash() const { return nonDashBlocks.back(); }

  int lettersBefore(int col) const {
    if (col <= 0) return 0;
    if (col >= str.size()) return letterBlocks.back();
    const int b = col / kBlock;
    int cnt = letterBlocks[b];
    const QChar *d = str.constData();
    for (int i = b * kBlock; i < col; ++i) if (d[i] != QLatin1Char('-') && d[i] != QLatin1Char(' ')) ++cnt;
    return cnt;
  }

  int nonDashBefore(int col) const {
    if (col <= 0) return 0;
    if (col >= str.size()) return nonDashBlocks.back();
    const int b = col / kBlock;
    int cnt = nonDashBlocks[b];
    const QChar *d = str.constData();
    for (int i = b * kBlock; i < col; ++i) if (d[i] != QLatin1Char('-')) ++cnt;
    return cnt;
  }

  // Колонка k-го (с нуля) символа не '-'; -1, если такого нет.
  int colOfNonDash(int k) const {
    if (k < 0 || k >= totalNonDash()) return -1;
    const auto it = std::upper_bound(nonDashBlocks.begin(), nonDashBlocks.end(), k);
    const int b = static_cast<int>(it - nonDashBlocks.begin()) - 1;
    int cnt = nonDashBlocks[b];
    const QChar *d = str.constData();
    for (int i = b * kBlock; i < str.size(); ++i) {
      if (d[i] == QLatin1Char('-')) continue;
      if (cnt == k) return i;
      ++cnt;
    }
    return -1;
  }
};

} // namespace

// Кэши отрисовки. Каждый хранит копию исходной строки и пересчитывается, только если строка
// (или таблица кода, набор ферментов) изменилась.
struct ContigWidget::PaintCache {
  RowIndex ref, cons;
  std::unordered_map<quint64, RowIndex> rows;   // ключ: uid трека · 2 (+1 — строка без выравнивания в ориентации показа)
  QString orfSrc[2];
  int orfTable[2] = {-1, -1};
  QString orfLines[2][6];
  QString cutsSrc;
  quint64 cutsEnzymeRevision = 0;
  std::map<int, QStringList> cutsByCol;

  const RowIndex &row(quint64 key, const QString &s, size_t trackCount) {
    if (rows.size() > 4 * trackCount + 16) rows.clear();   // записи удалённых треков
    RowIndex &ri = rows[key];
    if (!ri.isFor(s)) ri.build(s);
    return ri;
  }
  const RowIndex &refIndex(const QString &s) { if (!ref.isFor(s)) ref.build(s); return ref; }
  const RowIndex &consIndex(const QString &s) { if (!cons.isFor(s)) cons.build(s); return cons; }
};

const QString &ContigWidget::cachedOrfLine(int which, int frame) {
  PaintCache &pc = *paintCache;
  const QString &src = which == 0 ? referenceSeq : consensusSeq;
  if (pc.orfTable[which] != translationTable || pc.orfSrc[which] != src) {
    pc.orfSrc[which] = src;
    pc.orfTable[which] = translationTable;
    for (int f = 0; f < 6; ++f) pc.orfLines[which][f] = GeneticCode::alignedFrameLine(src, f, translationTable);
  }
  return pc.orfLines[which][frame];
}

// Сайты разрезания включённых ферментов в консенсусе: колонка → имена ферментов.
const std::map<int, QStringList> &ContigWidget::cachedCutsByColumn() {
  PaintCache &pc = *paintCache;
  if (pc.cutsEnzymeRevision == enzymeRevision && pc.cutsSrc == consensusSeq) return pc.cutsByCol;
  pc.cutsSrc = consensusSeq;
  pc.cutsEnzymeRevision = enzymeRevision;
  pc.cutsByCol.clear();
  QString ungapped; std::vector<int> colMap;
  for (int i = 0; i < consensusSeq.length(); ++i) {
    if (consensusSeq[i] != '-') {
      ungapped += consensusSeq[i].toUpper();
      colMap.push_back(i);
    }
  }
  for (const auto& enz : restrictionEnzymes) {
    if (!enz.enabled) continue;
    for (int pos : Restriction::siteStarts(enz, ungapped)) {
      int cutPoint = pos + enz.cutIdx;
      if (cutPoint >= 0 && cutPoint < (int)colMap.size()) {
        QStringList &names = pc.cutsByCol[colMap[cutPoint]];
        if (!names.contains(enz.name)) names.append(enz.name);
      }
    }
  }
  return pc.cutsByCol;
}

ContigWidget::ContigWidget(QWidget *parent) : QWidget(parent), paintCache(std::make_unique<PaintCache>()) {
  QPalette p = palette();
  p.setColor(QPalette::Base, Qt::white);
  p.setColor(QPalette::Window, Qt::white);
  p.setColor(QPalette::Text, Qt::black);
  p.setColor(QPalette::WindowText, Qt::black);
  setPalette(p);
  
  setBackgroundRole(QPalette::Base);
  setAutoFillBackground(true);
  setFocusPolicy(Qt::StrongFocus);
  setMouseTracking(true);
  setAcceptDrops(true);
  
  tts = new QTextToSpeech(this);
  tts->setLocale(QLocale(QLocale::English, QLocale::UnitedStates));
  tts->setRate(speechRate);
  
  loadRestrictionEnzymes();
  rebuildHeaderLayout();
  updateLayoutGeometry();
}

ContigWidget::~ContigWidget() { blockSignals(true); abortAlignment(); }

QList<QVoice> ContigWidget::getAvailableVoices() const {
  if (tts) return tts->availableVoices();
  return {};
}

QVoice ContigWidget::getCurrentVoice() const {
  if (tts) return tts->voice();
  return QVoice();
}

void ContigWidget::setVoice(const QVoice &voice) {
  if (tts) {
    tts->setVoice(voice);
    emit voiceChanged(voice);
  }
}

void ContigWidget::loadRestrictionEnzymes() {
  restrictionEnzymes.clear();
  ++enzymeRevision;
  QString localPath = QCoreApplication::applicationDirPath() + "/bionetc.txt";
  QFile file(localPath);
  if (!file.exists()) file.setFileName(":/bionetc.txt");
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
  
  QTextStream in(&file);
  std::unique_ptr<QSettings> settingsHolder = AppPaths::settings();   // portable-режим — INI в Data/
  QSettings &settings = *settingsHolder;
  QStringList disabledList = settings.value("disabledEnzymes").toStringList();

  while (!in.atEnd()) {
    RestEnzyme enz;
    if (!Restriction::parseRebaseLine(in.readLine(), enz)) continue;
    enz.enabled = !disabledList.contains(enz.name);
    restrictionEnzymes.push_back(enz);
  }
}

void ContigWidget::showEnzymeSelectionDialog() {
  if (restrictionEnzymes.empty()) {
    QMessageBox::information(this, tr("Restriction Enzymes"), tr("No restriction enzymes loaded in database."));
    return;
  }

  QDialog dialog(this);
  dialog.setWindowTitle(tr("Select Restriction Enzymes to Display"));
  dialog.resize(640, 660);
  QVBoxLayout *layout = new QVBoxLayout(&dialog);

  QHBoxLayout *searchLayout = new QHBoxLayout();
  searchLayout->addWidget(new QLabel(tr("🔍 Filter:")));
  QLineEdit *filterEdit = new QLineEdit(&dialog);
  filterEdit->setPlaceholderText(tr("Type enzyme name or alias (e.g. EcoRI, PsiI, BamHI)..."));
  filterEdit->setClearButtonEnabled(true);
  searchLayout->addWidget(filterEdit);
  // Подборки (шаг 6.11): число разрезов — в консенсусе или в пользовательском референсе.
  searchLayout->addWidget(new QLabel(tr(" Count sites in:")));
  QComboBox *countIn = new QComboBox(&dialog);
  countIn->setObjectName("EnzymeCountIn");
  countIn->addItem(tr("Consensus"), 1);
  if (hasUserReference()) countIn->addItem(tr("Reference"), 0);
  searchLayout->addWidget(countIn);
  layout->addLayout(searchLayout);

  QStandardItemModel model(0, 3, &dialog);
  model.setHorizontalHeaderLabels({tr("Enzyme"), tr("Site"), tr("Sites")});
  for (size_t i = 0; i < restrictionEnzymes.size(); ++i) {
    const auto &enz = restrictionEnzymes[i];
    QStandardItem *item = new QStandardItem(enz.name);
    item->setCheckable(true);
    item->setEditable(false);
    item->setCheckState(enz.enabled ? Qt::Checked : Qt::Unchecked);
    item->setData(static_cast<int>(i), Qt::UserRole);
    QStandardItem *site = new QStandardItem(enz.motif);
    site->setEditable(false);
    QStandardItem *sites = new QStandardItem();
    sites->setEditable(false);
    model.appendRow({item, site, sites});
  }
  // Число разрезов по имени фермента (изошизомеры одного имени — объединённые позиции, шаг 6.2).
  std::vector<int> cutCount(restrictionEnzymes.size(), 0);
  auto updateCounts = [&]() {
    const QString seq = countIn->currentData().toInt() == 0 ? refCoords().ungapped.toUpper() : consCoords().ungapped.toUpper();
    std::map<QString, int> byName;
    for (const auto &ec : Restriction::cutsByName(restrictionEnzymes, seq)) byName[ec.name] = static_cast<int>(ec.cuts.size());
    for (int r = 0; r < model.rowCount(); ++r) {
      const int idx = model.item(r, 0)->data(Qt::UserRole).toInt();
      const auto it = byName.find(restrictionEnzymes[static_cast<size_t>(idx)].name);
      cutCount[static_cast<size_t>(idx)] = it == byName.end() ? 0 : it->second;
      model.item(r, 2)->setData(cutCount[static_cast<size_t>(idx)], Qt::DisplayRole);
    }
  };
  updateCounts();
  connect(countIn, &QComboBox::currentIndexChanged, &dialog, [&](int) { updateCounts(); });

  QSortFilterProxyModel proxy(&dialog);
  proxy.setSourceModel(&model);
  proxy.setFilterCaseSensitivity(Qt::CaseInsensitive);
  proxy.setFilterKeyColumn(-1);   // по имени и по сайту
  connect(filterEdit, &QLineEdit::textChanged, &proxy, [&](const QString &txt) {
    proxy.setFilterRegularExpression(QRegularExpression(QRegularExpression::escape(txt), QRegularExpression::CaseInsensitiveOption));
  });

  QTableView view(&dialog);
  view.setObjectName("EnzymeTable");
  view.setModel(&proxy);
  view.setFont(monoFont(9));
  view.setSortingEnabled(true);
  view.sortByColumn(0, Qt::AscendingOrder);
  view.setSelectionBehavior(QAbstractItemView::SelectRows);
  view.verticalHeader()->setVisible(false);
  view.horizontalHeader()->setStretchLastSection(true);
  view.resizeColumnsToContents();
  layout->addWidget(&view);

  QLabel *lblCount = new QLabel(&dialog);
  auto updateCounter = [&]() {
    int active = 0;
    for (int r = 0; r < model.rowCount(); ++r) {
      if (model.item(r)->checkState() == Qt::Checked) active++;
    }
    lblCount->setText(tr("Selected: <b>%1</b> / %2 enzymes").arg(active).arg(model.rowCount()));
  };
  updateCounter();
  connect(&model, &QStandardItemModel::itemChanged, updateCounter);
  layout->addWidget(lblCount);

  auto checkWhere = [&](const std::function<bool(int)> &keep) {
    for (int r = 0; r < model.rowCount(); ++r)
      model.item(r)->setCheckState(keep(model.item(r)->data(Qt::UserRole).toInt()) ? Qt::Checked : Qt::Unchecked);
  };
  QHBoxLayout *actionBtns = new QHBoxLayout();
  QPushButton *btnSelectAll = new QPushButton(tr("Check All"));
  QPushButton *btnDeselectAll = new QPushButton(tr("Uncheck All"));
  QPushButton *btnInvert = new QPushButton(tr("Invert"));
  connect(btnSelectAll, &QPushButton::clicked, [&]() { checkWhere([](int) { return true; }); });
  connect(btnDeselectAll, &QPushButton::clicked, [&]() { checkWhere([](int) { return false; }); });
  connect(btnInvert, &QPushButton::clicked, [&]() {
    for (int r = 0; r < model.rowCount(); ++r) {
      auto *item = model.item(r);
      item->setCheckState(item->checkState() == Qt::Checked ? Qt::Unchecked : Qt::Checked);
    }
  });
  actionBtns->addWidget(btnSelectAll);
  actionBtns->addWidget(btnDeselectAll);
  actionBtns->addWidget(btnInvert);
  layout->addLayout(actionBtns);

  // Подборки по числу разрезов; «Site ≥ 6 bp» сужает уже отмеченные (с «Unique cutters» — unique 6+ cutters).
  QHBoxLayout *cutterBtns = new QHBoxLayout();
  QPushButton *btnUnique = new QPushButton(tr("Unique cutters"));
  QPushButton *btnTwo = new QPushButton(tr("Two cutters"));
  QPushButton *btnNone = new QPushButton(tr("Non-cutters"));
  QPushButton *btnSix = new QPushButton(tr("Site ≥ 6 bp"));
  btnSix->setToolTip(tr("Keep only the checked enzymes whose site has at least 6 defined bases (after «Unique cutters»: unique 6+ cutters)"));
  connect(btnUnique, &QPushButton::clicked, [&]() { checkWhere([&](int i) { return cutCount[static_cast<size_t>(i)] == 1; }); });
  connect(btnTwo, &QPushButton::clicked, [&]() { checkWhere([&](int i) { return cutCount[static_cast<size_t>(i)] == 2; }); });
  connect(btnNone, &QPushButton::clicked, [&]() { checkWhere([&](int i) { return cutCount[static_cast<size_t>(i)] == 0; }); });
  connect(btnSix, &QPushButton::clicked, [&]() {
    for (int r = 0; r < model.rowCount(); ++r) {
      auto *item = model.item(r);
      const int i = item->data(Qt::UserRole).toInt();
      if (item->checkState() == Qt::Checked && Restriction::specificSiteLength(restrictionEnzymes[static_cast<size_t>(i)].motif) < 6)
        item->setCheckState(Qt::Unchecked);
    }
  });
  for (QPushButton *b : {btnUnique, btnTwo, btnNone, btnSix}) cutterBtns->addWidget(b);
  layout->addLayout(cutterBtns);

  // Именованные наборы (имя → ферменты) — в настройках, общие для всех проектов.
  std::unique_ptr<QSettings> setsHolder = AppPaths::settings();
  QVariantMap sets = setsHolder->value("enzymeSets").toMap();
  QHBoxLayout *setRow = new QHBoxLayout();
  setRow->addWidget(new QLabel(tr("Set:")));
  QComboBox *setCombo = new QComboBox(&dialog);
  setCombo->setObjectName("EnzymeSetCombo");
  auto fillSets = [&]() {
    const QSignalBlocker block(setCombo);
    setCombo->clear();
    setCombo->addItem(tr("— choose a saved set —"));
    for (auto it = sets.begin(); it != sets.end(); ++it) setCombo->addItem(it.key());
  };
  fillSets();
  setRow->addWidget(setCombo, 1);
  QPushButton *btnSaveSet = new QPushButton(tr("Save as..."));
  QPushButton *btnDeleteSet = new QPushButton(tr("Delete"));
  setRow->addWidget(btnSaveSet);
  setRow->addWidget(btnDeleteSet);
  layout->addLayout(setRow);
  connect(setCombo, &QComboBox::currentIndexChanged, &dialog, [&](int index) {
    if (index <= 0) return;
    const QStringList names = sets.value(setCombo->itemText(index)).toStringList();
    checkWhere([&](int i) { return names.contains(restrictionEnzymes[static_cast<size_t>(i)].name); });
  });
  connect(btnSaveSet, &QPushButton::clicked, &dialog, [&]() {
    bool ok = false;
    const QString name = QInputDialog::getText(&dialog, tr("Save Enzyme Set"), tr("Name of the set:"), QLineEdit::Normal,
                                               setCombo->currentIndex() > 0 ? setCombo->currentText() : QString(), &ok).trimmed();
    if (!ok || name.isEmpty()) return;
    QStringList names;
    for (int r = 0; r < model.rowCount(); ++r)
      if (model.item(r)->checkState() == Qt::Checked) {
        const QString n = restrictionEnzymes[static_cast<size_t>(model.item(r)->data(Qt::UserRole).toInt())].name;
        if (!names.contains(n)) names << n;
      }
    sets[name] = names;
    setsHolder->setValue("enzymeSets", sets);
    fillSets();
    setCombo->setCurrentIndex(setCombo->findText(name));
  });
  connect(btnDeleteSet, &QPushButton::clicked, &dialog, [&]() {
    if (setCombo->currentIndex() <= 0) return;
    sets.remove(setCombo->currentText());
    setsHolder->setValue("enzymeSets", sets);
    fillSets();
  });

  QHBoxLayout *dlgBtns = new QHBoxLayout();
  QPushButton *btnOk = new QPushButton(tr("Apply"));
  QPushButton *btnCancel = new QPushButton(tr("Cancel"));
  btnOk->setDefault(true);
  dlgBtns->addStretch();
  dlgBtns->addWidget(btnCancel);
  dlgBtns->addWidget(btnOk);
  layout->addLayout(dlgBtns);

  connect(btnCancel, &QPushButton::clicked, &dialog, &QDialog::reject);
  connect(btnOk, &QPushButton::clicked, &dialog, &QDialog::accept);

  if (dialog.exec() == QDialog::Accepted) {
    QStringList disabledList;
    for (int r = 0; r < model.rowCount(); ++r) {
      QStandardItem *item = model.item(r);
      int origIdx = item->data(Qt::UserRole).toInt();
      if (origIdx >= 0 && origIdx < static_cast<int>(restrictionEnzymes.size())) {
        bool isEnabled = (item->checkState() == Qt::Checked);
        restrictionEnzymes[origIdx].enabled = isEnabled;
        if (!isEnabled) disabledList.append(restrictionEnzymes[origIdx].name);
      }
    }
    std::unique_ptr<QSettings> settingsHolder = AppPaths::settings();   // portable-режим — INI в Data/
    QSettings &settings = *settingsHolder;
    settings.setValue("disabledEnzymes", disabledList);
    ++enzymeRevision;
    update();
  }
}

QString ContigWidget::getSelectedSequence() const {
  if (selTrack == SEL_NONE || selStartCol < 0 || selEndCol < 0) return {};

  const int minC = std::min(selStartCol, selEndCol);
  const int len = std::abs(selEndCol - selStartCol) + 1;
  QString seq = rowSequence(selTrack).mid(minC, len);
  seq.remove('-').remove(' ');
  // Обратные рамки транслируются с обратной цепи: слева направо в строке идёт C→N.
  if (isReverseOrfSelection()) std::reverse(seq.begin(), seq.end());
  return seq;
}

QString ContigWidget::rowSequence(int selId) const {
  if (selId == SEL_REF) return referenceSeq;
  if (selId == SEL_CONSENSUS) return consensusSeq;
  if (selId <= SEL_ORF1 && selId >= SEL_ORF_REV3)
    return GeneticCode::alignedFrameLine(referenceSeq, SEL_ORF1 - selId, translationTable);
  if (selId <= SEL_ORF_B1 && selId >= SEL_ORF_BREV3)
    return GeneticCode::alignedFrameLine(consensusSeq, SEL_ORF_B1 - selId, translationTable);
  if (selId >= 0 && selId < static_cast<int>(tracks.size())) {
    const AlignedTrack &track = tracks[static_cast<size_t>(selId)];
    return track.alignment.alignedRead.isEmpty() ? track.originalData.sequence : track.alignment.alignedRead;
  }
  return {};
}

void ContigWidget::selectRow(int selId) {
  const QString row = rowSequence(selId);
  auto isBase = [](QChar c) { return c != QLatin1Char('-') && c != QLatin1Char(' '); };
  int first = 0, last = static_cast<int>(row.length()) - 1;
  while (first <= last && !isBase(row[first])) ++first;
  while (last >= first && !isBase(row[last])) --last;
  if (first > last) return;   // в строке нет ни одного основания
  selTrack = selId;
  selStartCol = first;
  selEndCol = last;
  isSelecting = false;
  update();
}

void ContigWidget::selectAll() {
  if (selTrack != SEL_NONE && !rowSequence(selTrack).isEmpty()) selectRow(selTrack);
  else if (!consensusSeq.isEmpty()) selectRow(SEL_CONSENSUS);
  else if (!referenceSeq.isEmpty()) selectRow(SEL_REF);
}

// Выделение в строке трансляции (ORF A или ORF B): последовательность — белковая.
bool ContigWidget::isOrfSelection() const {
  return selTrack <= SEL_ORF1 && selTrack >= SEL_ORF_BREV3;
}

bool ContigWidget::isReverseOrfSelection() const {
  return (selTrack <= SEL_ORF_REV1 && selTrack >= SEL_ORF_REV3) ||
         (selTrack <= SEL_ORF_BREV1 && selTrack >= SEL_ORF_BREV3);
}

namespace {

constexpr size_t kUndoMaxStates = 100;
constexpr qint64 kUndoMemoryLimit = 512LL * 1024 * 1024;   // на каждый из стеков отмены и повтора

// Оценка памяти снимка. Строки QString разделяются с текущими данными, пока не изменены, —
// их учёт делает оценку завышенной (с запасом); векторы трасс копируются всегда.
qint64 estimateStateBytes(const WidgetState &s) {
  qint64 b = qint64(s.referenceSeq.size() + s.consensusSeq.size()) * 2;
  b += qint64(s.referenceFeatures.size()) * 256;   // признак с квалификаторами — порядка сотни байт
  for (const auto &t : s.tracks) {
    const Ab1Data &d = t.originalData;
    b += qint64(d.traceA.size() + d.traceC.size() + d.traceG.size() + d.traceT.size() +
                d.basePositions.size() + d.qualityScores.size()) * qint64(sizeof(int));
    b += qint64(d.sequence.size() + t.alignment.alignedRef.size() + t.alignment.alignedRead.size() +
                t.filePath.size() + t.fileName.size()) * 2;
    b += qint64(sizeof(AlignedTrack));
  }
  return b;
}

// Не больше kUndoMaxStates снимков и kUndoMemoryLimit памяти; самый новый снимок остаётся всегда.
void trimStateStack(std::vector<WidgetState> &stack) {
  if (stack.size() > kUndoMaxStates)
    stack.erase(stack.begin(), stack.end() - static_cast<std::ptrdiff_t>(kUndoMaxStates));
  qint64 total = 0;
  for (const auto &s : stack) total += s.bytes;
  size_t drop = 0;
  while (stack.size() - drop > 1 && total > kUndoMemoryLimit) total -= stack[drop++].bytes;
  if (drop > 0) stack.erase(stack.begin(), stack.begin() + static_cast<std::ptrdiff_t>(drop));
}

} // namespace

WidgetState ContigWidget::captureState() const {
  WidgetState state;
  state.referenceSeq = referenceSeq;
  state.consensusSeq = consensusSeq;
  state.referenceFeatures = referenceFeatures;
  state.referenceCircular = referenceCircular;
  state.tracks = tracks;
  state.selTrack = selTrack;
  state.selStartCol = selStartCol;
  state.selEndCol = selEndCol;
  state.autoRCEnabled = autoRCEnabled;
  state.showOrfA = showOrfA;
  state.showOrfB = showOrfB;
  state.isAutoReference = isAutoReference;
  state.currentAlgorithm = currentAlgorithm;
  state.minimap2Preset = minimap2Preset;
  state.minIdentityThreshold = minIdentityThreshold;
  state.consensusOverrides = consensusOverrides;
  state.bookmarks = bookmarks;
  state.bytes = estimateStateBytes(state);
  return state;
}

void ContigWidget::restoreFromState(WidgetState state) {
  referenceSeq = std::move(state.referenceSeq);
  consensusSeq = std::move(state.consensusSeq);
  const bool hadFeatures = !referenceFeatures.empty();
  referenceFeatures = std::move(state.referenceFeatures);
  referenceCircular = state.referenceCircular;
  layoutFeatures();
  tracks = std::move(state.tracks);
  selTrack = state.selTrack;
  selStartCol = state.selStartCol;
  selEndCol = state.selEndCol;
  autoRCEnabled = state.autoRCEnabled;
  showOrfA = state.showOrfA;
  showOrfB = state.showOrfB;
  rebuildHeaderLayout();
  if (hadFeatures || !referenceFeatures.empty()) emit referenceFeaturesChanged(!referenceFeatures.empty());
  isAutoReference = state.isAutoReference;
  currentAlgorithm = state.currentAlgorithm;
  if (Minimap2::isValidPreset(state.minimap2Preset)) minimap2Preset = state.minimap2Preset;
  minIdentityThreshold = state.minIdentityThreshold;
  consensusOverrides = std::move(state.consensusOverrides);
  const bool bookmarksDiffer = state.bookmarks.size() != bookmarks.size() || !state.bookmarks.empty();
  bookmarks = std::move(state.bookmarks);
  currentBookmark = -1;
  if (bookmarksDiffer) emit bookmarksChanged();
  dragSourceTrackIdx = -2;      // перетаскивание трека прерывается: индексы треков изменились
  isSelecting = false;
  searchMatches.clear();        // найденные позиции относятся к прежнему состоянию
  currentMatchIdx = -1;
  emit autoRCChanged(autoRCEnabled);
  emit showOrfAChanged(showOrfA); emit showOrfBChanged(showOrfB);
  emit alignmentAlgorithmChanged(static_cast<int>(currentAlgorithm));
  emit minimap2PresetChanged(minimap2Preset);
  emit minIdentityThresholdChanged(minIdentityThreshold);
  updateUserReferenceState();
  calculateConsensusAndSNPs(); updateLayoutGeometry(); fitToWindowHeight(); update(); markModified();
}

void ContigWidget::pushUndoState() {
  undoStack.push_back(captureState());
  trimStateStack(undoStack);
  redoStack.clear();
  markModified();
}

void ContigWidget::undo() {
  abortAlignment();
  if (undoStack.empty()) return;
  redoStack.push_back(captureState());
  trimStateStack(redoStack);
  WidgetState prev = std::move(undoStack.back());
  undoStack.pop_back();
  restoreFromState(std::move(prev));
}

void ContigWidget::redo() {
  abortAlignment();
  if (redoStack.empty()) return;
  undoStack.push_back(captureState());
  trimStateStack(undoStack);
  WidgetState next = std::move(redoStack.back());
  redoStack.pop_back();
  restoreFromState(std::move(next));
}

int ContigWidget::calculateHeaderHeight() const { return headerHeight; }

const SeqCoords &ContigWidget::refCoords() const {
  if (!refCoordsCache.isFor(referenceSeq)) refCoordsCache.build(referenceSeq);
  return refCoordsCache;
}

const SeqCoords &ContigWidget::consCoords() const {
  if (!consCoordsCache.isFor(consensusSeq)) consCoordsCache.build(consensusSeq);
  return consCoordsCache;
}

// Порядок строк: референс → аннотации → сайты праймеров на референсе → стрелки ORF референса →
// буквы ORF A → консенсус → сайты праймеров на консенсусе → стрелки ORF консенсуса → буквы ORF B.
void ContigWidget::rebuildHeaderLayout() {
  headerRows.clear();
  int y = 0;
  // Блок референса или консенсуса — 30 px: координаты +12, буквы и подпись +25, выделение +14 (18 px).
  auto addSequence = [&](int source) {
    HeaderRow r;
    r.kind = HeaderRow::Sequence;
    r.source = source;
    r.y = y; r.height = 30;
    r.baseline = y + 25; r.ruler = y + 12;
    r.selY = y + 14; r.selHeight = 18;
    r.selId = source == 0 ? SEL_REF : SEL_CONSENSUS;
    headerRows.push_back(r);
    y += 30;
  };
  // Шесть строк ORF — 85 px: полосы попадания 0–14, 14–27, 27–40, 40–53, 53–66, 66–85; буквы, подписи
  // и верх выделения (12 px) — +12, +25, +38, +51, +64, +77.
  auto addOrfLetters = [&](int source) {
    static const int band[7] = {0, 14, 27, 40, 53, 66, 85};
    const int firstSel = source == 0 ? SEL_ORF1 : SEL_ORF_B1;
    for (int f = 0; f < 6; ++f) {
      HeaderRow r;
      r.kind = HeaderRow::OrfLetters;
      r.source = source;
      r.frame = f;
      r.y = y + band[f]; r.height = band[f + 1] - band[f];
      r.baseline = y + 12 + 13 * f;
      r.selY = r.baseline; r.selHeight = 12;
      r.selId = firstSel - f;
      headerRows.push_back(r);
    }
    y += 85;
  };
  addSequence(0);
  // Дорожки аннотаций референса — 16 px каждая (только когда они есть и строка включена).
  if (showFeatures)
    for (int lane = 0; lane < featureLaneCount; ++lane) {
      HeaderRow r;
      r.kind = HeaderRow::Features;
      r.lane = lane;
      r.y = y; r.height = 16;
      r.baseline = y + 12;
      r.selId = SEL_FEATURES;
      headerRows.push_back(r);
      y += 16;
    }
  // Сайты праймеров — до 2 дорожек по 16 px: на пользовательском референсе — под ним (и под
  // аннотациями), иначе — под консенсусом.
  auto addPrimerRows = [&](int source) {
    if (primerRowsLanes <= 0 || primerRowsSource != source) return;
    for (int lane = 0; lane < primerRowsLanes; ++lane) {
      HeaderRow r;
      r.kind = HeaderRow::PrimerSites;
      r.source = source;
      r.lane = lane;
      r.y = y; r.height = 16;
      r.baseline = y + 12;
      r.selId = SEL_PRIMERS;
      headerRows.push_back(r);
      y += 16;
    }
  };
  // Стрелки ORF (шаг 6.8) — до 3 дорожек по 16 px, перед буквенными строками ORF.
  auto addOrfArrowRows = [&](int source) {
    for (int lane = 0; lane < orfRowsLanes[source]; ++lane) {
      HeaderRow r;
      r.kind = HeaderRow::OrfArrows;
      r.source = source;
      r.lane = lane;
      r.y = y; r.height = 16;
      r.baseline = y + 12;
      r.selId = SEL_ORF_ARROWS;
      headerRows.push_back(r);
      y += 16;
    }
  };
  addPrimerRows(0);
  addOrfArrowRows(0);
  if (showOrfA) addOrfLetters(0);
  addSequence(1);
  addPrimerRows(1);
  addOrfArrowRows(1);
  if (showOrfB) addOrfLetters(1);
  headerHeight = y;
}

const ContigWidget::HeaderRow *ContigWidget::headerRowFor(int selId) const {
  if (selId == SEL_NONE) return nullptr;
  for (const HeaderRow &r : headerRows)
    if (r.selId == selId) return &r;
  return nullptr;
}

int ContigWidget::getScrollX() const {
  if (scrollXOverride >= 0) return scrollXOverride;   // экспорт: панель имён — у левого края картинки
  const QWidget *w = this;
  while (w) {
    const QScrollArea *sa = qobject_cast<const QScrollArea*>(w);
    if (sa && sa->horizontalScrollBar()) return sa->horizontalScrollBar()->value();
    w = w->parentWidget();
  }
  return 0;
}

QScrollArea *ContigWidget::enclosingScrollArea() const {
  for (QWidget *w = parentWidget(); w; w = w->parentWidget())
    if (auto *sa = qobject_cast<QScrollArea *>(w)) return sa;
  return nullptr;
}

// Центр видимой области данных (справа от закреплённой панели имён), в координатах виджета.
double ContigWidget::visibleCenterX() const {
  const QScrollArea *sa = enclosingScrollArea();
  const int viewportW = (sa && sa->viewport()) ? sa->viewport()->width() : width();
  return getScrollX() + (leftMarginWidth + viewportW) / 2.0;
}

// Меняет масштаб по X так, чтобы колонка под anchorX (координата виджета) осталась на том же месте экрана.
void ContigWidget::setScaleXAnchored(double newScale, double anchorX) {
  newScale = std::clamp(newScale, std::min(2.0, maxScaleX()), std::min(100.0, maxScaleX()));
  if (newScale == scaleX) return;
  QScrollArea *sa = enclosingScrollArea();
  QScrollBar *hb = sa ? sa->horizontalScrollBar() : nullptr;
  const int scrollX = hb ? hb->value() : 0;
  const double col = (anchorX - leftMarginWidth) / scaleX;   // дробная колонка под точкой привязки
  const double screenX = anchorX - scrollX;
  scaleX = newScale;
  updateLayoutGeometry();     // resize() сразу обновляет диапазон полосы прокрутки
  update();
  if (hb) hb->setValue(qRound(leftMarginWidth + col * scaleX - screenX));
}

int ContigWidget::getNumInContig() const {
  int count = 0;
  for (const auto &tr : tracks) if (tr.inContig) count++;
  return count;
}

int ContigWidget::getTrackY(int trackIdx) const {
  int curY = calculateHeaderHeight() + 10;
  int numIn = getNumInContig();
  for (int t = 0; t <= trackIdx && t < (int)tracks.size(); ++t) {
    if (t == numIn && numIn < (int)tracks.size()) curY += 35;
    if (t == trackIdx) return curY;
    curY += rowHeight();
  }
  return curY;
}

bool ContigWidget::isFileLoaded(const QString &filePath) const {
  for (const auto &track : tracks) if (track.filePath == filePath) return true;
  return false;
}

int ContigWidget::addTracks(const std::vector<SequenceRecord> &records, bool realign) {
  QSet<QString> seen;
  for (const auto &t : tracks) seen.insert(t.filePath);
  std::vector<const SequenceRecord *> fresh;
  for (const auto &r : records) {
    if (r.name.isEmpty() || seen.contains(r.name)) continue;
    seen.insert(r.name);
    fresh.push_back(&r);
  }
  if (fresh.empty()) return 0;

  abortAlignment();
  pushUndoState();              // один шаг отмены на всю загрузку
  const size_t firstNew = tracks.size();
  for (const SequenceRecord *r : fresh) {
    AlignedTrack track;
    track.filePath = r->name;
    // Имя для подписи: «файл [запись]». Имена записей не содержат пробелов (берётся первое
    // слово заголовка), поэтому последнее « [» отделяет путь от имени записи.
    const int br = r->name.lastIndexOf(QLatin1String(" ["));
    track.fileName = (br > 0 && r->name.endsWith(QLatin1Char(']')))
                       ? QFileInfo(r->name.left(br)).fileName() + r->name.mid(br)
                       : QFileInfo(r->name).fileName();
    track.originalData = r->data;
    track.uid = nextTrackUid++;
    // Гэпы из FASTA/TXT не относятся к риду: убираем их, чтобы индексы исходной последовательности
    // совпадали с основаниями в выравнивании (у хроматограмм и FASTQ '-' в последовательности нет).
    if (track.originalData.qualityScores.empty() && track.originalData.basePositions.empty())
      track.originalData.sequence.remove('-');
    tracks.push_back(std::move(track));
  }
  if (trimSettings.onLoad) {   // «Trim reads when loading»: только новые риды, в том же шаге отмены
    const TrimReport rep = trimTracks(trimSettings, firstNew);
    emit trimReport(trimReportText(rep, trimSettings));
  }
  fitToWindowHeight();
  updateLayoutGeometry();
  update();
  if (realign) { suppressUndo = true; runAlignment(); suppressUndo = false; }
  return static_cast<int>(fresh.size());
}

bool ContigWidget::addAb1Track(const QString &filePath, const Ab1Data &data) {
  return addTracks({SequenceRecord{filePath, data}}, false) > 0;
}

void ContigWidget::setAutoRC(bool enable) {
  if (autoRCEnabled == enable) return;
  if (!tracks.empty() || !referenceSeq.isEmpty() || !consensusSeq.isEmpty())
    pushUndoState();
  autoRCEnabled = enable;
  suppressUndo = true; runAlignment(); suppressUndo = false;
}

void ContigWidget::setShowOrfA(bool enable) {
  if (showOrfA == enable) return;
  if (!tracks.empty() || !referenceSeq.isEmpty() || !consensusSeq.isEmpty())
    pushUndoState();
  showOrfA = enable;
  rebuildHeaderLayout();
  emit showOrfAChanged(showOrfA);
  updateLayoutGeometry();
  fitToWindowHeight();
  update();
}

void ContigWidget::setShowOrfB(bool enable) {
  if (showOrfB == enable) return;
  if (!tracks.empty() || !referenceSeq.isEmpty() || !consensusSeq.isEmpty())
    pushUndoState();
  showOrfB = enable;
  rebuildHeaderLayout();
  emit showOrfBChanged(showOrfB);
  updateLayoutGeometry();
  fitToWindowHeight();
  update();
}

bool ContigWidget::externalAlgorithmAvailable(AlignmentAlgorithm a) const {
  if (a == AlignmentAlgorithm::Bowtie2) return Bowtie2::locate(bowtie2Dir).found();
  if (a == AlignmentAlgorithm::Minimap2) return !Minimap2::locate(minimap2Dir).isEmpty();
  return false;
}

void ContigWidget::setMinimap2Preset(const QString &preset) {
  if (!Minimap2::isValidPreset(preset) || preset == minimap2Preset) return;
  // Пресет меняет выравнивание minimap2: перевыравнивание — один шаг отмены вместе со сменой.
  const bool realign = currentAlgorithm == AlignmentAlgorithm::Minimap2 && !tracks.empty();
  if (realign) pushUndoState();
  minimap2Preset = preset;
  emit minimap2PresetChanged(preset);
  if (realign) { suppressUndo = true; runAlignment(); suppressUndo = false; }
}

bool ContigWidget::setAlignmentAlgorithm(int algoIdx) {
  if (algoIdx < 0 || algoIdx >= kAlgorithmCount) return false;
  const auto algorithm = static_cast<AlignmentAlgorithm>(algoIdx);
  // Внешние программы выравнивают только к пользовательскому референсу и только установленные.
  if (isExternalAlgorithm(algorithm) && (!hasUserReference() || !externalAlgorithmAvailable(algorithm))) {
    emit alignmentAlgorithmChanged(static_cast<int>(currentAlgorithm));   // вернуть выбор в списке и меню
    return false;
  }
  const bool changed = (currentAlgorithm != algorithm);

  // Save the previous settings and alignment before a user-requested re-alignment.
  if (!tracks.empty() || !referenceSeq.isEmpty() || !consensusSeq.isEmpty())
    pushUndoState();
  if (changed) {
    currentAlgorithm = algorithm;
  }

  suppressUndo = true;
  runAlignment();
  suppressUndo = false;
  if (changed) emit alignmentAlgorithmChanged(algoIdx);
  return true;
}

// Есть ли пользовательский референс: сигнал при изменении; без референса Bowtie 2 и minimap2
// недоступны — выбранный внешний алгоритм заменяется на CAP3.
void ContigWidget::updateUserReferenceState() {
  const bool has = hasUserReference();
  if (!has && isExternalAlgorithm(currentAlgorithm)) {
    currentAlgorithm = AlignmentAlgorithm::OverlapCAP3;
    emit alignmentAlgorithmChanged(static_cast<int>(currentAlgorithm));
  }
  if (has != userReferenceState) {
    userReferenceState = has;
    emit userReferenceChanged(has);
  }
}

void ContigWidget::removeReference() {
  if (!hasUserReference()) return;
  abortAlignment();
  pushUndoState();                // один шаг отмены вместе с перевыравниванием
  isAutoReference = true;         // следующее выравнивание само построит контиг
  referenceFeatures.clear();      // аннотации относились к пользовательскому референсу
  referenceCircular = false;
  layoutFeatures();
  rebuildHeaderLayout();
  emit referenceFeaturesChanged(false);
  if (tracks.empty()) referenceSeq.clear();
  updateUserReferenceState();
  if (!tracks.empty()) {
    suppressUndo = true; runAlignment(); suppressUndo = false;
  } else {
    calculateConsensusAndSNPs(); updateLayoutGeometry(); update();
  }
}

// Ширина виджета не должна превышать QWIDGETSIZE_MAX (длинный референс при крупном масштабе).
double ContigWidget::maxScaleX() const {
  return std::max(0.5, double(QWIDGETSIZE_MAX - leftMarginWidth - 200) / std::max(1, getMaxCols()));
}

void ContigWidget::setTranslationTable(int tableIdx) {
  const int boundedIndex = std::clamp(tableIdx, 0, 2);
  if (translationTable == boundedIndex) return;
  translationTable = boundedIndex;
  emit translationTableChanged(translationTable);
  refreshOrfs();   // ORF зависят от кода
  update();
}

void ContigWidget::setMinIdentityThreshold(double val) {
  if (!std::isfinite(val)) return;
  val = std::clamp(val, 0.0, 100.0);
  if (std::abs(minIdentityThreshold - val) < 1e-9) return;

  if (!tracks.empty() || !referenceSeq.isEmpty() || !consensusSeq.isEmpty())
    pushUndoState();
  minIdentityThreshold = val;
  quint64 selectedUid = 0;
  if (selTrack >= 0 && selTrack < static_cast<int>(tracks.size()))
    selectedUid = tracks[static_cast<size_t>(selTrack)].uid;

  for (auto &track : tracks) track.inContig = !track.placedUnaligned && track.alignment.identity >= minIdentityThreshold;
  std::stable_sort(tracks.begin(), tracks.end(), [](const AlignedTrack &a, const AlignedTrack &b) {
    return a.inContig > b.inContig;
  });
  if (selectedUid != 0) {
    selTrack = trackIndexByUid(selectedUid);
    if (selTrack < 0) { selTrack = SEL_NONE; selStartCol = selEndCol = -1; }
  }
  searchMatches.clear();
  currentMatchIdx = -1;
  emit minIdentityThresholdChanged(minIdentityThreshold);
  calculateConsensusAndSNPs();
  fitToWindowHeight();
  updateLayoutGeometry();
  update();
  // Порог участвует в уточнении консенсуса: идущее задание с уточнением перезапускаем.
  if (worker && refineIterations > 0) { pendingRerun = true; worker->cancel(); }
}

void ContigWidget::setConsensusMode(ConsensusMode mode) {
  if (consensusMode == mode) return;
  consensusMode = mode;
  emit consensusModeChanged(static_cast<int>(consensusMode));
  calculateConsensusAndSNPs();
  update();
}

void ContigWidget::setConsensusIupac(bool enable) {
  if (useIupacConsensus == enable) return;
  useIupacConsensus = enable;
  emit consensusIupacChanged(useIupacConsensus);
  calculateConsensusAndSNPs();
  update();
}

void ContigWidget::toggleRestrictionSites(bool enable) {
  showRestrictionSites = enable;
  emit restrictionSitesToggled(showRestrictionSites);
  update();
}

void ContigWidget::readSelectionAloud() {
  QString seq = getSelectedSequence();
  if (seq.isEmpty()) return;
  QString spokenText;
  for (QChar c : seq) { spokenText += c; spokenText += ", "; }
  if (tts) { tts->stop(); tts->say(spokenText); }
}

void ContigWidget::stopReading() {
  if (tts) tts->stop();
}

void ContigWidget::setSpeechRate(double rate) {
  speechRate = std::clamp(rate, -1.0, 1.0);
  if (tts) tts->setRate(speechRate);
  emit speechRateChanged(speechRate);
}

void ContigWidget::openInNcbiBlast() {
  QString seq = getSelectedSequence();
  if (seq.isEmpty()) return;
  QUrl url("https://blast.ncbi.nlm.nih.gov/Blast.cgi");
  QUrlQuery query;
  query.addQueryItem("PROGRAM", isOrfSelection() ? "blastp" : "blastn");   // в строке ORF — белок
  query.addQueryItem("PAGE_TYPE", "BlastSearch");
  query.addQueryItem("QUERY", seq);
  url.setQuery(query);
  QDesktopServices::openUrl(url);
}

void ContigWidget::showSequenceProperties() {
  // Выделение в строке ORF — уже белок: нуклеотидная вкладка (GC, Tm) к нему неприменима.
  showSequencePropertiesFor(getSelectedSequence(), isOrfSelection(), QString());
}

void ContigWidget::showSequencePropertiesFor(const QString &seq, bool proteinOnly, const QString &source) {
  if (seq.isEmpty()) return;
  const QString proteinSource = source.isEmpty() ? tr("selected ORF") : source;

  QDialog dialog(this);
  bool openCalculators = false;   // «Open in Calculators»: окно калькуляторов — после закрытия этого
  dialog.setWindowTitle(tr("Sequence & Protein Properties"));
  dialog.resize(800, 650);
  QVBoxLayout *layout = new QVBoxLayout(&dialog);
  QTabWidget *tabs = new QTabWidget();

  if (!proteinOnly) {
  QWidget *nucTab = new QWidget();
  QVBoxLayout *nl = new QVBoxLayout(nucTab);
  int gcCount = seq.count('G', Qt::CaseInsensitive) + seq.count('C', Qt::CaseInsensitive);
  int atCount = seq.count('A', Qt::CaseInsensitive) + seq.count('T', Qt::CaseInsensitive);
  int totalLen = seq.length();
  double gcPercent = (totalLen > 0) ? (gcCount * 100.0 / totalLen) : 0.0;
  double atPercent = (totalLen > 0) ? (atCount * 100.0 / totalLen) : 0.0;
  
  const std::string seqStd = seq.toStdString();
  const double tmWallace = TmCalc::wallace(seqStd);
  const double tmGc = TmCalc::gcFormula(seqStd);

  QLabel *lblNucSummary = new QLabel(
    tr("<b>Length:</b> %1 bp &nbsp;&nbsp;|&nbsp;&nbsp; "
            "<b>GC Content:</b> %2% &nbsp;&nbsp;|&nbsp;&nbsp; "
            "<b>AT Content:</b> %3%")
    .arg(totalLen).arg(gcPercent, 0, 'f', 1).arg(atPercent, 0, 'f', 1));
  lblNucSummary->setTextFormat(Qt::RichText);
  nl->addWidget(lblNucSummary);

  QLabel *lblTm = new QLabel(
    tr("<b>Tm, Wallace rule:</b> %1 °C <span style='color:gray'>(2·(A+T) + 4·(G+C); intended for &lt; 14 nt)</span><br>"
            "<b>Tm, GC formula:</b> %2 °C <span style='color:gray'>(64.9 + 41·(G+C − 16.4)/N; intended for ≥ 14 nt)</span>")
    .arg(tmWallace, 0, 'f', 1).arg(tmGc, 0, 'f', 1));
  lblTm->setTextFormat(Qt::RichText);
  nl->addWidget(lblTm);

  // Количество (шаг 6.17): масса одно- и двухцепочечной формы, ε260, нмоль и мкг в 1 OD, нг ↔ пмоль ↔ копии.
  {
    QGroupBox *amountBox = new QGroupBox(tr("Amount"));
    QFormLayout *af = new QFormLayout(amountBox);
    QComboBox *endBox = new QComboBox();
    endBox->setObjectName("PropsFivePrime");
    endBox->addItems({tr("5'-OH (synthetic oligo)"), tr("5'-phosphate"), tr("5'-triphosphate (transcribed RNA)")});
    QPushButton *calcBtn = new QPushButton(tr("🧮 Open in Calculators"));
    calcBtn->setToolTip(tr("Open the Lab Calculators with this sequence (dilution, ligation, assembly, absorbance…)"));
    QHBoxLayout *endRow = new QHBoxLayout();
    endRow->addWidget(endBox);
    endRow->addStretch();
    endRow->addWidget(calcBtn);
    af->addRow(tr("5' end:"), endRow);
    QLabel *amountLbl = new QLabel();
    amountLbl->setObjectName("PropsAmount");
    amountLbl->setTextFormat(Qt::RichText);
    amountLbl->setTextInteractionFlags(Qt::TextSelectableByMouse);
    af->addRow(amountLbl);
    const std::string seqLatin = seq.toLatin1().toStdString();
    const bool rna = seq.contains('U', Qt::CaseInsensitive) && !seq.contains('T', Qt::CaseInsensitive);
    auto updateAmount = [endBox, amountLbl, seqLatin, rna]() {
      const auto end = static_cast<LabCalc::FivePrime>(endBox->currentIndex());
      const LabCalc::Molecule mol = rna ? LabCalc::Molecule::RNA : LabCalc::Molecule::DNA;
      const double ssMw = LabCalc::strandMass(seqLatin, mol, end), dsMw = LabCalc::duplexMass(seqLatin, mol, end);
      if (ssMw <= 0 || dsMw <= 0) {
        amountLbl->setText(tr("Not available: the selection has characters other than IUPAC nucleotide codes."));
        return;
      }
      const double eps = LabCalc::extinction260(seqLatin, mol), nmol = LabCalc::nmolPerOD(eps);
      auto g4 = [](double v) { return QString::number(v, 'g', 4); };
      amountLbl->setText(tr("<b>Molecular weight:</b> single strand %1 g/mol, double strand %2 g/mol<br>"
                                 "<b>ε260</b> (single strand, by base composition): %3 L/(mol·cm); 1 OD260 = %4 nmol = %5 µg")
                             .arg(ssMw, 0, 'f', 2).arg(dsMw, 0, 'f', 2).arg(eps, 0, 'f', 0).arg(g4(nmol), g4(LabCalc::ugPerOD(eps, ssMw)))
                         + tr("<br><b>1 ng</b> = %1 pmol = %2 copies (single strand); %3 pmol = %4 copies (double strand)")
                               .arg(g4(LabCalc::pmolFromNg(1.0, ssMw)), g4(LabCalc::copiesFromNg(1.0, ssMw)),
                                    g4(LabCalc::pmolFromNg(1.0, dsMw)), g4(LabCalc::copiesFromNg(1.0, dsMw))));
    };
    connect(endBox, qOverload<int>(&QComboBox::currentIndexChanged), amountBox, [updateAmount](int) { updateAmount(); });
    updateAmount();
    connect(calcBtn, &QPushButton::clicked, &dialog, [&dialog, &openCalculators]() { openCalculators = true; dialog.accept(); });
    nl->addWidget(amountBox);
  }
              
              nl->addWidget(new QLabel(tr("<b>Nucleotide Sequence (with 1-based coordinates):</b>")));
              QPlainTextEdit *txtNucSeq = new QPlainTextEdit();
              txtNucSeq->setReadOnly(true);
              txtNucSeq->setFont(monoFont(9));
              txtNucSeq->setPlainText(formatSequenceWithCoordinates(seq, 60, 10));
              txtNucSeq->setMaximumHeight(140);
              nl->addWidget(txtNucSeq);

              // Уточнённая Tm по методу ближайших соседей — после ввода концентраций соли и праймера.
              QGroupBox *nnBox = new QGroupBox(tr("Nearest-neighbor Tm (SantaLucia 1998): enter salt and primer concentrations"));
              QFormLayout *nnForm = new QFormLayout(nnBox);
              auto makeSpin = [](double maxV, int decimals, const QString &suffix) {
                QDoubleSpinBox *sp = new QDoubleSpinBox();
                sp->setRange(0.0, maxV);
                sp->setDecimals(decimals);
                sp->setSuffix(suffix);
                sp->setSpecialValueText("—");   // 0 = не задано
                sp->setValue(0.0);
                return sp;
              };
              QDoubleSpinBox *spNa = makeSpin(2000.0, 1, " mM");
              QDoubleSpinBox *spMg = makeSpin(100.0, 2, " mM");
              QDoubleSpinBox *spPrimer = makeSpin(100000.0, 1, " nM");
              // Условия «Tm conditions» (шаг 6.7): Tm по ближайшим соседям видна сразу.
              spNa->setValue(tmCond.naMM);
              spMg->setValue(tmCond.mgMM);
              spPrimer->setValue(tmCond.primerNM);
              nnForm->addRow(tr("Na⁺ / K⁺ concentration:"), spNa);
              nnForm->addRow(tr("Mg²⁺ concentration (optional):"), spMg);
              nnForm->addRow(tr("Primer concentration:"), spPrimer);
              QLabel *lblNN = new QLabel(tr("Enter Na⁺ (or Mg²⁺) and primer concentrations to calculate."));
              lblNN->setTextFormat(Qt::RichText);
              lblNN->setWordWrap(true);
              nnForm->addRow(lblNN);
              auto updateNN = [spNa, spMg, spPrimer, lblNN, seqStd]() {
                const double na = spNa->value(), mg = spMg->value(), pr = spPrimer->value();
                if ((na <= 0.0 && mg <= 0.0) || pr <= 0.0) {
                  lblNN->setText(tr("Enter Na⁺ (or Mg²⁺) and primer concentrations to calculate."));
                  return;
                }
                TmCalc::NNResult r = TmCalc::nearestNeighbor(seqStd, na, mg, pr);
                if (!r.valid) {
                  lblNN->setText(QStringLiteral("<span style='color:#a00'>%1</span>")
                                     .arg(tr("Not available: %1").arg(tr(r.reason.c_str())).toHtmlEscaped()));
                  return;
                }
                QString notes;
                if (r.selfComplementary) notes += tr("<br><i>Self-complementary sequence (symmetry correction applied).</i>");
                if (seqStd.size() > 60) notes += tr("<br><i>The nearest-neighbor model is reliable for oligonucleotides up to about 60 nt.</i>");
                lblNN->setText(tr("<b>Tm (nearest-neighbor): %1 °C</b><br>"
                                       "ΔH = %2 kcal/mol, ΔS = %3 cal/(K·mol) (salt-corrected), ΔG(37 °C) = %4 kcal/mol<br>"
                                       "Monovalent-equivalent cation concentration: %5 mM%6")
                               .arg(r.tm, 0, 'f', 1).arg(r.deltaH, 0, 'f', 1).arg(r.deltaS, 0, 'f', 1)
                               .arg(r.deltaG37, 0, 'f', 1).arg(r.naEquivalentMM, 0, 'f', 1).arg(notes));
              };
              connect(spNa, &QDoubleSpinBox::valueChanged, nnBox, [updateNN](double) { updateNN(); });
              connect(spMg, &QDoubleSpinBox::valueChanged, nnBox, [updateNN](double) { updateNN(); });
              connect(spPrimer, &QDoubleSpinBox::valueChanged, nnBox, [updateNN](double) { updateNN(); });
              updateNN();
              nl->addWidget(nnBox);
              
              int winGC = std::min(15, totalLen);
              if (winGC > 1 && winGC % 2 == 0) winGC--;
              int halfGC = winGC / 2;
              QVector<double> gcValues;
              for (int i = 0; i < totalLen; ++i) {
                int start = std::max(0, i - halfGC);
                int end = std::min(totalLen - 1, i + halfGC);
                int localGC = 0;
                for (int j = start; j <= end; ++j) {
                  QChar c = seq[j].toUpper();
                  if (c == 'G' || c == 'C' || c == 'S') localGC++;
                }
                gcValues.push_back(double(localGC) / (end - start + 1) * 100.0);
              }
              
              nl->addWidget(new QLabel(tr("<b>GC Content Profile</b> (Sliding window: %1 bp, baseline: 50%):").arg(winGC)));
              
              QScrollArea *saNuc = new QScrollArea();
              saNuc->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
              saNuc->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
              saNuc->setFixedHeight(190);
              
              SequenceGraphWidget *gcGraph = new SequenceGraphWidget(QColor(33, 150, 243));
              gcGraph->values = gcValues;
              gcGraph->sequence = seq;
              gcGraph->minV = 0.0;
              gcGraph->maxV = 100.0;
              gcGraph->baselineVal = 50.0;
              gcGraph->showBaseline = true;
              gcGraph->topLabel = "100% GC";
              gcGraph->bottomLabel = "0% GC";
              gcGraph->updateDimensions(740);
              
              saNuc->setWidget(gcGraph);
              nl->addWidget(saNuc);
              tabs->addTab(nucTab, tr("🧬 Nucleotide Properties"));
  }

              QWidget *protTab = new QWidget();
              QVBoxLayout *pl = new QVBoxLayout(protTab);
              QString aaSeq;
              if (proteinOnly) {
                aaSeq = seq;
                aaSeq.remove('*');
              } else {
                for (int i = 0; i + 2 < seq.length(); i += 3) {
                  QChar aa = GeneticCode::translateCodon(seq.mid(i, 3), translationTable);
                  if (aa != ' ' && aa != '*') aaSeq += aa;
                }
              }

              const double totalMW = ProteinProps::molecularWeight(aaSeq);
              
              QLabel *lblProtSummary = new QLabel(
                tr("<b>Translated Length:</b> %1 aa &nbsp;&nbsp;|&nbsp;&nbsp; "
                          "<b>Molecular Weight:</b> %2 Da (~%3 kDa)")
                .arg(aaSeq.length())
                .arg(totalMW, 0, 'f', 2)
                .arg(totalMW / 1000.0, 0, 'f', 2));
                          lblProtSummary->setTextFormat(Qt::RichText);
                          pl->addWidget(lblProtSummary);
                          {   // шаг 6.17: pI и заряд (pK Bjellqvist), ε280 (Pace et al. 1995), состав
                            const std::string aaStd = aaSeq.toLatin1().toStdString();
                            const LabCalc::Extinction280 e = LabCalc::extinction280(aaStd);
                            const double pI = LabCalc::isoelectricPoint(aaStd);
                            QStringList comp;
                            for (const auto &[aa, n] : LabCalc::composition(aaStd))
                              comp << QString("%1 %2 (%3 %)").arg(QChar(aa)).arg(n).arg(100.0 * n / std::max<qsizetype>(1, aaSeq.size()), 0, 'f', 1);
                            QLabel *lblProtCalc = new QLabel(
                                tr("<b>pI:</b> %1 &nbsp;|&nbsp; <b>Charge at pH 7:</b> %2 <span style='color:gray'>(Bjellqvist pK values, "
                                        "as ExPASy Compute pI/Mw)</span><br><b>ε280:</b> %3 L/(mol·cm) with all Cys in cystines, %4 with "
                                        "all Cys reduced &nbsp;|&nbsp; <b>Abs 0.1 % (1 g/l):</b> %5 / %6 "
                                        "<span style='color:gray'>(Trp 5500, Tyr 1490, cystine 125; Pace et al. 1995)</span>")
                                    .arg(std::isnan(pI) ? QStringLiteral("—") : QString::number(pI, 'f', 2))
                                    .arg(LabCalc::chargeAtPh(aaStd, 7.0), 0, 'f', 2)
                                    .arg(e.cystines, 0, 'f', 0).arg(e.reduced, 0, 'f', 0)
                                    .arg(LabCalc::abs01(e.cystines, totalMW), 0, 'f', 3).arg(LabCalc::abs01(e.reduced, totalMW), 0, 'f', 3)
                                + tr("<br><b>Composition:</b> ") + comp.join(QStringLiteral(", ")));
                            lblProtCalc->setObjectName("PropsProtein");
                            lblProtCalc->setTextFormat(Qt::RichText);
                            lblProtCalc->setWordWrap(true);
                            lblProtCalc->setTextInteractionFlags(Qt::TextSelectableByMouse);
                            pl->addWidget(lblProtCalc);
                          }
                          
                          pl->addWidget(new QLabel(proteinOnly ? tr("<b>Protein Sequence (%1, N- to C-terminus, with coordinates):</b>").arg(proteinSource.toHtmlEscaped())
                                                    : tr("<b>Translated Protein Sequence (Frame +1, with coordinates):</b>")));
                          QPlainTextEdit *txtProtSeq = new QPlainTextEdit();
                          txtProtSeq->setReadOnly(true);
                          txtProtSeq->setFont(monoFont(9));
                          txtProtSeq->setPlainText(formatSequenceWithCoordinates(aaSeq, 50, 10));
                          txtProtSeq->setMaximumHeight(130);
                          pl->addWidget(txtProtSeq);
                          
                          int winKD = std::min(7, (int)aaSeq.length());
                          if (winKD > 1 && winKD % 2 == 0) winKD--;
                          int halfKD = winKD / 2;
                          QVector<double> kdValues;
                          for (int i = 0; i < aaSeq.length(); ++i) {
                            int start = std::max(0, i - halfKD);
                            int end = std::min((int)aaSeq.length() - 1, i + halfKD);
                            double sum = 0.0;
                            for (int j = start; j <= end; ++j) {
                              sum += ProteinProps::kyteDoolittle(aaSeq[j]);
                            }
                            kdValues.push_back(sum / (end - start + 1));
                          }
                          
                          pl->addWidget(new QLabel(tr("<b>Kyte-Doolittle Hydrophobicity Profile</b> (Window: %1 aa, neutral: 0.0):").arg(winKD)));
                          
                          QScrollArea *saProt = new QScrollArea();
                          saProt->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
                          saProt->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
                          saProt->setFixedHeight(190);
                          
                          SequenceGraphWidget *kdGraph = new SequenceGraphWidget(QColor(233, 30, 99));
                          kdGraph->values = kdValues;
                          kdGraph->sequence = aaSeq;
                          kdGraph->minV = -4.5;
                          kdGraph->maxV = 4.5;
                          kdGraph->baselineVal = 0.0;
                          kdGraph->showBaseline = true;
                          kdGraph->topLabel = tr("▲ Hydrophobic");
                          kdGraph->bottomLabel = tr("▼ Hydrophilic");
                          kdGraph->updateDimensions(740);
                          
                          saProt->setWidget(kdGraph);
                          pl->addWidget(saProt);
                          tabs->addTab(protTab, proteinOnly ? tr("🧪 Protein Properties (%1)").arg(proteinSource) : tr("🧪 Protein Properties (Frame +1)"));
                          
                          layout->addWidget(tabs);
                          dialog.exec();
                          if (openCalculators) emit labCalculatorsRequested(seq);
}

bool ContigWidget::exportConsensusGenBank(const QString &filePath) {
  QString ungapped;
  for (int i = 0; i < consensusSeq.length(); ++i) {
    if (consensusSeq[i] != '-' && consensusSeq[i] != ' ') ungapped += consensusSeq[i].toUpper();
  }
  if (ungapped.isEmpty()) return false;   // нечего экспортировать — не создаём пустой файл

  QSaveFile file(filePath);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
  QTextStream out(&file);
  
  // Дата в формате GenBank (DD-MON-YYYY) всегда на английском, независимо от языка системы.
  QString date = QLocale::c().toString(QDate::currentDate(), "dd-MMM-yyyy").toUpper();
  out << QString("LOCUS       ChromaZ_Consensus   %1 bp    DNA     linear   UNC %2\n").arg(ungapped.length(), -6).arg(date);
  out << "FEATURES             Location/Qualifiers\n";
  out << QString("     source          1..%1\n").arg(ungapped.length());
  // Признаки референса, все части которых покрыты консенсусом, — в координатах консенсуса.
  int transferred = 0, skipped = 0;
  if (hasUserReference())
    for (const SeqFeature &f : referenceFeatures) {
      SeqFeature m;
      if (!mapFeatureToConsensus(f, m)) { ++skipped; continue; }
      writeGenBankFeature(out, m);
      ++transferred;
    }
  if (transferred + skipped > 0)
    emit statusMessage(skipped > 0 ? tr("GenBank: %1 reference features transferred, %2 only partly covered by the consensus were skipped")
                                         .arg(transferred).arg(skipped)
                                   : tr("GenBank: %1 reference features transferred").arg(transferred));
  
  if (!restrictionEnzymes.empty()) {
    for (const auto& enz : restrictionEnzymes) {
      if (!enz.enabled) continue; // экспортируем только включенные
      const int mLen = enz.motif.length();
      for (int pos : Restriction::siteStarts(enz, ungapped)) {
        out << QString("     misc_feature    %1..%2\n").arg(pos + 1).arg(pos + mLen);
        out << QString("                     /note=\"%1 restriction site\"\n").arg(enz.name);
      }
    }
  }
  
  out << "ORIGIN\n";
  for (int i = 0; i < ungapped.length(); i += 60) {
    out << QString("%1").arg(i + 1, 9, 10, QChar(' ')) << " ";
    for (int j = 0; j < 60 && i + j < ungapped.length(); j += 10) {
      out << ungapped.mid(i + j, 10).toLower() << " ";
    }
    out << "\n";
  }
  out << "//\n";
  out.flush();
  return file.commit();
}

void ContigWidget::exportConsensusGenBankPrompt() {
  QString filePath = QFileDialog::getSaveFileName(this, tr("Export GenBank File"), "ChromaZ_Consensus.gbk", tr("GenBank Files (*.gb *.gbk);;All Files (*)"));
  if (!filePath.isEmpty() && !exportConsensusGenBank(filePath)) {
    QMessageBox::warning(this, tr("Export GenBank"), tr("Nothing was exported: there is no consensus sequence or the file could not be written:\n") + filePath);
  }
}

void ContigWidget::showPrintExportDialog() {
  QDialog dialog(this);
  dialog.setWindowTitle(tr("Print & Export Alignment Report"));
  dialog.resize(520, 420);
  QVBoxLayout *layout = new QVBoxLayout(&dialog);
  
  QGroupBox *grpDest = new QGroupBox(tr("Output Target"));
  QVBoxLayout *destLayout = new QVBoxLayout(grpDest);
  QRadioButton *rbPdf = new QRadioButton(tr("Save as PDF Document (*.pdf)"));
  QRadioButton *rbPrinter = new QRadioButton(tr("Send to System / Physical Printer"));
  rbPdf->setChecked(true);
  destLayout->addWidget(rbPdf);
  
  // Путь по умолчанию — в «Документах»: относительный путь на Windows указывал бы в каталог
  // установки, куда нет записи.
  QString docsDir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
  if (docsDir.isEmpty()) docsDir = QDir::homePath();
  QHBoxLayout *pdfPathLayout = new QHBoxLayout();
  QLineEdit *txtPdfPath = new QLineEdit(QDir::toNativeSeparators(QDir(docsDir).filePath("ChromaZ_Alignment.pdf")));
  QPushButton *btnBrowse = new QPushButton(tr("Browse..."));
  pdfPathLayout->addWidget(txtPdfPath);
  pdfPathLayout->addWidget(btnBrowse);
  destLayout->addLayout(pdfPathLayout);
  destLayout->addWidget(rbPrinter);
  layout->addWidget(grpDest);
  
  connect(btnBrowse, &QPushButton::clicked, &dialog, [this, txtPdfPath]() {
    QString p = QFileDialog::getSaveFileName(this, tr("Export PDF Report"), txtPdfPath->text(), tr("PDF Files (*.pdf)"));
    if (!p.isEmpty()) txtPdfPath->setText(p);
  });
  connect(rbPdf, &QRadioButton::toggled, txtPdfPath, &QWidget::setEnabled);
  connect(rbPdf, &QRadioButton::toggled, btnBrowse, &QWidget::setEnabled);
  
  QGroupBox *grpOpts = new QGroupBox(tr("Included Content"));
  QVBoxLayout *optsLayout = new QVBoxLayout(grpOpts);
  QCheckBox *cbTraces = new QCheckBox(tr("Print chromatogram peak curves (Traces)"));
  QCheckBox *cbQuality = new QCheckBox(tr("Print Phred quality bars"));
  QCheckBox *cbOrf = new QCheckBox(tr("Print translated amino acid frames (ORF A && B)"));
  QCheckBox *cbRef = new QCheckBox(tr("Include Reference sequence"));
  QCheckBox *cbCons = new QCheckBox(tr("Include Consensus sequence"));
  
  cbTraces->setChecked(true);
  cbQuality->setChecked(true);
  cbOrf->setChecked(showOrfA || showOrfB);
  cbRef->setChecked(true);
  cbCons->setChecked(true);
  
  optsLayout->addWidget(cbTraces);
  optsLayout->addWidget(cbQuality);
  optsLayout->addWidget(cbOrf);
  optsLayout->addWidget(cbRef);
  optsLayout->addWidget(cbCons);
  
  QHBoxLayout *bpLayout = new QHBoxLayout();
  bpLayout->addWidget(new QLabel(tr("Bases per line / block:")));
  QSpinBox *spinBases = new QSpinBox();
  spinBases->setRange(30, 200);
  spinBases->setValue(60);
  bpLayout->addWidget(spinBases);
  bpLayout->addStretch();
  optsLayout->addLayout(bpLayout);
  
  QHBoxLayout *presetLayout = new QHBoxLayout();
  QPushButton *btnFull = new QPushButton(tr("Full Report (Traces + ORFs)"));
  QPushButton *btnCompact = new QPushButton(tr("Sequences Only (Compact)"));
  presetLayout->addWidget(btnFull);
  presetLayout->addWidget(btnCompact);
  optsLayout->addLayout(presetLayout);
  
  layout->addWidget(grpOpts);
  
  connect(btnFull, &QPushButton::clicked, [&]() {
    cbTraces->setChecked(true);
    cbQuality->setChecked(true);
    cbOrf->setChecked(true);
  });
  connect(btnCompact, &QPushButton::clicked, [&]() {
    cbTraces->setChecked(false);
    cbQuality->setChecked(false);
    cbOrf->setChecked(false);
  });
  
  QHBoxLayout *btnBox = new QHBoxLayout();
  QPushButton *btnOk = new QPushButton(tr("Print / Export"));
  QPushButton *btnCancel = new QPushButton(tr("Cancel"));
  btnOk->setDefault(true);
  btnBox->addStretch();
  btnBox->addWidget(btnCancel);
  btnBox->addWidget(btnOk);
  layout->addLayout(btnBox);
  
  connect(btnCancel, &QPushButton::clicked, &dialog, &QDialog::reject);
  connect(btnOk, &QPushButton::clicked, &dialog, &QDialog::accept);
  
  if (dialog.exec() != QDialog::Accepted) return;
  
  PrintExportOptions opt;
  opt.basesPerLine = spinBases->value();
  opt.includeTraces = cbTraces->isChecked();
  opt.includeQuality = cbQuality->isChecked();
  opt.includeOrfA = cbOrf->isChecked() && showOrfA;
  opt.includeOrfB = cbOrf->isChecked() && showOrfB;
  opt.includeRef = cbRef->isChecked();
  opt.includeConsensus = cbCons->isChecked();
  
  if (rbPdf->isChecked()) {
    opt.outputType = PrintExportOptions::PdfFile;
    opt.pdfPath = QDir::fromNativeSeparators(txtPdfPath->text().trimmed());
    if (opt.pdfPath.isEmpty()) {
      QMessageBox::warning(this, tr("Export PDF Report"), tr("Enter a file name for the PDF report."));
      return;
    }
    if (QFileInfo(opt.pdfPath).isRelative()) opt.pdfPath = QDir(docsDir).filePath(opt.pdfPath);
    if (!exportPdfReportWith(opt)) {
      QMessageBox::warning(this, tr("Export PDF Report"),
                           tr("The PDF report could not be written to:\n") + QDir::toNativeSeparators(opt.pdfPath) +
                           tr("\nCheck that the folder exists and is writable, and that the file is not open in another program."));
      return;
    }
    QMessageBox::information(this, tr("Export Completed"), tr("PDF report successfully generated:\n") + QDir::toNativeSeparators(opt.pdfPath));
  } else {
    opt.outputType = PrintExportOptions::SystemPrinter;
    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog pDialog(&printer, this);
    if (pDialog.exec() == QDialog::Accepted && !renderAlignmentToDevice(&printer, opt)) {
      QMessageBox::warning(this, tr("Print"), tr("The report could not be sent to the printer."));
    }
  }
}

// Пишет PDF-отчёт; true — файл создан и не пуст.
bool ContigWidget::exportPdfReportWith(const PrintExportOptions &opt) {
  QFile::remove(opt.pdfPath);   // иначе проверка размера увидела бы прежний файл
  bool painted = false;
  {
    QPdfWriter writer(opt.pdfPath);
    writer.setPageSize(QPageSize(QPageSize::A4));
    writer.setPageOrientation(QPageLayout::Portrait);
    writer.setResolution(300);
    painted = renderAlignmentToDevice(&writer, opt);
  }                             // файл дописывается при уничтожении QPdfWriter
  return painted && QFileInfo(opt.pdfPath).size() > 0;
}

bool ContigWidget::renderAlignmentToDevice(QPagedPaintDevice *device, const PrintExportOptions &opt) {
  int maxCols = getMaxCols();
  if (maxCols == 0) return false;

  QPainter painter(device);
  if (!painter.isActive()) return false;
  painter.setRenderHint(QPainter::Antialiasing);
  
  int dpi = device->logicalDpiX();
  if (dpi <= 0) dpi = 300;
  double s = double(dpi) / 96.0;
  
  QFont blockHeaderFont("SansSerif", 9, QFont::Bold);
  QFont labelFont("SansSerif", 7, QFont::Bold);
  QFont seqFont = monoFont(8, QFont::Bold);
  QFont orfFont = monoFont(6);
  QFont coordFont = monoFont(6);
  
  QFontMetrics fmTitle(blockHeaderFont, device);
  QFontMetrics fmLabel(labelFont, device);
  QFontMetrics fmSeq(seqFont, device);
  QFontMetrics fmOrf(orfFont, device);
  QFontMetrics fmCoord(coordFont, device);
  
  int hTitle = fmTitle.lineSpacing() + int(3 * s);
  int hSeq = fmSeq.lineSpacing() + int(2 * s);
  int hOrf = fmOrf.lineSpacing() + int(1 * s);
  int hCoord = fmCoord.lineSpacing() + int(1 * s);
  int hBar = opt.includeQuality ? int(5 * s) : 0;
  int hTrace = opt.includeTraces ? int(55 * s) : 0;
  
  // Начало координат QPainter уже совпадает с левым верхним углом области печати: смещение
  // области (поля страницы) второй раз не прибавляем.
  const QRect paintRect = device->pageLayout().paintRectPixels(dpi);
  const QRect pageRect(0, 0, paintRect.width(), paintRect.height());
  int pageLeft = pageRect.left() + int(15 * s);
  int pageRight = pageRect.right() - int(15 * s);
  int pageTop = pageRect.top() + int(15 * s);
  int pageBottom = pageRect.bottom() - int(15 * s);
  int pageWidth = pageRight - pageLeft;
  
  int leftMarginWidth = int(140 * s);
  int plotWidth = pageWidth - leftMarginWidth;
  int bpl = std::max(10, opt.basesPerLine);
  double baseStepX = double(plotWidth) / bpl;
  
  int singleTrackH = hCoord + hSeq + (opt.includeQuality ? (hBar + int(2 * s)) : 0) +
    (opt.includeTraces ? (hTrace + int(4 * s)) : 0) + int(8 * s);
  
  int currentY = pageTop;
  int totalBlocks = (maxCols + bpl - 1) / bpl;

  // Масштаб трасс каждого трека — по самому высокому из четырёх каналов в пределах рида
  // (между первым и последним пиком): постоянный предел срезал сильные сигналы.
  std::vector<int> traceMax(tracks.size(), 0);
  for (size_t t = 0; t < tracks.size(); ++t) {
    const Ab1Data &d = tracks[t].originalData;
    if (d.basePositions.empty()) continue;
    const auto [lo, hi] = std::minmax_element(d.basePositions.begin(), d.basePositions.end());
    for (const std::vector<int> *tr : {&d.traceA, &d.traceC, &d.traceG, &d.traceT}) {
      const int last = std::min(*hi, static_cast<int>(tr->size()) - 1);
      for (int s = std::max(0, *lo); s <= last; ++s) traceMax[t] = std::max(traceMax[t], (*tr)[s]);
    }
  }
  
  auto ensureVerticalSpace = [&](int neededHeight) {
    if (currentY + neededHeight > pageBottom) {
      device->newPage();
      currentY = pageTop;
    }
  };
  
  for (int b = 0; b < totalBlocks; ++b) {
    int startCol = b * bpl;
    int endCol = std::min(maxCols, (b + 1) * bpl);
    
    ensureVerticalSpace(hTitle + hSeq * 2 + int(10 * s));
    
    painter.setFont(blockHeaderFont);
    painter.setPen(Qt::black);
    painter.drawText(pageLeft, currentY + fmTitle.ascent(),
                     tr("Block %1 (Bases %2 - %3)").arg(b + 1).arg(startCol + 1).arg(endCol));
    currentY += hTitle;
    
    if (opt.includeRef && !referenceSeq.isEmpty()) {
      ensureVerticalSpace(hCoord + hSeq + (opt.includeOrfA ? 6 * hOrf : 0));
      
      painter.setFont(labelFont);
      painter.setPen(Qt::darkGreen);
      painter.drawText(pageLeft, currentY + hCoord + fmLabel.ascent(), isAutoReference ? "CONTIG:" : "REF:");
      
      painter.setFont(coordFont);
      painter.setPen(Qt::gray);
      for (int col = startCol; col < endCol && col < referenceSeq.length(); ++col) {
        int pos = col + 1;
        if (pos % 10 == 0 || pos == 1) {
          double x = pageLeft + leftMarginWidth + (col - startCol) * baseStepX;
          painter.drawText(x, currentY + fmCoord.ascent(), QString::number(pos));
        }
      }
      currentY += hCoord;
      
      painter.setFont(seqFont);
      for (int col = startCol; col < endCol && col < referenceSeq.length(); ++col) {
        double x = pageLeft + leftMarginWidth + (col - startCol) * baseStepX;
        QChar base = referenceSeq[col].toUpper();
        if (base == 'A') painter.setPen(Qt::green);
        else if (base == 'C') painter.setPen(Qt::blue);
        else if (base == 'G') painter.setPen(Qt::black);
        else if (base == 'T') painter.setPen(Qt::red);
        else painter.setPen(Qt::gray);
        if (base != '-' && base != ' ') {
          painter.drawText(x, currentY + fmSeq.ascent(), QString(base));
        }
      }
      currentY += hSeq;
      
      if (opt.includeOrfA) {
        painter.setFont(orfFont);
        for (int frame = 0; frame < 6; ++frame) {
          QString orfStr = GeneticCode::alignedFrameLine(referenceSeq, frame, translationTable);
          for (int col = startCol; col < endCol && col < orfStr.length(); ++col) {
            QChar aa = orfStr[col];
            if (aa != ' ') {
              double x = pageLeft + leftMarginWidth + (col - startCol) * baseStepX;
              if (aa == 'M') painter.setPen(Qt::darkGreen);
              else if (aa == '*') painter.setPen(Qt::red);
              else if (frame >= 3) painter.setPen(QColor(230, 81, 0));
              else painter.setPen(Qt::darkBlue);
              painter.drawText(x, currentY + fmOrf.ascent(), QString(aa));
            }
          }
          currentY += hOrf;
        }
      }
    }
    
    if (opt.includeConsensus && !consensusSeq.isEmpty()) {
      ensureVerticalSpace(hCoord + hSeq + (opt.includeOrfB ? 6 * hOrf : 0));
      
      painter.setFont(labelFont);
      painter.setPen(QColor(156, 39, 176));
      painter.drawText(pageLeft, currentY + hCoord + fmLabel.ascent(), "CONSENSUS:");
      
      painter.setFont(coordFont);
      painter.setPen(Qt::gray);
      for (int col = startCol; col < endCol && col < consensusSeq.length(); ++col) {
        int pos = col + 1;
        if (pos % 10 == 0 || pos == 1) {
          double x = pageLeft + leftMarginWidth + (col - startCol) * baseStepX;
          painter.drawText(x, currentY + fmCoord.ascent(), QString::number(pos));
        }
      }
      currentY += hCoord;
      
      painter.setFont(seqFont);
      for (int col = startCol; col < endCol && col < consensusSeq.length(); ++col) {
        double x = pageLeft + leftMarginWidth + (col - startCol) * baseStepX;
        QChar base = consensusSeq[col].toUpper();
        if (base == 'A') painter.setPen(Qt::green);
        else if (base == 'C') painter.setPen(Qt::blue);
        else if (base == 'G') painter.setPen(Qt::black);
        else if (base == 'T') painter.setPen(Qt::red);
        else if (base == '-') painter.setPen(Qt::gray);
        else painter.setPen(QColor(156, 39, 176));
        if (base != '-' && base != ' ') {
          painter.drawText(x, currentY + fmSeq.ascent(), QString(base));
        }
      }
      currentY += hSeq;
      
      if (opt.includeOrfB) {
        painter.setFont(orfFont);
        for (int frame = 0; frame < 6; ++frame) {
          QString orfStr = GeneticCode::alignedFrameLine(consensusSeq, frame, translationTable);
          for (int col = startCol; col < endCol && col < orfStr.length(); ++col) {
            QChar aa = orfStr[col];
            if (aa != ' ') {
              double x = pageLeft + leftMarginWidth + (col - startCol) * baseStepX;
              if (aa == 'M') painter.setPen(Qt::darkGreen);
              else if (aa == '*') painter.setPen(Qt::red);
              else if (frame >= 3) painter.setPen(QColor(230, 81, 0));
              else painter.setPen(Qt::darkBlue);
              painter.drawText(x, currentY + fmOrf.ascent(), QString(aa));
            }
          }
          currentY += hOrf;
        }
      }
    }
    
    currentY += int(6 * s);
    
    for (size_t t = 0; t < tracks.size(); ++t) {
      ensureVerticalSpace(singleTrackH);
      auto &track = tracks[t];
      Ab1Data dispData = Ab1Parser::getOrientedData(track.originalData, track.alignment.isReverseComplement);
      const QString &readAligned = track.alignment.alignedRead.isEmpty() ? dispData.sequence : track.alignment.alignedRead;
      
      painter.setFont(labelFont);
      painter.setPen(track.inContig ? Qt::darkBlue : Qt::red);
      QString rcMark = track.alignment.isReverseComplement ? " [RC]" : "";
      QRect nameRect(pageLeft, currentY, leftMarginWidth - int(8 * s), singleTrackH);
      painter.drawText(nameRect, Qt::TextWordWrap | Qt::AlignLeft | Qt::AlignTop, track.fileName + rcMark);
      
      int rawBaseIdx = 0;
      for (int col = 0; col < startCol && col < readAligned.length(); ++col) {
        if (readAligned[col] != '-') rawBaseIdx++;
      }
      
      painter.setFont(coordFont);
      painter.setPen(Qt::gray);
      int tempRawIdx = 0;
      for (int col = 0; col < startCol && col < readAligned.length(); ++col) {
        if (readAligned[col] != '-' && readAligned[col] != ' ') tempRawIdx++;
      }
      for (int col = startCol; col < endCol && col < readAligned.length(); ++col) {
        if (readAligned[col] != '-' && readAligned[col] != ' ') {
          tempRawIdx++;
          if (tempRawIdx % 10 == 0 || tempRawIdx == 1) {
            double x = pageLeft + leftMarginWidth + (col - startCol) * baseStepX;
            painter.drawText(x, currentY + fmCoord.ascent(), QString::number(tempRawIdx));
          }
        }
      }
      currentY += hCoord;
      
      const int blockRawStart = rawBaseIdx;
      painter.setFont(seqFont);
      for (int col = startCol; col < endCol && col < readAligned.length(); ++col) {
        double x = pageLeft + leftMarginWidth + (col - startCol) * baseStepX;
        QChar base = readAligned[col];
        QChar refC = (col < referenceSeq.length()) ? referenceSeq[col].toUpper() : '?';
        
        bool isMismatch = (base.isLetter() && base != '-' && base != ' ' && refC.isLetter() && refC != '?' && refC != '-' && base.toUpper() != refC);
        if (track.ph.hasHitAt(col)) {
          // Гетероплазмия — голубой фон; несовпадение с референсом в той же позиции — красная рамка.
          painter.fillRect(x - 1, currentY, baseStepX, hSeq, kPhMain);
          if (isMismatch) {
            painter.setPen(QPen(QColor(229, 57, 53), std::max(1.0, s)));
            painter.drawRect(QRectF(x - 1, currentY, baseStepX, hSeq));
          }
          painter.setPen(Qt::white);
        } else if (isMismatch) {
          painter.fillRect(x - 1, currentY, baseStepX, hSeq, QColor(229, 57, 53));
          painter.setPen(Qt::white);
        } else {
          if (base == 'A') painter.setPen(Qt::green);
          else if (base == 'C') painter.setPen(Qt::blue);
          else if (base == 'G') painter.setPen(Qt::black);
          else if (base == 'T') painter.setPen(Qt::red);
          else painter.setPen(Qt::gray);
        }
        if (base != '-' && base != ' ') {
          painter.drawText(x, currentY + fmSeq.ascent(), QString(base));
        }
        
        if (opt.includeQuality && base != '-' && rawBaseIdx < (int)dispData.qualityScores.size()) {
          int q = dispData.qualityScores[rawBaseIdx];
          QColor qCol = (q >= 30) ? QColor(76, 175, 80) : ((q >= 20) ? QColor(255, 193, 7) : QColor(244, 67, 54));
          painter.fillRect(x, currentY + hSeq + 1, std::max(1.0, baseStepX - 1), hBar, qCol);
        }
        if (base != '-') rawBaseIdx++;
      }
      currentY += hSeq + (opt.includeQuality ? (hBar + int(2 * s)) : 0);
      
      if (opt.includeTraces && !dispData.basePositions.empty()) {
        struct BasePt { double x; int col; };
        std::vector<BasePt> pts;
        for (int col = startCol; col < endCol && col < readAligned.length(); ++col) {
          if (readAligned[col] != '-') {
            pts.push_back({pageLeft + leftMarginWidth + (col - startCol) * baseStepX, col});
          }
        }
        
        int baseline = currentY + hTrace;
        int maxVal = std::max(1, traceMax[t]);
        double yFactor = (hTrace * 0.85) / maxVal;
        
        auto drawPrintTrace = [&](const std::vector<int> &trace, QColor col) {
          if (trace.empty() || pts.size() < 2) return;
          QPainterPath path;
          bool started = false;
          for (size_t bp = 0; bp + 1 < pts.size() && size_t(blockRawStart) + bp + 1 < dispData.basePositions.size(); ++bp) {
            int sStart = dispData.basePositions[blockRawStart + bp];
            int sEnd = dispData.basePositions[blockRawStart + bp + 1];
            if (sStart >= (int)trace.size()) continue;
            sEnd = std::min(sEnd, (int)trace.size() - 1);
            if (sStart >= sEnd) continue;
            
            for (int sample = sStart; sample <= sEnd; ++sample) {
              double t = double(sample - sStart) / (sEnd - sStart);
              double xPos = pts[bp].x + t * (pts[bp + 1].x - pts[bp].x);
              double yPos = baseline - std::min(trace[sample], maxVal) * yFactor;
              if (!started) { path.moveTo(xPos, yPos); started = true; }
              else path.lineTo(xPos, yPos);
            }
          }
          painter.setPen(QPen(col, std::max(1.0, 1.0 * s)));
          painter.drawPath(path);
        };
        
        drawPrintTrace(dispData.traceA, Qt::green);
        drawPrintTrace(dispData.traceC, Qt::blue);
        drawPrintTrace(dispData.traceG, Qt::black);
        drawPrintTrace(dispData.traceT, Qt::red);
        
        currentY += hTrace + int(4 * s);
      }
      
      currentY += int(8 * s);
    }

    currentY += int(15 * s);
  }
  return true;
}

void ContigWidget::applyTrimToTrack(AlignedTrack &tr, int trimLeftCount, int trimRightCount) {
  auto &q = tr.originalData.qualityScores;
  auto &seq = tr.originalData.sequence;
  auto &ploc = tr.originalData.basePositions;
  auto &tA = tr.originalData.traceA;
  auto &tC = tr.originalData.traceC;
  auto &tG = tr.originalData.traceG;
  auto &tT = tr.originalData.traceT;

  int n = seq.length();
  if (n == 0) return;

  int start = trimLeftCount;
  int end = n - 1 - trimRightCount;

  if (start > end || start >= n) {
    seq.clear(); q.clear(); ploc.clear(); tA.clear(); tC.clear(); tG.clear(); tT.clear();
    return;
  }

  int newLen = end - start + 1;
  int traceLen = 0;
  if (!tA.empty()) traceLen = std::min({(int)tA.size(), (int)tC.size(), (int)tG.size(), (int)tT.size()});

  int startSample = 0, endSample = traceLen;
  if (traceLen > 0 && !ploc.empty()) {
    if (start > 0 && start < (int)ploc.size()) startSample = (ploc[start - 1] + ploc[start]) / 2;
    if (end + 1 < (int)ploc.size()) endSample = (ploc[end] + ploc[end + 1]) / 2;
    startSample = std::clamp(startSample, 0, traceLen);
    endSample = std::clamp(endSample, startSample, traceLen);
  }

  seq = seq.mid(start, newLen);

  if (start < (int)q.size()) {
    int newQLen = std::min(newLen, (int)q.size() - start);
    q = std::vector<int>(q.begin() + start, q.begin() + start + newQLen);
  } else { q.clear(); }

  bool traceSliced = false;
  if (traceLen > 0 && startSample < endSample) {
    tA = std::vector<int>(tA.begin() + startSample, tA.begin() + endSample);
    tC = std::vector<int>(tC.begin() + startSample, tC.begin() + endSample);
    tG = std::vector<int>(tG.begin() + startSample, tG.begin() + endSample);
    tT = std::vector<int>(tT.begin() + startSample, tT.begin() + endSample);
    traceSliced = true;
  }

  if (start < (int)ploc.size()) {
    int newPLen = std::min(newLen, (int)ploc.size() - start);
    ploc = std::vector<int>(ploc.begin() + start, ploc.begin() + start + newPLen);
    if (traceSliced) for (auto &p : ploc) { p -= startSample; if (p < 0) p = 0; }
  } else { ploc.clear(); }
}

// Обрезка треков с номера first (без шага отмены и перевыравнивания).
ContigWidget::TrimReport ContigWidget::trimTracks(const Trimming::Settings &st, size_t first) {
  TrimReport rep;
  for (size_t t = first; t < tracks.size(); ++t) {
    AlignedTrack &tr = tracks[t];
    const auto &q = tr.originalData.qualityScores;
    const int n = tr.originalData.sequence.length();
    if (n == 0 || q.empty()) continue;   // без качества не обрезаем
    ++rep.withQuality;
    const Trimming::Kept kept = Trimming::keptRange(q, n, st);
    if (kept.begin <= 0 && kept.end >= n) continue;
    if (st.minLength > 0 && kept.length() < st.minLength) { rep.tooShort << tr.fileName; continue; }
    applyTrimToTrack(tr, kept.begin, n - kept.end);
    clearTrackAlignment(tr);
    ++rep.trimmed;
  }
  return rep;
}

QString ContigWidget::trimReportText(const TrimReport &rep, const Trimming::Settings &st) {
  QString how = st.mode == Trimming::Settings::Mott ? tr("Mott, error limit %1").arg(st.errorLimit)
                                                     : tr("Phred < %1").arg(st.minPhred);
  QString msg = tr("Quality trimming (%1): %2 of %3 reads trimmed").arg(how).arg(rep.trimmed).arg(rep.withQuality);
  if (!rep.tooShort.isEmpty())
    msg += tr("; kept whole (would be shorter than %1 bases): %2").arg(st.minLength).arg(rep.tooShort.join(", "));
  return msg;
}

void ContigWidget::trimReadsWith(const Trimming::Settings &st) {
  abortAlignment();
  pushUndoState();
  const TrimReport rep = trimTracks(st, 0);
  calculateConsensusAndSNPs();
  updateLayoutGeometry();
  update();
  emit trimReport(trimReportText(rep, st));
  suppressUndo = true; runAlignment(); suppressUndo = false;
}

void ContigWidget::trimReads() { trimReadsWith(trimSettings); }

// Прежний вызов (--trim-quality): правило порога без ограничения длины.
void ContigWidget::trimLowQualityEnds(int minPhred) {
  Trimming::Settings st;
  st.mode = Trimming::Settings::Threshold;
  st.minPhred = minPhred;
  st.minLength = 0;
  trimReadsWith(st);
}

// Строка выравнивания относится к прежним данным рида. Очищаем её сразу: если пользователь отменит
// перевыравнивание, буквы, качество и трасса не разойдутся (невыровненный рид не голосует в консенсусе).
void ContigWidget::clearTrackAlignment(AlignedTrack &tr) {
  tr.alignment.alignedRead.clear();
  tr.alignment.alignedRef.clear();
}

int ContigWidget::findFuzzyMatch(const QString& text, const QString& pattern, int maxMismatches) {
  if (pattern.isEmpty() || text.length() < pattern.length()) return -1;
  for (int i = 0; i <= text.length() - pattern.length(); ++i) {
    int mismatches = 0;
    for (int j = 0; j < pattern.length(); ++j) {
      if (text[i+j].toUpper() != pattern[j].toUpper()) mismatches++;
      if (mismatches > maxMismatches) break;
    }
    if (mismatches <= maxMismatches) return i;
  }
  return -1;
}

void ContigWidget::trimVectors() {
  abortAlignment();
  pushUndoState();
  // Праймеры, показанные в библиотеке (шаг 6.7), вместо четырёх, прежде зашитых в код.
  struct VectorSeq { QString name; QString seq; };
  std::vector<VectorSeq> VECTORS;
  for (const Primer &p : primerLibrary) if (p.show && p.seq.size() >= 12) VECTORS.push_back({p.name, p.seq});
  
  for (auto &tr : tracks) {
    QString seq = tr.originalData.sequence;
    if (seq.length() < 20) continue;
    int trimLeft = 0, trimRight = 0, searchWindow = std::min(150, (int)seq.length());
    QString head = seq.left(searchWindow), tail = seq.right(searchWindow);
    
    for (const auto& v : VECTORS) {
      int allowance = v.seq.length() / 8;
      int idx = findFuzzyMatch(head, v.seq, allowance);
      if (idx != -1) trimLeft = std::max(trimLeft, idx + (int)v.seq.length());
      
      QString rcVec = Ab1Parser::reverseComplement(v.seq);
      idx = findFuzzyMatch(head, rcVec, allowance);
      if (idx != -1) trimLeft = std::max(trimLeft, idx + (int)rcVec.length());
      
      idx = findFuzzyMatch(tail, v.seq, allowance);
      if (idx != -1) trimRight = std::max(trimRight, (int)tail.length() - idx);
      
      idx = findFuzzyMatch(tail, rcVec, allowance);
      if (idx != -1) trimRight = std::max(trimRight, (int)tail.length() - idx);
    }
    
    if (trimLeft > 0 || trimRight > 0) {
      if (trimLeft + trimRight >= seq.length()) { trimLeft = seq.length(); trimRight = 0; }
      applyTrimToTrack(tr, trimLeft, trimRight);
      clearTrackAlignment(tr);
    }
  }
  calculateConsensusAndSNPs();
  updateLayoutGeometry();
  update();
  suppressUndo = true; runAlignment(); suppressUndo = false;
}

bool ContigWidget::saveProject(const QString &filePath, int compressionLevel, QString *error) {
  auto fail = [error](const QString &why) { if (error) *error = why; return false; };
  QJsonObject root;
  root["version"] = "1.0";
  root["format"] = "ChromaZ";
  root["referenceSeq"] = referenceSeq;
  root["consensusSeq"] = consensusSeq;
  if (!referenceFeatures.empty()) {   // необязательные поля: аннотации пользовательского референса
    QJsonArray feats;
    for (const SeqFeature &f : referenceFeatures) feats.append(SeqFeatures::toJson(f));
    root["referenceFeatures"] = feats;
  }
  if (referenceCircular) root["referenceCircular"] = true;
  root["isAutoReference"] = isAutoReference;
  root["minIdentityThreshold"] = minIdentityThreshold;
  root["useIupacConsensus"] = useIupacConsensus;
  root["consensusMode"] = consensusMode == ConsensusMode::QualityWeighted ? "quality" : "majority";
  root["translationTable"] = translationTable;
  root["currentAlgorithm"] = static_cast<int>(currentAlgorithm);
  root["minimap2Preset"] = minimap2Preset;   // необязательное поле
  root["autoRCEnabled"] = autoRCEnabled;
  root["showOrfA"] = showOrfA;
  root["showOrfB"] = showOrfB;
  root["scaleX"] = scaleX;
  root["scaleY"] = scaleY;
  root["trackHeight"] = trackHeight;
  root["leftMarginWidth"] = leftMarginWidth;
  if (!bookmarks.empty()) {   // необязательное поле: закладки
    QJsonArray bm;
    for (const Bookmark &b : bookmarks) {
      QJsonObject o;
      o["refPos"] = b.refPos;
      o["refEnd"] = b.refEnd;
      o["col"] = b.col;
      o["length"] = b.length;
      o["note"] = b.note;
      bm.append(o);
    }
    root["bookmarks"] = bm;
  }
  if (!consensusOverrides.empty()) {   // необязательное поле: ручные правки консенсуса
    QJsonObject ov;
    for (const auto &[col, ch] : consensusOverrides) ov[QString::number(col)] = QString(ch);
    root["consensusOverrides"] = ov;
  }

  QJsonArray tracksArray;
  for (const auto &tr : tracks) {
    QJsonObject trObj;
    trObj["filePath"] = tr.filePath;
    trObj["fileName"] = tr.fileName;
    trObj["inContig"] = tr.inContig;
    trObj["overrideRC"] = tr.overrideRC;
    if (tr.placedUnaligned) trObj["placedUnaligned"] = true;   // необязательные поля
    if (tr.clippedBeyondReference > 0) trObj["clippedBases"] = tr.clippedBeyondReference;

    QJsonObject ab1Obj;
    ab1Obj["sequence"] = tr.originalData.sequence;
    ab1Obj["isValid"] = tr.originalData.isValid;
    
    auto vecToJson = [](const std::vector<int> &vec) {
      QJsonArray arr;
      for (int v : vec) arr.append(v);
      return arr;
    };
    
    ab1Obj["traceA"] = vecToJson(tr.originalData.traceA);
    ab1Obj["traceC"] = vecToJson(tr.originalData.traceC);
    ab1Obj["traceG"] = vecToJson(tr.originalData.traceG);
    ab1Obj["traceT"] = vecToJson(tr.originalData.traceT);
    ab1Obj["basePositions"] = vecToJson(tr.originalData.basePositions);
    ab1Obj["qualityScores"] = vecToJson(tr.originalData.qualityScores);
    trObj["originalData"] = ab1Obj;
    
    QJsonObject algObj = trObj["alignment"].toObject();
    // Строку референса пишем, только если она соответствует строке рида: иначе прежние
    // версии ChromaZ отказались бы открывать проект.
    const bool refMatchesRead = tr.alignment.alignedRef.size() == tr.alignment.alignedRead.size();
    algObj["alignedRef"] = refMatchesRead ? tr.alignment.alignedRef : QString();
    algObj["alignedRead"] = tr.alignment.alignedRead;
    algObj["score"] = tr.alignment.score;
    algObj["identity"] = tr.alignment.identity;
    algObj["isReverseComplement"] = tr.alignment.isReverseComplement;
    trObj["alignment"] = algObj;
    
    tracksArray.append(trObj);
  }
  root["tracks"] = tracksArray;

  // QSaveFile пишет во временный файл и подменяет целевой только при успехе: сбой посреди записи
  // не повредит уже существующий проект.
  QSaveFile file(filePath);
  if (!file.open(QIODevice::WriteOnly)) return fail(tr("The file could not be opened for writing: %1").arg(file.errorString()));

  const QByteArray json = QJsonDocument(root).toJson(QJsonDocument::Compact);
  if (static_cast<quint64>(json.size()) > ProjectIO::MaxUncompressedProjectBytes) {
    file.cancelWriting();
    return fail(tr("The project is too large to save: %1 MB of data, the limit is %2 MB. "
                        "Remove some reads (for example, those not included in the contig) and try again.")
                  .arg(json.size() / (1024.0 * 1024.0), 0, 'f', 0)
                  .arg(ProjectIO::MaxUncompressedProjectBytes / (1024 * 1024)));
  }
  const QByteArray packed = ProjectIO::pack(json, std::clamp(compressionLevel, 0, 9));
  if (packed.isEmpty() || packed.size() > ProjectIO::MaxProjectFileBytes) {
    file.cancelWriting();
    return fail(tr("The project data could not be compressed within the size limit."));
  }
  if (file.write(packed) != packed.size()) {
    const QString why = file.errorString();
    file.cancelWriting();
    return fail(tr("Writing failed: %1").arg(why));
  }
  // Флаг "изменено" здесь не сбрасывается: так сохраняется и автосохранение сессии.
  // Сбрасывает его MainWindow после явного сохранения пользователем.
  if (!file.commit()) return fail(tr("The file could not be saved: %1").arg(file.errorString()));
  return true;
}

bool ContigWidget::loadProject(const QString &filePath) {
  QFile file(filePath);
  if (!file.open(QIODevice::ReadOnly)) return false;
  
  // Check the on-disk size before readAll(), so an arbitrary huge file is not
  // loaded into memory. Do not interrupt the current alignment yet.
  const qint64 fileSize = file.size();
  if (fileSize <= 0 || fileSize > ProjectIO::MaxProjectFileBytes) return false;
  
  const QByteArray raw = file.readAll();
  if (file.error() != QFileDevice::NoError || raw.size() != fileSize)
    return false;
  
  const QByteArray json = ProjectIO::unpack(raw);
  if (json.isEmpty()) return false;
  
  QJsonParseError parseError;
  const QJsonDocument doc = QJsonDocument::fromJson(json, &parseError);
  if (parseError.error != QJsonParseError::NoError || !doc.isObject())
    return false;
  
  const QJsonObject root = doc.object();
  if (root.value("format").toString() != "ChromaZ" ||
      !root.value("tracks").isArray()) {
      return false;
  }
  
  // Resource limits for individual structures, in addition to the file limits.
  constexpr int MaxTracks = 10000;
  constexpr int MaxSequenceLength = 10000000;
  constexpr int MaxAlignmentLength = 20000000;
  constexpr qsizetype MaxVectorItems = 5000000;
  constexpr quint64 MaxTotalVectorItems = 20000000;
  quint64 totalVectorItems = 0;
  
  const QJsonArray tracksArray = root.value("tracks").toArray();
  if (tracksArray.size() > MaxTracks) return false;
  
  // These readers distinguish a missing optional field from a field with the
  // wrong JSON type. Missing fields retain defaults for backward compatibility.
  auto readString = [](const QJsonObject &obj, const QString &key,
                       const QString &fallback, QString &out) -> bool {
                         if (!obj.contains(key)) {
                           out = fallback;
                           return true;
                         }
                         const QJsonValue value = obj.value(key);
                         if (!value.isString()) return false;
                         out = value.toString();
                         return true;
                       };
  
  auto readBool = [](const QJsonObject &obj, const QString &key,
                     bool fallback, bool &out) -> bool {
                       if (!obj.contains(key)) {
                         out = fallback;
                         return true;
                       }
                       const QJsonValue value = obj.value(key);
                       if (!value.isBool()) return false;
                       out = value.toBool();
                       return true;
                     };
  
  auto readNumber = [](const QJsonObject &obj, const QString &key,
                       double fallback, double &out) -> bool {
                         if (!obj.contains(key)) {
                           out = fallback;
                           return true;
                         }
                         const QJsonValue value = obj.value(key);
                         if (!value.isDouble()) return false;
                         const double number = value.toDouble();
                         if (!std::isfinite(number) || std::abs(number) > 1.0e12) return false;
                         out = number;
                         return true;
                       };
  
  auto readInt = [](const QJsonObject &obj, const QString &key,
                    int fallback, int &out) -> bool {
                      if (!obj.contains(key)) {
                        out = fallback;
                        return true;
                      }
                      const QJsonValue value = obj.value(key);
                      if (!value.isDouble()) return false;
                      const double number = value.toDouble();
                      if (!std::isfinite(number) || std::floor(number) != number ||
                          number < static_cast<double>(std::numeric_limits<int>::min()) ||
                          number > static_cast<double>(std::numeric_limits<int>::max())) {
                        return false;
                      }
                      out = static_cast<int>(number);
                      return true;
                    };
  
  auto readIntArray = [MaxVectorItems, MaxTotalVectorItems,
                       &totalVectorItems](const QJsonObject &obj,
                                          const QString &key,
                                          std::vector<int> &out) -> bool {
                                            out.clear();
                                            if (!obj.contains(key)) return true;
                                            const QJsonValue value = obj.value(key);
                                            if (!value.isArray()) return false;
                                            
                                            const QJsonArray array = value.toArray();
                                            if (array.size() > MaxVectorItems) return false;
                                            const quint64 count = static_cast<quint64>(array.size());
                                            if (count > MaxTotalVectorItems - totalVectorItems) return false;
                                            totalVectorItems += count;
                                            out.reserve(static_cast<size_t>(array.size()));
                                            
                                            for (const QJsonValue &item : array) {
                                              if (!item.isDouble()) return false;
                                              const double number = item.toDouble();
                                              if (!std::isfinite(number) || std::floor(number) != number ||
                                                  number < 0.0 ||
                                                  number > static_cast<double>(std::numeric_limits<int>::max())) {
                                                return false;
                                              }
                                              out.push_back(static_cast<int>(number));
                                            }
                                            return true;
                                          };
  
  // Parse all global state into temporary variables. The live workspace is not
  // changed unless the entire project passes validation.
  QString newReferenceSeq;
  QString newConsensusSeq;
  bool newIsAutoReference = false;
  bool newUseIupacConsensus = false;
  bool newAutoRCEnabled = true;
  bool newShowOrfA = true;
  bool newShowOrfB = true;
  double savedThreshold = 45.0;
  double savedScaleX = 14.0;
  double savedScaleY = 0.05;
  int savedTranslationTable = 0;
  int savedAlgorithm = 0;
  int savedTrackHeight = 120;
  int savedLeftMarginWidth = 220;
  QString savedPreset = minimap2Preset;   // необязательное поле: пресет minimap2
  // Необязательное поле: режим консенсуса. В проектах без него консенсус строился большинством.
  QString savedConsensusMode = QStringLiteral("majority");
  std::vector<SeqFeature> newFeatures;   // необязательное поле: аннотации референса
  bool newCircular = false;

  if (!readString(root, "minimap2Preset", minimap2Preset, savedPreset) ||
      !readString(root, "consensusMode", QStringLiteral("majority"), savedConsensusMode) ||
      !readString(root, "referenceSeq", QString(), newReferenceSeq) ||
      !readString(root, "consensusSeq", QString(), newConsensusSeq) ||
      !readBool(root, "isAutoReference", false, newIsAutoReference) ||
      !readBool(root, "useIupacConsensus", false, newUseIupacConsensus) ||
      !readBool(root, "autoRCEnabled", true, newAutoRCEnabled) ||
      !readBool(root, "showOrfA", true, newShowOrfA) ||
      !readBool(root, "showOrfB", true, newShowOrfB) ||
      !readNumber(root, "minIdentityThreshold", 45.0, savedThreshold) ||
      !readNumber(root, "scaleX", 14.0, savedScaleX) ||
      !readNumber(root, "scaleY", 0.05, savedScaleY) ||
      !readInt(root, "translationTable", 0, savedTranslationTable) ||
      !readInt(root, "currentAlgorithm", 0, savedAlgorithm) ||
      !readInt(root, "trackHeight", 120, savedTrackHeight) ||
      !readInt(root, "leftMarginWidth", 220, savedLeftMarginWidth)) {
      return false;
  }
  
  // Необязательное поле: ручные правки консенсуса {"колонка": "символ"}. Неверные записи пропускаются.
  std::map<int, QChar> newOverrides;
  if (root.contains("consensusOverrides")) {
    const QJsonValue ovValue = root.value("consensusOverrides");
    if (!ovValue.isObject()) return false;
    const QJsonObject ov = ovValue.toObject();
    for (auto it = ov.begin(); it != ov.end(); ++it) {
      bool ok = false;
      const int col = it.key().toInt(&ok);
      const QString ch = it.value().toString().toUpper();
      if (!ok || col < 0 || col >= MaxAlignmentLength || ch.size() != 1 ||
          !QStringLiteral("ACGTN-").contains(ch[0])) continue;
      newOverrides[col] = ch[0];
    }
  }

  // Необязательное поле: закладки (не больше 10 000; неверные записи — ошибка проекта).
  std::vector<Bookmark> newBookmarks;
  if (root.contains("bookmarks")) {
    const QJsonValue bv = root.value("bookmarks");
    if (!bv.isArray() || bv.toArray().size() > 10000) return false;
    for (const QJsonValue &v : bv.toArray()) {
      if (!v.isObject()) return false;
      const QJsonObject o = v.toObject();
      Bookmark b;
      b.refPos = o.value("refPos").toInt(-1);
      b.refEnd = o.value("refEnd").toInt(-1);
      b.col = o.value("col").toInt(-1);
      b.length = o.value("length").toInt(1);
      b.note = o.value("note").toString().left(10000);
      if (b.col < 0 || b.col >= MaxAlignmentLength || b.length < 1 || b.length > MaxAlignmentLength ||
          (b.refPos >= 0 && b.refEnd < b.refPos)) return false;
      newBookmarks.push_back(std::move(b));
    }
  }

  std::vector<AlignedTrack> newTracks;
  newTracks.reserve(static_cast<size_t>(tracksArray.size()));
  
  for (const QJsonValue &value : tracksArray) {
    if (!value.isObject()) return false;
    const QJsonObject trackObject = value.toObject();
    
    const QJsonValue originalValue = trackObject.value("originalData");
    if (!originalValue.isObject()) return false;
    const QJsonObject ab1Object = originalValue.toObject();
    
    // A sequence is required; optional arrays may be absent in older projects.
    const QJsonValue sequenceValue = ab1Object.value("sequence");
    if (!sequenceValue.isString()) return false;
    
    AlignedTrack track;
    if (!readString(trackObject, "filePath", QString(), track.filePath) ||
        !readString(trackObject, "fileName", QString(), track.fileName) ||
        !readBool(trackObject, "inContig", true, track.inContig) ||
        !readBool(trackObject, "overrideRC", false, track.overrideRC) ||
        !readBool(trackObject, "placedUnaligned", false, track.placedUnaligned) ||
        !readInt(trackObject, "clippedBases", 0, track.clippedBeyondReference) ||
        !readBool(ab1Object, "isValid", true, track.originalData.isValid)) {
        return false;
    }
    
    track.originalData.sequence = sequenceValue.toString();
    if (track.originalData.sequence.size() > MaxSequenceLength) return false;
    
    if (!readIntArray(ab1Object, "traceA", track.originalData.traceA) ||
        !readIntArray(ab1Object, "traceC", track.originalData.traceC) ||
        !readIntArray(ab1Object, "traceG", track.originalData.traceG) ||
        !readIntArray(ab1Object, "traceT", track.originalData.traceT) ||
        !readIntArray(ab1Object, "basePositions", track.originalData.basePositions) ||
        !readIntArray(ab1Object, "qualityScores", track.originalData.qualityScores)) {
        return false;
    }
    
    QJsonObject alignmentObject;
    const QJsonValue alignmentValue = trackObject.value("alignment");
    if (!alignmentValue.isUndefined()) {
      if (!alignmentValue.isObject()) return false;
      alignmentObject = alignmentValue.toObject();
    }
    
    if (!readString(alignmentObject, "alignedRef", QString(), track.alignment.alignedRef) ||
        !readString(alignmentObject, "alignedRead", QString(), track.alignment.alignedRead) ||
        !readInt(alignmentObject, "score", 0, track.alignment.score) ||
        !readNumber(alignmentObject, "identity", 0.0, track.alignment.identity) ||
        !readBool(alignmentObject, "isReverseComplement", false,
                  track.alignment.isReverseComplement)) {
      return false;
    }
    
    if (!std::isfinite(track.alignment.identity) ||
        track.alignment.identity < 0.0 || track.alignment.identity > 100.0 ||
        track.alignment.alignedRef.size() > MaxAlignmentLength ||
        track.alignment.alignedRead.size() > MaxAlignmentLength) {
      return false;
    }
    // Копия референса у трека нужна только для сохранения. После удаления гэпа в строке рида
    // её длина расходится со строкой рида — такой проект всё равно открываем, а копию отбрасываем.
    if (!track.alignment.alignedRef.isEmpty() &&
        !track.alignment.alignedRead.isEmpty() &&
        track.alignment.alignedRef.size() != track.alignment.alignedRead.size()) {
      track.alignment.alignedRef.clear();
    }
    
    newTracks.push_back(std::move(track));
  }
  
  // Аннотации референса: не больше 10 000 признаков и 100 частей у признака, части — в пределах
  // референса (без гэпов). У автоматического контига аннотаций нет.
  if (root.contains("referenceFeatures")) {
    const QJsonValue fv = root.value("referenceFeatures");
    if (!fv.isArray()) return false;
    const QJsonArray fa = fv.toArray();
    if (fa.size() > SeqFeatures::kMaxFeatures) return false;
    int refBases = 0;
    for (QChar c : newReferenceSeq) if (c != QLatin1Char('-') && c != QLatin1Char(' ')) ++refBases;
    for (const QJsonValue &v : fa) {
      SeqFeature f;
      if (!v.isObject() || !SeqFeatures::fromJson(v.toObject(), f) || !SeqFeatures::fitsLength(f, refBases)) return false;
      newFeatures.push_back(std::move(f));
    }
  }
  if (!readBool(root, "referenceCircular", false, newCircular)) return false;
  if (newIsAutoReference) { newFeatures.clear(); newCircular = false; }

  // Everything is parsed and validated. Only now cancel background work and
  // commit the new project, leaving the old workspace intact on any failure.
  abortAlignment();
  referenceSeq = std::move(newReferenceSeq);
  consensusSeq = std::move(newConsensusSeq);
  referenceFeatures = std::move(newFeatures);
  referenceCircular = newCircular;
  layoutFeatures();
  isAutoReference = newIsAutoReference;
  minIdentityThreshold = std::clamp(savedThreshold, 0.0, 100.0);
  useIupacConsensus = newUseIupacConsensus;
  consensusMode = savedConsensusMode == QLatin1String("quality") ? ConsensusMode::QualityWeighted : ConsensusMode::Majority;
  translationTable = std::clamp(savedTranslationTable, 0, 2);
  currentAlgorithm = static_cast<AlignmentAlgorithm>(std::clamp(savedAlgorithm, 0, kAlgorithmCount - 1));
  if (Minimap2::isValidPreset(savedPreset)) minimap2Preset = savedPreset;
  autoRCEnabled = newAutoRCEnabled;
  showOrfA = newShowOrfA;
  showOrfB = newShowOrfB;
  rebuildHeaderLayout();
  scaleX = std::clamp(savedScaleX, 2.0, 100.0);
  scaleY = std::clamp(savedScaleY, 0.001, 10.0);
  trackHeight = std::clamp(savedTrackHeight, 60, 1000);
  manualTrackHeight = true;     // высота из проекта сохраняется при перевыравнивании
  leftMarginWidth = std::clamp(savedLeftMarginWidth, 80, 800);
  tracks = std::move(newTracks);
  for (auto &tr : tracks) tr.uid = nextTrackUid++;
  consensusOverrides = std::move(newOverrides);
  bookmarks = std::move(newBookmarks);
  currentBookmark = -1;
  emit bookmarksChanged();
  
  snpColumns.clear();
  currentSnpIdx = -1;
  selTrack = SEL_NONE;
  selStartCol = -1;
  selEndCol = -1;
  isSelecting = false;
  dragSourceTrackIdx = -2;
  hoverCol = -1;
  searchMatches.clear();
  currentMatchIdx = -1;
  lastSearchQuery.clear();
  undoStack.clear();
  redoStack.clear();
  
  calculateConsensusAndSNPs();
  fitToWindowHeight();
  updateLayoutGeometry();
  update();

  emit autoRCChanged(autoRCEnabled);
  emit showOrfAChanged(showOrfA);
  emit showOrfBChanged(showOrfB);
  emit consensusIupacChanged(useIupacConsensus);
  emit consensusModeChanged(static_cast<int>(consensusMode));
  emit referenceFeaturesChanged(!referenceFeatures.empty());
  emit alignmentAlgorithmChanged(static_cast<int>(currentAlgorithm));
  emit minimap2PresetChanged(minimap2Preset);
  emit translationTableChanged(translationTable);
  emit minIdentityThresholdChanged(minIdentityThreshold);
  updateUserReferenceState();
  setModified(false);
  emit projectLoaded(filePath);
  return true;
}

void ContigWidget::findSequence(const QString &query, bool forward) {
  const QString qClean = SeqSearch::cleanQuery(query, searchOpts.protein);
  if (qClean.isEmpty()) {
    searchMatches.clear(); currentMatchIdx = -1; lastSearchQuery.clear(); selTrack = SEL_NONE; update();
    emit searchProgress(0, 0);
    return;
  }
  if (qClean != lastSearchQuery || searchMatches.empty()) {
    lastSearchQuery = qClean; searchMatches.clear(); currentMatchIdx = -1;
    // Поиск по строке без гэпов с картой «основание → колонка»: запрос, пересекающий колонку-гэп
    // (вставку в другом риде), тоже находится. Совпадение — от колонки первого до колонки
    // последнего основания. ДНК — запрос и его обратный комплемент; белок — шесть рамок
    // референса и консенсуса.
    auto searchRow = [&](int trackId, const QString &row) {
      SeqCoords sc;
      sc.build(row);
      const std::vector<SeqSearch::Hit> hits = searchOpts.protein
          ? SeqSearch::findProtein(sc.ungapped, qClean, translationTable, searchOpts.mismatches)
          : SeqSearch::findDna(sc.ungapped, qClean, searchOpts);
      for (const SeqSearch::Hit &h : hits) {
        const int c0 = sc.colOf(h.start + 1), c1 = sc.colOf(h.start + h.length);
        if (c0 >= 0 && c1 >= c0) searchMatches.push_back({trackId, c0, c1 - c0 + 1});
      }
    };
    searchRow(SEL_REF, referenceSeq);
    searchRow(SEL_CONSENSUS, consensusSeq);
    if (!searchOpts.protein)
      for (size_t t = 0; t < tracks.size(); ++t) {
        const QString &read = tracks[t].alignment.alignedRead.isEmpty() ? tracks[t].originalData.sequence : tracks[t].alignment.alignedRead;
        searchRow(static_cast<int>(t), read);
      }
  }
  if (searchMatches.empty()) { currentMatchIdx = -1; selTrack = SEL_NONE; update(); emit searchProgress(0, 0); return; }
  
  if (forward) currentMatchIdx = (currentMatchIdx + 1) % searchMatches.size();
  else currentMatchIdx = (currentMatchIdx - 1 + searchMatches.size()) % searchMatches.size();
  
  auto match = searchMatches[currentMatchIdx];
  selTrack = match.trackId; selStartCol = match.startCol; selEndCol = match.startCol + match.length - 1;
  
  const QWidget *w = this;
  while (w) {
    const QScrollArea *sa = qobject_cast<const QScrollArea*>(w);
    if (sa) {
      if (sa->horizontalScrollBar()) sa->horizontalScrollBar()->setValue(leftMarginWidth + match.startCol * scaleX - sa->viewport()->width() / 2);
      if (sa->verticalScrollBar()) {
        int targetY = 0;
        if (const HeaderRow *row = headerRowFor(match.trackId)) targetY = row->y + 10;   // референс, консенсус
        else if (match.trackId >= 0 && match.trackId < (int)tracks.size()) targetY = getTrackY(match.trackId);
        sa->verticalScrollBar()->setValue(targetY - sa->viewport()->height() / 2);
      }
      break;
    }
    w = w->parentWidget();
  }
  update();
  emit searchProgress(currentMatchIdx + 1, static_cast<int>(searchMatches.size()));
}

void ContigWidget::calculateConsensusAndSNPs() {
  // Голосуют только выровненные риды контига: невыровненный рид лежит с колонки 0 и
  // испортил бы консенсус «сырой» последовательностью.
  std::vector<QString> rows;
  std::vector<std::vector<int>> quals;
  rows.reserve(tracks.size());
  quals.reserve(tracks.size());
  for (const auto &tr : tracks) {
    if (!tr.inContig || tr.alignment.alignedRead.isEmpty()) continue;
    rows.push_back(tr.alignment.alignedRead);
    quals.push_back(columnQualities(tr.alignment.alignedRead, tr.originalData.qualityScores, tr.alignment.isReverseComplement));
  }
  ConsensusResult r = buildConsensus(rows, quals, getMaxCols(), useIupacConsensus, consensusMode);
  consensusSeq = std::move(r.consensus);
  consensusQual = std::move(r.quality);
  for (const auto &[col, ch] : consensusOverrides) {
    if (col < 0 || col >= consensusSeq.length()) continue;
    if (consensusSeq[col] != ch && col < static_cast<int>(consensusQual.size())) consensusQual[static_cast<size_t>(col)] = 0;   // ручная правка — качество неизвестно
    consensusSeq[col] = ch;
  }
  snpColumns = std::move(r.snpColumns);
  currentSnpIdx = -1;
  computeColumnStats();
  computeHeteroplasmy();
  refreshPrimerSites();
  refreshOrfs();
  resolveBookmarks();
  emit consensusUpdated();
}

// ---------- точечная гетероплазмия (метод PHFinder, см. heteroplasmy.h) ----------

bool TrackHeteroplasmy::hasHitAt(int column) const {
  auto it = std::lower_bound(hits.begin(), hits.end(), column, [](const Hit &h, int c) { return h.column < c; });
  return it != hits.end() && it->column == column;
}

// Дополнение к подписи трека: число попаданий или почему рид не анализировался.
static QString phLabelSuffix(const TrackHeteroplasmy &ph) {
  switch (ph.state) {
  case TrackHeteroplasmy::Analysed: return ContigWidget::tr(" · PH: %1").arg(ph.hits.size());
  case TrackHeteroplasmy::LowQuality: return ContigWidget::tr(" · PH: low Q (%1)").arg(qRound(ph.meanQuality));
  case TrackHeteroplasmy::OutsideRegion: return ContigWidget::tr(" · PH: outside region");
  case TrackHeteroplasmy::NoTrace: return ContigWidget::tr(" · PH: no trace");
  case TrackHeteroplasmy::NotAligned: return ContigWidget::tr(" · PH: not aligned");
  case TrackHeteroplasmy::NotInContig:
  case TrackHeteroplasmy::Off: break;
  }
  return QString();
}

std::vector<TrackHeteroplasmy> ContigWidget::detectHeteroplasmyAll() const {
  std::vector<TrackHeteroplasmy> out(tracks.size());
  // Позиция референса без гэпов (с 1) для каждой колонки: колонка-вставка наследует позицию
  // предыдущего основания референса, колонки левее референса — 0.
  const SeqCoords &rc = refCoords();
  const bool limited = phRegionStart > 0 || phRegionEnd > 0;
  const int regionFrom = phRegionStart > 0 ? phRegionStart : 1;
  const int regionTo = phRegionEnd > 0 ? phRegionEnd : std::numeric_limits<int>::max();

  for (size_t t = 0; t < tracks.size(); ++t) {
    const AlignedTrack &tr = tracks[t];
    TrackHeteroplasmy &res = out[t];
    // Риды ниже линии контига выровнены плохо: их не анализируем, как и в консенсусе.
    if (!tr.inContig) { res.state = TrackHeteroplasmy::NotInContig; continue; }
    const QString &read = tr.alignment.alignedRead;
    if (read.isEmpty()) { res.state = TrackHeteroplasmy::NotAligned; continue; }
    const Ab1Data &raw = tr.originalData;
    if (raw.basePositions.empty() ||
        (raw.traceA.empty() && raw.traceC.empty() && raw.traceG.empty() && raw.traceT.empty())) {
      res.state = TrackHeteroplasmy::NoTrace;
      continue;
    }
    const Ab1Data od = Ab1Parser::getOrientedData(raw, tr.alignment.isReverseComplement);
    // Каждый символ строки выравнивания, кроме '-', — основание рида (пробел — удалённое основание).
    std::vector<int> colOfBase;
    colOfBase.reserve(od.basePositions.size());
    for (int c = 0; c < read.length(); ++c) if (read[c] != '-') colOfBase.push_back(c);
    const int nBases = std::min(static_cast<int>(colOfBase.size()), static_cast<int>(od.basePositions.size()));
    int first = 0, last = nBases - 1;
    if (limited) {
      first = nBases; last = -1;
      for (int b = 0; b < nBases; ++b) {
        const int rp = rc.posAt(colOfBase[static_cast<size_t>(b)]);
        if (rp >= regionFrom && rp <= regionTo) { first = std::min(first, b); last = b; }
      }
    }
    const PhTrackResult r = detectPointHeteroplasmy(od, first, last, phParams);
    res.meanQuality = r.meanQuality;
    switch (r.status) {
    case PhTrackResult::NoTrace: res.state = TrackHeteroplasmy::NoTrace; break;
    case PhTrackResult::OutsideRange: res.state = TrackHeteroplasmy::OutsideRegion; break;
    case PhTrackResult::LowQuality: res.state = TrackHeteroplasmy::LowQuality; break;
    case PhTrackResult::Analysed: res.state = TrackHeteroplasmy::Analysed; break;
    }
    for (const PhCall &call : r.calls) {
      if (call.baseIndex < 0 || call.baseIndex >= nBases) continue;
      const int col = colOfBase[static_cast<size_t>(call.baseIndex)];
      if (read[col] == ' ') continue;   // удалённое основание кандидатом не является
      res.hits.push_back({col, rc.posAt(col), call});
    }
  }
  return out;
}

void ContigWidget::computeHeteroplasmy() {
  phColumns.clear();
  currentPhIdx = -1;
  if (showHeteroplasmy) {
    std::vector<TrackHeteroplasmy> all = detectHeteroplasmyAll();
    for (size_t t = 0; t < tracks.size(); ++t) {
      tracks[t].ph = std::move(all[t]);
      for (const auto &h : tracks[t].ph.hits) phColumns.push_back(h.column);
    }
    std::sort(phColumns.begin(), phColumns.end());
    phColumns.erase(std::unique(phColumns.begin(), phColumns.end()), phColumns.end());
  } else {
    for (auto &tr : tracks) tr.ph = TrackHeteroplasmy();
  }
  emit heteroplasmyChanged();
}

void ContigWidget::setHeteroplasmyEnabled(bool enable) {
  if (showHeteroplasmy == enable) return;
  showHeteroplasmy = enable;
  computeHeteroplasmy();
  emit heteroplasmyToggled(enable);
  update();
}

void ContigWidget::setHeteroplasmyParams(const PhParams &p) {
  phParams.mainRatioPct = std::clamp(p.mainRatioPct, 1.0, 100.0);
  phParams.secondaryRatio = std::clamp(p.secondaryRatio, 0.01, 100.0);
  phParams.minMeanQuality = std::clamp(p.minMeanQuality, 0.0, 99.0);
  computeHeteroplasmy();
  update();
}

void ContigWidget::setHeteroplasmyRegion(int start, int end) {
  start = std::max(0, start);
  end = std::max(0, end);
  if (start > 0 && end > 0 && start > end) std::swap(start, end);
  phRegionStart = start;
  phRegionEnd = end;
  computeHeteroplasmy();
  update();
}

void ContigWidget::jumpNextPH() { jumpToPh(+1); }
void ContigWidget::jumpPrevPH() { jumpToPh(-1); }

void ContigWidget::jumpToPh(int direction) {
  if (phColumns.empty()) return;
  const int n = static_cast<int>(phColumns.size());
  const int idx = currentPhIdx < 0 ? (direction > 0 ? 0 : n - 1) : (currentPhIdx + direction + n) % n;
  const int col = phColumns[static_cast<size_t>(idx)];
  quint64 uid = 0;              // первый трек контига, где найден пик
  for (const auto &tr : tracks) if (tr.ph.hasHitAt(col)) { uid = tr.uid; break; }
  showColumnInTrack(col, uid);
}

void ContigWidget::showColumnInTrack(int column, quint64 trackUid) {
  if (column < 0) return;
  const int t = trackUid != 0 ? trackIndexByUid(trackUid) : -1;
  selTrack = t >= 0 ? t : SEL_CONSENSUS;
  selStartCol = selEndCol = column;
  isSelecting = false;
  auto it = std::lower_bound(phColumns.begin(), phColumns.end(), column);
  currentPhIdx = (it != phColumns.end() && *it == column) ? static_cast<int>(it - phColumns.begin()) : -1;
  centerOnColumn(column);
  QScrollArea *sa = enclosingScrollArea();
  if (t >= 0 && sa && sa->verticalScrollBar()) {
    QScrollBar *vb = sa->verticalScrollBar();
    const int y = getTrackY(t), h = sa->viewport()->height();
    if (y < vb->value() || y + rowHeight() > vb->value() + h) vb->setValue(y - std::max(0, (h - rowHeight()) / 2));
  }
  update();
}

std::vector<PhReportRow> ContigWidget::heteroplasmyReport() const {
  const std::vector<TrackHeteroplasmy> all = detectHeteroplasmyAll();
  std::vector<PhReportRow> rows;
  for (size_t t = 0; t < tracks.size(); ++t) {
    const AlignedTrack &tr = tracks[t];
    const TrackHeteroplasmy &res = all[t];
    PhReportRow row;
    row.track = tr.fileName;
    row.trackUid = tr.uid;
    row.reverse = tr.alignment.isReverseComplement;
    row.meanQuality = res.meanQuality;
    switch (res.state) {
    case TrackHeteroplasmy::Analysed:
      if (res.hits.empty()) { row.kind = PhReportRow::NoCalls; break; }   // рид проверен — пиков нет
      for (const auto &h : res.hits) {
        PhReportRow r = row;
        r.kind = PhReportRow::Call;
        r.refPos = h.refPos;
        r.column = h.column + 1;
        r.readBase = h.call.baseIndex + 1;
        r.called = h.column < tr.alignment.alignedRead.length() ? tr.alignment.alignedRead[h.column] : QChar('?');
        r.call = h.call;
        rows.push_back(r);
      }
      continue;
    case TrackHeteroplasmy::LowQuality: row.kind = PhReportRow::LowQuality; break;
    case TrackHeteroplasmy::NoTrace: row.kind = PhReportRow::NoTrace; break;
    case TrackHeteroplasmy::OutsideRegion: row.kind = PhReportRow::OutsideRegion; break;
    case TrackHeteroplasmy::NotAligned: row.kind = PhReportRow::NotAligned; break;
    case TrackHeteroplasmy::NotInContig: row.kind = PhReportRow::NotInContig; break;
    case TrackHeteroplasmy::Off: continue;
    }
    rows.push_back(row);
  }
  return rows;
}

bool ContigWidget::exportHeteroplasmyTsv(const QString &filePath) const {
  QSaveFile file(filePath);
  if (!file.open(QIODevice::WriteOnly)) return false;
  const QByteArray data = phReportTsv(heteroplasmyReport()).toUtf8();
  if (file.write(data) != data.size()) { file.cancelWriting(); return false; }
  return file.commit();
}

void ContigWidget::jumpNextSNP() {
  if (snpColumns.empty()) return;
  currentSnpIdx = (currentSnpIdx + 1) % snpColumns.size();
  int col = snpColumns[currentSnpIdx];
  selTrack = SEL_CONSENSUS;
  selStartCol = col;
  selEndCol = col;
  const QWidget *w = this;
  while (w) {
    const QScrollArea *sa = qobject_cast<const QScrollArea*>(w);
    if (sa && sa->horizontalScrollBar()) { sa->horizontalScrollBar()->setValue(leftMarginWidth + col * scaleX - sa->viewport()->width() / 2); break; }
    w = w->parentWidget();
  }
  update();
}

void ContigWidget::jumpPrevSNP() {
  if (snpColumns.empty()) return;
  currentSnpIdx = (currentSnpIdx - 1 + snpColumns.size()) % snpColumns.size();
  int col = snpColumns[currentSnpIdx];
  selTrack = SEL_CONSENSUS;
  selStartCol = col;
  selEndCol = col;
  const QWidget *w = this;
  while (w) {
    const QScrollArea *sa = qobject_cast<const QScrollArea*>(w);
    if (sa && sa->horizontalScrollBar()) { sa->horizontalScrollBar()->setValue(leftMarginWidth + col * scaleX - sa->viewport()->width() / 2); break; }
    w = w->parentWidget();
  }
  update();
}

bool ContigWidget::exportConsensusFasta(const QString &filePath) {
  QString seq = consensusSeq;
  seq.remove('-').remove(' ');          // консенсус без колонок-гэпов
  if (seq.isEmpty()) return false;
  QSaveFile file(filePath);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
  QTextStream out(&file);
  out << ">ChromaZ_Consensus\n";
  for (int i = 0; i < seq.length(); i += 70) out << seq.mid(i, 70) << "\n";
  out.flush();
  return file.commit();
}

// Рендер для экспорта: закреплённая панель имён рисуется в точке panelX виджета (у левого края
// картинки, а не там, где она сейчас на экране), без линии наведения мыши.
void ContigWidget::renderForExport(QPaintDevice *target, const QRegion &source, int panelX) {
  const int savedHover = hoverCol;
  hoverCol = -1;
  scrollXOverride = panelX;
  render(target, QPoint(), source);
  scrollXOverride = -1;
  hoverCol = savedHover;
}

bool ContigWidget::exportViewImage(const QString &filePath) {
  // QPainter не рисует на изображениях больше 32767 пикселей по стороне: такой экспорт был бы
  // молча обрезан (вызывающий код предложит уменьшить масштаб).
  if (width() > 32767 || height() > 32767) return false;
  QImage img(size(), QImage::Format_ARGB32);
  if (img.isNull()) return false;
  img.fill(Qt::white);
  renderForExport(&img, QRegion(), 0);
  return img.save(filePath);
}

void ContigWidget::fitToWindowHeight(int viewportHeight) {
  if (tracks.empty() || manualTrackHeight) return;   // высоту, заданную вручную, не трогаем
  if (viewportHeight <= 0) {
    const QWidget *w = this;
    while (w) {
      const QScrollArea *sa = qobject_cast<const QScrollArea*>(w);
      if (sa && sa->viewport()) { viewportHeight = sa->viewport()->height(); break; }
      w = w->parentWidget();
    }
  }
  if (viewportHeight <= 80) return;
  int numOut = tracks.size() - getNumInContig();
  int extraHeader = calculateHeaderHeight() + (numOut > 0 ? 35 : 0) + 20;
  int availableForTracks = viewportHeight - extraHeader;
  if (availableForTracks > 0) {
    trackHeight = std::max(60, availableForTracks / static_cast<int>(tracks.size()));
    updateLayoutGeometry(); update();
  }
}

void ContigWidget::updateLayoutGeometry() {
  int maxCols = getMaxCols();
  scaleX = std::min(scaleX, maxScaleX());
  int reqWidth = leftMarginWidth + maxCols * scaleX + 150;
  int reqHeight = getTrackY(tracks.size()) + 60;
  setMinimumSize(reqWidth, reqHeight);
  resize(reqWidth, reqHeight);
}

bool ContigWidget::setReference(const QString &seq, bool realign, const std::vector<SeqFeature> &features, bool circular) {
  QString clean = seq.toUpper();
  clean.remove('-').remove(' ').remove('\n').remove('\r');
  if (clean.isEmpty() || clean.length() > kMaxReferenceLength) return false;
  abortAlignment();   // иначе результат прерванного задания перезаписал бы новый референс
  pushUndoState();
  referenceSeq = clean;
  referenceFeatures.clear();
  for (const SeqFeature &f : features)
    if (static_cast<int>(referenceFeatures.size()) < SeqFeatures::kMaxFeatures && SeqFeatures::fitsLength(f, clean.length()))
      referenceFeatures.push_back(f);
  referenceCircular = circular;
  layoutFeatures();
  rebuildHeaderLayout();
  emit referenceFeaturesChanged(!referenceFeatures.empty());
  isAutoReference = false;
  updateUserReferenceState();
  refreshPrimerSites();
  refreshOrfs();
  updateLayoutGeometry();
  update();
  if (realign && !tracks.empty()) { suppressUndo = true; runAlignment(); suppressUndo = false; }
  return true;
}

void ContigWidget::clearAll() {
  abortAlignment();
  pushUndoState();
  referenceSeq.clear();
  consensusSeq.clear();
  consensusQual.clear();
  if (!referenceFeatures.empty()) {
    referenceFeatures.clear();
    layoutFeatures();
    rebuildHeaderLayout();
    emit referenceFeaturesChanged(false);
  }
  referenceCircular = false;
  consensusOverrides.clear();
  if (!bookmarks.empty()) { bookmarks.clear(); currentBookmark = -1; emit bookmarksChanged(); }
  tracks.clear();
  isAutoReference = false;
  snpColumns.clear();
  currentSnpIdx = -1;
  selTrack = SEL_NONE;
  selStartCol = -1;
  selEndCol = -1;
  isSelecting = false;
  searchMatches.clear();
  currentMatchIdx = -1;
  lastSearchQuery.clear();
  computeColumnStats();         // миникарта и строка статистики не должны показывать старое покрытие
  computeHeteroplasmy();
  updateUserReferenceState();
  refreshPrimerSites();
  refreshOrfs();
  updateLayoutGeometry();
  update();
  emit consensusUpdated();   // консенсус теперь пуст: вкладки и окно подбора праймеров не должны показывать старый
}

void ContigWidget::runAlignment() {
  if (tracks.empty()) return;
  if (worker) {                 // уже идёт: отменяем и перезапускаем с актуальными данными
    pendingRerun = true;
    worker->cancel();
    return;
  }
  startAlignmentJob(!suppressUndo);
}

void ContigWidget::startAlignmentJob(bool pushUndo, bool rerun) {
  if (!rerun) jobPushedUndo = pushUndo;
  if (pushUndo) pushUndoState();

  AlignJobInput in;
  in.algo = currentAlgorithm;
  in.autoRC = autoRCEnabled;
  in.refineIterations = refineIterations;
  in.threads = threadCount;
  in.minIdentity = minIdentityThreshold;
  if (!isAutoReference) {
    QString r = referenceSeq;
    r.remove('-').remove(' ');
    in.reference = r;   // пустой референс = автоматический
  }
  const bool external = isExternalAlgorithm(currentAlgorithm);
  if (currentAlgorithm == AlignmentAlgorithm::Bowtie2) {
    const Bowtie2::Tools bt = Bowtie2::locate(bowtie2Dir);
    in.bowtie2Align = bt.align;
    in.bowtie2Build = bt.build;
  } else if (currentAlgorithm == AlignmentAlgorithm::Minimap2) {
    in.minimap2 = Minimap2::locate(minimap2Dir);
    in.minimap2Preset = minimap2Preset;
  }
  jobTrackUids.clear();
  for (const auto &tr : tracks) {
    in.tracks.push_back(jobTrackIn(tr, external));
    jobTrackUids.push_back(tr.uid);
  }

  const quint64 gen = ++jobGeneration;
  worker = new AlignWorker(std::move(in), this);
  connect(worker, &AlignWorker::progress, this, [this, gen](int done, int total, const QString &stage) {
    if (gen == jobGeneration) emit alignmentProgress(done, total, stage);
  });
  connect(worker, &QThread::finished, this, [this, gen]() {
    if (gen == jobGeneration && worker) onAlignmentFinished();
  });
  emit alignmentStarted();
  worker->start();
}

AlignJobTrackIn ContigWidget::jobTrackIn(const AlignedTrack &tr, bool external) const {
  AlignJobTrackIn t;
  t.rawSeq = tr.originalData.sequence;
  t.fixedOrientation = !autoRCEnabled || tr.overrideRC;
  t.fixedRC = tr.alignment.isReverseComplement;
  if (external) t.qual = tr.originalData.qualityScores;   // FASTQ для внешней программы
  return t;
}

AlignJobInput ContigWidget::excludedReadsJob(std::vector<AlignedTrack> &excluded) const {
  excluded.clear();
  AlignJobInput in;
  in.algo = isExternalAlgorithm(currentAlgorithm) ? AlignmentAlgorithm::OverlapCAP3 : currentAlgorithm;
  in.autoRC = autoRCEnabled;
  in.refineIterations = refineIterations;
  in.threads = threadCount;
  in.minIdentity = minIdentityThreshold;
  for (const AlignedTrack &tr : tracks) {
    if (tr.inContig) continue;
    in.tracks.push_back(jobTrackIn(tr, false));
    excluded.push_back(tr);
  }
  return in;
}

void ContigWidget::removeExcludedTracks() {
  if (excludedReadCount() == 0) return;
  abortAlignment();
  pushUndoState();              // один шаг отмены вместе с перевыравниванием
  dragSourceTrackIdx = -2;
  quint64 selectedUid = 0;
  if (selTrack >= 0 && selTrack < static_cast<int>(tracks.size()))
    selectedUid = tracks[static_cast<size_t>(selTrack)].uid;
  tracks.erase(std::remove_if(tracks.begin(), tracks.end(), [](const AlignedTrack &t) { return !t.inContig; }),
               tracks.end());
  if (selectedUid != 0) {
    selTrack = trackIndexByUid(selectedUid);
    if (selTrack < 0) { selTrack = SEL_NONE; selStartCol = selEndCol = -1; }
  }
  searchMatches.clear();
  currentMatchIdx = -1;
  if (tracks.empty()) {
    // Ниже линии были все риды (пользовательский референс): остаётся один референс.
    referenceSeq.remove('-').remove(' ');
    consensusOverrides.clear();
    calculateConsensusAndSNPs();
    updateUserReferenceState();
    fitToWindowHeight();
    updateLayoutGeometry();
    update();
    return;
  }
  fitToWindowHeight();
  updateLayoutGeometry();
  update();
  suppressUndo = true; runAlignment(); suppressUndo = false;
}

void ContigWidget::adoptTracks(std::vector<AlignedTrack> reads) {
  abortAlignment();
  if (!tracks.empty() || !referenceSeq.isEmpty()) pushUndoState();
  for (AlignedTrack &tr : reads) {
    tr.uid = nextTrackUid++;
    tr.inContig = true;
    tr.placedUnaligned = false;
    tr.ph = TrackHeteroplasmy();
    clearTrackAlignment(tr);    // ориентация (isReverseComplement) остаётся: она нужна при ручном развороте
    tracks.push_back(std::move(tr));
  }
  isAutoReference = true;       // контиг строится из самих ридов
  referenceSeq.clear();
  consensusOverrides.clear();
  selTrack = SEL_NONE;
  selStartCol = selEndCol = -1;
  updateUserReferenceState();
  fitToWindowHeight();
  updateLayoutGeometry();
  update();
  markModified();
  suppressUndo = true; runAlignment(); suppressUndo = false;
}

// Тот же набор треков, что при запуске задания (порядок мог измениться — например, после
// смены порога «Min Id%» треки пересортированы).
bool ContigWidget::jobTracksUnchanged() const {
  if (tracks.size() != jobTrackUids.size()) return false;
  std::vector<quint64> now;
  now.reserve(tracks.size());
  for (const auto &tr : tracks) now.push_back(tr.uid);
  std::vector<quint64> job = jobTrackUids;
  std::sort(now.begin(), now.end());
  std::sort(job.begin(), job.end());
  return now == job;
}

int ContigWidget::trackIndexByUid(quint64 uid) const {
  for (size_t i = 0; i < tracks.size(); ++i) if (tracks[i].uid == uid) return static_cast<int>(i);
  return -1;
}

void ContigWidget::onAlignmentFinished() {
  AlignWorker *w = worker;
  if (!w) return;
  w->wait();
  worker = nullptr;
  AlignJobOutput out = std::move(w->result);
  w->deleteLater();

  const bool rerun = pendingRerun;
  pendingRerun = false;
  if (rerun || !jobTracksUnchanged()) {
    if (!tracks.empty()) { startAlignmentJob(false, true); return; }
    emit alignmentFinished(false);
    return;
  }

  lastJobInfo = out.info;
  if (!out.error.isEmpty()) {
    // Сбой (например, нехватка памяти) ведёт себя как отмена, но причина показывается пользователю.
    if (jobPushedUndo && !undoStack.empty()) undoStack.pop_back();
    emit alignmentFinished(false);
    emit alignmentFailed(out.error);
    return;
  }

  bool applied = false;
  if (!out.cancelled && !out.reference.isEmpty()) {
    applyAlignmentResult(out);
    applied = true;
  } else if (out.cancelled && jobPushedUndo && !undoStack.empty()) {
    undoStack.pop_back();     // пользователь отменил — снимок "до выравнивания" не нужен
  }
  emit alignmentFinished(applied);
}

void ContigWidget::applyAlignmentResult(AlignJobOutput &out) {
  dragSourceTrackIdx = -2;   // порядок ридов ниже может измениться — прерываем возможное перетаскивание
  quint64 selectedUid = 0;
  if (selTrack >= 0 && selTrack < static_cast<int>(tracks.size()))
    selectedUid = tracks[static_cast<size_t>(selTrack)].uid;

  MasterAlignment master = buildMaster(out.reference, out.tracks);
  referenceSeq = master.masterRef;
  isAutoReference = out.autoReference;
  consensusOverrides.clear();   // колонки нового выравнивания другие — прежние правки к ним не относятся

  // Результат k-го рида задания относится к треку с uid jobTrackUids[k], а не к tracks[k]:
  // за время задания треки могли быть пересортированы.
  for (size_t k = 0; k < out.tracks.size() && k < jobTrackUids.size(); ++k) {
    const int idx = trackIndexByUid(jobTrackUids[k]);
    if (idx < 0) continue;
    AlignedTrack &tr = tracks[static_cast<size_t>(idx)];
    const AlignJobTrackOut &r = out.tracks[k];
    if (!r.valid) { tr.alignment.alignedRead.clear(); continue; }
    if (r.trimLeft > 0 || r.trimRight > 0) {
      // Длинный рид: концы за краями референса отрезаны (как обрезка по качеству) — в том же шаге
      // отмены, что и результат выравнивания.
      applyTrimToTrack(tr, r.trimLeft, r.trimRight);
      tr.clippedBeyondReference += r.clippedBases;
    }
    tr.alignment.alignedRef = master.masterRef;
    tr.alignment.alignedRead = master.masterReads[k];
    tr.alignment.isReverseComplement = r.isRC;
    tr.alignment.identity = r.identity;
    tr.alignment.score = r.score;
    tr.placedUnaligned = r.unaligned;   // внешняя программа рид не выровняла — ниже линии контига
    tr.inContig = !r.unaligned && r.identity >= minIdentityThreshold;
  }

  std::stable_sort(tracks.begin(), tracks.end(), [](const AlignedTrack &a, const AlignedTrack &b) { return a.inContig > b.inContig; });

  if (selectedUid != 0) {
    selTrack = trackIndexByUid(selectedUid);
    if (selTrack < 0) { selTrack = SEL_NONE; selStartCol = selEndCol = -1; }
  }

  calculateConsensusAndSNPs();
  searchMatches.clear();
  currentMatchIdx = -1;
  updateUserReferenceState();
  fitToWindowHeight();
  updateLayoutGeometry();
  update();
  markModified();
}

void ContigWidget::cancelAlignment() {
  if (!worker) return;
  pendingRerun = false;
  worker->cancel();            // onAlignmentFinished() завершит очистку
}

// Синхронная остановка: нужна перед операциями, меняющими набор ридов.
void ContigWidget::abortAlignment() {
  if (!worker) return;
  pendingRerun = false;
  ++jobGeneration;             // сигналы старого задания игнорируются
  worker->cancel();
  worker->wait();
  delete worker;
  worker = nullptr;
  if (jobPushedUndo && !undoStack.empty()) undoStack.pop_back();
  emit alignmentFinished(false);
}

void ContigWidget::setRefineIterations(int n) {
  n = std::clamp(n, 0, 10);
  if (n == refineIterations) return;
  refineIterations = n;
  if (!tracks.empty()) { suppressUndo = true; runAlignment(); suppressUndo = false; }
}

void ContigWidget::setThreadCount(int n) { threadCount = std::clamp(n, 0, 256); }

void ContigWidget::markModified() {
  if (!modifiedFlag) { modifiedFlag = true; emit modifiedChanged(true); }
}

void ContigWidget::setModified(bool m) {
  if (modifiedFlag == m) return;
  modifiedFlag = m;
  emit modifiedChanged(m);
}

void ContigWidget::computeColumnStats() {
  ColumnStats st;
  int cols = 0;
  for (const auto &tr : tracks) if (tr.inContig) cols = std::max(cols, static_cast<int>(tr.alignment.alignedRead.length()));
  st.totalCols = cols;
  st.depth.assign(cols, 0);
  st.meanQ.assign(cols, -1.0f);
  std::vector<double> sumQ(cols, 0.0);
  std::vector<int> cntQ(cols, 0);

  for (const auto &tr : tracks) {
    if (!tr.inContig) continue;
    const QString &read = tr.alignment.alignedRead;
    if (read.isEmpty()) continue;
    // Качество основания в колонке — как в консенсусе (номер с учётом удалённых и ориентации).
    const std::vector<int> colQ = columnQualities(read, tr.originalData.qualityScores, tr.alignment.isReverseComplement);
    for (int c = 0; c < read.length(); ++c) {
      const QChar ch = read[c];
      if (ch == '-' || ch == ' ' || !ch.isLetter()) continue;
      st.depth[c]++;
      const int q = colQ[static_cast<size_t>(c)];
      if (q >= 0) { sumQ[c] += q; cntQ[c]++; }
    }
  }

  long long depthSum = 0;
  for (int c = 0; c < cols; ++c) {
    if (cntQ[c] > 0) st.meanQ[c] = static_cast<float>(sumQ[c] / cntQ[c]);
    if (st.depth[c] > 0) {
      st.coveredCols++;
      depthSum += st.depth[c];
      if (st.depth[c] >= 2) st.multiCols++;
      if (st.meanQ[c] >= 0 && st.meanQ[c] < 20.0f) st.lowQualCols++;
    }
    st.maxDepth = std::max(st.maxDepth, st.depth[c]);
  }
  st.meanDepth = st.coveredCols > 0 ? static_cast<double>(depthSum) / st.coveredCols : 0.0;
  // GC-состав (шаг 6.14): окно 50 оснований по консенсусу без гэпов, без консенсуса — по референсу;
  // колонка-гэп берёт значение предыдущего основания.
  {
    const SeqCoords &sc = consCoords().length() > 0 ? consCoords() : refCoords();
    const std::vector<float> win = gcWindow(sc.ungapped, 50);
    st.gc.assign(static_cast<size_t>(cols), -1.0f);
    for (int c = 0; c < cols; ++c) {
      const int pos = sc.posAt(c);
      if (pos >= 1 && pos <= static_cast<int>(win.size())) st.gc[static_cast<size_t>(c)] = win[static_cast<size_t>(pos - 1)];
    }
    int g = 0, t = 0;
    for (QChar ch : sc.ungapped) {
      const char u = ch.toUpper().toLatin1();
      if (u == 'G' || u == 'C' || u == 'S') ++g; else if (u == 'A' || u == 'T' || u == 'W') ++t;
    }
    st.totalGc = g + t > 0 ? 100.0 * g / (g + t) : -1.0;
  }
  stats = std::move(st);
  emit statsChanged();
}

void ContigWidget::centerOnColumn(int col) {
  const QWidget *w = this;
  while (w) {
    const QScrollArea *sa = qobject_cast<const QScrollArea*>(w);
    if (sa) {
      if (sa->horizontalScrollBar())
        sa->horizontalScrollBar()->setValue(static_cast<int>(leftMarginWidth + col * scaleX - sa->viewport()->width() / 2));
      break;
    }
    w = w->parentWidget();
  }
}

bool ContigWidget::exportPdfReport(const QString &path, int basesPerLine) {
  PrintExportOptions opt;
  opt.outputType = PrintExportOptions::PdfFile;
  opt.pdfPath = path;
  opt.basesPerLine = std::clamp(basesPerLine, 10, 200);
  opt.includeOrfA = showOrfA;
  opt.includeOrfB = showOrfB;
  return exportPdfReportWith(opt);
}

void ContigWidget::showVirtualGelDialog() {
  QString seq = consensusSeq.toUpper();
  seq.remove('-').remove(' ');
  if (seq.isEmpty()) {
    QMessageBox::information(this, tr("Virtual Gel"), tr("There is no consensus sequence yet. Open and align reads first."));
    return;
  }
  if (restrictionEnzymes.empty()) {
    QMessageBox::information(this, tr("Virtual Gel"), tr("No restriction enzymes loaded in the database."));
    return;
  }

  std::vector<GelEnzyme> list;
  {
    CursorGuard guard;
    for (Restriction::EnzymeCuts &ec : Restriction::cutsByName(restrictionEnzymes, seq)) {
      GelEnzyme ge;
      ge.name = ec.name;
      ge.motif = ec.motif;
      ge.cuts = std::move(ec.cuts);
      ge.preselect = ec.enabled;   // ферменты, отмеченные в "Select Enzymes to Display"
      list.push_back(std::move(ge));
    }
  }
  if (list.empty()) {
    QMessageBox::information(this, tr("Virtual Gel"), tr("None of the loaded enzymes cuts the consensus sequence."));
    return;
  }
  // Если отмечено слишком много ферментов (по умолчанию включены все), не отмечаем ни одного.
  int pre = 0;
  for (const auto &e : list) if (e.preselect) ++pre;
  if (pre > 8) for (auto &e : list) e.preselect = false;

  VirtualGelDialog dlg(tr("Consensus"), seq.length(), std::move(list), this);
  // Кольцевой референс (GenBank), консенсус покрывает не меньше 99 % его оснований — плазмида.
  if (referenceCircular && hasUserReference()) {
    int refBases = 0, covered = 0;
    for (int c = 0; c < referenceSeq.length(); ++c) {
      if (referenceSeq[c] == QLatin1Char('-') || referenceSeq[c] == QLatin1Char(' ')) continue;
      ++refBases;
      if (c < consensusSeq.length() && consensusSeq[c] != QLatin1Char('-')) ++covered;
    }
    if (refBases > 0 && covered >= 0.99 * refBases) dlg.setCircular(true);
  }
  dlg.exec();
}

int ContigWidget::getColFromX(int x) const {
  int scrollX = getScrollX(); if (x < scrollX + leftMarginWidth) return -1;
  return (x - leftMarginWidth) / scaleX;
}

int ContigWidget::getTrackFromY(int y) const {
  for (const HeaderRow &row : headerRows)
    if (y >= row.y && y < row.y + row.height) return row.selId;
  int numIn = getNumInContig();
  int tY = headerHeight + 10;
  for (size_t t = 0; t < tracks.size(); ++t) {
    if (t == (size_t)numIn && numIn < (int)tracks.size()) tY += 35;
    if (y >= tY && y < tY + rowHeight()) return t;
    tY += rowHeight();
  }
  return SEL_NONE;
}

int ContigWidget::getMaxCols() const {
  int maxC = referenceSeq.length();
  for (const auto &tr : tracks) {
    QString seq = tr.alignment.alignedRead.isEmpty() ? tr.originalData.sequence : tr.alignment.alignedRead;
    maxC = std::max(maxC, (int)seq.length());
  }
  return std::max(maxC, 50);
}

void ContigWidget::zoomInX() { setScaleXAnchored(scaleX * 1.2, visibleCenterX()); }
void ContigWidget::zoomOutX() { setScaleXAnchored(scaleX / 1.2, visibleCenterX()); }
void ContigWidget::zoomInY() { scaleY = std::min(10.0, scaleY * 1.2); updateLayoutGeometry(); update(); }
void ContigWidget::zoomOutY() { scaleY = std::max(0.001, scaleY / 1.2); updateLayoutGeometry(); update(); }
void ContigWidget::increaseTrackHeight() { manualTrackHeight = true; trackHeight = std::min(1000, trackHeight + 15); updateLayoutGeometry(); update(); }
void ContigWidget::decreaseTrackHeight() { manualTrackHeight = true; trackHeight = std::max(60, trackHeight - 15); updateLayoutGeometry(); update(); }
void ContigWidget::setTracesVisible(bool visible) {
  if (showTraces == visible) return;
  // Строка под центром окна остаётся на месте после смены высоты треков.
  QScrollArea *sa = enclosingScrollArea();
  QScrollBar *vb = sa ? sa->verticalScrollBar() : nullptr;
  const int viewH = sa && sa->viewport() ? sa->viewport()->height() : 0;
  const int centerY = (vb ? vb->value() : 0) + viewH / 2;
  const int firstY = getTrackY(0);
  const double rel = tracks.empty() || centerY < firstY ? -1.0 : double(centerY - firstY) / rowHeight();
  showTraces = visible;
  updateLayoutGeometry();
  update();
  if (vb && rel >= 0) vb->setValue(qRound(firstY + rel * rowHeight()) - viewH / 2);
}

void ContigWidget::resetZoom() {
  scaleX = 14.0; scaleY = 0.05; trackHeight = 120;
  manualTrackHeight = false;    // снова подбирать высоту треков под окно
  fitToWindowHeight();
  updateLayoutGeometry(); update();
}

void ContigWidget::paintEvent(QPaintEvent *event) {
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing);
  painter.fillRect(event->rect(), Qt::white);
  
  int maxCols = getMaxCols();
  int scrollX = getScrollX();
  int numIn = getNumInContig();
  PaintCache &pc = *paintCache;

  // Рисуется только то, что попадает в область перерисовки: колонки [c0, c1) с запасом.
  // При экспорте (render всего виджета) это все колонки.
  const QRect clip = event->rect();
  const int c0 = std::max(0, static_cast<int>(std::floor((clip.left() - leftMarginWidth) / scaleX)) - 3);
  const int c1 = std::min(maxCols, static_cast<int>(std::ceil((clip.right() + 1 - leftMarginWidth) / scaleX)) + 3);
  // Подписи (координаты, сайты рестрикции) начинаются в своей колонке и тянутся вправо —
  // их берём и левее видимой области.
  const int labelC0 = std::max(0, c0 - static_cast<int>(std::ceil(80.0 / scaleX)));
  const int cutsC0 = std::max(0, c0 - static_cast<int>(std::ceil(400.0 / scaleX)));

  auto drawSequenceCoordinates = [&](int yTop, const RowIndex &ri, QColor col = Qt::darkGray) {
    painter.setFont(monoFont(6));
    painter.setPen(col);
    const QString &seq = ri.str;
    const int end = std::min(static_cast<int>(seq.length()), c1);
    int rawBaseCounter = ri.lettersBefore(labelC0);
    for (int colIdx = labelC0; colIdx < end; ++colIdx) {
      if (seq[colIdx] != '-' && seq[colIdx] != ' ') {
        rawBaseCounter++;
        if (rawBaseCounter % 10 == 0 || rawBaseCounter == 1) {
          int x = leftMarginWidth + colIdx * scaleX;
          painter.drawText(x, yTop, QString::number(rawBaseCounter));
        }
      }
    }
  };

  struct TrackRange { int first = -1; int last = -1; };
  std::vector<TrackRange> ranges(tracks.size());
  for (size_t t = 0; t < tracks.size(); ++t) {
    if (!tracks[t].inContig) continue;
    const QString &read = tracks[t].alignment.alignedRead.isEmpty() ? tracks[t].originalData.sequence : tracks[t].alignment.alignedRead;
    const RowIndex &ri = pc.row(tracks[t].uid * 2, read, tracks.size());
    ranges[t].first = ri.firstLetter;
    ranges[t].last = ri.lastLetter;
  }

  const RowIndex &refIdx = pc.refIndex(referenceSeq);
  const int refFirst = refIdx.firstNonDash, refLast = refIdx.lastNonDash;

  int totalHeaderH = calculateHeaderHeight();
  int activeSnpCol = (currentSnpIdx >= 0 && currentSnpIdx < (int)snpColumns.size()) ? snpColumns[currentSnpIdx] : -1;
  const int activePhCol = (currentPhIdx >= 0 && currentPhIdx < (int)phColumns.size()) ? phColumns[currentPhIdx] : -1;

  for (int col = c0; col < c1; ++col) {
    int x = leftMarginWidth + col * scaleX;
    QChar targetBase = '?'; bool colIsMatch = true; int activeCount = 0;
    bool isSnp = std::binary_search(snpColumns.begin(), snpColumns.end(), col);   // snpColumns отсортирован по возрастанию
    if (refFirst != -1 && col >= refFirst && col <= refLast) { QChar c = referenceSeq[col].toUpper(); if (c != '-') { targetBase = c; activeCount++; } }
    for (size_t t = 0; t < tracks.size(); ++t) {
      if (!tracks[t].inContig) continue;
      if (ranges[t].first != -1 && col >= ranges[t].first && col <= ranges[t].last) {
        const QString &read = tracks[t].alignment.alignedRead.isEmpty() ? tracks[t].originalData.sequence : tracks[t].alignment.alignedRead;
        QChar c = read[col].toUpper();
        if (c == '-' || c == ' ') { colIsMatch = false; break; }
        if (targetBase == '?') { targetBase = c; activeCount++; } else if (c != targetBase) { colIsMatch = false; break; } else { activeCount++; }
      }
    }
    // Порядок: активный SNP → гетероплазмия (голубая) → SNP → совпадение (жёлтая).
    const bool isPh = std::binary_search(phColumns.begin(), phColumns.end(), col);
    if (col == activePhCol) painter.fillRect(x, 0, scaleX, height(), kPhActive);
    if (isSnp && col == activeSnpCol) {
      painter.fillRect(x, 0, scaleX, height(), QColor(255, 87, 34, 45));
      painter.fillRect(x, 0, scaleX, totalHeaderH, QColor(255, 112, 67, 210));
      painter.setPen(QPen(QColor(211, 47, 47), 2));
      painter.drawRect(x, 0, scaleX, totalHeaderH);
      if (isPh) { painter.fillRect(x, 0, scaleX, 4, kPhMain); painter.fillRect(x, totalHeaderH - 4, scaleX, 4, kPhMain); }
    } else if (isPh) {
      painter.fillRect(x, 0, scaleX, totalHeaderH, kPhHeaderFill);
      if (isSnp) {   // и SNP — оранжевые «шапочки» сверху и снизу
        painter.fillRect(x, 0, scaleX, 4, QColor(255, 112, 67));
        painter.fillRect(x, totalHeaderH - 4, scaleX, 4, QColor(255, 112, 67));
      }
    } else if (isSnp) {
      painter.fillRect(x, 0, scaleX, totalHeaderH, QColor(255, 204, 188, 180));
    } else if (colIsMatch && activeCount >= 2 && targetBase != '?') {
      painter.fillRect(x, 0, scaleX, totalHeaderH, QColor(255, 245, 157, 180));
    }
  }
  
  if (selTrack != SEL_NONE && selStartCol >= 0 && selEndCol >= 0) {
    int minC = std::min(selStartCol, selEndCol), maxC = std::max(selStartCol, selEndCol);
    int x = leftMarginWidth + minC * scaleX, w = (maxC - minC + 1) * scaleX;
    int y = 0, h = 0;
    if (const HeaderRow *row = headerRowFor(selTrack)) { y = row->selY; h = row->selHeight; }   // строки шапки
    else if (selTrack >= 0 && selTrack < (int)tracks.size()) { y = getTrackY(selTrack); h = rowHeight() - 5; }
    
    if (h > 0) { painter.fillRect(x, y, w, h, QColor(33, 150, 243, 100)); painter.setPen(QPen(Qt::blue, 1, Qt::DashLine)); painter.drawRect(x, y, w, h); }
  }
  
  const QFont seqFont = monoFont(10, QFont::Bold);
  const QFont orfFont = monoFont(8, QFont::Bold);
  for (const HeaderRow &row : headerRows) {
    switch (row.kind) {
    case HeaderRow::Sequence: {
      const bool isRef = row.source == 0;
      const QString &seq = isRef ? referenceSeq : consensusSeq;
      if (isRef) drawSequenceCoordinates(row.ruler, refIdx, Qt::darkGreen);
      else drawSequenceCoordinates(row.ruler, pc.consIndex(consensusSeq), QColor(156, 39, 176));

      if (!isRef && showRestrictionSites && !consensusSeq.isEmpty() && !restrictionEnzymes.empty()) {
        const int consY = row.y + 10;
        const std::map<int, QStringList> &cutsByCol = cachedCutsByColumn();   // поиск — только при изменении консенсуса или ферментов

        painter.setFont(QFont("SansSerif", 7, QFont::Bold));
        for (auto it = cutsByCol.lower_bound(cutsC0); it != cutsByCol.end() && it->first < c1; ++it) {
          const int realCol = it->first;
          const QStringList &names = it->second;
          int x = leftMarginWidth + realCol * scaleX;
          painter.setPen(Qt::darkRed);
          painter.drawLine(x, consY - 8, x, consY + 3);

          QString label = names.join("/");
          painter.save();
          painter.translate(x + 2, consY - 10);
          painter.rotate(-45);
          painter.drawText(0, 0, label);
          painter.restore();
        }
      }

      painter.setFont(seqFont);
      for (int i = c0; i < std::min(static_cast<int>(seq.length()), c1); ++i) {
        int x = leftMarginWidth + i * scaleX; QChar base = seq[i].toUpper();
        if (base == 'A') painter.setPen(Qt::green); else if (base == 'C') painter.setPen(Qt::blue); else if (base == 'G') painter.setPen(Qt::black); else if (base == 'T') painter.setPen(Qt::red);
        else if (isRef || base == '-') painter.setPen(Qt::gray); else painter.setPen(QColor(156, 39, 176));
        painter.drawText(x, row.baseline, QString(base));
      }
      break;
    }
    case HeaderRow::Features: {
      const QFont featFont("SansSerif", 7, QFont::Bold);
      painter.setFont(featFont);
      const QFontMetrics fm(featFont);
      const double top = row.y + 2, h = row.height - 4, mid = top + h / 2.0;
      for (size_t i = 0; i < referenceFeatures.size(); ++i) {
        if (featureLane[i] != row.lane) continue;
        const SeqFeature &f = referenceFeatures[i];
        std::vector<std::pair<int, int>> spans;   // колонки частей по возрастанию
        for (const SeqFeature::Part &p : f.parts) { int a, b; if (featurePartColumns(p, a, b)) spans.push_back({a, b}); }
        if (spans.empty()) continue;
        std::sort(spans.begin(), spans.end());
        int last = spans.front().second;
        for (const auto &sp : spans) last = std::max(last, sp.second);
        if (last < c0 || spans.front().first >= c1) continue;   // вне области перерисовки
        QColor col = featureColor(f.type);
        if (featureOverflow[i]) col.setAlpha(110);
        painter.setPen(QPen(col, 1));
        for (size_t k = 1; k < spans.size(); ++k)   // части одного признака соединены линией
          painter.drawLine(QPointF(leftMarginWidth + (spans[k - 1].second + 1) * scaleX, mid), QPointF(leftMarginWidth + spans[k].first * scaleX, mid));
        size_t widest = 0;
        for (size_t k = 0; k < spans.size(); ++k) {
          const double x0 = leftMarginWidth + spans[k].first * scaleX, x1 = leftMarginWidth + (spans[k].second + 1) * scaleX;
          const double head = std::min(6.0, (x1 - x0) / 2.0);   // часть — прямоугольник со стрелкой по цепи
          QPainterPath path;
          if (f.reverse) {
            path.moveTo(x0, mid); path.lineTo(x0 + head, top); path.lineTo(x1, top); path.lineTo(x1, top + h); path.lineTo(x0 + head, top + h);
          } else {
            path.moveTo(x0, top); path.lineTo(x1 - head, top); path.lineTo(x1, mid); path.lineTo(x1 - head, top + h); path.lineTo(x0, top + h);
          }
          path.closeSubpath();
          painter.fillPath(path, col);
          if (spans[k].second - spans[k].first > spans[widest].second - spans[widest].first) widest = k;
        }
        const double wx0 = leftMarginWidth + spans[widest].first * scaleX, wx1 = leftMarginWidth + (spans[widest].second + 1) * scaleX;
        // Подпись — внутри, если помещается; у не поместившихся в дорожки — только в подсказке.
        if (!featureOverflow[i] && fm.horizontalAdvance(f.name) + 10 < wx1 - wx0) {
          painter.setPen(QColor(Qt::white));
          painter.drawText(QRectF(wx0, top, wx1 - wx0, h), Qt::AlignCenter, f.name);
        }
      }
      break;
    }
    case HeaderRow::PrimerSites: {
      const QFont siteFont("SansSerif", 7, QFont::Bold);
      painter.setFont(siteFont);
      const QFontMetrics fm(siteFont);
      const double top = row.y + 2, h = row.height - 4, mid = top + h / 2.0;
      const int libLanes = libraryPrimerLanes();
      if (row.lane >= libLanes) {   // подобранные праймеры (шаг 6.16) — пунктирный контур
        const QColor teal(0x00, 0x89, 0x7B);
        for (size_t i = 0; i < previewSites.size(); ++i) {
          const PrimerPreview &s = previewSites[i];
          if (previewLane[i] != row.lane - libLanes || s.c1 < c0 || s.c0 >= c1) continue;
          const double x0 = leftMarginWidth + s.c0 * scaleX, x1 = leftMarginWidth + (s.c1 + 1) * scaleX;
          const double head = std::min(6.0, (x1 - x0) / 2.0);
          QPainterPath path;
          if (s.reverse) {
            path.moveTo(x0, mid); path.lineTo(x0 + head, top); path.lineTo(x1, top); path.lineTo(x1, top + h); path.lineTo(x0 + head, top + h);
          } else {
            path.moveTo(x0, top); path.lineTo(x1 - head, top); path.lineTo(x1, mid); path.lineTo(x1 - head, top + h); path.lineTo(x0, top + h);
          }
          path.closeSubpath();
          painter.fillPath(path, QColor(0x00, 0x89, 0x7B, 40));
          painter.setPen(QPen(teal, 1.5, Qt::DashLine));
          painter.setBrush(Qt::NoBrush);
          painter.drawPath(path);
          if (fm.horizontalAdvance(s.label) + 10 < x1 - x0) {
            painter.setPen(teal);
            painter.drawText(QRectF(x0, top, x1 - x0, h), Qt::AlignCenter, s.label);
          }
        }
        break;
      }
      const PrimerSiteCache &pcache = primerSiteCache;
      for (size_t i = 0; i < pcache.sites.size(); ++i) {
        if (pcache.lane[i] != row.lane) continue;
        const PrimerSite &s = pcache.sites[i];
        int a, b;
        if (!primerSiteColumns(s, a, b) || b < c0 || a >= c1) continue;
        QColor col(0x00, 0x89, 0x7B);   // сайты праймеров — бирюзовые
        if (pcache.overflow[i]) col.setAlpha(110);
        const double x0 = leftMarginWidth + a * scaleX, x1 = leftMarginWidth + (b + 1) * scaleX;
        const double head = std::min(6.0, (x1 - x0) / 2.0);   // стрелка: вправо — прямой праймер, влево — обратный
        QPainterPath path;
        if (s.reverse) {
          path.moveTo(x0, mid); path.lineTo(x0 + head, top); path.lineTo(x1, top); path.lineTo(x1, top + h); path.lineTo(x0 + head, top + h);
        } else {
          path.moveTo(x0, top); path.lineTo(x1 - head, top); path.lineTo(x1, mid); path.lineTo(x1 - head, top + h); path.lineTo(x0, top + h);
        }
        path.closeSubpath();
        painter.fillPath(path, col);
        const SeqCoords &tc = row.source == 0 ? refCoords() : consCoords();
        painter.setPen(QPen(QColor(229, 57, 53), 2));   // несовпадения — красные засечки
        for (int m : s.mismatches) {
          const int mc = tc.colOf(m + 1);
          if (mc < 0) continue;
          const double xm = leftMarginWidth + (mc + 0.5) * scaleX;
          painter.drawLine(QPointF(xm, top - 1), QPointF(xm, top + h + 1));
        }
        if (!pcache.overflow[i] && s.primer >= 0 && s.primer < static_cast<int>(primerLibrary.size())) {
          const double tm = primerTm(s.primer);
          const QString label = std::isnan(tm) ? primerLibrary[static_cast<size_t>(s.primer)].name
                                               : QString("%1 (%2 °C)").arg(primerLibrary[static_cast<size_t>(s.primer)].name).arg(tm, 0, 'f', 0);
          if (fm.horizontalAdvance(label) + 10 < x1 - x0) {
            painter.setPen(QColor(Qt::white));
            painter.drawText(QRectF(x0, top, x1 - x0, h), Qt::AlignCenter, label);
          }
        }
      }
      break;
    }
    case HeaderRow::OrfArrows: {
      const QFont arrowFont("SansSerif", 7, QFont::Bold);
      painter.setFont(arrowFont);
      const QFontMetrics fm(arrowFont);
      const double top = row.y + 2, h = row.height - 4, mid = top + h / 2.0;
      const OrfCache &oc = orfCache[row.source];
      for (size_t i = 0; i < oc.orfs.size(); ++i) {
        if (oc.lane[i] != row.lane) continue;
        const Orfs::Orf &o = oc.orfs[i];
        int a, b;
        if (!orfColumns(row.source, o, a, b) || b < c0 || a >= c1) continue;
        QColor col = o.reverse ? QColor(230, 81, 0) : QColor(Qt::darkBlue);   // как буквы ORF
        if (oc.overflow[i]) col.setAlpha(110);
        const double x0 = leftMarginWidth + a * scaleX, x1 = leftMarginWidth + (b + 1) * scaleX;
        const double head = o.hasStop ? std::min(6.0, (x1 - x0) / 2.0) : 0.0;   // без стоп-кодона — без острия
        QPainterPath path;
        if (o.reverse) {
          path.moveTo(x0, mid); path.lineTo(x0 + head, top); path.lineTo(x1, top); path.lineTo(x1, top + h); path.lineTo(x0 + head, top + h);
        } else {
          path.moveTo(x0, top); path.lineTo(x1 - head, top); path.lineTo(x1, mid); path.lineTo(x1 - head, top + h); path.lineTo(x0, top + h);
        }
        path.closeSubpath();
        painter.fillPath(path, col);
        const QString label = tr("%1 %2 aa%3").arg(Orfs::frameName(o.frame)).arg(o.aaLength).arg(o.hasStop ? QString() : tr(", partial"));
        if (!oc.overflow[i] && fm.horizontalAdvance(label) + 10 < x1 - x0) {
          painter.setPen(QColor(Qt::white));
          painter.drawText(QRectF(x0, top, x1 - x0, h), Qt::AlignCenter, label);
        }
      }
      break;
    }
    case HeaderRow::OrfLetters: {
      painter.setFont(orfFont);
      const QString &orfSeq = cachedOrfLine(row.source, row.frame);
      for (int col = c0; col < std::min(static_cast<int>(orfSeq.length()), c1); ++col) {
        QChar aa = orfSeq[col];
        if (aa != ' ') {
          int x = leftMarginWidth + col * scaleX;
          if (aa == 'M') painter.setPen(Qt::darkGreen); else if (aa == '*') painter.setPen(Qt::red); else if (row.frame >= 3) painter.setPen(QColor(230, 81, 0)); else painter.setPen(Qt::darkBlue);
          painter.drawText(x, row.baseline, QString(aa));
        }
      }
      break;
    }
    }
  }

  int currentY = headerHeight + 10;
  for (size_t t = 0; t < tracks.size(); ++t) {
    if (t == (size_t)numIn && numIn < (int)tracks.size()) {
      int sepY = currentY + 15;
      painter.setPen(QPen(Qt::red, 2, Qt::SolidLine)); painter.drawLine(0, sepY, width(), sepY);
      painter.setPen(Qt::red); QFont sepFont("SansSerif", 9, QFont::Bold); painter.setFont(sepFont);
      const QString sepText = tr("⛔ Sequences below not included in contig (Identity < %1%)").arg(minIdentityThreshold, 0, 'f', 1);
      // Подложка — по ширине надписи (перевод может быть длиннее английского текста).
      const int sepTextWidth = std::max(480, painter.fontMetrics().horizontalAdvance(sepText) + 25);
      painter.fillRect(scrollX + leftMarginWidth + 10, sepY - 12, sepTextWidth, 24, Qt::white);
      painter.drawText(scrollX + leftMarginWidth + 15, sepY + 4, sepText);
      currentY += 35;
    }
    
    auto &track = tracks[t];
    // Трек целиком вне области перерисовки пропускаем (вместе с подготовкой данных хроматограммы).
    // Пики рисуются вверх от базовой линии и могут выходить за свою строку: трек ниже области
    // пропускаем, только если его самый высокий пик до неё не достаёт.
    bool offscreen = currentY + rowHeight() <= clip.top();
    if (!offscreen && currentY > clip.bottom() && !showTraces) offscreen = true;
    if (!offscreen && currentY > clip.bottom()) {
      int maxTrace = 0;
      for (const std::vector<int> *tr : {&track.originalData.traceA, &track.originalData.traceC,
                                         &track.originalData.traceG, &track.originalData.traceT})
        for (int v : *tr) maxTrace = std::max(maxTrace, v);
      offscreen = (currentY + rowHeight() - 5) - maxTrace * scaleY > clip.bottom() + 1;
    }
    if (offscreen) {
      currentY += rowHeight();
      continue;
    }

    Ab1Data dispData = Ab1Parser::getOrientedData(track.originalData, track.alignment.isReverseComplement);
    const bool aligned = !track.alignment.alignedRead.isEmpty();
    const QString &readAligned = aligned ? track.alignment.alignedRead : dispData.sequence;
    const RowIndex &ri = pc.row(track.uid * 2 + (aligned ? 0 : 1), readAligned, tracks.size());
    // Гетероплазмия в этом риде — голубая полоса на высоту трека (под буквами и трассами).
    for (auto it = std::lower_bound(track.ph.hits.begin(), track.ph.hits.end(), c0,
                                    [](const TrackHeteroplasmy::Hit &h, int c) { return h.column < c; });
         it != track.ph.hits.end() && it->column < c1; ++it) {
      painter.fillRect(static_cast<int>(leftMarginWidth + it->column * scaleX), currentY, scaleX, rowHeight() - 5, kPhTrackFill);
    }
    drawSequenceCoordinates(currentY + 5, ri, Qt::gray);

    const int rowEnd = std::min(static_cast<int>(readAligned.length()), c1);
    // Номер основания в исходном риде для колонки c0 (пробел — удалённое основание — тоже занимает
    // позицию); счётчик, как и раньше, не уходит дальше массива качества.
    int rawBaseIdx = std::min(ri.nonDashBefore(c0), static_cast<int>(dispData.qualityScores.size()));
    for (int col = c0; col < rowEnd; ++col) {
      int x = leftMarginWidth + col * scaleX; QChar base = readAligned[col];
      QChar refC = (col < referenceSeq.length()) ? referenceSeq[col].toUpper() : '?';
      bool isMismatchLetter = (base.isLetter() && base != '-' && base != ' ' && refC.isLetter() && refC != '?' && refC != '-' && base.toUpper() != refC);
      
      if (isMismatchLetter) { painter.fillRect(x - 1, currentY + 7, scaleX, 15, QColor(229, 57, 53)); painter.setPen(Qt::white); } 
      else {
        if (base == 'A') painter.setPen(Qt::green); else if (base == 'C') painter.setPen(Qt::blue); else if (base == 'G') painter.setPen(Qt::black); else if (base == 'T') painter.setPen(Qt::red); else painter.setPen(Qt::gray);
      }
      if (base != '-' && base != ' ') {
        painter.drawText(x, currentY + 20, QString(base));
      }
      
      if (base != '-' && rawBaseIdx < (int)dispData.qualityScores.size()) {
        int q = dispData.qualityScores[rawBaseIdx];
        QColor qCol = (q >= 30) ? QColor(76, 175, 80) : ((q >= 20) ? QColor(255, 193, 7) : QColor(244, 67, 54));
        painter.fillRect(x, currentY + 23, scaleX - 1, 5, qCol);
        rawBaseIdx++;
      }
    }
    
    const auto &ploc = dispData.basePositions;
    const int numBases = std::min(ri.totalNonDash(), static_cast<int>(ploc.size()));
    // Сегменты трассы — между соседними основаниями; нужны только основания с колонками в
    // [c0 − 1, c1 + 1] и по одному соседу с каждой стороны.
    struct BasePoint { double x; int col; };
    std::vector<BasePoint> basePoints;
    const int bpFirst = std::max(0, ri.nonDashBefore(c0 - 1) - 1);
    int bpLast = std::min(numBases - 1, ri.nonDashBefore(c1 + 2));
    if (showTraces && numBases >= 2 && bpFirst < bpLast) {
      basePoints.reserve(static_cast<size_t>(bpLast - bpFirst + 1));
      for (int col = ri.colOfNonDash(bpFirst), k = bpFirst; col >= 0 && col < readAligned.length() && k <= bpLast; ++col) {
        if (readAligned[col] != '-') { basePoints.push_back({leftMarginWidth + col * scaleX, col}); ++k; }
      }
      bpLast = bpFirst + static_cast<int>(basePoints.size()) - 1;
    }
    if (showTraces && numBases >= 2 && bpFirst < bpLast) {
      int baseline = currentY + rowHeight() - 5;
      auto drawContinuousTrace = [&](const std::vector<int>& trace, QColor col) {
        if (trace.empty()) return;
        QPainterPath path;
        bool started = false;   // первая точка пути — moveTo (иначе линия тянулась бы из (0, 0))
        for (int bp = bpFirst; bp < bpLast; ++bp) {
          const BasePoint &p0 = basePoints[static_cast<size_t>(bp - bpFirst)];
          const BasePoint &p1 = basePoints[static_cast<size_t>(bp - bpFirst + 1)];
          int startS = ploc[bp], endS = ploc[bp + 1];
          if (startS >= (int)trace.size()) continue;
          endS = std::min(endS, (int)trace.size() - 1);
          if (startS >= endS) continue;
          bool hasGap = (p1.col > p0.col + 1);
          int midS = (startS + endS) / 2;
          for (int s = startS; s <= endS; ++s) {
            double xPos;
            if (!hasGap) { double t_param = double(s - startS) / std::max(1, endS - startS); xPos = p0.x + t_param * (p1.x - p0.x); }
            else {
              if (s <= midS) { double t_param = double(s - startS) / std::max(1, midS - startS); xPos = p0.x + t_param * (scaleX * 0.5); }
              else { double t_param = double(s - midS) / std::max(1, endS - midS); xPos = (p1.x - scaleX * 0.5) + t_param * (scaleX * 0.5); }
            }
            double yPos = baseline - trace[s] * scaleY;
            if (!started) { path.moveTo(xPos, yPos); started = true; } else if (hasGap && s == midS + 1) { path.moveTo(xPos, baseline); path.lineTo(xPos, yPos); } else { path.lineTo(xPos, yPos); }
          }
        }
        painter.setPen(QPen(col, 1.4)); painter.drawPath(path);
      };
      drawContinuousTrace(dispData.traceA, Qt::green); drawContinuousTrace(dispData.traceC, Qt::blue); drawContinuousTrace(dispData.traceG, Qt::black); drawContinuousTrace(dispData.traceT, Qt::red);
    }
    painter.setPen(Qt::lightGray); painter.drawLine(0, currentY + rowHeight() - 5, width(), currentY + rowHeight() - 5); currentY += rowHeight();
  }
  
  // Закладки: пунктирная вертикаль через треки и флажок над линейкой референса (коричневые).
  if (!bookmarks.empty()) {
    const QColor brown(0x79, 0x55, 0x48);
    const HeaderRow *refRow = headerRowFor(SEL_REF);
    for (const Bookmark &b : bookmarks) {
      if (b.col + b.length < c0 || b.col >= c1) continue;
      const double x = leftMarginWidth + b.col * scaleX, xEnd = leftMarginWidth + (b.col + b.length) * scaleX;
      painter.setPen(QPen(brown, 1, Qt::DashLine));
      painter.drawLine(QPointF(x + scaleX / 2.0, headerHeight), QPointF(x + scaleX / 2.0, height()));
      if (refRow) {
        const double top = refRow->y + 1;
        painter.fillRect(QRectF(x, top, std::max(2.0, xEnd - x), 2.0), brown);   // длина закладки
        QPainterPath flag;
        flag.moveTo(x, top);
        flag.lineTo(x + 8, top + 3.5);
        flag.lineTo(x, top + 7);
        flag.closeSubpath();
        painter.fillPath(flag, brown);
        painter.setPen(QPen(brown, 1));
        painter.drawLine(QPointF(x, top), QPointF(x, top + 10));
      }
    }
  }

  // Вертикальная направляющая линия (crosshair) при наведении курсора
  if (hoverCol >= 0 && hoverCol < maxCols) {
    int hx = leftMarginWidth + hoverCol * scaleX;
    painter.fillRect(hx, 0, scaleX, height(), QColor(66, 165, 245, 40));
    painter.setPen(QPen(QColor(25, 118, 210, 180), 1, Qt::DashLine));
    painter.drawLine(hx + scaleX / 2.0, 0, hx + scaleX / 2.0, height());
  }
  
  // Фиксированная левая панель
  painter.fillRect(scrollX, 0, leftMarginWidth - 5, height(), Qt::white);
  painter.setPen(QPen(Qt::gray, 2)); painter.drawLine(scrollX + leftMarginWidth - 5, 0, scrollX + leftMarginWidth - 5, height());
  
  for (const HeaderRow &row : headerRows) {
    switch (row.kind) {
    case HeaderRow::Sequence:
      painter.setFont(seqFont);
      if (row.source == 0) { painter.setPen(Qt::darkGreen); painter.drawText(scrollX + 10, row.baseline, isAutoReference ? tr("CONTIG (Auto):") : tr("REF (FASTA):")); }
      else { painter.setPen(QColor(156, 39, 176)); painter.drawText(scrollX + 10, row.baseline, tr("CONSENSUS:")); }
      break;
    case HeaderRow::Features:
      if (row.lane == 0) {
        painter.setFont(QFont("SansSerif", 7));
        painter.setPen(QColor(Qt::darkGray));
        painter.drawText(scrollX + 10, row.baseline, tr("FEATURES:"));
      }
      break;
    case HeaderRow::PrimerSites:
      if (row.lane == 0 || (previewLaneCount > 0 && row.lane == libraryPrimerLanes())) {
        painter.setFont(QFont("SansSerif", 7));
        painter.setPen(QColor(0x00, 0x89, 0x7B));
        painter.drawText(scrollX + 10, row.baseline, row.lane < libraryPrimerLanes() ? tr("PRIMERS:") : QStringLiteral("PRIMER3:"));
      }
      break;
    case HeaderRow::OrfArrows:
      if (row.lane == 0) {
        painter.setFont(QFont("SansSerif", 7));
        painter.setPen(QColor(Qt::darkGray));
        painter.drawText(scrollX + 10, row.baseline, row.source == 0 ? tr("ORFs (ref):") : tr("ORFs (cons):"));
      }
      break;
    case HeaderRow::OrfLetters:
      painter.setFont(QFont("SansSerif", 7));
      painter.setPen(row.frame < 3 ? QColor(Qt::darkGray) : QColor(230, 81, 0));
      painter.drawText(scrollX + 10, row.baseline, tr("ORF %1 %2%3:").arg(row.source == 0 ? 'A' : 'B')
                                                       .arg(row.frame < 3 ? '+' : '-').arg(row.frame % 3 + 1));
      break;
    }
  }

  QFont labelFont("SansSerif", 9);
  for (size_t t = 0; t < tracks.size(); ++t) {
    int tY = getTrackY(t); QRect nameRect(scrollX + 10, tY, leftMarginWidth - 25, rowHeight() - 5);
    painter.setFont(labelFont); painter.setPen(tracks[t].inContig ? Qt::darkBlue : Qt::red);
    QString rcMark = tracks[t].alignment.isReverseComplement ? " [RC]" : "";
    const QString identityText = tracks[t].placedUnaligned ? tr("not aligned")
                                                           : QString("%1%").arg(tracks[t].alignment.identity, 0, 'f', 1);
    QString labelText = QString("%1%2 (%3)").arg(tracks[t].fileName, rcMark, identityText);
    labelText += phLabelSuffix(tracks[t].ph);
    if (!showTraces) {   // без хроматограммы строка низкая: имя в одну строку, середина сокращается
      nameRect.setTop(tY + 6);
      painter.drawText(nameRect, Qt::AlignLeft | Qt::AlignTop,
                       painter.fontMetrics().elidedText(labelText, Qt::ElideMiddle, nameRect.width()));
      continue;
    }
    painter.drawText(nameRect, Qt::TextWordWrap | Qt::TextWrapAnywhere | Qt::AlignLeft | Qt::AlignTop, labelText);
  }
}

// Подсказка над панелью имён: путь к файлу, идентичность, отрезанные концы длинного рида.
bool ContigWidget::event(QEvent *e) {
  if (e->type() != QEvent::ToolTip) return QWidget::event(e);
  auto *he = static_cast<QHelpEvent *>(e);
  const bool inPanel = he->pos().x() < getScrollX() + leftMarginWidth;
  if (!inPanel) {   // стрелка ORF: рамка, координаты, длина, масса
    int src = 0, oi = -1;
    if (orfAt(he->pos().x(), he->pos().y(), src, oi)) {
      QToolTip::showText(he->globalPos(), orfTooltip(src, orfCache[src].orfs[static_cast<size_t>(oi)]), this);
      return true;
    }
  }
  if (!inPanel) {   // сайт праймера: имя, последовательность, позиция, цепь, несовпадения, Tm
    const int si = primerSiteAt(he->pos().x(), he->pos().y());
    if (si >= 0) {
      QToolTip::showText(he->globalPos(), primerSiteTooltip(primerSiteCache.sites[static_cast<size_t>(si)]), this);
      return true;
    }
  }
  if (!inPanel) {   // признак референса: тип, имя, координаты, квалификаторы
    const int fi = featureAt(he->pos().x(), he->pos().y());
    if (fi >= 0) {
      QToolTip::showText(he->globalPos(), featureTooltip(referenceFeatures[static_cast<size_t>(fi)]), this);
      return true;
    }
  }
  const int t = inPanel ? getTrackFromY(he->pos().y()) : SEL_NONE;
  if (t < 0 || t >= static_cast<int>(tracks.size())) {
    QToolTip::hideText();
    e->ignore();
    return true;
  }
  const AlignedTrack &track = tracks[static_cast<size_t>(t)];
  QStringList lines{QDir::toNativeSeparators(track.filePath)};
  if (track.placedUnaligned) lines << tr("Not aligned to the reference (placed without gaps at its start)");
  else lines << tr("Identity %1%%2").arg(track.alignment.identity, 0, 'f', 1)
                    .arg(track.alignment.isReverseComplement ? tr(", reverse complement") : QString());
  if (!track.inContig) lines << tr("Not included in the contig");
  if (track.clippedBeyondReference > 0)
    lines << tr("%1 bases beyond the reference end were clipped").arg(track.clippedBeyondReference);
  QToolTip::showText(he->globalPos(), lines.join(QLatin1Char('\n')), this);
  return true;
}

void ContigWidget::leaveEvent(QEvent *event) { QWidget::leaveEvent(event); if (hoverCol != -1) { hoverCol = -1; update(); } }
void ContigWidget::dragEnterEvent(QDragEnterEvent *event) { if (event->mimeData()->hasUrls()) event->acceptProposedAction(); }
void ContigWidget::dropEvent(QDropEvent *event) {
  // Разбор файлов, сообщения об ошибках, список недавних и вопрос о несохранённом проекте —
  // в MainWindow (тот же путь, что у «Open»).
  QStringList files;
  for (const QUrl &url : event->mimeData()->urls()) {
    const QString filePath = url.toLocalFile();
    if (!filePath.isEmpty()) files << filePath;
  }
  if (files.isEmpty()) return;
  event->acceptProposedAction();
  emit filesDropped(files);
}

void ContigWidget::mousePressEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton) {
    int x = event->position().x(), scrollX = getScrollX();
    if (std::abs(x - (scrollX + leftMarginWidth - 5)) <= 8) { isResizingMargin = true; return; }
    int c = getColFromX(x), t = getTrackFromY(event->position().y());
    if (t == SEL_ORF_ARROWS) { // щелчок по стрелке ORF — выделение ORF на строке последовательности
      int src = 0, oi = -1;
      if (x >= scrollX + leftMarginWidth && orfAt(x, event->position().y(), src, oi)) selectOrf(src, oi);
      return;
    }
    if (t == SEL_PRIMERS) {    // щелчок по сайту праймера — выделение сайта на строке шаблона
      const int si = x >= scrollX + leftMarginWidth ? primerSiteAt(x, event->position().y()) : -1;
      if (si >= 0) selectPrimerSite(si);
      return;
    }
    if (t == SEL_FEATURES) {   // щелчок по признаку — выделение его диапазона на строке референса
      const int fi = x >= scrollX + leftMarginWidth ? featureAt(x, event->position().y()) : -1;
      if (fi >= 0) selectFeature(fi);
      return;
    }
    if (x < scrollX + leftMarginWidth && t >= 0) {
      if (!isAligning()) { dragSourceTrackIdx = t; dragUndoPushed = false; }
      return;
    }
    if (c >= 0 && t != SEL_NONE) {
      if ((event->modifiers() & Qt::ShiftModifier) && t == selTrack && selStartCol >= 0) {
        selEndCol = c;              // Shift+щелчок — продолжить выделение в той же строке
      } else {
        selTrack = t; selStartCol = c; selEndCol = c;
      }
      isSelecting = true;
      if (!autoScrollTimer) {
        autoScrollTimer = new QTimer(this);
        autoScrollTimer->setInterval(30);
        connect(autoScrollTimer, &QTimer::timeout, this, &ContigWidget::autoScrollSelection);
      }
      autoScrollTimer->start();
      update();
    }
  }
}

// Конец выделения — колонка под x; левее данных (над панелью имён) и правее окна — крайняя видимая.
void ContigWidget::dragSelectionTo(int x) {
  const int scrollX = getScrollX();
  const QScrollArea *sa = enclosingScrollArea();
  const int viewW = (sa && sa->viewport()) ? sa->viewport()->width() : width();
  x = std::clamp(x, scrollX + leftMarginWidth, std::max(scrollX + leftMarginWidth, scrollX + viewW - 1));
  const int c = std::clamp(getColFromX(x), 0, std::max(0, getMaxCols() - 1));
  if (c != selEndCol) { selEndCol = c; update(); }
}

// Таймер протягивания: курсор у края области данных или за ним — прокрутка тем быстрее, чем дальше курсор.
void ContigWidget::autoScrollSelection() {
  if (!isSelecting || !(QGuiApplication::mouseButtons() & Qt::LeftButton)) {
    isSelecting = false;
    if (autoScrollTimer) autoScrollTimer->stop();
    return;
  }
  QScrollArea *sa = enclosingScrollArea();
  if (!sa || !sa->viewport() || !sa->horizontalScrollBar()) return;
  const QPoint vp = sa->viewport()->mapFromGlobal(QCursor::pos());
  const int edge = 24;                       // зона у края, где прокрутка уже начинается
  const int left = leftMarginWidth + edge, right = sa->viewport()->width() - edge;
  int dx = 0;
  if (vp.x() < left) dx = -(left - vp.x());
  else if (vp.x() > right) dx = vp.x() - right;
  if (dx != 0) {
    const int step = std::clamp(std::abs(dx) / 2 + 4, 4, 200) * (dx < 0 ? -1 : 1);
    QScrollBar *bar = sa->horizontalScrollBar();
    bar->setValue(bar->value() + step);
  }
  dragSelectionTo(mapFromGlobal(QCursor::pos()).x());
}

void ContigWidget::moveSelectionCursor(int delta, bool extend) {
  const int last = std::max(0, getMaxCols() - 1);
  const int cursor = std::clamp(selEndCol + delta, 0, last);
  if (extend) {
    selEndCol = cursor;
  } else {
    selStartCol = selEndCol = cursor;
  }
  isSelecting = false;
  ensureColumnVisible(cursor);
  update();
}

// Прокрутить так, чтобы колонка была видна справа от панели имён (с небольшим запасом).
void ContigWidget::ensureColumnVisible(int col) {
  QScrollArea *sa = enclosingScrollArea();
  if (!sa || !sa->viewport() || !sa->horizontalScrollBar()) return;
  QScrollBar *bar = sa->horizontalScrollBar();
  const int margin = static_cast<int>(std::max(2 * scaleX, 20.0));
  const int x0 = static_cast<int>(leftMarginWidth + col * scaleX);
  const int x1 = static_cast<int>(leftMarginWidth + (col + 1) * scaleX);
  const int visL = bar->value() + leftMarginWidth, visR = bar->value() + sa->viewport()->width();
  if (x0 - margin < visL) bar->setValue(x0 - margin - leftMarginWidth);
  else if (x1 + margin > visR) bar->setValue(x1 + margin - sa->viewport()->width());
}

void ContigWidget::mouseMoveEvent(QMouseEvent *event) {
  int x = event->position().x(), scrollX = getScrollX(), y = event->position().y(), oldHover = hoverCol;
  if (!isSelecting && !isResizingMargin && dragSourceTrackIdx < 0) hoverCol = getColFromX(x); else hoverCol = -1;
  if (dragSourceTrackIdx >= 0 && (event->buttons() & Qt::LeftButton)) {
    if (dragSourceTrackIdx >= static_cast<int>(tracks.size())) { dragSourceTrackIdx = -2; return; }
    const int targetTrack = getTrackFromY(y);
    if (targetTrack >= 0 && targetTrack < static_cast<int>(tracks.size()) && targetTrack != dragSourceTrackIdx &&
        tracks[dragSourceTrackIdx].inContig == tracks[targetTrack].inContig) {
      if (!dragUndoPushed) { pushUndoState(); dragUndoPushed = true; }   // один шаг отмены на всё перетаскивание
      std::swap(tracks[dragSourceTrackIdx], tracks[targetTrack]);
      if (selTrack == dragSourceTrackIdx) selTrack = targetTrack;          // выделение едет вместе с треком
      else if (selTrack == targetTrack) selTrack = dragSourceTrackIdx;
      dragSourceTrackIdx = targetTrack;
      searchMatches.clear();
      currentMatchIdx = -1;
      update();
    }
    return;
  }
  if (isResizingMargin) { leftMarginWidth = std::clamp(x - scrollX, 80, 800); updateLayoutGeometry(); update(); return; }
  if (std::abs(x - (scrollX + leftMarginWidth - 5)) <= 8) setCursor(Qt::SplitHCursor); else if (!isSelecting) unsetCursor();
  if (isSelecting) dragSelectionTo(x);
  if (hoverCol != oldHover) update();
}

void ContigWidget::mouseReleaseEvent(QMouseEvent *event) {
  if (event->button() != Qt::LeftButton) return;
  dragSourceTrackIdx = -2;
  if (isResizingMargin) { isResizingMargin = false; unsetCursor(); }
  isSelecting = false;
  if (autoScrollTimer) autoScrollTimer->stop();
}

void ContigWidget::keyPressEvent(QKeyEvent *event) {
  // Необработанные клавиши (PageUp/PageDown/Home/End, стрелки без выделения…) уходят родителю —
  // их выполнит QScrollArea.
  if (!handleKey(event)) QWidget::keyPressEvent(event);
}

// true — клавиша обработана.
bool ContigWidget::handleKey(QKeyEvent *event) {
  if (event->matches(QKeySequence::Undo)) { undo(); return true; }
  if (event->matches(QKeySequence::Redo)) { redo(); return true; }
  if (event->matches(QKeySequence::Copy)) { copySelectedToClipboard(); return true; }
  if (event->matches(QKeySequence::SelectAll)) { selectAll(); return true; }
  if (selTrack == SEL_NONE || selStartCol < 0) return false;
  // Стрелки: курсор; с Shift — выделение растёт или сжимается от неподвижного начала.
  if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Right) {
    const bool extend = event->modifiers() & Qt::ShiftModifier;
    const int step = (event->modifiers() & Qt::ControlModifier) ? 10 : 1;
    moveSelectionCursor(event->key() == Qt::Key_Left ? -step : step, extend);
    return true;
  }
  if (isAligning()) return false;   // правки во время выравнивания не принимаются
  int col = selStartCol; QString text = event->text().toUpper();
  const bool isEditLetter = !text.isEmpty() && (text == "A" || text == "C" || text == "G" || text == "T" || text == "N" || text == "-");
  const bool isDelete = event->key() == Qt::Key_Backspace || event->key() == Qt::Key_Delete;

  if (selTrack == SEL_REF) {
    if (isEditLetter) {
      pushUndoState(); if (col < referenceSeq.length()) referenceSeq[col] = text[0]; else referenceSeq.append(text[0]); calculateConsensusAndSNPs(); updateLayoutGeometry(); update();
    } else if (isDelete) {
      if (col < referenceSeq.length()) { pushUndoState(); if (referenceSeq[col] != '-') referenceSeq[col] = '-'; else referenceSeq.remove(col, 1); calculateConsensusAndSNPs(); updateLayoutGeometry(); update(); }
    } else return false;
    return true;
  }

  if (selTrack == SEL_CONSENSUS) {
    // Правка хранится отдельно и накладывается после каждого пересчёта консенсуса. Удаление
    // колонки консенсуса сдвинуло бы его относительно ридов, поэтому Delete на гэпе ничего не делает.
    if (isEditLetter) {
      if (col < consensusSeq.length()) { pushUndoState(); consensusOverrides[col] = text[0]; calculateConsensusAndSNPs(); update(); }
    } else if (isDelete) {
      if (col < consensusSeq.length() && consensusSeq[col] != '-') {
        pushUndoState(); consensusOverrides[col] = QLatin1Char('-'); calculateConsensusAndSNPs(); update();
      }
    } else return false;
    return true;
  }

  if (selTrack >= 0 && selTrack < (int)tracks.size()) {
    auto &track = tracks[selTrack]; auto &read = track.alignment.alignedRead; auto &origSeq = track.originalData.sequence;
    auto &qScores = track.originalData.qualityScores; auto &bPos = track.originalData.basePositions; bool isRC = track.alignment.isReverseComplement;
    if (!isEditLetter && !isDelete) return false;
    if (col >= read.length()) return true;
    int rawIdx = 0; for (int i = 0; i < col && i < read.length(); ++i) { if (read[i] != '-') rawIdx++; }

    if (isEditLetter) {
      pushUndoState(); QChar newChar = text[0], oldChar = read[col]; read[col] = newChar;
      QChar origNewChar = isRC ? Ab1Parser::reverseComplement(QString(newChar))[0] : newChar;
      if (oldChar != '-' && newChar != '-') {
        int origIdx = isRC ? ((int)origSeq.length() - 1 - rawIdx) : rawIdx;
        if (origIdx >= 0 && origIdx < origSeq.length()) origSeq[origIdx] = origNewChar;
      } 
      else if (oldChar == '-' && newChar != '-') {
        int origIdx = isRC ? ((int)origSeq.length() - rawIdx) : rawIdx;
        if (origIdx >= 0 && origIdx <= origSeq.length()) origSeq.insert(origIdx, origNewChar);
        // У ридов без хроматограммы (FASTA/TXT) массивов качества и пиков нет — не создаём их из одного элемента.
        if (!qScores.empty()) {
          int qIdx = isRC ? ((int)qScores.size() - rawIdx) : rawIdx;
          if (qIdx >= 0 && qIdx <= (int)qScores.size()) qScores.insert(qScores.begin() + qIdx, 30);
        }
        if (!bPos.empty()) {
          int pIdx = isRC ? ((int)bPos.size() - rawIdx) : rawIdx;
          if (pIdx >= 0 && pIdx <= (int)bPos.size()) {
            // Пик новой базы — строго между соседними пиками, чтобы не нарушать монотонность трассы.
            int posVal;
            if (pIdx > 0 && pIdx < (int)bPos.size()) posVal = (bPos[pIdx - 1] + bPos[pIdx]) / 2;
            else if (pIdx > 0) posVal = bPos[pIdx - 1] + 10;
            else posVal = std::max(0, bPos[0] - 10);
            bPos.insert(bPos.begin() + pIdx, posVal);
          }
        }
      } else if (oldChar != '-' && newChar == '-') {
        read[col] = ' ';
        int origIdx = isRC ? ((int)origSeq.length() - 1 - rawIdx) : rawIdx;
        if (origIdx >= 0 && origIdx < origSeq.length()) origSeq[origIdx] = ' ';
      }
      calculateConsensusAndSNPs(); updateLayoutGeometry(); update();
    } else {   // Backspace / Delete
      QChar oldChar = read[col];
      if (oldChar == ' ') return true;   // основание уже удалено; слот хранит данные трассы — колонку не убираем
      pushUndoState();
      if (oldChar != '-') {
        read[col] = ' ';
        int origIdx = isRC ? ((int)origSeq.length() - 1 - rawIdx) : rawIdx;
        if (origIdx >= 0 && origIdx < origSeq.length()) origSeq[origIdx] = ' ';
      } else {
        read.remove(col, 1);        // обычный гэп: схлопываем колонку
      }
      calculateConsensusAndSNPs(); updateLayoutGeometry(); update();
    }
    return true;
  }
  return false;
}

void ContigWidget::copySelectedToClipboard() {
  if (selTrack == SEL_NONE || selStartCol < 0 || selEndCol < 0) return;
  int minC = std::min(selStartCol, selEndCol), maxC = std::max(selStartCol, selEndCol);
  int len = maxC - minC + 1;
  QString seq = "";
  
  // Белок из строки ORF — без пробелов между буквами, от N- к C-концу (и для обратных рамок).
  if (isOrfSelection()) seq = getSelectedSequence();
  else if (selTrack == SEL_REF) seq = referenceSeq.mid(minC, len);
  else if (selTrack == SEL_CONSENSUS) seq = consensusSeq.mid(minC, len);
  else if (selTrack >= 0 && selTrack < (int)tracks.size()) {
    QString full = tracks[selTrack].alignment.alignedRead.isEmpty() ?
    tracks[selTrack].originalData.sequence :
    tracks[selTrack].alignment.alignedRead;
    seq = full.mid(minC, len);
  }
  if (!seq.isEmpty()) QGuiApplication::clipboard()->setText(seq);
}

void ContigWidget::copySelectionAsImageToClipboard() {
  if (selStartCol < 0 || selEndCol < 0) return;
  
  const int minC = std::min(selStartCol, selEndCol);
  const int maxC = std::max(selStartCol, selEndCol);
  const int numCols = maxC - minC + 1;

  // Колонка minC окажется сразу справа от панели имён: панель рисуется в точке minC·scaleX.
  const int panelX = static_cast<int>(minC * scaleX);
  const int imgWidth = static_cast<int>(numCols * scaleX) + leftMarginWidth;
  const int imgHeight = getTrackY(tracks.size()) + 20;
  if (imgWidth > 32767 || imgHeight > 32767) {
    QMessageBox::warning(this, tr("Copy Selection as Image"),
                         tr("The selection is too large to copy as an image at this zoom level.\n"
                         "Zoom out or select fewer columns and try again."));
    return;
  }

  QImage image(imgWidth, imgHeight, QImage::Format_ARGB32);
  if (image.isNull()) return;
  image.fill(Qt::white);
  renderForExport(&image, QRegion(panelX, 0, imgWidth, imgHeight), panelX);
  QGuiApplication::clipboard()->setImage(image);
}

void ContigWidget::wheelEvent(QWheelEvent *event) {
  const QPoint d = event->angleDelta();
  // Горизонтальная прокрутка (наклон колеса, жест тачпада) — не масштаб: её выполнит QScrollArea.
  if (d.y() == 0 || std::abs(d.x()) > std::abs(d.y())) { event->ignore(); return; }
  const bool ctrl = event->modifiers() & Qt::ControlModifier;
  if (ctrl != wheelAccumCtrl) { wheelAccum = 0; wheelAccumCtrl = ctrl; }
  // Один шаг масштаба на каждые 120 единиц (щелчок колеса); тачпад присылает много мелких дельт.
  wheelAccum += d.y();
  const int steps = wheelAccum / 120;
  wheelAccum -= steps * 120;
  event->accept();
  if (steps == 0) return;
  if (ctrl) {
    for (int i = 0; i < std::abs(steps); ++i) { if (steps > 0) zoomInY(); else zoomOutY(); }
    return;
  }
  // Привязка к колонке под курсором (над панелью имён — к центру видимой области).
  const double x = event->position().x();
  const double anchor = (x < getScrollX() + leftMarginWidth) ? visibleCenterX() : x;
  setScaleXAnchored(scaleX * std::pow(1.2, steps), anchor);
}

void ContigWidget::contextMenuEvent(QContextMenuEvent *event) {
  if (isAligning()) return;
  QMenu menu(this);
  const int featureIdx = event->pos().x() >= getScrollX() + leftMarginWidth ? featureAt(event->pos().x(), event->pos().y()) : -1;
  if (featureIdx >= 0) {
    const SeqFeature &f = referenceFeatures[static_cast<size_t>(featureIdx)];
    menu.addSection(QString("🏷 %1 (%2)").arg(f.name, f.type));
    connect(menu.addAction(tr("Select Feature")), &QAction::triggered, this, [this, featureIdx]() { selectFeature(featureIdx); });
    connect(menu.addAction(tr("📋 Copy Feature Sequence")), &QAction::triggered, this, [this, featureIdx]() { copyFeatureSequence(featureIdx); });
    connect(menu.addAction(tr("🧪 Translate Feature")), &QAction::triggered, this, [this, featureIdx]() { translateFeature(featureIdx); });
    menu.addSeparator();
  }
  {   // «Выделить всё» — строка под курсором (рид, консенсус, референс, ORF), иначе как Ctrl+A
    const int row = getTrackFromY(event->pos().y());
    const bool seqRow = event->pos().x() >= getScrollX() + leftMarginWidth && !rowSequence(row).isEmpty();
    connect(menu.addAction(tr("▭ Select Whole Sequence (Ctrl+A)")), &QAction::triggered, this,
            [this, row, seqRow]() { if (seqRow) selectRow(row); else selectAll(); });
  }
  QAction *copyAct = menu.addAction(tr("📋 Copy Sequence (Ctrl+C)"));
  connect(copyAct, &QAction::triggered, this, &ContigWidget::copySelectedToClipboard);
  QAction *copyImgAct = menu.addAction(tr("🖼 Copy Selection as Image"));
  connect(copyImgAct, &QAction::triggered, this, &ContigWidget::copySelectionAsImageToClipboard);
  connect(menu.addAction(tr("📄 Export Selection as PDF...")), &QAction::triggered, this, &ContigWidget::exportSelectionPdfDialog);
  connect(menu.addAction(tr("🖼 Export Selection as PNG (300 dpi)...")), &QAction::triggered, this, &ContigWidget::exportSelectionPngDialog);
  
  menu.addSeparator();
  
  if (selTrack >= SEL_CONSENSUS || selTrack == SEL_REF || selTrack >= 0) {
    QAction *blastAct = menu.addAction(isOrfSelection() ? tr("🔍 Send to NCBI BLASTp") : tr("🔍 Send to NCBI BLASTn"));
    connect(blastAct, &QAction::triggered, this, &ContigWidget::openInNcbiBlast);
    QAction *propAct = menu.addAction(tr("📊 Sequence && Protein Properties"));
    connect(propAct, &QAction::triggered, this, &ContigWidget::showSequenceProperties);
    connect(menu.addAction(tr("🛠 Design Primers...")), &QAction::triggered, this, &ContigWidget::designPrimersRequested);
    menu.addSeparator();
  }
  
  QAction *readAct = menu.addAction(tr("🔊 Read Sequence Aloud"));
  connect(readAct, &QAction::triggered, this, &ContigWidget::readSelectionAloud);
  QAction *stopReadAct = menu.addAction(tr("🔇 Stop Reading"));
  connect(stopReadAct, &QAction::triggered, this, &ContigWidget::stopReading);
  
  QMenu *voiceMenu = menu.addMenu(tr("🎙 Voice"));
  if (tts) {
    const auto voices = tts->availableVoices();
    for (const QVoice &v : voices) {
      QString label = QString("%1 (%2)").arg(v.name()).arg(QLocale::languageToString(v.locale().language()));
      QAction *vAct = voiceMenu->addAction(label);
      vAct->setCheckable(true);
      if (v.name() == tts->voice().name()) vAct->setChecked(true);
      connect(vAct, &QAction::triggered, this, [this, v]() { setVoice(v); });
    }
  }
  
  QMenu *speedMenu = menu.addMenu(tr("⏱ Speech Speed"));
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
    QAction *spAct = speedMenu->addAction(sp.label);
    spAct->setCheckable(true);
    if (std::abs(speechRate - sp.rate) < 0.1) spAct->setChecked(true);
    connect(spAct, &QAction::triggered, this, [this, r = sp.rate]() { setSpeechRate(r); });
  }
  
  menu.addSeparator();
  QAction *printAct = menu.addAction(tr("🖨 Print && Export PDF Report..."));
  connect(printAct, &QAction::triggered, this, &ContigWidget::showPrintExportDialog);
  
  QAction *genBankAct = menu.addAction(tr("📥 Export Annotated GenBank (.gbk)..."));
  connect(genBankAct, &QAction::triggered, this, &ContigWidget::exportConsensusGenBankPrompt);
  
  QAction *resSitesAct = menu.addAction(showRestrictionSites ? tr("👁 Hide Restriction Sites") : tr("👁 Show Restriction Sites"));
  connect(resSitesAct, &QAction::triggered, this, [this]() { toggleRestrictionSites(!showRestrictionSites); });
  
  QAction *chooseResAct = menu.addAction(tr("⚙ Select Enzymes to Display..."));
  connect(chooseResAct, &QAction::triggered, this, &ContigWidget::showEnzymeSelectionDialog);
  QAction *gelAct = menu.addAction(tr("🧫 Virtual Gel..."));
  connect(gelAct, &QAction::triggered, this, &ContigWidget::showVirtualGelDialog);
  
  QAction *trimVecAct = menu.addAction(tr("✂️ Trim Vector Primers (M13/T7/SP6)"));
  connect(trimVecAct, &QAction::triggered, this, &ContigWidget::trimVectors);
  
  int t = getTrackFromY(event->pos().y());
  if (t >= 0 && t < (int)tracks.size()) {
    menu.addSeparator();
    QString rcTitle = tracks[t].alignment.isReverseComplement ? tr("🔄 Revert to Forward Strand") : tr("🔄 Convert to Reverse Complement");
    QAction *toggleRCAct = menu.addAction(rcTitle);
    connect(toggleRCAct, &QAction::triggered, this, [this, t]() {
      if (t < 0 || t >= static_cast<int>(tracks.size())) return;
      pushUndoState();
      tracks[t].alignment.isReverseComplement = !tracks[t].alignment.isReverseComplement;
      tracks[t].overrideRC = true;
      clearTrackAlignment(tracks[t]);   // прежняя строка выравнивания — для другой ориентации
      calculateConsensusAndSNPs(); updateLayoutGeometry(); update();
      suppressUndo = true; runAlignment(); suppressUndo = false;
    });
    QAction *deleteTrackAct = menu.addAction(tr("❌ Delete Track"));
    connect(deleteTrackAct, &QAction::triggered, this, [this, t]() {
      if (t >= 0 && t < (int)tracks.size()) { pushUndoState(); tracks.erase(tracks.begin() + t); calculateConsensusAndSNPs(); fitToWindowHeight(); updateLayoutGeometry(); update(); }
    });
  }
  menu.exec(event->globalPos());
}

// ---------- аннотации референса (шаг 6.5) ----------

void ContigWidget::layoutFeatures() {
  const size_t n = referenceFeatures.size();
  featureLane.assign(n, 0);
  featureOverflow.assign(n, 0);
  std::vector<size_t> order(n);
  for (size_t i = 0; i < n; ++i) order[i] = i;
  std::stable_sort(order.begin(), order.end(), [this](size_t a, size_t b) {
    return referenceFeatures[a].lowest() < referenceFeatures[b].lowest();
  });
  std::vector<int> laneEnd;   // конец последнего признака каждой дорожки
  for (size_t i : order) {
    const SeqFeature &f = referenceFeatures[i];
    int lane = -1;
    for (int l = 0; l < static_cast<int>(laneEnd.size()); ++l) if (laneEnd[static_cast<size_t>(l)] <= f.lowest()) { lane = l; break; }
    if (lane < 0 && static_cast<int>(laneEnd.size()) < kMaxFeatureLanes) { lane = static_cast<int>(laneEnd.size()); laneEnd.push_back(0); }
    if (lane < 0) { featureLane[i] = kMaxFeatureLanes - 1; featureOverflow[i] = 1; continue; }
    featureLane[i] = lane;
    laneEnd[static_cast<size_t>(lane)] = f.highest();
  }
  featureLaneCount = static_cast<int>(laneEnd.size());
}

void ContigWidget::setShowFeatures(bool visible) {
  if (showFeatures == visible) return;
  showFeatures = visible;
  rebuildHeaderLayout();
  updateLayoutGeometry();
  fitToWindowHeight();
  update();
  emit showFeaturesChanged(showFeatures);
}

bool ContigWidget::featurePartColumns(const SeqFeature::Part &p, int &c0, int &c1) const {
  const SeqCoords &rc = refCoords();
  c0 = rc.colOf(p.start + 1);
  c1 = rc.colOf(p.end);
  return c0 >= 0 && c1 >= c0;
}

int ContigWidget::featureAt(int x, int y) const {
  const HeaderRow *row = nullptr;
  for (const HeaderRow &r : headerRows)
    if (r.kind == HeaderRow::Features && y >= r.y && y < r.y + r.height) row = &r;
  const int col = getColFromX(x);
  if (!row || col < 0) return -1;
  int found = -1;
  for (size_t i = 0; i < referenceFeatures.size(); ++i) {
    if (featureLane[i] != row->lane) continue;
    for (const SeqFeature::Part &p : referenceFeatures[i].parts) {
      int a, b;
      if (featurePartColumns(p, a, b) && col >= a && col <= b && (found < 0 || !featureOverflow[i])) found = static_cast<int>(i);
    }
  }
  return found;
}

QString ContigWidget::featureTooltip(const SeqFeature &f) const {
  QStringList lines;
  lines << (f.name == f.type ? f.type : QString("%1: %2").arg(f.type, f.name));
  QStringList parts;
  int length = 0;
  for (const SeqFeature::Part &p : f.parts) { parts << QString("%1..%2").arg(p.start + 1).arg(p.end); length += p.end - p.start; }
  lines << tr("%1%2%3 (%4 strand), %5 bp").arg(f.partial5 && !f.reverse ? "<" : "", parts.join(", "),
                                                    f.partial3 && !f.reverse ? ">" : "", f.reverse ? "−" : "+").arg(length);
  if (f.reverse && (f.partial5 || f.partial3)) lines << QStringLiteral("partial");
  int shown = 0;
  for (const auto &q : f.qualifiers) {
    if (q.first == QLatin1String("label") || q.first == QLatin1String("translation")) continue;
    if (shown++ >= 6) { lines << QStringLiteral("…"); break; }
    lines << QString("%1: %2").arg(q.first, q.second.left(80));
  }
  return lines.join(QLatin1Char('\n'));
}

void ContigWidget::selectFeature(int index) {
  if (index < 0 || index >= static_cast<int>(referenceFeatures.size())) return;
  const SeqFeature &f = referenceFeatures[static_cast<size_t>(index)];
  const SeqCoords &rc = refCoords();
  const int c0 = rc.colOf(f.lowest() + 1), c1 = rc.colOf(f.highest());
  if (c0 < 0 || c1 < c0) return;
  selTrack = SEL_REF;
  selStartCol = c0;
  selEndCol = c1;
  isSelecting = false;
  update();
}

void ContigWidget::copyFeatureSequence(int index) {
  if (index < 0 || index >= static_cast<int>(referenceFeatures.size())) return;
  QGuiApplication::clipboard()->setText(SeqFeatures::featureSequence(referenceFeatures[static_cast<size_t>(index)], refCoords().ungapped));
}

int ContigWidget::featureTable(const SeqFeature &f) const {
  const int t = GeneticCode::tableForNcbi(f.translTable);
  return t >= 0 ? t : translationTable;
}

void ContigWidget::translateFeature(int index) {
  if (index < 0 || index >= static_cast<int>(referenceFeatures.size())) return;
  const SeqFeature &f = referenceFeatures[static_cast<size_t>(index)];
  const bool cds = f.type == QLatin1String("CDS");
  // CDS — с /codon_start и /transl_table; остальные признаки — с первого основания, текущий код.
  const QString protein = GeneticCode::translate(SeqFeatures::featureSequence(f, refCoords().ungapped),
                                                 cds ? f.codonStart - 1 : 0, cds ? featureTable(f) : translationTable);
  showSequencePropertiesFor(protein, true, tr("feature %1").arg(f.name));
}

// Признак референса в координатах консенсуса; false — какая-то часть покрыта консенсусом не целиком.
bool ContigWidget::mapFeatureToConsensus(const SeqFeature &f, SeqFeature &out) const {
  const SeqCoords &cc = consCoords();
  if (cc.length() == 0) return false;
  const int consFirst = cc.colOf(1), consLast = cc.colOf(cc.length());
  out = f;
  out.parts.clear();
  for (const SeqFeature::Part &p : f.parts) {
    int c0, c1;
    if (!featurePartColumns(p, c0, c1) || c0 < consFirst || c1 > consLast) return false;
    const int start = cc.posAt(c0 - 1), end = cc.posAt(c1);   // основания консенсуса левее c0 и до c1 включительно
    if (end <= start) return false;
    out.parts.push_back({start, end});
  }
  return true;
}

// ---------- отличия от референса (шаг 6.6) ----------

std::vector<Variants::Event> ContigWidget::differences() const {
  if (!hasUserReference()) return {};
  std::vector<Variants::Read> reads;
  for (const AlignedTrack &tr : tracks) {
    if (!tr.inContig || tr.alignment.alignedRead.isEmpty()) continue;   // как в консенсусе
    Variants::Read r;
    r.row = tr.alignment.alignedRead;
    r.quality = columnQualities(tr.alignment.alignedRead, tr.originalData.qualityScores, tr.alignment.isReverseComplement);
    r.reverse = tr.alignment.isReverseComplement;
    reads.push_back(std::move(r));
  }
  return Variants::find(referenceSeq, consensusSeq, consensusQual, reads, referenceFeatures, translationTable);
}

bool ContigWidget::exportDifferencesTsv(const QString &filePath) const {
  if (!hasUserReference()) return false;
  QSaveFile f(filePath);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
  QTextStream out(&f);
  out << Variants::tsvHeader() << "\n";
  for (const Variants::Event &e : differences()) out << Variants::tsvLine(e) << "\n";
  out.flush();
  return f.commit();
}

void ContigWidget::showConsensusRange(int c0, int c1) {
  if (c0 < 0 || c1 < c0) return;
  selTrack = SEL_CONSENSUS;
  selStartCol = c0;
  selEndCol = c1;
  isSelecting = false;
  centerOnColumn((c0 + c1) / 2);
  update();
}

// ---------- праймеры (шаг 6.7) ----------

void ContigWidget::setPrimers(std::vector<Primer> list) {
  primerLibrary = std::move(list);
  ++primerRevision;
  primerTmCache.clear();
  refreshPrimerSites();
  update();
  emit primersChanged();
}

void ContigWidget::setTmConditions(const TmConditions &c) {
  tmCond = c;
  primerTmCache.clear();
  update();
  emit primersChanged();
}

double ContigWidget::primerTm(int index) const {
  if (index < 0 || index >= static_cast<int>(primerLibrary.size())) return std::nan("");
  if (primerTmCache.size() != primerLibrary.size()) {
    primerTmCache.assign(primerLibrary.size(), std::nan(""));
    for (size_t i = 0; i < primerLibrary.size(); ++i) {
      const TmCalc::NNResult r = TmCalc::nearestNeighbor(primerLibrary[i].seq.toStdString(), tmCond.naMM, tmCond.mgMM, tmCond.primerNM);
      if (r.valid) primerTmCache[i] = r.tm;
    }
  }
  return primerTmCache[static_cast<size_t>(index)];
}

int ContigWidget::primerSitesSource() const { return hasUserReference() ? 0 : 1; }

int ContigWidget::countPrimerSites(int primerIndex, int source) const {
  if (primerIndex < 0 || primerIndex >= static_cast<int>(primerLibrary.size())) return -1;
  if (source == 0 && !hasUserReference()) return -1;
  const QString &templ = source == 0 ? refCoords().ungapped : consCoords().ungapped;
  if (templ.isEmpty()) return -1;
  return static_cast<int>(Primers::findSites(templ, primerLibrary[static_cast<size_t>(primerIndex)].seq).size());
}

std::vector<PrimerSite> ContigWidget::primerSitesOf(int primerIndex, int source) const {
  if (primerIndex < 0 || primerIndex >= static_cast<int>(primerLibrary.size())) return {};
  if (source == 0 && !hasUserReference()) return {};
  const QString &templ = source == 0 ? refCoords().ungapped : consCoords().ungapped;
  if (templ.isEmpty()) return {};
  return Primers::findSites(templ, primerLibrary[static_cast<size_t>(primerIndex)].seq);
}

void ContigWidget::setShowPrimerSites(bool visible) {
  if (showPrimerSites == visible) return;
  showPrimerSites = visible;
  refreshPrimerSites();
  fitToWindowHeight();
  update();
  emit showPrimerSitesChanged(showPrimerSites);
}

void ContigWidget::refreshPrimerSites() {
  const int source = primerSitesSource();
  const QString &templ = source == 0 ? refCoords().ungapped : consCoords().ungapped;
  PrimerSiteCache &c = primerSiteCache;
  if (c.source != source || c.revision != primerRevision || c.templ != templ) {
    c.source = source;
    c.revision = primerRevision;
    c.templ = templ;
    c.sites.clear();
    for (size_t i = 0; i < primerLibrary.size() && !templ.isEmpty(); ++i) {
      if (!primerLibrary[i].show) continue;
      for (PrimerSite &s : Primers::findSites(templ, primerLibrary[i].seq)) { s.primer = static_cast<int>(i); c.sites.push_back(std::move(s)); }
    }
    std::stable_sort(c.sites.begin(), c.sites.end(), [](const PrimerSite &a, const PrimerSite &b) { return a.start < b.start; });
    // Дорожки: жадная упаковка по началу; не поместившиеся — в последнюю, полупрозрачно.
    c.lane.assign(c.sites.size(), 0);
    c.overflow.assign(c.sites.size(), 0);
    std::vector<int> laneEnd;
    for (size_t i = 0; i < c.sites.size(); ++i) {
      int lane = -1;
      for (int l = 0; l < static_cast<int>(laneEnd.size()); ++l) if (laneEnd[static_cast<size_t>(l)] <= c.sites[i].start) { lane = l; break; }
      if (lane < 0 && static_cast<int>(laneEnd.size()) < kMaxPrimerLanes) { lane = static_cast<int>(laneEnd.size()); laneEnd.push_back(0); }
      if (lane < 0) { c.lane[i] = kMaxPrimerLanes - 1; c.overflow[i] = 1; continue; }
      c.lane[i] = lane;
      laneEnd[static_cast<size_t>(lane)] = c.sites[i].end;
    }
    c.laneCount = static_cast<int>(laneEnd.size());
  }
  const int lanes = libraryPrimerLanes() + previewLaneCount;
  if (lanes != primerRowsLanes || source != primerRowsSource) {
    primerRowsLanes = lanes;
    primerRowsSource = source;
    rebuildHeaderLayout();
    updateLayoutGeometry();
  }
}

QString ContigWidget::templateSequence(int source) const {
  if (source == 0) return hasUserReference() ? refCoords().ungapped : QString();
  return consCoords().ungapped;
}

std::vector<int> ContigWidget::templateQuality(int source) const {
  if (source == 0) return {};
  const SeqCoords &cc = consCoords();
  std::vector<int> q;
  if (consensusQual.size() < static_cast<size_t>(consensusSeq.size())) return q;
  q.reserve(static_cast<size_t>(cc.length()));
  for (int pos = 1; pos <= cc.length(); ++pos) q.push_back(consensusQual[static_cast<size_t>(cc.colOf(pos))]);
  return q;
}

std::pair<int, int> ContigWidget::templateRange(int source, int c0, int c1) const {
  return (source == 0 ? refCoords() : consCoords()).ungappedRange(c0, c1);
}

int ContigWidget::templateColumn(int source, int pos) const {
  return (source == 0 ? refCoords() : consCoords()).colOf(pos + 1);
}

bool ContigWidget::selectedColumns(int &c0, int &c1) const {
  if (selTrack == SEL_NONE || selStartCol < 0 || selEndCol < 0) return false;
  c0 = std::min(selStartCol, selEndCol);
  c1 = std::max(selStartCol, selEndCol);
  return true;
}

void ContigWidget::setPrimerPreview(std::vector<PrimerPreview> list) {
  previewSites = std::move(list);
  // Дорожки: жадная упаковка по колонкам, не больше kMaxPrimerLanes; не поместившиеся — в последнюю.
  std::vector<size_t> order(previewSites.size());
  for (size_t i = 0; i < order.size(); ++i) order[i] = i;
  std::stable_sort(order.begin(), order.end(), [this](size_t a, size_t b) { return previewSites[a].c0 < previewSites[b].c0; });
  previewLane.assign(previewSites.size(), 0);
  std::vector<int> laneEnd;
  for (size_t i : order) {
    int lane = -1;
    for (int l = 0; l < static_cast<int>(laneEnd.size()); ++l)
      if (laneEnd[static_cast<size_t>(l)] < previewSites[i].c0) { lane = l; break; }
    if (lane < 0 && static_cast<int>(laneEnd.size()) < kMaxPrimerLanes) { lane = static_cast<int>(laneEnd.size()); laneEnd.push_back(-1); }
    if (lane < 0) lane = kMaxPrimerLanes - 1;
    previewLane[i] = lane;
    laneEnd[static_cast<size_t>(lane)] = std::max(laneEnd[static_cast<size_t>(lane)], previewSites[i].c1);
  }
  previewLaneCount = static_cast<int>(laneEnd.size());
  refreshPrimerSites();   // число строк шапки
  update();
}

bool ContigWidget::primerSiteColumns(const PrimerSite &s, int &c0, int &c1) const {
  const SeqCoords &tc = primerSiteCache.source == 0 ? refCoords() : consCoords();
  c0 = tc.colOf(s.start + 1);
  c1 = tc.colOf(s.end);
  return c0 >= 0 && c1 >= c0;
}

int ContigWidget::primerSiteAt(int x, int y) const {
  const HeaderRow *row = nullptr;
  for (const HeaderRow &r : headerRows)
    if (r.kind == HeaderRow::PrimerSites && y >= r.y && y < r.y + r.height) row = &r;
  const int col = getColFromX(x);
  if (!row || col < 0 || row->lane >= libraryPrimerLanes()) return -1;   // дальше — подобранные праймеры
  int found = -1;
  const PrimerSiteCache &c = primerSiteCache;
  for (size_t i = 0; i < c.sites.size(); ++i) {
    if (c.lane[i] != row->lane) continue;
    int a, b;
    if (primerSiteColumns(c.sites[i], a, b) && col >= a && col <= b && (found < 0 || !c.overflow[i])) found = static_cast<int>(i);
  }
  return found;
}

QString ContigWidget::primerSiteTooltip(const PrimerSite &s) const {
  if (s.primer < 0 || s.primer >= static_cast<int>(primerLibrary.size())) return {};
  const Primer &p = primerLibrary[static_cast<size_t>(s.primer)];
  QStringList lines;
  lines << p.name << tr("5'-%1-3' (%2 nt)").arg(p.seq).arg(p.seq.size());
  lines << tr("%1 %2..%3, %4 strand").arg(primerSiteCache.source == 0 ? tr("Reference") : tr("Consensus"))
               .arg(s.start + 1).arg(s.end).arg(s.reverse ? "−" : "+");
  lines << (s.mismatches.empty() ? tr("Exact match") : tr("%n mismatch(es)", nullptr, static_cast<int>(s.mismatches.size())));
  const double tm = primerTm(s.primer);
  if (!std::isnan(tm)) lines << tr("Tm %1 °C (Na⁺ %2 mM, Mg²⁺ %3 mM, primer %4 nM)").arg(tm, 0, 'f', 1)
                                    .arg(tmCond.naMM).arg(tmCond.mgMM).arg(tmCond.primerNM);
  if (!p.note.isEmpty()) lines << p.note;
  return lines.join(QLatin1Char('\n'));
}

void ContigWidget::selectPrimerSite(int index) {
  if (index < 0 || index >= static_cast<int>(primerSiteCache.sites.size())) return;
  int c0, c1;
  if (!primerSiteColumns(primerSiteCache.sites[static_cast<size_t>(index)], c0, c1)) return;
  selTrack = primerSiteCache.source == 0 ? SEL_REF : SEL_CONSENSUS;
  selStartCol = c0;
  selEndCol = c1;
  isSelecting = false;
  update();
}

// ---------- ORF (шаг 6.8) ----------

QString ContigWidget::orfSequence(int source) const {
  return source == 0 ? refCoords().ungapped : consCoords().ungapped;
}

bool ContigWidget::updateOrfCache(int source) const {
  OrfCache &c = orfCache[source == 0 ? 0 : 1];
  const QString &seq = source == 0 ? refCoords().ungapped : consCoords().ungapped;
  if (c.valid && c.seq == seq && c.table == translationTable && c.minAa == orfMinAa && c.mode == orfMode) return false;
  c.valid = true;
  c.seq = seq;
  c.table = translationTable;
  c.minAa = orfMinAa;
  c.mode = orfMode;
  c.orfs = seq.isEmpty() ? std::vector<Orfs::Orf>() : Orfs::findOrfs(seq, translationTable, orfMinAa, orfMode);
  // Дорожки: жадная упаковка по началу (ORF отсортированы); не поместившиеся — в последнюю, полупрозрачно.
  c.lane.assign(c.orfs.size(), 0);
  c.overflow.assign(c.orfs.size(), 0);
  std::vector<int> laneEnd;
  for (size_t i = 0; i < c.orfs.size(); ++i) {
    int lane = -1;
    for (int l = 0; l < static_cast<int>(laneEnd.size()); ++l) if (laneEnd[static_cast<size_t>(l)] <= c.orfs[i].start) { lane = l; break; }
    if (lane < 0 && static_cast<int>(laneEnd.size()) < kMaxOrfLanes) { lane = static_cast<int>(laneEnd.size()); laneEnd.push_back(0); }
    if (lane < 0) { c.lane[i] = kMaxOrfLanes - 1; c.overflow[i] = 1; continue; }
    c.lane[i] = lane;
    laneEnd[static_cast<size_t>(lane)] = c.orfs[i].end;
  }
  c.laneCount = static_cast<int>(laneEnd.size());
  return true;
}

const std::vector<Orfs::Orf> &ContigWidget::orfs(int source) const {
  updateOrfCache(source);
  return orfCache[source == 0 ? 0 : 1].orfs;
}

// Стрелки показаны — ORF нужны для раскладки шапки сейчас; иначе их посчитает вкладка «ORFs», когда
// станет видна (orfs() по запросу).
void ContigWidget::refreshOrfs() {
  bool layout = false;
  for (int s = 0; s < 2; ++s) {
    if (showOrfArrows[s]) updateOrfCache(s);
    const int lanes = showOrfArrows[s] ? orfCache[s].laneCount : 0;
    if (lanes != orfRowsLanes[s]) { orfRowsLanes[s] = lanes; layout = true; }
  }
  if (layout) { rebuildHeaderLayout(); updateLayoutGeometry(); }
  emit orfsChanged();
}

void ContigWidget::setOrfSettings(int minAa, Orfs::StartMode mode) {
  minAa = std::clamp(minAa, 1, 100000);
  if (minAa == orfMinAa && mode == orfMode) return;
  orfMinAa = minAa;
  orfMode = mode;
  refreshOrfs();
  update();
}

void ContigWidget::setShowOrfArrows(int source, bool visible) {
  const int s = source == 0 ? 0 : 1;
  if (showOrfArrows[s] == visible) return;
  showOrfArrows[s] = visible;
  refreshOrfs();
  fitToWindowHeight();
  update();
  emit showOrfArrowsChanged(s, visible);
}

bool ContigWidget::orfColumns(int source, const Orfs::Orf &o, int &c0, int &c1) const {
  const SeqCoords &sc = source == 0 ? refCoords() : consCoords();
  c0 = sc.colOf(o.start + 1);
  c1 = sc.colOf(o.end);
  return c0 >= 0 && c1 >= c0;
}

bool ContigWidget::orfAt(int x, int y, int &source, int &index) const {
  const HeaderRow *row = nullptr;
  for (const HeaderRow &r : headerRows)
    if (r.kind == HeaderRow::OrfArrows && y >= r.y && y < r.y + r.height) row = &r;
  const int col = getColFromX(x);
  if (!row || col < 0) return false;
  const OrfCache &c = orfCache[row->source];
  int found = -1;
  for (size_t i = 0; i < c.orfs.size(); ++i) {
    if (c.lane[i] != row->lane) continue;
    int a, b;
    if (orfColumns(row->source, c.orfs[i], a, b) && col >= a && col <= b && (found < 0 || !c.overflow[i])) found = static_cast<int>(i);
  }
  if (found < 0) return false;
  source = row->source;
  index = found;
  return true;
}

QString ContigWidget::orfTooltip(int source, const Orfs::Orf &o) const {
  const QString protein = Orfs::orfProtein(orfCache[source].seq, o, translationTable);
  const QString text = source == 0 ? tr("ORF %1 on the reference\n%2..%3 (%4 strand)\n%5 aa%6, %7 kDa")
                                    : tr("ORF %1 on the consensus\n%2..%3 (%4 strand)\n%5 aa%6, %7 kDa");
  return text.arg(Orfs::frameName(o.frame))
      .arg(o.start + 1).arg(o.end).arg(o.reverse ? "−" : "+").arg(o.aaLength)
      .arg(o.hasStop ? QString() : tr(", partial (no stop codon before the end)"))
      .arg(ProteinProps::molecularWeight(protein) / 1000.0, 0, 'f', 1);
}

void ContigWidget::selectOrf(int source, int index) {
  const std::vector<Orfs::Orf> &list = orfs(source);
  if (index < 0 || index >= static_cast<int>(list.size())) return;
  int c0, c1;
  if (!orfColumns(source, list[static_cast<size_t>(index)], c0, c1)) return;
  selTrack = source == 0 ? SEL_REF : SEL_CONSENSUS;
  selStartCol = c0;
  selEndCol = c1;
  isSelecting = false;
  centerOnColumn((c0 + c1) / 2);
  update();
}

// ---------- поиск: параметры и переход к позиции (шаг 6.9) ----------

void ContigWidget::setSearchOptions(const SeqSearch::Options &o) {
  searchOpts = o;
  searchOpts.mismatches = std::clamp(o.mismatches, 0, 3);
  searchMatches.clear();       // найденное по прежним параметрам больше не верно
  currentMatchIdx = -1;
  lastSearchQuery.clear();
}

QStringList ContigWidget::featureNames() const {
  QStringList names;
  for (const SeqFeature &f : referenceFeatures) if (!names.contains(f.name)) names << f.name;
  return names;
}

bool ContigWidget::goToPosition(const QString &text, QString *error) {
  QString t = text.trimmed();
  t.remove(QLatin1Char(',')).remove(QLatin1Char(' '));
  auto fail = [&](const QString &why) { if (error) *error = why; return false; };
  if (t.isEmpty()) return fail(tr("Enter a position, a column (c1234) or a feature name."));
  int col = -1, row = SEL_CONSENSUS;
  bool ok = false;
  if ((t.startsWith(QLatin1Char('c')) || t.startsWith(QLatin1Char('C'))) && t.size() > 1) {
    const int n = t.mid(1).toInt(&ok);
    if (ok) {
      if (n < 1 || n > getMaxCols()) return fail(tr("Column %1 is outside the alignment (1–%2).").arg(n).arg(getMaxCols()));
      col = n - 1;
      row = hasUserReference() ? SEL_REF : SEL_CONSENSUS;
    }
  }
  if (!ok) {
    const int n = t.toInt(&ok);
    if (ok) {
      const bool onRef = hasUserReference();
      const SeqCoords &sc = onRef ? refCoords() : consCoords();
      if (n < 1 || n > sc.length())
        return fail((onRef ? tr("Position %1 is outside the reference (1–%2).") : tr("Position %1 is outside the consensus (1–%2)."))
                        .arg(n).arg(sc.length()));
      col = sc.colOf(n);
      row = onRef ? SEL_REF : SEL_CONSENSUS;
    }
  }
  if (!ok) {   // имя признака
    for (size_t i = 0; i < referenceFeatures.size(); ++i)
      if (referenceFeatures[i].name.compare(text.trimmed(), Qt::CaseInsensitive) == 0) {
        selectFeature(static_cast<int>(i));
        centerOnColumn(selStartCol);
        return true;
      }
    return fail(tr("«%1» is neither a position nor a feature of the reference.").arg(text.trimmed()));
  }
  selTrack = row;
  selStartCol = selEndCol = col;
  isSelecting = false;
  centerOnColumn(col);
  update();
  return true;
}

// ---------- закладки (шаг 6.10) ----------

void ContigWidget::resolveBookmarks() {
  if (bookmarks.empty() || !hasUserReference()) return;
  const SeqCoords &rc = refCoords();
  bool changed = false;
  for (Bookmark &b : bookmarks) {
    if (b.refPos < 0) continue;
    const int c0 = rc.colOf(std::min(b.refPos, rc.length())), c1 = rc.colOf(std::min(b.refEnd, rc.length()));
    if (c0 < 0 || c1 < c0) continue;
    if (c0 != b.col || c1 - c0 + 1 != b.length) { b.col = c0; b.length = c1 - c0 + 1; changed = true; }
  }
  if (changed) {
    std::stable_sort(bookmarks.begin(), bookmarks.end(), [](const Bookmark &a, const Bookmark &b) { return a.col < b.col; });
    emit bookmarksChanged();
  }
}

int ContigWidget::bookmarkAt(int column) const {
  for (size_t i = 0; i < bookmarks.size(); ++i)
    if (column >= bookmarks[i].col && column < bookmarks[i].col + bookmarks[i].length) return static_cast<int>(i);
  return -1;
}

QString ContigWidget::bookmarkPosition(const Bookmark &b) const {
  if (b.refPos >= 0) return b.refEnd > b.refPos ? tr("Ref %1..%2").arg(b.refPos).arg(b.refEnd) : tr("Ref %1").arg(b.refPos);
  return b.length > 1 ? tr("col %1..%2").arg(b.col + 1).arg(b.col + b.length) : tr("col %1").arg(b.col + 1);
}

bool ContigWidget::addBookmark(int c0, int c1, const QString &note) {
  if (c1 < c0) std::swap(c0, c1);
  if (c0 < 0) return false;
  Bookmark b;
  b.col = c0;
  b.length = c1 - c0 + 1;
  b.note = note;
  if (hasUserReference()) {   // привязка к позициям референса: первая и последняя его основание в диапазоне
    const SeqCoords &rc = refCoords();
    const int from = rc.posAt(c0 - 1) + 1, to = rc.posAt(c1);
    if (to >= from && from >= 1) { b.refPos = from; b.refEnd = to; }
  }
  pushUndoState();
  auto it = std::upper_bound(bookmarks.begin(), bookmarks.end(), b, [](const Bookmark &x, const Bookmark &y) { return x.col < y.col; });
  currentBookmark = static_cast<int>(it - bookmarks.begin());
  bookmarks.insert(it, b);
  update();
  emit bookmarksChanged();
  emit statusMessage(tr("Bookmark added: %1").arg(bookmarkPosition(b)));
  return true;
}

void ContigWidget::removeBookmark(int index) {
  if (index < 0 || index >= static_cast<int>(bookmarks.size())) return;
  pushUndoState();
  const QString pos = bookmarkPosition(bookmarks[static_cast<size_t>(index)]);
  bookmarks.erase(bookmarks.begin() + index);
  currentBookmark = -1;
  update();
  emit bookmarksChanged();
  emit statusMessage(tr("Bookmark removed: %1").arg(pos));
}

void ContigWidget::setBookmarkNote(int index, const QString &note) {
  if (index < 0 || index >= static_cast<int>(bookmarks.size()) || bookmarks[static_cast<size_t>(index)].note == note) return;
  pushUndoState();
  bookmarks[static_cast<size_t>(index)].note = note;
  emit bookmarksChanged();
}

void ContigWidget::toggleBookmark() {
  int c0 = -1, c1 = -1;
  if (selTrack != SEL_NONE && selStartCol >= 0 && selEndCol >= 0) { c0 = std::min(selStartCol, selEndCol); c1 = std::max(selStartCol, selEndCol); }
  else if (hoverCol >= 0) c0 = c1 = hoverCol;
  if (c0 < 0) { emit statusMessage(tr("Select a range (or point at a column) to set a bookmark")); return; }
  const int existing = bookmarkAt(c0);
  if (existing >= 0) removeBookmark(existing);
  else addBookmark(c0, c1);
}

void ContigWidget::editBookmarkNote() {
  int index = -1;
  if (selStartCol >= 0) index = bookmarkAt(std::min(selStartCol, std::max(0, selEndCol)));
  if (index < 0) index = currentBookmark;
  if (index < 0 || index >= static_cast<int>(bookmarks.size())) { emit statusMessage(tr("No bookmark here")); return; }
  bool ok = false;
  const QString note = QInputDialog::getText(this, tr("Bookmark Note"), bookmarkPosition(bookmarks[static_cast<size_t>(index)]) + ":",
                                             QLineEdit::Normal, bookmarks[static_cast<size_t>(index)].note, &ok);
  if (ok) setBookmarkNote(index, note);
}

void ContigWidget::gotoBookmark(int index) {
  if (index < 0 || index >= static_cast<int>(bookmarks.size())) return;
  const Bookmark &b = bookmarks[static_cast<size_t>(index)];
  currentBookmark = index;
  selTrack = hasUserReference() ? SEL_REF : SEL_CONSENSUS;
  selStartCol = b.col;
  selEndCol = b.col + b.length - 1;
  isSelecting = false;
  centerOnColumn(b.col);
  update();
  emit statusMessage(tr("Bookmark %1 of %2: %3%4").arg(index + 1).arg(bookmarks.size()).arg(bookmarkPosition(b))
                         .arg(b.note.isEmpty() ? QString() : " — " + b.note));
}

void ContigWidget::nextBookmark() {
  if (bookmarks.empty()) { emit statusMessage(tr("No bookmarks")); return; }
  const int from = selStartCol >= 0 ? selStartCol : -1;
  int next = 0;
  for (int i = 0; i < static_cast<int>(bookmarks.size()); ++i) if (bookmarks[static_cast<size_t>(i)].col > from) { next = i; break; }
  if (from >= bookmarks.back().col) next = 0;   // после последней — снова первая
  gotoBookmark(next);
}

void ContigWidget::prevBookmark() {
  if (bookmarks.empty()) { emit statusMessage(tr("No bookmarks")); return; }
  const int from = selStartCol >= 0 ? selStartCol : std::numeric_limits<int>::max();
  int prev = static_cast<int>(bookmarks.size()) - 1;
  for (int i = static_cast<int>(bookmarks.size()) - 1; i >= 0; --i) if (bookmarks[static_cast<size_t>(i)].col < from) { prev = i; break; }
  if (from <= bookmarks.front().col) prev = static_cast<int>(bookmarks.size()) - 1;
  gotoBookmark(prev);
}

// ---------- экспорт (шаг 6.12) ----------

int ContigWidget::excludedReadCount() const {
  int n = 0;
  for (const AlignedTrack &t : tracks) if (!t.inContig) ++n;
  return n;
}

bool ContigWidget::exportAlignedFasta(const QString &path, bool includeExcluded) const {
  if (tracks.empty() && referenceSeq.isEmpty()) return false;
  std::vector<SeqExport::Record> rows;
  rows.push_back({hasUserReference() ? QStringLiteral("Reference") : QStringLiteral("Contig"), referenceSeq, {}});
  rows.push_back({QStringLiteral("Consensus"), consensusSeq, {}});
  for (const AlignedTrack &t : tracks) {
    if (t.alignment.alignedRead.isEmpty() || (!t.inContig && !includeExcluded)) continue;
    rows.push_back({t.fileName + (t.inContig ? QString() : QStringLiteral(" (excluded)")), t.alignment.alignedRead, {}});
  }
  int width = 0;
  for (const auto &r : rows) width = std::max(width, static_cast<int>(r.seq.size()));
  for (auto &r : rows) {
    r.seq.replace(QLatin1Char(' '), QLatin1Char('-'));   // удалённые основания — как гэпы
    r.seq = r.seq.leftJustified(width, QLatin1Char('-'));
    r.name.replace(QLatin1Char(' '), QLatin1Char('_'));
  }
  return SeqExport::writeFile(path, SeqExport::fasta(rows).toUtf8());
}

bool ContigWidget::exportReads(const QString &path, bool fastq, bool asAligned, QString *warning) const {
  if (tracks.empty()) return false;
  std::vector<SeqExport::Record> recs;
  int withoutQuality = 0;
  for (const AlignedTrack &t : tracks) {
    const Ab1Data &d = t.originalData;
    SeqExport::Record r;
    r.name = t.fileName;
    r.name.replace(QLatin1Char(' '), QLatin1Char('_'));
    for (int i = 0; i < d.sequence.size(); ++i) {
      const QChar c = d.sequence[i];
      if (c == QLatin1Char(' ') || c == QLatin1Char('-')) continue;   // удалённое основание
      r.seq += c.toUpper();
      if (!d.qualityScores.empty()) r.quality.push_back(i < static_cast<int>(d.qualityScores.size()) ? d.qualityScores[static_cast<size_t>(i)] : -1);
    }
    if (d.qualityScores.empty()) ++withoutQuality;
    if (asAligned && t.alignment.isReverseComplement) {
      r.seq = Ab1Parser::reverseComplement(r.seq);
      std::reverse(r.quality.begin(), r.quality.end());
    }
    recs.push_back(std::move(r));
  }
  if (warning) *warning = (fastq && withoutQuality > 0) ? tr("%1 of %2 reads have no quality values: Q20 written").arg(withoutQuality).arg(tracks.size()) : QString();
  return SeqExport::writeFile(path, (fastq ? SeqExport::fastq(recs) : SeqExport::fasta(recs)).toUtf8());
}

bool ContigWidget::exportConsensusFastq(const QString &path) const {
  SeqExport::Record r;
  r.name = QStringLiteral("ChromaZ_consensus");
  for (int c = 0; c < consensusSeq.size(); ++c) {
    if (consensusSeq[c] == QLatin1Char('-') || consensusSeq[c] == QLatin1Char(' ')) continue;
    r.seq += consensusSeq[c].toUpper();
    r.quality.push_back(c < static_cast<int>(consensusQual.size()) ? consensusQual[static_cast<size_t>(c)] : 0);
  }
  if (r.seq.isEmpty()) return false;
  return SeqExport::writeFile(path, SeqExport::fastq({r}).toUtf8());
}

bool ContigWidget::exportTraceScf(int track, const QString &path) const {
  if (track < 0 || track >= static_cast<int>(tracks.size())) return false;
  const AlignedTrack &t = tracks[static_cast<size_t>(track)];
  if (t.originalData.traceA.empty() && t.originalData.traceC.empty() && t.originalData.traceG.empty() && t.originalData.traceT.empty()) return false;
  return SeqExport::writeFile(path, SeqExport::scfV3(t.originalData, t.fileName));
}

int ContigWidget::exportAllTracesScf(const QString &dir) const {
  int written = 0;
  QSet<QString> used;
  for (int i = 0; i < static_cast<int>(tracks.size()); ++i) {
    QString base = QFileInfo(tracks[static_cast<size_t>(i)].fileName).completeBaseName();
    base.replace(QRegularExpression(QStringLiteral("[\\\\/:*?\"<>| \\[\\]]+")), QStringLiteral("_"));
    if (base.isEmpty()) base = QString("read_%1").arg(i + 1);
    QString name = base;
    for (int k = 2; used.contains(name); ++k) name = QString("%1_%2").arg(base).arg(k);
    used.insert(name);
    if (exportTraceScf(i, QDir(dir).filePath(name + "_edited.scf"))) ++written;
  }
  return written;
}

// ---------- векторный PDF и PNG фрагмента (шаг 6.13) ----------

QSize ContigWidget::fragmentSize(int c0, int c1, int onlyTrack) const {
  const int numCols = std::max(1, c1 - c0 + 1);
  const int w = static_cast<int>(numCols * scaleX) + leftMarginWidth;
  const int h = onlyTrack >= 0 ? headerHeight + 10 + rowHeight() : getTrackY(static_cast<int>(tracks.size())) + 20;
  return QSize(w, h);
}

// Как «Copy Selection as Image»: панель имён рисуется в точке c0·scaleX (подмена прокрутки), без
// линии наведения; подсветка выделения на рисунке не нужна.
void ContigWidget::paintFragment(QPainter &painter, int c0, int c1, int onlyTrack) {
  const int panelX = static_cast<int>(c0 * scaleX);
  const QSize sz = fragmentSize(c0, c1, onlyTrack);
  const int savedHover = hoverCol, savedSel = selTrack;
  hoverCol = -1;
  selTrack = SEL_NONE;
  scrollXOverride = panelX;
  if (onlyTrack < 0) {
    render(&painter, QPoint(0, 0), QRegion(panelX, 0, sz.width(), sz.height()), RenderFlags(DrawChildren));
  } else {
    const int headerH = headerHeight + 10;
    render(&painter, QPoint(0, 0), QRegion(panelX, 0, sz.width(), headerH), RenderFlags(DrawChildren));
    render(&painter, QPoint(0, headerH), QRegion(panelX, getTrackY(onlyTrack), sz.width(), rowHeight()), RenderFlags(DrawChildren));
  }
  scrollXOverride = -1;
  selTrack = savedSel;
  hoverCol = savedHover;
}

bool ContigWidget::exportFragmentPdf(const QString &path, int c0, int c1, int onlyTrack, QString *error) {
  if (c1 < c0) std::swap(c0, c1);
  c0 = std::max(0, c0);
  c1 = std::min(c1, getMaxCols() - 1);
  if (onlyTrack >= static_cast<int>(tracks.size())) onlyTrack = -1;
  const QSize px = fragmentSize(c0, c1, onlyTrack);
  // Страница по содержимому: px × 72/96 pt, поля 0; шире 14 400 pt (предел многих программ
  // просмотра PDF) — масштаб до этой ширины.
  double wPt = px.width() * 72.0 / 96.0, hPt = px.height() * 72.0 / 96.0;
  const double scale = wPt > 14400.0 ? 14400.0 / wPt : 1.0;
  wPt *= scale;
  hPt *= scale;
  QPdfWriter writer(path);
  writer.setCreator("ChromaZ");
  writer.setResolution(96);
  writer.setPageSize(QPageSize(QSizeF(wPt, hPt), QPageSize::Point, QString(), QPageSize::ExactMatch));
  writer.setPageMargins(QMarginsF(0, 0, 0, 0), QPageLayout::Point);
  QPainter painter;
  if (!painter.begin(&writer)) { if (error) *error = tr("The PDF file could not be opened for writing."); return false; }
  painter.scale(scale, scale);
  paintFragment(painter, c0, c1, onlyTrack);
  painter.end();
  return true;
}

bool ContigWidget::exportFragmentPng(const QString &path, int c0, int c1, int onlyTrack, double dpi, QString *error) {
  if (c1 < c0) std::swap(c0, c1);
  c0 = std::max(0, c0);
  c1 = std::min(c1, getMaxCols() - 1);
  if (onlyTrack >= static_cast<int>(tracks.size())) onlyTrack = -1;
  const QSize px = fragmentSize(c0, c1, onlyTrack);
  const double scale = dpi / 96.0;
  const QSize out(static_cast<int>(std::ceil(px.width() * scale)), static_cast<int>(std::ceil(px.height() * scale)));
  if (out.width() > 32767 || out.height() > 32767) {
    if (error) *error = tr("The image would be %1 × %2 pixels; select fewer columns or zoom out.").arg(out.width()).arg(out.height());
    return false;
  }
  QImage img(out, QImage::Format_ARGB32);
  if (img.isNull()) { if (error) *error = tr("Not enough memory for the image."); return false; }
  img.fill(Qt::white);
  img.setDotsPerMeterX(static_cast<int>(std::lround(dpi / 0.0254)));
  img.setDotsPerMeterY(static_cast<int>(std::lround(dpi / 0.0254)));
  QPainter painter(&img);
  painter.scale(scale, scale);
  paintFragment(painter, c0, c1, onlyTrack);
  painter.end();
  if (!img.save(path)) { if (error) *error = tr("The PNG file could not be written."); return false; }
  return true;
}

// Файл и флажок «Only the selected read» (доступен, когда выделение — в риде).
bool ContigWidget::selectionExportDialog(bool pdf, QString &path, bool &onlyRead) {
  QDialog dlg(this);
  dlg.setWindowTitle(pdf ? tr("Export Selection as PDF") : tr("Export Selection as PNG (300 dpi)"));
  auto *form = new QFormLayout(&dlg);
  auto *row = new QHBoxLayout();
  auto *edit = new QLineEdit(QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation))
                                 .filePath(pdf ? "ChromaZ_selection.pdf" : "ChromaZ_selection.png"), &dlg);
  auto *browse = new QPushButton(tr("Browse..."), &dlg);
  row->addWidget(edit, 1);
  row->addWidget(browse);
  form->addRow(tr("File:"), row);
  auto *only = new QCheckBox(tr("Only the selected read (header rows and this read)"), &dlg);
  only->setEnabled(selTrack >= 0 && selTrack < static_cast<int>(tracks.size()));
  form->addRow(only);
  const bool hasSel = selStartCol >= 0 && selEndCol >= 0;
  auto *hint = new QLabel(hasSel ? tr("Columns %1–%2").arg(std::min(selStartCol, selEndCol) + 1).arg(std::max(selStartCol, selEndCol) + 1)
                                 : tr("No selection: the whole alignment"), &dlg);
  form->addRow(hint);
  auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
  form->addRow(box);
  connect(browse, &QPushButton::clicked, &dlg, [&]() {
    const QString p = QFileDialog::getSaveFileName(&dlg, dlg.windowTitle(), edit->text(), pdf ? "PDF (*.pdf)" : "PNG (*.png)");
    if (!p.isEmpty()) edit->setText(QDir::toNativeSeparators(p));
  });
  connect(box, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
  connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
  if (dlg.exec() != QDialog::Accepted) return false;
  path = QDir::fromNativeSeparators(edit->text().trimmed());
  onlyRead = only->isEnabled() && only->isChecked();
  return !path.isEmpty();
}

void ContigWidget::exportSelectionPdfDialog() {
  QString path;
  bool onlyRead = false;
  if (!selectionExportDialog(true, path, onlyRead)) return;
  const bool hasSel = selStartCol >= 0 && selEndCol >= 0;
  const int c0 = hasSel ? std::min(selStartCol, selEndCol) : 0, c1 = hasSel ? std::max(selStartCol, selEndCol) : getMaxCols() - 1;
  QString why;
  if (!exportFragmentPdf(path, c0, c1, onlyRead ? selTrack : -1, &why)) QMessageBox::warning(this, tr("Export Selection as PDF"), why + "\n" + path);
  else emit statusMessage("PDF written: " + QDir::toNativeSeparators(path));
}

void ContigWidget::exportSelectionPngDialog() {
  QString path;
  bool onlyRead = false;
  if (!selectionExportDialog(false, path, onlyRead)) return;
  const bool hasSel = selStartCol >= 0 && selEndCol >= 0;
  const int c0 = hasSel ? std::min(selStartCol, selEndCol) : 0, c1 = hasSel ? std::max(selStartCol, selEndCol) : getMaxCols() - 1;
  QString why;
  if (!exportFragmentPng(path, c0, c1, onlyRead ? selTrack : -1, 300.0, &why)) QMessageBox::warning(this, tr("Export Selection as PNG"), why + "\n" + path);
  else emit statusMessage("PNG (300 dpi) written: " + QDir::toNativeSeparators(path));
}

std::vector<ContigWidget::TreeRow> ContigWidget::treeRows(bool withReference, bool withExcluded) const {
  std::vector<TreeRow> out;
  auto firstBase = [](const QString &r) {
    for (int i = 0; i < r.size(); ++i)
      if (r[i] != QLatin1Char('-') && r[i] != QLatin1Char(' ')) return i;
    return 0;
  };
  if (withReference && hasUserReference()) {
    TreeRow r;
    r.name = tr("Reference");
    r.row = referenceSeq;
    r.kind = TreeRow::Reference;
    r.firstColumn = firstBase(r.row);
    out.push_back(r);
  }
  for (const AlignedTrack &t : tracks) {
    if (!t.inContig && !withExcluded) continue;
    TreeRow r;
    r.name = t.fileName;
    r.row = t.alignment.alignedRead.isEmpty() ? t.originalData.sequence : t.alignment.alignedRead;
    r.uid = t.uid;
    r.kind = t.inContig ? TreeRow::ContigRead : TreeRow::ExcludedRead;
    r.firstColumn = firstBase(r.row);
    out.push_back(r);
  }
  return out;
}

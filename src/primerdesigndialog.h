#ifndef PRIMERDESIGNDIALOG_H
#define PRIMERDESIGNDIALOG_H

#include <QDialog>
#include <QPointer>
#include <functional>
#include <memory>
#include <utility>
#include <vector>
#include "primer3.h"
#include "primers.h"

class ContigWidget;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QStackedWidget;
class QTableWidget;
class QThread;
class QWidget;

// Окно «Design Primers» (шаг 6.16): пары праймеров для ПЦР вокруг цели, праймеры для секвенирования
// и проверка праймеров библиотеки программой Primer3 (внешняя, в пакеты не входит). Немодальное,
// одно на главное окно; Primer3 работает в фоновом потоке, «Cancel» его останавливает.
class PrimerDesignDialog : public QDialog {
  Q_OBJECT
public:
  enum Mode { Pcr = 0, Sequencing = 1, Check = 2 };
  struct Hooks {
    std::function<Primer3::Tool()> locate;                     // Primer3 с каталогом из настроек
    std::function<int(std::vector<Primer>)> addToLibrary;      // возвращает число добавленных
    std::function<QString()> projectName;                      // основа имён «<имя>_F1»; пусто — «Consensus»/«Reference»
    std::function<void()> showExternalTools;
    std::function<void()> showTmConditions;
  };
  PrimerDesignDialog(ContigWidget *contig, Hooks hooks, QWidget *parent = nullptr);
  ~PrimerDesignDialog() override;

  void setMode(Mode m);
  Mode mode() const;
  // Цель — выделение в окне выравнивания; false — выделения нет (цель не меняется).
  bool useSelection();
  // Цели в позициях шаблона (начало, длина), с 0; в поле — с 1, «от-до».
  void setTargets(const std::vector<std::pair<int, int>> &targets);
  std::vector<std::pair<int, int>> targets(QString *error = nullptr) const;
  int templateSource() const;          // 1 — консенсус, 0 — референс, -1 — шаблона нет
  void startDesign();                  // как кнопка «Design» / «Check»
  bool isRunning() const { return worker != nullptr; }
  int resultRows() const;
  // Режим «Check library primers»: отметить для проверки эти праймеры библиотеки (пусто — все).
  void setCheckedPrimers(const std::vector<int> &libraryIndexes);

signals:
  void designFinished(bool ok);        // результаты (или ошибка) показаны

protected:
  void closeEvent(QCloseEvent *event) override;
  void showEvent(QShowEvent *event) override;
  void hideEvent(QHideEvent *event) override;

private:
  struct Job;
  // Строка режима проверки: праймер библиотеки, его сайты на шаблоне и результат Primer3.
  struct CheckItem {
    QString name, seq, problem;        // problem — почему Primer3 не проверяет (пусто — проверяет)
    int library = -1;                  // номер в библиотеке
    bool ticked = true;                // отмечен для проверки
    std::vector<PrimerSite> sites;     // на шаблоне resultTemplate
    bool done = false;                 // проверен (oligo или error)
    Primer3::Oligo oligo;
    QString error;
    QString key() const { return name + QLatin1Char('\n') + seq; }
  };
  struct RowRef { int pair = -1; int oligo = -1; bool right = false; int check = -1; int number = 0; };

  void refreshTemplates();
  void rebuildCheckList();             // библиотека → checkItems (отметки и результаты сохраняются)
  void onModeChanged();
  void setStatus(const QString &text, bool error = false);
  void updateModeUi();
  void updateConditions();
  void onTemplateChanged();
  void onFinished();
  void showResults();
  void clearResults(const QString &message);
  void updatePreview();
  void addSelectedToLibrary();
  void copyTable();
  QString baseName() const;
  const Primer3::Oligo *oligoForRow(int row) const;

  QPointer<ContigWidget> contig;   // окно может пережить ContigWidget при закрытии программы
  Hooks hooks;
  QComboBox *templateCombo = nullptr, *modeCombo = nullptr;
  QLineEdit *targetEdit = nullptr;
  QPushButton *selectionBtn = nullptr;
  QStackedWidget *options = nullptr;
  QWidget *sharedBox = nullptr;
  QSpinBox *productMin = nullptr, *productMax = nullptr, *pairCount = nullptr, *readLength = nullptr;
  QSpinBox *sizeMin = nullptr, *sizeOpt = nullptr, *sizeMax = nullptr;
  QDoubleSpinBox *tmMin = nullptr, *tmOpt = nullptr, *tmMax = nullptr;
  QLabel *checkInfo = nullptr, *condLabel = nullptr, *status = nullptr;
  QPushButton *runBtn = nullptr, *cancelBtn = nullptr, *addBtn = nullptr, *copyBtn = nullptr;
  QPushButton *tickAllBtn = nullptr, *tickNoneBtn = nullptr;
  QTableWidget *table = nullptr;

  QThread *worker = nullptr;
  std::shared_ptr<Job> job;
  // Последние результаты и то, для чего они получены.
  std::vector<Primer3::Record> records;
  std::vector<CheckItem> checkItems;
  std::vector<RowRef> rowRefs;
  Mode resultMode = Pcr;
  int resultSource = -1;
  QString resultTemplate;
  QString resultBase;
};

#endif // PRIMERDESIGNDIALOG_H

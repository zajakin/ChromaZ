#ifndef LABCALCDIALOG_H
#define LABCALCDIALOG_H

#include <QDialog>
#include <QString>
#include <utility>
#include <vector>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QPlainTextEdit;
class QTabWidget;
class QTableWidget;

// Окно «Lab Calculators» (шаг 6.17): количество и копии нуклеиновой кислоты, лигирование, сборка из
// фрагментов, поглощение, разведение и навеска, OD600. Немодальное, одно на приложение; работает и без
// загруженных данных; результат пересчитывается при каждом изменении; последние значения — в настройках.
class LabCalcDialog : public QDialog {
  Q_OBJECT
public:
  explicit LabCalcDialog(QWidget *parent = nullptr);
  ~LabCalcDialog() override;
  // Подставить выделение: последовательность и тип (поля можно менять); её длина — и длина вставки
  // при лигировании. Открывает вкладку «Amount & Copies».
  void setSequence(const QString &seq);
  // Результаты текущей вкладки текстом («название<TAB>значение» по строкам) — как «Copy Results».
  QString resultsText() const;

protected:
  void hideEvent(QHideEvent *event) override;

private:
  using Rows = std::vector<std::pair<QString, QString>>;
  void recalcAmount();
  void recalcLigation();
  void recalcAssembly();
  void recalcAbsorbance();
  void recalcDilution();
  void recalcMolarity();
  void recalcOd();
  void showRows(QLabel *out, Rows &store, const Rows &rows, const QString &note = QString());
  void addFragmentRow(const QString &name, double length, double ngPerUl, bool vector);
  void loadSettings();
  void saveSettings() const;

  QTabWidget *tabs = nullptr;
  // Amount & Copies
  QPlainTextEdit *seqEdit = nullptr;
  QComboBox *formCombo = nullptr, *endCombo = nullptr, *epsMode = nullptr, *amountUnit = nullptr;
  QDoubleSpinBox *lengthSpin = nullptr, *epsSpec = nullptr, *amountValue = nullptr;
  QLabel *amountOut = nullptr;
  Rows amountRows;
  // Ligation
  QDoubleSpinBox *ligVectorNg = nullptr, *ligVectorLen = nullptr, *ligInsertLen = nullptr, *ligRatio = nullptr;
  QLabel *ligOut = nullptr;
  Rows ligRows;
  // Assembly
  QTableWidget *asmTable = nullptr;
  QDoubleSpinBox *asmVectorPmol = nullptr, *asmRatio = nullptr;
  QLabel *asmOut = nullptr;
  Rows asmRows;
  bool asmUpdating = false;
  // Absorbance
  QDoubleSpinBox *a260 = nullptr, *a280 = nullptr, *a230 = nullptr, *absDilution = nullptr, *absFactor = nullptr;
  QComboBox *absType = nullptr;
  QLabel *absOut = nullptr;
  Rows absRows;
  // Dilution & Molarity
  QDoubleSpinBox *dC1 = nullptr, *dV1 = nullptr, *dC2 = nullptr, *dV2 = nullptr;
  QComboBox *dUnknown = nullptr;
  QLabel *dOut = nullptr;
  Rows dRows;
  QDoubleSpinBox *mConc = nullptr, *mVol = nullptr, *mMw = nullptr;
  QComboBox *mConcUnit = nullptr, *mVolUnit = nullptr;
  QLabel *mOut = nullptr;
  Rows mRows;
  // OD600
  QDoubleSpinBox *od = nullptr, *odFactor = nullptr;
  QLabel *odOut = nullptr;
  Rows odRows;
};

#endif // LABCALCDIALOG_H

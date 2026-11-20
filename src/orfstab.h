#ifndef ORFSTAB_H
#define ORFSTAB_H

#include <QWidget>

class ContigWidget;
class QComboBox;
class QLabel;
class QSpinBox;
class QTableWidget;

// Вкладка «ORFs» нижней панели (шаг 6.8): ORF референса и консенсуса не короче заданной длины.
// Таблица заполняется, только когда вкладка видна.
class OrfsTab : public QWidget {
  Q_OBJECT
public:
  explicit OrfsTab(ContigWidget *contig, QWidget *parent = nullptr);
  void markStale();
  void syncSettings();   // поля «Min length» и «Starts» — по ContigWidget

public slots:
  void copyProtein();
  void copyDna();
  void showProperties();
  void exportProteinsDialog();
  bool exportProteins(const QString &path) const;   // все ORF таблицы, FASTA

signals:
  void settingsChanged();   // пользователь изменил минимальную длину или старты

protected:
  void showEvent(QShowEvent *event) override;

private:
  void populate();
  bool selectedOrf(int &source, int &index) const;
  ContigWidget *contig = nullptr;
  QTableWidget *table = nullptr;
  QLabel *summary = nullptr;
  QSpinBox *minLength = nullptr;
  QComboBox *starts = nullptr;
  bool stale = true;
  bool syncing = false;
};

#endif // ORFSTAB_H

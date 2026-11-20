#ifndef LABCALC_H
#define LABCALC_H

#include <map>
#include <string>
#include <vector>

// Лабораторные калькуляторы (шаг 6.17): собственный код по опубликованным формулам, без внешних
// программ и библиотек (и без Qt). Источник каждой константы — в комментарии и в справке окна.
namespace LabCalc {

// ---------- нуклеиновые кислоты ----------

enum class Molecule { DNA, RNA };
// 5'-конец цепи: OH (синтетический олигонуклеотид — по умолчанию), монофосфат, трифосфат (РНК после транскрипции).
enum class FivePrime { Hydroxyl, Phosphate, Triphosphate };

// Средние массы нуклеозидмонофосфатов, г/моль: те же, что в Biopython (Bio.Data.IUPACData), и в
// таблице Thermo Fisher «DNA and RNA Molecular Weights and Conversions» (там — с округлением до 0.1).
inline constexpr double kDAMP = 331.2218, kDCMP = 307.1971, kDGMP = 347.2212, kDTMP = 322.2085;
inline constexpr double kAMP = 347.2212, kCMP = 323.1965, kGMP = 363.2206, kUMP = 324.1813;
inline constexpr double kWater = 18.0153, kHPO3 = 79.9799;
inline constexpr double kAvogadro = 6.02214076e23;   // моль⁻¹, точное значение СИ (2019)

// Число оснований (пробелы, цифры, гэпы «-», «.» и переводы строк не считаются); -1 — есть символ,
// который не является кодом IUPAC.
int baseCount(const std::string &seq);
// Масса одной цепи: Σ NMP − (n − 1)·H₂O (цепь с 5'-фосфатом и 3'-OH); 5'-OH — ещё − HPO₃,
// 5'-трифосфат — ещё + 2·HPO₃. Вырожденное основание — среднее по возможным, N — по четырём; T в
// РНК считается как U, U в ДНК — как T. Пустая последовательность — 0; недопустимый символ — -1.
double strandMass(const std::string &seq, Molecule m, FivePrime end);
// Двухцепочечная форма: сумма цепи и комплементарной цепи (комплемент строится сам, тот же 5'-конец).
double duplexMass(const std::string &seq, Molecule m, FivePrime end);

enum class Form { ssDNA, dsDNA, ssRNA };
// Масса по длине, когда последовательность неизвестна (средний остаток из тех же масс, с 5'-фосфатами):
// оцДНК 308.95·N + 18.02, дцДНК 617.89·N + 36.03, РНК 321.44·N + 18.02.
double massFromLength(double n, Form f);

// ε260 олигонуклеотида по составу оснований (ATDBio, «Ultraviolet absorbance of oligonucleotides»):
// ДНК (15.4·nA + 7.4·nC + 11.5·nG + 8.7·nT)·0.9·1000, РНК (15.4·nA + 7.2·nC + 11.5·nG + 9.9·nU)·0.9·1000,
// л·моль⁻¹·см⁻¹; вырожденное основание — среднее. Недопустимый символ — -1.
double extinction260(const std::string &seq, Molecule m);
// Второй способ для оцДНК: 38 мкг в 1 OD260 (Cavaluzzi & Borer 2004, doi:10.1093/nar/gnh015; для
// неповторяющихся последовательностей с 40–80 % GC точнее предсказаний по составу и по соседям).
inline constexpr double kSsDnaUgPerOD = 38.0;

double nmolPerOD(double epsilon);              // 10⁶ / ε
double ugPerOD(double epsilon, double mw);     // нмоль в 1 OD · M / 1000
double ulFor100uM(double nmol);                // мкл для 100 мкМ: нмоль · 10
double pmolFromNg(double ng, double mw);       // нг · 1000 / M
double ngFromPmol(double pmol, double mw);
double copiesFromNg(double ng, double mw);     // нг · 10⁻⁹ · N_A / M
double ngFromCopies(double copies, double mw);

// Лигирование: нг вставки = нг вектора · (длина вставки / длина вектора) · (вставка : вектор).
double ligationInsertNg(double vectorNg, double vectorLength, double insertLength, double ratio);

// Сборка из фрагментов (Gibson, HiFi): масса дцДНК по длине (617.89·N + 36.03) → пмоль/мкл; вектору
// нужно vectorPmol, каждой вставке — vectorPmol · insertRatio; объём = пмоль / (пмоль/мкл).
struct Fragment {
  std::string name;
  double length = 0;          // п.н.
  double ngPerUl = 0;
  bool isVector = false;
};
struct FragmentAmount {
  double pmolPerUl = 0, pmol = 0, volumeUl = 0;   // концентрации нет — объём 0
};
std::vector<FragmentAmount> assembly(const std::vector<Fragment> &fragments, double vectorPmol, double insertRatio);

// Поглощение: мкг/мл = A260 · коэффициент · разведение. Коэффициенты — как в программах
// спектрофотометров NanoDrop (дцДНК 50, РНК 40, оцДНК 33; в справочной таблице Thermo для оцДНК — 37).
inline constexpr double kFactorDsDna = 50.0, kFactorRna = 40.0, kFactorSsDna = 33.0;
double concentrationFromA260(double a260, double factor, double dilution);

// Разведение C1·V1 = C2·V2: неизвестное — ровно одно значение < 0; false — неизвестных не одно или
// делить не на что (тогда значения не меняются).
bool solveDilution(double &c1, double &v1, double &c2, double &v2);
// Навеска: г = M (моль/л) · V (л) · MW (г/моль).
double gramsFor(double molar, double liters, double mw);
// OD600 → клеток в мл: E. coli ≈ 8·10⁸ на 1 OD600 (приближённо и зависит от прибора).
inline constexpr double kCellsPerOD600 = 8e8;
double cellsPerMl(double od600, double factor = kCellsPerOD600);

// ---------- белок ----------

// ε280 (ExPASy ProtParam; Pace et al. 1995): Trp 5500, Tyr 1490, цистин 125.
struct Extinction280 {
  double cystines = 0;        // все Cys образуют цистины: ⌊nCys/2⌋·125
  double reduced = 0;         // все Cys восстановлены
};
Extinction280 extinction280(const std::string &aa);
double abs01(double epsilon, double mw);       // Abs 0.1 % (1 г/л) = ε / M
// Заряд по Хендерсону–Хассельбаху с набором pK Bjellqvist (как ExPASy Compute pI/Mw; значения
// сверены с Biopython 1.85): N-конец 7.5, K 10.0, R 12.0, H 5.98; C-конец 3.55, D 4.05, E 4.45,
// C 9.0, Y 10.0; особые pK концов: C-концевой D 4.55, E 4.75; N-концевой A 7.59, M 7.0, S 6.93,
// P 8.36, T 6.82, V 7.44, E 7.7. Учитываются только буквы (прописные и строчные).
double chargeAtPh(const std::string &aa, double pH);
// pI — бисекция на [0, 14] до 0.0001. Пустая последовательность — NaN.
double isoelectricPoint(const std::string &aa);
// Аминокислотный состав: число каждой буквы (прописными).
std::map<char, int> composition(const std::string &aa);

} // namespace LabCalc

#endif // LABCALC_H

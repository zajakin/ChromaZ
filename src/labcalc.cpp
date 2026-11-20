#include "labcalc.h"
#include <cctype>
#include <cmath>
#include <limits>

namespace LabCalc {
namespace {

// Основания, которые обозначает код IUPAC (в порядке A, C, G, T/U); пусто — не код.
std::string expand(char c) {
  switch (std::toupper(static_cast<unsigned char>(c))) {
  case 'A': return "A";
  case 'C': return "C";
  case 'G': return "G";
  case 'T': case 'U': return "T";
  case 'R': return "AG";
  case 'Y': return "CT";
  case 'S': return "CG";
  case 'W': return "AT";
  case 'K': return "GT";
  case 'M': return "AC";
  case 'B': return "CGT";
  case 'D': return "AGT";
  case 'H': return "ACT";
  case 'V': return "ACG";
  case 'N': return "ACGT";
  default: return std::string();
  }
}

bool skipped(char c) {
  return std::isspace(static_cast<unsigned char>(c)) || std::isdigit(static_cast<unsigned char>(c)) || c == '-' || c == '.';
}

char complement(char b) {   // b — A/C/G/T
  switch (b) {
  case 'A': return 'T';
  case 'C': return 'G';
  case 'G': return 'C';
  default: return 'A';
  }
}

double nmp(char b, Molecule m) {   // b — A/C/G/T (T — U в РНК)
  if (m == Molecule::DNA) {
    switch (b) { case 'A': return kDAMP; case 'C': return kDCMP; case 'G': return kDGMP; default: return kDTMP; }
  }
  switch (b) { case 'A': return kAMP; case 'C': return kCMP; case 'G': return kGMP; default: return kUMP; }
}

// Σ NMP цепи (или комплементарной цепи); n — число оснований; false — недопустимый символ.
bool sumNmp(const std::string &seq, Molecule m, bool complementary, double &sum, int &n) {
  sum = 0;
  n = 0;
  for (char c : seq) {
    if (skipped(c)) continue;
    const std::string bases = expand(c);
    if (bases.empty()) return false;
    double s = 0;
    for (char b : bases) s += nmp(complementary ? complement(b) : b, m);
    sum += s / static_cast<double>(bases.size());
    ++n;
  }
  return true;
}

double endCorrection(FivePrime end) {
  switch (end) {
  case FivePrime::Hydroxyl: return -kHPO3;
  case FivePrime::Triphosphate: return 2.0 * kHPO3;
  default: return 0.0;
  }
}

double strand(const std::string &seq, Molecule m, FivePrime end, bool complementary) {
  double sum = 0;
  int n = 0;
  if (!sumNmp(seq, m, complementary, sum, n)) return -1.0;
  if (n == 0) return 0.0;
  return sum - (n - 1) * kWater + endCorrection(end);
}

double positivePart(double pH, double pK) { return 1.0 / (std::pow(10.0, pH - pK) + 1.0); }
double negativePart(double pH, double pK) { return 1.0 / (std::pow(10.0, pK - pH) + 1.0); }

std::string lettersUpper(const std::string &aa) {
  std::string s;
  for (char c : aa)
    if (std::isalpha(static_cast<unsigned char>(c))) s.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
  return s;
}

} // namespace

int baseCount(const std::string &seq) {
  int n = 0;
  for (char c : seq) {
    if (skipped(c)) continue;
    if (expand(c).empty()) return -1;
    ++n;
  }
  return n;
}

double strandMass(const std::string &seq, Molecule m, FivePrime end) { return strand(seq, m, end, false); }

double duplexMass(const std::string &seq, Molecule m, FivePrime end) {
  const double a = strand(seq, m, end, false), b = strand(seq, m, end, true);
  return a < 0 || b < 0 ? -1.0 : a + b;
}

double massFromLength(double n, Form f) {
  if (n <= 0) return 0.0;
  switch (f) {
  case Form::ssDNA: return 308.95 * n + 18.02;
  case Form::dsDNA: return 617.89 * n + 36.03;
  default: return 321.44 * n + 18.02;
  }
}

double extinction260(const std::string &seq, Molecule m) {
  // Коэффициенты на основание (мМ⁻¹·см⁻¹) по составу: A, C, G, T/U.
  const double eA = 15.4, eG = 11.5, eC = m == Molecule::DNA ? 7.4 : 7.2, eT = m == Molecule::DNA ? 8.7 : 9.9;
  double sum = 0;
  for (char c : seq) {
    if (skipped(c)) continue;
    const std::string bases = expand(c);
    if (bases.empty()) return -1.0;
    double s = 0;
    for (char b : bases) s += b == 'A' ? eA : b == 'C' ? eC : b == 'G' ? eG : eT;
    sum += s / static_cast<double>(bases.size());
  }
  return sum * 0.9 * 1000.0;
}

double nmolPerOD(double epsilon) { return epsilon > 0 ? 1e6 / epsilon : 0.0; }
double ugPerOD(double epsilon, double mw) { return nmolPerOD(epsilon) * mw / 1000.0; }
double ulFor100uM(double nmol) { return nmol * 10.0; }
double pmolFromNg(double ng, double mw) { return mw > 0 ? ng * 1000.0 / mw : 0.0; }
double ngFromPmol(double pmol, double mw) { return pmol * mw / 1000.0; }
double copiesFromNg(double ng, double mw) { return mw > 0 ? ng * 1e-9 * kAvogadro / mw : 0.0; }
double ngFromCopies(double copies, double mw) { return copies * mw / kAvogadro * 1e9; }

double ligationInsertNg(double vectorNg, double vectorLength, double insertLength, double ratio) {
  return vectorLength > 0 ? vectorNg * (insertLength / vectorLength) * ratio : 0.0;
}

std::vector<FragmentAmount> assembly(const std::vector<Fragment> &fragments, double vectorPmol, double insertRatio) {
  std::vector<FragmentAmount> out;
  out.reserve(fragments.size());
  for (const Fragment &f : fragments) {
    FragmentAmount a;
    const double mw = massFromLength(f.length, Form::dsDNA);
    a.pmolPerUl = pmolFromNg(f.ngPerUl, mw);
    a.pmol = f.isVector ? vectorPmol : vectorPmol * insertRatio;
    a.volumeUl = a.pmolPerUl > 0 ? a.pmol / a.pmolPerUl : 0.0;
    out.push_back(a);
  }
  return out;
}

double concentrationFromA260(double a260, double factor, double dilution) { return a260 * factor * dilution; }

bool solveDilution(double &c1, double &v1, double &c2, double &v2) {
  auto unknown = [](double v) { return std::isnan(v) || v < 0; };
  const int n = unknown(c1) + unknown(v1) + unknown(c2) + unknown(v2);
  if (n != 1) return false;
  if (unknown(c1)) { if (v1 <= 0) return false; c1 = c2 * v2 / v1; }
  else if (unknown(v1)) { if (c1 <= 0) return false; v1 = c2 * v2 / c1; }
  else if (unknown(c2)) { if (v2 <= 0) return false; c2 = c1 * v1 / v2; }
  else { if (c2 <= 0) return false; v2 = c1 * v1 / c2; }
  return true;
}

double gramsFor(double molar, double liters, double mw) { return molar * liters * mw; }
double cellsPerMl(double od600, double factor) { return od600 * factor; }

Extinction280 extinction280(const std::string &aa) {
  int w = 0, y = 0, c = 0;
  for (char ch : lettersUpper(aa)) {
    if (ch == 'W') ++w;
    else if (ch == 'Y') ++y;
    else if (ch == 'C') ++c;
  }
  Extinction280 e;
  e.reduced = 5500.0 * w + 1490.0 * y;
  e.cystines = e.reduced + 125.0 * (c / 2);
  return e;
}

double abs01(double epsilon, double mw) { return mw > 0 ? epsilon / mw : 0.0; }

double chargeAtPh(const std::string &aa, double pH) {
  const std::string s = lettersUpper(aa);
  if (s.empty()) return 0.0;
  double pKn = 7.5, pKc = 3.55;
  switch (s.front()) {
  case 'A': pKn = 7.59; break;
  case 'M': pKn = 7.0; break;
  case 'S': pKn = 6.93; break;
  case 'P': pKn = 8.36; break;
  case 'T': pKn = 6.82; break;
  case 'V': pKn = 7.44; break;
  case 'E': pKn = 7.7; break;
  default: break;
  }
  if (s.back() == 'D') pKc = 4.55;
  else if (s.back() == 'E') pKc = 4.75;
  double pos = positivePart(pH, pKn), neg = negativePart(pH, pKc);
  for (char c : s) {
    switch (c) {
    case 'K': pos += positivePart(pH, 10.0); break;
    case 'R': pos += positivePart(pH, 12.0); break;
    case 'H': pos += positivePart(pH, 5.98); break;
    case 'D': neg += negativePart(pH, 4.05); break;
    case 'E': neg += negativePart(pH, 4.45); break;
    case 'C': neg += negativePart(pH, 9.0); break;
    case 'Y': neg += negativePart(pH, 10.0); break;
    default: break;
    }
  }
  return pos - neg;
}

double isoelectricPoint(const std::string &aa) {
  if (lettersUpper(aa).empty()) return std::numeric_limits<double>::quiet_NaN();
  double lo = 0.0, hi = 14.0;   // заряд убывает с ростом pH
  while (hi - lo > 0.0001) {
    const double mid = (lo + hi) / 2.0;
    if (chargeAtPh(aa, mid) > 0.0) lo = mid;
    else hi = mid;
  }
  return (lo + hi) / 2.0;
}

std::map<char, int> composition(const std::string &aa) {
  std::map<char, int> m;
  for (char c : lettersUpper(aa)) ++m[c];
  return m;
}

} // namespace LabCalc

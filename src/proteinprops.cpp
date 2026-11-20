#include "proteinprops.h"

namespace ProteinProps {

double residueMass(QChar aa) {
  switch (aa.toUpper().toLatin1()) {
  case 'A': return 71.08; case 'R': return 156.19; case 'N': return 114.10;
  case 'D': return 115.09; case 'C': return 103.14; case 'E': return 129.12;
  case 'Q': return 128.13; case 'G': return 57.05;  case 'H': return 137.14;
  case 'I': return 113.16; case 'L': return 113.16; case 'K': return 128.17;
  case 'M': return 131.19; case 'F': return 147.18; case 'P': return 97.12;
  case 'S': return 87.08;  case 'T': return 101.11; case 'W': return 186.21;
  case 'Y': return 163.18; case 'V': return 99.13;  default: return 0.0;
  }
}

double molecularWeight(const QString &protein) {
  if (protein.isEmpty()) return 0.0;
  double mw = kWaterMass;
  for (QChar aa : protein) mw += residueMass(aa);
  return mw;
}

double kyteDoolittle(QChar aa) {
  switch (aa.toUpper().toLatin1()) {
  case 'A': return 1.8;  case 'R': return -4.5; case 'N': return -3.5;
  case 'D': return -3.5; case 'C': return 2.5;  case 'Q': return -3.5;
  case 'E': return -3.5; case 'G': return -0.4; case 'H': return -3.2;
  case 'I': return 4.5;  case 'L': return 3.8;  case 'K': return -3.9;
  case 'M': return 1.9;  case 'F': return 2.8;  case 'P': return -1.6;
  case 'S': return -0.8; case 'T': return -0.7; case 'W': return -0.9;
  case 'Y': return -1.3; case 'V': return 4.2;  default: return 0.0;
  }
}

} // namespace ProteinProps

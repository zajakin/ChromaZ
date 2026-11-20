#ifndef PROTEINPROPS_H
#define PROTEINPROPS_H

#include <QString>

// Свойства белка по однобуквенной последовательности. Только QtCore.
namespace ProteinProps {

// Средняя масса остатка аминокислоты в цепи, Да (масса аминокислоты минус вода); неизвестная
// буква — 0.
double residueMass(QChar aa);

// Масса воды, добавляемая к сумме остатков (концы цепи), Да.
inline constexpr double kWaterMass = 18.015;

// Средняя молекулярная масса белка: сумма остатков плюс вода; пустая последовательность — 0.
double molecularWeight(const QString &protein);

// Гидропатичность по шкале Кайта — Дулиттла; неизвестная буква — 0.
double kyteDoolittle(QChar aa);

} // namespace ProteinProps

#endif // PROTEINPROPS_H

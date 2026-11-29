#ifndef OUTILS_H
#define OUTILS_H

#include "Operateur.h"

namespace Outils {

int priorite(Operateur op);
bool estUnaire(Operateur op);
double calculerBinaire(double a, double b, Operateur op);
double calculerUnaire(double a, Operateur op);

} // namespace Outils

#endif

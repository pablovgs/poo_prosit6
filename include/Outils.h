#ifndef OUTILS_H
#define OUTILS_H

#include "Operateur.h"

namespace Outils {

// Retourne la priorité d'un opérateur :
// Addition / Soustraction : 1
// Multiplication / Division : 2
// Negation unaire : 3
// ParentheseOuvrante : 0 (marqueur de barrière)
int priorite(Operateur op);

// Indique si l'opérateur est unaire (true uniquement pour Negation).
bool estUnaire(Operateur op);

// Effectue un calcul binaire (a op b). Lève std::runtime_error si division par zéro.
double calculerBinaire(double a, double b, Operateur op);

// Effectue un calcul unaire (op a).
double calculerUnaire(double a, Operateur op);

} // namespace Outils

#endif // OUTILS_H

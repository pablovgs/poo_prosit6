#include "Outils.h"

#include <stdexcept>

namespace Outils {

int priorite(Operateur op) {
    switch (op) {
        case Operateur::Addition:
        case Operateur::Soustraction:
            return 1;
        case Operateur::Multiplication:
        case Operateur::Division:
            return 2;
        case Operateur::Negation:
            return 3;
        case Operateur::ParentheseOuvrante:
            return 0;
    }
    throw std::invalid_argument("Operateur inconnu lors du calcul de priorite");
}

bool estUnaire(Operateur op) {
    return op == Operateur::Negation;
}

double calculerBinaire(double a, double b, Operateur op) {
    switch (op) {
        case Operateur::Addition:
            return a + b;
        case Operateur::Soustraction:
            return a - b;
        case Operateur::Multiplication:
            return a * b;
        case Operateur::Division:
            if (b == 0.0) {
                throw std::runtime_error("Erreur mathematique : division par zero");
            }
            return a / b;
        default:
            throw std::invalid_argument("Operateur non binaire passe a calculerBinaire");
    }
}

double calculerUnaire(double a, Operateur op) {
    if (op == Operateur::Negation) {
        return -a;
    }
    throw std::invalid_argument("Operateur non unaire passe a calculerUnaire");
}

} // namespace Outils

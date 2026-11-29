#ifndef CALCULATRICE_H
#define CALCULATRICE_H

#include "Operateur.h"

#include <stack>
#include <string>

class Calculatrice {
private:
    std::stack<double> pileNombres;
    std::stack<Operateur> pileOperateurs;

    void appliquerOperation();
    void traiterOperateur(Operateur op);

public:
    double evaluer(const std::string& expression);
};

#endif

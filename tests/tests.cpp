#include "Calculatrice.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <string>

int reussis = 0;
int echoues = 0;

void tester(Calculatrice& calc, const std::string& expr, double attendu) {
    try {
        double resultat = calc.evaluer(expr);
        if (std::fabs(resultat - attendu) < 1e-9) {
            std::cout << "[OK]    " << expr << " = " << resultat << "\n";
            ++reussis;
        } else {
            std::cout << "[ECHEC] " << expr << " : attendu " << attendu
                      << ", obtenu " << resultat << "\n";
            ++echoues;
        }
    } catch (const std::exception& e) {
        std::cout << "[ECHEC] " << expr << " : erreur inattendue (" << e.what() << ")\n";
        ++echoues;
    }
}

void testerErreur(Calculatrice& calc, const std::string& expr) {
    try {
        double resultat = calc.evaluer(expr);
        std::cout << "[ECHEC] \"" << expr << "\" devait echouer (obtenu " << resultat << ")\n";
        ++echoues;
    } catch (const std::exception& e) {
        std::cout << "[OK]    \"" << expr << "\" -> erreur : " << e.what() << "\n";
        ++reussis;
    }
}

int main() {
    Calculatrice calc;

    std::cout << "=== Expressions valides ===\n";
    tester(calc, "2 + 3", 5);
    tester(calc, "8 - 3", 5);
    tester(calc, "2 + 3 * 4", 14);
    tester(calc, "(2 + 3) * 4", 20);
    tester(calc, "8 - 3 - 2", 3);
    tester(calc, "-5 + 3", -2);
    tester(calc, "5 * -2", -10);
    tester(calc, "3 + 4 * (2 - 1)", 7);
    tester(calc, "(5 + 3) * (4 - 2)", 16);
    tester(calc, "-(2 + 3)", -5);
    tester(calc, "--2", 2);
    tester(calc, "12.5 + 0.5", 13);
    tester(calc, "((2 + 3) * (4 - 1)) / 3", 5);

    std::cout << "\n=== Cas d'erreur ===\n";
    testerErreur(calc, "2 / 0");
    testerErreur(calc, "(2 + 3");
    testerErreur(calc, "2 +");
    testerErreur(calc, "2 * / 3");
    testerErreur(calc, "2 3");
    testerErreur(calc, "1.2.3");
    testerErreur(calc, "");
    testerErreur(calc, "2 + 3)");

    std::cout << "\nResultat : " << reussis << " reussis, " << echoues << " echoues.\n";
    return (echoues == 0) ? 0 : 1;
}

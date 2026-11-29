#include "Calculatrice.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <string>

namespace {

int testsReussis = 0;
int testsEchoues = 0;

void verifierResultat(Calculatrice& calc, const std::string& expression, double attendu) {
    const double epsilon = 1e-9;
    try {
        double obtenu = calc.evaluer(expression);
        if (std::fabs(obtenu - attendu) <= epsilon) {
            std::cout << "[OK]    \"" << expression << "\" = " << obtenu << "\n";
            ++testsReussis;
        } else {
            std::cout << "[ECHEC] \"" << expression << "\" -> attendu " << attendu
                      << ", obtenu " << obtenu << "\n";
            ++testsEchoues;
        }
    } catch (const std::exception& e) {
        std::cout << "[ECHEC] \"" << expression << "\" -> exception inattendue : "
                  << e.what() << "\n";
        ++testsEchoues;
    }
}

void verifierErreur(Calculatrice& calc, const std::string& expression, const std::string& raison) {
    try {
        double obtenu = calc.evaluer(expression);
        std::cout << "[ECHEC] \"" << expression << "\" (" << raison
                  << ") -> aucune erreur levee, resultat = " << obtenu << "\n";
        ++testsEchoues;
    } catch (const std::exception& e) {
        std::cout << "[OK]    \"" << expression << "\" (" << raison
                  << ") -> erreur detectee : " << e.what() << "\n";
        ++testsReussis;
    }
}

} // namespace

int main() {
    Calculatrice calc;

    std::cout << "=== 1. Tests des expressions valides obligatoires ===\n";
    verifierResultat(calc, "2 + 3", 5.0);
    verifierResultat(calc, "8 - 3", 5.0);
    verifierResultat(calc, "2 + 3 * 4", 14.0);
    verifierResultat(calc, "(2 + 3) * 4", 20.0);
    verifierResultat(calc, "8 - 3 - 2", 3.0);
    verifierResultat(calc, "-5 + 3", -2.0);
    verifierResultat(calc, "5 * -2", -10.0);
    verifierResultat(calc, "3 + 4 * (2 - 1)", 7.0);
    verifierResultat(calc, "(5 + 3) * (4 - 2)", 16.0);
    verifierResultat(calc, "-(2 + 3)", -5.0);
    verifierResultat(calc, "--2", 2.0);
    verifierResultat(calc, "12.5 + 0.5", 13.0);

    std::cout << "\n=== 2. Tests complementaires (imbrications, decimaux, espaces) ===\n";
    verifierResultat(calc, "0.75 * 4", 3.0);
    verifierResultat(calc, "((2 + 3) * (4 - 1)) / 3", 5.0);
    verifierResultat(calc, "-(2 + (3 * -4))", 10.0);
    verifierResultat(calc, "  12  /  4  /  3  ", 1.0);
    verifierResultat(calc, "-5", -5.0);
    verifierResultat(calc, "---2", -2.0);

    std::cout << "\n=== 3. Tests des cas d'erreur obligatoires ===\n";
    verifierErreur(calc, "2 / 0", "division par zero");
    verifierErreur(calc, "(2 + 3", "parenthese non fermee");
    verifierErreur(calc, "2 +", "expression terminee par un operateur");
    verifierErreur(calc, "2 * / 3", "deux operateurs binaires consecutifs");
    verifierErreur(calc, "2 3", "deux nombres consecutifs sans operateur");
    verifierErreur(calc, "1.2.3", "nombre decimal invalide");

    std::cout << "\n=== 4. Tests d'erreur complementaires ===\n";
    verifierErreur(calc, "", "expression vide");
    verifierErreur(calc, "   ", "espaces uniquement");
    verifierErreur(calc, "2 + 3)", "parenthese fermante en trop");
    verifierErreur(calc, "()", "parentheses vides");
    verifierErreur(calc, "2(3 + 4)", "operateur manquant avant parenthese");
    verifierErreur(calc, "2 / (5 - 5)", "division par zero evaluee");
    verifierErreur(calc, "2 + a", "caractere invalide");
    verifierErreur(calc, ".", "point decimal seul");

    std::cout << "\n=== Bilan ===\n";
    std::cout << "Tests reussis : " << testsReussis << "\n";
    std::cout << "Tests echoues : " << testsEchoues << "\n";

    return (testsEchoues == 0) ? 0 : 1;
}

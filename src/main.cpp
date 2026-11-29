#include "Calculatrice.h"

#include <exception>
#include <iostream>
#include <string>

int main() {
    Calculatrice calc;
    std::string ligne;

    std::cout << "=== Prosit 6 : Calculatrice arithmetique (C++17) ===\n";
    std::cout << "Entrez une expression arithmetique (ou 'q' pour quitter) :\n";

    while (true) {
        std::cout << "\n> ";
        if (!std::getline(std::cin, ligne)) {
            break;
        }
        if (ligne == "q" || ligne == "Q" || ligne == "quit" || ligne == "exit") {
            break;
        }

        try {
            double resultat = calc.evaluer(ligne);
            std::cout << "= " << resultat << "\n";
        } catch (const std::exception& e) {
            std::cout << "Erreur : " << e.what() << "\n";
        }
    }

    return 0;
}

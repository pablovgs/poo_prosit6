#include "Calculatrice.h"

#include <exception>
#include <iostream>
#include <string>

int main() {
    Calculatrice calc;
    std::string expression;

    std::cout << "CALCULATRICE PROSIT 6\n";

    while (true) {
        std::cout << "Entrez une expression (q pour quitter) : ";
        if (!std::getline(std::cin, expression) || expression == "q") {
            break;
        }

        try {
            const double resultat = calc.evaluer(expression);
            std::cout << "Résultat : " << resultat << "\n";
        } catch (const std::exception& e) {
            std::cout << "Erreur : " << e.what() << "\n";
        }
    }

    return 0;
}

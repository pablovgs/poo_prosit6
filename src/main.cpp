#include "Calculatrice.h"

#include <exception>
#include <iostream>
#include <string>

int main() {
    Calculatrice calc;
    std::string expression;

    std::cout << "Calculatrice Prosit 6 (tapez 'q' pour quitter)\n";

    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, expression) || expression == "q") {
            break;
        }

        try {
            std::cout << "= " << calc.evaluer(expression) << "\n";
        } catch (const std::exception& e) {
            std::cout << "Erreur : " << e.what() << "\n";
        }
    }

    return 0;
}

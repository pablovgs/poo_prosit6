#ifndef CALCULATRICE_H
#define CALCULATRICE_H

#include "Operateur.h"

#include <cstddef>
#include <stack>
#include <string>

class Calculatrice {
private:
    std::stack<double> pileNombres;
    std::stack<Operateur> pileOperateurs;

    // Vide les deux piles avant une nouvelle évaluation.
    void reinitialiser();

    // Dépile l'opérateur au sommet et l'applique aux opérandes correspondants.
    void appliquerOperation();

    // Gère les priorités avant d'empiler un nouvel opérateur.
    void traiterOperateur(Operateur op);

    // Résout toutes les opérations jusqu'à la parenthèse ouvrante correspondante.
    void traiterParentheseFermante();

    // Lit un nombre entier ou décimal complet à partir de la position index.
    double lireNombre(const std::string& expression, std::size_t& index) const;

public:
    // Évalue une expression arithmétique complète et retourne le résultat.
    double evaluer(const std::string& expression);
};

#endif // CALCULATRICE_H

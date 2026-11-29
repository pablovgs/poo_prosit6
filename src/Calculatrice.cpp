#include "Calculatrice.h"
#include "Outils.h"

#include <cctype>
#include <stdexcept>

void Calculatrice::reinitialiser() {
    while (!pileNombres.empty()) {
        pileNombres.pop();
    }
    while (!pileOperateurs.empty()) {
        pileOperateurs.pop();
    }
}

void Calculatrice::appliquerOperation() {
    if (pileOperateurs.empty()) {
        throw std::runtime_error("Aucun operateur a appliquer");
    }

    Operateur op = pileOperateurs.top();
    pileOperateurs.pop();

    if (Outils::estUnaire(op)) {
        if (pileNombres.empty()) {
            throw std::invalid_argument("Operande manquant pour l'operateur unaire");
        }
        double a = pileNombres.top();
        pileNombres.pop();
        pileNombres.push(Outils::calculerUnaire(a, op));
    } else {
        if (pileNombres.size() < 2) {
            throw std::invalid_argument("Operandes insuffisants pour l'operateur binaire");
        }
        // Attention à l'ordre LIFO : le sommet de la pile est l'opérande droit (b).
        double b = pileNombres.top();
        pileNombres.pop();
        double a = pileNombres.top();
        pileNombres.pop();
        pileNombres.push(Outils::calculerBinaire(a, b, op));
    }
}

void Calculatrice::traiterOperateur(Operateur op) {
    pileOperateurs.push(op);
}

void Calculatrice::traiterParentheseFermante() {
    throw std::runtime_error("Parentheses non encore implementees");
}

double Calculatrice::lireNombre(const std::string& expression, std::size_t& index) const {
    std::size_t debut = index;
    bool pointVu = false;
    bool chiffreVu = false;

    while (index < expression.size()) {
        unsigned char c = static_cast<unsigned char>(expression[index]);
        if (std::isdigit(c)) {
            chiffreVu = true;
            ++index;
        } else if (c == '.') {
            if (pointVu) {
                throw std::invalid_argument("Nombre decimal invalide : plusieurs points");
            }
            pointVu = true;
            ++index;
        } else {
            break;
        }
    }

    if (!chiffreVu) {
        throw std::invalid_argument("Nombre decimal invalide : aucun chiffre");
    }

    std::string texteNombre = expression.substr(debut, index - debut);
    return std::stod(texteNombre);
}

double Calculatrice::evaluer(const std::string& expression) {
    reinitialiser();

    std::size_t i = 0;
    while (i < expression.size()) {
        unsigned char c = static_cast<unsigned char>(expression[i]);
        if (std::isspace(c)) {
            ++i;
            continue;
        }
        if (std::isdigit(c) || c == '.') {
            pileNombres.push(lireNombre(expression, i));
            continue;
        }
        throw std::invalid_argument("Caractere non encore pris en charge");
    }

    if (pileNombres.empty()) {
        throw std::invalid_argument("Expression vide");
    }
    if (pileNombres.size() != 1) {
        throw std::invalid_argument("Expression invalide : operateur manquant");
    }

    return pileNombres.top();
}

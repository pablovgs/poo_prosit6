#include "Calculatrice.h"
#include "Outils.h"

#include <cstddef>
#include <stdexcept>

void Calculatrice::appliquerOperation() {
    Operateur op = pileOperateurs.top();
    pileOperateurs.pop();

    if (Outils::estUnaire(op)) {
        if (pileNombres.empty()) {
            throw std::invalid_argument("Operande manquant");
        }
        double a = pileNombres.top();
        pileNombres.pop();
        pileNombres.push(Outils::calculerUnaire(a, op));
    } else {
        if (pileNombres.size() < 2) {
            throw std::invalid_argument("Operandes manquants");
        }
        // En LIFO, on dépile d'abord b (à droite), puis a (à gauche).
        double b = pileNombres.top();
        pileNombres.pop();
        double a = pileNombres.top();
        pileNombres.pop();
        pileNombres.push(Outils::calculerBinaire(a, b, op));
    }
}

void Calculatrice::traiterOperateur(Operateur op) {
    // La négation unaire s'empile directement (ex: --2 = -(-2)).
    if (Outils::estUnaire(op)) {
        pileOperateurs.push(op);
        return;
    }

    // Tant que le sommet a une priorité >= et n'est pas '(', on calcule.
    while (!pileOperateurs.empty() &&
           pileOperateurs.top() != Operateur::ParentheseOuvrante &&
           Outils::priorite(pileOperateurs.top()) >= Outils::priorite(op)) {
        appliquerOperation();
    }
    pileOperateurs.push(op);
}

double Calculatrice::evaluer(const std::string& expression) {
    // Réinitialise les deux piles avant chaque calcul.
    pileNombres = {};
    pileOperateurs = {};

    // true au début, après '(' et après un opérateur.
    bool attendOperande = true;
    std::size_t i = 0;

    while (i < expression.size()) {
        char c = expression[i];

        if (c == ' ' || c == '\t') {
            ++i;
            continue;
        }

        // Lecture d'un nombre entier ou décimal.
        if ((c >= '0' && c <= '9') || c == '.') {
            if (!attendOperande) {
                throw std::invalid_argument("Operateur manquant entre deux nombres");
            }
            std::string texte;
            bool pointVu = false;
            bool chiffreVu = false;

            while (i < expression.size() &&
                   ((expression[i] >= '0' && expression[i] <= '9') || expression[i] == '.')) {
                if (expression[i] == '.') {
                    if (pointVu) {
                        throw std::invalid_argument("Nombre decimal invalide");
                    }
                    pointVu = true;
                } else {
                    chiffreVu = true;
                }
                texte += expression[i];
                ++i;
            }

            if (!chiffreVu) {
                throw std::invalid_argument("Nombre decimal invalide");
            }

            pileNombres.push(std::stod(texte));
            attendOperande = false;
            continue;
        }

        if (c == '(') {
            if (!attendOperande) {
                throw std::invalid_argument("Operateur manquant avant '('");
            }
            pileOperateurs.push(Operateur::ParentheseOuvrante);
            attendOperande = true;
            ++i;
            continue;
        }

        if (c == ')') {
            if (attendOperande) {
                throw std::invalid_argument("Parenthese fermante inattendue");
            }
            while (!pileOperateurs.empty() &&
                   pileOperateurs.top() != Operateur::ParentheseOuvrante) {
                appliquerOperation();
            }
            if (pileOperateurs.empty()) {
                throw std::invalid_argument("Parentheses non equilibrees");
            }
            pileOperateurs.pop(); // Retire '('
            attendOperande = false;
            ++i;
            continue;
        }

        if (c == '-') {
            if (attendOperande) {
                traiterOperateur(Operateur::Negation);
            } else {
                traiterOperateur(Operateur::Soustraction);
            }
            attendOperande = true;
            ++i;
            continue;
        }

        if (c == '+' || c == '*' || c == '/') {
            if (attendOperande) {
                throw std::invalid_argument("Operateur inattendu");
            }
            if (c == '+') {
                traiterOperateur(Operateur::Addition);
            } else if (c == '*') {
                traiterOperateur(Operateur::Multiplication);
            } else {
                traiterOperateur(Operateur::Division);
            }
            attendOperande = true;
            ++i;
            continue;
        }

        throw std::invalid_argument("Caractere invalide");
    }

    if (pileNombres.empty() && pileOperateurs.empty()) {
        throw std::invalid_argument("Expression vide");
    }
    if (attendOperande) {
        throw std::invalid_argument("Expression incomplete");
    }

    while (!pileOperateurs.empty()) {
        if (pileOperateurs.top() == Operateur::ParentheseOuvrante) {
            throw std::invalid_argument("Parentheses non equilibrees");
        }
        appliquerOperation();
    }

    if (pileNombres.size() != 1) {
        throw std::runtime_error("Expression invalide");
    }

    return pileNombres.top();
}

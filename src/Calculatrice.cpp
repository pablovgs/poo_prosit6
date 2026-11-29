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
    // La négation unaire est associative à droite (ex: --2 = -(-2)) :
    // on l'empile directement sans dépiler une éventuelle négation précédente.
    if (Outils::estUnaire(op)) {
        pileOperateurs.push(op);
        return;
    }

    // Les opérateurs binaires sont associatifs à gauche :
    // on exécute tout opérateur en attente de priorité supérieure ou égale,
    // sans jamais franchir une parenthèse ouvrante.
    while (!pileOperateurs.empty() &&
           pileOperateurs.top() != Operateur::ParentheseOuvrante &&
           Outils::priorite(pileOperateurs.top()) >= Outils::priorite(op)) {
        appliquerOperation();
    }
    pileOperateurs.push(op);
}

void Calculatrice::traiterParentheseFermante() {
    while (!pileOperateurs.empty() &&
           pileOperateurs.top() != Operateur::ParentheseOuvrante) {
        appliquerOperation();
    }

    if (pileOperateurs.empty()) {
        throw std::invalid_argument("Erreur de syntaxe : parentheses non equilibrees (')' sans '(')");
    }

    // Retire le marqueur de parenthèse ouvrante.
    pileOperateurs.pop();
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

    bool attendOperande = true;
    std::size_t i = 0;

    while (i < expression.size()) {
        unsigned char c = static_cast<unsigned char>(expression[i]);

        if (std::isspace(c)) {
            ++i;
            continue;
        }

        if (std::isdigit(c) || c == '.') {
            if (!attendOperande) {
                throw std::invalid_argument("Erreur de syntaxe : deux nombres consecutifs sans operateur");
            }
            pileNombres.push(lireNombre(expression, i));
            attendOperande = false;
            continue;
        }

        if (c == '(') {
            if (!attendOperande) {
                throw std::invalid_argument("Erreur de syntaxe : operateur manquant avant '('");
            }
            pileOperateurs.push(Operateur::ParentheseOuvrante);
            attendOperande = true;
            ++i;
            continue;
        }

        if (c == ')') {
            if (attendOperande) {
                throw std::invalid_argument("Erreur de syntaxe : parenthese fermante inattendue");
            }
            traiterParentheseFermante();
            attendOperande = false;
            ++i;
            continue;
        }

        if (c == '-') {
            if (attendOperande) {
                // Contexte unaire : début d'expression, après '(' ou après un opérateur.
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
                throw std::invalid_argument("Erreur de syntaxe : operateur binaire inattendu");
            }

            Operateur op = Operateur::Addition;
            if (c == '+') {
                op = Operateur::Addition;
            } else if (c == '*') {
                op = Operateur::Multiplication;
            } else {
                op = Operateur::Division;
            }

            traiterOperateur(op);
            attendOperande = true;
            ++i;
            continue;
        }

        throw std::invalid_argument("Erreur de syntaxe : caractere invalide dans l'expression");
    }

    if (pileNombres.empty() && pileOperateurs.empty()) {
        throw std::invalid_argument("Erreur de syntaxe : expression vide");
    }

    if (attendOperande) {
        throw std::invalid_argument("Erreur de syntaxe : expression incomplete");
    }

    while (!pileOperateurs.empty()) {
        if (pileOperateurs.top() == Operateur::ParentheseOuvrante) {
            throw std::invalid_argument("Erreur de syntaxe : parentheses non equilibrees ('(' sans ')')");
        }
        appliquerOperation();
    }

    if (pileNombres.size() != 1) {
        throw std::runtime_error("Erreur interne : resultat ambigu apres evaluation");
    }

    return pileNombres.top();
}

#ifndef OPERATEUR_H
#define OPERATEUR_H

// Opérateurs stockés dans la pile d'opérateurs.
// enum class permet de distinguer la soustraction (-) de la négation unaire (-x).
enum class Operateur {
    Addition,
    Soustraction,
    Multiplication,
    Division,
    Negation,
    ParentheseOuvrante
};

#endif

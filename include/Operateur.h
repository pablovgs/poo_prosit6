#ifndef OPERATEUR_H
#define OPERATEUR_H

// Représente les différents opérateurs manipulés par la calculatrice.
// L'utilisation d'un enum class permet de distinguer clairement
// la soustraction binaire de la négation unaire.
enum class Operateur {
    Addition,
    Soustraction,
    Multiplication,
    Division,
    Negation,
    ParentheseOuvrante
};

#endif // OPERATEUR_H

# Prosit 6 — Une vraie calculatrice (C++17)

Calculatrice arithmétique en C++ utilisant **deux piles `std::stack`** pour évaluer des expressions avec priorités, parenthèses et négation unaire.

---

## 1. Contexte et objectif

Dans le cadre du Prosit 6 (POO en C++), l'objectif est d'évaluer une expression mathématique écrite sous forme de texte (`std::string`), comme `3 + 4 * (2 - 1)` ou `-(2 + 3)`, en respectant :
- les 4 opérations (`+`, `-`, `*`, `/`) ;
- les priorités opératoires et l'associativité à gauche (`8 - 3 - 2 = 3`) ;
- les parenthèses simples et imbriquées ;
- la négation unaire (`-5`, `5 * -2`, `-(2 + 3)`, `--2`) ;
- la gestion des erreurs de base (division par zéro, parenthèses, syntaxe).

## 2. Fonctionnement des deux piles

La calculatrice repose sur deux piles de la STL (principe **LIFO** : dernier entré, premier sorti) :

1. **`std::stack<double> pileNombres`** : stocke les nombres lus et les résultats intermédiaires.
2. **`std::stack<Operateur> pileOperateurs`** : stocke les opérateurs en attente et les `(`.

Règles principales (lecture de gauche à droite) :
- **Nombre** → on l'empile sur `pileNombres`.
- **Opérateur binaire** (`+`, `-`, `*`, `/`) → tant que le sommet de `pileOperateurs` n'est pas `(` et a une priorité `>=`, on calcule ; puis on empile le nouvel opérateur.
- **Négation unaire** (`-` au début, après `(` ou après un opérateur) → priorité 3, on l'empile directement.
- **`(`** → on l'empile comme barrière sur `pileOperateurs`.
- **`)`** → on calcule tout jusqu'à `(`, puis on retire `(`.
- **Fin de l'expression** → on exécute les opérateurs restants ; le résultat est l'unique nombre restant dans `pileNombres`.

### Priorités

| Opérateur | `Operateur` | Priorité |
|---|---|---:|
| `(` | `ParentheseOuvrante` | 0 |
| `+`, `-` | `Addition`, `Soustraction` | 1 |
| `*`, `/` | `Multiplication`, `Division` | 2 |
| `-` (unaire) | `Negation` | 3 |

## 3. Comprendre l'algorithme : `3 + 4 * (2 - 1)`

| Étape | Lu | Action | `pileNombres` | `pileOperateurs` |
|---:|---|---|---|---|
| 1 | `3` | Empile `3` | `[3]` | `[]` |
| 2 | `+` | Empile `+` | `[3]` | `[+]` |
| 3 | `4` | Empile `4` | `[3, 4]` | `[+]` |
| 4 | `*` | `prio(+) < prio(*)` → empile `*` | `[3, 4]` | `[+, *]` |
| 5 | `(` | Empile `(` | `[3, 4]` | `[+, *, (]` |
| 6 | `2` | Empile `2` | `[3, 4, 2]` | `[+, *, (]` |
| 7 | `-` | Sommet est `(` → empile `-` | `[3, 4, 2]` | `[+, *, (, -]` |
| 8 | `1` | Empile `1` | `[3, 4, 2, 1]` | `[+, *, (, -]` |
| 9 | `)` | Calcule `2 - 1 = 1`, retire `(` | `[3, 4, 1]` | `[+, *]` |
| 10 | Fin | Calcule `4 * 1 = 4` | `[3, 4]` | `[+]` |
| 11 | Fin | Calcule `3 + 4 = 7` | `[7]` | `[]` |

Résultat : **`7`**.

## 4. Diagramme de classes UML

```mermaid
classDiagram
    class Operateur {
        <<enumeration>>
        Addition
        Soustraction
        Multiplication
        Division
        Negation
        ParentheseOuvrante
    }

    class Outils {
        <<namespace>>
        +priorite(op: Operateur) int
        +estUnaire(op: Operateur) bool
        +calculerBinaire(a: double, b: double, op: Operateur) double
        +calculerUnaire(a: double, op: Operateur) double
    }

    class Calculatrice {
        -pileNombres: std::stack~double~
        -pileOperateurs: std::stack~Operateur~
        +evaluer(expression: const std::string&) double
        -appliquerOperation() void
        -traiterOperateur(op: Operateur) void
    }

    Calculatrice --> Operateur
    Calculatrice ..> Outils
    Outils ..> Operateur
```

## 5. Choix techniques

- **`enum class Operateur`** : évite les confusions d'un simple `char` (permet de distinguer `Soustraction` et `Negation`) et empêche les conversions implicites en `int`.
- **`std::stack` plutôt qu'une pile maison** : structure déjà testée et fournie par la STL, sans gestion manuelle de mémoire, et dont l'interface (`push`, `pop`, `top`, `empty`) impose naturellement le fonctionnement LIFO.
- **`namespace Outils`** : sépare les calculs mathématiques simples de la gestion des piles dans `Calculatrice`.

## 6. Compilation et exécution

### Avec CMake
```bash
cmake -S . -B build
cmake --build build
./build/calculatrice
./build/tests_calculatrice
```

### Avec `g++`
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/Outils.cpp src/Calculatrice.cpp src/main.cpp -o calculatrice
g++ -std=c++17 -Wall -Wextra -Iinclude src/Outils.cpp src/Calculatrice.cpp tests/tests.cpp -o tests_calculatrice
./tests_calculatrice
```

### Avec MSVC (Windows)
```bat
cl /nologo /std:c++17 /EHsc /W4 /Iinclude /Fobuild\ /Febuild\calculatrice.exe src\Outils.cpp src\Calculatrice.cpp src\main.cpp
cl /nologo /std:c++17 /EHsc /W4 /Iinclude /Fobuild\ /Febuild\tests_calculatrice.exe src\Outils.cpp src\Calculatrice.cpp tests\tests.cpp
build\tests_calculatrice.exe
```

## 7. Exemples et tests

Tests exécutés dans [tests/tests.cpp](tests/tests.cpp) : **21 / 21 réussis** (13 expressions valides dont tous les cas obligatoires + 8 cas d'erreur : `2 / 0`, `(2 + 3`, `2 +`, `2 * / 3`, `2 3`, `1.2.3`, `""`, `2 + 3)`).

## 8. Limites connues

- Pas de multiplication implicite (`2(3)` est refusé, écrire `2 * (3)`).
- Pas de `+` unaire (`+5` est refusé).
- Pas d'opérateurs scientifiques (`^`, `sin`, `sqrt`).

Pour la préparation à l'oral, voir [docs/PRESENTATION.md](docs/PRESENTATION.md).

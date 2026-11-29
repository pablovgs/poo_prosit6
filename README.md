# Prosit 6 — Une vraie calculatrice (C++17)

Projet pédagogique de Programmation Orientée Objet (POO) en C++ : conception et implémentation d'une calculatrice arithmétique capable d'évaluer des expressions complètes à l'aide de **deux piles STL (`std::stack`)**.

---

## 1. Contexte du Prosit

Dans le cadre du Prosit 6, l'objectif est de dépasser la simple calculatrice à deux opérandes pour concevoir un véritable évaluateur d'expressions arithmétiques textuelles (par exemple `3 + 4 * (2 - 1)` ou `-(2 + 3) * 4`), en appliquant les bonnes pratiques de conception orientée objet en C++.

## 2. Problématique

Comment analyser et évaluer une expression arithmétique donnée sous forme de chaîne de caractères (`std::string`) tout en respectant :

- les priorités opératoires (`*` et `/` avant `+` et `-`) ;
- l'associativité à gauche des opérateurs binaires (`8 - 3 - 2 = 3`) ;
- les parenthèses simples et imbriquées ;
- la distinction entre le signe moins **binaire** (`8 - 3`) et le signe moins **unaire** (`-5`, `5 * -2`, `-(2 + 3)`, `--2`) ;
- la détection propre des erreurs de syntaxe et de calcul ?

## 3. Objectifs

- Concevoir une architecture modulaire, lisible et facile à expliquer.
- Utiliser une énumération fortement typée (`enum class Operateur`) pour représenter les opérateurs.
- Séparer les calculs élémentaires (`namespace Outils`) de la logique d'évaluation par piles (`class Calculatrice`).
- Évaluer les expressions en un seul passage à l'aide de deux `std::stack`.
- Gérer les erreurs via les exceptions standards C++ (`std::invalid_argument`, `std::runtime_error`).

## 4. Fonctionnement des deux piles

L'algorithme s'inspire de l'algorithme **Shunting-yard** d'Edsger Dijkstra, adapté pour une **évaluation directe** sans passer par une notation polonaise inverse intermédiaire :

1. **Pile des nombres (`std::stack<double> pileNombres`)** : stocke les valeurs numériques rencontrées et les résultats intermédiaires.
2. **Pile des opérateurs (`std::stack<Operateur> pileOperateurs`)** : stocke les opérateurs en attente d'exécution ainsi que les marqueurs de parenthèses ouvrantes `(`.

À la lecture de gauche à droite :
- Un **nombre** (entier ou décimal) est empilé sur `pileNombres`.
- Un **opérateur binaire** déclenche l'exécution des opérateurs en attente de priorité supérieure ou égale (sans franchir une parenthèse ouvrante), puis est empilé sur `pileOperateurs`.
- Une **parenthèse ouvrante `(`** est empilée comme barrière sur `pileOperateurs`.
- Une **parenthèse fermante `)`** exécute tous les opérateurs jusqu'à la parenthèse ouvrante correspondante, puis retire cette dernière.
- Un **signe moins unaire** (`Operateur::Negation`) est détecté par le contexte (début d'expression, après `(` ou après un opérateur) et empilé avec la priorité la plus élevée (3).

### Table des priorités

| Opérateur | Représentation (`Operateur`) | Priorité | Arite | Associativité |
|---|---|---:|---|---|
| `(` | `ParentheseOuvrante` | 0 | Marqueur | — |
| `+`, `-` | `Addition`, `Soustraction` | 1 | Binaire | Gauche |
| `*`, `/` | `Multiplication`, `Division` | 2 | Binaire | Gauche |
| `-` (unaire) | `Negation` | 3 | Unaire | Droite |

## 5. Comprendre l'algorithme : simulation de `3 + 4 * (2 - 1)`

Voici l'évolution pas à pas des deux piles (le sommet de chaque pile est à droite) :

| Étape | Élément lu | Action effectuée | `pileNombres` (bas → sommet) | `pileOperateurs` (bas → sommet) |
|---:|---|---|---|---|
| 1 | `3` | Empile `3` | `[3]` | `[]` |
| 2 | `+` | Pile opérateurs vide → empile `+` | `[3]` | `[+]` |
| 3 | `4` | Empile `4` | `[3, 4]` | `[+]` |
| 4 | `*` | `priorite(+) = 1 < priorite(*) = 2` → empile `*` | `[3, 4]` | `[+, *]` |
| 5 | `(` | Empile le marqueur `(` | `[3, 4]` | `[+, *, (]` |
| 6 | `2` | Empile `2` | `[3, 4, 2]` | `[+, *, (]` |
| 7 | `-` | Sommet est `(` (barrière) → empile `-` | `[3, 4, 2]` | `[+, *, (, -]` |
| 8 | `1` | Empile `1` | `[3, 4, 2, 1]` | `[+, *, (, -]` |
| 9 | `)` | Dépile `-`, calcule `2 - 1 = 1`, empile `1` ; retire `(` | `[3, 4, 1]` | `[+, *]` |
| 10 | Fin | Dépile `*`, calcule `4 * 1 = 4`, empile `4` | `[3, 4]` | `[+]` |
| 11 | Fin | Dépile `+`, calcule `3 + 4 = 7`, empile `7` | `[7]` | `[]` |

Résultat final au sommet de `pileNombres` : **`7`**.

## 6. Diagramme de classes UML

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
        -reinitialiser() void
        -appliquerOperation() void
        -traiterOperateur(op: Operateur) void
        -traiterParentheseFermante() void
        -lireNombre(expression: const std::string&, index: size_t&) double
    }

    Calculatrice --> Operateur : stocke dans pileOperateurs
    Calculatrice ..> Outils : utilise pour priorités et calculs
    Outils ..> Operateur : traite
```

## 7. Choix techniques

### Pourquoi `enum class Operateur` ?
- **Sécurité de typage** : contrairement à un `enum` C ou à un `char`, `enum class` évite les conversions implicites vers `int` et les collisions de noms.
- **Distinction explicite** : un seul caractère `'-'` ne suffit pas à savoir s'il s'agit d'une soustraction binaire ou d'une négation unaire. `Operateur::Soustraction` et `Operateur::Negation` lèvent toute ambiguïté.

### Pourquoi `std::stack` plutôt qu'une pile développée manuellement ?
- **Fiabilité et sécurité mémoire** : `std::stack` est un adaptateur de conteneur fourni par la STL (adossé par défaut à `std::deque`), testé, optimisé et sans gestion manuelle de pointeurs (`new`/`delete`), donc sans risque de fuite mémoire (principe RAII).
- **Interface contrainte et expressive** : `std::stack` n'expose que `push`, `pop`, `top`, `empty` et `size`. On garantit ainsi par construction que seules des opérations LIFO sont effectuées.
- **Priorité pédagogique** : dans le Prosit 6, la valeur ajoutée réside dans l'algorithme d'évaluation à deux piles et l'architecture POO, pas dans la réécriture d'une pile bas niveau.

### Pourquoi un namespace `Outils` séparé de `Calculatrice` ?
- **Responsabilité unique** : `Outils` ne connaît ni les piles ni le parsing ; il regroupe des fonctions mathématiques pures. `Calculatrice` gère exclusivement le parcours de l'expression et l'état des deux piles.

## 8. Fonctionnalités

- Opérations binaires : `+`, `-`, `*`, `/`
- Négation unaire : `-5`, `5 * -2`, `-(2 + 3)`, `--2`, `---2`
- Priorités opératoires et associativité à gauche (`8 - 3 - 2 = 3`, `12 / 4 / 3 = 1`)
- Parenthèses simples et imbriquées (`((2 + 3) * (4 - 1)) / 3 = 5`)
- Nombres entiers et décimaux (`12.5 + 0.5 = 13`, `0.75 * 4 = 3`)
- Gestion des espaces arbitraires dans les expressions
- Gestion complète des erreurs par exceptions :
  - division par zéro (directe ou après évaluation d'une sous-expression) ;
  - parenthèses non équilibrées ou vides ;
  - expression vide ;
  - deux opérateurs binaires consécutifs ;
  - expression se terminant par un opérateur ;
  - deux nombres consécutifs sans opérateur ;
  - nombre décimal mal formé (`1.2.3`, `.`) ;
  - caractère invalide.

## 9. Instructions de compilation

### Avec CMake (recommandé, multiplateforme)

```bash
cmake -S . -B build
cmake --build build
```

Exécution :
```bash
./build/calculatrice
./build/tests_calculatrice
# ou via CTest :
ctest --test-dir build --output-on-failure
```

### Avec `g++` (Linux / macOS / MinGW)

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/Outils.cpp src/Calculatrice.cpp src/main.cpp -o calculatrice
g++ -std=c++17 -Wall -Wextra -Iinclude src/Outils.cpp src/Calculatrice.cpp tests/tests.cpp -o tests_calculatrice
./tests_calculatrice
```

### Avec MSVC (`cl.exe`, Visual Studio Developer Command Prompt sur Windows)

```bat
mkdir build
cl /nologo /std:c++17 /EHsc /W4 /Iinclude /Fobuild\ /Febuild\calculatrice.exe src\Outils.cpp src\Calculatrice.cpp src\main.cpp
cl /nologo /std:c++17 /EHsc /W4 /Iinclude /Fobuild\ /Febuild\tests_calculatrice.exe src\Outils.cpp src\Calculatrice.cpp tests\tests.cpp
build\tests_calculatrice.exe
```

## 10. Exemples d'utilisation

```text
=== Prosit 6 : Calculatrice arithmetique (C++17) ===
Entrez une expression arithmetique (ou 'q' pour quitter) :

> 3 + 4 * (2 - 1)
= 7

> -(2 + 3) * 4
= -20

> 12.5 + 0.5
= 13

> 2 / 0
Erreur : Erreur mathematique : division par zero

> q
```

## 11. Tests réalisés

La suite de tests automatisés dans [tests/tests.cpp](tests/tests.cpp) vérifie **32 scénarios** (18 expressions valides et 14 cas d'erreur), tous exécutés et réussis (`32 / 32`) :

| Expression | Résultat attendu | Statut |
|---|---:|---|
| `2 + 3` | `5` | OK |
| `8 - 3` | `5` | OK |
| `2 + 3 * 4` | `14` | OK |
| `(2 + 3) * 4` | `20` | OK |
| `8 - 3 - 2` | `3` | OK |
| `-5 + 3` | `-2` | OK |
| `5 * -2` | `-10` | OK |
| `3 + 4 * (2 - 1)` | `7` | OK |
| `(5 + 3) * (4 - 2)` | `16` | OK |
| `-(2 + 3)` | `-5` | OK |
| `--2` | `2` | OK |
| `12.5 + 0.5` | `13` | OK |

Erreurs obligatoires vérifiées : `2 / 0`, `(2 + 3`, `2 +`, `2 * / 3`, `2 3`, `1.2.3` (plus 8 cas complémentaires : expression vide, espaces seuls, `2 + 3)`, `()`, `2(3 + 4)`, `2 / (5 - 5)`, `2 + a`, `.`).

## 12. Limites connues et améliorations possibles

- **Pas de multiplication implicite** : `2(3 + 4)` est volontairement rejeté ; il faut écrire `2 * (3 + 4)`.
- **Pas de signe `+` unaire** : `+5` est refusé (seule la négation unaire `-` est définie dans `Operateur`).
- **Pas d'opérateurs scientifiques** : puissance (`^`), modulo (`%`), fonctions (`sin`, `sqrt`) ou constantes (`pi`) ne sont pas inclus dans cette version.
- **Précision flottante** : les calculs utilisent `double` (IEEE 754), soumis aux imprécisions classiques des nombres flottants binaires (ex. `0.1 + 0.2`).

---

Pour la préparation à la soutenance orale, consulter [docs/PRESENTATION.md](docs/PRESENTATION.md).

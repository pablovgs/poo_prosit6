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
- Un nombre est empilé sur `pileNombres`.
- Un opérateur binaire déclenche l'exécution des opérateurs déjà en attente dont la priorité est supérieure ou égale (sans franchir une parenthèse ouvrante), puis est empilé.
- Une parenthèse ouvrante `(` est empilée comme barrière sur `pileOperateurs`.
- Une parenthèse fermante `)` vide et exécute tous les opérateurs jusqu'à la parenthèse ouvrante correspondante.
- Un signe moins unaire (`Operateur::Negation`) est empilé avec la priorité la plus élevée (3) et consomme un seul opérande.

## 5. Diagramme de classes UML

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

## 6. Choix techniques et justification d'architecture

### Pourquoi `enum class Operateur` ?
- **Sécurité de typage** : contrairement à un `enum` classique ou à des `char`, `enum class` évite les conversions implicites vers `int` et les collisions de noms.
- **Distinction claire entre `-` binaire et `-` unaire** : un simple `char` ne permet pas de distinguer `Soustraction` et `Negation` dans la pile d'opérateurs. Avec `enum class Operateur`, les deux cas sont explicites.

### Pourquoi `std::stack` plutôt qu'une pile développée manuellement ?
- **Fiabilité** : `std::stack` fait partie de la bibliothèque standard C++ (STL) ; elle est testée, optimisée et sans fuite mémoire (principe RAII).
- **Lisibilité** : son interface minimaliste (`push`, `pop`, `top`, `empty`, `size`) impose une discipline LIFO (*Last In, First Out*) qui correspond exactement au besoin de l'algorithme.
- **Focus pédagogique** : l'objectif du Prosit 6 est la logique d'évaluation d'expressions et la conception objet, pas la réimplémentation bas niveau d'une structure de données déjà fournie par la STL.

### Pourquoi séparer `Outils` et `Calculatrice` ?
- **Principe de responsabilité unique (SRP)** : le namespace `Outils` ne manipule aucune pile ; il fournit uniquement les règles mathématiques (priorités, calculs unaires et binaires). La classe `Calculatrice` gère l'analyse de l'expression et l'orchestration des deux piles.
- **Testabilité** : les fonctions de `Outils` sont pures et faciles à vérifier indépendamment.

## 7. Structure prévue du projet

```text
prosit6/
├── README.md
├── .gitignore
├── CMakeLists.txt
├── include/
│   ├── Operateur.h
│   ├── Outils.h
│   └── Calculatrice.h
├── src/
│   ├── Outils.cpp
│   ├── Calculatrice.cpp
│   └── main.cpp
├── tests/
│   └── tests.cpp
└── docs/
    └── PRESENTATION.md
```

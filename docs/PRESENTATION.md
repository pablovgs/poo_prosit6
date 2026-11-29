# Fiche de présentation orale — Prosit 6

Fiche complète pour expliquer le projet demain, le récupérer sur n'importe quel ordinateur, le compiler et lancer les tests.

---

## 1. Marche à suivre pour récupérer le projet et lancer les tests (sur n'importe quel PC)

### Étape 1 : Cloner le dépôt en local
```bash
git clone https://github.com/pablovgs/poo_prosit6.git
cd poo_prosit6
```

### Étape 2 : Compiler et lancer les tests (selon les outils installés sur le PC)

#### Option A — Avec CMake (Linux, macOS, Windows)
```bash
cmake -S . -B build
cmake --build build
```
Puis lancer les tests et la calculatrice :
- Sur **Linux / macOS** :
  ```bash
  ./build/tests_calculatrice
  ./build/calculatrice
  ```
- Sur **Windows** :
  ```bat
  build\tests_calculatrice.exe
  build\calculatrice.exe
  ```

#### Option B — Directement avec `g++` (Linux, macOS, Windows avec MinGW)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/Outils.cpp src/Calculatrice.cpp tests/tests.cpp -o tests_calculatrice
./tests_calculatrice

g++ -std=c++17 -Wall -Wextra -Iinclude src/Outils.cpp src/Calculatrice.cpp src/main.cpp -o calculatrice
./calculatrice
```

#### Option C — Directement avec `clang++` (macOS / Linux)
```bash
clang++ -std=c++17 -Wall -Wextra -Iinclude src/Outils.cpp src/Calculatrice.cpp tests/tests.cpp -o tests_calculatrice
./tests_calculatrice
```

#### Option D — Avec MSVC (`cl.exe`, Windows avec Visual Studio / Build Tools)
Ouvrir **x64 Native Tools Command Prompt for VS**, aller dans `poo_prosit6`, puis :
```bat
mkdir build
cl /nologo /std:c++17 /EHsc /W4 /Iinclude /Fobuild\ /Febuild\tests_calculatrice.exe src\Outils.cpp src\Calculatrice.cpp tests\tests.cpp
build\tests_calculatrice.exe

cl /nologo /std:c++17 /EHsc /W4 /Iinclude /Fobuild\ /Febuild\calculatrice.exe src\Outils.cpp src\Calculatrice.cpp src\main.cpp
build\calculatrice.exe
```

> **Pourquoi le code compile sur n'importe quel PC ?**  
> Il n'utilise **aucune bibliothèque externe** ni code spécifique à Windows ou Linux : uniquement du **C++17 standard** (`<stack>`, `<string>`, `<stdexcept>`, `<iostream>`, `<cmath>`, `<cstddef>`).

---

## 2. Explication des outils et concepts utilisés

| Outil / Concept | Rôle dans le projet (comment l'expliquer à l'oral) |
|---|---|
| **Git & GitHub** | Gestionnaire de versions qui enregistre l'historique du projet étape par étape (commits) et permet de sauvegarder/récupérer le code sur n'importe quel poste. |
| **`.gitignore`** | Fichier qui indique à Git de ne pas envoyer les fichiers générés lors de la compilation (`build/`, `.exe`, `.obj`, `.o`) sur GitHub. |
| **CMake (`CMakeLists.txt`)** | Outil de configuration multiplateforme qui décrit comment compiler le projet (fichiers sources, dossier `include/`, norme C++17) quel que soit le compilateur installé. |
| **Compilateur C++17 (`g++`, `clang++`, `cl.exe`)** | Traduit le code source C++ (`.cpp` + `.h`) en exécutable binaire. L'option `-Iinclude` (ou `/Iinclude`) lui indique où chercher les fichiers d'en-tête `.h`. |
| **Séparation `.h` / `.cpp`** | Les fichiers `.h` (*headers*) déclarent les classes, types et fonctions (l'interface) ; les fichiers `.cpp` contiennent le code réel (l'implémentation). Les gardes `#ifndef ... #define ... #endif` évitent d'inclure deux fois le même `.h`. |
| **`enum class Operateur`** | Énumération fortement typée : évite les conversions implicites en `int` et permet de distinguer clairement `-` binaire (`Soustraction`) de `-` unaire (`Negation`). |
| **`namespace Outils`** | Espace de noms qui regroupe les fonctions mathématiques pures (`priorite`, `estUnaire`, `calculerBinaire`, `calculerUnaire`) séparément de la classe `Calculatrice`. |
| **`std::stack` (STL)** | Adaptateur de conteneur de la bibliothèque standard C++ fonctionnant en **LIFO** (*Last In, First Out*). Évite de recoder une pile à la main et garantit aucune fuite mémoire. |
| **Exceptions (`throw`, `try`, `catch`)** | Mécanisme standard C++ pour signaler une erreur proprement (`std::invalid_argument` pour la syntaxe, `std::runtime_error` pour la division par zéro) sans faire planter le programme. |
| **Tests automatisés (`tests/tests.cpp`)** | Programme dédié qui vérifie automatiquement 21 cas (13 calculs valides + 8 cas d'erreur) après chaque modification du code. |

---

## 3. Architecture du code en 30 secondes

Le projet est découpé en **3 briques simples** :

1. **`enum class Operateur`** (`include/Operateur.h`) : les 6 symboles possibles dans la pile d'opérateurs (`Addition`, `Soustraction`, `Multiplication`, `Division`, `Negation`, `ParentheseOuvrante`).
2. **`namespace Outils`** (`include/Outils.h`, `src/Outils.cpp`) : 4 petites fonctions pures qui ne touchent jamais aux piles (`priorite`, `estUnaire`, `calculerBinaire`, `calculerUnaire`).
3. **`class Calculatrice`** (`include/Calculatrice.h`, `src/Calculatrice.cpp`) : possède les 2 piles `std::stack` et seulement **3 méthodes** :
   - `evaluer(expression)` *(publique)* : parcourt la chaîne caractère par caractère ;
   - `traiterOperateur(op)` *(privée)* : applique les priorités avant d'empiler `op` ;
   - `appliquerOperation()` *(privée)* : dépile 1 opérateur, dépile 1 ou 2 nombres, calcule avec `Outils` et rempile le résultat.

---

## 4. Comment fonctionne `std::stack` ?

Une pile est **LIFO** (*Last In, First Out* : dernier entré, premier sorti).

Les 4 méthodes à connaître :
- `push(x)` : ajoute `x` au sommet ;
- `top()` : lit le sommet sans le retirer ;
- `pop()` : retire le sommet (ne retourne rien) ;
- `empty()` : renvoie `true` si la pile est vide.

**Point important à dire à l'oral :**
Dans `appliquerOperation()`, pour `8 - 3`, `8` a été empilé avant `3`. Donc `3` est au sommet (`b`) et `8` est en dessous (`a`). On dépile donc **`b` en premier, puis `a`**, et on calcule `a - b`.

---

## 5. Priorités et associativité

```cpp
while (!pileOperateurs.empty() &&
       pileOperateurs.top() != Operateur::ParentheseOuvrante &&
       Outils::priorite(pileOperateurs.top()) >= Outils::priorite(op)) {
    appliquerOperation();
}
pileOperateurs.push(op);
```

- **Priorité (`>`)** : dans `2 * 3 + 4`, quand `+` (prio 1) arrive, `*` (prio 2) est exécuté avant.
- **Associativité à gauche (`>=`)** : dans `8 - 3 - 2`, quand le deuxième `-` (prio 1) arrive, le premier `-` (prio 1) est exécuté tout de suite (`8 - 3 = 5`), puis `5 - 2 = 3`.

---

## 6. Parenthèses

- `(` est empilée sur `pileOperateurs` et sert de **barrière** : les opérateurs avant `(` ne sont jamais exécutés tant qu'on est dedans.
- `)` dépile et exécute tous les opérateurs jusqu'à `(`, puis retire `(`.
- Les parenthèses imbriquées marchent automatiquement car chaque `)` ferme toujours la dernière `(` empilée.
- Si on arrive au bout de la pile sans trouver `(` (ou s'il reste une `(` à la fin), on lève une exception.

---

## 7. Négation unaire vs soustraction binaire

On utilise un seul booléen `attendOperande` :
- `attendOperande == true` au début, après `(` et après un opérateur → un `-` est une **`Negation`** (unaire, 1 opérande).
- `attendOperande == false` après un nombre ou `)` → un `-` est une **`Soustraction`** (binaire, 2 opérandes).

Exemples :
- `-5` → `-` au début → `Negation`.
- `5 * -2` → `-` après `*` → `Negation`.
- `-(2 + 3)` → `-` au début → `Negation` appliquée au résultat de `(2 + 3)`.
- `--2` → deux `Negation` empilées à la suite (associativité à droite) → `-(-2) = 2`.

---

## 8. Simulation rapide à faire au tableau : `3 + 4 * (2 - 1)`

1. `3` → `Nombres: [3]`
2. `+` → `Ops: [+]`
3. `4` → `Nombres: [3, 4]`
4. `*` (prio 2 > prio 1) → `Ops: [+, *]`
5. `(` → `Ops: [+, *, (]`
6. `2`, `-`, `1` → `Nombres: [3, 4, 2, 1]`, `Ops: [+, *, (, -]`
7. `)` → calcule `2 - 1 = 1`, retire `(` → `Nombres: [3, 4, 1]`, `Ops: [+, *]`
8. Fin → calcule `4 * 1 = 4`, puis `3 + 4 = 7` → **résultat = `7`**.

---

## 9. Limites et améliorations possibles

- **Limites** : pas de multiplication implicite (`2(3)`), pas de `+` unaire (`+5`), pas de puissance (`^`).
- **Améliorations** : ajouter la puissance `^` (associative à droite), ajouter des fonctions (`sqrt`, `sin`), ou afficher l'état des piles pas à pas.

# Guide de préparation à l'oral — Prosit 6 : Une vraie calculatrice

Ce document résume de manière claire et structurée tous les points techniques à savoir expliquer lors de la soutenance orale.

---

## 1. Explication du diagramme de classes

Le projet repose sur **trois briques simples et bien séparées** :

1. **`enum class Operateur`** (`include/Operateur.h`) : définit la liste fermée des symboles que la pile d'opérateurs peut contenir (`Addition`, `Soustraction`, `Multiplication`, `Division`, `Negation`, `ParentheseOuvrante`).
2. **`namespace Outils`** (`include/Outils.h`, `src/Outils.cpp`) : regroupe les fonctions utilitaires mathématiques (priorité, détection d'opérateur unaire, calcul binaire, calcul unaire). Il ne stocke aucun état et ne manipule aucune pile.
3. **`class Calculatrice`** (`include/Calculatrice.h`, `src/Calculatrice.cpp`) : encapsule les deux piles (`pileNombres` et `pileOperateurs`) et orchestre toute l'évaluation d'une expression via sa méthode publique `evaluer(const std::string&)`.

**Relations UML à expliquer à l'oral :**
- `Calculatrice` **utilise et stocke** `Operateur` (flèche d'association vers `Operateur` via `pileOperateurs`).
- `Calculatrice` **dépend** de `Outils` (flèche en pointillés `..>`) pour connaître les priorités et exécuter les calculs.
- `Outils` **dépend** de `Operateur` car ses fonctions prennent un `Operateur` en paramètre.

---

## 2. Rôle de chaque classe, type et fonction

### `enum class Operateur`
Représente chaque opérateur de façon typée et lisible dans la pile d'opérateurs.

### `namespace Outils`
- `priorite(Operateur op)` : retourne un entier indiquant la priorité (`0` pour `(`, `1` pour `+`/`-`, `2` pour `*`/`/`, `3` pour la négation unaire).
- `estUnaire(Operateur op)` : retourne `true` si l'opérateur ne consomme qu'un seul nombre (`Negation`), `false` sinon.
- `calculerBinaire(double a, double b, Operateur op)` : effectue `a + b`, `a - b`, `a * b` ou `a / b`, en vérifiant que `b != 0.0` pour la division (sinon lève `std::runtime_error`).
- `calculerUnaire(double a, Operateur op)` : retourne `-a` pour `Operateur::Negation`.

### `class Calculatrice`
- **Attributs privés** :
  - `std::stack<double> pileNombres` : stocke les opérandes et résultats intermédiaires.
  - `std::stack<Operateur> pileOperateurs` : stocke les opérateurs en attente et les `(`.
- **Méthode publique** :
  - `evaluer(const std::string& expression)` : point d'entrée principal. Parcourt la chaîne caractère par caractère et retourne le résultat final.
- **Méthodes privées** :
  - `reinitialiser()` : vide les deux piles au début de chaque appel à `evaluer` (indispensable pour réutiliser la même instance, surtout après une erreur).
  - `lireNombre(expression, index)` : lit un entier ou un décimal complet (ex. `12.5`), rejette les formats invalides (`1.2.3`, `.`) et convertit en `double` via `std::stod`.
  - `traiterOperateur(Operateur op)` : gère les priorités avant d'empiler `op`.
  - `traiterParentheseFermante()` : exécute les opérations en attente jusqu'à la `(` correspondante puis retire cette `(`.
  - `appliquerOperation()` : dépile l'opérateur au sommet de `pileOperateurs`, dépile 1 ou 2 nombres dans `pileNombres`, appelle `Outils` et rempile le résultat.

---

## 3. Fonctionnement de `std::stack`

Une pile fonctionne selon le principe **LIFO** (*Last In, First Out* — dernier entré, premier sorti), comme une pile d'assiettes : on n'accède qu'à l'élément du sommet.

En C++, `std::stack<T>` est un **adaptateur de conteneur** de la STL (`#include <stack>`). Par défaut, il utilise un `std::deque<T>` en interne, mais restreint son interface aux seules opérations d'une pile.

### Les 4 méthodes essentielles
- **`push(valeur)`** : ajoute un élément au sommet de la pile.
- **`top()`** : lit l'élément au sommet **sans le retirer** (attention : appeler `top()` sur une pile vide est un comportement indéfini, d'où la vérification préalable avec `empty()`).
- **`pop()`** : retire l'élément au sommet **sans le retourner** (en C++, `top()` et `pop()` sont séparés pour des raisons de sécurité aux exceptions).
- **`empty()`** : retourne `true` si la pile est vide, `false` sinon. (On utilise aussi `size()` pour vérifier qu'il y a au moins 2 opérandes avant un calcul binaire, ou exactement 1 résultat à la fin.)

**Piège classique à mentionner à l'oral :**
Lors d'une opération binaire comme `8 - 3`, on empile d'abord `8`, puis `3`. Le sommet de la pile est donc **`3`** (l'opérande de droite `b`), et le nombre en dessous est **`8`** (l'opérande de gauche `a`). Il faut donc dépiler `b` **avant** `a` pour calculer `a - b` et non `b - a` !

---

## 4. Gestion des priorités et de l'associativité

Lorsqu'un **opérateur binaire** `op` arrive :
```cpp
while (!pileOperateurs.empty() &&
       pileOperateurs.top() != Operateur::ParentheseOuvrante &&
       Outils::priorite(pileOperateurs.top()) >= Outils::priorite(op)) {
    appliquerOperation();
}
pileOperateurs.push(op);
```

- **Pourquoi `>` ?** Pour la priorité : dans `2 * 3 + 4`, quand `+` (priorité 1) arrive, `*` (priorité 2) est exécuté avant d'empiler `+`.
- **Pourquoi `>=` (et pas seulement `>`) ?** Pour l'**associativité à gauche** : dans `8 - 3 - 2`, quand le second `-` (priorité 1) arrive, le premier `-` (priorité 1) a une priorité supérieure **ou égale**, donc `8 - 3 = 5` est calculé tout de suite, puis `5 - 2 = 3`. Si on avait mis `>`, on aurait calculé `8 - (3 - 2) = 7`, ce qui est faux !

---

## 5. Gestion des parenthèses

- Quand on lit `(` : on l'empile sur `pileOperateurs`. Elle sert de **barrière** : la boucle de `traiterOperateur` s'arrête dès qu'elle rencontre `ParentheseOuvrante`. Ainsi, les opérateurs situés avant la parenthèse ne peuvent pas être exécutés tant que la parenthèse n'est pas fermée.
- Quand on lit `)` : on dépile et on exécute tous les opérateurs jusqu'à retrouver `ParentheseOuvrante`, puis on dépile cette parenthèse ouvrante. Si la pile se vide sans trouver de `(`, c'est une erreur de parenthésage (`)` en trop).
- À la fin de l'expression : si on retrouve une `ParentheseOuvrante` en vidant la pile d'opérateurs, c'est qu'une parenthèse n'a jamais été fermée (`(` en trop).

Les **parenthèses imbriquées** fonctionnent naturellement grâce à la structure de pile : chaque `)` ferme toujours la `(` la plus récente.

---

## 6. Différence entre opérateurs unaires et binaires

- Un **opérateur binaire** (`+`, `-`, `*`, `/`) prend **deux opérandes** : `a op b`. Il apparaît toujours **après** un nombre ou une parenthèse fermante `)`.
- Un **opérateur unaire** (`Negation`, représenté par `-`) prend **un seul opérande** : `-a`. Il apparaît dans trois contextes précis :
  1. au tout début de l'expression (`-5`) ;
  2. juste après une parenthèse ouvrante (`(-5)`, `-(2 + 3)`) ;
  3. juste après un autre opérateur (`5 * -2`, `--2`).

Dans le code, un simple booléen `attendOperande` résume ces trois cas en un seul :
- `attendOperande == true` au début, après `(` et après tout opérateur → un `-` est alors une **négation unaire**.
- `attendOperande == false` après un nombre ou `)` → un `-` est alors une **soustraction binaire**.

Enfin, la négation unaire est **associative à droite** (`--2` vaut `-(-2) = 2`) : quand une `Negation` arrive, on l'empile directement sans dépiler une `Negation` déjà présente au sommet.

---

## 7. Pourquoi `enum class` plutôt qu'un `enum` classique ou un `char` ?

1. **Distinguer `-` binaire et `-` unaire** : avec un `char`, les deux seraient représentés par `'-'`. Avec `enum class Operateur`, on a `Operateur::Soustraction` et `Operateur::Negation`.
2. **Typage fort** : un `enum class` ne se convertit pas implicitement en entier (`int`), ce qui évite les bugs silencieux.
3. **Portée propre** : les valeurs sont préfixées par `Operateur::`, ce qui évite toute collision de noms dans le projet.

---

## 8. Simulation complète des piles sur `-(2 + 3) * 4`

Cette simulation combine négation unaire, parenthèses et priorité binaire :

| Étape | Caractère | `attendOperande` avant | Action | `pileNombres` | `pileOperateurs` |
|---:|---|---|---|---|---|
| 1 | `-` | `true` | Négation unaire → empile `Neg` | `[]` | `[Neg]` |
| 2 | `(` | `true` | Empile `(` | `[]` | `[Neg, (]` |
| 3 | `2` | `true` | Empile `2`, `attendOperande = false` | `[2]` | `[Neg, (]` |
| 4 | `+` | `false` | Sommet est `(` → empile `+`, `attendOperande = true` | `[2]` | `[Neg, (, +]` |
| 5 | `3` | `true` | Empile `3`, `attendOperande = false` | `[2, 3]` | `[Neg, (, +]` |
| 6 | `)` | `false` | Applique `+` (`2 + 3 = 5`), retire `(` | `[5]` | `[Neg]` |
| 7 | `*` | `false` | `prio(Neg)=3 >= prio(*)=2` → applique `Neg` (`-5`), empile `*` | `[-5]` | `[*]` |
| 8 | `4` | `true` | Empile `4`, `attendOperande = false` | `[-5, 4]` | `[*]` |
| 9 | Fin | `false` | Applique `*` (`-5 * 4 = -20`) | `[-20]` | `[]` |

Résultat final : **`-20`**.

---

## 9. Limites actuelles et améliorations possibles

### Limites connues
- Pas de multiplication implicite (`2(3 + 4)` génère une erreur).
- Pas de `+` unaire (`+5` génère une erreur).
- Pas d'opérateur puissance (`^`) ni de fonctions mathématiques (`sin`, `cos`, `sqrt`).
- Précision limitée au type `double`.

### Améliorations envisageables
1. **Ajouter la puissance `^`** : priorité 3 (ou 4), associative à droite (`2 ^ 3 ^ 2 = 2 ^ 9 = 512`).
2. **Ajouter des fonctions mathématiques** (`sin`, `cos`, `sqrt`, `abs`) en enrichissant l'analyse lexicale (séparation en *lexer* / *parser*).
3. **Ajouter le support des variables et constantes** (`pi`, `e`, `x = 5`) via une `std::unordered_map<std::string, double>`.
4. **Mode pas-à-pas (debug)** : afficher l'état des deux piles à chaque étape dans la console à des fins pédagogiques.

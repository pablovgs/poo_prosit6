# Fiche de présentation orale — Prosit 6

Fiche courte et directe pour expliquer le projet demain.

---

## 1. Architecture en 30 secondes

Le projet est découpé en **3 parties simples** :

1. **`enum class Operateur`** (`include/Operateur.h`) : les 6 symboles possibles dans la pile d'opérateurs (`Addition`, `Soustraction`, `Multiplication`, `Division`, `Negation`, `ParentheseOuvrante`).
2. **`namespace Outils`** (`include/Outils.h`, `src/Outils.cpp`) : 4 petites fonctions pures qui ne touchent jamais aux piles (`priorite`, `estUnaire`, `calculerBinaire`, `calculerUnaire`).
3. **`class Calculatrice`** (`include/Calculatrice.h`, `src/Calculatrice.cpp`) : possède les 2 piles `std::stack` et seulement 3 méthodes :
   - `evaluer(expression)` *(publique)* : lit la chaîne caractère par caractère ;
   - `traiterOperateur(op)` *(privée)* : applique les priorités avant d'empiler `op` ;
   - `appliquerOperation()` *(privée)* : dépile 1 opérateur, dépile 1 ou 2 nombres, calcule avec `Outils` et rempile le résultat.

---

## 2. Pourquoi `enum class` ?

- Avec un `char`, `'-'` ne permet pas de savoir si c'est une **soustraction** (`8 - 3`) ou une **négation unaire** (`-5`). Avec `enum class Operateur`, on a deux valeurs distinctes : `Soustraction` et `Negation`.
- Un `enum class` est fortement typé (pas de conversion automatique en `int`) et ses noms sont préfixés (`Operateur::Addition`).

---

## 3. Comment fonctionne `std::stack` ?

Une pile est **LIFO** (*Last In, First Out* : dernier entré, premier sorti).

Les 4 méthodes à connaître :
- `push(x)` : ajoute `x` au sommet ;
- `top()` : lit le sommet sans le retirer ;
- `pop()` : retire le sommet (ne retourne rien) ;
- `empty()` : renvoie `true` si la pile est vide.

**Point important à dire à l'oral :**
Dans `appliquerOperation()`, pour `8 - 3`, `8` a été empilé avant `3`. Donc `3` est au sommet (`b`) et `8` est en dessous (`a`). On dépile donc **`b` en premier, puis `a`**, et on calcule `a - b`.

---

## 4. Priorités et associativité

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

## 5. Parenthèses

- `(` est empilée sur `pileOperateurs` et sert de **barrière** : les opérateurs avant `(` ne sont jamais exécutés tant qu'on est dedans.
- `)` dépile et exécute tous les opérateurs jusqu'à `(`, puis retire `(`.
- Les parenthèses imbriquées marchent automatiquement car chaque `)` ferme toujours la dernière `(` empilée.
- Si on arrive au bout de la pile sans trouver `(` (ou s'il reste une `(` à la fin), on lève une exception.

---

## 6. Négation unaire vs soustraction binaire

On utilise un seul booléen `attendOperande` :
- `attendOperande == true` au début, après `(` et après un opérateur → un `-` est une **`Negation`** (unaire, 1 opérande).
- `attendOperande == false` après un nombre ou `)` → un `-` est une **`Soustraction`** (binaire, 2 opérandes).

Exemples :
- `-5` → `-` au début → `Negation`.
- `5 * -2` → `-` après `*` → `Negation`.
- `-(2 + 3)` → `-` au début → `Negation` appliquée au résultat de `(2 + 3)`.
- `--2` → deux `Negation` empilées à la suite (associativité à droite) → `-(-2) = 2`.

---

## 7. Simulation rapide à faire au tableau : `3 + 4 * (2 - 1)`

1. `3` → `Nombres: [3]`
2. `+` → `Ops: [+]`
3. `4` → `Nombres: [3, 4]`
4. `*` (prio 2 > prio 1) → `Ops: [+, *]`
5. `(` → `Ops: [+, *, (]`
6. `2`, `-`, `1` → `Nombres: [3, 4, 2, 1]`, `Ops: [+, *, (, -]`
7. `)` → calcule `2 - 1 = 1`, retire `(` → `Nombres: [3, 4, 1]`, `Ops: [+, *]`
8. Fin → calcule `4 * 1 = 4`, puis `3 + 4 = 7` → **résultat = `7`**.

---

## 8. Limites et améliorations possibles

- **Limites** : pas de multiplication implicite (`2(3)`), pas de `+` unaire (`+5`), pas de puissance (`^`).
- **Améliorations** : ajouter la puissance `^` (associative à droite), ajouter des fonctions (`sqrt`, `sin`), ou afficher l'état des piles pas à pas.

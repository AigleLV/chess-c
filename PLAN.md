# Plan du projet — Jeu d'échecs en C

Ce plan découpe le projet en **étapes courtes**, chacune avec :
- un **objectif** concret (ce qui marche à la fin) ;
- les **notions de C** que l'étape fait pratiquer ;
- une **checklist** à cocher au fur et à mesure.

> Règle d'or : à la fin de chaque étape, le programme **compile sans warning** et **tourne**.
> Fais un commit git à chaque case cochée importante.

---

## Vue d'ensemble

| Étape | Résultat visible | Notions C principales |
|-------|------------------|-----------------------|
| 0 | Le projet compile avec `make` | gcc, Makefile, `main`, git |
| 1 | Le plateau s'affiche dans le terminal | tableaux 2D, `enum`, `struct`, `printf` |
| 2 | On peut taper un coup et déplacer une pièce | `fgets`, parsing de chaînes, `char` ↔ `int` |
| 3 | Chaque pièce ne bouge que selon ses règles | `switch`, fonctions, `abs`, boucles |
| 4 | Plus de coup qui laisse son roi en échec | copie de `struct`, pointeurs, fonctions pures |
| 5 | Échec et mat / pat détectés, partie finie | génération de coups, tableaux dynamiques |
| 6 | Roque, prise en passant, promotion | état de partie, flags, cas particuliers |
| 7 | Annuler un coup, sauvegarder/charger | piles, `malloc`/`free`, fichiers (`fopen`) |
| 8 (bonus) | IA simple, couleurs, interface graphique | récursivité, minimax, bibliothèques externes |

---

## Architecture proposée

```
CHESS/
├── Makefile
├── README.md
├── PLAN.md
├── include/          # fichiers .h (déclarations)
│   ├── board.h       # plateau, pièces, affichage
│   ├── move.h        # structure Move, lecture/parsing des coups
│   ├── rules.h       # validité des coups, échec, mat
│   └── game.h        # boucle de jeu, état de la partie
├── src/              # fichiers .c (implémentations)
│   ├── main.c
│   ├── board.c
│   ├── move.c
│   ├── rules.c
│   └── game.c
└── tests/            # petits programmes de test
    └── test_rules.c
```

Pourquoi séparer en plusieurs fichiers ? Pour apprendre les **headers**, les
**include guards** (`#ifndef BOARD_H`), la **compilation séparée** et l'édition de liens.

### Structures de données de départ (suggestion)

```c
typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { NONE, WHITE, BLACK } Color;

typedef struct {
    PieceType type;
    Color     color;
} Piece;

typedef struct {
    Piece board[8][8];   // board[ligne][colonne], ligne 0 = rangée 1
    Color turn;          // à qui de jouer
    // ajouté plus tard (étape 6) :
    // int castling_rights;   // droits de roque (bits)
    // int en_passant_col;    // colonne de prise en passant, -1 si aucune
} Game;

typedef struct {
    int from_row, from_col;
    int to_row,   to_col;
    PieceType promotion;  // utilisé à l'étape 6
} Move;
```

---

## Étape 0 — Mise en place

**Objectif :** `make` compile un `main.c` qui affiche « Chess », et le projet est sur GitHub.

- [ ] Comprendre le `Makefile` fourni (cibles `all`, `clean`, `run`)
- [ ] Compiler avec `-Wall -Wextra -Werror -std=c11` (aucun warning toléré)
- [ ] `git init`, premier commit, push sur GitHub
- [ ] Lire : différence entre `.h` et `.c`, entre compilation et édition de liens

---

## Étape 1 — Le plateau *(ton étape 1)*

**Objectif :** afficher l'échiquier en position initiale.

```
  a b c d e f g h
8 r n b q k b n r 8
7 p p p p p p p p 7
6 . . . . . . . . 6
...
1 R N B Q K B N R 1
  a b c d e f g h
```

- [ ] Définir `PieceType`, `Color`, `Piece`, `Game` dans `board.h`
- [ ] `void board_init(Game *g)` : place les pièces de départ
- [ ] `void board_print(const Game *g)` : affiche le plateau (majuscules = blancs)
- [ ] `char piece_to_char(Piece p)` : convertit une pièce en lettre
- [ ] Bonus : affichage Unicode (♔♕♖…) ou couleurs ANSI

**Notions :** tableaux 2D, `enum`, `struct`, `typedef`, passage par pointeur, `const`.

---

## Étape 2 — Saisir et jouer un coup (sans règles)

**Objectif :** l'utilisateur tape `e2e4`, la pièce se déplace, le tour change.

- [ ] Lire une ligne avec `fgets` (jamais `gets`, éviter `scanf("%s")`)
- [ ] `int parse_move(const char *str, Move *m)` : `"e2e4"` → coordonnées ; retourne 0/1
- [ ] Rejeter les saisies invalides (`"z9a1"`, `"e2"`, chaîne vide…)
- [ ] `void apply_move(Game *g, Move m)` : déplace la pièce, vide la case de départ
- [ ] Boucle de jeu : afficher → lire → appliquer → changer de joueur
- [ ] Commande `quit` pour sortir proprement

**Notions :** chaînes de caractères, `'e' - 'a'`, valeurs de retour comme code d'erreur, pointeurs de sortie.

---

## Étape 3 — Le mouvement de chaque pièce *(ton étape 2)*

**Objectif :** un coup illégal pour la pièce est refusé.

Commence par les règles générales, puis une fonction par pièce :

- [ ] Règles communes : case de départ contient une pièce **du joueur**, arrivée n'est pas une pièce alliée, arrivée ≠ départ, coordonnées dans le plateau
- [ ] Tour (lignes droites) + `path_is_clear()` (aucune pièce entre départ et arrivée)
- [ ] Fou (diagonales) — réutilise `path_is_clear()`
- [ ] Dame (= tour + fou)
- [ ] Cavalier (en L, peut sauter)
- [ ] Roi (une case)
- [ ] Pion : avance d'1, de 2 depuis la case de départ, prise en diagonale
- [ ] `int is_pseudo_legal(const Game *g, Move m)` qui appelle la bonne fonction via un `switch`

**Notions :** `switch`, découpage en petites fonctions, `abs()`, boucles avec pas (`dx`, `dy` = -1/0/1).

> Astuce : pour tour/fou/dame, calcule `dx = signe(to_col - from_col)` et `dy = signe(to_row - from_row)`,
> puis avance case par case jusqu'à l'arrivée.

---

## Étape 4 — L'échec *(début de ton étape 3)*

**Objectif :** impossible de jouer un coup qui laisse son propre roi attaqué.

- [ ] `int find_king(const Game *g, Color c, int *row, int *col)`
- [ ] `int is_square_attacked(const Game *g, int row, int col, Color by)` : une pièce de `by` peut-elle aller là ?
- [ ] `int in_check(const Game *g, Color c)`
- [ ] `int is_legal(const Game *g, Move m)` : copier le `Game`, jouer le coup sur la copie, vérifier que le roi n'est pas en échec
- [ ] Afficher « Échec ! » quand c'est le cas

**Notions :** copie de structures (`Game copy = *g;`), différence copie / pointeur, fonctions sans effet de bord.

---

## Étape 5 — Fin de partie

**Objectif :** la partie s'arrête sur échec et mat ou pat.

- [ ] `int generate_legal_moves(const Game *g, Move *list)` : retourne le nombre de coups légaux
- [ ] Aucun coup légal + en échec → **échec et mat**
- [ ] Aucun coup légal + pas en échec → **pat** (nulle)
- [ ] Afficher le vainqueur et quitter la boucle
- [ ] Bonus : nulle par matériel insuffisant (roi contre roi…)

**Notions :** tableau de taille fixe (`Move list[256]`) ou dynamique, compteurs, retour multiple.

---

## Étape 6 — Les coups spéciaux *(fin de ton étape 3)*

**Objectif :** toutes les règles officielles des déplacements.

- [ ] **Promotion** : pion sur la dernière rangée → demander la pièce (`e7e8q`)
- [ ] **Roque** : roi et tour jamais bougés, cases vides, roi ni en échec ni traversant une case attaquée
- [ ] **Prise en passant** : mémoriser la colonne du pion qui vient d'avancer de 2
- [ ] Mettre à jour les droits de roque dans `apply_move`

**Notions :** opérations bit à bit pour les flags (`rights & WHITE_KINGSIDE`), état qui évolue.

---

## Étape 7 — Confort et mémoire

**Objectif :** une partie agréable à jouer.

- [ ] Historique des coups → commande `undo` (pile de `Game` ou de coups)
- [ ] Liste qui grandit avec `malloc`/`realloc`, libérée avec `free`
- [ ] Vérifier l'absence de fuites mémoire (`leaks` sur macOS, `valgrind` sous Linux, ou `-fsanitize=address`)
- [ ] Sauvegarder / charger une partie dans un fichier (`fopen`, `fprintf`, `fscanf`)
- [ ] Bonus : lire/écrire le format **FEN** (standard des positions d'échecs)
- [ ] Règle des 50 coups, triple répétition

**Notions :** allocation dynamique, gestion d'erreurs, fichiers, formats texte.

---

## Étape 8 — Bonus

- [ ] IA aléatoire (choisit un coup légal au hasard : `rand()`)
- [ ] IA **minimax** avec évaluation matérielle, puis élagage alpha-bêta
- [ ] Interface graphique avec **SDL2** ou **raylib**
- [ ] Tests automatiques : positions connues + nombre de coups attendus (**perft**)

---

## Bonnes pratiques à garder tout du long

- Compiler souvent, avec tous les warnings activés.
- Une fonction = une responsabilité ; vise moins de ~30 lignes par fonction.
- Utiliser `const` pour les paramètres qu'on ne modifie pas.
- Commits petits et fréquents, messages clairs (`Ajoute le mouvement du cavalier`).
- Utiliser un débogueur (`lldb` sur macOS) au lieu de seulement des `printf`.
- Écrire un petit test dès qu'un bug est corrigé, pour qu'il ne revienne pas.

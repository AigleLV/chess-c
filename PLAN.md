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
| 6 | On joue à la souris dans une fenêtre raylib | bibliothèque externe, boucle de jeu, séparation logique/affichage |
| 7 | Roque, prise en passant, promotion | état de partie, flags, cas particuliers |
| 8 | Annuler un coup, sauvegarder/charger | piles, `malloc`/`free`, fichiers (`fopen`) |
| 9 (bonus) | IA alpha-bêta, tests perft | récursivité, minimax, alpha-bêta |
| 10 (bonus bonus) | Interface plus agréable, IA plus forte | temps réel, audio, hachage, formats PGN/UCI |

---

## Architecture proposée

```
CHESS/
├── Makefile
├── README.md
├── PLAN.md
├── include/          # fichiers .h (déclarations)
│   ├── board.h       # plateau, pièces
│   ├── move.h        # structure Move, lecture/parsing des coups
│   ├── rules.h       # validité des coups, échec, mat
│   ├── game.h        # état de la partie
│   └── display.h     # affichage (terminal ou raylib)
├── src/              # fichiers .c (implémentations)
│   ├── main.c
│   ├── board.c
│   ├── move.c
│   ├── rules.c
│   ├── game.c
│   ├── display_terminal.c   # printf  (étapes 1 à 5)
│   └── display_raylib.c     # fenêtre (étape 6)
├── assets/           # images des pièces (étape 6)
└── tests/            # petits programmes de test
    └── test_rules.c
```

Pourquoi séparer en plusieurs fichiers ? Pour apprendre les **headers**, les
**include guards** (`#ifndef BOARD_H`), la **compilation séparée** et l'édition de liens.

**Règle importante : la logique ne dessine jamais.** `board.c`, `move.c` et `rules.c`
ne contiennent ni `printf` d'affichage du plateau, ni appel à raylib. Seuls les fichiers
`display_*.c` savent *comment* le jeu est montré. Ainsi, passer du terminal à
raylib (étape 6) ne demande de réécrire aucune règle.

### Structures de données de départ (suggestion)

```c
typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { SIDE_NONE, SIDE_WHITE, SIDE_BLACK } Side;

typedef struct {
    PieceType type;
    Side      side;
} Piece;

typedef struct {
    Piece board[8][8];   // board[ligne][colonne], ligne 0 = rangée 1
    Side  turn;          // à qui de jouer
    // ajouté plus tard (étape 6) :
    // int castling_rights;   // droits de roque (bits)
    // int en_passant_col;    // colonne de prise en passant, -1 si aucune
} Game;

typedef struct {
    int from_row, from_col;
    int to_row,   to_col;
    PieceType promotion;  // utilisé à l'étape 7
} Move;
```

> ⚠️ Pourquoi `Side` et pas `Color` ? raylib définit déjà un type `Color` (couleur RGB)
> ainsi que les constantes `WHITE` et `BLACK`. Utiliser les mêmes noms provoquerait des
> erreurs de compilation à l'étape 6. Le préfixe `SIDE_` évite tout conflit.

---

## Étape 0 — Mise en place

**Objectif :** `make` compile un `main.c` qui affiche « Chess », et le projet est sur GitHub.

- [x] Comprendre le `Makefile` fourni (cibles `all`, `clean`, `run`)
- [x] Compiler avec `-Wall -Wextra -Werror -std=c11` (aucun warning toléré)
- [x] `git init`, premier commit, push sur GitHub
- [x] Lire : différence entre `.h` et `.c`, entre compilation et édition de liens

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

- [x] Définir `PieceType`, `Side`, `Piece`, `Game` dans `board.h`
- [x] `void board_init(Game *g)` : place les pièces de départ
- [x] `void board_print(const Game *g)` : affiche le plateau (majuscules = blancs) — elle sera déplacée dans `display_terminal.c` à l'étape 6
- [x] `char piece_to_char(Piece p)` : convertit une pièce en lettre
- [x] Bonus : affichage Unicode (♔♕♖…) ou couleurs ANSI

**Notions :** tableaux 2D, `enum`, `struct`, `typedef`, passage par pointeur, `const`.

---

## Étape 2 — Saisir et jouer un coup (sans règles)

**Objectif :** l'utilisateur tape `e2e4`, la pièce se déplace, le tour change.

- [x] Lire une ligne avec `fgets` (jamais `gets`, éviter `scanf("%s")`)
- [x] `int parse_move(const char *str, Move *m)` : `"e2e4"` → coordonnées ; retourne 0/1
- [x] Rejeter les saisies invalides (`"z9a1"`, `"e2"`, chaîne vide…)
- [x] `void apply_move(Game *g, Move m)` : déplace la pièce, vide la case de départ
- [x] Boucle de jeu : afficher → lire → appliquer → changer de joueur
- [x] Commande `quit` pour sortir proprement

**Notions :** chaînes de caractères, `'e' - 'a'`, valeurs de retour comme code d'erreur, pointeurs de sortie.

---

## Étape 3 — Le mouvement de chaque pièce *(ton étape 2)*

**Objectif :** un coup illégal pour la pièce est refusé.

Commence par les règles générales, puis une fonction par pièce :

- [x] Règles communes : case de départ contient une pièce **du joueur**, arrivée n'est pas une pièce alliée, arrivée ≠ départ, coordonnées dans le plateau
- [x] Tour (lignes droites) + `path_is_clear()` (aucune pièce entre départ et arrivée)
- [x] Fou (diagonales) — réutilise `path_is_clear()`
- [x] Dame (= tour + fou)
- [x] Cavalier (en L, peut sauter)
- [x] Roi (une case)
- [x] Pion : avance d'1, de 2 depuis la case de départ, prise en diagonale
- [x] `int is_pseudo_legal(const Game *g, Move m)` qui appelle la bonne fonction via un `switch`

**Notions :** `switch`, découpage en petites fonctions, `abs()`, boucles avec pas (`dx`, `dy` = -1/0/1).

> Astuce : pour tour/fou/dame, calcule `dx = signe(to_col - from_col)` et `dy = signe(to_row - from_row)`,
> puis avance case par case jusqu'à l'arrivée.

---

## Étape 4 — L'échec *(début de ton étape 3)*

**Objectif :** impossible de jouer un coup qui laisse son propre roi attaqué.

- [x] `int find_king(const Game *g, Side s, int *row, int *col)`
- [x] `int is_square_attacked(const Game *g, int row, int col, Side by)` : une pièce de `by` peut-elle aller là ?
- [x] `int in_check(const Game *g, Side s)`
- [x] `int is_legal(const Game *g, Move m)` : copier le `Game`, jouer le coup sur la copie, vérifier que le roi n'est pas en échec
- [x] Afficher « Échec ! » quand c'est le cas

**Notions :** copie de structures (`Game copy = *g;`), différence copie / pointeur, fonctions sans effet de bord.

---

## Étape 5 — Fin de partie

**Objectif :** la partie s'arrête sur échec et mat ou pat.

- [x] `int generate_legal_moves(const Game *g, Move *list)` : retourne le nombre de coups légaux
- [x] Aucun coup légal + en échec → **échec et mat**
- [x] Aucun coup légal + pas en échec → **pat** (nulle)
- [x] Afficher le vainqueur et quitter la boucle
- [x] Bonus : nulle par matériel insuffisant (roi contre roi…)

**Notions :** tableau de taille fixe (`Move list[256]`) ou dynamique, compteurs, retour multiple.

---

## Étape 6 — Interface graphique avec raylib

**Objectif :** jouer une partie complète à la souris dans une fenêtre.
Les règles des étapes 3 à 5 sont réutilisées **sans modification**.

### 6.1 — Installation
- [x] `brew install raylib`
- [x] Ajouter au `Makefile` :
  ```make
  CFLAGS  += $(shell pkg-config --cflags raylib)
  LDFLAGS += $(shell pkg-config --libs raylib)
  ```
  et utiliser `$(LDFLAGS)` dans la règle d'édition de liens
- [x] Ouvrir une fenêtre vide (`InitWindow`, boucle `while (!WindowShouldClose())`, `CloseWindow`)

### 6.2 — Séparer l'affichage
- [x] Déplacer `board_print` dans `display_terminal.c`
- [x] Créer `display.h` avec les fonctions d'affichage communes
- [x] Vérifier que le jeu en terminal marche toujours (rien ne doit casser)

### 6.3 — Dessiner le plateau
- [x] Constante `#define CASE 80` (taille d'une case en pixels)
- [x] Damier : `DrawRectangle`, couleur selon `(ligne + col) % 2`
- [x] Attention : à l'écran, y = 0 est **en haut** → `y = (7 - ligne) * CASE`
- [x] Pièces en lettres d'abord (`DrawText`), puis en images (`LoadTexture` / `DrawTexture`
  avec des PNG dans `assets/`, à libérer avec `UnloadTexture`)
- [x] Coordonnées a–h / 1–8 sur les bords

### 6.4 — Jouer à la souris
- [x] Convertir un clic en case : `col = x / CASE`, `ligne = 7 - y / CASE`
- [x] 1er clic : sélectionner une pièce du joueur dont c'est le tour (case surlignée)
- [x] 2e clic : construire un `Move` et appeler **la même** fonction `is_legal` qu'en terminal
- [x] Afficher les cases où la pièce sélectionnée peut aller (grâce à `generate_legal_moves`)
- [x] Mettre en évidence le roi en échec, afficher « Échec et mat » / « Pat » à la fin

### 6.5 — Choisir le mode
- [x] Deux exécutables (`make run` et `make gui`) **ou** un argument `./chess --gui`

**Notions :** utiliser une bibliothèque externe (headers, `pkg-config`, édition de liens),
boucle de jeu (entrées → mise à jour → dessin, 60 fois/seconde), état d'interface
(case sélectionnée), conversion entre coordonnées écran et coordonnées du plateau,
chargement/libération de ressources.

---

## Étape 7 — Les coups spéciaux *(fin de ton étape 3)*

**Objectif :** toutes les règles officielles des déplacements.

- [x] **Promotion** : pion sur la dernière rangée → demander la pièce (`e7e8q` en terminal, petit menu en raylib)
- [x] **Roque** : roi et tour jamais bougés, cases vides, roi ni en échec ni traversant une case attaquée
- [x] **Prise en passant** : mémoriser la colonne du pion qui vient d'avancer de 2
- [x] Mettre à jour les droits de roque dans `apply_move`

**Notions :** opérations bit à bit pour les flags (`rights & WHITE_KINGSIDE`), état qui évolue.

---

## Étape 8 — Confort et mémoire

**Objectif :** une partie agréable à jouer.

- [x] Historique des coups → commande `undo` (pile de `Game` ou de coups)
- [x] Liste qui grandit avec `malloc`/`realloc`, libérée avec `free`
- [x] Vérifier l'absence de fuites mémoire (`leaks` sur macOS, `valgrind` sous Linux, ou `-fsanitize=address`)
- [x] Sauvegarder / charger une partie dans un fichier (`fopen`, `fprintf`, `fscanf`)
- [x] Bonus : lire/écrire le format **FEN** (standard des positions d'échecs)
- [x] Règle des 50 coups, triple répétition

**Notions :** allocation dynamique, gestion d'erreurs, fichiers, formats texte.

---

## Étape 9 — Bonus

- [x] IA aléatoire (choisit un coup légal au hasard : `rand()`)
- [x] évaluation + glouton
- [x] minimax
- [x] alpha-bêta
- [x] améliorations…
- [x] Tests automatiques : positions connues + nombre de coups attendus (**perft**)
- [ ] raylib : sons (`LoadSound`), animation des déplacements, glisser-déposer des pièces → détaillé dans l'**Étape 10**

---

## Étape 10 — Bonus bonus : améliorer le jeu

**Objectif :** le jeu est complet ; on le rend plus agréable, plus fort et plus propre.
Chaque case est indépendante : choisis dans l'ordre que tu veux.
Garde la règle d'or : `make perft` doit toujours passer après un changement.

### 10.1 — Interface raylib
- [x] Points sur les cases où la pièce sélectionnée peut aller (une seule fois par case pour les promotions)
- [ ] Anneau sur les cases où l'on peut **prendre** (`DrawRing`) au lieu d'un point
- [ ] Colorer les deux cases du **dernier coup joué** (on voit enfin ce que l'IA a joué)
- [ ] Roi en échec sur fond rouge
- [ ] Glisser-déposer des pièces (`IsMouseButtonDown`, dessiner la pièce sous la souris)
- [ ] Animation des déplacements (interpoler la position avec `GetFrameTime`)
- [ ] Sons : déplacement, prise, échec (`InitAudioDevice`, `LoadSound`, `PlaySound`)
- [ ] Jouer avec les **noirs** (retourner le plateau : `row` ↔ `7 - row`)
- [ ] Choisir la difficulté de l'IA (touches 1 à 5 → profondeur)
- [ ] Liste des coups joués à côté du plateau (notation `e2e4`, puis notation algébrique `Nf3`)
- [ ] Pièces en images PNG (`LoadTexture`, à libérer avec `UnloadTexture`)

### 10.2 — Intelligence artificielle
- [x] Tri des coups MVV-LVA (prises les plus intéressantes en premier)
- [ ] Mesurer la profondeur 5 contre la 4 (`./bin/match 5 4 10`), et l'utiliser si elle gagne
- [ ] Varier le jeu : choisir au hasard entre des coups de même score
- [ ] Table du roi **en finale** (le roi va au centre quand il reste peu de pièces)
- [ ] Recherche de tranquillité (*quiescence*) : au bout de la profondeur, continuer les prises pour éviter l'« effet d'horizon »
- [ ] Approfondissement itératif + limite de temps (`clock()`) : l'IA réfléchit X secondes
- [ ] Table de transposition (hachage **Zobrist**) pour ne pas recalculer une position déjà vue
- [ ] Petit livre d'ouvertures (quelques débuts de partie connus)

### 10.3 — Formats et outils
- [ ] Exporter la partie au format **PGN** (le format standard des parties d'échecs)
- [ ] Rejeter les saisies du type `e2e4q` (une lettre de promotion sur un coup qui n'est pas une promotion)
- [ ] Un seul exécutable : `./bin/chess --gui`
- [ ] Protocole **UCI** : brancher l'IA sur une vraie interface d'échecs (Cute Chess, Arena…)
- [ ] Plus de positions dans `tests/perft.c` (positions 3 à 6 du wiki Chess Programming)

### 10.4 — Petit ménage du code
- [ ] `static const` sur le tableau `promos` de `rules.c`
- [ ] `size_t len = strlen(str);` une seule fois dans `parse_move`
- [ ] `else if` pour la lettre de promotion affichée dans `main_terminal.c`
- [ ] Supprimer l'ancienne boucle commentée en bas de `tests/perft.c`
- [ ] Mettre à jour le commentaire de la promotion dans `apply_move`

**Notions :** interpolation et temps réel, audio, hachage (`uint64_t`, XOR), mesure du temps,
formats d'échange (PGN, UCI), `stdin`/`stdout` comme protocole.

---

## Bonnes pratiques à garder tout du long

- Compiler souvent, avec tous les warnings activés.
- Une fonction = une responsabilité ; vise moins de ~30 lignes par fonction.
- Utiliser `const` pour les paramètres qu'on ne modifie pas.
- Commits petits et fréquents, messages clairs (`Ajoute le mouvement du cavalier`).
- Utiliser un débogueur (`lldb` sur macOS) au lieu de seulement des `printf`.
- Écrire un petit test dès qu'un bug est corrigé, pour qu'il ne revienne pas.
 
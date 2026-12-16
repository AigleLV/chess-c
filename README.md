# ♟️ Chess in C

Un jeu d'échecs complet écrit en **C** (C11), jouable dans le **terminal** ou dans une
**fenêtre graphique** avec [raylib](https://www.raylib.com/), contre une **IA alpha-bêta**.

C'est un **projet d'apprentissage** : le but était de progresser en C (structures, pointeurs,
mémoire, compilation séparée, fichiers, récursivité…) en construisant un programme complet.
La feuille de route détaillée est dans [PLAN.md](PLAN.md).

<p align="center">
  <img src="docs/capture.png" alt="Interface raylib : le cavalier sélectionné montre ses coups possibles" width="420">
</p>

---

## Fonctionnalités

**Règles complètes**
- Déplacements de toutes les pièces, échec, échec et mat, pat
- Roque, prise en passant, promotion au choix (dame, tour, fou, cavalier)
- Nulles : règle des 50 coups, triple répétition, matériel insuffisant

**Deux interfaces**
- Terminal, avec des pièces en Unicode (♔ ♕ ♖ ♗ ♘ ♙)
- Fenêtre raylib jouable à la souris : case sélectionnée, points sur les coups possibles,
  menu de promotion, messages d'échec et de fin de partie

**Confort**
- Annuler un coup
- Sauvegarder / charger une partie au format **FEN**

**Intelligence artificielle**
- Recherche **alpha-bêta** (profondeur 4) avec tri des coups **MVV-LVA**
- Évaluation : matériel + tables de position des pièces
- Outil `match` pour faire s'affronter deux niveaux d'IA et estimer l'écart d'Elo

**Tests**
- Tests **perft** : le nombre de positions atteintes est comparé aux valeurs de référence
  (position de départ et position « Kiwipete », jusqu'à la profondeur 4)
- Mémoire vérifiée sans fuite (`leaks`, `-fsanitize=address,undefined`)

---

## Prérequis

- Un compilateur C (`clang` ou `gcc`) et `make`
- [raylib](https://www.raylib.com/) pour la version graphique

Sur macOS :

```bash
xcode-select --install
```

```bash
brew install raylib
```

## Installation

```bash
git clone https://github.com/AigleLV/chess-c.git
```

```bash
cd chess-c
```

```bash
make
```

## Commandes `make`

| Commande     | Effet                                                   |
|--------------|---------------------------------------------------------|
| `make`       | Compile tout dans `bin/`                                |
| `make run`   | Lance le jeu dans le terminal (`bin/chess`)             |
| `make gui`   | Lance le jeu dans une fenêtre raylib (`bin/chess-gui`)  |
| `make perft` | Lance les tests perft                                   |
| `make debug` | Recompile avec symboles de debug + sanitizers           |
| `make clean` | Supprime les fichiers compilés                          |

---

## Comment jouer

Dans les deux versions, vous jouez les **blancs** et l'IA joue les **noirs**.

### Version graphique (`make gui`)

| Action                | Comment                                              |
|-----------------------|------------------------------------------------------|
| Jouer un coup         | Cliquer sur une pièce, puis sur la case d'arrivée    |
| Promotion             | Choisir la pièce dans le menu qui s'affiche          |
| Annuler               | `Retour arrière` (annule votre coup et celui de l'IA) |
| Sauvegarder / charger | `S` / `L` (fichier `partie.fen`)                     |

### Version terminal (`make run`)

```
  a b c d e f g h
8 ♜ ♞ ♝ ♛ ♚ ♝ ♞ ♜ 8
7 ♟ ♟ ♟ ♟ ♟ ♟ ♟ ♟ 7
6 . . . . . . . . 6
5 . . . . . . . . 5
4 . . . . . . . . 4
3 . . . . . . . . 3
2 ♙ ♙ ♙ ♙ ♙ ♙ ♙ ♙ 2
1 ♖ ♘ ♗ ♕ ♔ ♗ ♘ ♖ 1
  a b c d e f g h
Blancs, votre coup :
```

| Commande          | Effet                                                    |
|-------------------|----------------------------------------------------------|
| `e2e4`            | Joue un coup : case de départ + case d'arrivée           |
| `e1g1`            | Roque : on déplace le roi de deux cases                  |
| `e7e8q`           | Promotion : `q` dame, `r` tour, `b` fou, `n` cavalier (dame par défaut) |
| `undo`            | Annule votre dernier coup et celui de l'IA               |
| `save fichier`    | Sauvegarde la partie (format FEN)                        |
| `load fichier`    | Charge une partie                                        |
| `fen`             | Affiche la position actuelle en FEN                      |
| `setfen <FEN>`    | Place une position donnée en FEN                         |
| `quit`            | Quitte la partie                                         |

### Faire jouer l'IA contre elle-même

```bash
./bin/match 3 2 10
```

Les arguments sont : profondeur de l'IA A, profondeur de l'IA B, nombre de parties.
Les couleurs alternent à chaque partie. Le programme affiche le score et l'écart d'Elo estimé.
Une profondeur `0` joue au hasard, `1` joue le meilleur coup immédiat.

---

## Structure du projet

```
.
├── include/          # Headers (.h) : types et déclarations
├── src/
│   ├── board.c       # Plateau, pièces, position de départ
│   ├── move.c        # Lecture d'un coup (e2e4) et application sur le plateau
│   ├── rules.c       # Règles : coups légaux, échec, mat, pat, nulles
│   ├── history.c     # Pile de positions (annuler, répétitions)
│   ├── fen.c         # Lecture / écriture FEN, sauvegarde / chargement
│   ├── ai.c          # Évaluation et recherche alpha-bêta
│   ├── main_terminal.c   # Version terminal
│   ├── main_gui.c    # Version raylib
│   └── match.c       # IA contre IA
├── tests/perft.c     # Tests perft
├── docs/             # Capture d'écran
├── Makefile
├── PLAN.md           # Feuille de route, étape par étape
└── README.md
```

La **logique du jeu** (`board`, `move`, `rules`, `history`, `fen`, `ai`) est séparée de
l'**affichage** : le terminal et raylib utilisent exactement les mêmes règles.

## Ce que ce projet m'a appris

- Organiser un projet C en plusieurs fichiers, avec un `Makefile` (dépendances automatiques `-MMD -MP`)
- Séparer la logique du jeu de son affichage
- Utiliser une bibliothèque externe (raylib) et écrire une boucle de jeu graphique
- `struct`, `enum`, `typedef`, tableaux 2D, pointeurs et `const`
- Lire et valider des entrées utilisateur (`fgets`, parsing de chaînes)
- Allocation dynamique (`malloc` / `realloc` / `free`) et chasse aux fuites mémoire
- Lire et écrire des fichiers, et un format standard (FEN)
- Algorithmique : génération de coups, récursivité, minimax, alpha-bêta, tri des coups
- Tester son code (perft) et mesurer les performances (`-O2`)

## Pour aller plus loin

Les prochaines améliorations possibles (interface, IA, formats PGN/UCI…) sont listées dans
l'**Étape 10** de [PLAN.md](PLAN.md).

## Licence

Distribué sous licence MIT — voir [LICENSE](LICENSE).

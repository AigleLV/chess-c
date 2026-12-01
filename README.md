# ♟️ Chess in C

Un jeu d'échecs écrit en **C** (C11), jouable dans le terminal puis dans une fenêtre graphique avec [raylib](https://www.raylib.com/).

Ce projet est avant tout un **projet d'apprentissage** : le but est de progresser en C
(structures, pointeurs, mémoire, compilation séparée, fichiers…) en construisant un
programme complet et non trivial.

> 🚧 **Projet en cours de développement** — voir [PLAN.md](PLAN.md) pour la feuille de route.

---

## Fonctionnalités

- [ ] Affichage de l'échiquier dans le terminal
- [ ] Saisie des coups en notation simple (`e2e4`)
- [ ] Déplacements de toutes les pièces
- [ ] Détection de l'échec, de l'échec et mat et du pat
- [ ] Interface graphique avec raylib (jeu à la souris)
- [ ] Roque, prise en passant, promotion
- [ ] Annulation de coup (`undo`)
- [ ] Sauvegarde / chargement de partie
- [ ] IA simple (bonus)

## Aperçu

```
  a b c d e f g h
8 r n b q k b n r 8
7 p p p p p p p p 7
6 . . . . . . . . 6
5 . . . . . . . . 5
4 . . . . P . . . 4
3 . . . . . . . . 3
2 P P P P . P P P 2
1 R N B Q K B N R 1
  a b c d e f g h

Noirs, votre coup :
```

Majuscules = pièces blanches, minuscules = pièces noires.
`K` roi · `Q` dame · `R` tour · `B` fou · `N` cavalier · `P` pion.

---

## Prérequis

- Un compilateur C (`gcc` ou `clang`)
- `make`
- [raylib](https://www.raylib.com/) pour la version graphique (à partir de l'étape 6)

Sur macOS : `xcode-select --install` puis `brew install raylib`.
Sur Debian/Ubuntu : `sudo apt install build-essential libraylib-dev` (ou compiler raylib depuis les sources).

## Installation et lancement

```bash
git clone https://github.com/AigleLV/chess-c.git
```

```bash
cd chess-c
```

```bash
make run
```

Autres commandes :

| Commande     | Effet                                      |
|--------------|--------------------------------------------|
| `make`       | Compile le jeu dans `bin/chess`            |
| `make run`   | Compile puis lance le jeu                  |
| `make debug` | Compile avec symboles de debug + sanitizers |
| `make clean` | Supprime les fichiers compilés             |

## Comment jouer

- Tapez un coup sous la forme `case_départ` + `case_arrivée` : `e2e4`, `g1f3`…
- Promotion : ajoutez la pièce voulue, par ex. `e7e8q`.
- Roque : déplacez le roi de deux cases (`e1g1` ou `e1c1`).
- `undo` annule le dernier coup, `quit` quitte la partie.

---

## Structure du projet

```
.
├── assets/    # Images des pièces (version raylib)
├── include/   # Headers (.h) : déclarations des types et fonctions
├── src/       # Code source (.c)
├── tests/     # Tests
├── Makefile
├── PLAN.md    # Feuille de route détaillée, étape par étape
└── README.md
```

## Ce que ce projet m'apprend

- Organisation d'un projet C en plusieurs fichiers et `Makefile`
- Séparation entre la logique du jeu et son affichage
- Utilisation d'une bibliothèque externe (raylib) et boucle de jeu graphique
- `struct`, `enum`, `typedef`, tableaux 2D
- Pointeurs, passage par adresse, `const`
- Lecture et validation d'entrées utilisateur
- Allocation dynamique (`malloc` / `free`) et chasse aux fuites mémoire
- Lecture / écriture de fichiers
- Algorithmique : génération de coups, récursivité (minimax)

## Licence

Distribué sous licence MIT — voir [LICENSE](LICENSE).

#ifndef FEN_H
#define FEN_H

#include "board.h"

#define FEN_MAX 100   /* une FEN fait au maximum ~90 caractères */

void game_to_fen(const Game *g, char fen[FEN_MAX]);
int  fen_to_game(const char *fen, Game *g);     /* 1 si ok, 0 si la FEN est invalide */

int  save_game(const char *path, const Game *g); /* 1 si ok, 0 si erreur */
int  load_game(const char *path, Game *g);       /* 1 si ok, 0 si erreur */

#endif

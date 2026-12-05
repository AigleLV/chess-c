#ifndef RULES_H
#define RULES_H

#include "board.h"
#include "move.h"

#define MAX_MOVES 256

int is_pseudo_legal(const Game *g, Move m);
int in_check(const Game *g, Side s);
int is_legal(const Game *g, Move m);
int generate_legal_moves(const Game *g, Move list[]);

#endif
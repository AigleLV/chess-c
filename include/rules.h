#ifndef RULES_H
#define RULES_H

#include "board.h"
#include "move.h"

int is_pseudo_legal(const Game *g, Move m);
int in_check(const Game *g, Side s);
int is_legal(const Game *g, Move m);

#endif
#ifndef AI_H
#define AI_H

#include "board.h"
#include "move.h"

/* Choisit un coup légal au hasard. À n'appeler que s'il existe au moins un coup. */
Move ai_random_move(const Game *g);
int evaluate(const Game *g);   /* en centièmes de pion */
Move ai_greedy_move(const Game *g);

#endif
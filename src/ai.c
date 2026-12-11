#include <stdlib.h>

#include "ai.h"
#include "rules.h"

Move ai_random_move(const Game *g)
{
    Move coups[MAX_MOVES];
    int nb_coups = generate_legal_moves(g, coups);

    int n = rand() % nb_coups;

    return coups[n];
}


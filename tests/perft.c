#include <stdio.h>

#include "board.h"
#include "move.h"
#include "rules.h"
#include "fen.h"

static long perft(const Game *g, int depth)
{
    if (depth == 0) return 1;

    Move coups[MAX_MOVES];
    int n = generate_legal_moves(g, coups);
    long total = 0;

    for (int i = 0; i < n; i++){
        Game copie = *g;
        apply_move(&copie, coups[i]);
        total += perft(&copie, depth - 1);
    }

    return total;
}

int main(void)
{
    long attendu[] = { 20, 400, 8902, 197281 };
    int erreurs = 0;
    Game g;
    board_init(&g);

    for (int depth = 1; depth <= 4; depth++) {
        long obtenue = perft(&g, depth);
        if (obtenue == attendu[depth - 1]) {
            printf("Profondeur %d : %ld OK\n", depth, obtenue);
        }
        else {
            printf("Profondeur %d : ERREUR (attendu %ld, obtenu %ld)\n",
                   depth, attendu[depth - 1], obtenue);
            erreurs++;
        }
    }

    return erreurs > 0;
}


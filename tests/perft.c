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

static int tester(const char *nom, const Game *g, const long attendu[], int prof_max)
{
    int erreur = 0;
    printf("=== %s ===\n", nom);
    for (int depth = 1; depth <= prof_max; depth++){
        long obtenue = perft(g, depth);
        if (obtenue == attendu[depth - 1]){
            printf("Profondeur : %d ; obtenue : %ld : OK\n", depth, obtenue);
        }
        else {
            printf("Profondeur : %d ; ERREUR (attendue : %ld, obtenue : %ld)\n", depth, attendu[depth - 1], obtenue);
            erreur++;
        }
    }
    return erreur;
}

int main(void)
{
    long attendu[] = { 20, 400, 8902, 197281 };
    int erreurs = 0;
    Game g;
    board_init(&g);

    erreurs = erreurs + tester("Départ", &g, attendu, 4);

    // Kiwipete
    long attendu_kiwi[] = { 48, 2039, 97862, 4085603 };
    Game kiwi;

    if (fen_to_game("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1", &kiwi) != 1){
        printf("FEN Kiwipete invalide \n");
        erreurs ++;
    }
    else {
        erreurs = erreurs + tester("Kiwipete", &kiwi, attendu_kiwi, 4);
    }

    // Bilan
    if (erreurs == 0){
        printf("Tous les tests passent \n");
    }
    else {
        printf("%d test(s) en échec\n", erreurs);
    }
    return erreurs > 0;
}


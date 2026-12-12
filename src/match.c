#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

#include "board.h"
#include "move.h"
#include "rules.h"
#include "history.h"
#include "ai.h"


static Move coup_ia(const Game *g, int niveau)
{
    if (niveau <= 0) return ai_random_move(g);
    else if (niveau == 1 ) return ai_greedy_move(g);
    else return ai_alphabeta_move(g, niveau);
}

#define OUVERTURE_ALEATOIRE 4     /* demi-coups joués au hasard au début */
#define MAX_DEMI_COUPS      200   /* au-delà : nulle */

/* Renvoie 1 si les blancs gagnent, -1 si les noirs gagnent, 0 si nulle. */
static int jouer_partie(int niveau_blanc, int niveau_noir)
{
    Game game;
    History hist;
    board_init(&game);
    history_init(&hist);

    int resultat = 0;
    int fini = 0;

    for (int ply = 0; ply < MAX_DEMI_COUPS && !fini; ply++) {
        Move coups[MAX_MOVES];
        int n = generate_legal_moves(&game, coups);

        if (n == 0) {
            if (in_check(&game, game.turn)) {
                if (game.turn == SIDE_BLACK) resultat = 1;   /* noirs matés */
                else resultat = -1;                          /* blancs matés */
            }
            else resultat = 0;                               /* pat */
            fini = 1;
        }
        else if (game.halfmove >= 100
                 || count_repetitions(&hist, &game) >= 3
                 || insufficient_material(&game) == 1) {
            resultat = 0;
            fini = 1;
        }

        else {
            Move coup;
            if (ply < OUVERTURE_ALEATOIRE){
                coup = ai_random_move(&game);
            }

            else {
                
                if (game.turn == SIDE_WHITE) coup = coup_ia(&game, niveau_blanc);
                else coup = coup_ia(&game, niveau_noir);
            }   
            history_push(&hist, &game);
            apply_move(&game, coup);

        }
    }

    history_free(&hist);
    return resultat;
}

int main(int argc, char *argv[])
{
    if (argc != 4){
        printf("« usage : ./bin/match niveauA niveauB parties »\n");
        return 1;
    }
    int niveauA = atoi(argv[1]);
    int niveauB = atoi(argv[2]);
    int nb_partie = atoi(argv[3]);

    if (nb_partie <= 0) {
        printf("Le nombre de parties doit être > 0.\n");
        return 1;
    }

    srand(time(NULL));

    int victoireA = 0;
    int victoireB = 0;
    int nul = 0;

    for (int i = 0; i < nb_partie; i++){
        int resultat = 0 ;
        if ((i % 2) == 0){
            resultat = jouer_partie(niveauA, niveauB);
            if (resultat == 1) {
                victoireA++;
                printf("Partie %d : A gagne (avec les blancs)\n", i + 1);
            }
            else if (resultat == -1) {
                victoireB++;
                printf("Partie %d : B gagne (avec les noirs)\n", i + 1);
            }
            else {
                nul++;
                printf("Partie %d : nulle\n", i + 1);
            }
        }
        else {
            resultat = jouer_partie(niveauB, niveauA);
            if (resultat == 1) {
                victoireB++;
                printf("Partie %d : B gagne (avec les blancs)\n", i + 1);
            }
            else if (resultat == -1) {
                victoireA++;
                printf("Partie %d : A gagne (avec les noirs)\n", i + 1);
            }
            else {
                nul++;
                printf("Partie %d : nulle\n", i + 1);
            }
        }
    }

    double score = (victoireA + 0.5 * nul) / nb_partie;

    printf("\n===== Résumé =====\n");
    printf("Parties : %d\n", nb_partie);
    printf("A (niveau %d) : %d victoires\n", niveauA, victoireA);
    printf("B (niveau %d) : %d victoires\n", niveauB, victoireB);
    printf("Nulles : %d\n", nul);
    printf("Score de A : %.1f %%\n", score * 100);

    if (score > 0 && score < 1) {
        double elo = -400 * log10(1 / score - 1);
        printf("Écart Elo (A - B) : %+.0f\n", elo);
    }
    else {
        printf("Écart Elo : trop grand pour être mesuré (score de 0 %% ou 100 %%)\n");
    }

    return 0;
}

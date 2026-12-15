#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#include "board.h"
#include "move.h"
#include "rules.h"
#include "history.h"
#include "fen.h"
#include "ai.h"

int main(void)
{
    Game game;
    char input[128];
    Move m;

    board_init(&game);
    int play = 1;

    History hist;
    history_init(&hist);

    srand(time(NULL));

    while (play == 1) {
        board_print(&game);
        Move list[MAX_MOVES];
        int n = generate_legal_moves(&game, list);
        
        if (in_check(&game, game.turn))
            printf("Échec !\n");

        if (n == 0) {
            if (in_check(&game, game.turn)) {
                if (game.turn == SIDE_BLACK) printf("Échec et mat, vainqueur : Blancs \n");
                if (game.turn == SIDE_WHITE) printf("Échec et mat, vainqueur : Noirs \n");

            }
            else {
                printf("PAT ! afficher match nul \n");
            }
            play = 0;
        }

        else if (game.halfmove >= 100){
            printf("Partie nulle (règle des 50 coups)\n");
            play = 0;
        }

        else if (count_repetitions(&hist, &game) >= 3){
            printf("Partie nulle (triple répétition)\n");
            play = 0;
        }

        else if (insufficient_material(&game) == 1){
            printf("Partie nulle (matériel insuffisant)\n");
            play = 0;
        }

        /* --- DEBUT TOUR de L'IA --- */
        else if (game.turn == SIDE_BLACK) {
//            Move coup_ia = ai_random_move(&game);   // COUPS aleatoire
//            Move coup_ia = ai_greedy_move(&game);   // COUPS au centime V1
//            Move coup_ia = ai_minimax_move(&game, 3);   // IA qui calcule 3 coups a l'avance. 
            Move coup_ia = ai_alphabeta_move(&game, 4);   // IA qui utilise apha beta

            printf("L'IA joue : %c%c%c%c",
                   'a' + coup_ia.from_col, '1' + coup_ia.from_row,
                   'a' + coup_ia.to_col,   '1' + coup_ia.to_row);

            if (coup_ia.promo != EMPTY){
                if (coup_ia.promo == QUEEN) printf("q");
                else if (coup_ia.promo == ROOK) printf("r");
                else if (coup_ia.promo == BISHOP) printf("b");
                else if (coup_ia.promo == KNIGHT) printf("n");
            }
            printf("\n");

            history_push(&hist, &game);
            apply_move(&game, coup_ia);
        }
        /* --- FIN TOUR de L'IA --- */

        else {
            printf("%s, votre coup : ", game.turn == SIDE_WHITE ? "Blancs" : "Noirs");

            if (fgets(input, sizeof input, stdin) == NULL){
                play = 0;   // Ctrl+D : fin de saisie
            }    
        
            else {
                input[strcspn(input, "\n")] = '\0';

                if (strcmp(input, "quit") == 0 ) {
                    play = 0;
                    printf("Fin de partie \n");
                }

                else if (strcmp(input, "undo") == 0) {
                    if (history_pop(&hist, &game) == 0) printf("Aucun coup à annuler.\n");
                    else history_pop(&hist, &game);
                }

                else if (strcmp(input, "fen") == 0){
                    char fen[FEN_MAX];
                    game_to_fen(&game, fen);
                    printf("%s\n", fen);
                }

                else if (strncmp(input, "setfen ", 7) == 0){
                    if (fen_to_game((input + 7), &game) == 0) printf("Fen invalide.\n");
                    
                }

                else if (strncmp(input, "save ", 5) == 0){
                    if (save_game((input + 5), &game) == 0) printf("Impossible de sauvegarder.\n");
                    else printf("Partie sauvegardée.\n");
                }

                else if (strncmp(input, "load ", 5) == 0){
                    history_push(&hist, &game);
                    if (load_game((input + 5), &game) == 0) {
                        printf("Impossible de charger la partie.\n");
                        history_pop(&hist, &game);
                    }
                    else printf("Partie chargée.\n");
                }


                else if (parse_move(input, &m) == 0) {
                    printf("Coup invalide, recommence.\n");
                }
                else if (is_legal(&game, m) == 0) {
                    printf("Coup illégal, recommence.\n");
                }
                else {
                    history_push(&hist, &game);
                    apply_move(&game, m);
                }
            }
        }
    }
    history_free(&hist);
    return 0;
}
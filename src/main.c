#include <stdio.h>
#include <string.h>
#include "board.h"
#include "move.h"
#include "rules.h"

int main(void)
{
    Game game;
    char input[64];
    Move m;

    board_init(&game);
    int play = 1;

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
                    return 0;
                }

                else if (parse_move(input, &m) == 0) {
                    printf("Coup invalide, recommence.\n");
                }
                else if (is_legal(&game, m) == 0) {
                    printf("Coup illégal, recommence.\n");
                }
                else {
                    apply_move(&game, m);
                }
            }
        }
    }
    return 0;
}
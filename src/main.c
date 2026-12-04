#include <stdio.h>
#include <string.h>
#include "board.h"
#include "move.h"

int main(void)
{
    Game game;
    char input[64];
    Move m;

    board_init(&game);
    int play = 1;

    while (play == 1) {
        board_print(&game);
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

            if (parse_move(input, &m) == 0) {
                printf("Coup invalide, recommence.\n");
            }
            else {
                apply_move(&game, m);
            }
        }
    }
    return 0;
}
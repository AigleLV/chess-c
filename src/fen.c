#include <stdio.h>

#include "fen.h"
#include "board.h"
#include <ctype.h>

void game_to_fen(const Game *g, char fen[FEN_MAX])
{
    int i = 0;
    for (int ligne = 7; ligne >= 0; ligne --){
        int vides =0;
        for (int colonne = 0; colonne <= 7; colonne++){
            if (g->board[ligne][colonne].type == EMPTY) {
                vides++ ;
            }
            else {
                if (vides > 0){
                    fen[i++] = '0' + vides;
                    vides = 0;
                }
                fen[i++]= piece_to_char(g->board[ligne][colonne]);
            }
        }
        if (vides > 0){
            fen[i++] = '0'  + vides;

        }
        if (ligne > 0){
            fen[i++] = '/';
        }
    }

    /* Ajout de l'espace */
    fen[i++] = ' ';

    /* Couleur du jouer */
    if (g->turn == SIDE_WHITE) fen[i ++] = 'w';
    else fen[i ++] = 'b';

    /* Ajout de l'espace */
    fen[i++] = ' ';

    /* Roque : K, Q, k, q */
    if (g->castling & CASTLE_WK) fen[i++] = 'K';
    if (g->castling & CASTLE_WQ) fen[i++] = 'Q';
    if (g->castling & CASTLE_BK) fen[i++] = 'k';
    if (g->castling & CASTLE_BQ) fen[i++] = 'q';

    if (g->castling == 0) fen[i++] = '-';

    /* Ajout de l'espace */
    fen[i++] = ' ';
    
    /* Case en passant */
    if (g->ep_row == -1) fen[i++] = '-';
    else {
        fen[i++] = 'a' + g->ep_col;
        fen[i++] = '1' + g->ep_row;
    }

    /* Ajout de l'espace */
    fen[i++] = ' ';
    
    /* Compteurs */
    fen[i++] = '0';
    fen[i++] = ' ';
    fen[i++] = '1';
    
    /* Pour finir */
    fen[i++] = '\0';
}

int  fen_to_game(const char *fen, Game *g)
{
    (void)fen;
    (void)g;
    return 0;   /* TODO : pas encore écrite */

/*
    Game tmp;
    char placement[72], trait, roques[5], ep[3];
    if (sscanf(fen, "%71s %c %4s %2s", placement, &trait, roques, ep) != 4) return 0;

    free(tmp.board);
    for (int ligne = 7; ligne > 0; ligne--){
        for (int colonne = 0; colonne < 7; colonne++){

        }
    }

*/
}



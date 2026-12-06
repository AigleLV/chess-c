#include <stdio.h>
#include <string.h>
#include "move.h"

int parse_move(const char *str, Move *m)
{
    if (strlen(str) != 4) return 0;
    if (str[0] < 'a' || str[0] > 'h') return 0;
    if (str[2] < 'a' || str[2] > 'h') return 0;
    if (str[1] < '1' || str[1] > '8') return 0;    
    if (str[3] < '1' || str[3] > '8') return 0;

    m->from_col = str[0] - 'a';
    m->from_row = str[1] - '1';

    m->to_col = str[2] - 'a';
    m->to_row = str[3] - '1';
    return 1;
}

void apply_move(Game *g, Move m)
{
    /* Deplacement de la piece*/
    g->board[m.to_row][m.to_col] = g->board[m.from_row][m.from_col];
    g->board[m.from_row][m.from_col].type = EMPTY;
    g->board[m.from_row][m.from_col].side = SIDE_NONE;

    Piece *p = &g->board[m.to_row][m.to_col];

    /* Promotion : un pion qui atteint la dernière rangée devient une dame */
    if (p->type == PAWN && ((p->side == SIDE_WHITE && m.to_row == 7) || (p->side == SIDE_BLACK && m.to_row == 0))) {
        p->type = QUEEN;
    }

    /* Changement de joueur*/
    if (g->turn == SIDE_BLACK){ 
        g->turn = SIDE_WHITE;
    }

    else if (g->turn == SIDE_WHITE) {
        g->turn = SIDE_BLACK;
    }


}
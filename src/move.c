#include <stdio.h>
#include <string.h>
#include <stdlib.h>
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
    /* Ancienne position */
    int old_ep_row = g->ep_row;
    int old_ep_col = g->ep_col;

    /* Deplacement de la piece*/
    g->board[m.to_row][m.to_col] = g->board[m.from_row][m.from_col];
    g->board[m.from_row][m.from_col].type = EMPTY;
    g->board[m.from_row][m.from_col].side = SIDE_NONE;

    Piece *p = &g->board[m.to_row][m.to_col];

    /* Promotion : un pion qui atteint la dernière rangée devient une dame */
    if (p->type == PAWN && ((p->side == SIDE_WHITE && m.to_row == 7) || (p->side == SIDE_BLACK && m.to_row == 0))) {
        p->type = QUEEN;
    }

        /* Prise en passant : on retire le pion pris, à côté de la case de départ */
    if (p->type == PAWN && m.to_row == old_ep_row && m.to_col == old_ep_col) {
        g->board[m.from_row][m.to_col].type = EMPTY;
        g->board[m.from_row][m.to_col].side = SIDE_NONE;
    }

    /* Nouvelle case en passant : seulement si un pion vient d'avancer de 2 */
    if (p->type == PAWN && abs(m.to_row - m.from_row) == 2) {
        g->ep_row = (m.from_row + m.to_row) / 2;
        g->ep_col = m.from_col;
    } else {
        g->ep_row = -1;
        g->ep_col = -1;
    }
    /* Changement de joueur*/
    if (g->turn == SIDE_BLACK){ 
        g->turn = SIDE_WHITE;
    }

    else if (g->turn == SIDE_WHITE) {
        g->turn = SIDE_BLACK;
    }


}
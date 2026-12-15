#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "move.h"

int parse_move(const char *str, Move *m)
{
    size_t len = strlen(str);

    if (len != 4 && len != 5) return 0;
    if (str[0] < 'a' || str[0] > 'h') return 0;
    if (str[2] < 'a' || str[2] > 'h') return 0;
    if (str[1] < '1' || str[1] > '8') return 0;    
    if (str[3] < '1' || str[3] > '8') return 0;

    m->from_col = str[0] - 'a';
    m->from_row = str[1] - '1';

    m->to_col = str[2] - 'a';
    m->to_row = str[3] - '1';
    m->promo = EMPTY;

    if (len == 5){
        if (str[4] == 'q') m->promo = QUEEN;
        else if (str[4] == 'r') m->promo = ROOK;
        else if (str[4] == 'b') m->promo = BISHOP;
        else if (str[4] == 'n') m->promo = KNIGHT;
        else return 0;

    }

    return 1;
}

void apply_move(Game *g, Move m)
{
    /* Ancienne position */
    int old_ep_row = g->ep_row;
    int old_ep_col = g->ep_col;

    /* Si on fait une capture ou un deplacement */
    if (g->board[m.to_row][m.to_col].side == SIDE_BLACK || 
        g->board[m.to_row][m.to_col].side ==SIDE_WHITE || 
        g->board[m.from_row][m.from_col].type == PAWN) { /* alors c'est un deplacement*/
        g->halfmove = 0;
    }

    else {
        g->halfmove ++;
    }
    if (g->turn == SIDE_BLACK) g->fullmove ++;


    /* Deplacement de la piece*/
    g->board[m.to_row][m.to_col] = g->board[m.from_row][m.from_col];
    g->board[m.from_row][m.from_col].type = EMPTY;
    g->board[m.from_row][m.from_col].side = SIDE_NONE;

    Piece *p = &g->board[m.to_row][m.to_col];

    /* Promotion : un pion qui atteint la dernière rangée devient une dame */
    if (p->type == PAWN && ((p->side == SIDE_WHITE && m.to_row == 7) || (p->side == SIDE_BLACK && m.to_row == 0))) {
        if (m.promo  == EMPTY)p->type = QUEEN;
        else p->type = m.promo;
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

    /* Roque : si le roi se déplace de 2 colonnes, on déplace aussi la tour */
    if (p->type == KING && abs(m.to_col - m.from_col) == 2) {
        if (m.to_col == 6) {            /* petit roque : tour de h vers f */
            g->board[m.to_row][5] = g->board[m.to_row][7];
            g->board[m.to_row][7].type = EMPTY;
            g->board[m.to_row][7].side = SIDE_NONE;
        }
        if (m.to_col == 2) {            /* grand roque : tour de a vers d */
            g->board[m.to_row][3] = g->board[m.to_row][0];
            g->board[m.to_row][0].type = EMPTY;
            g->board[m.to_row][0].side = SIDE_NONE;
        }
    }

    /* Droits de roque : le roi qui bouge perd ses deux roques */
    if (p->type == KING && p->side == SIDE_WHITE) {
        g->castling &= ~CASTLE_WK;
        g->castling &= ~CASTLE_WQ;
    }
    if (p->type == KING && p->side == SIDE_BLACK) {
        g->castling &= ~CASTLE_BK;
        g->castling &= ~CASTLE_BQ;
    }

    /* Droits de roque : un coup qui part d'un coin ou y arrive retire ce roque */
    if ((m.from_row == 0 && m.from_col == 0) || (m.to_row == 0 && m.to_col == 0)) g->castling &= ~CASTLE_WQ;
    if ((m.from_row == 0 && m.from_col == 7) || (m.to_row == 0 && m.to_col == 7)) g->castling &= ~CASTLE_WK;
    if ((m.from_row == 7 && m.from_col == 0) || (m.to_row == 7 && m.to_col == 0)) g->castling &= ~CASTLE_BQ;
    if ((m.from_row == 7 && m.from_col == 7) || (m.to_row == 7 && m.to_col == 7)) g->castling &= ~CASTLE_BK;

    /* Changement de joueur*/
    if (g->turn == SIDE_BLACK){ 
        g->turn = SIDE_WHITE;
    }

    else if (g->turn == SIDE_WHITE) {
        g->turn = SIDE_BLACK;
    }
}

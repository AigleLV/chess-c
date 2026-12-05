#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "rules.h"

/* CAVALIER */
static int knight_can_move(Move m)
{
    // calcule dr et dc, puis retourne la condition du tableau
    int dr = m.to_row - m.from_row;   // déplacement vertical   (+ = vers le haut)
    int dc = m.to_col - m.from_col;   // déplacement horizontal (+ = vers la droite)
    if ((abs(dr) == 2 && abs(dc) == 1) || (abs(dr) == 1 && abs(dc) == 2)){
        return 1;
    }

    else {
        return 0;
    }
} 

/* ROI */
static int king_can_move(Move m)
{
    int dr = m.to_row - m.from_row;
    int dc = m.to_col - m.from_col;
    if (abs(dr) <= 1 && abs(dc)<= 1){
        return 1;
    }
    else {
        return 0;
    }
}

/* Verification si la ligne pour deplace est vide */
static int sign(int x)
{
    if (x < 0) return -1;
    else if (x == 0) return 0;
    else return 1;
}

static int path_is_clear(const Game *g, Move m)
{
    int step_r = sign(m.to_row - m.from_row);
    int step_c = sign(m.to_col - m.from_col);

    int r = m.from_row + step_r;   // première case après le départ
    int c = m.from_col + step_c;

    while (m.to_col != c || m.to_row != r) {
        if (g->board[r][c].type != EMPTY) return 0;
        r += step_r;
        c += step_c;
    }
    return 1;
}

/* TOUR */
static int rook_can_move(const Game *g, Move m)
{
    int dr = m.to_row - m.from_row;
    int dc = m.to_col - m.from_col;

    if (dr != 0 && dc != 0){
        return 0;
    }
    else {
        return path_is_clear(g, m);
    }
}

/* FOU */
static int bishop_can_move(const Game *g, Move m)
{
    int dr = m.to_row - m.from_row;
    int dc = m.to_col - m.from_col;

    if (dr != dc && -dr != dc ){
        return 0;
    }
    else {
        return path_is_clear(g, m);
    }
}

/* DAME */
static int queen_can_move(const Game *g, Move m)
{
    int dr = m.to_row - m.from_row;
    int dc = m.to_col - m.from_col;

    if ((dr != dc && -dr != dc ) && (dr != 0 && dc != 0)){    // On verifie les diagonals et les lignes
        return 0;
    }

    else {
        return path_is_clear(g, m);
    }
}

/* PION */
static int pawn_can_move(const Game *g, Move m)
{
    Piece from = g->board[m.from_row][m.from_col];
    Piece to   = g->board[m.to_row][m.to_col];
    int dr = m.to_row - m.from_row;
    int dc = m.to_col - m.from_col;

    /* pion blanc*/
    if (from.side == SIDE_WHITE){
        /* Si le pion est sur la ligne 2 */
        if (m.from_row == 1){   // 1 pas 2 car on commence a 0
            if (dr != 1 && dr != 2) return 0;
        }
        else if (dr != 1) return 0; // Autre que la ligne 2

        if (dr == 2 && g->board[m.from_row + 1][m.from_col].type != EMPTY) return 0;
        if (dc == 0 && to.side == SIDE_NONE) return 1;
        
        /*verifie si il peut prendre en diagonale une piece enemie*/
        if (abs(dc) == 1 && dr == 1 && to.side == SIDE_BLACK){
            return 1;
        }
        else return 0;


    }
    /* pion noire*/
    else if (from.side == SIDE_BLACK) {
        /* Si le pion est sur la ligne 6 */
        if (m.from_row == 6){   // 1 pas 2 car on commence a 0
            if (dr != -1 && dr != -2) return 0;
        }
        else if (dr != -1) return 0; // Autre que la ligne 2

        if (dr == -2 && g->board[m.from_row - 1][m.from_col].type != EMPTY) return 0;
        if (dc == 0 && to.side == SIDE_NONE) return 1;
        
        /*verifie si il peut prendre en diagonale une piece enemie*/
        if (abs(dc) == 1 && dr == -1 && to.side == SIDE_WHITE){
            return 1;
        }
        else return 0;
    }
    
    return 1;
}


int is_pseudo_legal(const Game *g, Move m)
{
    Piece from = g->board[m.from_row][m.from_col];
    Piece to   = g->board[m.to_row][m.to_col];

    /* Verifier si le coups est possible, prerequis*/
    if (from.side == SIDE_NONE) return 0;   // Si la case de depart est vide O
    if (from.side != g->turn) return 0;   // Si la case de depart appartiend bien au joueur
    if (to.side == g->turn) return 0;   // Si la case d'arriver n'est pas celle du joueur
    if (m.from_col == m.to_col && m.from_row == m.to_row) return 0; // Si la case est differente que celle de depart

    switch (from.type){
        case KNIGHT:
            return knight_can_move(m);

        case KING:
            return king_can_move(m);

        case ROOK:
            return rook_can_move(g, m);

        case BISHOP:
            return bishop_can_move(g, m);

        case QUEEN:
            return queen_can_move(g, m);

        case PAWN:
            return pawn_can_move(g, m);
        
    
        default:
            return 1;
    }
}
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "rules.h"

/* Promotion possible*/
static const PieceType promos[4] = { QUEEN, ROOK, BISHOP, KNIGHT };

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
        if (abs(dc) == 1 && dr == 1 && (to.side == SIDE_BLACK || (m.to_row == g->ep_row && m.to_col == g->ep_col))) {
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
        if (abs(dc) == 1 && dr == -1 && (to.side == SIDE_WHITE || (m.to_row == g->ep_row && m.to_col == g->ep_col))) {
            return 1;
        }
        else return 0;
    }
    
    return 1;
}

/* Fonction qui regarde si le coup est possible */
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

static int find_king(const Game *g, Side s, int *row, int *col)
{
    for (int ligne = 0; ligne < 8; ligne++){
        for (int colonne = 0; colonne < 8; colonne++){
            if (g->board[ligne][colonne].type == KING && g->board[ligne][colonne].side == s){
                *row = ligne;
                *col = colonne;
                return 1;
            }
        }
    }
    return 0;
}

static int is_square_attacked(const Game *g, int row, int col, Side by)
{
    Game tmp = *g;
    tmp.turn = by;

    tmp.board[row][col].type = PAWN;
    if (by == SIDE_WHITE) tmp.board[row][col].side = SIDE_BLACK;
    else tmp.board[row][col].side = SIDE_WHITE;

    for (int r = 0; r < 8; r++){
        for (int c = 0; c < 8; c++){
                if (tmp.board[r][c].side == by){
                    Move ce_move = { r, c, row, col, EMPTY };
                    if (is_pseudo_legal(&tmp, ce_move)) return 1;
                }
        }
    }
    return 0;
}

/* Fonction si on est en echec */
int in_check(const Game *g, Side s)
{
    int row, col;
    Side att = SIDE_NONE;
    find_king(g, s, &row, &col);
    // s est celui qui attaque
    if (s == SIDE_BLACK) att = SIDE_WHITE;
    else if (s == SIDE_WHITE) att = SIDE_BLACK;
    return is_square_attacked(g, row, col, att);
}

/* Fonction qui regarde si le roque est autorisé */
static int can_castle(const Game *g, Move m)
{
    int row = 0;
    Side adv = SIDE_BLACK;
    int right_k = CASTLE_WK;
    int right_q = CASTLE_WQ;

    if (g->turn == SIDE_BLACK) {
        row = 7;
        adv = SIDE_WHITE;
        right_k = CASTLE_BK;
        right_q = CASTLE_BQ;
    }

    /* 1. le roi doit être sur sa case de départ (e1 ou e8) */
    if (m.from_row != row || m.from_col != 4) return 0;

    /* petit roque */
    if (m.to_col == 6) {
        if ((g->castling & right_k) == 0) return 0;                                      /* 2. droit perdu */
        if (g->board[row][5].type != EMPTY || g->board[row][6].type != EMPTY) return 0;  /* 3. cases vides */
        if (in_check(g, g->turn)) return 0;                                              /* 4. pas en échec */
        if (is_square_attacked(g, row, 5, adv)) return 0;                                /* 5. f1/f8 pas attaquée */
        return 1;
    }

    /* grand roque */
    if (m.to_col == 2) {
        if ((g->castling & right_q) == 0) return 0;
        if (g->board[row][1].type != EMPTY || g->board[row][2].type != EMPTY || g->board[row][3].type != EMPTY) return 0;
        if (in_check(g, g->turn)) return 0;
        if (is_square_attacked(g, row, 3, adv)) return 0;                                /* d1/d8 pas attaquée */
        return 1;
    }

    return 0;
}

/* Fonction qui regarde si le coup est jouable */
int is_legal(const Game *g, Move m)
{
    Piece p = g->board[m.from_row][m.from_col];
    int roque = (p.type == KING && p.side == g->turn && m.from_row == m.to_row && abs(m.to_col - m.from_col) == 2);

    /* le roque a ses propres règles, les autres coups passent par is_pseudo_legal */
    if (roque && can_castle(g, m) == 0) return 0;
    if (!roque && is_pseudo_legal(g, m) == 0) return 0;

    /* on joue le coup sur une copie : interdit s'il laisse notre roi en échec */
    Side me = g->turn;
    Game tmp = *g;
    apply_move(&tmp, m);
    if (in_check(&tmp, me)) return 0;
    else return 1;
}

int generate_legal_moves(const Game *g, Move list[])
{
    int count = 0;
 
    for (int fr = 0; fr < 8; fr++){
        for (int fc = 0; fc < 8; fc++){
            if (g->board[fr][fc].side == g->turn){
                for (int tr = 0; tr < 8; tr++){
                    for (int tc = 0; tc < 8; tc++){
                    
                        Move m = { fr, fc, tr, tc, EMPTY };
                        if (is_legal(g,m)){
                            if (g->board[fr][fc].type == PAWN && (tr == 7 || tr == 0)){
                                for (int k = 0; k <=3; k++){
                                    m.promo = promos[k];
                                    if (count < MAX_MOVES) {
                                        list[count] = m;
                                        count ++;
                                    }
                                
                                }
                            }
                            else {
                                if (count < MAX_MOVES){
                                    list[count] = m;
                                    count ++;                                    
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return count;
}

int insufficient_material(const Game *g)
{
    int compt_w = 0;
    int compt_b = 0;

    for (int li = 0; li <= 7; li++){
        for (int col = 0; col <= 7; col++){
            if (g->board[li][col].type == PAWN) return 0;
            if (g->board[li][col].type == ROOK) return 0;
            if (g->board[li][col].type == QUEEN) return 0;

            if (g->board[li][col].type == BISHOP){
                if (g->board[li][col].side == SIDE_WHITE) compt_w++;
                if (g->board[li][col].side == SIDE_BLACK) compt_b++;
            }
            if (g->board[li][col].type == KNIGHT){
                if (g->board[li][col].side == SIDE_WHITE) compt_w++;
                if (g->board[li][col].side == SIDE_BLACK) compt_b++;
            }
        }
    }
    if ((compt_b + compt_w) <= 1) return 1;
    
    return 0;
}


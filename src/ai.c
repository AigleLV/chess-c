#include <stdlib.h>

#include "ai.h"
#include "rules.h"

/* CONSTANTE */
#define MATE_SCORE 100000
#define INFINI     1000000

/* Bonus par case, vus du côté des blancs : ligne 0 du tableau = rangée 8 (en haut). */
static const int BONUS_PION[8][8] = {
    {  0,  0,  0,  0,  0,  0,  0,  0 },
    { 50, 50, 50, 50, 50, 50, 50, 50 },
    { 10, 10, 20, 30, 30, 20, 10, 10 },
    {  5,  5, 10, 25, 25, 10,  5,  5 },
    {  0,  0,  0, 20, 20,  0,  0,  0 },
    {  5, -5,-10,  0,  0,-10, -5,  5 },
    {  5, 10, 10,-20,-20, 10, 10,  5 },
    {  0,  0,  0,  0,  0,  0,  0,  0 }
};

static const int BONUS_CAVALIER[8][8] = {
    {-50,-40,-30,-30,-30,-30,-40,-50 },
    {-40,-20,  0,  0,  0,  0,-20,-40 },
    {-30,  0, 10, 15, 15, 10,  0,-30 },
    {-30,  5, 15, 20, 20, 15,  5,-30 },
    {-30,  0, 15, 20, 20, 15,  0,-30 },
    {-30,  5, 10, 15, 15, 10,  5,-30 },
    {-40,-20,  0,  5,  5,  0,-20,-40 },
    {-50,-40,-30,-30,-30,-30,-40,-50 }
};

static const int BONUS_FOU[8][8] = {
    {-20,-10,-10,-10,-10,-10,-10,-20 },
    {-10,  0,  0,  0,  0,  0,  0,-10 },
    {-10,  0,  5, 10, 10,  5,  0,-10 },
    {-10,  5,  5, 10, 10,  5,  5,-10 },
    {-10,  0, 10, 10, 10, 10,  0,-10 },
    {-10, 10, 10, 10, 10, 10, 10,-10 },
    {-10,  5,  0,  0,  0,  0,  5,-10 },
    {-20,-10,-10,-10,-10,-10,-10,-20 }
};

static const int BONUS_TOUR[8][8] = {
    {  0,  0,  0,  0,  0,  0,  0,  0 },
    {  5, 10, 10, 10, 10, 10, 10,  5 },
    { -5,  0,  0,  0,  0,  0,  0, -5 },
    { -5,  0,  0,  0,  0,  0,  0, -5 },
    { -5,  0,  0,  0,  0,  0,  0, -5 },
    { -5,  0,  0,  0,  0,  0,  0, -5 },
    { -5,  0,  0,  0,  0,  0,  0, -5 },
    {  0,  0,  0,  5,  5,  0,  0,  0 }
};

static const int BONUS_DAME[8][8] = {
    {-20,-10,-10, -5, -5,-10,-10,-20 },
    {-10,  0,  0,  0,  0,  0,  0,-10 },
    {-10,  0,  5,  5,  5,  5,  0,-10 },
    { -5,  0,  5,  5,  5,  5,  0, -5 },
    {  0,  0,  5,  5,  5,  5,  0, -5 },
    {-10,  5,  5,  5,  5,  5,  0,-10 },
    {-10,  0,  5,  0,  0,  0,  0,-10 },
    {-20,-10,-10, -5, -5,-10,-10,-20 }
};

static const int BONUS_ROI[8][8] = {
    {-30,-40,-40,-50,-50,-40,-40,-30 },
    {-30,-40,-40,-50,-50,-40,-40,-30 },
    {-30,-40,-40,-50,-50,-40,-40,-30 },
    {-30,-40,-40,-50,-50,-40,-40,-30 },
    {-20,-30,-30,-40,-40,-30,-30,-20 },
    {-10,-20,-20,-20,-20,-20,-20,-10 },
    { 20, 20,  0,  0,  0,  0, 20, 20 },
    { 20, 30, 10,  0,  0, 10, 30, 20 }
};

static int bonus_case(Piece p, int li, int col)
{
    int ligne_tab = 0;
    if (p.side == SIDE_WHITE) ligne_tab = 7 - li;
    else if (p.side == SIDE_BLACK) ligne_tab = li;

    switch (p.type) {
        case PAWN:   return BONUS_PION[ligne_tab][col];
        case KNIGHT: return BONUS_CAVALIER[ligne_tab][col];
        case BISHOP: return BONUS_FOU[ligne_tab][col];
        case ROOK: return BONUS_TOUR[ligne_tab][col];
        case QUEEN: return BONUS_DAME[ligne_tab][col];
        case KING: return BONUS_ROI[ligne_tab][col];
        
        default:     return 0;      /* EMPTY */
    }
}

Move ai_random_move(const Game *g)
{
    Move coups[MAX_MOVES];
    int nb_coups = generate_legal_moves(g, coups);

    int n = rand() % nb_coups;

    return coups[n];
}

int evaluate(const Game *g)
{
    int compt = 0;
    for(int li = 0; li <= 7; li++){
        for(int col =0; col <=7; col++){
            int piece = 0;
            if (g->board[li][col].type == PAWN) piece = 100;
            else if (g->board[li][col].type == KNIGHT) piece = 320;
            else if (g->board[li][col].type == BISHOP) piece = 330;
            else if (g->board[li][col].type == ROOK) piece = 500;
            else if (g->board[li][col].type == QUEEN) piece = 900;
            else if (g->board[li][col].type == KING) piece = 0;

            piece = piece + bonus_case(g->board[li][col], li, col);


            if (g->board[li][col].side == SIDE_WHITE){
                compt = compt + piece;
            }
            else if (g->board[li][col].side == SIDE_BLACK){
                compt = compt - piece;
            }
        }
    }

    return compt;
}

static int valeur_piece(PieceType t)
{
    switch (t)
    {

    case PAWN:
        return 100;

    case KNIGHT:
        return 320;

     case BISHOP:
        return 330;

    case ROOK:
        return 500;

    case QUEEN:
        return 900;

    default:
        return 0;
    }
}

static int note_coup(const Game *g, Move m)
{
    Piece victime = g->board[m.to_row][m.to_col];
    Piece attaquant = g->board[m.from_row][m.from_col];
    int note = 0;
    if (victime.type != EMPTY){
        note = 10 * valeur_piece(victime.type) - valeur_piece(attaquant.type);
    }
    if (m.promo != EMPTY){
        note = note + valeur_piece(m.promo);
    }

    return note;
}

static void trier_coups(const Game *g, Move coups[], int n)
{
    int note[MAX_MOVES];
    for (int i = 0; i <= (n-1); i++){
        note[i] = note_coup(g, coups[i]);
    }

    for (int i = 0; i <= (n-1); i++){
        Move coup_courant = coups[i];
        int note_courant = note[i];
        int j = i - 1;
        while (j >= 0 && (note[j] < note_courant))
        {
            coups[j+1] = coups[j];
            note[j+1] = note[j];
            j--;
        }
        coups[j+1] = coup_courant;
        note[j+1] = note_courant;
        
    
    }


}

Move ai_greedy_move(const Game *g)
{
    Move coups[MAX_MOVES];
    int score_coups[MAX_MOVES];
    int nb_coups = generate_legal_moves(g, coups);

    int best = 0;
    for (int i = 0; i < nb_coups; i++){
        Game tmp = *g;
        apply_move(&tmp, coups[i]);
        score_coups[i] = evaluate(&tmp);

        if (g->turn == SIDE_WHITE){
            if (score_coups[i] >= score_coups[best]){
                best = i;
            }
        }
        else if (g->turn == SIDE_BLACK){
            if (score_coups[i] <= score_coups[best]){
                best = i;
            }
        }
    }

    return coups[best];
}

static int minimax(const Game *g, int depth)
{
    Move coups[MAX_MOVES];
    int n = generate_legal_moves(g, coups);
    int meilleure;

    if (n == 0){
        if (in_check(g, g->turn)){
            if (g->turn == SIDE_WHITE) return -MATE_SCORE - depth;
            else if (g->turn == SIDE_BLACK) return +MATE_SCORE + depth;
        }
        else return 0;
    }
    if (depth == 0) return evaluate(g);
    
    if (g->turn == SIDE_WHITE) meilleure = -INFINI;
    if (g->turn == SIDE_BLACK) meilleure = +INFINI;

    for (int i = 0; i < n; i++){
        Game tmp = *g;
        apply_move(&tmp, coups[i]);
        int note = minimax(&tmp, depth - 1);
        if (g->turn == SIDE_WHITE && note > meilleure) meilleure = note;
        if (g->turn == SIDE_BLACK && note < meilleure) meilleure = note;    
    }

    return meilleure;
}

Move ai_minimax_move(const Game *g, int depth) 
{
    Move coups[MAX_MOVES];
    int score_coups[MAX_MOVES];
    int nb_coups = generate_legal_moves(g, coups);

    int best = 0;
    for (int i = 0; i < nb_coups; i++){
        Game tmp = *g;
        apply_move(&tmp, coups[i]);
        score_coups[i] = minimax(&tmp, depth - 1);

        if (g->turn == SIDE_WHITE){
            if (score_coups[i] >= score_coups[best]){
                best = i;
            }
        }
        else if (g->turn == SIDE_BLACK){
            if (score_coups[i] <= score_coups[best]){
                best = i;
            }
        }
    }

    return coups[best];
}

static int alphabeta(const Game *g, int depth, int alpha, int beta)
{
    Move coups[MAX_MOVES];
    int n = generate_legal_moves(g, coups);
    int meilleur = 0;

    if (n == 0){
        if (in_check(g, g->turn)){
            if (g->turn == SIDE_WHITE) return -MATE_SCORE - depth;
            else if (g->turn == SIDE_BLACK) return +MATE_SCORE + depth;
        }
        else return 0;
    }

    if (depth == 0) return evaluate(g);
    trier_coups(g, coups, n); 

    if (g->turn == SIDE_WHITE){
        meilleur = -INFINI;
        for (int i = 0; i < n && (alpha < beta); i++){
            Game copie = *g;
            apply_move(&copie, coups[i]);
            int note = alphabeta(&copie, depth - 1, alpha, beta);

            if (note > meilleur) meilleur = note;
            if (meilleur > alpha) alpha = meilleur;

        }
    }

    else if (g->turn == SIDE_BLACK){
        meilleur = +INFINI;
        for (int i = 0; i < n && (alpha < beta); i++){
            Game copie = *g;
            apply_move(&copie, coups[i]);
            int note = alphabeta(&copie, depth - 1, alpha, beta);

            if (note < meilleur) meilleur = note;
            if (meilleur < beta) beta = meilleur;

        }
    }

    return meilleur;

}

Move ai_alphabeta_move(const Game *g, int depth)
{
    Move coups[MAX_MOVES];
    int score_coups[MAX_MOVES];
    int nb_coups = generate_legal_moves(g, coups);
    trier_coups(g, coups, nb_coups);

    int best = 0;
    int alpha = -INFINI;
    int beta = +INFINI;
    for (int i = 0; i < nb_coups; i++){
        Game tmp = *g;
        apply_move(&tmp, coups[i]);
        score_coups[i] = alphabeta(&tmp, depth - 1, alpha, beta);

        if (g->turn == SIDE_WHITE){
            if (score_coups[i] > score_coups[best]){
                best = i;
            }
            if (score_coups[best] > alpha) alpha = score_coups[best];
        }

        else if (g->turn == SIDE_BLACK){
            if (score_coups[i] < score_coups[best]){
                best = i;
            }
            if (score_coups[best] < beta) beta = score_coups[best];
        }
    }

    return coups[best];    

}


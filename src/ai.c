#include <stdlib.h>

#include "ai.h"
#include "rules.h"

/* CONSTANTE */
#define MATE_SCORE 100000
#define INFINI     1000000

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
            if (g->turn == SIDE_WHITE) return -MATE_SCORE;
            else if (g->turn == SIDE_BLACK) return +MATE_SCORE;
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

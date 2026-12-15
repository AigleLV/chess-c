#ifndef MOVE_H
#define MOVE_H

#include "board.h"

typedef struct {
    int from_row, from_col;
    int to_row,   to_col;
    PieceType promo;   /* pièce choisie en cas de promotion, EMPTY sinon */
} Move;

int  parse_move(const char *str, Move *m);
void apply_move(Game *g, Move m);

#endif
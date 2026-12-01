#ifndef BOARD_H
#define BOARD_H

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { NONE, WHITE, BLACK } Color;

typedef struct {
    PieceType type;
    Color     color;
} Piece;

typedef struct {
    Piece board[8][8];
    Color turn;
} Game;

void board_init(Game *g);
void board_print(const Game *g);
char piece_to_char(Piece p);

#endif
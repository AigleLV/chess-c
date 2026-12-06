#ifndef BOARD_H
#define BOARD_H

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { SIDE_NONE, SIDE_WHITE, SIDE_BLACK } Side;

typedef struct {
    PieceType type;
    Side side;
} Piece;

typedef struct {
    Piece board[8][8];
    Side turn;
    int   ep_row, ep_col;   /* case de prise en passant, -1 si aucune */
} Game;

void board_init(Game *g);
void board_print(const Game *g);
char piece_to_char(Piece p);

#endif
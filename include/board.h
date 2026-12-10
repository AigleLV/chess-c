#ifndef BOARD_H
#define BOARD_H

#define CASTLE_WK 1   /* 0001 : petit roque blanc */
#define CASTLE_WQ 2   /* 0010 : grand roque blanc */
#define CASTLE_BK 4   /* 0100 : petit roque noir  */
#define CASTLE_BQ 8   /* 1000 : grand roque noir  */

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
    int castling;
    int halfmove;
    int fullmove;
} Game;

void board_init(Game *g);
void board_print(const Game *g);
char piece_to_char(Piece p);
const char *piece_to_utf8(Piece p);

#endif
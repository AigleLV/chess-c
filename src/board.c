#include <stdio.h>
#include <ctype.h>
#include "board.h"

char piece_to_char(Piece p)
{
    char c;

    switch (p.type)
    {
    case PAWN:
        c = 'p';
        break;

    case KNIGHT:
        c = 'n';
        break;

    case BISHOP:
        c = 'b';
        break;

    case ROOK:
        c = 'r';
        break;

    case QUEEN:
        c = 'q';
        break;

    case KING:
        c = 'k';
        break;

    case EMPTY:
        c = '.';
        break;

    default:
        c = '?';
        break;
    }

    /* Les pièces blanches s'affichent en majuscules */
    if (p.side == SIDE_WHITE)
        c = toupper(c);

    return c;
}

/* Renvoie le symbole Unicode de la pièce (une chaîne UTF-8 de 3 octets) */
const char *piece_to_utf8(Piece p)
{
    if (p.side == SIDE_WHITE) {
        switch (p.type) {
        case KING:   return "♔";
        case QUEEN:  return "♕";
        case ROOK:   return "♖";
        case BISHOP: return "♗";
        case KNIGHT: return "♘";
        case PAWN:   return "♙";
        default:     return "?";
        }
    }
    if (p.side == SIDE_BLACK) {
        switch (p.type) {
        case KING:   return "♚";
        case QUEEN:  return "♛";
        case ROOK:   return "♜";
        case BISHOP: return "♝";
        case KNIGHT: return "♞";
        case PAWN:   return "♟";
        default:     return "?";
        }
    }
    return ".";   /* case vide */
}

void board_init(Game *g)
{
    g->halfmove = 0;
    g->fullmove = 1;
    /* Faire que les premiers a commence sont les blancs. */
    g->turn = SIDE_WHITE;
    g->ep_col = -1;
    g->ep_row = -1;

    /* Pour les rocs */
    g->castling = CASTLE_WK | CASTLE_WQ | CASTLE_BK | CASTLE_BQ;

    for (int ligne = 0; ligne < 8; ligne++){
        for (int col = 0; col < 8; col++){
            g->board[ligne][col].type = EMPTY;
            g->board[ligne][col].side = SIDE_NONE;

        }
    }
    PieceType back[8] = { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK };

    for (int col = 0; col < 8; col++){
        /* Placement des pions */
        g->board[1][col].type = PAWN;
        g->board[1][col].side = SIDE_WHITE;

        g->board[6][col].type = PAWN;
        g->board[6][col].side = SIDE_BLACK;

        /* Placement des autres pièces */
        g->board[0][col].type = back[col];
        g->board[0][col].side = SIDE_WHITE;

        g->board[7][col].type = back[col];
        g->board[7][col].side = SIDE_BLACK;

    }
}

void board_print(const Game *g)
{
    printf("  a b c d e f g h\n");
    for (int ligne = 7; ligne >= 0; ligne--){
        printf("%d ", ligne + 1);
        for (int col = 0; col < 8; col++){
            printf("%s ", piece_to_utf8(g->board[ligne][col]));
        }
        printf("%d\n", ligne + 1);
    }
    printf("  a b c d e f g h\n");
}


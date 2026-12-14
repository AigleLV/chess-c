#include <stdio.h>

#include "fen.h"
#include "board.h"
#include <ctype.h>

void game_to_fen(const Game *g, char fen[FEN_MAX])
{
    int i = 0;
    for (int ligne = 7; ligne >= 0; ligne --){
        int vides =0;
        for (int colonne = 0; colonne <= 7; colonne++){
            if (g->board[ligne][colonne].type == EMPTY) {
                vides++ ;
            }
            else {
                if (vides > 0){
                    fen[i++] = '0' + vides;
                    vides = 0;
                }
                fen[i++]= piece_to_char(g->board[ligne][colonne]);
            }
        }
        if (vides > 0){
            fen[i++] = '0'  + vides;

        }
        if (ligne > 0){
            fen[i++] = '/';
        }
    }

    /* Ajout de l'espace */
    fen[i++] = ' ';

    /* Couleur du jouer */
    if (g->turn == SIDE_WHITE) fen[i ++] = 'w';
    else fen[i ++] = 'b';

    /* Ajout de l'espace */
    fen[i++] = ' ';

    /* Roque : K, Q, k, q */
    if (g->castling & CASTLE_WK) fen[i++] = 'K';
    if (g->castling & CASTLE_WQ) fen[i++] = 'Q';
    if (g->castling & CASTLE_BK) fen[i++] = 'k';
    if (g->castling & CASTLE_BQ) fen[i++] = 'q';

    if (g->castling == 0) fen[i++] = '-';

    /* Ajout de l'espace */
    fen[i++] = ' ';
    
    /* Case en passant */
    if (g->ep_row == -1) fen[i++] = '-';
    else {
        fen[i++] = 'a' + g->ep_col;
        fen[i++] = '1' + g->ep_row;
    }

    /* Ajout de l'espace */
    fen[i++] = ' ';
    
    /* Compteurs (snprintf écrit les nombres en texte, ajoute le '\0' et ne dépasse jamais FEN_MAX) */
    snprintf(fen + i, FEN_MAX - i, "%d %d", g->halfmove, g->fullmove);
}


/* Convertit une lettre FEN en pièce. Renvoie 1 si ok, 0 si lettre inconnue */
static int char_to_piece(char c, Piece *p)
{
    if (isupper(c)) p->side = SIDE_WHITE;
    else p->side = SIDE_BLACK;

    switch (tolower(c)) {
    case 'p': p->type = PAWN;   return 1;
    case 'n': p->type = KNIGHT; return 1;
    case 'b': p->type = BISHOP; return 1;
    case 'r': p->type = ROOK; return 1;
    case 'q': p->type = QUEEN; return 1;
    case 'k': p->type = KING; return 1;

    default:  return 0;
    }
    
}

int fen_to_game(const char *fen, Game *g)
{
    Game tmp;
    char placement[72], trait, roques[5], ep[3];
    int demi, coup;

    /* Étape 1 : découper les champs (4 obligatoires, les 2 compteurs facultatifs) */
    int n = sscanf(fen, "%71s %c %4s %2s %d %d", placement, &trait, roques, ep, &demi, &coup);
    if (n == 4) {
        demi = 0;
        coup = 1;
    }
    else if (n != 6) return 0;
    if (demi < 0 || coup < 1) return 0;

    /* Étape 2 : vider le plateau de tmp */
    for(int ligne = 0; ligne <=7; ligne++){
        for(int colonne = 0; colonne <= 7; colonne++){
            tmp.board[ligne][colonne].type = EMPTY;
            tmp.board[ligne][colonne].side = SIDE_NONE;
        }
    }

    /* Étape 3 : lire le placement, caractère par caractère */
    int row = 7, col = 0;
    for (int k = 0; placement[k] != '\0'; k++) {
        char c = placement[k];

        if (c >= '1' && c <= '8') {
            col += c - '0';
            if (col > 8) return 0;
        }
        else if (c == '/') {
            if (col != 8) return 0;
            else {
                row--;
                col = 0;
            }
            if (row < 0) return 0;

        }

        else {
            if ( col == 8) return 0;
            Piece p;
            if (char_to_piece(c, &p) == 0 ) return 0;
            tmp.board[row][col] = p;
            col ++;
        }
    }
    if (row != 0 || col != 8) return 0;   /* les 8 rangées doivent être complètes */

    /* Étape 4 : le trait */
    if (trait == 'w') tmp.turn = SIDE_WHITE;
    else if (trait == 'b') tmp.turn = SIDE_BLACK;
    else {
        tmp.turn = SIDE_NONE;
        return 0;
    } /* Pour eviter si il y a une erreur */

    /* Étape 5 : les roques */
    tmp.castling = 0;
    for (int k = 0; roques[k] != '\0'; k++) {
        if (roques[k] == 'K') tmp.castling |= CASTLE_WK ;
        else if (roques[k] == 'Q') tmp.castling |= CASTLE_WQ ;
        else if (roques[k] == 'k') tmp.castling |= CASTLE_BK ;
        else if (roques[k] == 'q') tmp.castling |= CASTLE_BQ ;
        else if (roques[k] == '-') /* rien à faire */ ;
        else return 0;
    }

    /* Étape 6 : la case en passant */
    if ( ep[0] == '-') {
        tmp.ep_row = -1;
        tmp.ep_col = -1;
    }
    else {
        tmp.ep_col = ep[0] - 'a';
        tmp.ep_row = ep[1] - '1';
        if (tmp.ep_col < 0 || tmp.ep_col > 7 || tmp.ep_row < 0 || tmp.ep_row > 7) return 0;
    }

    /* Étape 6 bis : exactement un roi de chaque couleur */
    int rois_blancs = 0, rois_noirs = 0;
    for (int ligne = 0; ligne <= 7; ligne++) {
        for (int colonne = 0; colonne <= 7; colonne++) {
            if (tmp.board[ligne][colonne].type == KING) {
                if (tmp.board[ligne][colonne].side == SIDE_WHITE) rois_blancs++;
                else rois_noirs++;
            }
        }
    }
    if (rois_blancs != 1 || rois_noirs != 1) return 0;

    tmp.halfmove = demi;
    tmp.fullmove = coup;
    
    /* Étape 7 : tout est valide, on remplace la vraie partie */
    *g = tmp;
    return 1;
}

/* Fonction pour sauvegarder une partie */
int save_game(const char *path, const Game *g)
{
    char fen[FEN_MAX];
    game_to_fen(g, fen);

    FILE *f = fopen(path, "w");
    if (f == NULL) return 0;

    fprintf(f, "%s", fen);
    fprintf(f, "\n");

    fclose(f);
    return 1;
}

/* Fonction pour charger une partie */
int load_game(const char *path, Game *g)
{
     FILE *f = fopen(path, "r");
     if (f == NULL) return 0;

    char ligne[FEN_MAX + 2];

    if ((fgets(ligne, sizeof(ligne), f)) == NULL){
        fclose(f);
        return 0;
    }

    fclose(f);
    return fen_to_game(ligne, g);
}


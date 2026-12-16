#include <stdio.h>
#include "raylib.h"

#include "board.h"
#include "move.h"
#include "rules.h"
#include "history.h"
#include "fen.h"
#include "ai.h"

#define CASE   80                  // taille d'une case en pixels
#define BAR    40                  // hauteur de la barre de texte en bas
#define WIDTH  (8 * CASE)
#define HEIGHT (8 * CASE + BAR)

static const PieceType promos[4] = { QUEEN, ROOK, BISHOP, KNIGHT };

static void draw_piece(Piece p, int x, int y, Font font)
{
    if (p.type != EMPTY) {
        /* le symbole « plein » de la même pièce (♚ ♛ ♜ ...) */
        Piece plein = p;
        plein.side = SIDE_BLACK;
        const char *s_plein = piece_to_utf8(plein);

        /* centrer le symbole dans la case */
        Vector2 taille = MeasureTextEx(font, s_plein, 64, 0);
        Vector2 pos = { x + (CASE - taille.x) / 2, y + (CASE - taille.y) / 2 };

        if (p.side == SIDE_WHITE) {
            DrawTextEx(font, s_plein, pos, 64, 0, WHITE);           /* intérieur blanc */
            DrawTextEx(font, piece_to_utf8(p), pos, 64, 0, BLACK);  /* contour noir */
        } else {
            DrawTextEx(font, s_plein, pos, 64, 0, BLACK);
        }
    }
}

static void draw_board(const Game *g, Font font)
{
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            int x = col * CASE;
            int y = (7 - row) * CASE;              // la rangée 8 est en HAUT de l'écran

            Color c = ((row + col) % 2 == 0) ? BROWN : BEIGE;
            DrawRectangle(x, y, CASE, CASE, c);

            Piece p = g->board[row][col];
            draw_piece(p, x, y, font);            
        }
    }
}


int main(void)
{
    Game game;
    board_init(&game);

    InitWindow(WIDTH, HEIGHT, "Chess");
    SetTargetFPS(60);

    History hist;
    history_init(&hist);

    const char *message = "";
 
    /* Police qui contient les pièces d'échecs (♔ = U+2654 ... ♟ = U+265F) */
    int codepoints[12];
    for (int i = 0; i < 12; i++) codepoints[i] = 0x2654 + i;
    Font font = LoadFontEx("/System/Library/Fonts/Supplemental/Arial Unicode.ttf", 64, codepoints, 12);

    // Pour utiliser la souris
    int selected = 0; // piece selection = 1
    int sel_row = 0;
    int sel_col = 0;

    int promo_en_attente = 0;   // 1 = le menu de promotion est affiché
    Move coup_promo;            // le coup mis de côté en attendant le choix

    int attente = 0;

    while (!WindowShouldClose()) {
        Move list[MAX_MOVES];
        int n = generate_legal_moves(&game, list);
        int game_over = (n == 0 || game.halfmove >= 100 || count_repetitions(&hist, &game) >= 3 || insufficient_material(&game) == 1);

        /* 1. Entrées */
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && promo_en_attente) {
            // BLOC C : choix dans le menu de promotion
            Vector2 mouse = GetMousePosition();
            int k = (int)mouse.x / CASE - 2;
            if ((mouse.y >= CASE * 3 && mouse.y < CASE * 4) && ((k >= 0 && k <= 3))){
                coup_promo.promo = promos[k];
                history_push(&hist, &game);
                apply_move(&game, coup_promo);
            }
            promo_en_attente = 0;
        }

        else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !game_over && (game.turn == SIDE_WHITE) ) {
            Vector2 mouse = GetMousePosition();
            int col = (int)mouse.x / CASE;
            int row = 7 - (int)mouse.y / CASE;

            if (col >= 0 && col <= 7 && row >= 0 && row <= 7) { // clic dans le plateau
            
                if (selected == 0) {
                    // PREMIER CLIC

                    if (game.board[row][col].side == game.turn){
                        selected = 1;
                        sel_row = row;
                        sel_col = col;
                    }
                }
                else {
                    // SECOND CLIC
                    Move m = {sel_row, sel_col, row, col, EMPTY};
                    if (is_legal(&game, m)){
                        if (game.board[sel_row][sel_col].type == PAWN && (row == 7 || row == 0)){
                            coup_promo = m;
                            promo_en_attente = 1;
                        }
                        else {
                            history_push(&hist, &game);
                            apply_move(&game, m);
                        }
                    }
                    selected = 0;
                }
            }
        }

       /* Tour de l'IA : on attend 30 images (½ seconde) pour que le coup
           du joueur ait le temps d'être dessiné, puis l'IA joue. */
        if (!game_over && game.turn == SIDE_BLACK) {
            attente++;
            if (attente >= 30) {
                Move coup_ia = ai_alphabeta_move(&game, 4);
                history_push(&hist, &game);
                apply_move(&game, coup_ia);
                attente = 0;
            }
        }
                
        if (IsKeyPressed(KEY_BACKSPACE)) {
            if (history_pop(&hist, &game) == 1) history_pop(&hist, &game);
            selected = 0;
            promo_en_attente = 0;
            attente = 0;
        }

        if (IsKeyPressed(KEY_S)) {
            if (save_game("partie.fen", &game) == 1)message = "Partie sauvegardée";
            else message = "Impossible de sauvegarder";
            selected = 0;
            promo_en_attente = 0;
        }
                
        if (IsKeyPressed(KEY_L)) {
            history_push(&hist, &game);
            if (load_game("partie.fen", &game) == 1) message = "Partie chargée";
            else {
                message = "Impossible de charger";
                history_pop(&hist, &game);
            }
            selected = 0;
            promo_en_attente = 0;
        }

        /* 2. Dessin */
        BeginDrawing();
        ClearBackground(RAYWHITE);
        draw_board(&game, font);

        // Voir la pièce sélectionnée
        if (selected) {
            int x = sel_col * CASE;
            int y = (7 - sel_row) * CASE;
            DrawRectangle(x, y, CASE, CASE, Fade(YELLOW, 0.5f));

        // Les coups possibles
            for (int i = 0; i < n; i++){
                if (list[i].from_row == sel_row && list[i].from_col == sel_col){
                    if (list[i].promo == EMPTY || list[i].promo == QUEEN){
                        int cx = list[i].to_col * CASE + CASE / 2;
                        int cy = (7 - list[i].to_row) * CASE + CASE / 2;
                        DrawCircle(cx, cy, CASE / 6, Fade(BLACK, 0.3f));
                    }
                }
            }
        }

        if (promo_en_attente){
            DrawRectangle(0, 0, 8 * CASE, 8 * CASE, Fade(BLACK, 0.5f));
            for (int k = 0; k <= 3; k++){
                int x = (2 + k) * CASE;
                int y = 3 * CASE;

                DrawRectangle(x, y, CASE, CASE, BEIGE);
                Piece p = {promos[k], SIDE_WHITE};
                draw_piece(p, x, y, font);
            }
        }

        // Affiche le vainqueur
        const char *texte = "";
        if (promo_en_attente){
            texte = "Choisis ta pièce de promotion";
        }

        else if (n == 0 && in_check(&game, game.turn)) {
            if (game.turn == SIDE_BLACK) texte = "Échec et Mat, Victoire des Blancs";
            if (game.turn == SIDE_WHITE) texte = "Échec et Mat, Victoire des Noirs";
        }
        else if (n == 0) {
            texte = "PAT partie nulle";
        }
        else if (game.halfmove >= 100) {
            texte = "Partie nulle (50 coups)";
        }
        else if (count_repetitions(&hist, &game) >= 3) {
            texte = "Partie nulle (triple répétition)";
        }
        else if (insufficient_material(&game)) {
            texte = "Partie nulle (matériel insuffisant)";
        }
        else if (in_check(&game, game.turn)) {
            if (game.turn == SIDE_BLACK) texte = "Les noirs sont en échec";
            if (game.turn == SIDE_WHITE) texte = "Les blancs sont en échec";
        }
        else if (game.turn == SIDE_BLACK) {
            texte = "L'IA réfléchit...";
        }
        else {
            if (game.turn == SIDE_BLACK) texte = "Au tour des noirs";
            if (game.turn == SIDE_WHITE) texte = "Au tour des blancs";
        }

        DrawText(texte, 10, 8 * CASE + 10, 20, BLACK);
        DrawText(message, 400, 8 * CASE + 10, 20, BLACK);

        EndDrawing();
    }
    
    history_free(&hist);
    UnloadFont(font);
    CloseWindow();
    return 0;
}
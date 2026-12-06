#include <stdio.h>
#include "raylib.h"
#include "board.h"
#include "move.h"
#include "rules.h"

#define CASE   80                  // taille d'une case en pixels
#define BAR    40                  // hauteur de la barre de texte en bas
#define WIDTH  (8 * CASE)
#define HEIGHT (8 * CASE + BAR)

static void draw_board(const Game *g)
{
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            int x = col * CASE;
            int y = (7 - row) * CASE;              // la rangée 8 est en HAUT de l'écran

            Color c = ((row + col) % 2 == 0) ? BROWN : BEIGE;
            DrawRectangle(x, y, CASE, CASE, c);

            Piece p = g->board[row][col];
            if (p.type != EMPTY) {
                char txt[2] = { piece_to_char(p), '\0' };
                Color pc = (p.side == SIDE_WHITE) ? WHITE : BLACK;
                DrawText(txt, x + 28, y + 20, 40, pc);
            }
        }
    }
}

int main(void)
{
    Game game;
    board_init(&game);

    InitWindow(WIDTH, HEIGHT, "Chess");
    SetTargetFPS(60);

    // Pour utiliser la souris
    int selected = 0; // piece selection = 1
    int sel_row = 0, sel_col = 0;

    while (!WindowShouldClose()) {
        Move list[MAX_MOVES];
        int n = generate_legal_moves(&game, list);
        int game_over = (n == 0);

        /* 1. Entrées */
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !game_over) {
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
                    Move m = {sel_row, sel_col, row, col};
                    if (is_legal(&game, m)){
                        apply_move(&game, m);
                    }
                    selected = 0;
                }
            }
        }
        
        /* 2. Dessin */
        BeginDrawing();
        ClearBackground(RAYWHITE);
        draw_board(&game);

        // Voir la pièce sélectionnée
        if (selected) {
            int x = sel_col * CASE;
            int y = (7 - sel_row) * CASE;
            DrawRectangle(x, y, CASE, CASE, Fade(YELLOW, 0.5f));
        }

        // Affiche le vainqueur
        const char *texte = "";

        if (game_over && in_check(&game, game.turn)) {
            if (game.turn == SIDE_BLACK) texte = "Échec et Mat, Victoire des Blancs";
            if (game.turn == SIDE_WHITE) texte = "Échec et Mat, Victoire des Noirs";

        }
        else if (game_over) {
            texte = "PAT partie nulle";
        }
        else if (in_check(&game, game.turn)) {
            if (game.turn == SIDE_BLACK) texte = "Les noirs sont en échec";
            if (game.turn == SIDE_WHITE) texte = "Les blancs sont en échec";
        }
        else {
            if (game.turn == SIDE_BLACK) texte = "Au tours au noirs";
            if (game.turn == SIDE_WHITE) texte = "Au tours au blancs";
        }

        DrawText(texte, 10, 8 * CASE + 10, 20, BLACK);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
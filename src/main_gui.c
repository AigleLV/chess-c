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
        /* 1. Entrées */
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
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

        if (selected) {
            int x = sel_col * CASE;
            int y = (7 - sel_row) * CASE;
            DrawRectangle(x, y, CASE, CASE, Fade(YELLOW, 0.5f));
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
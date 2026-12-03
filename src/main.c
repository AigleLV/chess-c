#include "board.h"

int main(void)
{
    Game game;
    board_init(&game);
    board_print(&game);
    return 0;
}

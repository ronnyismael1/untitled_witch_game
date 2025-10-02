#include "game.h"

int
main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(TARGET_FPS);
    DisableCursor(); // Limit cursor to relative movement inside the window

    Game game = {};
    game_init(&game);

    while (!WindowShouldClose())
    {
        game_update(&game);
        game_render(&game);
    }

    /* Clean-up */
    game_shutdown(&game);
    CloseWindow();
    return 0;
}


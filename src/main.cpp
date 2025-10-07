#include "game.h"
#include "logging.h"

int
main(void)
{
    SetTraceLogCallback(CustomLog);
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    {BeginDrawing(); ClearBackground(BLACK); EndDrawing();} /* black screen while loading assets */
    SetWindowMinSize(800, 450);
    SetExitKey(KEY_NULL); /* we dont want to exit game with esc key */
    SetTargetFPS(60);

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


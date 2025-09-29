#include "raylib.h"
#include "raymath.h"
#include "./include/config.h"

/********************************************
 * GLOBAL DEFINES
 ********************************************/

/********************************************
 * CLASSES AND STRUCTS
 ********************************************/

/********************************************
 * FUNCTION PROTOTYPES
 ********************************************/

/********************************************
 * MAIN ENTRY
 ********************************************/

int
main(void)
{
    /* Initialization */
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(TARGET_FPS);
    DisableCursor(); // Limit cursor to relative movement inside the window

    /* Main game loop */
    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }

    /* Clean-up */
    CloseWindow();
    return 0;}

/********************************************
 * GLOBAL FUNCTIONS
 ********************************************/

/********************************************
 * LOCAL FUNCTIONS
 ********************************************/


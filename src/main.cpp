#include "raylib.h"
// #include "raymath.h"
#include "./include/config.h"

/********************************************
 * CLASSES AND STRUCTS
 ********************************************/

typedef enum _texture_asset
{
    TEXTURE_TILEMAP = 0
} texture_asset;

typedef struct _sTile
{
    int x;
    int y;
} sTile;

/********************************************
 * GLOBAL DEFINES
 ********************************************/

#define MAX_TEXTURES (1)

Texture2D textures[MAX_TEXTURES];
sTile world[WORLD_WIDTH][WORLD_HEIGHT];
Camera2D camera = { 0 };

/********************************************
 * FUNCTION PROTOTYPES
 ********************************************/

static void GameStartup(void);
static void GameUpdate(void);
static void GameRender(void);
static void GameShutdown(void);

/********************************************
 * MAIN ENTRY
 ********************************************/

int
main(void)
{
    /* Initialization */
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(TARGET_FPS);
    // DisableCursor(); // Limit cursor to relative movement inside the window

    GameStartup();

    /* Main game loop */
    while (!WindowShouldClose())
    {
        GameUpdate();
        BeginDrawing();
            ClearBackground(GRAY);
            GameRender();
        EndDrawing();
    }

    /* Clean-up */
    GameShutdown();
    CloseWindow();
    return 0;}

/********************************************
 * GLOBAL FUNCTIONS
 ********************************************/

/********************************************
 * LOCAL FUNCTIONS
 ********************************************/

static void
GameStartup(void)
{
    InitAudioDevice();

    Image img = LoadImage(WORLD_TILEMAP);
    textures[TEXTURE_TILEMAP] = LoadTextureFromImage(img);
    UnloadImage(img);

    for (int i = 0; i < WORLD_WIDTH; i++)
    {
        for (int j = 0; j < WORLD_HEIGHT; j++)
        {
            world[i][j] = (sTile)
            {
                .x = i,
                .y = j,
            };
        }
    }

    camera.target = (Vector2){ 0, 0};
    camera.offset = (Vector2){ (float)SCREEN_WIDTH / 2, (float)SCREEN_HEIGHT / 2 };
    camera.rotation = 0.0f;
    camera.zoom = 3.0f;
}

static void
GameUpdate(void)
{
    float wheel = GetMouseWheelMove();
    if (wheel != 0)
    {
        const float zoom_increment = 0.125f;
        camera.zoom += (wheel * zoom_increment);
    }

    camera.target = (Vector2){0, 0};
}

static void
GameRender(void)
{
    BeginMode2D(camera);

    sTile tile;
    int texture_index_x = 0;
    int texture_index_y = 0;
    for (int i = 0; i < WORLD_WIDTH; i++)
    {
        for (int j = 0; j < WORLD_HEIGHT; j++)
        {
            tile = world[i][j];
            texture_index_x = 4;
            texture_index_y = 4;

            Rectangle source = { (float)(TILE_WIDTH * texture_index_x), (float)(TILE_HEIGHT * texture_index_y), (float)TILE_WIDTH, (float)TILE_HEIGHT };
            Rectangle dest = { (float)(tile.x * TILE_WIDTH), (float)(tile.y * TILE_HEIGHT), (float)TILE_WIDTH, (float)TILE_HEIGHT };
            Vector2 origin = { 0, 0 };
            DrawTexturePro(textures[TEXTURE_TILEMAP], source, dest, origin, 0.0f, WHITE);
        }
    }

    EndMode2D();
}

static void
GameShutdown(void)
{
    for (int i = 0; i < MAX_TEXTURES; i++)
    {
        UnloadTexture(textures[i]);
    }
    CloseAudioDevice();
}


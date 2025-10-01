#include "raylib.h"
// #include "raymath.h"
#include "./include/config.h"

/********************************************
 * CLASSES AND STRUCTS
 ********************************************/

typedef enum _texture_asset
{
    TEXTURE_TILEMAP = 0,
    TEXTURE_PLAYER,
} texture_asset;

typedef struct _sTile
{
    int x;
    int y;
} sTile;

typedef struct _sEntity
{
    int x;
    int y;
} sEntity;

/********************************************
 * GLOBAL DEFINES
 ********************************************/

/**
 * @brief Draw a tile from a specified texture at a given position.
 * @param texture         The texture atlas to draw from.
 * @return void
 */

/********************************************
 * FUNCTION PROTOTYPES
 ********************************************/

static void GameStartup(Texture2D* textures, sTile (*world)[WORLD_HEIGHT], Camera2D* camera, sEntity* player);
static void GameUpdate(Camera2D* camera, sEntity* player);
static void GameRender(Texture2D* textures, sTile (*world)[WORLD_HEIGHT], Camera2D* camera, sEntity* player);
static void GameShutdown(Texture2D* textures);
static void DrawTile(Texture2D texture, int texture_index_x, int texture_index_y, int pos_x, int pos_y);
static void ReadUserInput(sEntity* player);

/********************************************
 * MAIN ENTRY
 ********************************************/

int
main(void)
{
    Texture2D textures[MAX_TEXTURES];
    sTile world[WORLD_WIDTH][WORLD_HEIGHT];
    Camera2D camera = { 0 };
    sEntity player;

    /* Initialization */
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(TARGET_FPS);
    DisableCursor(); // Limit cursor to relative movement inside the window

    GameStartup(textures, world, &camera, &player);

    /* Main game loop */
    while (!WindowShouldClose())
    {
        ReadUserInput(&player);

        GameUpdate(&camera, &player);
        BeginDrawing();
            ClearBackground(GRAY);
            GameRender(textures, world, &camera, &player);
        EndDrawing();
    }

    /* Clean-up */
    GameShutdown(textures);
    CloseWindow();
    return 0;}

/********************************************
 * GLOBAL FUNCTIONS
 ********************************************/

/********************************************
 * LOCAL FUNCTIONS
 ********************************************/

static void
GameStartup(Texture2D* textures, sTile (*world)[WORLD_HEIGHT], Camera2D* camera, sEntity* player)
{
    InitAudioDevice();

    Image img = LoadImage(WORLD_TILEMAP);
    textures[TEXTURE_TILEMAP] = LoadTextureFromImage(img);
    UnloadImage(img);

    img = LoadImage(PLAYER_TILEMAP);
    textures[TEXTURE_PLAYER] = LoadTextureFromImage(img);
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

    *player = (sEntity)
    {
        .x = TILE_WIDTH * 3,
        .y = TILE_HEIGHT * 3,
    };

    camera->target = (Vector2){ (float)player->x, (float)player->y};
    camera->offset = (Vector2){ (float)SCREEN_WIDTH / 2, (float)SCREEN_HEIGHT / 2 };
    camera->rotation = 0.0f;
    camera->zoom = 6.0f;
}

static void
GameUpdate(Camera2D* camera, sEntity* player)
{
    float wheel = GetMouseWheelMove();
    if (wheel != 0)
    {
        const float zoom_increment = 0.125f;
        camera->zoom += (wheel * zoom_increment);
        if (camera->zoom > 20.0f) camera->zoom = 20.0f;
        if (camera->zoom < 2.0f) camera->zoom = 2.0f;
    }

    camera->target = (Vector2){(float)player->x, (float)player->y};
}

static void
GameRender(Texture2D* textures, sTile (*world)[WORLD_HEIGHT], Camera2D* camera, sEntity* player)
{
    sTile tile;

    BeginMode2D(*camera);

    /* Draw world */
    for (int i = 0; i < WORLD_WIDTH; i++)
    {
        for (int j = 0; j < WORLD_HEIGHT; j++)
        {
            tile = world[i][j];
            DrawTile(textures[TEXTURE_TILEMAP], 5, 0, (tile.x * TILE_WIDTH), (tile.y * TILE_WIDTH));
        }
    }

    /* Draw player */
    DrawTile(textures[TEXTURE_PLAYER], 0, 0, camera->target.x, camera->target.y);

    EndMode2D();

#ifdef DEBUG_MODE
    DrawRectangle(5, 5, 350, 120, Fade(SKYBLUE, 0.5f));
    DrawRectangleLines(5, 5, 350, 120, BLUE);
    DrawText(TextFormat("Camera Target: (%06.2f, %06.2f)", camera->target.x, camera->target.y), 15, 10, 20, RED);
    DrawText(TextFormat("Camera Zoom: %06.2f", camera->zoom), 15, 30, 20, RED);
#endif /* DEBUG_MODE */
}

static void
GameShutdown(Texture2D* textures)
{
    for (int i = 0; i < MAX_TEXTURES; i++)
    {
        UnloadTexture(textures[i]);
    }
    CloseAudioDevice();
}

static void
DrawTile(Texture2D texture,
         int texture_index_x,
         int texture_index_y,
         int pos_x, int pos_y)
{
    Rectangle source =
    {
        (float)(texture_index_x * (TILE_WIDTH + PADDING)),
        (float)(texture_index_y * (TILE_HEIGHT + PADDING)),
        (float)TILE_WIDTH,
        (float)TILE_HEIGHT
    };
    Rectangle dest =
    {
        (float)(pos_x),
        (float)(pos_y),
        (float)TILE_WIDTH,
        (float)TILE_HEIGHT
    };
    Vector2 origin =
    {
        0,
        0
    };
    DrawTexturePro(texture, source, dest, origin, 0.0f, WHITE);
}

static void
ReadUserInput(sEntity* player)
{
    const float speed = 4.0f;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) player->y -= speed;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) player->y += speed;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) player->x -= speed;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) player->x += speed;
}


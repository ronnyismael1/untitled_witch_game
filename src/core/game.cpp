#include "game.h"
#include "assets.h"
#include "world.h"
#include "player.h"
#include "camera.h"
#include "render.h"

void
game_init(Game* g)
{
    InitAudioDevice();
    assets_init(&g->assets);
    world_init(&g->world);
    player_init(&g->players);
    camera_init(&g->camera, &g->players);
}

void
game_update(Game* g)
{
    player_update(&g->players);
    camera_update(&g->camera, &g->players);
}

void
game_render(Game* g)
{
    BeginDrawing();
    ClearBackground(GRAY);

    render_begin_2d(g->camera.cam);
    world_render(&g->world, &g->assets);
    player_render(&g->players, &g->assets);
    render_end_2d();

#ifdef DEBUG_MODE
    DrawRectangle(5, 5, 350, 120, Fade(SKYBLUE, 0.5f));
    DrawRectangleLines(5, 5, 350, 120, BLUE);
    DrawText(TextFormat("Camera Target: (%.2f, %.2f)", g->camera.cam.target.x, g->camera.cam.target.y), 15, 10, 20, RED);
    DrawText(TextFormat("Camera Zoom: %.2f", g->camera.cam.zoom), 15, 30, 20, RED);
#endif

    EndDrawing();
}

void
game_shutdown(Game* g)
{
    assets_shutdown(&g->assets);
    CloseAudioDevice();
}


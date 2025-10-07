#include <raylib.h>
#include "game.h"
#include "assets.h"
#include "types.h"
#include "world.h"
#include "player.h"
#include "camera.h"
#include "render.h"
#include "ui.h"
#include "common.h"

void
game_init(Game* g)
{
    InitAudioDevice();
    EnableCursor();
    assets_init(&g->assets);
    world_init(&g->world);
    player_init(&g->players);
    camera_init(&g->camera, &g->players);

    g->ui.currentScreen  = BOARDING;
    g->ui.currentOverlay = NONE;
    g->ui.game_is_paused = true;
}

void
game_update(Game* g)
{
    ui_update(&g->ui, &g->assets, &g->camera);
    when_true(g->ui.game_is_paused, exit);

    player_update(&g->players);
    camera_update(&g->camera, &g->players);
exit:
    return;
}

void
game_render(Game* g)
{
    BeginDrawing();
    ClearBackground(BLUE);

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

    ui_render(&g->ui, &g->assets);
    EndDrawing();
}

void
game_shutdown(Game* g)
{
    assets_shutdown(&g->assets);
    CloseAudioDevice();
}


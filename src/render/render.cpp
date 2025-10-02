#include "render.h"
#include "config.h"

void render_begin_2d(Camera2D cam) { BeginMode2D(cam); }
void render_end_2d(void) { EndMode2D(); }

void
render_draw_tile(Texture2D atlas, int tx, int ty, int px, int py)
{
    Rectangle src =
    {
        (float)(tx * (TILE_WIDTH + PADDING)),
        (float)(ty * (TILE_HEIGHT + PADDING)),
        (float)TILE_WIDTH, (float)TILE_HEIGHT
    };
    Rectangle dst = { (float)px, (float)py, (float)TILE_WIDTH, (float)TILE_HEIGHT };
    Vector2 origin = { 0, 0 };
    DrawTexturePro(atlas, src, dst, origin, 0.0f, WHITE);
}


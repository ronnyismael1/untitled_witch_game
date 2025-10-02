#include "world.h"
#include "render.h"
#include "assets.h"

void
world_init(World* w)
{
    for (int i = 0; i < WORLD_WIDTH; i++)
    {
        for (int j = 0; j < WORLD_HEIGHT; j++)
        {
            w->grid[i][j].x = i;
            w->grid[i][j].y = j;
        }
    }
}

void
world_render(const World* w, const Assets* a)
{
    Texture2D atlas = assets_get(a, TEXTURE_WORLD);
    for (int i = 0; i < WORLD_WIDTH; i++)
    {
        for (int j = 0; j < WORLD_HEIGHT; j++)
        {
            const Tile t = w->grid[i][j];
            render_draw_tile(atlas, 5, 0, t.x * TILE_WIDTH, t.y * TILE_HEIGHT);
        }
    }
}


#include "player.h"
#include "render.h"
#include "assets.h"

void
player_init(PlayerSys* p)
{
    p->player.x = TILE_WIDTH * 3;
    p->player.y = TILE_HEIGHT * 3;
}

void
player_update(PlayerSys* p)
{
    const float speed = 4.0f;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    p->player.y -= speed;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  p->player.y += speed;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  p->player.x -= speed;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) p->player.x += speed;
}

void
player_render(const PlayerSys* p, const Assets* a)
{
    Texture2D tex = assets_get(a, TEXTURE_PLAYER);
    render_draw_tile(tex, 0, 0, p->player.x, p->player.y);
}

#include "camera.h"

static inline Vector2
player_center(const PlayerSys* p)
{
    return (Vector2)
    {
        (float)p->player.x + TILE_WIDTH  * 0.5f,
        (float)p->player.y + TILE_HEIGHT * 0.5f
    };
}

void
camera_sync_viewport(CameraSys* c)
{
    c->cam.offset = (Vector2){ GetRenderWidth() * 0.5f, GetRenderHeight() * 0.5f };
}

void
camera_init(CameraSys* c, const PlayerSys* p)
{
#if 0
    c->cam.target = (Vector2){ (float)p->player.x, (float)p->player.y };
    c->cam.offset = (Vector2){ GetRenderWidth()*0.5f, GetRenderHeight()*0.5f };
    c->cam.rotation = 0.0f;
    c->cam.zoom = 6.0f;
#endif
    c->cam.offset = (Vector2){ GetRenderWidth() * 0.5f, GetRenderHeight() * 0.5f };
    c->cam.rotation = 0.0f;
    c->cam.zoom = 6.0f;
    c->cam.target = player_center(p);
}

void
camera_update(CameraSys* c, const PlayerSys* p)
{

    if (IsWindowResized())
    {
        c->cam.offset = (Vector2){ GetRenderWidth() * 0.5f, GetRenderHeight() * 0.5f };
    }

    float wheel = GetMouseWheelMove();
    if (0 != wheel)
    {
        const float dz = 0.125f;
        c->cam.zoom += wheel * dz;
        if (c->cam.zoom > 20.0f) c->cam.zoom = 20.0f;
        if (c->cam.zoom <  2.0f) c->cam.zoom =  2.0f;
    }
    // c->cam.target = (Vector2){ (float)p->player.x, (float)p->player.y };
    c->cam.target = player_center(p);

    /* NOT WORKING */
    // /* clamp so player don’t see gray outside the world near edges */
    // const float world_w = WORLD_WIDTH  * (float)TILE_WIDTH;
    // const float world_h = WORLD_HEIGHT * (float)TILE_HEIGHT;
    // const float half_view_w = GetRenderWidth()  * 0.5f / c->cam.zoom;
    // const float half_view_h = GetRenderHeight() * 0.5f / c->cam.zoom;
    //
    // if ((0 < world_w) && (0 < world_h))
    // {
    //     if (c->cam.target.x < half_view_w)            c->cam.target.x = half_view_w;
    //     if (c->cam.target.y < half_view_h)            c->cam.target.y = half_view_h;
    //     if (c->cam.target.x > world_w - half_view_w)  c->cam.target.x = world_w - half_view_w;
    //     if (c->cam.target.y > world_h - half_view_h)  c->cam.target.y = world_h - half_view_h;
    // }
}

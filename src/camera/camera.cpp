#include "camera.h"

void
camera_init(CameraSys* c, const PlayerSys* p)
{
    c->cam.target = (Vector2){ (float)p->player.x, (float)p->player.y };
    c->cam.offset = (Vector2){ (float)SCREEN_WIDTH/2, (float)SCREEN_HEIGHT/2 };
    c->cam.rotation = 0.0f;
    c->cam.zoom = 6.0f;
}

void
camera_update(CameraSys* c, const PlayerSys* p)
{
    float wheel = GetMouseWheelMove();
    if (0 != wheel)
    {
        const float dz = 0.125f;
        c->cam.zoom += wheel * dz;
        if (c->cam.zoom > 20.0f) c->cam.zoom = 20.0f;
        if (c->cam.zoom <  2.0f) c->cam.zoom =  2.0f;
    }
    c->cam.target = (Vector2){ (float)p->player.x, (float)p->player.y };
}

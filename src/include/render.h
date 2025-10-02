#ifndef RENDER_H
#define RENDER_H

#include "raylib.h"

void render_begin_2d(Camera2D cam);
void render_end_2d(void);
void render_draw_tile(Texture2D atlas, int tx, int ty, int px, int py);

#endif /* RENDER_H */


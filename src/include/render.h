#ifndef _RENDER_H
#define _RENDER_H

#include "raylib.h"

#ifdef __cplusplus
extern "C" {
#endif


void render_begin_2d(Camera2D cam);
void render_end_2d(void);
void render_draw_tile(Texture2D atlas, int tx, int ty, int px, int py);


#ifdef __cplusplus
}
#endif

#endif /* _RENDER_H */


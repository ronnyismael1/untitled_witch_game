#ifndef _GAME_H
#define _GAME_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif


void game_init(Game* g);
void game_update(Game* g);
void game_render(Game* g);
void game_shutdown(Game* g);


#ifdef __cplusplus
}
#endif

#endif /* _GAME_H */


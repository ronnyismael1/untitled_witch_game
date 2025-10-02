#ifndef GAME_H
#define GAME_H

#include "types.h"

void game_init(Game* g);
void game_update(Game* g);
void game_render(Game* g);
void game_shutdown(Game* g);

#endif /* GAME_H */


#ifndef PLAYER_H
#define PLAYER_H

#include "types.h"

void player_init(PlayerSys* p);
void player_update(PlayerSys* p);
void player_render(const PlayerSys* p, const Assets* a);

#endif /* PLAYER_H */


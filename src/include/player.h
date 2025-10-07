#ifndef _PLAYER_H
#define _PLAYER_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif


void player_init(PlayerSys* p);
void player_update(PlayerSys* p);
void player_render(const PlayerSys* p, const Assets* a);


#ifdef __cplusplus
}
#endif

#endif /* _PLAYER_H */


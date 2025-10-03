#ifndef _WORLD_H
#define _WORLD_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif


void world_init(World* w);
void world_render(const World* w, const Assets* a);


#ifdef __cplusplus
}
#endif

#endif /* _WORLD_H */


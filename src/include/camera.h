#ifndef _CAMERA_H
#define _CAMERA_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif


void camera_sync_viewport(CameraSys* c);
void camera_init(CameraSys* c, const PlayerSys* p);
void camera_update(CameraSys* c, const PlayerSys* p);


#ifdef __cplusplus
}
#endif

#endif /* _CAMERA_H */


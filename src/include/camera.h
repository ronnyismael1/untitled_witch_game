#ifndef _CAMERA_H
#define _CAMERA_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif


void camera_init(CameraSys* c, PlayerSys* p);
void camera_update(CameraSys* c, PlayerSys* p);


#ifdef __cplusplus
}
#endif

#endif /* _CAMERA_H */


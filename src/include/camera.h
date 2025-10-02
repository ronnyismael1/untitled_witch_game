#ifndef CAMERA_H
#define CAMERA_H

#include "types.h"

void camera_init(CameraSys* c, const PlayerSys* p);
void camera_update(CameraSys* c, const PlayerSys* p);

#endif /* CAMERA_H */


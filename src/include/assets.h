#ifndef ASSETS_H
#define ASSETS_H

#include "types.h"

void assets_init(Assets* a);
void assets_shutdown(Assets* a);
Texture2D assets_get(const Assets* a, TextureID id);

#endif /* ASSETS_H */


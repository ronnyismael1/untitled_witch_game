#ifndef _ASSETS_H
#define _ASSETS_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif


void assets_init(Assets* a);
void assets_shutdown(Assets* a);
Texture2D assets_get(const Assets* a, AssetType asset_type, int id);

static inline Sound assets_click(const Assets* a) { return a->sfx_click; }

#ifdef __cplusplus
}
#endif

#endif /* _ASSETS_H */


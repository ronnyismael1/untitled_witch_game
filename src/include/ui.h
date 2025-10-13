#ifndef _UI_H
#define _UI_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _Button
{
    Rectangle bounds;
    const char* label;
    bool is_hovered;
    bool is_pressed;
} Button;

void ui_update(UI* ui, Assets* asset);
void ui_render(const UI* ui, const Assets* asset, const Entity* player);


#ifdef __cplusplus
}
#endif

#endif /* _UI_H */



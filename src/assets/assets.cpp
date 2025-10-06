#include "assets.h"

void
assets_init(Assets* a)
{
    Image img = LoadImage(WORLD_TILEMAP);
    a->textures[TEXTURE_WORLD] = LoadTextureFromImage(img);
    UnloadImage(img);

    img = LoadImage(PLAYER_TILEMAP);
    a->textures[TEXTURE_PLAYER] = LoadTextureFromImage(img);
    UnloadImage(img);

    a->textures[TEXTURE_UI_BG] = LoadTexture(BG_POTION_SHOP);
    SetTextureFilter(a->textures[TEXTURE_UI_BG], TEXTURE_FILTER_BILINEAR);
}

void
assets_shutdown(Assets* a)
{
    for (int i = 0; i < TEX__COUNT; ++i)
    {
        if (a->textures[i].id)
        {
            UnloadTexture(a->textures[i]);
        }
    }
}

Texture2D
assets_get(const Assets* a, TextureID id)
{
    return a->textures[id];
}


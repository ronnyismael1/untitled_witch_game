#include "assets.h"
#include "types.h"

#define WORLD_TILEMAP ("assets/world/roguelikeSheet_transparent.png")
#define PLAYER_TILEMAP ("assets/player/roguelikeChar_transparent.png")
#define SFX_UI_CLICK  ("assets/sounds/tap.wav")
#define WITCH_HAT ("assets/images/witch_hat.png")
#define GOODBYE_CAT ("assets/images/goodbye_cat.png")

static const char* UI_BG_FILES[] =
{
    "assets/images/background/bg_potion_shop.png",
    "assets/images/background/bg_cat_in_town.png",
    "assets/images/background/bg_broom_flight.png",
    "assets/images/background/bg_forest_harvesting.png",
    "assets/images/background/bg_potion_market.png",
    "assets/images/background/bg_brewing_gone_wrong.png",
    "assets/images/background/bg_brewing_pot.png",
    "assets/images/background/bg_owl_brew.png",
};

// static const char* UI_TILEMAP_FILES[] =
// {
//     "assets/world/roguelikeSheet_transparent.png",
//     "assets/player/roguelikeChar_transparent.png",
// };

#define UI_BG_FILE_COUNT    ((int)(sizeof(UI_BG_FILES)/sizeof(UI_BG_FILES[0])))
// #define UI_BG_TILEMAP_COUNT ((int)(sizeof(UI_TILEMAP_FILES)/sizeof(UI_TILEMAP_FILES[0])))

void
assets_init(Assets* a)
{

    Image img = LoadImage(WORLD_TILEMAP);
    a->textures[TEXTURE_WORLD] = LoadTextureFromImage(img);
    UnloadImage(img);

    img = LoadImage(PLAYER_TILEMAP);
    a->textures[TEXTURE_PLAYER] = LoadTextureFromImage(img);
    UnloadImage(img);

    a->ui_bgs_count = 0;

    for (int i = 0; ((i < UI_BG_FILE_COUNT) && (a->ui_bgs_count < UI_BG_MAX)); ++i)
    {
        Texture2D t = LoadTexture(UI_BG_FILES[i]);
        if (0 != t.id)
        {
            SetTextureFilter(t, TEXTURE_FILTER_BILINEAR);
            a->ui_bgs[a->ui_bgs_count++] = t;
        }
        else
        {
            TraceLog(LOG_WARNING, "[UI BG]: Failed to load '%s'", UI_BG_FILES[i]);
        }
    }

    a->textures[TEXTURE_WITCH_HAT] = LoadTexture(WITCH_HAT);
    if (!a->textures[TEXTURE_WITCH_HAT].id)
    {
        TraceLog(LOG_WARNING, "UI: Failed to load WITCH_HAT '%s'", WITCH_HAT);
    }
    else
    {
        SetTextureFilter(a->textures[TEXTURE_WITCH_HAT], TEXTURE_FILTER_BILINEAR);
    }

    a->textures[TEXTURE_GOODBYE_CAT] = LoadTexture(GOODBYE_CAT);
    if (!a->textures[TEXTURE_GOODBYE_CAT].id)
    {
        TraceLog(LOG_WARNING, "UI: Failed to load GOODBYE_CAT '%s'", GOODBYE_CAT);
    }
    else
    {
        SetTextureFilter(a->textures[TEXTURE_GOODBYE_CAT], TEXTURE_FILTER_BILINEAR);
    }

    a->sfx_click = LoadSound(SFX_UI_CLICK);
    if (!a->sfx_click.frameCount) TraceLog(LOG_WARNING, "SFX: failed to load %s", SFX_UI_CLICK);
    SetSoundVolume(a->sfx_click, 0.8f);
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
    for (int i = 0; i < a->ui_bgs_count; ++i)
    {
        if (a->ui_bgs[i].id) UnloadTexture(a->ui_bgs[i]);
    }
    if (a->textures[TEXTURE_WITCH_HAT].id)
    {
        UnloadTexture(a->textures[TEXTURE_WITCH_HAT]);
        a->textures[TEXTURE_WITCH_HAT].id = 0;
    }
    if (a->textures[TEXTURE_GOODBYE_CAT].id)
    {
        UnloadTexture(a->textures[TEXTURE_GOODBYE_CAT]);
        a->textures[TEXTURE_GOODBYE_CAT].id = 0;
    }
    if (a->sfx_click.frameCount) UnloadSound(a->sfx_click);
}

Texture2D
assets_get(const Assets* a, TextureID id)
{
    return a->textures[id];
}


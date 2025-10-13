#include "assets.h"
#include "types.h"

#define WORLD_TILEMAP   ("assets/world/roguelikeSheet_transparent.png")
#define PLAYER_TILEMAP  ("assets/player/roguelikeChar_transparent.png")
#define SFX_UI_CLICK    ("assets/sounds/tap.wav")
#define WITCH_HAT       ("assets/images/witch_hat.png")
#define GOODBYE_CAT     ("assets/images/goodbye_cat.png")

#define UI_BG_FILE_COUNT  ((int)(sizeof(UI_BG_FILES)/sizeof(UI_BG_FILES[0])))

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

static const char* UI_HUD_FILES[HUD__COUNT] =
{
    "assets/hud/EXPBar.png",
    "assets/hud/HPBarVar1.png",
    "assets/hud/HPBarVar2.png",
    "assets/hud/HUD-Back.png",
    "assets/hud/HUD-Front.png",
    "assets/hud/LeftAngel.png",
    "assets/hud/ManaBarVar1.png",
    "assets/hud/ManaBarVar2.png",
    "assets/hud/ManaBarVar3.png",
    "assets/hud/RageBar.png",
    "assets/hud/RightAngel.png",
    "assets/hud/RightDemon.png",
    "assets/hud/SkillSlots.png",
    "assets/hud/SkillSlotsWithButtons.png",
};

void
assets_init(Assets* a)
{
/* Init background images */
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

/* Init HUD images */
    for (int i = 0; i < HUD__COUNT; ++i)
    {
        a->ui_hud[i] = LoadTexture(UI_HUD_FILES[i]);
        if (!a->ui_hud[i].id)
        {
            TraceLog(LOG_WARNING, "[HUD]: Failed to load '%s'", UI_HUD_FILES[i]);
        }
        else
        {
            SetTextureFilter(a->ui_hud[i], TEXTURE_FILTER_POINT);
            SetTextureWrap(a->ui_hud[i], TEXTURE_WRAP_CLAMP);
        }
    }

/* Init witch hat */
    a->textures[TEXTURE_WITCH_HAT] = LoadTexture(WITCH_HAT);
    if (!a->textures[TEXTURE_WITCH_HAT].id)
    {
        TraceLog(LOG_WARNING, "UI: Failed to load WITCH_HAT '%s'", WITCH_HAT);
    }
    else
    {
        SetTextureFilter(a->textures[TEXTURE_WITCH_HAT], TEXTURE_FILTER_BILINEAR);
    }
/* Init goodbye cat */
    a->textures[TEXTURE_GOODBYE_CAT] = LoadTexture(GOODBYE_CAT);
    if (!a->textures[TEXTURE_GOODBYE_CAT].id)
    {
        TraceLog(LOG_WARNING, "UI: Failed to load GOODBYE_CAT '%s'", GOODBYE_CAT);
    }
    else
    {
        SetTextureFilter(a->textures[TEXTURE_GOODBYE_CAT], TEXTURE_FILTER_BILINEAR);
    }

/* Init UI click sound */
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
    for (int i = 0; i < HUD__COUNT; ++i)
    {
        if (a->ui_hud[i].id) UnloadTexture(a->ui_hud[i]);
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
assets_get(const Assets* a, AssetType asset_type, int id)
{
    switch (asset_type)
    {
        case ASSET_TEXURE:  return a->textures[id];
        case ASSET_SOUND:   return (Texture2D){};
        case ASSET_HUD:     return a->ui_hud[id];
        default:            return (Texture2D){};
    }
}


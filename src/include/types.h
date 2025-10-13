#ifndef _TYPES_H
#define _TYPES_H

#include "raylib.h"
#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif


typedef enum _TextureID
{
    TEXTURE_WITCH_HAT = 0,
    TEXTURE_GOODBYE_CAT,
    TEX__COUNT
} TextureID;

typedef enum _HudTextureID
{
    HUD_EXP_BAR = 0,
    HUD_HP_BAR_VAR1,
    HUD_HP_BAR_VAR2,
    HUD_BACK,
    HUD_FRONT,
    HUD_LEFT_ANGEL,
    HUD_MANA_BAR_VAR1,
    HUD_MANA_BAR_VAR2,
    HUD_MANA_BAR_VAR3,
    HUD_RAGE_BAR,
    HUD_RIGHT_ANGEL,
    HUD_RIGHT_DEMON,
    HUD_SKILL_SLOTS,
    HUD_SKILL_SLOTS_WITH_BUTTONS,
    HUD__COUNT
} HudTextureID;

typedef struct _Tile
{
    int x;
    int y;
} Tile;

typedef struct _Position
{
    Vector3 coords;
    Vector3 dir;
    Vector3 velocity;
    bool isGrounded;
} Position;

typedef struct _Entity
{
    Position position;
    float health;
    float mana;
} Entity;

typedef enum _AssetType
{
    ASSET_TEXURE = 0,
    ASSET_SOUND,
    ASSET_HUD,
} AssetType;

typedef struct _Assets
{
    Texture2D textures[TEX__COUNT];
    Texture2D ui_bgs[UI_BG_MAX];
    Texture2D ui_hud[HUD__COUNT];
    Sound sfx_click;
    int ui_bgs_count;
} Assets;

typedef struct _World
{
    Tile grid[WORLD_HEIGHT][WORLD_HEIGHT];
} World;

typedef struct _Item
{
    int id;
    const char* name;
    Texture2D icon;
} Item;

typedef struct _Inventory
{
    Item items[10];
    int item_count;
} Inventory;

typedef struct _PlayerSys
{
    Entity player;
    Inventory inventory;
    float headLerp;
    float headTimer;
    float walkLerp;
    Vector2 lookRotation;
    Vector2 lean;
    Vector2 sensitivity;
} PlayerSys;

typedef struct _CameraSys
{
    Camera3D cam;
    float headTimer;
} CameraSys;

typedef enum _Screen
{
    BOARDING = 0,
    TITLE,
    GAMEPLAY,
    ENDING,
} Screen;

typedef enum _Overlay
{
    NONE = 0,
    OPTIONS,
    INVENTORY,
} Overlay;

typedef struct _UI
{
    Screen currentScreen;
    Overlay currentOverlay;
    bool game_is_paused;
} UI;

typedef struct _Game
{
    Assets assets;
    World world;
    PlayerSys players;
    CameraSys camera;
    UI ui;
} Game;



#ifdef __cplusplus
}
#endif

#endif /* _TYPES_H */


#ifndef _TYPES_H
#define _TYPES_H

#include "raylib.h"
#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif


typedef enum _TextureID
{
    TEXTURE_WORLD = 0,
    TEXTURE_PLAYER,
    TEXTURE_WITCH_HAT,    /* todo: move to png struct and put that in assets? */
    TEXTURE_GOODBYE_CAT,  /* ^^ */
    TEX__COUNT
} TextureID;

typedef struct _Tile
{
    int x;
    int y;
} Tile;

typedef struct _Entity
{
    int x;
    int y;
} Entity;

typedef struct _Assets
{
    Texture2D textures[TEX__COUNT];
    Texture2D ui_bgs[UI_BG_MAX];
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
} Inventory;

typedef struct _PlayerSys
{
    Entity player;
    Inventory inventory;
} PlayerSys;

typedef struct _CameraSys
{
    Camera2D cam;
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


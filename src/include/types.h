#ifndef types_h
#define types_h

#include "raylib.h"
#include "config.h"

typedef enum _TextureID
{
  TEXTURE_WORLD = 0,
  TEXTURE_PLAYER,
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
} Assets;

typedef struct _World
{
  Tile grid[WORLD_HEIGHT][WORLD_HEIGHT];
} World;

typedef struct _PlayerSys
{
  Entity player;
} PlayerSys;

typedef struct _CameraSys
{
  Camera2D cam;
} CameraSys;

typedef struct _Game
{
  Assets assets;
  World world;
  PlayerSys players;
  CameraSys camera;
} Game;

#endif /* types_h */


#ifndef _CONFIG_H
#define _CONFIG_H

/*******************
 * ENABLED FEATURES
 *******************/

#define DEBUG_MODE
#define RES_HD_FHD

/*******************
 * FILE PATHS
 *******************/

#define WORLD_TILEMAP ("assets/world/roguelikeSheet_transparent.png")
#define PLAYER_TILEMAP ("assets/player/roguelikeChar_transparent.png")

/*******************
 * GAME WINDOW SCENE
 *******************/

#ifdef RES_DEFAULT
    constexpr int SCREEN_WIDTH  = 800;
    constexpr int SCREEN_HEIGHT = 450;
#endif /* RES_DEFAULT */
#ifdef RES_HD_FHD
    constexpr int SCREEN_WIDTH  = 1920;
    constexpr int SCREEN_HEIGHT = 1080;
#endif /* RES_HD_FHD */

constexpr int TARGET_FPS = 60;
constexpr auto WINDOW_TITLE = "Ronny's Game";

/*******************
 * WORLD
 *******************/

#define MAX_TEXTURES    (2)

#define PADDING         (1)
#define TILE_WIDTH      (16)
#define TILE_HEIGHT     (16)
#define WORLD_WIDTH     (50) // 20 * TILE_HEIGHT = 160px
#define WORLD_HEIGHT    (50) // 20 * TILE_HEIGHT = 160px

/*******************
 * PLAYER
 *******************/

#endif /* _CONFIG_H */

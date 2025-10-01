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

constexpr const char* WORLD_TILEMAP = ("assets/world/roguelikeSheet_transparent.png");
constexpr const char* PLAYER_TILEMAP = ("assets/player/roguelikeChar_transparent.png");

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

constexpr int PADDING       = (1);
constexpr int TILE_WIDTH    = (16);
constexpr int TILE_HEIGHT   = (16);
constexpr int WORLD_WIDTH   = (50); // 20 * TILE_HEIGHT = 160px
constexpr int WORLD_HEIGHT  = (50); // 20 * TILE_HEIGHT = 160px
constexpr int MAX_TEXTURES  = (2);

/*******************
 * PLAYER
 *******************/

#endif /* _CONFIG_H */

#ifndef _CONFIG_H
#define _CONFIG_H

/*******************
 * ENABLED FEATURES
 *******************/

#define DEBUG_MODE
#define RES_HD_FHD

/*******************
 * ENABLED FEATURES
 *******************/

#define WORLD_TILEMAP ("assets/world/roguelikeSheet_transparent.png")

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

#define TILE_WIDTH      (8)
#define TILE_HEIGHT     (8)
#define WORLD_WIDTH     (20) // 20 * TILE_HEIGHT = 160px
#define WORLD_HEIGHT    (20) // 20 * TILE_HEIGHT = 160px

/*******************
 * PLAYER
 *******************/

#endif /* _CONFIG_H */

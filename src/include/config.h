#ifndef _CONFIG_H
#define _CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif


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
#define BG_POTION_SHOP ("assets/images/bg_potion_shop.png")

/*******************
 * GAME WINDOW SCENE
 *******************/

#ifdef RES_DEFAULT
    #define SCREEN_WIDTH    (800)
    #define SCREEN_HEIGHT   (450)
#endif /* RES_DEFAULT */
#ifdef RES_HD_FHD
    #define SCREEN_WIDTH    (1920)
    #define SCREEN_HEIGHT   (1080)
#endif /* RES_HD_FHD */

#define TARGET_FPS      (60)
#define WINDOW_TITLE    ("Ronny's Game")

/*******************
 * WORLD
 *******************/

#define PADDING         (1)
#define TILE_WIDTH      (16)
#define TILE_HEIGHT     (16)
#define WORLD_WIDTH     (50) // 20 * TILE_HEIGHT = 160px
#define WORLD_HEIGHT    (50) // 20 * TILE_HEIGHT = 160px

/*******************
 * PLAYER
 *******************/


#ifdef __cplusplus
}
#endif

#endif /* _CONFIG_H */


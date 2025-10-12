#ifndef _CONFIG_H
#define _CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif


#define GAME_NAME   ("MOONVEIL HOLLOW")


/*******************
 * ENABLED FEATURES
 *******************/

#define DEBUG_MODE
#define RES_HD_FHD

/*******************
 * FILE PATHS
 *******************/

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
#define UI_BG_MAX 16

/*******************
 * PLAYER
 *******************/

// Movement constants
#define STAND_HEIGHT   (1.0f)
#define MAX_SPEED      (20.0f)
#define GRAVITY        (32.0f)
#define CROUCH_SPEED   (5.0f)
#define JUMP_FORCE     (12.0f)
#define MAX_ACCEL      (150.0f)
// Grounded drag
#define FRICTION       (0.86f)
// Increasing air drag, increases strafing speed
#define AIR_DRAG       (0.98f)
// Responsiveness for turning movement direction to looked direction
#define CONTROL        (15.0f)
#define CROUCH_HEIGHT  (0.0f)
#define BOTTOM_HEIGHT  (0.5f)


#ifdef __cplusplus
}
#endif

#endif /* _CONFIG_H */


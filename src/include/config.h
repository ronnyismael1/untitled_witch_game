#ifndef _CONFIG_H
#define _CONFIG_H

/*******************
 * ENABLED FEATURES
 *******************/

#define DEBUG_MODE
#define RES_HD_FHD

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

#endif /* _CONFIG_H */

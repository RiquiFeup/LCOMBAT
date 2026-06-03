#ifndef CONFIG_H
#define CONFIG_H

#include "drivers/video/vbe.h"

// Available modes (defined in vbe.h):
//   MODE_105 → 1024×768,  indexed,  8 bpp
//   MODE_110 → 640×480,   direct,  15 bpp
//   MODE_115 → 800×600,   direct,  24 bpp (use XPM_8_8_8)
//   MODE_11A → 1280×1024, direct,  16 bpp (use XPM_5_6_5)
//   MODE_14C → 1152×864,  direct,  32 bpp (use XPM_8_8_8_8)
#define GAME_VIDEO_MODE   MODE_115
#define GAME_XPM_TYPE     XPM_8_8_8_8

#define SCREEN_W  800
#define SCREEN_H  600

#define GAME_FPS          60
#define TIMER_FREQ_HZ     60
#define TURN_DURATION_TICKS (30 * GAME_FPS)
#define EVENT_QUEUE_CAPACITY 67

#define PROJECTILE_GRAVITY 1      // vertical speed increase per tick (increase because of the coordinate system)

#define WORM_MOVE_SPEED 10
#define WORM_JUMP_SPEED 10
#define WORM_GRAVITY 1
#define WORM_ANIMATION_TICKS_PER_FRAME 5
#define WORM_INITIAL_HEALTH 100
/* PLACEHOLDER: tune these collision bounds after selecting worm sprite alignment. */
#define WORM_HITBOX_WIDTH   32
#define WORM_HITBOX_HEIGHT  32

#define TERRAIN_WIDTH   800   /* must match horizontal resolution of GAME_VIDEO_MODE */
#define TERRAIN_HEIGHT  600   /* must match vertical resolution of GAME_VIDEO_MODE */

/* Worm animation speeds (ticks per frame at 60 Hz) */
#define WORM_IDLE_TICKS_PER_FRAME   8   /* 60/8 = ~7.5 fps */
#define WORM_WALK_TICKS_PER_FRAME   6   /* 60/6 = 10 fps */
#define WORM_JUMP_TICKS_PER_FRAME   6
#define WORM_DIE_TICKS_PER_FRAME    8
#define WORM_IDLE_ANIM_COUNT        4   /* number of random idle variations */

// 0xAARRGGBB (alpha only relevant for XPM sprite transparency checks)
#define COLOR_BLACK       0xFF000000
#define COLOR_WHITE       0xFFFFFFFF
#define COLOR_RED         0xFFFF0000
#define COLOR_GREEN       0xFF00FF00
#define COLOR_BLUE        0xFF0000FF
#define COLOR_DARK_BLUE   0xFF00008B
#define COLOR_LIME        0xFF7CFC00
#define COLOR_GREY        0xFF333333

#endif /* CONFIG_H */

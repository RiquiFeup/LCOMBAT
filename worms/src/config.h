#ifndef CONFIG_H
#define CONFIG_H

#include "vbe.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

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

#define PROJECTILE_GRAVITY 0.15
#define PROJECTILE_SPEED   8

/* Weapons */
#define BAZOOKA_DAMAGE           50
#define BAZOOKA_EXPLOSION_RADIUS 40
#define BAZOOKA_SPEED            15.0       
#define BAZOOKA_PULL_TICKS       2
#define BAZOOKA_RETRACT_TICKS    2
#define MISSILE_ANGLE_COUNT      32      
#define MISSILE_SPRITE_SIZE      60

#define WORM_MOVE_SPEED 0.2
#define WORM_JUMP_SPEED 7.0
#define WORM_GRAVITY 0.6
#define WORM_MAX_STEP_HEIGHT 4
#define WORM_ANIMATION_TICKS_PER_FRAME 3
#define WORM_INITIAL_HEALTH 100

#define MAX_TEAMS 2
#define WORMS_PER_TEAM 2
#define MAX_WORMS (MAX_TEAMS * WORMS_PER_TEAM)

#define TEAM0_WORM0_START_X 120
#define TEAM0_WORM1_START_X 220
#define TEAM1_WORM0_START_X 580
#define TEAM1_WORM1_START_X 680
#define WORM_START_Y 400

#define WORM_HITBOX_WIDTH   32
#define WORM_HITBOX_HEIGHT  32

#define TERRAIN_WIDTH   800   /* must match horizontal resolution of GAME_VIDEO_MODE */
#define TERRAIN_HEIGHT  600   /* must match vertical resolution of GAME_VIDEO_MODE */
#define TERRAIN_BASE_HEIGHT      360
#define TERRAIN_VARIATION        120
#define TERRAIN_MIN_HEIGHT       300
#define TERRAIN_MAX_HEIGHT       430
#define TERRAIN_SMOOTH_PASSES      3
#define TERRAIN_SEGMENT_MIN_WIDTH 35
#define TERRAIN_SEGMENT_MAX_WIDTH 110
#define TERRAIN_PLATFORM_COUNT     5
#define TERRAIN_PLATFORM_MIN_WIDTH 34
#define TERRAIN_PLATFORM_MAX_WIDTH 70
#define TERRAIN_CLIFF_COUNT        5
#define TERRAIN_CLIFF_MIN_HEIGHT  22
#define TERRAIN_CLIFF_MAX_HEIGHT  58
#define TERRAIN_CRATER_MIN_COUNT   6
#define TERRAIN_CRATER_MAX_COUNT  11
#define TERRAIN_CRATER_MIN_RADIUS 18
#define TERRAIN_CRATER_MAX_RADIUS 42
#define TERRAIN_CRATER_DEPTH       8
#define TERRAIN_GRASS_DEPTH         7
#define TERRAIN_GRASS_TEXTURE_X   101
#define TERRAIN_GRASS_TEXTURE_W   309
#define TERRAIN_DIRT_TEXTURE_X    104
#define TERRAIN_DIRT_TEXTURE_Y    480
#define TERRAIN_DIRT_TEXTURE_W     64
#define TERRAIN_DIRT_TEXTURE_H     64

#define WATER_LEVEL_Y   500   /* Y coordinate where the water surface begins */
#define WATER_KILL_DAMAGE 10000 /* damage dealt to worms touching water (instant kill) */

#define WORM_IDLE_TICKS_PER_FRAME   8
#define WORM_WALK_TICKS_PER_FRAME   3
#define WORM_JUMP_TICKS_PER_FRAME   4
#define WORM_DIE_TICKS_PER_FRAME    2
#define WORM_IDLE_ANIM_COUNT        4

#define MENU_NAV_COOLDOWN_TICKS     6
#define PAUSE_COOLDOWN_TICKS        12
#define EXPLOSION_DURATION_TICKS    12

#define COLOR_BLACK       0xFF000000
#define COLOR_WHITE       0xFFFFFFFF
#define COLOR_RED         0xFFFF0000
#define COLOR_GREEN       0xFF00FF00
#define COLOR_BLUE        0xFF0000FF
#define COLOR_DARK_BLUE   0xFF00008B
#define COLOR_LIME        0xFF7CFC00
#define COLOR_GREY        0xFF333333
#define COLOR_TERRAIN_GRASS 0xFF3F9B2F
#define COLOR_TERRAIN_DIRT  0xFF7A3F20

#define FONT_CHAR_SPACING  2    /* px gap between consecutive glyphs */
#define FONT_SPACE_WIDTH   8    /* px advance for a space character */
#define FONT_GLYPH_HEIGHT  16   /* expected height of all glyph sprites */

#endif /* CONFIG_H */

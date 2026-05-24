#ifndef ASSETS_H
#define ASSETS_H

#include <stdint.h>
#include "../engine/sprite/sprite.h"

/* =========================================================
 * assets.h — Public API for the asset loading subsystem.
 *
 * All assets are loaded ONCE during assets_init() and freed
 * in assets_cleanup(). No XPM loading may happen at runtime.
 * Getters return const pointers — callers must NOT free them.
 * ========================================================= */

/**
 * @brief Loads all game assets into memory.
 *        Call this ONCE before entering the game loop.
 * @return 0 on success, non-zero on allocation failure.
 */
int assets_init(void);

/**
 * @brief Frees all loaded assets.
 *        Call this ONCE during teardown.
 */
void assets_cleanup(void);

/* --- Worm: Walk animation (15 frames, L and R variants) --- */
Sprite *const *assets_get_walk_l(void);   /**< Left-facing walk frames [15] */
Sprite *const *assets_get_walk_r(void);   /**< Right-facing walk frames [15] */
uint8_t        assets_get_walk_count(void);

/* --- Worm: Jump animation (15 frames, L and R variants) --- */
Sprite *const *assets_get_jump_l(void);
Sprite *const *assets_get_jump_r(void);
uint8_t        assets_get_jump_count(void);

/* --- Worm: Die animation (60 frames, direction-neutral) --- */
Sprite *const *assets_get_die(void);
uint8_t        assets_get_die_count(void);

/* --- Worm: Idle animations (4 variants, each right-facing only) --- */
Sprite *const *assets_get_idle1(void);   /**< Idle variant 1 (20 frames) */
Sprite *const *assets_get_idle2(void);   /**< Idle variant 2 (6 frames)  */
Sprite *const *assets_get_idle3(void);   /**< Idle variant 3 (12 frames) */
Sprite *const *assets_get_idle4(void);   /**< Idle variant 4 (36 frames) */
uint8_t        assets_get_idle1_count(void);
uint8_t        assets_get_idle2_count(void);
uint8_t        assets_get_idle3_count(void);
uint8_t        assets_get_idle4_count(void);

/* --- Weapons --- */
const Sprite  *assets_get_bazooka(void);
Sprite *const *assets_get_explosion(void); /**< Explosion frames [8] */
uint8_t        assets_get_explosion_count(void);

/* --- Environment --- */
const Sprite  *assets_get_background(void);
const Sprite  *assets_get_terrain(void);
const Sprite  *assets_get_water(void);
const Sprite  *assets_get_wind_l(void);
const Sprite  *assets_get_wind_r(void);

/* --- UI --- */
const Sprite  *assets_get_crosshair(void);
const Sprite  *assets_get_cursor(void);

#endif /* ASSETS_H */

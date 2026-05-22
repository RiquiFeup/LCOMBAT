#ifndef ASSETS_H
#define ASSETS_H

#include "../engine/sprite/sprite.h"

/**
 * @brief Loads all game assets into memory.
 * Call this once in setup().
 * @return 0 on success, non-zero otherwise.
 */
int load_all_assets(void);

/**
 * @brief Frees all loaded assets from memory.
 * Call this once in teardown().
 */
void free_all_assets(void);

const Sprite* assets_get_ubuntu_logo(void);
const Sprite* assets_get_wutl_bak(void);
Sprite** assets_get_worm_walk_frames(void);
uint8_t assets_get_worm_walk_count(void);

#endif // ASSETS_H

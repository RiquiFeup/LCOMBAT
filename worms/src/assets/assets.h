#ifndef ASSETS_H
#define ASSETS_H

#include "../engine/sprite/sprite.h"

// Ao declarar como 'extern', qualquer ficheiro que inclua o assets.h
// pode usar estes sprites sem ter de andar a passar pointers de um lado para o outro.

extern Sprite *spr_ubuntu_logo;
extern Sprite *spr_wutl_bak;


/**
 * @brief Loads all game assets into memory.
 * Call this once in setup().
 * @return 0 on success, non-zero otherwise.
 */
int load_all_assets();

/**
 * @brief Frees all loaded assets from memory.
 * Call this once in teardown().
 */
void free_all_assets();

#endif // ASSETS_H

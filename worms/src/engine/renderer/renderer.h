#ifndef RENDERER_H
#define RENDERER_H

#include <stdint.h>
#include "../../engine/sprite/sprite.h"

/**
 * @brief Clears the entire draw buffer with black.
 */
void renderer_clear(void);

/**
 * @brief Draws an XPM sprite at (x, y), skipping transparent pixels.
 * @param sprite Sprite created with create_sprite_xpm().
 * @return 0 on success, 1 on error.
 */
int renderer_draw_sprite(const Sprite *sprite, int x, int y);

/**
 * @brief Flips the page: makes the draw buffer visible, switches to the other page.
 * Call this once per frame after all drawing functions.
 * @return 0 on success, 1 otherwise.
 */
int renderer_flip();

#endif /* RENDERER_H */

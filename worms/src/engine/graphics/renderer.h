#ifndef RENDERER_H
#define RENDERER_H

#include <stdint.h>
#include "sprite.h"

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
 * @brief Draws a sprite using a boolean mask. Only pixels where mask is 1 are drawn.
 * @param mask Array of mask_w * mask_h size.
 */
int renderer_draw_terrain(const Sprite *sprite, int x, int y, const uint8_t *mask, int mask_w, int mask_h);

/**
 * @brief Draws a solid color rectangle.
 */
int renderer_draw_rect(int x, int y, int w, int h, uint32_t color);

/**
 * @brief Flips the page: makes the draw buffer visible, switches to the other page.
 * Call this once per frame after all drawing functions.
 * @return 0 on success, 1 otherwise.
 */
int renderer_flip();

#endif /* RENDERER_H */

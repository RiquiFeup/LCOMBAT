#ifndef RENDERER_H
#define RENDERER_H

#include <stdint.h>
#include "../../engine/sprite/sprite.h"

/**
 * @brief Clears the entire draw buffer with black.
 */
void renderer_clear(void);

/**
 * @brief Draws a single pixel into the hidden draw buffer.
 * @return 0 on success, 1 if out of bounds.
 */
int renderer_draw_pixel(uint16_t x, uint16_t y, uint32_t color);

/**
 * @brief Draws a filled rectangle into the hidden draw buffer.
 */
int renderer_draw_rect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);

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

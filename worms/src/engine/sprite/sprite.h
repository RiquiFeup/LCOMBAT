#ifndef SPRITE_H
#define SPRITE_H

#include <lcom/lcf.h>
#include <stdint.h>

/**
 * In LCOM, xpm_transparency_color(enum xpm_image_type) returns the exact 
 * uint32_t color that xpm_load maps "None" to.
 */
#define TRANSPARENT_COLOR xpm_transparency_color(XPM_8_8_8_8)

typedef struct {
    uint16_t width;
    uint16_t height;
    uint32_t *colors;  // ARGB pixel array (XPM sprites); NULL for solid sprites
    uint32_t color;    // solid color (button/rect sprites)
    uint8_t pressed;   // 1 if button is in pressed state
} Sprite;

/**
 * @brief Creates a Sprite from an XPM map, loading pixel colors in ARGB format.
 * @param xpm The XPM map array (e.g. declared as static char *my_xpm[])
 * @return Pointer to the allocated Sprite, or NULL on failure.
 */
Sprite* create_sprite_xpm(xpm_map_t xpm);

/**
 * @brief Creates a solid-color rectangular Sprite (no pixel array).
 * @param width, height Dimensions in pixels.
 * @param color         Fill color in 0xAARRGGBB format.
 * @return Pointer to the allocated Sprite, or NULL on failure.
 */
Sprite* create_sprite_button(uint16_t width, uint16_t height, uint32_t color);

/**
 * @brief Frees all memory associated with a Sprite.
 */
void destroy_sprite(Sprite *sprite);

#endif /* SPRITE_H */

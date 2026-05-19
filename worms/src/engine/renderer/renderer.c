#include "renderer.h"
#include "../../drivers/video/video.h"

void renderer_clear(uint32_t color) {
    vg_draw_rectangle(0, 0, get_h_res(), get_v_res(), color);
}

int renderer_draw_pixel(uint16_t x, uint16_t y, uint32_t color) {
    return vg_draw_pixel(x, y, color);
}

int renderer_draw_rect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    return vg_draw_rectangle(x, y, width, height, color);
}

// Draws an XPM sprite using the Painter's Algorithm:
// iterates every pixel and skips transparent ones so the background shows through.
int renderer_draw_sprite(const Sprite *sprite, int x, int y) {
    if (sprite == NULL || sprite->colors == NULL) return 1;

    for (int h = 0; h < sprite->height; h++) {
        for (int w = 0; w < sprite->width; w++) {
            uint32_t color = sprite->colors[w + h * sprite->width];
            if (color == TRANSPARENT_COLOR) continue;
            if (vg_draw_pixel((uint16_t)(x + w), (uint16_t)(y + h), color) != 0) return 1;
        }
    }
    return 0;
}

// Draws a solid button sprite; uses pressed_color when sprite->pressed is set.
int renderer_draw_button(const Sprite *sprite, int x, int y, uint32_t pressed_color) {
    if (sprite == NULL) return 1;

    uint32_t color = sprite->pressed ? pressed_color : sprite->color;

    for (int h = 0; h < sprite->height; h++) {
        if (vg_draw_hline((uint16_t)x, (uint16_t)(y + h), sprite->width, color) != 0) return 1;
    }
    return 0;
}

int renderer_flip() {
    return flip_page();
}

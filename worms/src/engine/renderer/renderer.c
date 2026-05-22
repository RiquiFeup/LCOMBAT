#include "renderer.h"
#include "../../drivers/video/video.h"
#include "../../drivers/utils/utils.h"

void renderer_clear(void) {
    uint8_t *buf  = video_get_draw_buffer();
    unsigned bpp  = get_bytes_per_pixel();
    unsigned w    = get_h_res();
    unsigned h    = get_v_res();
    unsigned size = w * h * bpp;

    memset(buf, 0, size);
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

    int screen_w = (int)get_h_res();
    int screen_h = (int)get_v_res();

    for (int row = 0; row < (int)sprite->height; row++) {
        if (is_out_of_bounds(y + row, screen_h)) continue; 
        uint16_t py = y + row;

        for (int col = 0; col < (int)sprite->width; col++) {
            if (is_out_of_bounds(x + col, screen_w)) continue; 
            uint16_t px = x + col;

            uint32_t color = sprite->colors[col + row * sprite->width];
            if (color == TRANSPARENT_COLOR) continue;
            
            vg_draw_pixel(px, py, color);
        }
    }
    return 0;
}

int renderer_flip() {
    return flip_page();
}

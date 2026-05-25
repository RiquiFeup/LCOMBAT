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

static inline void set_pixel_buffer(uint8_t *buf, unsigned int idx, uint32_t color, unsigned bpp) {
    if (bpp == 3) {
        buf[idx]   = color & 0xFF;
        buf[idx+1] = (color >> 8) & 0xFF;
        buf[idx+2] = (color >> 16) & 0xFF;
    } else if (bpp == 4) {
        *(uint32_t*)(&buf[idx]) = color;
    } else {
        memcpy(&buf[idx], &color, bpp);
    }
}

// Draws an XPM sprite using the Painter's Algorithm:
// iterates every pixel and skips transparent ones so the background shows through.
int renderer_draw_sprite(const Sprite *sprite, int x, int y) {
    if (sprite == NULL || sprite->colors == NULL) return 1;

    int screen_w = (int)get_h_res();
    int screen_h = (int)get_v_res();
    
    uint8_t *buf = video_get_draw_buffer();
    unsigned bpp = get_bytes_per_pixel();
    unsigned scanline = get_bytes_per_scanline();

    int start_row = (y < 0) ? -y : 0;
    int end_row = (y + sprite->height > screen_h) ? screen_h - y : sprite->height;

    int start_col = (x < 0) ? -x : 0;
    int end_col = (x + sprite->width > screen_w) ? screen_w - x : sprite->width;

    for (int row = start_row; row < end_row; row++) {
        uint16_t py = y + row;
        unsigned int row_idx = py * scanline;
        
        for (int col = start_col; col < end_col; col++) {
            uint32_t color = sprite->colors[col + row * sprite->width];
            if (color == TRANSPARENT_COLOR) continue;
            
            uint16_t px = x + col;
            unsigned int idx = row_idx + (px * bpp);
            
            set_pixel_buffer(buf, idx, color, bpp);
        }
    }
    return 0;
}

int renderer_flip() {
    return flip_page();
}

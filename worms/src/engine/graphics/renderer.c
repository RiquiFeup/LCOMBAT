#include "renderer.h"
#include "graphics.h"
#include <lcom/utils.h>
#include "../../utils_ext.h"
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

static int renderer_draw_internal(int sprite_w, int sprite_h, const uint32_t *sprite_colors, int x, int y, const uint8_t *mask, int mask_w, int mask_h, uint32_t fill_color) {
    if (sprite_w <= 0 || sprite_h <= 0) return 1;

    int screen_w = (int)get_h_res();
    int screen_h = (int)get_v_res();
    
    uint8_t *buf = video_get_draw_buffer();
    unsigned bpp = get_bytes_per_pixel();
    unsigned scanline = get_bytes_per_scanline();

    int start_row = (y < 0) ? -y : 0;
    int end_row = (y + sprite_h > screen_h) ? screen_h - y : sprite_h;

    int start_col = (x < 0) ? -x : 0;
    int end_col = (x + sprite_w > screen_w) ? screen_w - x : sprite_w;

    for (int row = start_row; row < end_row; row++) {
        uint16_t py = y + row;
        unsigned int row_idx = py * scanline;
        
        for (int col = start_col; col < end_col; col++) {
            uint16_t px = x + col;
            
            // Check mask if provided
            if (mask != NULL && px < mask_w && py < mask_h) {
                if (mask[px * mask_h + py] == 0) continue;
            }

            uint32_t color = fill_color;
            if (sprite_colors != NULL) {
                color = sprite_colors[col + row * sprite_w];
                if (color == TRANSPARENT_COLOR) continue;
            }

            unsigned int idx = row_idx + (px * bpp);
            set_pixel_buffer(buf, idx, color, bpp);
        }
    }
    return 0;
}

int renderer_draw_sprite(const Sprite *sprite, int x, int y) {
    if (sprite == NULL) return 1;
    return renderer_draw_internal(sprite_get_width(sprite), sprite_get_height(sprite), sprite_get_colors(sprite), x, y, NULL, 0, 0, 0);
}

int renderer_draw_terrain(const Sprite *sprite, int x, int y, const uint8_t *mask, int mask_w, int mask_h) {
    if (sprite == NULL || mask == NULL) return 1;
    return renderer_draw_internal(sprite_get_width(sprite), sprite_get_height(sprite), sprite_get_colors(sprite), x, y, mask, mask_w, mask_h, 0);
}

int renderer_draw_rect(int x, int y, int w, int h, uint32_t color) {
    return renderer_draw_internal(w, h, NULL, x, y, NULL, 0, 0, color);
}

int renderer_flip() {
    return flip_page();
}

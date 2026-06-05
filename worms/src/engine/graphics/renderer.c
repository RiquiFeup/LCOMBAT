#include "renderer.h"

#include <stdbool.h>

#include <lcom/utils.h>

#include "graphics.h"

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

static int find_texture_surface_y(const uint32_t *colors, int texture_w, int texture_h, int texture_x) {
    for (int row = 0; row < texture_h; row++) {
        if (colors[texture_x + row * texture_w] != TRANSPARENT_COLOR) return row;
    }

    return -1;
}

static uint32_t sample_texture(const uint32_t *colors, int texture_w, int texture_h, int texture_x, int texture_y, uint32_t fallback) {
    if (texture_x >= 0 && texture_x < texture_w && texture_y >= 0 && texture_y < texture_h) {
        uint32_t color = colors[texture_x + texture_y * texture_w];
        if (color != TRANSPARENT_COLOR) return color;
    }

    return fallback;
}

static uint32_t terrain_texture_color(const uint32_t *grass_colors,
                                      int grass_w,
                                      int grass_h,
                                      const uint32_t *dirt_colors,
                                      int dirt_w,
                                      int dirt_h,
                                      int col,
                                      int row,
                                      int depth) {
    if (depth < TERRAIN_GRASS_DEPTH) {
        int texture_x = TERRAIN_GRASS_TEXTURE_X + (col % TERRAIN_GRASS_TEXTURE_W);
        int surface_y = find_texture_surface_y(grass_colors, grass_w, grass_h, texture_x);
        if (surface_y >= 0) {
            return sample_texture(grass_colors, grass_w, grass_h,
                                  texture_x, surface_y + depth,
                                  COLOR_TERRAIN_GRASS);
        }
        return COLOR_TERRAIN_GRASS;
    }

    int texture_x = col % dirt_w;
    int texture_y = row % dirt_h;
    return sample_texture(dirt_colors, dirt_w, dirt_h,
                          texture_x, texture_y,
                          COLOR_TERRAIN_DIRT);
}

int renderer_draw_textured_terrain(const Sprite *grass_sprite, const Sprite *dirt_sprite, int x, int y, const uint8_t *mask, int mask_w, int mask_h) {
    if (grass_sprite == NULL || dirt_sprite == NULL || mask == NULL || mask_w <= 0 || mask_h <= 0) return 1;

    const uint32_t *grass_colors = sprite_get_colors(grass_sprite);
    int grass_w = sprite_get_width(grass_sprite);
    int grass_h = sprite_get_height(grass_sprite);
    const uint32_t *dirt_colors = sprite_get_colors(dirt_sprite);
    int dirt_w = sprite_get_width(dirt_sprite);
    int dirt_h = sprite_get_height(dirt_sprite);
    if (grass_colors == NULL || dirt_colors == NULL ||
        grass_w <= 0 || grass_h <= 0 || dirt_w <= 0 || dirt_h <= 0) return 1;

    int screen_w = (int)get_h_res();
    int screen_h = (int)get_v_res();
    uint8_t *buf = video_get_draw_buffer();
    unsigned bpp = get_bytes_per_pixel();
    unsigned scanline = get_bytes_per_scanline();

    int start_col = (x < 0) ? -x : 0;
    int end_col = (x + mask_w > screen_w) ? screen_w - x : mask_w;
    int start_row = (y < 0) ? -y : 0;
    int end_row = (y + mask_h > screen_h) ? screen_h - y : mask_h;

    for (int col = start_col; col < end_col; col++) {
        bool in_run = false;
        int depth = 0;

        for (int row = start_row; row < end_row; row++) {
            if (mask[col * mask_h + row] == 0) {
                in_run = false;
                continue;
            }

            if (!in_run) {
                in_run = true;
                depth = 0;
            }

            uint32_t color = terrain_texture_color(grass_colors, grass_w, grass_h,
                                                   dirt_colors, dirt_w, dirt_h,
                                                   col, row, depth);
            unsigned int idx = (y + row) * scanline + ((x + col) * bpp);
            set_pixel_buffer(buf, idx, color, bpp);
            depth++;
        }
    }

    return 0;
}

int renderer_draw_rect(int x, int y, int w, int h, uint32_t color) {
    return renderer_draw_internal(w, h, NULL, x, y, NULL, 0, 0, color);
}

int renderer_flip() {
    return flip_page();
}

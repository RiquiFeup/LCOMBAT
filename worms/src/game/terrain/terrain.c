#include "terrain.h"
#include "../../config.h"
#include "../../assets/assets.h"
#include "../../engine/graphics/sprite.h"
#include <string.h>

static uint8_t s_terrain_map[TERRAIN_WIDTH][TERRAIN_HEIGHT];

static inline bool is_in_bounds(int x, int y) {
    return (x >= 0 && x < TERRAIN_WIDTH && y >= 0 && y < TERRAIN_HEIGHT);
}

int terrain_init(void) {
    const Sprite *terrain = assets_get_terrain();
    const uint32_t *colors;
    uint16_t width;
    uint16_t height;

    if (terrain == NULL) return 1;

    colors = sprite_get_colors(terrain);
    width = sprite_get_width(terrain);
    height = sprite_get_height(terrain);
    if (colors == NULL) return 1;

    memset(s_terrain_map, 0, sizeof(s_terrain_map));

    for (uint16_t x = 0; x < width && x < TERRAIN_WIDTH; x++) {
        for (uint16_t y = 0; y < height && y < TERRAIN_HEIGHT; y++) {
            s_terrain_map[x][y] = (colors[x + y * width] == TRANSPARENT_COLOR) ? 0 : 1;
        }
    }

    return 0;
}

void terrain_cleanup(void) {
}

bool terrain_collides(int x, int y) {
    if (!is_in_bounds(x, y)) return false;
    return s_terrain_map[x][y] == 1;
}

bool terrain_collides_hitbox(Hitbox hitbox) {
    if (hitbox.width == 0 || hitbox.height == 0) return false;

    for (uint16_t x = hitbox.x; x < hitbox.x + hitbox.width; x++) {
        for (uint16_t y = hitbox.y; y < hitbox.y + hitbox.height; y++) {
            if (terrain_collides(x, y)) return true;
        }
    }

    return false;
}

void terrain_explode(int cx, int cy, int radius) {
    for (int x = cx - radius; x <= cx + radius; x++) {
        for (int y = cy - radius; y <= cy + radius; y++) {
            if (!is_in_bounds(x, y)) continue;

            if ((x - cx) * (x - cx) + (y - cy) * (y - cy) <= (radius * radius)) {
                s_terrain_map[x][y] = 0;
            }
        }
    }
}

const uint8_t *terrain_get_map(void) {
    return (const uint8_t *) s_terrain_map;
}

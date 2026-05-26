#include "terrain.h"
#include "../config.h"
#include <string.h>

#include "../engine/renderer/renderer.h"
#include "../assets/assets.h"

static uint8_t s_terrain_map[TERRAIN_WIDTH][TERRAIN_HEIGHT];

static inline bool is_in_bounds(int x, int y) {
    return (x >= 0 && x < TERRAIN_WIDTH && y >= 0 && y < TERRAIN_HEIGHT);
}

int terrain_init(void) {
    memset(s_terrain_map, 1, sizeof(s_terrain_map)); 
    return 0; 
}

void terrain_cleanup(void) {
}

bool terrain_collides(int x, int y) {
    if (!is_in_bounds(x, y)) return false;
    return s_terrain_map[x][y] == 1;
}

void terrain_explode(int cx, int cy, int radius) {
    // Matemáticas do círculo isoladas nesta função
    for (int x = cx - radius; x <= cx + radius; x++) {
        for (int y = cy - radius; y <= cy + radius; y++) {
            if (!is_in_bounds(x, y)) continue;
            
            if ((x - cx) * (x - cx) + (y - cy) * (y - cy) <= (radius * radius)) {
                s_terrain_map[x][y] = 0; 
            }
        }
    }
}

void terrain_draw(void) {
    renderer_draw_terrain(assets_get_terrain(), 0, 0, (const uint8_t *)s_terrain_map, TERRAIN_WIDTH, TERRAIN_HEIGHT);
}

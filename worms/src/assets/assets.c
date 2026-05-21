#include "assets.h"
#include <stdio.h>


#include "xpm/walk_0.xpm"
#include "xpm/walk_1.xpm"
#include "xpm/walk_2.xpm"
#include "xpm/walk_3.xpm"
#include "xpm/walk_4.xpm"
#include "xpm/walk_5.xpm"
#include "xpm/walk_6.xpm"
#include "xpm/walk_7.xpm"
#include "xpm/walk_8.xpm"
#include "xpm/walk_9.xpm"
#include "xpm/walk_10.xpm"
#include "xpm/walk_11.xpm"
#include "xpm/walk_12.xpm"
#include "xpm/walk_13.xpm"
#include "xpm/walk_14.xpm"

#define WORM_WALK_FRAMES 15
static Sprite *s_worm_walk[WORM_WALK_FRAMES] = {NULL};

int load_all_assets(void) {

    xpm_map_t walk_maps[WORM_WALK_FRAMES] = {
        (xpm_map_t)walk_0, (xpm_map_t)walk_1, (xpm_map_t)walk_2, (xpm_map_t)walk_3,
        (xpm_map_t)walk_4, (xpm_map_t)walk_5, (xpm_map_t)walk_6, (xpm_map_t)walk_7,
        (xpm_map_t)walk_8, (xpm_map_t)walk_9, (xpm_map_t)walk_10, (xpm_map_t)walk_11,
        (xpm_map_t)walk_12, (xpm_map_t)walk_13, (xpm_map_t)walk_14
    };

    for(int i = 0; i < WORM_WALK_FRAMES; i++) {
        s_worm_walk[i] = create_sprite_xpm(walk_maps[i]);
        if (!s_worm_walk[i]) return 1;
    }

    return 0;
}

void free_all_assets(void) {
   
    for(int i = 0; i < WORM_WALK_FRAMES; i++) {
        if (s_worm_walk[i]) {
            destroy_sprite(s_worm_walk[i]);
            s_worm_walk[i] = NULL;
        }
    }
}

// Getters
Sprite** assets_get_worm_walk_frames(void) { return s_worm_walk; }
uint8_t assets_get_worm_walk_count(void)   { return WORM_WALK_FRAMES; }

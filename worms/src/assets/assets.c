#include "assets.h"
#include <stdio.h>


#include "xpm/worm/worm_walk_r0.xpm"
#include "xpm/worm/worm_walk_r1.xpm"
#include "xpm/worm/worm_walk_r2.xpm"
#include "xpm/worm/worm_walk_r3.xpm"
#include "xpm/worm/worm_walk_r4.xpm"
#include "xpm/worm/worm_walk_r5.xpm"
#include "xpm/worm/worm_walk_r6.xpm"
#include "xpm/worm/worm_walk_r7.xpm"
#include "xpm/worm/worm_walk_r8.xpm"
#include "xpm/worm/worm_walk_r9.xpm"
#include "xpm/worm/worm_walk_r10.xpm"
#include "xpm/worm/worm_walk_r11.xpm"
#include "xpm/worm/worm_walk_r12.xpm"
#include "xpm/worm/worm_walk_r13.xpm"
#include "xpm/worm/worm_walk_r14.xpm"

#define WORM_WALK_FRAMES 15
static Sprite *s_worm_walk[WORM_WALK_FRAMES] = {NULL};

int load_all_assets(void) {

    xpm_map_t walk_maps[WORM_WALK_FRAMES] = {
        (xpm_map_t)worm_walk_r0, (xpm_map_t)worm_walk_r1, (xpm_map_t)worm_walk_r2, (xpm_map_t)worm_walk_r3,
        (xpm_map_t)worm_walk_r4, (xpm_map_t)worm_walk_r5, (xpm_map_t)worm_walk_r6, (xpm_map_t)worm_walk_r7,
        (xpm_map_t)worm_walk_r8, (xpm_map_t)worm_walk_r9, (xpm_map_t)worm_walk_r10, (xpm_map_t)worm_walk_r11,
        (xpm_map_t)worm_walk_r12, (xpm_map_t)worm_walk_r13, (xpm_map_t)worm_walk_r14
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

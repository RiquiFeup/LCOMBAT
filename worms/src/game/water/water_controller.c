#include "water_controller.h"

#include <stddef.h>

#include "../../config.h"
#include "../worm/worm.h"
#include "../projectile/projectile.h"

void water_controller_tick(const Water *w, GameContext *ctx) {
    if (w == NULL || ctx == NULL) return;

    int32_t level = water_get_level(w);

    for (int i = 0; i < MAX_WORMS; i++) {
        Worm *worm = game_context_get_worm(ctx, i);
        if (worm != NULL && worm_is_alive(worm)) {

            Hitbox hb = worm_get_hitbox(worm);
            int32_t bottom_y = hb.y + hb.height;
            if (bottom_y >= level) {
                worm_take_damage(worm, WATER_KILL_DAMAGE);
                worm_set_state(worm, WORM_DROWNED);
            }
        }
    }

    Projectile *proj = game_context_get_projectile(ctx);
    if (proj != NULL && projectile_is_active(proj)) {
        Hitbox hb = projectile_get_hitbox(proj);
        int32_t bottom_y = hb.y + hb.height;
        if (bottom_y >= level) {
            projectile_deactivate(proj);
        }
    }
}

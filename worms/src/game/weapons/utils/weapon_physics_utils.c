#include "weapon_physics_utils.h"
#include <stddef.h>
#include "../../../config.h"

void weapon_physics_bounce_update(Projectile *p, const void *weapon, struct GameContext *ctx, 
                                  WeaponCollisionFunc check_collision, double restitution, double friction) {
    if (p == NULL || weapon == NULL || ctx == NULL || check_collision == NULL) return;

    double prev_x = projectile_get_precise_x(p);
    double prev_y = projectile_get_precise_y(p);
    double old_vx = projectile_get_vx(p);
    double old_vy = projectile_get_vy(p);

    projectile_update(p, SCREEN_W, SCREEN_H);

    int cx, cy;
    if (check_collision(weapon, ctx, &cx, &cy)) {
        double new_vy = projectile_get_vy(p); 

        bool hit_x = false;
        bool hit_y = false;

        projectile_set_x(p, prev_x + old_vx);
        projectile_set_y(p, prev_y);
        if (check_collision(weapon, ctx, NULL, NULL)) hit_x = true;

        projectile_set_x(p, prev_x);
        projectile_set_y(p, prev_y + old_vy);
        if (check_collision(weapon, ctx, NULL, NULL)) hit_y = true;

        if (!hit_x && !hit_y) {
            hit_x = true;
            hit_y = true;
        }

        projectile_set_x(p, prev_x);
        projectile_set_y(p, prev_y);

        if (hit_x) {
            old_vx = -old_vx * restitution;
        } else if (hit_y) {
            old_vx = old_vx * friction;
        }

        if (hit_y) {
            new_vy = -new_vy * restitution;
        }

        projectile_set_vx(p, old_vx);
        projectile_set_vy(p, new_vy);
    }
}

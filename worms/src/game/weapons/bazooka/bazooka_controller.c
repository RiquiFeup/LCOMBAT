#include "bazooka_controller.h"
#include <math.h>
#include <stddef.h>
#include "../../../config.h"
#include "../../terrain/terrain.h"

void bazooka_controller_fire_aimed(GameContext *context, int32_t start_x, int32_t start_y, double angle, int power) {
    if (context == NULL || power <= 0) return;
    double speed = BAZOOKA_SPEED * power / 100.0;
    Bazooka *bazooka = bazooka_create((double)start_x, (double)start_y, cos(angle) * speed, sin(angle) * speed);
    if (bazooka != NULL) game_context_set_bazooka(context, bazooka);
}

void bazooka_controller_fire(GameContext *context, int32_t start_x, int32_t start_y, int16_t target_x, int16_t target_y) {
    if (context == NULL) return;

    int32_t dx = target_x - start_x;
    int32_t dy = target_y - start_y;
    double dist = sqrt(dx * dx + dy * dy);
    if (dist == 0) return;

    double vx = (dx / dist) * BAZOOKA_SPEED;
    double vy = (dy / dist) * BAZOOKA_SPEED;

    Bazooka *b = bazooka_create((double)start_x, (double)start_y, vx, vy);
    if (b != NULL) {
        game_context_set_bazooka(context, b);
    }
}

void bazooka_controller_tick(GameContext *context, Bazooka *bazooka) {
    if (context == NULL || bazooka == NULL || !bazooka_is_active(bazooka)) return;

    bazooka_update(bazooka);

    Projectile *p = bazooka_get_projectile(bazooka);
    if (p == NULL) return;

    Hitbox hb = projectile_get_hitbox(p);
    
    int cx = hb.x + hb.width / 2;
    int cy = hb.y + hb.height / 2;

    bool collided = false;
    
    if (cy >= WATER_LEVEL_Y) {
        collided = true;
    }
    else if (terrain_collides(cx, cy)) {
        collided = true;
    }

    if (collided) {
        bazooka_deactivate(bazooka);
        terrain_explode(cx, cy, BAZOOKA_EXPLOSION_RADIUS);
        Explosion *e = explosion_create(cx, cy, 30); /* 30 ticks duration */
        if (e != NULL) {
            game_context_add_explosion(context, e);
        }
        
        for (int i = 0; i < MAX_WORMS; i++) {
            Worm *w = game_context_get_worm(context, i);
            if (w != NULL && worm_is_alive(w)) {
                Hitbox whb = worm_get_hitbox(w);
                int wx = whb.x + whb.width / 2;
                int wy = whb.y + whb.height / 2;
                
                int dx = cx - wx;
                int dy = cy - wy;
                double dist = sqrt(dx * dx + dy * dy);
                
                if (dist <= BAZOOKA_EXPLOSION_RADIUS) {
                    worm_take_damage(w, BAZOOKA_DAMAGE);
                }
            }
        }
    }
}

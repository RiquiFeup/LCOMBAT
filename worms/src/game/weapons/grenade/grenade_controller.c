#include "grenade_controller.h"
#include <math.h>
#include <stddef.h>
#include "../../../config.h"
#include "../../../engine/input/input.h"
#include "../../terrain/terrain.h"
#include "../../explosion/explosion_controller.h"
#include "../../worm/worm.h"

#include "../utils/weapon_physics_utils.h"

#define GRENADE_EXPLOSION_TICKS 180
#define GRENADE_RESTITUTION     0.6
#define GRENADE_FRICTION        0.95

void grenade_controller_fire_aimed(GameContext *context, int32_t start_x, int32_t start_y, double angle, int power) {
    if (context == NULL || power <= 0) return;
    double speed = BAZOOKA_SPEED * power / 100.0;
    Grenade *grenade = grenade_create(start_x, start_y, cos(angle) * speed, sin(angle) * speed);
    if (grenade != NULL) game_context_set_grenade(context, grenade);
}

void grenade_controller_fire(GameContext *context, int32_t start_x, int32_t start_y, int16_t target_x, int16_t target_y) {
    if (context == NULL) return;

    int32_t dx = target_x - start_x;
    int32_t dy = target_y - start_y;
    double dist = sqrt(dx * dx + dy * dy);
    if (dist == 0) return;

    double vx = (dx / dist) * BAZOOKA_SPEED;
    double vy = (dy / dist) * BAZOOKA_SPEED;

    Grenade *g = grenade_create(start_x, start_y, vx, vy);
    if (g != NULL) {
        game_context_set_grenade(context, g);
    }
}

// Wrapper for the callback that matches WeaponCollisionFunc
static bool grenade_collision_wrapper(const void *weapon, struct GameContext *ctx, int *out_cx, int *out_cy) {
    return grenade_check_collision((const Grenade *)weapon, ctx, out_cx, out_cy);
}

void grenade_controller_tick(GameContext *context, Grenade *grenade) {
    if (context == NULL || grenade == NULL || !grenade_is_active(grenade)) return;

    Projectile *p = grenade_get_projectile(grenade);

    weapon_physics_bounce_update(p, grenade, context, grenade_collision_wrapper, GRENADE_RESTITUTION, GRENADE_FRICTION);
    
    grenade_advance_ticks(grenade);

    if (grenade_get_ticks(grenade) >= GRENADE_EXPLOSION_TICKS) {
        Hitbox hb = projectile_get_hitbox(p);
        int final_cx = hb.x + hb.width / 2;
        int final_cy = hb.y + hb.height / 2;

        grenade_deactivate(grenade);
        explosion_controller_spawn(context, final_cx, final_cy, BAZOOKA_EXPLOSION_RADIUS, BAZOOKA_DAMAGE);
    }
}

bool grenade_controller_handle_aim(GameContext *context, Worm *active_worm, double *aim_angle, int *aim_power, bool *space_held) {
    if (input_is_key_pressed(KEY_UP))   *aim_angle -= 0.04;
    if (input_is_key_pressed(KEY_DOWN)) *aim_angle += 0.04;

    bool space_now = input_is_key_pressed(KEY_SPACE);
    if (space_now && *aim_power < 100) (*aim_power)++;
    if (*space_held && !space_now) {
        int32_t wx = worm_get_x(active_worm) + WORM_HITBOX_WIDTH / 2;
        int32_t wy = worm_get_y(active_worm);
        grenade_controller_fire_aimed(context, wx, wy, *aim_angle, *aim_power);
        *aim_power = 0;
        *space_held = false;
        return true;
    }
    *space_held = space_now;
    return false;
}

#include "bazooka_controller.h"
#include <stddef.h>
#include "../../../config.h"
#include "../../../engine/input/input.h"
#include "../../terrain/terrain.h"
#include "../../explosion/explosion_controller.h"
#include "../../worm/worm.h"
#include "../utils/weapon_physics_utils.h"

void bazooka_controller_fire_aimed_from_worm(GameContext *context, Worm *active_worm, double angle, int power) {
    if (context == NULL || active_worm == NULL) return;

    int32_t start_x, start_y;
    double vx, vy;
    if (!weapon_prepare_aimed_shot_from_worm(active_worm, MISSILE_SPRITE_SIZE,
                                             angle, power, BAZOOKA_SPEED,
                                             &start_x, &start_y, &vx, &vy)) {
        return;
    }

    Bazooka *bazooka = bazooka_create((double)start_x, (double)start_y, vx, vy);
    if (bazooka != NULL) game_context_set_bazooka(context, bazooka);
}

void bazooka_controller_tick(GameContext *context, Bazooka *bazooka) {
    if (context == NULL || bazooka == NULL || !bazooka_is_active(bazooka)) return;

    bazooka_update(bazooka);

    int cx, cy;
    if (bazooka_check_collision(bazooka, context, &cx, &cy)) {
        bazooka_deactivate(bazooka);
        explosion_controller_spawn(context, cx, cy, BAZOOKA_EXPLOSION_RADIUS, BAZOOKA_DAMAGE);
    }
}

bool bazooka_controller_handle_aim(GameContext *context, Worm *active_worm, double *aim_angle, int *aim_power, bool *space_held) {
    if (input_is_key_pressed(KEY_UP))   *aim_angle -= 0.04;
    if (input_is_key_pressed(KEY_DOWN)) *aim_angle += 0.04;

    bool space_now = input_is_key_pressed(KEY_SPACE);
    if (space_now && *aim_power < 100) (*aim_power)++;
    if (*space_held && !space_now) {
        bazooka_controller_fire_aimed_from_worm(context, active_worm, *aim_angle, *aim_power);
        *aim_power = 0;
        *space_held = false;
        return true;
    }
    *space_held = space_now;
    return false;
}

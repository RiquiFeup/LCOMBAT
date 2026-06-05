#include "bazooka_controller.h"
#include <math.h>
#include <stddef.h>
#include "../../../config.h"
#include "../../../engine/input/input.h"
#include "../../terrain/terrain.h"
#include "../../explosion/explosion_controller.h"
#include "../../worm/worm.h"

static void bazooka_controller_get_muzzle_spawn(const Worm *worm, int32_t *spawn_x, int32_t *spawn_y) {
    if (worm == NULL || spawn_x == NULL || spawn_y == NULL) return;

    int direction = (worm_get_direction(worm) == WORM_DIR_RIGHT) ? 1 : -1;
    int32_t muzzle_x = worm_get_x(worm) + WORM_HITBOX_WIDTH / 2 +
                       direction * BAZOOKA_MUZZLE_OFFSET_X;
    int32_t muzzle_y = worm_get_y(worm) + BAZOOKA_MUZZLE_OFFSET_Y;

    *spawn_x = muzzle_x - MISSILE_SPRITE_SIZE / 2;
    *spawn_y = muzzle_y - MISSILE_SPRITE_SIZE / 2;
}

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

void bazooka_controller_fire_from_worm(GameContext *context, Worm *active_worm, int16_t target_x, int16_t target_y) {
    if (context == NULL || active_worm == NULL) return;

    int32_t start_x, start_y;
    bazooka_controller_get_muzzle_spawn(active_worm, &start_x, &start_y);
    bazooka_controller_fire(context, start_x, start_y, target_x, target_y);
}

void bazooka_controller_fire_aimed_from_worm(GameContext *context, Worm *active_worm, double angle, int power) {
    if (context == NULL || active_worm == NULL) return;

    int32_t start_x, start_y;
    bazooka_controller_get_muzzle_spawn(active_worm, &start_x, &start_y);
    bazooka_controller_fire_aimed(context, start_x, start_y, angle, power);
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

#include "bazooka_controller.h"
#include <math.h>
#include <stddef.h>
#include "../../../config.h"
#include "../../terrain/terrain.h"
#include "../../explosion/explosion_controller.h"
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

    int cx, cy;
    if (bazooka_check_collision(bazooka, context, &cx, &cy)) {
        bazooka_deactivate(bazooka);
        explosion_controller_spawn(context, cx, cy, BAZOOKA_EXPLOSION_RADIUS, BAZOOKA_DAMAGE);
    }
}

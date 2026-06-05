#include "bazooka.h"
#include <stdlib.h>
#include "../../../config.h"

struct Bazooka {
    Projectile *projectile;
};

Bazooka* bazooka_create(int32_t x, int32_t y, double vx, double vy) {
    Bazooka *bazooka = malloc(sizeof(Bazooka));
    if (bazooka == NULL) return NULL;

    bazooka->projectile = projectile_create((double)x, (double)y, vx, vy, MISSILE_SPRITE_SIZE, MISSILE_SPRITE_SIZE, BAZOOKA_DAMAGE);
    if (bazooka->projectile == NULL) {
        free(bazooka);
        return NULL;
    }

    return bazooka;
}

void bazooka_destroy(Bazooka *bazooka) {
    if (bazooka == NULL) return;
    projectile_destroy(bazooka->projectile);
    free(bazooka);
}

void bazooka_update(Bazooka *bazooka) {
    if (bazooka == NULL || !bazooka_is_active(bazooka)) return;
    projectile_update(bazooka->projectile, SCREEN_W, SCREEN_H);
}

Projectile* bazooka_get_projectile(const Bazooka *bazooka) {
    if (bazooka == NULL) return NULL;
    return bazooka->projectile;
}

bool bazooka_is_active(const Bazooka *bazooka) {
    if (bazooka == NULL) return false;
    return projectile_is_active(bazooka->projectile);
}

void bazooka_deactivate(Bazooka *bazooka) {
    if (bazooka == NULL) return;
    projectile_deactivate(bazooka->projectile);
}

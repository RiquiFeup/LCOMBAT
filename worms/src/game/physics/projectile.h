#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <stdbool.h>
#include <stdint.h>

#include "hitbox.h"

typedef struct Projectile Projectile;

Projectile* projectile_create(int32_t x, int32_t y,
                              int32_t vx, int32_t vy,
                              uint16_t width, uint16_t height,
                              uint16_t damage);

void projectile_destroy(Projectile *projectile);

void projectile_update(Projectile *projectile, uint16_t screen_width, uint16_t screen_height);

Hitbox projectile_get_hitbox(const Projectile *projectile);

bool projectile_is_active(const Projectile *projectile);

uint16_t projectile_get_damage(const Projectile *projectile);

#endif /* PROJECTILE_H */

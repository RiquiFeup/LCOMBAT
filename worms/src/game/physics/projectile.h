#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <stdbool.h>
#include <stdint.h>

#include "hitbox.h"

typedef struct Projectile Projectile;

/**
 * @brief Creates a projectile with position, velocity, size, damage, and active state.
 *
 * @param x Initial top-left x coordinate.
 * @param y Initial top-left y coordinate.
 * @param vx Horizontal velocity in pixels per tick.
 * @param vy Vertical velocity in pixels per tick.
 * @param width Projectile hitbox width.
 * @param height Projectile hitbox height.
 * @param damage Damage dealt by this projectile.
 * @return Pointer to the new projectile, or NULL on allocation failure.
 */
Projectile* projectile_create(int32_t x, int32_t y,
                              int32_t vx, int32_t vy,
                              uint16_t width, uint16_t height,
                              uint16_t damage);

/**
 * @brief Destroys a projectile and frees its memory.
 *
 * @param projectile Projectile to destroy. NULL is accepted.
 */
void projectile_destroy(Projectile *projectile);

/**
 * @brief Advances a projectile by one physics tick.
 *
 * Moves the projectile using its current velocity, then applies gravity to
 * vertical velocity for the next tick. Inactive projectiles do not move.
 *
 * @param projectile Projectile to update. NULL is accepted.
 * @param screen_width Width of the playable screen bounds.
 * @param screen_height Height of the playable screen bounds.
 */
void projectile_update(Projectile *projectile, uint16_t screen_width, uint16_t screen_height);

/**
 * @brief Gets the projectile collision hitbox.
 *
 * Returns an empty hitbox if the projectile is inactive or outside valid
 * on-screen hitbox coordinates.
 *
 * @param projectile Projectile to query. NULL is accepted.
 * @return Current projectile hitbox, or an empty hitbox.
 */
Hitbox projectile_get_hitbox(const Projectile *projectile);

/**
 * @brief Checks whether a projectile is active.
 *
 * @param projectile Projectile to query. NULL is accepted.
 * @return true if active, false otherwise.
 */
bool projectile_is_active(const Projectile *projectile);

/**
 * @brief Marks a projectile as inactive.
 *
 * @param projectile Projectile to deactivate. NULL is accepted.
 */
void projectile_deactivate(Projectile *projectile);

/**
 * @brief Gets the damage dealt by a projectile.
 *
 * @param projectile Projectile to query. NULL is accepted.
 * @return Projectile damage, or 0 if projectile is NULL.
 */
uint16_t projectile_get_damage(const Projectile *projectile);

#endif /* PROJECTILE_H */

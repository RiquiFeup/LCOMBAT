#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <stdbool.h>
#include <stdint.h>

#include "../../engine/physics/hitbox.h"

typedef struct Projectile Projectile;

/**
 * @brief Creates an active projectile.
 * @return Pointer to the projectile, or NULL on allocation failure.
 */
Projectile* projectile_create(int32_t x, int32_t y,
                              int32_t vx, int32_t vy,
                              uint16_t width, uint16_t height,
                              uint16_t damage);

/**
 * @brief Frees a projectile.
 * @param projectile Projectile to destroy. NULL is accepted.
 */
void projectile_destroy(Projectile *projectile);

/**
 * @brief Advances a projectile by one tick and applies gravity.
 * @param projectile Projectile to update. NULL is accepted.
 */
void projectile_update(Projectile *projectile, uint16_t screen_width, uint16_t screen_height);

/**
 * @brief Gets the projectile collision hitbox.
 * @return Current hitbox, or an empty hitbox if inactive/off-screen.
 */
Hitbox projectile_get_hitbox(const Projectile *projectile);

/**
 * @brief Checks whether a projectile is active.
 * @return true if active, false otherwise.
 */
bool projectile_is_active(const Projectile *projectile);

/**
 * @brief Marks a projectile as inactive.
 * @param projectile Projectile to deactivate. NULL is accepted.
 */
void projectile_deactivate(Projectile *projectile);

/**
 * @brief Gets the projectile damage value.
 * @return Projectile damage, or 0 if projectile is NULL.
 */
uint16_t projectile_get_damage(const Projectile *projectile);

/**
 * @brief Gets the projectile x velocity.
 * @return Projectile vx, or 0 if projectile is NULL.
 */
int32_t projectile_get_vx(const Projectile *projectile);

/**
 * @brief Gets the projectile y velocity.
 * @return Projectile vy, or 0 if projectile is NULL.
 */
int32_t projectile_get_vy(const Projectile *projectile);

#endif /* PROJECTILE_H */

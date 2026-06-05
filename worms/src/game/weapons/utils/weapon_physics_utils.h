#ifndef WEAPON_PHYSICS_UTILS_H
#define WEAPON_PHYSICS_UTILS_H

#include <stdbool.h>
#include "../../projectile/projectile.h"

struct GameContext;

/**
 * @brief Function pointer type for weapon collision checks.
 */
typedef bool (*WeaponCollisionFunc)(const void *weapon, struct GameContext *ctx, int *out_cx, int *out_cy);

/**
 * @brief Updates a projectile and applies bouncing physics on collision.
 * 
 * @param p Pointer to the projectile.
 * @param weapon Pointer to the weapon model (e.g. Grenade).
 * @param ctx Pointer to the GameContext.
 * @param check_collision Callback function to check for collisions.
 * @param restitution The bounciness factor (e.g. 0.6).
 * @param friction The horizontal friction factor when sliding (e.g. 0.95).
 */
void weapon_physics_bounce_update(Projectile *p, const void *weapon, struct GameContext *ctx, 
                                  WeaponCollisionFunc check_collision, double restitution, double friction);

#endif /* WEAPON_PHYSICS_UTILS_H */

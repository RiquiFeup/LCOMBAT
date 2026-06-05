#ifndef BAZOOKA_CONTROLLER_H
#define BAZOOKA_CONTROLLER_H

#include "../../game.h"
#include "bazooka.h"

/**
 * @brief Fires the bazooka towards a target coordinate.
 *
 * Calculates the direction vector from the start position to the target,
 * normalizes it, and spawns a new Bazooka projectile with BAZOOKA_SPEED.
 *
 * @param context Pointer to the game context.
 * @param start_x X coordinate where the missile spawns.
 * @param start_y Y coordinate where the missile spawns.
 * @param target_x X coordinate of the crosshair/target.
 * @param target_y Y coordinate of the crosshair/target.
 */
void bazooka_controller_fire(GameContext *context, int32_t start_x, int32_t start_y, int16_t target_x, int16_t target_y);

/**
 * @brief Ticks the bazooka projectile and handles collisions.
 *
 * Updates gravity physics. If the missile hits the terrain or water,
 * it is deactivated, terrain is destroyed, an explosion is spawned,
 * and nearby worms are damaged.
 *
 * @param context Pointer to the game context.
 * @param bazooka Pointer to the active Bazooka.
 */
void bazooka_controller_tick(GameContext *context, Bazooka *bazooka);
void bazooka_controller_fire_aimed(GameContext *context, int32_t start_x, int32_t start_y, double angle, int power);

/**
 * @brief Fires the bazooka from the active worm's facing-side muzzle.
 *
 * @param context Pointer to the game context.
 * @param active_worm Worm that is firing. NULL is accepted.
 * @param target_x X coordinate of the crosshair/target.
 * @param target_y Y coordinate of the crosshair/target.
 */
void bazooka_controller_fire_from_worm(GameContext *context, Worm *active_worm, int16_t target_x, int16_t target_y);

/**
 * @brief Fires an aimed bazooka shot from the active worm's facing-side muzzle.
 *
 * @param context Pointer to the game context.
 * @param active_worm Worm that is firing. NULL is accepted.
 * @param angle Shot angle in radians.
 * @param power Shot power percentage.
 */
void bazooka_controller_fire_aimed_from_worm(GameContext *context, Worm *active_worm, double angle, int power);

bool bazooka_controller_handle_aim(GameContext *context, Worm *active_worm, double *aim_angle, int *aim_power, bool *space_held);

#endif /* BAZOOKA_CONTROLLER_H */

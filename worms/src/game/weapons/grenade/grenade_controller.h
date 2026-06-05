#ifndef GRENADE_CONTROLLER_H
#define GRENADE_CONTROLLER_H

#include <stdint.h>
#include <stdbool.h>
#include "grenade.h"
#include "../../game.h"

/**
 * @brief Fires a grenade with aim parameters.
 * @param context Pointer to GameContext.
 * @param start_x Starting X coordinate.
 * @param start_y Starting Y coordinate.
 * @param angle Firing angle in radians.
 * @param power Firing power (0-100).
 */
void grenade_controller_fire_aimed(GameContext *context, int32_t start_x, int32_t start_y, double angle, int power);

/**
 * @brief Fires a grenade directly towards a target.
 * @param context Pointer to GameContext.
 * @param start_x Starting X coordinate.
 * @param start_y Starting Y coordinate.
 * @param target_x Target X coordinate.
 * @param target_y Target Y coordinate.
 */
void grenade_controller_fire(GameContext *context, int32_t start_x, int32_t start_y, int16_t target_x, int16_t target_y);

/**
 * @brief Updates the grenade state each tick, applying bouncing and explosion logic.
 * @param context Pointer to GameContext.
 * @param grenade Pointer to the active Grenade.
 */
void grenade_controller_tick(GameContext *context, Grenade *grenade);

/**
 * @brief Handles aiming controls for the grenade.
 * @param context Pointer to GameContext.
 * @param active_worm Pointer to the worm currently aiming.
 * @param aim_angle Pointer to current aim angle.
 * @param aim_power Pointer to current aim power.
 * @param space_held Pointer to space key state.
 * @return true if fired, false otherwise.
 */
bool grenade_controller_handle_aim(GameContext *context, Worm *active_worm, double *aim_angle, int *aim_power, bool *space_held);

#endif /* GRENADE_CONTROLLER_H */

#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdint.h>

#include "../engine/event/event_queue.h"
#include "cursor/cursor.h"
#include "worm/worm.h"
#include "projectile/projectile.h"
#include "weapons/bazooka/bazooka.h"
#include "explosion/explosion.h"
#include "weapons/grenade/grenade.h"
#include "water/water.h"

#define MAX_EXPLOSIONS 5

typedef struct GameContext GameContext;

GameContext *game_context_create(void);
void game_context_destroy(GameContext *context);

Explosion *game_context_get_explosion(const GameContext *context, int index);
void game_context_add_explosion(GameContext *context, Explosion *e);

const Water *game_context_get_water(const GameContext *context);

EventQueue *game_context_get_queue(GameContext *context);

Cursor *game_context_get_cursor(const GameContext *context);

Worm *game_context_get_worm(const GameContext *context, int index);

/**
 * @brief Gets the team whose turn is currently active.
 */
int game_context_get_current_team(const GameContext *context);

/**
 * @brief Gets the global worm index selected by the active team.
 */
int game_context_get_active_worm_index(const GameContext *context);

/**
 * @brief Gets the worm currently controlled by the active team.
 */
Worm *game_context_get_active_worm(const GameContext *context);

/**
 * @brief Gets the team that owns a global worm index.
 */
int game_context_get_worm_team(int worm_index);

/**
 * @brief Checks whether a team has at least one living worm.
 */
bool game_context_is_team_alive(const GameContext *context, int team);

/**
 * @brief Selects a living worm from the current team.
 */
int game_context_select_worm(GameContext *context, int worm_index);

/**
 * @brief Selects a living current-team worm containing a screen position.
 *
 * @param context Game context. NULL is rejected.
 * @param x Screen X coordinate. Negative values are rejected.
 * @param y Screen Y coordinate. Negative values are rejected.
 * @return 0 if a worm was selected, 1 otherwise.
 */
int game_context_select_worm_at_position(GameContext *context, int16_t x, int16_t y);

/**
 * @brief Advances to the next living team's turn and resets the timer.
 */
void game_context_next_team_turn(GameContext *context);

Projectile *game_context_get_projectile(const GameContext *context);
void game_context_set_projectile(GameContext *context, Projectile *projectile);

Bazooka *game_context_get_bazooka(const GameContext *context);
void game_context_set_bazooka(GameContext *context, Bazooka *bazooka);

/**
 * @brief Retrieves the active grenade from the game context.
 * @param context Pointer to the GameContext.
 * @return Pointer to the Grenade.
 */
Grenade *game_context_get_grenade(const GameContext *context);

/**
 * @brief Sets the active grenade in the game context.
 * @param context Pointer to the GameContext.
 * @param grenade Pointer to the Grenade.
 */
void game_context_set_grenade(GameContext *context, Grenade *grenade);

uint32_t game_context_ticks_left(const GameContext *context);
void game_context_tick(GameContext *context);
void game_context_reset_turn(GameContext *context);

void game_context_reset(GameContext *context);

#endif

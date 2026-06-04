#ifndef GAME_H
#define GAME_H

#include <stdint.h>

#include "../engine/event/event_queue.h"
#include "cursor/cursor.h"
#include "worm/worm.h"
#include "projectile/projectile.h"
#include "weapons/bazooka/bazooka.h"
#include "explosion/explosion.h"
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

int game_context_get_current_player(const GameContext *context);
void game_context_next_player(GameContext *context);

Projectile *game_context_get_projectile(const GameContext *context);
void game_context_set_projectile(GameContext *context, Projectile *projectile);

Bazooka *game_context_get_bazooka(const GameContext *context);
void game_context_set_bazooka(GameContext *context, Bazooka *bazooka);

uint32_t game_context_ticks_left(const GameContext *context);
void game_context_tick(GameContext *context);
void game_context_reset_turn(GameContext *context);

#endif

#include "game.h"

#include <stdlib.h>

#include "../config.h"

#define WORM0_START_X 150
#define WORM0_START_Y 400
#define WORM1_START_X 580
#define WORM1_START_Y 400

struct GameContext {
  EventQueue *queue;
  Worm       *worms[MAX_WORMS];
  int         current_player;
  Projectile *projectile;
  Explosion  *explosions[MAX_EXPLOSIONS];
  Water      *water;
  uint32_t    turn_ticks;
};

GameContext *game_context_create(void) {
  GameContext *context = malloc(sizeof(GameContext));

  context->queue          = event_queue_create(EVENT_QUEUE_CAPACITY);
  context->worms[0]       = worm_create(WORM0_START_X, WORM0_START_Y);
  context->worms[1]       = worm_create(WORM1_START_X, WORM1_START_Y);
  context->current_player = 0;
  context->projectile     = NULL;
  for (int i = 0; i < MAX_EXPLOSIONS; i++) {
    context->explosions[i] = NULL;
  }
  
  context->water          = water_create(WATER_LEVEL_Y);
  context->turn_ticks     = TURN_DURATION_TICKS;

  return context;
}

void game_context_destroy(GameContext *context) {
  event_queue_destroy(context->queue);
  worm_destroy(context->worms[0]);
  worm_destroy(context->worms[1]);
  projectile_destroy(context->projectile);
  for (int i = 0; i < MAX_EXPLOSIONS; i++) {
    explosion_destroy(context->explosions[i]);
  }
  water_destroy(context->water);
  free(context);
}

EventQueue *game_context_get_queue(GameContext *context) {
  return context->queue;
}

Worm *game_context_get_worm(const GameContext *context, int index){
  if (index < 0 || index >= MAX_WORMS) return NULL;
  return context->worms[index];
}

int game_context_get_current_player(const GameContext *context){
  return context->current_player;
}

Projectile *game_context_get_projectile(const GameContext *context){
  return context->projectile;
}

uint32_t game_context_ticks_left(const GameContext *context) {
  return context->turn_ticks;
}

Explosion *game_context_get_explosion(const GameContext *context, int index) {
  if (index < 0 || index >= MAX_EXPLOSIONS) return NULL;
  return context->explosions[index];
}

void game_context_add_explosion(GameContext *context, Explosion *e) {
  if (context == NULL || e == NULL) return;
  
  for (int i = 0; i < MAX_EXPLOSIONS; i++) {
    if (context->explosions[i] == NULL) {
      context->explosions[i] = e;
      return;
    } else if (!explosion_is_active(context->explosions[i])) {
      explosion_destroy(context->explosions[i]);
      context->explosions[i] = e;
      return;
    }
  }
  explosion_destroy(e);
}

const Water *game_context_get_water(const GameContext *context) {
  if (context == NULL) return NULL;
  return context->water;
}

void game_context_set_projectile(GameContext *context, Projectile *projectile) {
  projectile_destroy(context->projectile);
  context->projectile = projectile;
}

void game_context_tick(GameContext *context) {
  if (context->turn_ticks == 0) return;
  context->turn_ticks--;
}

void game_context_reset_turn(GameContext *context) {
  context->turn_ticks = TURN_DURATION_TICKS;
}

void game_context_next_player(GameContext *context) {
  context->current_player = (context->current_player + 1) % MAX_WORMS;
  game_context_reset_turn(context);
}

#include "game.h"

#include <stdlib.h>

#include "../config.h"

#define WORM0_START_X 150
#define WORM0_START_Y 400
#define WORM1_START_X 580
#define WORM1_START_Y 400

struct GameContext {
  EventQueue *queue;
  Cursor *cursor;
  Worm *worms[MAX_WORMS];
  int current_player;
  Projectile *projectile;
  Bazooka    *bazooka;
  Explosion  *explosions[MAX_EXPLOSIONS];
  Water      *water;
  uint32_t    turn_ticks;
};

static void init_worms(GameContext *context) {
  context->worms[0] = worm_create(WORM0_START_X, WORM0_START_Y);
  context->worms[1] = worm_create(WORM1_START_X, WORM1_START_Y);
  context->current_player = 0;
}

static void init_objects(GameContext *context) {
  context->projectile     = NULL;
  context->bazooka        = NULL;
  for (int i = 0; i < MAX_EXPLOSIONS; i++) {
    context->explosions[i] = NULL;
  }
}

GameContext *game_context_create(void) {
  GameContext *context = malloc(sizeof(GameContext));
  if (context == NULL) return NULL;

  context->queue = event_queue_create(EVENT_QUEUE_CAPACITY);
  context->cursor = cursor_create();
  init_worms(context);
  init_objects(context);
  context->water = water_create(WATER_LEVEL_Y);
  context->turn_ticks = TURN_DURATION_TICKS;

  if (context->queue == NULL || context->cursor == NULL ||
      context->worms[0] == NULL || context->worms[1] == NULL) {
    game_context_destroy(context);
    return NULL;
  }

  return context;
}

void game_context_destroy(GameContext *context) {
  if (context == NULL) return;
  event_queue_destroy(context->queue);
  cursor_destroy(context->cursor);
  worm_destroy(context->worms[0]);
  worm_destroy(context->worms[1]);
  projectile_destroy(context->projectile);
  bazooka_destroy(context->bazooka);
  for (int i = 0; i < MAX_EXPLOSIONS; i++) {
    explosion_destroy(context->explosions[i]);
  }
  water_destroy(context->water);
  free(context);
}

EventQueue *game_context_get_queue(GameContext *context) {
  if (context == NULL) return NULL;
  return context->queue;
}

Cursor *game_context_get_cursor(const GameContext *context) {
  if (context == NULL) return NULL;
  return context->cursor;
}

Worm *game_context_get_worm(const GameContext *context, int index){
  if (context == NULL) return NULL;
  if (index < 0 || index >= MAX_WORMS) return NULL;
  return context->worms[index];
}

int game_context_get_current_player(const GameContext *context){
  if (context == NULL) return 0;
  return context->current_player;
}

Projectile *game_context_get_projectile(const GameContext *context){
  if (context == NULL) return NULL;
  return context->projectile;
}

uint32_t game_context_ticks_left(const GameContext *context) {
  if (context == NULL) return 0;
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
  if (context == NULL) {
    projectile_destroy(projectile);
    return;
  }
  projectile_destroy(context->projectile);
  context->projectile = projectile;
}

Bazooka *game_context_get_bazooka(const GameContext *context) {
  if (context == NULL) return NULL;
  return context->bazooka;
}

void game_context_set_bazooka(GameContext *context, Bazooka *bazooka) {
  if (context == NULL) {
    bazooka_destroy(bazooka);
    return;
  }
  bazooka_destroy(context->bazooka);
  context->bazooka = bazooka;
}

void game_context_tick(GameContext *context) {
  if (context == NULL) return;
  if (context->turn_ticks == 0) return;
  context->turn_ticks--;
}

void game_context_reset_turn(GameContext *context) {
  if (context == NULL) return;
  context->turn_ticks = TURN_DURATION_TICKS;
}

void game_context_next_player(GameContext *context) {
  if (context == NULL) return;
  context->current_player = (context->current_player + 1) % MAX_WORMS;
  game_context_reset_turn(context);
}

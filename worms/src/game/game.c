#include "game.h"

#include <stdlib.h>

#include "../config.h"

#define WORM0_START_X 150
#define WORM0_START_Y 400
#define WORM1_START_X 580
#define WORM1_START_Y 400

struct GameContext {
  EventQueue *queue;
  Worm       *worms[2];
  int         current_player;
  Projectile *projectile;
  uint32_t    turn_ticks;
};

GameContext *game_context_create(void) {
  GameContext *context = malloc(sizeof(GameContext));

  context->queue          = event_queue_create(EVENT_QUEUE_CAPACITY);
  context->worms[0]       = worm_create(WORM0_START_X, WORM0_START_Y);
  context->worms[1]       = worm_create(WORM1_START_X, WORM1_START_Y);
  context->current_player = 0;
  context->projectile     = NULL;
  context->turn_ticks     = TURN_DURATION_TICKS;

  return context;
}

void game_context_destroy(GameContext *context) {
  event_queue_destroy(context->queue);
  worm_destroy(context->worms[0]);
  worm_destroy(context->worms[1]);
  projectile_destroy(context->projectile);
  free(context);
}

EventQueue *game_context_get_queue(GameContext *context) {
  return context->queue;
}

Worm *game_context_get_worm(GameContext *context, int index){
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

#ifndef GAME_H
#define GAME_H

#include "../engine/event/event_queue.h"

typedef struct GameContext GameContext;

GameContext *game_context_create(void);
void game_context_destroy(GameContext *context);
EventQueue *game_context_get_queue(GameContext *context);

#endif

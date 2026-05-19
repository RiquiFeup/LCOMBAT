#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include "game.h"

typedef enum {
    STATE_SPLASH,
    STATE_MENU,
    STATE_SETTINGS,
    STATE_GAME,
    STATE_AIM,
    STATE_FLIGHT,
    STATE_EXPLOSION,
    STATE_TURN_END,
    STATE_PAUSE,
    STATE_GAME_OVER,
} game_state_t;

void stateMachineRun(game_context_t *context);

#endif // STATE_MACHINE_H

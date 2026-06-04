#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include "../game.h"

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
    STATE_COUNT //para n ficar hardcoded o numero de estados
} GameState;

#include "../game_viewer.h"

void state_machine_run(GameContext *context, GameViewer *viewer);

#endif

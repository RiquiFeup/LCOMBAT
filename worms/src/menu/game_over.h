#ifndef GAME_OVER_H
#define GAME_OVER_H

#include <stdbool.h>

typedef enum {
    GAME_OVER_ACTION_NONE = 0,
    GAME_OVER_ACTION_QUIT,
} GameOverAction;

void game_over_draw(int winner_team);
GameOverAction game_over_update(bool confirm);

#endif /* GAME_OVER_H */

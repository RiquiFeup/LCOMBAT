#ifndef GAME_VIEWER_H
#define GAME_VIEWER_H

#include "game.h"

typedef struct GameViewer GameViewer;

GameViewer *game_viewer_create(void);
void game_viewer_destroy(GameViewer *gv);
void game_viewer_draw(GameViewer *gv, const GameContext *context);

#endif /* GAME_VIEWER_H */

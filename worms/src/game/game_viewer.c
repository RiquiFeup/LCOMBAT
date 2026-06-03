#include "game_viewer.h"

#include <stdlib.h>

#include "../config.h"
#include "../engine/graphics/renderer.h"
#include "../assets/assets.h"
#include "terrain/terrain_viewer.h"
#include "worm/worm_viewer.h"
#include "explosion/explosion_viewer.h"
#include "water/water_viewer.h"

struct GameViewer {
  WormViewer *worm_viewers[MAX_WORMS];
};

GameViewer *game_viewer_create(void) {
  GameViewer *gv = malloc(sizeof(GameViewer));
  if (gv == NULL) return NULL;

  for (int i = 0; i < MAX_WORMS; i++) {
    gv->worm_viewers[i] = worm_viewer_create();
  }

  return gv;
}

void game_viewer_destroy(GameViewer *gv) {
  if (gv == NULL) return;
  for (int i = 0; i < MAX_WORMS; i++) {
    worm_viewer_destroy(gv->worm_viewers[i]);
  }
  free(gv);
}

void game_viewer_draw(GameViewer *gv, const GameContext *context) {
  if (gv == NULL || context == NULL) return;

  renderer_clear();

  renderer_draw_sprite(assets_get_background(), 0, 0);
  terrain_viewer_draw();
  water_viewer_draw(game_context_get_water(context));

  for (int i = 0; i < MAX_WORMS; i++) {
    worm_viewer_draw(gv->worm_viewers[i], game_context_get_worm(context, i));
  }

  for (int i = 0; i < MAX_EXPLOSIONS; i++) {
    Explosion *e = game_context_get_explosion(context, i);
    if (e != NULL && explosion_is_active(e)) {
      explosion_viewer_draw(e);
    }
  }

  renderer_flip();
}

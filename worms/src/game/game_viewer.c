#include "game_viewer.h"
#include <stdlib.h>
#include "../engine/graphics/renderer.h"
#include "../engine/graphics/animated_sprite.h"
#include "../assets/assets.h"
#include "terrain/terrain_viewer.h"
#include "worm/worm_viewer.h"
#include "explosion/explosion_viewer.h"

struct GameViewer {
  WormViewer *worm_viewers[2];
};

GameViewer *game_viewer_create(void) {
  GameViewer *gv = malloc(sizeof(GameViewer));
  if (gv == NULL) return NULL;

  gv->worm_viewers[0] = worm_viewer_create();
  gv->worm_viewers[1] = worm_viewer_create();

  if (gv->worm_viewers[0] == NULL || gv->worm_viewers[1] == NULL) {
    game_viewer_destroy(gv);
    return NULL;
  }

  return gv;
}

void game_viewer_destroy(GameViewer *gv) {
  if (gv == NULL) return;
  worm_viewer_destroy(gv->worm_viewers[0]);
  worm_viewer_destroy(gv->worm_viewers[1]);
  free(gv);
}

void game_viewer_draw(GameViewer *gv, const GameContext *context) {
  if (gv == NULL || context == NULL) return;

  renderer_clear();

  renderer_draw_sprite(assets_get_background(), 0, 0);
  terrain_viewer_draw();
  renderer_draw_sprite(assets_get_water(), 0, 500);

  worm_viewer_draw(gv->worm_viewers[0], game_context_get_worm(context, 0));
  worm_viewer_draw(gv->worm_viewers[1], game_context_get_worm(context, 1));

  for (int i = 0; i < MAX_EXPLOSIONS; i++) {
    Explosion *e = game_context_get_explosion(context, i);
    if (e != NULL && explosion_is_active(e)) {
      explosion_viewer_draw(e);
    }
  }

  renderer_flip();
}

#include "game_viewer.h"
#include <stdlib.h>
#include "../engine/graphics/renderer.h"
#include "../engine/graphics/animated_sprite.h"
#include "../assets/assets.h"
#include "cursor/cursor.h"
#include "terrain/terrain_viewer.h"
#include "worm/worm_viewer.h"

struct GameViewer {
  WormViewer *worm_viewers[2];
  AnimatedSprite *anim_explosion;
  int explosion_x;
  int explosion_y;
  int explosion_active;
  Worm *test_worms[7];
  WormViewer *test_viewers[7];
};

GameViewer *game_viewer_create(void) {
  GameViewer *gv = malloc(sizeof(GameViewer));
  if (gv == NULL) return NULL;

  gv->worm_viewers[0] = NULL;
  gv->worm_viewers[1] = NULL;
  gv->anim_explosion = NULL;
  for (int i = 0; i < 7; i++) {
    gv->test_worms[i] = NULL;
    gv->test_viewers[i] = NULL;
  }

  gv->worm_viewers[0] = worm_viewer_create();
  gv->worm_viewers[1] = worm_viewer_create();
  gv->anim_explosion = animated_sprite_create(assets_get_explosion(), assets_get_explosion_count(), 5, false);
  gv->explosion_x = 0;
  gv->explosion_y = 0;
  gv->explosion_active = 0;

  if (gv->worm_viewers[0] == NULL || gv->worm_viewers[1] == NULL || gv->anim_explosion == NULL) {
    game_viewer_destroy(gv);
    return NULL;
  }

  int32_t start_x = 100;
  int32_t start_y = 100;
  
  gv->test_worms[0] = worm_create(start_x, start_y);
  worm_set_state(gv->test_worms[0], WORM_IDLE);
  worm_set_direction(gv->test_worms[0], WORM_DIR_LEFT);
  gv->test_viewers[0] = worm_viewer_create();

  gv->test_worms[1] = worm_create(start_x + 100, start_y);
  worm_set_state(gv->test_worms[1], WORM_IDLE);
  worm_set_direction(gv->test_worms[1], WORM_DIR_RIGHT);
  gv->test_viewers[1] = worm_viewer_create();

  gv->test_worms[2] = worm_create(start_x, start_y + 100);
  worm_set_state(gv->test_worms[2], WORM_WALK);
  worm_set_direction(gv->test_worms[2], WORM_DIR_LEFT);
  gv->test_viewers[2] = worm_viewer_create();

  gv->test_worms[3] = worm_create(start_x + 100, start_y + 100);
  worm_set_state(gv->test_worms[3], WORM_WALK);
  worm_set_direction(gv->test_worms[3], WORM_DIR_RIGHT);
  gv->test_viewers[3] = worm_viewer_create();

  gv->test_worms[4] = worm_create(start_x, start_y + 200);
  worm_set_state(gv->test_worms[4], WORM_JUMP);
  worm_set_direction(gv->test_worms[4], WORM_DIR_LEFT);
  gv->test_viewers[4] = worm_viewer_create();

  gv->test_worms[5] = worm_create(start_x + 100, start_y + 200);
  worm_set_state(gv->test_worms[5], WORM_JUMP);
  worm_set_direction(gv->test_worms[5], WORM_DIR_RIGHT);
  gv->test_viewers[5] = worm_viewer_create();

  gv->test_worms[6] = worm_create(start_x + 200, start_y + 100);
  worm_set_state(gv->test_worms[6], WORM_DEAD);
  gv->test_viewers[6] = worm_viewer_create();

  return gv;
}

void game_viewer_destroy(GameViewer *gv) {
  if (gv == NULL) return;
  worm_viewer_destroy(gv->worm_viewers[0]);
  worm_viewer_destroy(gv->worm_viewers[1]);
  animated_sprite_destroy(gv->anim_explosion);
  for (int i = 0; i < 7; i++) {
    worm_viewer_destroy(gv->test_viewers[i]);
    worm_destroy(gv->test_worms[i]);
  }
  free(gv);
}

void game_viewer_trigger_explosion(GameViewer *gv, int x, int y) {
  if (gv == NULL || gv->anim_explosion == NULL) return;
  gv->explosion_x = x;
  gv->explosion_y = y;
  gv->explosion_active = 1;
  animated_sprite_reset(gv->anim_explosion);
}

void game_viewer_draw(GameViewer *gv, const GameContext *context) {
  if (gv == NULL || context == NULL) return;

  renderer_clear();

  renderer_draw_sprite(assets_get_background(), 0, 0);
  terrain_viewer_draw();
  renderer_draw_sprite(assets_get_water(), 0, 500);

  worm_viewer_draw(gv->worm_viewers[0], game_context_get_worm(context, 0));
  worm_viewer_draw(gv->worm_viewers[1], game_context_get_worm(context, 1));

  for (int i = 0; i < 7; i++) {
    worm_viewer_draw(gv->test_viewers[i], gv->test_worms[i]);
  }

  if (gv->explosion_active && gv->anim_explosion && !animated_sprite_is_done(gv->anim_explosion)) {
    renderer_draw_sprite(animated_sprite_get_current_frame(gv->anim_explosion), gv->explosion_x - 30, gv->explosion_y - 30);
    animated_sprite_tick(gv->anim_explosion);
  }

  Cursor *cursor = game_context_get_cursor(context);
  renderer_draw_sprite(assets_get_cursor(), cursor_get_x(cursor), cursor_get_y(cursor));

  renderer_flip();
}

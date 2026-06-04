#include "game_viewer.h"

#include <stdlib.h>

#include "../config.h"
#include "../engine/graphics/renderer.h"
#include "../engine/graphics/animated_sprite.h"
#include "../assets/assets.h"
#include "cursor/cursor_viewer.h"
#include "terrain/terrain_viewer.h"
#include "worm/worm_viewer.h"
#include "explosion/explosion_viewer.h"
#include "water/water_viewer.h"

struct GameViewer {
  WormViewer *worm_viewers[MAX_WORMS];
  AnimatedSprite *anim_explosion;
  int explosion_x;
  int explosion_y;
  int explosion_active;
  Worm *test_worms[7];
  WormViewer *test_viewers[7];
  AnimatedSprite *test_bazooka_pull;
  AnimatedSprite *test_bazooka_retract;
  AnimatedSprite *test_grenade_pull;
  AnimatedSprite *test_grenade_retract;
  AnimatedSprite *test_fall;
};

GameViewer *game_viewer_create(void) {
  GameViewer *gv = malloc(sizeof(GameViewer));
  if (gv == NULL) return NULL;

  for (int i = 0; i < MAX_WORMS; i++) {
    gv->worm_viewers[i] = NULL;
  }
  gv->anim_explosion = NULL;
  for (int i = 0; i < 7; i++) {
    gv->test_worms[i] = NULL;
    gv->test_viewers[i] = NULL;
  }
  gv->test_bazooka_pull = NULL;
  gv->test_bazooka_retract = NULL;
  gv->test_grenade_pull = NULL;
  gv->test_grenade_retract = NULL;
  gv->test_fall = NULL;

  for (int i = 0; i < MAX_WORMS; i++) {
    gv->worm_viewers[i] = worm_viewer_create();
  }

  if (gv->worm_viewers[0] == NULL || gv->worm_viewers[1] == NULL) {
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

  gv->test_bazooka_pull = animated_sprite_create(assets_get_bazooka_pull_r(), assets_get_bazooka_pull_count(), 6, false);
  gv->test_bazooka_retract = animated_sprite_create(assets_get_bazooka_retract_r(), assets_get_bazooka_retract_count(), 6, false);
  gv->test_grenade_pull = animated_sprite_create(assets_get_grenade_pull_r(), assets_get_grenade_pull_count(), 6, false);
  gv->test_grenade_retract = animated_sprite_create(assets_get_grenade_retract_r(), assets_get_grenade_retract_count(), 6, false);
  gv->test_fall = animated_sprite_create(assets_get_fall_r(), assets_get_fall_count(), 10, true);

  return gv;
}

void game_viewer_destroy(GameViewer *gv) {
  if (gv == NULL) return;
  for (int i = 0; i < MAX_WORMS; i++) {
    worm_viewer_destroy(gv->worm_viewers[i]);
  }
  animated_sprite_destroy(gv->anim_explosion);
  for (int i = 0; i < 7; i++) {
    worm_viewer_destroy(gv->test_viewers[i]);
    worm_destroy(gv->test_worms[i]);
  }
  if (gv->test_bazooka_pull) animated_sprite_destroy(gv->test_bazooka_pull);
  if (gv->test_bazooka_retract) animated_sprite_destroy(gv->test_bazooka_retract);
  if (gv->test_grenade_pull) animated_sprite_destroy(gv->test_grenade_pull);
  if (gv->test_grenade_retract) animated_sprite_destroy(gv->test_grenade_retract);
  if (gv->test_fall) animated_sprite_destroy(gv->test_fall);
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

  for (int i = 0; i < 7; i++) {
    worm_viewer_draw(gv->test_viewers[i], gv->test_worms[i]);
  }

  // Draw the new arrow above the first worm
  if (gv->test_worms[0] != NULL) {
      int wx = worm_get_x(gv->test_worms[0]);
      int wy = worm_get_y(gv->test_worms[0]);
      renderer_draw_sprite(assets_get_arrow(), wx - 10, wy - 40);
  }

  if (gv->test_bazooka_pull) {
      renderer_draw_sprite(animated_sprite_get_current_frame(gv->test_bazooka_pull), 300, 100);
      animated_sprite_tick(gv->test_bazooka_pull);
  }
  if (gv->test_bazooka_retract) {
      renderer_draw_sprite(animated_sprite_get_current_frame(gv->test_bazooka_retract), 400, 100);
      animated_sprite_tick(gv->test_bazooka_retract);
  }
  if (gv->test_grenade_pull) {
      renderer_draw_sprite(animated_sprite_get_current_frame(gv->test_grenade_pull), 500, 100);
      animated_sprite_tick(gv->test_grenade_pull);
  }
  if (gv->test_grenade_retract) {
      renderer_draw_sprite(animated_sprite_get_current_frame(gv->test_grenade_retract), 500, 200);
      animated_sprite_tick(gv->test_grenade_retract);
  }
  if (gv->test_fall) {
      renderer_draw_sprite(animated_sprite_get_current_frame(gv->test_fall), 600, 100);
      animated_sprite_tick(gv->test_fall);
  }

  if (gv->explosion_active && gv->anim_explosion && !animated_sprite_is_done(gv->anim_explosion)) {
    renderer_draw_sprite(animated_sprite_get_current_frame(gv->anim_explosion), gv->explosion_x - 30, gv->explosion_y - 30);
    animated_sprite_tick(gv->anim_explosion);
  }

  cursor_viewer_draw(game_context_get_cursor(context));

  renderer_flip();
}

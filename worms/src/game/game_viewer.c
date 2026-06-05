#include "game_viewer.h"

#include <stdlib.h>
#include <math.h>

#include "../config.h"
#include "../engine/graphics/renderer.h"
#include "../engine/graphics/animated_sprite.h"
#include "../assets/assets.h"
#include "cursor/cursor_viewer.h"
#include "terrain/terrain_viewer.h"
#include "terrain/terrain.h"
#include "worm/worm_viewer.h"
#include "explosion/explosion_viewer.h"
#include "water/water_viewer.h"
#include "weapons/bazooka/bazooka_viewer.h"

struct GameViewer {
  WormViewer *worm_viewers[MAX_WORMS];
};

GameViewer *game_viewer_create(void) {
  GameViewer *gv = malloc(sizeof(GameViewer));
  if (gv == NULL) return NULL;

  for (int i = 0; i < MAX_WORMS; i++) {
    gv->worm_viewers[i] = worm_viewer_create();
  }

  if (gv->worm_viewers[0] == NULL || gv->worm_viewers[1] == NULL) {
    game_viewer_destroy(gv);
    return NULL;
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

static void draw_scene(GameViewer *gv, const GameContext *context) {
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

  int current_player = game_context_get_current_player(context);
  Worm *active_worm = game_context_get_worm(context, current_player);
  if (active_worm != NULL && worm_is_alive(active_worm)) {
    int wx = worm_get_x(active_worm);
    int wy = worm_get_y(active_worm);
    renderer_draw_sprite(assets_get_arrow(), wx, wy - 40);
  }

  Bazooka *active_bazooka = game_context_get_bazooka(context);
  if (active_bazooka != NULL) {
    bazooka_viewer_draw(active_bazooka);
  }

  cursor_viewer_draw(game_context_get_cursor(context));
}

void game_viewer_draw(GameViewer *gv, const GameContext *context) {
  if (gv == NULL || context == NULL) return;
  draw_scene(gv, context);
  renderer_flip();
}

void game_viewer_draw_aimed(GameViewer *gv, const GameContext *context, double aim_angle, int aim_power) {
  if (gv == NULL || context == NULL) return;

  draw_scene(gv, context);

  int current = game_context_get_current_player(context);
  Worm *worm = game_context_get_worm(context, current);
  if (worm != NULL) {
    int wx = worm_get_x(worm) + WORM_HITBOX_WIDTH / 2;
    int wy = worm_get_y(worm);

    for (int i = 10; i < 50; i += 4) {
      int px = wx + (int)(cos(aim_angle) * i);
      int py = wy + (int)(sin(aim_angle) * i);
      renderer_draw_rect(px, py, 2, 2, COLOR_WHITE);
    }

    if (aim_power > 0) {
      double speed = BAZOOKA_SPEED * aim_power / 100.0;
      double tx = wx, ty = wy;
      double tvx = cos(aim_angle) * speed;
      double tvy = sin(aim_angle) * speed;

      for (int step = 0; step < 240; step++) {
        tx += tvx;
        ty += tvy;
        tvy += PROJECTILE_GRAVITY;

        int ix = (int)tx, iy = (int)ty; // verificar limites da tela
        if (ix < 0 || ix >= SCREEN_W || iy >= SCREEN_H) break;
        if (iy >= 0 && terrain_collides(ix, iy)) break;

        if (iy >= 0 && step % 4 == 0) renderer_draw_rect(ix, iy, 3, 3, COLOR_WHITE);
      }

      int bx = wx - 20;
      int by = wy - 14;
      renderer_draw_rect(bx, by, 40, 6, COLOR_GREY);
      renderer_draw_rect(bx, by, 40 * aim_power / 100, 6, COLOR_LIME);
    }
  }

  renderer_flip();
}

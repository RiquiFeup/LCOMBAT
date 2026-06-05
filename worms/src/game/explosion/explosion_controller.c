#include "explosion_controller.h"
#include "../../config.h"
#include "../terrain/terrain.h"
#include <stddef.h>

static int32_t dist_sq(int32_t x1, int32_t y1, int32_t x2, int32_t y2) {
  int32_t dx = x2 - x1;
  int32_t dy = y2 - y1;
  return dx * dx + dy * dy;
}

Explosion* explosion_controller_spawn(GameContext *ctx, int32_t x, int32_t y, int radius, int max_damage) {
  if (ctx == NULL) return NULL;

  terrain_explode(x, y, radius);

  // Worm damage
  int32_t r_sq = radius * radius;
  for (int i = 0; i < MAX_WORMS; i++) {
    Worm *worm = game_context_get_worm(ctx, i);
    if (worm != NULL && worm_is_alive(worm)) {
      Hitbox hb = worm_get_damage_hitbox(worm);
      int32_t cx = hb.x + hb.width / 2;
      int32_t cy = hb.y + hb.height / 2;
      
      if (dist_sq(x, y, cx, cy) <= r_sq) {
        worm_take_damage(worm, max_damage);
      }
    }
  }

  Explosion *e = explosion_create(x, y, 30);
  if (e != NULL) {
    game_context_add_explosion(ctx, e);
  }
  return e;
}

void explosion_controller_tick_all(GameContext *ctx) {
  if (ctx == NULL) return;
  for (int i = 0; i < MAX_EXPLOSIONS; i++) {
    Explosion *e = game_context_get_explosion(ctx, i);
    if (e != NULL && explosion_is_active(e)) {
      explosion_advance_tick(e);
    }
  }
}

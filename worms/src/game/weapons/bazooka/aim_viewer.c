#include "aim_viewer.h"

#include <math.h>
#include <stddef.h>

#include "config.h"
#include "renderer.h"
#include "terrain.h"
#include "assets.h"
#include "sprite.h"

void aim_viewer_draw(const Worm *worm, double aim_angle, int aim_power) {
  if (worm == NULL) return;

  WormState ws = worm_get_state(worm);
  if (worm_get_weapon(worm) != WEAPON_BAZOOKA) return;
  if (ws != WORM_WEAPON_PULL && ws != WORM_WEAPON_HOLD && ws != WORM_WEAPON_RETRACT) return;

  int wx = worm_get_x(worm) + WORM_HITBOX_WIDTH / 2;
  int wy = worm_get_y(worm);

  Sprite *const *frames = assets_get_missile_angles();
  uint8_t count = assets_get_missile_angles_count();

  int index = ((int)(aim_angle * count / (2 * M_PI)) + count / 4 + count * 100) % count;

  const Sprite *frame = frames[index];

  int dir = (worm_get_direction(worm) == WORM_DIR_RIGHT) ? 1 : -1;
  int tx = wx + dir * BAZOOKA_MUZZLE_OFFSET_X;
  int ty = wy + BAZOOKA_MUZZLE_OFFSET_Y;
  renderer_draw_sprite(frame, tx - sprite_get_width(frame) / 2, ty - sprite_get_height(frame) / 2);

  if (aim_power <= 0) return;

  double speed = BAZOOKA_SPEED * aim_power / 100.0;
  double ptx = tx - MISSILE_SPRITE_SIZE / 2;
  double pty = ty - MISSILE_SPRITE_SIZE / 2;
  double tvx = cos(aim_angle) * speed;
  double tvy = sin(aim_angle) * speed;

  for (int step = 0; step < 20; step++) {
    ptx += tvx;
    pty += tvy;
    tvy += PROJECTILE_GRAVITY;

    int cx = (int)ptx + MISSILE_SPRITE_SIZE / 2;
    int cy = (int)pty + MISSILE_SPRITE_SIZE / 2;

    if (cx < 0 || cx >= SCREEN_W || cy >= SCREEN_H) break;
    if (cy >= 0 && terrain_collides(cx, cy)) break;

    if (cy >= 0 && step % 4 == 0) renderer_draw_rect(cx, cy, 3, 3, COLOR_WHITE);
  }

  int bx = wx - 20;
  int by = wy - 14;
  renderer_draw_rect(bx, by, 40, 6, COLOR_GREY);
  renderer_draw_rect(bx, by, 40 * aim_power / 100, 6, COLOR_LIME);
}

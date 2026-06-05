#include "aim_viewer.h"

#include <math.h>

#include "config.h"
#include "renderer.h"
#include "terrain.h"

void aim_viewer_draw(const Worm *worm, double aim_angle, int aim_power) {
  if (worm == NULL) return;

  int wx = worm_get_x(worm) + WORM_HITBOX_WIDTH / 2;
  int wy = worm_get_y(worm);

  for (int i = 10; i < 50; i += 4) {
    int px = wx + (int)(cos(aim_angle) * i);
    int py = wy + (int)(sin(aim_angle) * i);
    renderer_draw_rect(px, py, 2, 2, COLOR_WHITE);
  }

  if (aim_power <= 0) return;

  double speed = BAZOOKA_SPEED * aim_power / 100.0;
  double tx = wx, ty = wy;
  double tvx = cos(aim_angle) * speed;
  double tvy = sin(aim_angle) * speed;

  for (int step = 0; step < 240; step++) {
    tx += tvx;
    ty += tvy;
    tvy += PROJECTILE_GRAVITY;

    int ix = (int)tx, iy = (int)ty;
    if (ix < 0 || ix >= SCREEN_W || iy >= SCREEN_H) break;
    if (iy >= 0 && terrain_collides(ix, iy)) break;

    if (iy >= 0 && step % 4 == 0) renderer_draw_rect(ix, iy, 3, 3, COLOR_WHITE);
  }

  int bx = wx - 20;
  int by = wy - 14;
  renderer_draw_rect(bx, by, 40, 6, COLOR_GREY);
  renderer_draw_rect(bx, by, 40 * aim_power / 100, 6, COLOR_LIME);
}

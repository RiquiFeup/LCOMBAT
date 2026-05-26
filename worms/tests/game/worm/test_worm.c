#include <assert.h>
#include <stdbool.h>
#include <stddef.h>

#include "../../../src/config.h"
#include "../../../src/game/worm/worm.h"

static void test_worm_creation_and_hitbox(void) {
  Worm *worm = worm_create(20, 40);
  Hitbox hitbox;

  assert(worm != NULL);
  assert(worm_get_x(worm) == 20);
  assert(worm_get_y(worm) == 40);
  assert(worm_get_health(worm) == WORM_INITIAL_HEALTH);
  assert(worm_is_alive(worm) == true);

  hitbox = worm_get_hitbox(worm);
  assert(hitbox.x == 20);
  assert(hitbox.y == 40);
  assert(hitbox.width == WORM_HITBOX_WIDTH);
  assert(hitbox.height == WORM_HITBOX_HEIGHT);

  worm_destroy(worm);
}

static void test_worm_damage_and_death(void) {
  Worm *worm = worm_create(10, 20);
  Hitbox hitbox;

  assert(worm != NULL);

  worm_take_damage(worm, 25);
  assert(worm_get_health(worm) == WORM_INITIAL_HEALTH - 25);
  assert(worm_is_alive(worm) == true);

  worm_take_damage(worm, WORM_INITIAL_HEALTH);
  assert(worm_get_health(worm) == 0);
  assert(worm_is_alive(worm) == false);

  hitbox = worm_get_hitbox(worm);
  assert(hitbox_is_empty(&hitbox) == true);

  worm_destroy(worm);
}

int main(void) {
  test_worm_creation_and_hitbox();
  test_worm_damage_and_death();

  return 0;
}

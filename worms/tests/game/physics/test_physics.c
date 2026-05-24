#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "../../../src/config.h"
#include "../../../src/game/physics/hitbox.h"
#include "../../../src/game/physics/projectile.h"

static void test_hitbox_intersects(void) {
  Hitbox a = hitbox_create(10, 10, 20, 20);
  Hitbox b = hitbox_create(25, 25, 20, 20);
  Hitbox c = hitbox_create(30, 10, 20, 20);
  Hitbox empty = hitbox_create(15, 15, 0, 10);

  assert(hitbox_intersects(&a, &b) == true);

  /* Edge-touching rectangles are intentionally not considered intersecting. */
  assert(hitbox_intersects(&a, &c) == false);
  assert(hitbox_intersects(&a, &empty) == false);
}

static void test_hitbox_contains_point(void) {
  Hitbox h = hitbox_create(10, 10, 20, 20);

  assert(hitbox_contains_point(&h, 10, 10) == true);
  assert(hitbox_contains_point(&h, 29, 29) == true);

  assert(hitbox_contains_point(&h, 30, 30) == false);
  assert(hitbox_contains_point(&h, 9, 10) == false);
}

static void test_hitbox_helpers(void) {
  Hitbox h = hitbox_create(10, 10, 20, 20);
  Hitbox empty = hitbox_create(0, 0, 0, 0);

  hitbox_set_position(&h, 50, 60);
  assert(h.x == 50);
  assert(h.y == 60);
  assert(h.width == 20);
  assert(h.height == 20);

  assert(hitbox_is_empty(&h) == false);
  assert(hitbox_is_empty(&empty) == true);
  assert(hitbox_is_empty(NULL) == true);

  assert(hitbox_is_outside_bounds(&h, 800, 600) == false);
  hitbox_set_position(&h, 800, 60);
  assert(hitbox_is_outside_bounds(&h, 800, 600) == true);
  assert(hitbox_is_outside_bounds(NULL, 800, 600) == false);
}

static void test_projectile_movement(void) {
  Projectile *p = projectile_create(10, 20, 3, 4, 5, 5, 10);
  Hitbox h;

  assert(p != NULL);

  projectile_update(p, 800, 600);

  h = projectile_get_hitbox(p);
  assert(h.x == 13);
  assert(h.y == 24);
  assert(h.width == 5);
  assert(h.height == 5);

  projectile_destroy(p);
}

static void test_projectile_gravity_accelerates_downward(void) {
  Projectile *p = projectile_create(10, 100, 2, -10, 5, 5, 10);
  Hitbox h;

  assert(p != NULL);

  projectile_update(p, 800, 600);
  h = projectile_get_hitbox(p);
  assert(h.x == 12);
  assert(h.y == 90);

  projectile_update(p, 800, 600);
  h = projectile_get_hitbox(p);
  assert(h.x == 14);
  assert(h.y == 80 + PROJECTILE_GRAVITY);

  projectile_destroy(p);
}

static void test_inactive_projectile_does_not_move(void) {
  Projectile *p = projectile_create(10, 100, 2, 3, 5, 5, 10);
  Hitbox h;

  assert(p != NULL);

  projectile_deactivate(p);
  projectile_update(p, 800, 600);
  h = projectile_get_hitbox(p);
  assert(projectile_is_active(p) == false);
  assert(h.width == 0);
  assert(h.height == 0);

  projectile_destroy(p);
}

static void test_projectile_deactivates_out_of_bounds(void) {
  Projectile *p = projectile_create(798, 10, 3, 0, 5, 5, 10);
  Hitbox h;

  assert(p != NULL);

  projectile_update(p, 800, 600);

  assert(projectile_is_active(p) == false);

  h = projectile_get_hitbox(p);
  assert(h.width == 0);
  assert(h.height == 0);

  projectile_destroy(p);
}

static void test_projectile_above_screen_has_empty_hitbox(void) {
  Projectile *p = projectile_create(100, 0, 0, -10, 5, 5, 10);
  Hitbox h;

  assert(p != NULL);

  projectile_update(p, 800, 600);

  assert(projectile_is_active(p) == true);

  h = projectile_get_hitbox(p);
  assert(h.width == 0);
  assert(h.height == 0);

  projectile_destroy(p);
}

int main(void) {
  test_hitbox_intersects();
  test_hitbox_contains_point();
  test_hitbox_helpers();
  test_projectile_movement();
  test_projectile_gravity_accelerates_downward();
  test_inactive_projectile_does_not_move();
  test_projectile_deactivates_out_of_bounds();
  test_projectile_above_screen_has_empty_hitbox();

  return 0;
}

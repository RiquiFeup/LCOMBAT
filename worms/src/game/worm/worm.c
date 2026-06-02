#include "worm.h"

#include <stdlib.h>

#include "../../config.h"

struct Worm {
  int32_t x;
  int32_t y;
  int32_t vy;
  uint16_t health;
};

Worm *worm_create(int32_t x, int32_t y) {
  Worm *worm = (Worm *) malloc(sizeof(Worm));
  if (worm == NULL) return NULL;

  worm->x = x;
  worm->y = y;
  worm->vy = 0;
  worm->health = WORM_INITIAL_HEALTH;

  return worm;
}

void worm_destroy(Worm *worm) {
  if (worm == NULL) return;

  free(worm);
}

void worm_take_damage(Worm *worm, uint16_t damage) {
  if (worm == NULL || !worm_is_alive(worm)) return;

  if (damage >= worm->health) {
    worm->health = 0;
    return;
  }

  worm->health -= damage;
}

Hitbox worm_get_hitbox(const Worm *worm) {
  if (worm == NULL || !worm_is_alive(worm) ||
      worm->x < 0 || worm->y < 0 ||
      worm->x > UINT16_MAX || worm->y > UINT16_MAX) {
    return hitbox_create(0, 0, 0, 0);
  }

  return hitbox_create((uint16_t) worm->x,
                       (uint16_t) worm->y,
                       WORM_HITBOX_WIDTH,
                       WORM_HITBOX_HEIGHT);
}

int32_t worm_get_x(const Worm *worm) {
  return worm->x;
}

int32_t worm_get_y(const Worm *worm) {
  return worm->y;
}

uint16_t worm_get_health(const Worm *worm) {
  return worm->health;
}

bool worm_is_alive(const Worm *worm) {
  return worm->health > 0;
}

void worm_move(Worm *worm, int32_t dx) {
  if (worm == NULL || !worm_is_alive(worm)) return;

  worm->x += dx;
}

void worm_jump(Worm *worm) {
  if (worm == NULL || !worm_is_alive(worm)) return;

  worm->vy = -WORM_JUMP_SPEED;
}

void worm_update(Worm *worm) {
  if (worm == NULL || !worm_is_alive(worm)) return;

  worm->y += worm->vy;
  worm->vy += WORM_GRAVITY;
}

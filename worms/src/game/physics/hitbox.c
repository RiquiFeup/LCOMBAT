#include "game/physics/hitbox.h"

#include <stddef.h>

Hitbox hitbox_create(uint16_t x, uint16_t y, uint16_t width, uint16_t height) {
  Hitbox hitbox;

  hitbox.x = x;
  hitbox.y = y;
  hitbox.width = width;
  hitbox.height = height;

  return hitbox;
}

bool hitbox_intersects(const Hitbox *a, const Hitbox *b) {
  if (a == NULL || b == NULL) return false;

  return a->x < b->x + b->width &&
         a->x + a->width > b->x &&
         a->y < b->y + b->height &&
         a->y + a->height > b->y;
}

bool hitbox_contains_point(const Hitbox *hitbox, uint16_t x, uint16_t y) {
  if (hitbox == NULL) return false;

  return x >= hitbox->x &&
         x < hitbox->x + hitbox->width &&
         y >= hitbox->y &&
         y < hitbox->y + hitbox->height;
}

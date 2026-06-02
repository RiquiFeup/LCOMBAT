#include "worm_viewer.h"

#include <stdlib.h>

#include "../../config.h"
#include "../../assets/assets.h"
#include "../../engine/graphics/animated_sprite.h"
#include "../../engine/graphics/renderer.h"

struct WormViewer {
  AnimatedSprite *idle;
  AnimatedSprite *walk_left;
  AnimatedSprite *walk_right;
  AnimatedSprite *jump_left;
  AnimatedSprite *jump_right;
  AnimatedSprite *die;
  WormViewState state;
};

static AnimatedSprite *worm_viewer_animation_for_state(WormViewer *viewer,
                                                       WormViewState state) {
  if (viewer == NULL) return NULL;

  switch (state) {
    case WORM_VIEW_WALK_LEFT:
      return viewer->walk_left;
    case WORM_VIEW_WALK_RIGHT:
      return viewer->walk_right;
    case WORM_VIEW_JUMP_LEFT:
      return viewer->jump_left;
    case WORM_VIEW_JUMP_RIGHT:
      return viewer->jump_right;
    case WORM_VIEW_DIE:
      return viewer->die;
    case WORM_VIEW_IDLE:
    default:
      return viewer->idle;
  }
}

WormViewer *worm_viewer_create(void) {
  WormViewer *viewer = (WormViewer *) malloc(sizeof(WormViewer));
  if (viewer == NULL) return NULL;

  viewer->idle = animated_sprite_create(assets_get_idle1(),
                                        assets_get_idle1_count(),
                                        WORM_ANIMATION_TICKS_PER_FRAME,
                                        true);
  viewer->walk_left = animated_sprite_create(assets_get_walk_l(),
                                             assets_get_walk_count(),
                                             WORM_ANIMATION_TICKS_PER_FRAME,
                                             true);
  viewer->walk_right = animated_sprite_create(assets_get_walk_r(),
                                              assets_get_walk_count(),
                                              WORM_ANIMATION_TICKS_PER_FRAME,
                                              true);
  viewer->jump_left = animated_sprite_create(assets_get_jump_l(),
                                             assets_get_jump_count(),
                                             WORM_ANIMATION_TICKS_PER_FRAME,
                                             true);
  viewer->jump_right = animated_sprite_create(assets_get_jump_r(),
                                              assets_get_jump_count(),
                                              WORM_ANIMATION_TICKS_PER_FRAME,
                                              true);
  viewer->die = animated_sprite_create(assets_get_die(),
                                       assets_get_die_count(),
                                       WORM_ANIMATION_TICKS_PER_FRAME,
                                       false);
  viewer->state = WORM_VIEW_IDLE;

  if (viewer->idle == NULL ||
      viewer->walk_left == NULL ||
      viewer->walk_right == NULL ||
      viewer->jump_left == NULL ||
      viewer->jump_right == NULL ||
      viewer->die == NULL) {
    worm_viewer_destroy(viewer);
    return NULL;
  }

  return viewer;
}

void worm_viewer_destroy(WormViewer *viewer) {
  if (viewer == NULL) return;

  animated_sprite_destroy(viewer->idle);
  animated_sprite_destroy(viewer->walk_left);
  animated_sprite_destroy(viewer->walk_right);
  animated_sprite_destroy(viewer->jump_left);
  animated_sprite_destroy(viewer->jump_right);
  animated_sprite_destroy(viewer->die);
  free(viewer);
}

void worm_viewer_set_state(WormViewer *viewer, WormViewState state) {
  if (viewer == NULL) return;

  viewer->state = state;
}

int worm_viewer_draw(WormViewer *viewer, const Worm *worm) {
  AnimatedSprite *animation;
  const Sprite *frame;

  if (viewer == NULL || worm == NULL) return 1;

  animation = worm_viewer_animation_for_state(
      viewer,
      worm_is_alive(worm) ? viewer->state : WORM_VIEW_DIE);
  frame = animated_sprite_get_current_frame(animation);

  return renderer_draw_sprite(frame, worm_get_x(worm), worm_get_y(worm));
}

void worm_viewer_tick(WormViewer *viewer) {
  if (viewer == NULL) return;

  animated_sprite_tick(viewer->idle);
  animated_sprite_tick(viewer->walk_left);
  animated_sprite_tick(viewer->walk_right);
  animated_sprite_tick(viewer->jump_left);
  animated_sprite_tick(viewer->jump_right);
  animated_sprite_tick(viewer->die);
}

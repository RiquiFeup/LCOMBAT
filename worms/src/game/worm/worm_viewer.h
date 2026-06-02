#ifndef WORM_VIEWER_H
#define WORM_VIEWER_H

#include "worm.h"

typedef struct WormViewer WormViewer;

/**
 * @brief Visual animation state used to draw a worm.
 */
typedef enum {
  WORM_VIEW_IDLE,
  WORM_VIEW_WALK_LEFT,
  WORM_VIEW_WALK_RIGHT,
  WORM_VIEW_JUMP_LEFT,
  WORM_VIEW_JUMP_RIGHT,
  WORM_VIEW_DIE
} WormViewState;

/**
 * @brief Creates a viewer with the worm animations loaded from assets.
 * @return Pointer to the viewer, or NULL on allocation failure.
 */
WormViewer *worm_viewer_create(void);

/**
 * @brief Frees a worm viewer.
 * @param viewer Viewer to destroy. NULL is accepted.
 */
void worm_viewer_destroy(WormViewer *viewer);

/**
 * @brief Selects which animation should be used for living worms.
 * @param viewer Viewer to update. NULL is accepted.
 * @param state Animation state to use.
 */
void worm_viewer_set_state(WormViewer *viewer, WormViewState state);

/**
 * @brief Draws a worm at its model position.
 * @param viewer Viewer with loaded animations.
 * @param worm Worm model to draw.
 * @return 0 on success, 1 on invalid input or renderer failure.
 */
int worm_viewer_draw(WormViewer *viewer, const Worm *worm);

/**
 * @brief Advances loaded worm animations by one tick.
 * @param viewer Viewer to update. NULL is accepted.
 */
void worm_viewer_tick(WormViewer *viewer);

#endif /* WORM_VIEWER_H */

#ifndef WORM_VIEW_H
#define WORM_VIEW_H

#include "worm.h"

/**
 * @brief Opaque visual representation of a Worm.
 *
 * Manages all AnimatedSprites for one worm (idle variations, walk,
 * jump, die) and selects the correct animation based on the Worm
 * model's state and direction.  Follows MVC: the View reads the
 * Model via const getters and delegates drawing to the renderer.
 */
typedef struct WormView WormView;

/**
 * @brief Creates a WormView, building AnimatedSprites from the
 *        globally loaded assets.
 *
 * Must be called AFTER assets_init().
 *
 * @return Pointer to the new WormView, or NULL on allocation failure.
 */
WormView *worm_view_create(void);

/**
 * @brief Frees the WormView and all its AnimatedSprite instances.
 *        The underlying Sprite pixel data (owned by assets) is NOT freed.
 * @param wv WormView to destroy.  NULL is accepted (no-op).
 */
void worm_view_destroy(WormView *wv);

/**
 * @brief Advances the animation by one tick and draws the correct
 *        frame at the worm's current position.
 *
 * Reads state, direction and position from the Worm model (const).
 * When an idle animation finishes, a new random idle is selected.
 *
 * @param wv   WormView to update and draw.  NULL is accepted (no-op).
 * @param worm Worm model to read from.  NULL is accepted (no-op).
 */
void worm_view_draw(WormView *wv, const Worm *worm);

#endif /* WORM_VIEW_H */

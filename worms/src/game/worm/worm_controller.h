#ifndef WORM_CONTROLLER_H
#define WORM_CONTROLLER_H

#include "worm.h"

/**
 * @brief Reads all currently pressed keys and applies the resulting movement
 *        commands to the worm. Safe to call every game tick.
 *
 * Checks KEY_LEFT, KEY_RIGHT and KEY_SPACE independently, so combinations
 * such as LEFT + SPACE (walk and jump) are handled correctly.
 *
 * @param worm Target worm. NULL is accepted (worm model guards its operations).
 */
void worm_controller_apply_keys(Worm *worm);

#endif /* WORM_CONTROLLER_H */

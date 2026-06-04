#include "worm_controller.h"
#include "../../engine/input/input.h"
#include "../../config.h"

void worm_controller_apply_keys(Worm *worm) {
    if (input_is_key_pressed(KEY_LEFT)) {
        worm_set_vx(worm, -WORM_MOVE_SPEED);
    }
    else if (input_is_key_pressed(KEY_RIGHT)) {
        worm_set_vx(worm, WORM_MOVE_SPEED);
    }
    else {
        worm_set_vx(worm, 0);
    }

    if (input_is_key_pressed(KEY_SPACE)) worm_jump(worm);
}

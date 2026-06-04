#include "worm_controller.h"
#include "../../engine/input/input.h"
#include "../../config.h"

typedef enum {
    WORM_COMMAND_NONE,
    WORM_COMMAND_MOVE_LEFT,
    WORM_COMMAND_MOVE_RIGHT,
    WORM_COMMAND_JUMP
} WormCommand;

static void apply_command(Worm *worm, WormCommand command) {
    switch (command) {
        case WORM_COMMAND_MOVE_LEFT:  worm_move(worm, -WORM_MOVE_SPEED); break;
        case WORM_COMMAND_MOVE_RIGHT: worm_move(worm,  WORM_MOVE_SPEED); break;
        case WORM_COMMAND_JUMP:       worm_jump(worm);                    break;
        case WORM_COMMAND_NONE:                                            break;
    }
}

void worm_controller_apply_command(Worm *worm, WormCommand command) {
  switch (command) {
    case WORM_COMMAND_MOVE_LEFT:
      worm_set_vx(worm, -WORM_MOVE_SPEED);
      break;

    case WORM_COMMAND_MOVE_RIGHT:
      worm_set_vx(worm, WORM_MOVE_SPEED);
      break;

    case WORM_COMMAND_JUMP:
      worm_jump(worm);
      break;

    case WORM_COMMAND_NONE:
      worm_set_vx(worm, 0);
      break;
  }
}
void worm_controller_apply_keys(Worm *worm) {
    if (input_is_key_pressed(KEY_LEFT))  apply_command(worm, WORM_COMMAND_MOVE_LEFT);
    if (input_is_key_pressed(KEY_RIGHT)) apply_command(worm, WORM_COMMAND_MOVE_RIGHT);
    if (input_is_key_pressed(KEY_SPACE)) apply_command(worm, WORM_COMMAND_JUMP);
}

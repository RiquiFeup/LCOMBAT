#include "worm_controller.h"
#include "../../config.h"

WormCommand worm_controller_command_from_key(InputKey key) {
  switch (key) {
    case KEY_LEFT:
      return WORM_COMMAND_MOVE_LEFT;
    case KEY_RIGHT:
      return WORM_COMMAND_MOVE_RIGHT;
    case KEY_SPACE:
      return WORM_COMMAND_JUMP;
    default:
      return WORM_COMMAND_NONE;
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

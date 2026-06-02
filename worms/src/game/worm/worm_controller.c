#include "worm_controller.h"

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

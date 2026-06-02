#include <assert.h>

#include "../../../src/game/worm/worm_controller.h"

static void test_movement_commands(void) {
  assert(worm_controller_command_from_key(KEY_LEFT) == WORM_COMMAND_MOVE_LEFT);
  assert(worm_controller_command_from_key(KEY_RIGHT) == WORM_COMMAND_MOVE_RIGHT);
  assert(worm_controller_command_from_key(KEY_SPACE) == WORM_COMMAND_JUMP);
}

static void test_unrelated_keys_have_no_command(void) {
  assert(worm_controller_command_from_key(KEY_NONE) == WORM_COMMAND_NONE);
  assert(worm_controller_command_from_key(KEY_ESC) == WORM_COMMAND_NONE);
  assert(worm_controller_command_from_key(KEY_ENTER) == WORM_COMMAND_NONE);
}

int main(void) {
  test_movement_commands();
  test_unrelated_keys_have_no_command();

  return 0;
}

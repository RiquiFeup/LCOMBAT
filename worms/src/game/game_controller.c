#include "game_controller.h"
#include "cursor/cursor_controller.h"
#include "physics/physics_controller.h"
#include "worm/worm_controller.h"
#include "explosion/explosion_controller.h"
#include "water/water_controller.h"
#include "weapons/bazooka/bazooka_controller.h"
#include <stddef.h>

void game_controller_handle_event(GameContext *context, const GameEvent *event) {
  if (context == NULL || event == NULL) return;

  cursor_controller_handle_event(game_context_get_cursor(context), event);

  int current_player = game_context_get_current_player(context);
  Worm *active_worm = game_context_get_worm(context, current_player);

  if (event->type == EVENT_KEY_DOWN && active_worm != NULL) {
    worm_controller_apply_command(active_worm,
                                  worm_controller_command_from_key((InputKey) event->data.key));
  }
  else if (event->type == EVENT_KEY_UP && active_worm != NULL) {
    worm_controller_apply_command(active_worm, WORM_COMMAND_NONE);
  }
  else if (event->type == EVENT_TICK) {
    game_context_tick(context);
    
    physics_update_worm(game_context_get_worm(context, 0));
    physics_update_worm(game_context_get_worm(context, 1));
    
    explosion_controller_tick_all(context);
    water_controller_tick(game_context_get_water(context), context);
    bazooka_controller_tick(context, game_context_get_bazooka(context));
  } else if (event->type == EVENT_MOUSE_BTN) {
      if (event->data.mouse.lb) {
        int current_player = game_context_get_current_player(context);
        Worm *active_worm = game_context_get_worm(context, current_player);
        if (active_worm && worm_get_state(active_worm) == WORM_WEAPON_PULL) {
            bazooka_controller_fire(context, worm_get_x(active_worm), worm_get_y(active_worm), 
                                    event->data.mouse.x, event->data.mouse.y);
        }
      }
  }
}

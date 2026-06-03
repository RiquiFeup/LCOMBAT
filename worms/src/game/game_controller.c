#include "game_controller.h"
#include "cursor/cursor_controller.h"
#include "worm/worm_controller.h"
#include <stddef.h>

void game_controller_handle_event(GameContext *context, const GameEvent *event) {
  if (context == NULL || event == NULL) return;

  cursor_controller_handle_event(game_context_get_cursor(context), event);

  if (event->type == EVENT_TICK) {
    game_context_tick(context);
    
    worm_update(game_context_get_worm(context, 0));
    worm_update(game_context_get_worm(context, 1));
  }

  int current_player = game_context_get_current_player(context);
  Worm *active_worm = game_context_get_worm(context, current_player);
  
  if (active_worm != NULL) {
    // We would call worm_controller_handle_event here once it's fully implemented
    // For now, it's just a stub structure to show MVC architecture
  }
}

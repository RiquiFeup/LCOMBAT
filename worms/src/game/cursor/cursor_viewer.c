#include "cursor_viewer.h"

#include <stddef.h>

#include "../../assets/assets.h"
#include "../../engine/graphics/renderer.h"
#include "../../engine/input/input.h"

void cursor_viewer_draw(const Cursor *cursor) {
  if (cursor == NULL) return;

  renderer_draw_sprite(assets_get_cursor(), input_get_mouse_x(), input_get_mouse_y());
}

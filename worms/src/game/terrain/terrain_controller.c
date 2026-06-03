#include "terrain_controller.h"

void terrain_controller_handle_explosion(int cx, int cy, int radius) {
    terrain_explode(cx, cy, radius);
}

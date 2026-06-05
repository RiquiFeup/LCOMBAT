#include "terrain_viewer.h"

#include "terrain.h"
#include "../../config.h"
#include "../../engine/graphics/renderer.h"
#include "../../assets/assets.h"

void terrain_viewer_draw(void) {
    renderer_draw_textured_terrain(assets_get_terrain(), assets_get_terrain_dirt(), 0, 0,
                                   terrain_get_map(), TERRAIN_WIDTH, TERRAIN_HEIGHT);
}

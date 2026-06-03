#ifndef TERRAIN_VIEWER_H
#define TERRAIN_VIEWER_H

/**
 * @brief Draws the terrain using the renderer and the terrain model's map.
 *
 * Reads the collision map via terrain_get_map() and uses the terrain
 * sprite asset to render only solid pixels.
 */
void terrain_viewer_draw(void);

#endif /* TERRAIN_VIEWER_H */

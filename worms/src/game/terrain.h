#ifndef TERRAIN_H
#define TERRAIN_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Initializes the terrain map.
 * 
 * @return 0 on success, non-zero otherwise.
 */
int terrain_init(void);

/**
 * @brief Cleans up terrain resources.
 */
void terrain_cleanup(void);

/**
 * @brief Checks if a given coordinate is solid terrain.
 * 
 * @param x X coordinate.
 * @param y Y coordinate.
 * @return true if collision occurs, false otherwise.
 */
bool terrain_collides(int x, int y);

/**
 * @brief Creates an explosion hole in the terrain.
 * 
 * @param cx X coordinate of the explosion center.
 * @param cy Y coordinate of the explosion center.
 * @param radius Radius of the explosion in pixels.
 */
void terrain_explode(int cx, int cy, int radius);

/**
 * @brief Draws the terrain using the renderer.
 */
void terrain_draw(void);

#endif /* TERRAIN_H */

#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

int (util_get_LSB)(uint16_t val, uint8_t *lsb);
int (util_get_MSB)(uint16_t val, uint8_t *msb);
int (util_sys_inb)(int port, uint8_t *value);

/**
 * @brief Checks if a 1D coordinate is out of bounds
 */
static inline int is_out_of_bounds(int val, int max_val) {
    return (val < 0 || val >= max_val);
}

/**
 * @brief Checks if a 2D point is out of screen bounds
 */
static inline int is_point_out_of_bounds(int x, int y, int max_w, int max_h) {
    return (x < 0 || x >= max_w || y < 0 || y >= max_h);
}

#endif // UTILS_H

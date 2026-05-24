#ifndef VIDEO_H
#define VIDEO_H

#include <lcom/lcf.h>
#include <stdint.h>

/**
 * @brief Sets the VBE graphic mode using BIOS interruption.
 * @param mode VBE mode to set (e.g. 0x115 = 800x600 direct color)
 * @return 0 on success, 1 otherwise
 */
int (set_graphic_mode)(uint16_t mode);

/**
 * @brief Returns to Minix text mode.
 * Must be called before the program ends.
 * @return 0 on success, 1 otherwise
 */
int (video_exit)();

/**
 * @brief Maps TWO pages of VRAM for page flipping.
 *
 * Allocates 2 * XRes * YRes * bytes_per_pixel of physical memory.
 * Page 0 is initially displayed; page 1 is the first draw target.
 *
 * @param mode VBE mode whose info determines resolution and bpp
 * @return 0 on success, 1 otherwise
 */
int (map_vram)(uint16_t mode);

/**
 * @brief Flips the displayed page using VBE Function 07h.
 *
 * Makes the currently drawn-into page visible, then switches the
 * draw target to the other (now hidden) page.
 * Call this once per frame after all drawing is done.
 *
 * @return 0 on success, 1 otherwise
 */
int (flip_page)();

/**
 * @brief Returns a pointer to the hidden (draw) page in VRAM.
 * All drawing must go here; never write directly to the other page.
 */
uint8_t* (video_get_draw_buffer)();

/** Screen dimension getters */
uint16_t (get_h_res)();
uint16_t (get_v_res)();
unsigned (get_bytes_per_pixel)();
unsigned (get_bits_per_pixel)();
unsigned (get_bytes_per_scanline)();

/**
 * @brief Draws a single pixel into the draw buffer.
 * @return 0 on success, 1 if out of bounds
 */
int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);

/**
 * @brief Draws a horizontal line of pixels into the draw buffer.
 */
int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);

/**
 * @brief Draws a filled rectangle into the draw buffer.
 */
int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);

#endif /* VIDEO_H */

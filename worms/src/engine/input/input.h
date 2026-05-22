#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Logical actions exposed to the menu and game layers.
 * Abstracts physical scancodes and mouse packets into game-level events.
 */
typedef enum {
    KEY_NONE = 0,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_ENTER,
    KEY_SPACE,
    KEY_ESC,
} InputKey;

/**
 * @brief Subscribes keyboard and mouse interrupts and initialises internal state.
 * Mouse cursor starts at screen centre. Must be called after map_vram().
 *
 * @param kbd_bit   Receives the keyboard IRQ bitmask for the event loop.
 * @param mouse_bit Receives the mouse IRQ bitmask for the event loop.
 * @return 0 on success, non-zero on failure.
 */
int input_init(uint8_t *kbd_bit, uint8_t *mouse_bit);

/**
 * @brief Unsubscribes keyboard and mouse interrupts.
 */
void input_cleanup(void);

/**
 * @brief Processes a keyboard interrupt. Call when the keyboard IRQ fires.
 */
void input_handle_keyboard(void);

/**
 * @brief Processes a mouse interrupt. Call when the mouse IRQ fires.
 */
void input_handle_mouse(void);

/**
 * @brief Returns the last key pressed. Returns KEY_NONE if no key is held.
 * Resets to KEY_NONE when the key is released.
 */
InputKey input_get_last_key(void);

/**
 * @brief Returns the current mouse X coordinate, clamped to [0, screen_width-1].
 */
int16_t input_get_mouse_x(void);

/**
 * @brief Returns the current mouse Y coordinate, clamped to [0, screen_height-1].
 */
int16_t input_get_mouse_y(void);

/**
 * @brief Returns true if the left mouse button is currently pressed.
 */
bool input_is_mouse_lb(void);

/**
 * @brief Returns true if the right mouse button is currently pressed.
 */
bool input_is_mouse_rb(void);

#endif /* INPUT_H */

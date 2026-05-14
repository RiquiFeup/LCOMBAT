#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>
#include <stdbool.h>

uint8_t (kbc_get_scancode)();
bool (kbc_get_error)();

int (kbd_subscribe_int)(uint8_t *bit_no);
int (kbd_unsubscribe_int)();

void (kbc_ih)();
int (kbc_read_scancode_poll)();
int (kbc_restore_keyboard)();
bool (kbc_process_scancode)(bool *is_two_bytes, uint8_t *size, uint8_t bytes[], bool *make, bool *is_esc_pressed);

#endif // KEYBOARD_H

#ifndef _LCOM_KBC_H_
#define _LCOM_KBC_H_

#include <minix/sysutil.h>
#include <lcom/lcf.h>
#include <stdint.h>
#include <stdbool.h>

int (kbd_subscribe_int)(uint8_t *bit_no);
int (kbd_unsubscribe_int)();
void (kbc_ih)();

uint8_t (kbc_get_scancode)();
bool (kbc_get_error)();

int (kbc_read_scancode_poll)();
int (kbc_write_command)(uint8_t port, uint8_t command_byte);
int (kbc_restore_keyboard)();

#endif /* _LCOM_KBC_H_ */

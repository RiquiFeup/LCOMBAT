#ifndef _LCOM_KBC_H_
#define _LCOM_KBC_H_

#include <minix/sysutil.h>
#include <lcom/lcf.h>

int (kbd_subscribe_int)(uint8_t *bit_no);

int (kbd_unsubscribe_int)();

void (kbc_ih)();

uint8_t (kbc_get_scancode)();

bool (kbc_get_error)();

#endif /* _LCOM_KBC_H_ */

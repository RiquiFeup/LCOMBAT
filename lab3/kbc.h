#ifndef _LCOM_KBC_H_
#define _LCOM_KBC_H_

#include <minix/sysutil.h>
#include <lcom/lcf.h>
#include <stdint.h>
#include <stdbool.h>

//função que subscreve as interrupções do teclado
int (kbd_subscribe_int)(uint8_t *bit_no);
//função que desinscreve as interrupções do teclado
int (kbd_unsubscribe_int)();
//função que trata da interrupção do teclado
void (kbc_ih)();

//função que retorna o scancode
uint8_t (kbc_get_scancode)();
//função que retorna se houve erro
bool (kbc_get_error)();

//função que processa o scancode
bool (kbc_process_scancode)(bool *is_two_bytes, uint8_t *size, uint8_t bytes[], bool *make, bool *is_esc_pressed);

//função que lê o scancode em modo polling
int (kbc_read_scancode_poll)();
//função que escreve um comando no teclado
int (kbc_write_command)(uint8_t port, uint8_t command_byte);
//função que restaura o teclado
int (kbc_restore_keyboard)();

#endif /* _LCOM_KBC_H_ */

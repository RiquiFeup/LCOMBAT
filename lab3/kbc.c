#include <lcom/lcf.h>
#include <lcom/timer.h>
#include <stdint.h>
#include "kbc.h"


static int kbd_hook_id = 1;      
static uint8_t scancode = 0;
static bool has_error = false;


// Os Getters
uint8_t (kbc_get_scancode)() {
  return scancode;
}

bool (kbc_get_error)() {
  return has_error;
}

int (kbd_subscribe_int)(uint8_t *bit_no) {
  // Guarda o kbd_hook_id no ponteiro *bit_no
  *bit_no = kbd_hook_id;
  // Chama sys_irqsetpolicy com o IRQ 1 e a política IRQ_REENABLE | IRQ_EXCLUSIVE
  if((sys_irqsetpolicy(1, IRQ_REENABLE | IRQ_EXCLUSIVE, &kbd_hook_id) != 0)) return 1;
  return 0; 
}

int (kbd_unsubscribe_int)() {
  // Chama sys_irqrmpolicy usando o kbd_hook_id
  if((sys_irqrmpolicy(&kbd_hook_id) != 0)) return 1;
  return 0; 
}

void (kbc_ih)() {

  //Faz reset à variável has_error
  has_error=false;

  // Lê a porta 0x64 (Status Register) usando util_sys_inb
  uint8_t status = 0;
  if (util_sys_inb(0x64, &status) != 0) return;

  // Verifica Parity (Bit 7) e Timeout (Bit 6)
  if ((status & BIT(7)) != 0 || (status & BIT(6)) != 0) {
    has_error = true;
  }
  
  //Se o Output Buffer estiver cheio (Bit 0 a 1), lê o scancode mesmo havendo erro
  if ((status & BIT(0)) != 0) {
    util_sys_inb(0x60, &scancode);
  }
}


#include "kbc.h"
#include "i8042.h"
#include <stdbool.h>

static int kbd_hook_id = 1;      
static uint8_t scancode = 0;     
static bool has_error = false;   

//função que retorna o scancode
uint8_t (kbc_get_scancode)() { return scancode; }
//função que retorna se houve erro
bool (kbc_get_error)() { return has_error; }

//função que processa o scancode
bool (kbc_process_scancode)(bool *is_two_bytes, uint8_t *size, uint8_t bytes[], bool *make, bool *is_esc_pressed) {
  //verifica se o scancode é de dois bytes
  if (scancode == TWO_BYTE_SCANCODE) {
    *is_two_bytes = true;
    bytes[0] = scancode;
    return false;
  } else {
    //verifica se o scancode é de dois bytes
    if (*is_two_bytes) {
      bytes[1] = scancode;
      *size = 2;
    } else {
      bytes[0] = scancode;
      *size = 1;
    }

    //verifica se o scancode é make ou break
    *make = (scancode & BIT(7)) == 0;
    *is_two_bytes = false; 

    //verifica se o esc foi pressionado
    if (scancode == ESC_BREAKCODE && *size == 1) {
      *is_esc_pressed = true; 
    }
    return true; 
  }
}

//função que subscreve as interrupções do teclado
int (kbd_subscribe_int)(uint8_t *bit_no) {
  *bit_no = (uint8_t) kbd_hook_id;
  //usa a política exclusiva para que apenas o teclado possa enviar interrupções
  if (sys_irqsetpolicy(KBC_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &kbd_hook_id) != 0) return 1;
  return 0; 
}

//função que desinscreve as interrupções do teclado
int (kbd_unsubscribe_int)() {
  if (sys_irqrmpolicy(&kbd_hook_id) != 0){
    return 1;
  }
  return 0; 
}

//função que trata da interrupção do teclado
void (kbc_ih)() {
  has_error = true; 
  uint8_t status = 0;

  //verifica o status do teclado
  if (util_sys_inb(KBC_STATUS_REG, &status) != 0) return;

  //verifica se o buffer de saída está cheio
  if ((status & KBC_OBF) != 0) {
    uint8_t temp_scancode;
    
    //lê o scancode
    if (util_sys_inb(KBC_OUT_BUF, &temp_scancode) != 0) return; 

    //verifica se houve erro
    if ((status & KBC_PAR_ERR) != 0 || (status & KBC_TO_ERR) != 0) {
      has_error = true; 
    } else {
      //guarda o scancode
      scancode = temp_scancode;
      has_error = false; 
    }
  }
}

//função que lê o scancode em modo polling
int (kbc_read_scancode_poll)() {
  uint8_t status;
  

  while (1) {
    //verifica o status do teclado
    if (util_sys_inb(KBC_STATUS_REG, &status) != 0) return 1;

    //verifica se o buffer de saída está cheio
    if ((status & KBC_OBF) != 0) {
      uint8_t temp_scancode;
      //lê o scancode
      if (util_sys_inb(KBC_OUT_BUF, &temp_scancode) != 0) return 1;

      //verifica se houve erro
      if ((status & KBC_PAR_ERR) != 0 || (status & KBC_TO_ERR) != 0) {
        return 1; 
      }
      //guarda o scancode
      scancode = temp_scancode;
      return 0;
    }
    tickdelay(micros_to_ticks(DELAY_US));
  }
}

//função que escreve um comando no teclado
int (kbc_write_command)(uint8_t port, uint8_t command_byte) {
  uint8_t status;
  int retries = 10;
  
  //tenta escrever o comando 10 vezes
  while (retries > 0) {
    //verifica o status do teclado
    if (util_sys_inb(KBC_STATUS_REG, &status) != 0) return 1;
    
    //verifica se o buffer de entrada está vazio
    if ((status & KBC_IBF) == 0) {
      //escreve o comando
      if (sys_outb(port, command_byte) != 0) return 1;
      return 0;
    }
    tickdelay(micros_to_ticks(DELAY_US));
    retries--;
  }
  return 1;
}

//função que restaura o teclado
int (kbc_restore_keyboard)() {
  uint8_t cmd_byte;

  //lê o comando do teclado
  if (kbc_write_command(KBC_CMD_REG, KBC_READ_CMD) != 0) return 1;
  if (util_sys_inb(KBC_OUT_BUF, &cmd_byte) != 0) return 1;

  //ativa o bit 0
  cmd_byte = cmd_byte | BIT(0);

  //escreve o comando
  if (kbc_write_command(KBC_CMD_REG, KBC_WRITE_CMD) != 0) return 1;
  if (kbc_write_command(KBC_OUT_BUF, cmd_byte) != 0) return 1;

  return 0;
}

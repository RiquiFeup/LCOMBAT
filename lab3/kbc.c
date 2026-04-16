#include "kbc.h"
#include <stdbool.h>

int kbd_hook_id = 1;      
uint8_t scancode = 0;     
bool has_error = false;   

int (kbd_subscribe_int)(uint8_t *bit_no) {
  //Guarda kbd_hook_id no pointer *bit_no
  *bit_no = kbd_hook_id;

  // 1 "campainha" do keyboard, reenable para ativar de novo quando a "campainha" tocar,
  // exclusive para enquanto tiver com o programa ligado, o minix nao "roubar"
  // os inputs do teclado

  if (sys_irqsetpolicy(1, IRQ_REENABLE | IRQ_EXCLUSIVE, &kbd_hook_id) != 0) return 1;
  return 0; 
}

int (kbd_unsubscribe_int)() {
  if (sys_irqrmpolicy(&kbd_hook_id) != 0){
    return 1;
  }
  return 0; 
}

void (kbc_ih)() {
  //Assumir que há erro
  has_error = true; 

  uint8_t status = 0;

  //Erro a ler 0x64
  if (util_sys_inb(0x64, &status) != 0) return;

  //Só entra se houver algo para ser lido
  if ((status & BIT(0)) != 0) {
    uint8_t temp_scancode;
    
    //Ler 0x60 para scancode
    if (util_sys_inb(0x60, &temp_scancode) != 0) return; //Caso dê erro

    //Verificar se há Parity Error ou Timeout Error
    if ((status & BIT(7)) != 0 || (status & BIT(6)) != 0) {
      has_error = true; 
    } else {
      scancode = temp_scancode;
      has_error = false; 
    }
  }
}

int (kbc_read_scancode_poll)() {
  uint8_t status;
  
  while (1) {
    if (util_sys_inb(0x64, &status) != 0) return 1;

    // Verifica se o OBF está cheio (há dados)
    if ((status & BIT(0)) != 0) {
      uint8_t temp_scancode;
      if (util_sys_inb(0x60, &temp_scancode) != 0) return 1;

      // Ignorar se houver erros de Parity ou Timeout
      if ((status & BIT(7)) != 0 || (status & BIT(6)) != 0) {
        return 1; 
      }
      scancode = temp_scancode;
      return 0;
    }
    tickdelay(micros_to_ticks(20000));
  }
}

int (kbc_write_command)(uint8_t port, uint8_t command_byte) {
  uint8_t status;
  int retries = 10;
  
  while (retries > 0) {
    if (util_sys_inb(0x64, &status) != 0) return 1;
    
    // O IBF (Bit 1) tem de estar a 0 para escrever
    if ((status & BIT(1)) == 0) {
      if (sys_outb(port, command_byte) != 0) return 1;
      return 0;
    }
    tickdelay(micros_to_ticks(20000));
    retries--;
  }
  return 1;
}

int (kbc_restore_keyboard)() {
  uint8_t cmd_byte;

  if (kbc_write_command(0x64, 0x20) != 0) return 1;

  if (util_sys_inb(0x60, &cmd_byte) != 0) return 1;

  cmd_byte = cmd_byte | BIT(0);

  if (kbc_write_command(0x64, 0x60) != 0) return 1;

  if (kbc_write_command(0x60, cmd_byte) != 0) return 1;

  return 0;
}

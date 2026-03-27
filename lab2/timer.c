#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int counter_timer=0;
int hook_id_timer = 0;

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  //ler a config do timer pedido, montar a control word, mudar a freq

  uint8_t st;
  if (timer_get_conf(timer, &st) != 0) return 1;

  //guardar os ultimos 4 que não devemos mudar
  uint8_t cmode = st & 0x0F;
  uint8_t controlw;
  uint16_t divider = TIMER_FREQ / freq;
  
  //guardar as metades partidas para mandar uma de cada vez
  uint8_t lsb, msb;
  util_get_LSB(divider, &lsb);
  util_get_MSB(divider, &msb);

  switch (timer) {
    case 0:
      controlw = TIMER_SEL0 | TIMER_LSB_MSB | cmode;
      //mandar a controlword para o control register, mandar a freq nova
      sys_outb(TIMER_CTRL, controlw);
      sys_outb(TIMER_0, lsb);
      sys_outb(TIMER_0, msb);
      break;
    
    case 1:
      controlw = TIMER_SEL1 | TIMER_LSB_MSB | cmode;
      sys_outb(TIMER_CTRL, controlw);
      sys_outb(TIMER_1, lsb);
      sys_outb(TIMER_1, msb);
      break;
    
    case 2:
      controlw = TIMER_SEL2 | TIMER_LSB_MSB | cmode;
      sys_outb(TIMER_CTRL, controlw);
      sys_outb(TIMER_2, lsb);
      sys_outb(TIMER_2, msb);
      break;
      
    default:
      return 1; 
  }

  return 0; 
}

//Pedir para o kernel mandar mensagens
int (timer_subscribe_int)(uint8_t *bit_no) {
  *bit_no = hook_id_timer;
  if((sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &hook_id_timer) != 0)) return 1;
  return 0;
}

//cortar ligação com o kernel
int (timer_unsubscribe_int)() {
  if((sys_irqrmpolicy(&hook_id_timer) != 0)) return 1;
  return 0;
}

//aumentar timer
void (timer_int_handler)() {
  counter_timer++;
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  //lê o status byte do timer pedido nos parametros
  uint8_t command = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);
  if (sys_outb(TIMER_CTRL, command) != 0) {
    return 1;
  }
  if (timer == 0) {
    if (util_sys_inb(TIMER_0, st) != 0) return 1;
  } else if (timer == 1) {
    if (util_sys_inb(TIMER_1, st) != 0) return 1;
  } else if (timer == 2) {
    if (util_sys_inb(TIMER_2, st) != 0) return 1;
  } else {
    return 1; 
  }
  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) {
  union timer_status_field_val val;
  
  switch (field) {
    case tsf_all:
      // todos os bits
      val.byte = st; 
      break;
        
    case tsf_initial: {
      // ir buscar os bits 4 e 5 com o inicial mode
      uint8_t init_bits = st >> 4; 
      init_bits = init_bits & 0x03; 
      
      val.in_mode = init_bits;
      break;
    }
    case tsf_mode: {
      // ir buscar os bits 3, 2 e 1 com o operating mode
      uint8_t mode_bits = st >> 1; 
      mode_bits = mode_bits & 0x07; 
      
      // se der 6 ou 7, transformamos em 2 ou 3 porque só há 6 modos
      if (mode_bits == 6 || mode_bits == 7) {
          mode_bits = mode_bits & 0x03; 
      }
    
      val.count_mode = mode_bits;
      break;
    }    
    case tsf_base:
      // extrair o bit 0
      val.bcd = st & 0x01;
      break;
  }

  timer_print_config(timer, field, val);
  
  return 0;
}

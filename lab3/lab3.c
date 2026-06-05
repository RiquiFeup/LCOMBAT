#include <lcom/lcf.h>
#include <lcom/lab3.h>
#include <stdbool.h>
#include <stdint.h>
#include "kbc.h"
#include "keyboard.h"
#include "i8042.h"
#include <lcom/timer.h>
#include "timer_ext.h"

uint32_t (util_get_sys_inb_count)(void);

int main(int argc, char *argv[]) {
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  if (lcf_start(argc, argv)) return 1;

  lcf_cleanup();
  return 0;
}

//função usada com interrupts que dá print dos scancodes no terminal
int (kbd_test_scan)() {
  //variaveis para paramentros das funções
  uint8_t bytes[2];
  uint8_t size = 0;
  bool is_two_bytes = false;
  bool is_esc_pressed = false; 
  bool make = false;
  
  //subscrever keyboard interrupts
  uint8_t bit_no;
  if (kbd_subscribe_int(&bit_no) != 0) return 1;

  //criação da mascara de bits 
  uint32_t irq_set = BIT(bit_no);

  int r, ipc_status;
  message msg;

  //loop até o esc ser pressionado
  while (!is_esc_pressed) {
    //recebe a mensagem do kernel
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d\n", r);
      continue;
    }
    
    //verifica se a mensagem é uma notificação
    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          //verifica se a notificação é do teclado
          if (msg.m_notify.interrupts & irq_set) {

            //função que trata da interrupção do teclado
            kbc_ih(); 
            
            //verifica se houve erro
            if (kbc_get_error()) continue; 
            
            //processa o scancode e verifica se o esc foi pressionado
            if (kbc_process_scancode(&is_two_bytes, &size, bytes, &make, &is_esc_pressed)) {
              kbd_print_scancode(make, size, bytes);
            }
          }
          break;
        default: break;
      }
    }
  }

  //desinscrever keyboard interrupts
  if (kbd_unsubscribe_int() != 0) return 1;
  
  //imprime o número de vezes que a função sys_inb foi chamada
  kbd_print_no_sysinb(util_get_sys_inb_count());

  return 0;
}


int(kbd_test_poll)() {
  //variaveis para paramentros das funções
  uint8_t bytes[2];
  uint8_t size = 0;
  bool is_two_bytes = false;
  bool is_esc_pressed = false; 
  bool make = false;

  //loop até o esc ser pressionado
  while (!is_esc_pressed) {
    //lê o scancode em modo polling
    if (kbc_read_scancode_poll() == 0) {
      
      //processa o scancode e verifica se o esc foi pressionado
      if (kbc_process_scancode(&is_two_bytes, &size, bytes, &make, &is_esc_pressed)) {
        kbd_print_scancode(make, size, bytes);
      }
    }
  }

  //restaura o teclado
  if (kbc_restore_keyboard() != 0) return 1;

  //imprime o número de vezes que a função sys_inb foi chamada
  kbd_print_no_sysinb(util_get_sys_inb_count());

  return 0;
}


int(kbd_test_timed_scan)(uint8_t n) {
  //variaveis para paramentros das funções
  uint8_t bytes[2];
  uint8_t size = 0;
  bool is_two_bytes = false;
  bool is_esc_pressed = false; 
  bool make = false;
  
  //subscrever keyboard interrupts
  uint8_t kbd_bit_no;
  if (kbd_subscribe_int(&kbd_bit_no) != 0) return 1;
  uint32_t kbd_irq_set = BIT(kbd_bit_no);

  //subscrever timer interrupts
  uint8_t timer_bit_no; 
  if (timer_subscribe_int(&timer_bit_no) != 0) return 1;
  uint32_t timer_irq_set = BIT(timer_bit_no);

  int r, ipc_status;
  message msg;
  
  //reseta o contador do timer
  timer_reset_counter();
  int max_ticks = n * 60; 

  //loop até o esc ser pressionado ou o tempo acabar
  while (!is_esc_pressed && (timer_get_counter() < max_ticks)) {
    //recebe a mensagem do kernel
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d\n", r);
      continue;
    }
    
    //verifica se a mensagem é uma notificação
    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          
          //verifica se a notificação é do timer
          if (msg.m_notify.interrupts & timer_irq_set) {
            timer_int_handler();
          }

          //verifica se a notificação é do teclado
          if (msg.m_notify.interrupts & kbd_irq_set) {
              
            //função que trata da interrupção do teclado
            kbc_ih(); 
          
            //reseta o contador do timer
            timer_reset_counter();

            //verifica se houve erro
            if (kbc_get_error()) continue; 

            //processa o scancode e verifica se o esc foi pressionado
            if (kbc_process_scancode(&is_two_bytes, &size, bytes, &make, &is_esc_pressed)) {
              kbd_print_scancode(make, size, bytes);
            }
          }
          break;
        default: break;
      }
    }
  }

  //desinscrever keyboard interrupts
  if (kbd_unsubscribe_int() != 0) return 1;
  //desinscrever timer interrupts
  if (timer_unsubscribe_int() != 0) return 1;
  
  //imprime o número de vezes que a função sys_inb foi chamada
  kbd_print_no_sysinb(util_get_sys_inb_count());

  return 0;
}

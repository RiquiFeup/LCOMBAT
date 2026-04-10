#include <lcom/lcf.h>
#include <lcom/lab3.h>
#include <stdbool.h>
#include <stdint.h>
#include "kbc.h"

/* 1      - Linha de interrupção (IRQ) do Teclado
0x64   - Status Register 
          (
            Read - Read KBC Status
            Write - Write KBC Commands
          )

0x60   - Output Buffer 
          (
            Read - Read scancodes or returned values from KBC commands
            Write - Write arguments of KBC commands
          )
BIT(0) - Output Buffer Full (OBF): a 1 indica que há dados para ler
BIT(6) - Timeout Error
BIT(7) - Parity Error
0xE0   - Indica que o scancode atual tem 2 bytes
0x81   - Breakcode do ESC (condição de paragem)
*/

extern uint32_t sys_inb_cnt; //Contador de sys_inb
extern uint8_t scancode; //Guarda byte lido no handler     
extern bool has_error; //Flag usada no handler 

extern int timer_ticks;

int main(int argc, char *argv[]) {
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  if (lcf_start(argc, argv)) return 1;

  lcf_cleanup();
  return 0;
}

int (kbd_test_scan)() {
  uint8_t bytes[2];
  int size = 0;
  bool is_two_bytes = false;
  bool is_esc_pressed = false; 
  
  uint8_t bit_no;
  if (kbd_subscribe_int(&bit_no) != 0) return 1;
  uint32_t irq_set = BIT(bit_no);

  int r, ipc_status;
  message msg;

  while (!is_esc_pressed) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    
    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if (msg.m_notify.interrupts & irq_set) {
              
            kbc_ih(); 
            
            if (has_error) continue; 

            if (scancode == 0xE0) {
              is_two_bytes = true;
              bytes[0] = scancode;
            } 
            else {
              if (is_two_bytes) {
                bytes[1] = scancode;
                size = 2;
              } else {
                bytes[0] = scancode;
                size = 1;
              }

              bool make = (scancode & BIT(7)) == 0;
              kbd_print_scancode(make, size, bytes);
              
              is_two_bytes = false; 

              if (scancode == 0x81 && size == 1) {
                is_esc_pressed = true; 
              }
            }
          }
          break;
        default:
          break;
      }
    }
  }

  if (kbd_unsubscribe_int() != 0) return 1;
  
  kbd_print_no_sysinb(sys_inb_cnt);

  return 0;
}

int(kbd_test_poll)() {
  uint8_t bytes[2];
  int size = 0;
  bool is_two_bytes = false;
  bool is_esc_pressed = false; 

  while (!is_esc_pressed) {
    
    if (kbc_read_scancode_poll() == 0) {
      
      if (scancode == 0xE0) {
        is_two_bytes = true;
        bytes[0] = scancode;
      } 
      else {
        if (is_two_bytes) {
          bytes[1] = scancode;
          size = 2;
        } else {
          bytes[0] = scancode;
          size = 1;
        }

        bool make = (scancode & BIT(7)) == 0;
        kbd_print_scancode(make, size, bytes);
        
        is_two_bytes = false; 

        if (scancode == 0x81 && size == 1) {
          is_esc_pressed = true; 
        }
      }
    }
  }

  if (kbc_restore_keyboard() != 0) return 1;

  kbd_print_no_sysinb(sys_inb_cnt);

  return 0;
}

int(kbd_test_timed_scan)(uint8_t n) {
  uint8_t bytes[2];
  int size = 0;
  bool is_two_bytes = false;
  bool is_esc_pressed = false; 
  
  uint8_t kbd_bit_no;
  if (kbd_subscribe_int(&kbd_bit_no) != 0) return 1;
  uint32_t kbd_irq_set = BIT(kbd_bit_no);

  uint8_t timer_bit_no = 0; 
  int timer_hook_id = 0;
  if (sys_irqsetpolicy(0, IRQ_REENABLE, &timer_hook_id) != 0) return 1;
  uint32_t timer_irq_set = BIT(timer_bit_no);

  int r, ipc_status;
  message msg;
  
  timer_ticks = 0;
  int max_ticks = n * 60; 

  while (!is_esc_pressed && (timer_ticks < max_ticks)) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    
    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          
          if (msg.m_notify.interrupts & timer_irq_set) {
            timer_int_handler();
          }

          if (msg.m_notify.interrupts & kbd_irq_set) {
              
            kbc_ih(); 
          
            timer_ticks = 0;

            if (has_error) continue; 

            if (scancode == 0xE0) {
              is_two_bytes = true;
              bytes[0] = scancode;
            } 
            else {
              if (is_two_bytes) {
                bytes[1] = scancode;
                size = 2;
              } else {
                bytes[0] = scancode;
                size = 1;
              }

              bool make = (scancode & BIT(7)) == 0;
              kbd_print_scancode(make, size, bytes);
              
              is_two_bytes = false; 

              if (scancode == 0x81 && size == 1) {
                is_esc_pressed = true; 
              }
            }
          }
          break;
        default:
          break;
      }
    }
  }

  if (kbd_unsubscribe_int() != 0) return 1;
  if (sys_irqrmpolicy(&timer_hook_id) != 0) return 1;
  
  kbd_print_no_sysinb(sys_inb_cnt);

  return 0;
}

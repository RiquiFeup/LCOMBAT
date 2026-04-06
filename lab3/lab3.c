#include <lcom/lcf.h>

#include <lcom/lab3.h>
#include "kbc.h"

#include <stdbool.h>
#include <stdint.h>

extern uint32_t sys_inb_cnt;

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(kbd_test_scan)() {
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
            
            if (kbc_get_error()) continue; 

            uint8_t current_byte = kbc_get_scancode();

            if (current_byte == 0xE0) {
              is_two_bytes = true;
              bytes[0] = current_byte;
              // Não imprime nada, espera a segunda metade
            } 
            else {
              if (is_two_bytes) {
                bytes[1] = current_byte;
                size = 2;
              } else {
                bytes[0] = current_byte;
                size = 1;
              }

              // Vê se é Makecode (0) ou Breakcode (1) no bit 7
              bool make = (current_byte & BIT(7)) == 0;
              
              kbd_print_scancode(make, size, bytes);
              
              // Reset para a tecla seguinte
              is_two_bytes = false; 

              // Verifica se imprimimos o Breakcode do ESC
              if (current_byte == 0x81) {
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
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int(kbd_test_timed_scan)(uint8_t n) {
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

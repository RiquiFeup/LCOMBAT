#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

/* 

1      - Linha de interrupção (IRQ) do Teclado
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
static int kbd_hook_id = 1; 
static uint8_t scancode = 0; //Guarda byte lido no handler     
static bool has_error = false; //Flag usada no handler 

int (kbd_subscribe_int)(uint8_t *bit_no) {
  //Guarda kbd_hook_id no pointer *bit_no
  *bit_no = kbd_hook_id;

  if (sys_irqsetpolicy(1, IRQ_REENABLE | IRQ_EXCLUSIVE, &kbd_hook_id) != 0) return 1;
  return 0; 
}

int (kbd_unsubscribe_int)() {
  if (sys_irqrmpolicy(&kbd_hook_id) != 0) return 1;
  return 0; 
}

void (kbc_ih)() {
  //Assumir que há erro
  has_error = true;
  
  //Ler Status Register
  uint8_t status = 0;
  
  //Erro a ler 0x64
  if (util_sys_inb(0x64, &status) != 0) return;

  
  if ((status & BIT(0)) != 0) {
    if (util_sys_inb(0x60, &scancode) != 0) return;

    if ((status & BIT(7)) != 0 || (status & BIT(6)) != 0) {
      has_error = true; 
    } else {
      has_error = false; 
    }
  }
}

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
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int(kbd_test_timed_scan)(uint8_t n) {
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

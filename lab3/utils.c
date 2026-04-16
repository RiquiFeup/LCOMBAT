#include <lcom/lcf.h>

#include <stdint.h>


uint32_t sys_inb_cnt = 0;

int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
  //usado para dividir números que não cabem em 8 bits então dividimos
  if (lsb == NULL) return 1;

  *lsb = (uint8_t) (val & 0x00FF);
  return 0;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) {
  //usado para dividir números que não cabem em 8 bits então dividimos
  if (msb == NULL) return 1;
  val=val>>8;
  *msb= (uint8_t) (val & 0x00FF);

  return 0;
}

int (util_sys_inb)(int port, uint8_t *value) {
  sys_inb_cnt++;
  uint32_t val;
  if (sys_inb(port, &val) != 0) {
    return 1;
  }
  *value = val & 0xFF;
  return 0;
}

int timer_ticks = 0; 

void (timer_int_handler)() {
  timer_ticks++;
}

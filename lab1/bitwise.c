#include "bitwise.h"
#include <stdarg.h>

#define TODO return 255

uint8_t clear(uint8_t msk, int pos) {   
  uint8_t res = 0b00000001;
  res = res << pos;
  res = ~res;
  msk= msk & res;
  return msk;
}

uint8_t set(uint8_t msk, int pos) { 
  uint8_t res = 0b00000001;
  res = res << pos;
  msk= msk | res;
  return msk;
}

bool is_set(uint8_t msk, int pos) { 
  uint8_t res = 0b00000001;
  res = res << pos;
  msk= msk & res;
  msk = msk >> pos;
  if(msk == 0b00000001){
    return true;
  }
  return false;
  
}

uint8_t lsb(uint16_t wide_msk) { 
  return wide_msk & 0xFF;
}

uint8_t msb(uint16_t wide_msk) { 
  wide_msk=wide_msk>> 8;
  return wide_msk & 0xFF;
}

uint8_t mask(int pos, ...) {
  uint8_t res = 0;

  if (pos == MSK_END) return res;
  res = set(res,pos);
  va_list arg;
  va_start(arg, pos);

  int current_pos;
  while ((current_pos = va_arg(arg, int)) != MSK_END) {
    res = set(res, current_pos);
  }

  va_end(arg);

  return res;
}

#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#include <lcom/lcf.h>

/* --- IRQ LINES --- */
#define MOUSE_IRQ        12

/* --- KBC PORTS --- */
#define KBC_ST_REG       0x64 // Status Register
#define KBC_CMD_REG      0x64 // Command Register
#define KBC_OUT_BUF      0x60 // Output Buffer
#define KBC_IN_BUF       0x60 // Input Buffer

/* --- KBC STATUS BITS --- */
#define KBC_OBF          BIT(0) // Output Buffer Full
#define KBC_IBF          BIT(1) // Input Buffer Full
#define KBC_AUX          BIT(5) // Mouse Data
#define KBC_TO_ERR       BIT(6) // Timeout Error
#define KBC_PAR_ERR      BIT(7) // Parity Error

/* --- MOUSE COMMANDS --- */
#define WRITE_TO_MOUSE   0xD4
#define MOUSE_EN_DATA    0xF4
#define MOUSE_DIS_DATA   0xF5

/* --- MOUSE ACKNOWLEDGMENT --- */
#define MOUSE_ACK        0xFA // OK
#define MOUSE_NACK       0xFE // Serial Error, Retry
#define MOUSE_ERR        0xFC // Second Error, Fatal

/* --- MOUSE PACKET BITS --- */
#define MOUSE_LB         BIT(0) // Left Button
#define MOUSE_RB         BIT(1) // Right Button
#define MOUSE_MB         BIT(2) // Middle Button
#define MOUSE_SYNC_BIT   BIT(3) // Synchronization Bit (Always 1)
#define MOUSE_X_SIGN     BIT(4) // X Sign
#define MOUSE_Y_SIGN     BIT(5) // Y Sign
#define MOUSE_X_OVF      BIT(6) // X Overflow
#define MOUSE_Y_OVF      BIT(7) // Y Overflow

/* --- HELPER MACROS --- */
#define DELAY_US         20000
#define SIGN_EXTEND(val) (0xFF00 | (val)) // Expande o sinal negativo para 16 bits

#endif /* _LCOM_I8042_H_ */

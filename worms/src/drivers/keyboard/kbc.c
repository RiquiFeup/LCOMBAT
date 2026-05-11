#include "kbc.h"
#include "i8042.h"
#include <lcom/lcf.h>
#include "../utils/utils.h"

int (kbc_read_status)(uint8_t *status) {
    if (util_sys_inb(KBC_STATUS_REG, status) != 0) {
        printf("[KBC] Error: failed to read status register.\n");
        return 1;
    }
    return 0;
}

int (kbc_read_data)(uint8_t port, uint8_t *data, uint8_t mouse) {
    uint8_t status;
    uint8_t attempts = MAX_ATTEMPTS;

    while (attempts > 0) {

        if (kbc_read_status(&status) != 0) {
            return 1; 
        }

        if ((status & KBC_OBF) != 0) {

            if (util_sys_inb(port, data) != 0) {
                printf("[KBC] Error: could not read output buffer.\n");
                return 1;
            }

            if ((status & KBC_PAR_ERR) != 0) {
                printf("[KBC] Error: parity error in received byte.\n");
                return 1;
            }

            if ((status & KBC_TO_ERR) != 0) {
                printf("[KBC] Error: timeout error in received byte.\n");
                return 1;
            }

            if (mouse && !(status & KBC_AUX)) {
                printf("[KBC] Error: expected mouse data but received keyboard data.\n");
                return 1;
            }

            if (!mouse && (status & KBC_AUX)) {
                printf("[KBC] Error: expected keyboard data but received mouse data.\n");
                return 1;
            }

            return 0;
        }

        tickdelay(micros_to_ticks(DELAY_US));
        attempts--;
    }

    printf("[KBC] Error: output buffer never became ready (timeout after %d attempts).\n", MAX_ATTEMPTS);
    return 1;
}

int (kbc_write_command)(uint8_t port, uint8_t command_byte) {
    uint8_t status;
    uint8_t attempts = MAX_ATTEMPTS;

    while (attempts > 0) {

        if (kbc_read_status(&status) != 0) {
            return 1; 
        }

        if ((status & KBC_IBF) == 0) {

            if (sys_outb(port, command_byte) != 0) {
                printf("[KBC] Error: could not write command byte 0x%02X to port 0x%02X.\n",
                       command_byte, port);
                return 1;
            }

            return 0;
        }

        tickdelay(micros_to_ticks(DELAY_US));
        attempts--;
    }

    printf("[KBC] Error: input buffer never cleared (timeout after %d attempts).\n", MAX_ATTEMPTS);
    return 1;
}

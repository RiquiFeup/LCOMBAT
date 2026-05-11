#ifndef KBC_H
#define KBC_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Reads the KBC status register.
 * @param status Pointer to store the status byte.
 * @return 0 on success, 1 on failure.
 */
int (kbc_read_status)(uint8_t *status);

/**
 * @brief Reads a byte from the KBC output buffer.
 *
 * Polls until the Output Buffer Full (OBF) bit is set, then validates
 * the byte against parity/timeout errors and the expected source (keyboard vs. mouse).
 *
 * @param port   Port to read from (typically KBC_OUT_BUF = 0x60).
 * @param data   Pointer to store the byte read.
 * @param mouse  1 if expecting mouse data, 0 if expecting keyboard data.
 * @return 0 on success, 1 on error (with descriptive printf).
 */
int (kbc_read_data)(uint8_t port, uint8_t *data, uint8_t mouse);

/**
 * @brief Writes a command byte to a KBC port.
 *
 * Polls until the Input Buffer Full (IBF) bit is clear before writing.
 *
 * @param port        Port to write to (KBC_CMD_REG or KBC_IN_BUF).
 * @param command_byte The command/data byte to send.
 * @return 0 on success, 1 on error (with descriptive printf).
 */
int (kbc_write_command)(uint8_t port, uint8_t command_byte);

#endif // KBC_H

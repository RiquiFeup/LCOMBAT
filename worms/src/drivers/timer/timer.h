#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>
#include <lcom/lcf.h>

/**
 * @brief Configura a frequência de disparo de um timer.
 * @param timer Número do timer (0, 1 ou 2)
 * @param freq  Frequência em Hz desejada
 * @return 0 em caso de sucesso, 1 caso contrário
 */
int (timer_set_frequency)(uint8_t timer, uint32_t freq);

/**
 * @brief Subscreve interrupções do timer 0.
 * @param bit_no Ponteiro onde a bitmask do hook será guardada
 * @return 0 em caso de sucesso, 1 caso contrário
 */
int (timer_subscribe_int)(uint8_t *bit_no);

/**
 * @brief Cancela a subscrição das interrupções do timer 0.
 * @return 0 em caso de sucesso, 1 caso contrário
 */
int (timer_unsubscribe_int)();

/**
 * @brief Interrupt handler do timer — incrementa o contador interno.
 */
void (timer_int_handler)();

/**
 * @brief Retorna o valor atual do contador de ticks.
 * @return Número de ticks desde o último reset
 */
int (timer_get_counter)();

/**
 * @brief Repõe o contador de ticks a zero.
 */
void (timer_reset_counter)();

/**
 * @brief Lê a configuração atual de um timer.
 * @param timer Número do timer (0, 1 ou 2)
 * @param st    Ponteiro para o byte de estado
 * @return 0 em caso de sucesso, 1 caso contrário
 */
int (timer_get_conf)(uint8_t timer, uint8_t *st);

#endif /* TIMER_H */

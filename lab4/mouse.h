#ifndef _LCOM_MOUSE_H_
#define _LCOM_MOUSE_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include <stdbool.h>
/*
  Subscreve as interrupções do rato
  @param bit_no: ponteiro para armazenar a bitmask do rato
  @return 0 se for bem-sucedido, 1 caso contrário
*/
int (mouse_subscribe_int)(uint8_t *bit_no);

/*
  Interrupt Handler do Rato. Lê o byte do porto de entrada (0x60)
  e avalia potenciais erros de paridade e timeout.
  Não possui retorno.
*/
void (mouse_ih)();

/*
  Desubscreve as interrupções do rato
  @return 0 se for bem-sucedido, 1 caso contrário
*/
int (mouse_unsubscribe_int)();

/*
  Sincroniza os bytes lidos pelo IH e constrói o pacote de 3 bytes
  @return true se o pacote estiver completo, false caso contrário
*/
bool (mouse_sync_and_build_packet)();

/*
  Fornece o último pacote validado
  @return struct packet* ponteiro para o pacote do rato encapsulado
*/
struct packet* (mouse_get_packet)();

/*
  Escreve um comando diretamente para o rato e avalia o acknowledgment
  @param cmd: o comando hexadecimal a ser escrito (ex: 0xF4)
  @return 0 se o comando for aceite (ACK), 1 se falhar (NACK/ERROR)
*/
int (mouse_write_cmd)(uint8_t cmd);

#endif /* _LCOM_MOUSE_H_ */

#include <lcom/lcf.h>
#include "mouse.h"
#include "i8042.h"
#include "timer_ext.h"

int main(int argc, char *argv[]) {
    lcf_set_language("EN-US");
    lcf_trace_calls("/home/lcom/labs/lab4/trace.txt");
    lcf_log_output("/home/lcom/labs/lab4/output.txt");
    if (lcf_start(argc, argv)) return 1;
    lcf_cleanup();
    return 0;
}

//dá print de quantos pacotes quisermos no terminal
int (mouse_test_packet)(uint32_t cnt) {
    uint8_t mouse_bit_no;
    uint32_t pacotes_lidos = 0;
    int r, ipc_status;
    message msg;

    // Usar a função da framework para o teste 1 (Seguro contra o LCF)
    mouse_enable_data_reporting(); 
    
    //subscrever interrupção do rato
    if (mouse_subscribe_int(&mouse_bit_no) != 0) return 1;
    uint32_t irq_mouse = BIT(mouse_bit_no);

    //loop para ler os pacotes
    while (pacotes_lidos < cnt) {
        //receber mensagem
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;
        //verificar se é notificação de interrupção
        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    //verificar se é interrupção do rato
                    if (msg.m_notify.interrupts & irq_mouse) {
                        
                        mouse_ih(); 
                        
                        //verificar se o pacote foi construído corretamente
                        if (mouse_sync_and_build_packet() == true) {
                            mouse_print_packet(mouse_get_packet());
                            pacotes_lidos++;
                        }
                    }
                    break;
                default: 
                    break;
            }
        }
    }

    mouse_unsubscribe_int();
    mouse_write_cmd(MOUSE_DIS_DATA); // A nossa função de disable

    return 0;
}

//dá print de quantos pacotes quisermos no terminal durante um certo tempo
int (mouse_test_async)(uint8_t idle_time) {
    //variáveis
    uint8_t mouse_bit, timer_bit;
    int r, ipc_status;
    message msg;

    //Usar a nossa função de enable
    mouse_write_cmd(MOUSE_EN_DATA); 
    
    if (mouse_subscribe_int(&mouse_bit) != 0) return 1;
    if (timer_subscribe_int(&timer_bit) != 0) return 1;
    
    //bitmasks
    uint32_t irq_mouse = BIT(mouse_bit);
    uint32_t irq_timer = BIT(timer_bit);

    timer_reset_counter();
    int max_ticks = idle_time * 60;

    while (timer_get_counter() < max_ticks) {
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;

        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & irq_timer) {
                        //adiciona 1 tick
                        timer_int_handler();
                    }

                    if (msg.m_notify.interrupts & irq_mouse) {
                        mouse_ih();
                        
                        //Dar reset ao Timeout
                        timer_reset_counter();

                        //verificar se o pacote foi construído corretamente
                        if (mouse_sync_and_build_packet() == true) {
                            mouse_print_packet(mouse_get_packet());
                        }
                    }
                    break;
                default:
                    break;
            }
        }
    }

    timer_unsubscribe_int();
    mouse_unsubscribe_int();

    //desabilitar o rato
    mouse_write_cmd(MOUSE_DIS_DATA); 

    return 0;
}

int (mouse_test_gesture)(uint8_t x_len, uint8_t tolerance) {
    // Fica a Máquina de Estados "Application Dependent" para as próximas aulas
    printf("%s: to be implemented...\n", __func__);
    return 1;
}

#include "mouse.h"
#include "i8042.h"

// Variáveis Privadas 
static int mouse_hook_id = MOUSE_IRQ;
static uint8_t current_byte;
static bool has_error = false;
static uint8_t packet_bytes[3];
static int byte_index = 0;
static struct packet pp;

//subscrever interrupção do rato
int (mouse_subscribe_int)(uint8_t *bit_no) {
    *bit_no = mouse_hook_id;
    return sys_irqsetpolicy(MOUSE_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &mouse_hook_id);
}

//desubscrever interrupção do rato
int (mouse_unsubscribe_int)() {
    return sys_irqrmpolicy(&mouse_hook_id);
}

// lê 1 byte do output buffer
void (mouse_ih)() {
    has_error = false;
    uint8_t status = 0;

    if (util_sys_inb(KBC_ST_REG, &status) != 0) {
        has_error = true;
        return;
    }

    // Leitura Segura: OBF=1 e AUX=1
    if ((status & KBC_OBF) && (status & KBC_AUX)) {
    
        if (status & (KBC_PAR_ERR | KBC_TO_ERR)) {
            has_error = true;
        }

        util_sys_inb(KBC_OUT_BUF, &current_byte);
    }
}


static void mouse_parse_packet() {
    for (int i = 0; i < 3; i++) pp.bytes[i] = packet_bytes[i];

    pp.lb = packet_bytes[0] & MOUSE_LB;
    pp.rb = packet_bytes[0] & MOUSE_RB;
    pp.mb = packet_bytes[0] & MOUSE_MB;
    pp.x_ov = packet_bytes[0] & MOUSE_X_OVF;
    pp.y_ov = packet_bytes[0] & MOUSE_Y_OVF;

    //Transforma número negativo de 8 bits em 16 bits
    pp.delta_x = (packet_bytes[0] & MOUSE_X_SIGN) ? SIGN_EXTEND(packet_bytes[1]) : packet_bytes[1];
    pp.delta_y = (packet_bytes[0] & MOUSE_Y_SIGN) ? SIGN_EXTEND(packet_bytes[2]) : packet_bytes[2];
}


bool (mouse_sync_and_build_packet)() {
    if (has_error) return false;

    // Sincronização se for o 1º byte, o BIT 3 tem de ser 1
    if (byte_index == 0 && !(current_byte & MOUSE_SYNC_BIT)) {
        return false; 
    }

    packet_bytes[byte_index] = current_byte;
    byte_index++;

    if (byte_index == 3) {
        mouse_parse_packet();
        byte_index = 0; // Reset 
        return true;
    }
    return false;
}


struct packet* (mouse_get_packet)() {
    return &pp;
}

int (mouse_write_cmd)(uint8_t cmd) {
    uint8_t ack_byte, status;
    int tries = 3; 

    while (tries > 0) {
        //ler status byte
        util_sys_inb(KBC_ST_REG, &status);
        //ver se input buffer está vazio
        if ((status & KBC_IBF) == 0) {
            //avisar que vamos escrever no rato
            sys_outb(KBC_CMD_REG, WRITE_TO_MOUSE);
        }

        //ler status byte
        util_sys_inb(KBC_ST_REG, &status);

        //ver se input buffer está vazio
        if ((status & KBC_IBF) == 0) {
            //escreve o comando no rato
            sys_outb(KBC_IN_BUF, cmd);
        }

        tickdelay(micros_to_ticks(DELAY_US));
        //vê se o comando resultou
        util_sys_inb(KBC_OUT_BUF, &ack_byte);

        if (ack_byte == MOUSE_ACK) return 0;
        if (ack_byte == MOUSE_ERR) return 1;
        
        tries--;
    }
    return 1;
}

#include "input.h"

#include <stdint.h>
#include <stdbool.h>

#include "../../drivers/keyboard/keyboard.h"
#include "../../drivers/keyboard/i8042.h"
#include "../../drivers/mouse/mouse.h"
#include "../../drivers/video/video.h"

static InputKey last_key = KEY_NONE;
static int16_t mouse_x = 0;
static int16_t mouse_y = 0;
static bool mouse_lb = false;
static bool mouse_rb = false;
static int16_t screen_w = 0;
static int16_t screen_h = 0;

static bool is_two_bytes = false;
static uint8_t sc_bytes[2] = {0, 0};
static uint8_t sc_size = 0;

#define SC_ESC 0x01
#define SC_ENTER 0x1C
#define SC_SPACE 0x39
#define SC_UP 0x48
#define SC_DOWN 0x50
#define SC_LEFT 0x4B
#define SC_RIGHT 0x4D

// Maps a scancode to an InputKey. Arrow keys share byte values 0x48/0x50/0x4B/0x4D with numpad,two_bytes is the only distinction
static InputKey scancode_to_key(bool two_bytes, uint8_t sc){
    if (two_bytes){
        switch (sc){
            case SC_UP: return KEY_UP;
            case SC_DOWN: return KEY_DOWN;
            case SC_LEFT: return KEY_LEFT;
            case SC_RIGHT: return KEY_RIGHT;
            default: return KEY_NONE;
        }
    }
    switch (sc){
        case SC_ESC: return KEY_ESC;
        case SC_ENTER: return KEY_ENTER;
        case SC_SPACE: return KEY_SPACE;
        default: return KEY_NONE;
    }
}

int input_init(uint8_t *kbd_bit, uint8_t *mouse_bit){
    if (kbd_bit == NULL || mouse_bit == NULL) return 1;
    if (kbd_subscribe_int(kbd_bit) != 0) return 1;
    if (mouse_subscribe_int(mouse_bit) != 0){

        // If mouse subscription fails, unsubscribe keyboard
        kbd_unsubscribe_int();
        return 1;
    }

    if (mouse_write_cmd(MOUSE_EN_DATA) != 0){

        // If enabling mouse data reporting fails, unsubscribe both devices
        mouse_unsubscribe_int();
        kbd_unsubscribe_int();
        return 1;
    }
    screen_w = (int16_t)get_h_res();
    screen_h = (int16_t)get_v_res();
    mouse_x = screen_w / 2;
    mouse_y = screen_h / 2;
    return 0;
}

void input_cleanup(void){
    mouse_write_cmd(MOUSE_DIS_DATA);
    mouse_unsubscribe_int();
    kbd_unsubscribe_int();
}

void input_handle_keyboard(void){
    bool make = false;
    bool esc_pressed = false;

    kbc_ih();

    if (!kbc_process_scancode(&is_two_bytes, &sc_size, sc_bytes, &make, &esc_pressed)) return;

    if (!make){
        last_key = KEY_NONE;
        return;
    }

    uint8_t sc = (sc_size == 2) ? sc_bytes[1] : sc_bytes[0];
    InputKey key = scancode_to_key(sc_size == 2, sc);
    if (key != KEY_NONE) last_key = key;
}

void input_handle_mouse(void){
    mouse_ih();
    if (!mouse_sync_and_build_packet()) return;

    struct packet *p = mouse_get_packet();

    // delta_x: positive = right, negative = left (matches screen X, so we add)
    // delta_y: positive = up, negative = down (opposite to screen Y which grows downward, so we subtract)
    mouse_x += (int16_t)p->delta_x;
    mouse_y -= (int16_t)p->delta_y;
    
    if (mouse_x < 0) mouse_x = 0;
    if (mouse_x >= screen_w) mouse_x = screen_w - 1;
    if (mouse_y < 0) mouse_y = 0;
    if (mouse_y >= screen_h) mouse_y = screen_h - 1;

    mouse_lb = p->lb;
    mouse_rb = p->rb;
}

InputKey input_get_last_key(void){
    return last_key;
}

int16_t input_get_mouse_x(void){
    return mouse_x;
}

int16_t input_get_mouse_y(void){
    return mouse_y;
}

bool input_is_mouse_lb(void){
    return mouse_lb;
}

bool input_is_mouse_rb(void){
    return mouse_rb;
}

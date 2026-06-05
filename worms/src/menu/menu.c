#include "menu.h"

#include "../engine/graphics/renderer.h"
#include "../engine/graphics/font.h"
#include "../assets/assets.h"
#include "../config.h"

#define MENU_BTN_W        220
#define MENU_BTN_H         56
#define MENU_BTN_X        ((SCREEN_W - MENU_BTN_W) / 2)
#define MENU_BTN_BORDER     2

#define MENU_BTN_PLAY_Y   240
#define MENU_BTN_SET_Y    316
#define MENU_BTN_EXIT_Y   392

#define MENU_TITLE_X      250
#define MENU_TITLE_Y       80
#define MENU_TITLE_W      300
#define MENU_TITLE_H       80
#define MENU_TITLE_BORDER   4
#define MENU_TITLE_TEXT   "WORMS LCOM EDITION"

typedef enum {
    BTN_PLAY = 0,
    BTN_SETTINGS,
    BTN_EXIT,
    BTN_COUNT,
} ButtonId;

typedef struct {
    uint16_t x, y, w, h;
} Button;

static const Button s_buttons[BTN_COUNT] = {
    [BTN_PLAY]     = { MENU_BTN_X, MENU_BTN_PLAY_Y, MENU_BTN_W, MENU_BTN_H },
    [BTN_SETTINGS] = { MENU_BTN_X, MENU_BTN_SET_Y,  MENU_BTN_W, MENU_BTN_H },
    [BTN_EXIT]     = { MENU_BTN_X, MENU_BTN_EXIT_Y, MENU_BTN_W, MENU_BTN_H },
};

static const MenuAction s_actions[BTN_COUNT] = {
    [BTN_PLAY]     = MENU_ACTION_PLAY,
    [BTN_SETTINGS] = MENU_ACTION_SETTINGS,
    [BTN_EXIT]     = MENU_ACTION_EXIT,
};

static const char *const s_labels[BTN_COUNT] = {
    [BTN_PLAY]     = "PLAY",
    [BTN_SETTINGS] = "SETTINGS",
    [BTN_EXIT]     = "EXIT",
};

static int s_selected = BTN_PLAY;

// Returns true if (px, py) lies within b's bounding box.
static bool button_contains(const Button *b, int16_t px, int16_t py) {
    return (int)px >= (int)b->x && (int)px < (int)b->x + (int)b->w
        && (int)py >= (int)b->y && (int)py < (int)b->y + (int)b->h;
}

// Draws a bordered button with a centred label; highlighted when selected.
static void button_draw(const Button *b, bool selected, const char *label) {
    uint32_t fill = selected ? COLOR_GREY : COLOR_BLACK;
    renderer_draw_rect(b->x, b->y, b->w, b->h, COLOR_WHITE);
    renderer_draw_rect(
        (uint16_t)(b->x + MENU_BTN_BORDER),
        (uint16_t)(b->y + MENU_BTN_BORDER),
        (uint16_t)(b->w - 2 * MENU_BTN_BORDER),
        (uint16_t)(b->h - 2 * MENU_BTN_BORDER),
        fill);
    const Font *f = assets_get_font();
    if (f != NULL && label != NULL) {
        int text_w = font_measure_string(f, label);
        int text_x = (int)b->x + ((int)b->w - text_w) / 2;
        int text_y = (int)b->y + ((int)b->h - FONT_GLYPH_HEIGHT) / 2;
        font_draw_string(f, label, text_x, text_y);
    }
}

void menu_draw(void) {
    renderer_draw_rect(MENU_TITLE_X, MENU_TITLE_Y, MENU_TITLE_W, MENU_TITLE_H, COLOR_WHITE);
    renderer_draw_rect(
        (uint16_t)(MENU_TITLE_X + MENU_TITLE_BORDER),
        (uint16_t)(MENU_TITLE_Y + MENU_TITLE_BORDER),
        (uint16_t)(MENU_TITLE_W - 2 * MENU_TITLE_BORDER),
        (uint16_t)(MENU_TITLE_H - 2 * MENU_TITLE_BORDER),
        COLOR_BLACK);
    const Font *f = assets_get_font();
    if (f != NULL) {
        int text_w = font_measure_string(f, MENU_TITLE_TEXT);
        int text_x = MENU_TITLE_X + (MENU_TITLE_W - text_w) / 2;
        int text_y = MENU_TITLE_Y + (MENU_TITLE_H - FONT_GLYPH_HEIGHT) / 2;
        font_draw_string(f, MENU_TITLE_TEXT, text_x, text_y);
    }

    for (int i = 0; i < BTN_COUNT; i++) {
        button_draw(&s_buttons[i], s_selected == i, s_labels[i]);
    }
}

MenuAction menu_update(int16_t mouse_x, int16_t mouse_y, bool lb_click,
                       int nav_delta, bool confirm) {
    if (nav_delta != 0)
        s_selected = (s_selected + nav_delta + BTN_COUNT) % BTN_COUNT;

    for (int i = 0; i < BTN_COUNT; i++) {
        if (button_contains(&s_buttons[i], mouse_x, mouse_y)) {
            s_selected = i;
            break;
        }
    }

    if (confirm) return s_actions[s_selected];

    if (lb_click) {
        for (int i = 0; i < BTN_COUNT; i++) {
            if (button_contains(&s_buttons[i], mouse_x, mouse_y))
                return s_actions[i];
        }
    }

    return MENU_ACTION_NONE;
}

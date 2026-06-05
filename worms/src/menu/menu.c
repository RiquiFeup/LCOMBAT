#include "menu.h"

#include "../engine/ui/ui_menu.h"
#include "../assets/assets.h"
#include "../config.h"

static const char *const labels[] = {"PLAY", "SETTINGS", "EXIT"};
static const MenuAction actions[] = {MENU_ACTION_PLAY, MENU_ACTION_SETTINGS, MENU_ACTION_EXIT};

static UiMenu *menu = NULL;

static UiMenu *get_menu(void) {
    if (menu != NULL) return menu;
    int y = (SCREEN_H - MENU_TITLE_H - 3 * (MENU_BTN_H + MENU_BTN_GAP) - MENU_BTN_GAP) / 2;
    menu = ui_menu_create(SCREEN_W / 2, y, MENU_BTN_W, MENU_BTN_H, MENU_BTN_GAP,
                          GAME_TITLE_TEXT, labels, 3);
    return menu;
}

void menu_draw(void) {
    UiMenu *m = get_menu();
    if (m == NULL) return;
    ui_menu_draw(m, assets_get_font());
}

MenuAction menu_update(int16_t mouse_x, int16_t mouse_y, bool lb_click,
                       int nav_delta, bool confirm) {
    UiMenu *m = get_menu();
    if (m == NULL) return MENU_ACTION_NONE;
    int i = ui_menu_update(m, mouse_x, mouse_y, lb_click, nav_delta, confirm);
    if (i < 0) return MENU_ACTION_NONE;
    return actions[i];
}

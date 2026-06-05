#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    PAUSE_ACTION_NONE = 0,
    PAUSE_ACTION_RESUME,
    PAUSE_ACTION_HOW_TO_PLAY,
    PAUSE_ACTION_EXIT_MENU,
} PauseAction;

void pause_menu_draw(void);
PauseAction pause_menu_update(int16_t mouse_x, int16_t mouse_y, bool lb_click,
                              int nav_delta, bool confirm);

#endif /* PAUSE_MENU_H */

#ifndef CONTROLS_H
#define CONTROLS_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    CONTROLS_ACTION_NONE = 0,
    CONTROLS_ACTION_BACK,
} ControlsAction;

void controls_draw(void);
ControlsAction controls_update(int16_t mx, int16_t my, bool lb_click, bool confirm);

#endif /* CONTROLS_H */

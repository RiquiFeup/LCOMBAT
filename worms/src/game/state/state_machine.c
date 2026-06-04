#include "state_machine.h"
#include <lcom/lcf.h>
#include "../../drivers/timer/timer.h"
#include "../../engine/input/input.h"
#include "../../engine/graphics/renderer.h"
#include "../../menu/menu.h"
#include "../game_viewer.h"

static GameViewer *viewer;

static GameState state_splash(GameContext *context);
static GameState state_menu(GameContext *context);
static GameState state_settings(GameContext *context);
static GameState state_game(GameContext *context);
static GameState state_aim(GameContext *context);
static GameState state_flight(GameContext *context);
static GameState state_explosion(GameContext *context);
static GameState state_turn_end(GameContext *context);
static GameState state_pause(GameContext *context);
static GameState state_game_over(GameContext *context);

typedef GameState (*StateFunction)(GameContext *);

static StateFunction dispatch[STATE_COUNT] = {
    [STATE_SPLASH] = state_splash,
    [STATE_MENU] = state_menu,
    [STATE_SETTINGS] = state_settings,
    [STATE_GAME] = state_game,
    [STATE_AIM] = state_aim,
    [STATE_FLIGHT] = state_flight,
    [STATE_EXPLOSION] = state_explosion,
    [STATE_TURN_END] = state_turn_end,
    [STATE_PAUSE] = state_pause,
    [STATE_GAME_OVER] = state_game_over,
};

static void state_enter(GameContext *context, GameState state) {
    (void)context;
    (void)state;
}

static void state_exit(GameContext *context, GameState state) {
    (void)context;
    (void)state;
}

static void collect_events(EventQueue *eventQueue, uint32_t irqs, uint32_t kbd_bit, uint32_t mouse_bit) {
    GameEvent event;

    if (irqs & kbd_bit) {
        input_handle_keyboard();
        InputKey key = input_get_last_key();
        event.type = (key == KEY_NONE) ? EVENT_KEY_UP : EVENT_KEY_DOWN;
        event.data.key = key;
        event_queue_push(eventQueue, &event);
    }

    if (irqs & mouse_bit) {
        input_handle_mouse();
        event.type = EVENT_MOUSE_MOVE;
        event.data.mouse.x = input_get_mouse_x();
        event.data.mouse.y = input_get_mouse_y();
        event.data.mouse.lb = input_is_mouse_lb();
        event.data.mouse.rb = input_is_mouse_rb();
        event_queue_push(eventQueue, &event);
    }
}

void state_machine_run(GameContext *context) {
    viewer = game_viewer_create();
    if (viewer == NULL) return;

    uint8_t kbd_bit, mouse_bit, timer_bit;
    if (input_init(&kbd_bit, &mouse_bit) != 0) { 
        game_viewer_destroy(viewer); 
        return; 
    }
    if (timer_subscribe_int(&timer_bit) != 0) { 
        input_cleanup(); 
        game_viewer_destroy(viewer); 
        return; 
    }

    uint32_t irq_kbd = BIT(kbd_bit);
    uint32_t irq_mouse = BIT(mouse_bit);
    uint32_t irq_timer = BIT(timer_bit);

    int r, ipc_status;
    message msg;

    EventQueue *eventQueue = game_context_get_queue(context);
    GameState cur = STATE_SPLASH;
    state_enter(context, cur);

    bool run = true;
    while (run) {
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;

        if (is_ipc_notify(ipc_status) && _ENDPOINT_P(msg.m_source) == HARDWARE) {
            collect_events(eventQueue, msg.m_notify.interrupts, irq_kbd, irq_mouse);

            if (msg.m_notify.interrupts & irq_timer) {
                timer_int_handler();

                GameEvent event;
                event.type = EVENT_TICK;
                event_queue_push(eventQueue, &event);

                GameState next = dispatch[cur](context);
                if (next != cur) {
                    state_exit(context, cur);
                    state_enter(context, next);
                }
                cur = next;
                if (cur == STATE_GAME_OVER) run = false;
                
                game_viewer_draw(viewer, context);
            }
        }
    }

    timer_unsubscribe_int();
    input_cleanup();
    game_viewer_destroy(viewer);
    viewer = NULL;
}

static GameState state_splash(GameContext *context) {
    (void)context;
    return STATE_SPLASH;
}

static GameState state_menu(GameContext *context) {
    EventQueue *queue = game_context_get_queue(context);

    bool lb_click = false;
    int nav_delta = 0;
    bool confirm = false;

    GameEvent event;
    while (!event_queue_empty(queue)) {
        event_queue_pop(queue, &event);

        if (event.type == EVENT_KEY_DOWN) {
            if (event.data.key == KEY_UP) nav_delta = -1;
            else if (event.data.key == KEY_DOWN) nav_delta = 1;
            else if (event.data.key == KEY_ENTER || event.data.key == KEY_SPACE) confirm = true;
        }

        if (event.type == EVENT_MOUSE_MOVE && event.data.mouse.lb) lb_click = true;
    }

    MenuAction action = menu_update(input_get_mouse_x(), input_get_mouse_y(), lb_click, nav_delta, confirm);

    renderer_clear();
    menu_draw();
    renderer_flip();

    if (action == MENU_ACTION_PLAY) return STATE_GAME;
    if (action == MENU_ACTION_SETTINGS) return STATE_SETTINGS;
    if (action == MENU_ACTION_EXIT) return STATE_GAME_OVER;
    return STATE_MENU;
}

static GameState state_settings(GameContext *context) {
    (void)context;
    return STATE_SETTINGS;
}

static GameState state_game(GameContext *context) {
    (void)context;
    return STATE_AIM;
}

static GameState state_aim(GameContext *context) {
    (void)context;
    return STATE_AIM;
}

static GameState state_flight(GameContext *context) {
    (void)context;
    return STATE_FLIGHT;
}

static GameState state_explosion(GameContext *context) {
    (void)context;
    return STATE_TURN_END;
}

static GameState state_turn_end(GameContext *context) {
    (void)context;
    return STATE_AIM;
}

static GameState state_pause(GameContext *context) {
    (void)context;
    return STATE_PAUSE;
}

static GameState state_game_over(GameContext *context) {
    (void)context;
    return STATE_GAME_OVER;
}

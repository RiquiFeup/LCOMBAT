#include "state_machine.h"
#include <lcom/lcf.h>
#include "../../drivers/timer/timer.h"

static GameState state_splash(GameContext *context, EventQueue *EventQueue);
static GameState state_menu(GameContext *context, EventQueue *EventQueue);
static GameState state_settings(GameContext *context, EventQueue *EventQueue);
static GameState state_game(GameContext *context, EventQueue *EventQueue);
static GameState state_aim(GameContext *context, EventQueue *EventQueue);
static GameState state_flight(GameContext *context, EventQueue *EventQueue);
static GameState state_explosion(GameContext *context, EventQueue *EventQueue);
static GameState state_turn_end(GameContext *context, EventQueue *EventQueue);
static GameState state_pause(GameContext *context, EventQueue *EventQueue);
static GameState state_game_over(GameContext *context, EventQueue *EventQueue);

typedef GameState (*StateFunction)(GameContext *, EventQueue *);

static StateFunction dispatch[STATE_COUNT] = {
    [STATE_SPLASH] = state_splash,
    [STATE_MENU] = state_menu,
    [STATE_SETTINGS] = state_settings,
    [STATE_GAME]= state_game,
    [STATE_AIM]= state_aim,
    [STATE_FLIGHT]=state_flight,
    [STATE_EXPLOSION] = state_explosion,
    [STATE_TURN_END]= state_turn_end,
    [STATE_PAUSE] = state_pause,
    [STATE_GAME_OVER] = state_game_over,
};

static void state_enter(GameContext *context, GameState state) {}

static void state_exit(GameContext *context, GameState state) {}

static void collect_events(EventQueue *eventQueue, uint32_t irqs, uint32_t kbd_bit, uint32_t mouse_bit) {
    
    GameEvent event;

    if (irqs & kbd_bit) {
        input_handle_keyboard();
        InputKey key = input_get_last_key();

        event.type = (key == KEY_NONE) ?  EVENT_KEY_UP : EVENT_KEY_DOWN;
        event.key = key;
        event_queue_push(eventQueue, &event);
    }
    if (irqs & mouse_bit) {
        input_handle_mouse();
        event.type = EVENT_MOUSE_MOVE;
        event.mouse.x = input_get_mouse_x();
        event.mouse.y = input_get_mouse_y();
        event.mouse.lb = input_is_mouse_lb();
        event.mouse.rb = input_is_mouse_rb();                    
        event_queue_push(eventQueue, &event);
    }
}

void state_machine_run(GameContext *context) {
    EventQueue *eventQueue = game_context_get_queue(context);
    GameState cur = STATE_SPLASH;
    state_enter(context, cur);

    uint8_t kbd_bit, mouse_bit, timer_bit;
    input_init(&kbd_bit, &mouse_bit);
    timer_subscribe_int(&timer_bit);

    uint32_t irq_kbd   = BIT(kbd_bit);
    uint32_t irq_mouse = BIT(mouse_bit);
    uint32_t irq_timer = BIT(timer_bit);

    int r, ipc_status;
    message msg;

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

                GameState next = dispatch[cur](context, eventQueue);
                if (next != cur) {
                    state_exit(context, cur);
                    state_enter(context, next);
                }
                cur = next;
                if (cur == STATE_GAME_OVER) run = false;
            }
        }
    }

    timer_unsubscribe_int();
    input_cleanup();
}

static GameState state_splash(GameContext *context, EventQueue *eventQueue) {
    (void)context; (void)eventQueue;
    return STATE_SPLASH;
}

static GameState state_menu(GameContext *context, EventQueue *eventQueue) {
    (void)context; (void)eventQueue;
    return STATE_MENU;
}

static GameState state_settings(GameContext *context, EventQueue *eventQueue) {
    (void)context; (void)eventQueue;
    return STATE_SETTINGS;
}

static GameState state_game(GameContext *context, EventQueue *eventQueue) {
    (void)context; (void)eventQueue;
    return STATE_AIM;
}

static GameState state_aim(GameContext *context, EventQueue *eventQueue) {
    (void)context; (void)eventQueue;
    return STATE_AIM;
}

static GameState state_flight(GameContext *context, EventQueue *eventQueue) {
    (void)context; (void)eventQueue;
    return STATE_FLIGHT;
}

static GameState state_explosion(GameContext *context, EventQueue *eventQueue) {
    (void)context; (void)eventQueue;
    return STATE_TURN_END;
}

static GameState state_turn_end(GameContext *context, EventQueue *eventQueue) {
    (void)context; (void)eventQueue;
    return STATE_AIM;
}

static GameState state_pause(GameContext *context, EventQueue *eventQueue) {
    (void)context; (void)eventQueue;
    return STATE_PAUSE;
}

static GameState state_game_over(GameContext *context, EventQueue *eventQueue) {
    (void)context; (void)eventQueue;
    return STATE_GAME_OVER;
}

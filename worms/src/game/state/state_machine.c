#include "state_machine.h"
#include <lcom/lcf.h>
#include <math.h>
#include "../../engine/input/input.h"
#include "../../engine/graphics/renderer.h"
#include "../../menu/menu.h"
#include "../game_viewer.h"
#include "../game_controller.h"
#include "../worm/worm_controller.h"
#include "../../config.h"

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
    return STATE_MENU;
}

static GameState state_menu(GameContext *context) {
    EventQueue *queue = game_context_get_queue(context);
    static int nav_cooldown = 0;
    if (nav_cooldown > 0) nav_cooldown--;

    bool lb_click = false;
    int nav_delta = 0;
    bool confirm = false;

    GameEvent event;
    while (!event_queue_empty(queue)) {
        event_queue_pop(queue, &event);

        if (event.type == EVENT_KEY_DOWN) {
            if (nav_cooldown == 0) {
                if (event.data.key == KEY_UP) { nav_delta = -1; nav_cooldown = 15; }
                else if (event.data.key == KEY_DOWN) { nav_delta = 1; nav_cooldown = 15; }
            }
            if (event.data.key == KEY_ENTER || event.data.key == KEY_SPACE) confirm = true;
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
    EventQueue *queue = game_context_get_queue(context);
    Cursor *cursor = game_context_get_cursor(context);
    int current = game_context_get_current_player(context);
    Worm *active_worm = game_context_get_worm(context, current);

    WormCommand cmd = WORM_COMMAND_NONE;

    GameEvent event;
    while (!event_queue_empty(queue)) {
        event_queue_pop(queue, &event);
        game_controller_handle_event(context, &event);

        if (event.type == EVENT_KEY_DOWN) {
            if (event.data.key == KEY_ESC) return STATE_PAUSE;
            cmd = worm_controller_command_from_key(event.data.key);
        }
    }

    worm_controller_apply_command(active_worm, cmd);

    if (cmd == WORM_COMMAND_MOVE_LEFT) {
        worm_set_state(active_worm, WORM_WALK);
        worm_set_direction(active_worm, WORM_DIR_LEFT);
    } else if (cmd == WORM_COMMAND_MOVE_RIGHT) {
        worm_set_state(active_worm, WORM_WALK);
        worm_set_direction(active_worm, WORM_DIR_RIGHT);
    } else if (cmd == WORM_COMMAND_JUMP) {
        worm_set_state(active_worm, WORM_JUMP);
    } else {
        worm_set_state(active_worm, WORM_IDLE);
    }

    if (cursor_consume_left_click(cursor)) {
        float dx = cursor_get_x(cursor) - (worm_get_x(active_worm) + WORM_HITBOX_WIDTH / 2);
        float dy = cursor_get_y(cursor) - (worm_get_y(active_worm) + WORM_HITBOX_HEIGHT / 2);
        float dist = sqrtf(dx * dx + dy * dy);
        if (dist < 1.0f) dist = 1.0f;
        int32_t vx = (int32_t)(dx / dist * PROJECTILE_SPEED);
        int32_t vy = (int32_t)(dy / dist * PROJECTILE_SPEED);
        Projectile *p = projectile_create(
            worm_get_x(active_worm) + WORM_HITBOX_WIDTH / 2,
            worm_get_y(active_worm),
            vx, vy, 8, 8, 25
        );
        game_context_set_projectile(context, p);
        return STATE_FLIGHT;
    }

    if (game_context_ticks_left(context) == 0) return STATE_TURN_END;

    game_viewer_draw(viewer, context);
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

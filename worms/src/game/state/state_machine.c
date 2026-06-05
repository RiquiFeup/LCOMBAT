#include "state_machine.h"
#include <lcom/lcf.h>
#include <math.h>
#include <stddef.h>
#include "../../engine/input/input.h"
#include "../../engine/graphics/renderer.h"
#include "../../menu/menu.h"
#include "../game_viewer.h"
#include "../game_controller.h"
#include "../worm/worm_controller.h"
#include "../weapons/bazooka/bazooka_controller.h"
#include "../../config.h"
#include "../../engine/physics/hitbox.h"

static GameViewer *viewer;
static int pause_cooldown = 0;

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
    [STATE_QUIT] = state_game_over,
};

static void state_enter(GameContext *context, GameState state) {
    (void)context;
    if (state == STATE_PAUSE) pause_cooldown = 30;
}

static void state_exit(GameContext *context, GameState state) {
    (void)context;
    (void)state;
}

static void collect_events(EventQueue *eventQueue, uint32_t irqs, uint32_t kbd_bit, uint32_t mouse_bit) {
    GameEvent event;

    if (irqs & kbd_bit) {
        input_handle_keyboard();
    }

    if (irqs & mouse_bit) {
        int16_t px = input_get_mouse_x(), py = input_get_mouse_y();
        bool plb = input_is_mouse_lb(), prb = input_is_mouse_rb();

        input_handle_mouse();

        int16_t nx = input_get_mouse_x(), ny = input_get_mouse_y();
        bool nlb = input_is_mouse_lb(), nrb = input_is_mouse_rb();

        if (nx != px || ny != py || nlb != plb || nrb != prb) {
            event.type = EVENT_MOUSE_MOVE;
            event.data.mouse.x = nx;
            event.data.mouse.y = ny;
            event.data.mouse.lb = nlb;
            event.data.mouse.rb = nrb;
            event_queue_push(eventQueue, &event);
        }
    }
}

static bool select_current_team_worm_at_cursor(GameContext *context, const Cursor *cursor) {
    if (context == NULL || cursor == NULL) return false;

    int16_t cursor_x = cursor_get_x(cursor);
    int16_t cursor_y = cursor_get_y(cursor);
    if (cursor_x < 0 || cursor_y < 0) return false;

    int current_team = game_context_get_current_team(context);
    for (int i = 0; i < MAX_WORMS; i++) {
        Worm *worm = game_context_get_worm(context, i);
        if (game_context_get_worm_team(i) != current_team || !worm_is_alive(worm)) continue;

        Hitbox hitbox = worm_get_hitbox(worm);
        if (hitbox_contains_point(&hitbox, (uint16_t) cursor_x, (uint16_t) cursor_y)) {
            return game_context_select_worm(context, i) == 0;
        }
    }

    return false;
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

    uint32_t irq_kbd   = BIT(kbd_bit);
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
            if (input_is_key_pressed(KEY_ESC)) run = false;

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
                if (cur == STATE_QUIT) run = false;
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
        if (event.type == EVENT_MOUSE_MOVE && event.data.mouse.lb) lb_click = true;
    }

    if (nav_cooldown == 0) {
        if (input_is_key_pressed(KEY_UP))        { nav_delta = -1; nav_cooldown = 15; }
        else if (input_is_key_pressed(KEY_DOWN)) { nav_delta =  1; nav_cooldown = 15; }
    }
    confirm = input_is_key_pressed(KEY_ENTER) || input_is_key_pressed(KEY_SPACE);

    MenuAction action = menu_update(input_get_mouse_x(), input_get_mouse_y(), lb_click, nav_delta, confirm);

    renderer_clear();
    menu_draw();
    renderer_flip();

    if (action == MENU_ACTION_PLAY) return STATE_GAME;
    if (action == MENU_ACTION_SETTINGS) return STATE_SETTINGS;
    if (action == MENU_ACTION_EXIT) return STATE_QUIT;
    return STATE_MENU;
}

static GameState state_settings(GameContext *context) {
    EventQueue *queue = game_context_get_queue(context);

    GameEvent event;
    while (!event_queue_empty(queue)) {
        event_queue_pop(queue, &event);
    }

    if (input_is_key_pressed(KEY_ESC)) return STATE_MENU;
    return STATE_SETTINGS;
}

static GameState state_game(GameContext *context) {
    (void)context;
    return STATE_AIM;
}

static GameState state_aim(GameContext *context) {
    EventQueue *queue = game_context_get_queue(context);
    Cursor *cursor = game_context_get_cursor(context);
    Worm *active_worm = game_context_get_active_worm(context);

    static bool prev_key1 = false, prev_key2 = false;

    GameEvent event;
    while (!event_queue_empty(queue)) {
        event_queue_pop(queue, &event);
        game_controller_handle_event(context, &event);
    }

    if (input_is_key_pressed(KEY_ESC)) return STATE_PAUSE;
    if (active_worm == NULL || !worm_is_alive(active_worm)) return STATE_GAME_OVER;

    bool left_click = cursor_consume_left_click(cursor);
    WormState wormState = worm_get_state(active_worm);

    if (left_click && wormState == WORM_WEAPON_PULL) {
        bazooka_controller_fire(context,
            worm_get_x(active_worm), worm_get_y(active_worm),
            cursor_get_x(cursor), cursor_get_y(cursor));
        return STATE_FLIGHT;
    }

    if (left_click && select_current_team_worm_at_cursor(context, cursor)) {
        active_worm = game_context_get_active_worm(context);
        if (active_worm == NULL || !worm_is_alive(active_worm)) return STATE_GAME_OVER;
        wormState = worm_get_state(active_worm);
    }

    bool key1 = input_is_key_pressed(KEY_1);
    bool key2 = input_is_key_pressed(KEY_2);
    if (key1 && !prev_key1) worm_controller_apply_command(active_worm, WORM_COMMAND_EQUIP_BAZOOKA);
    if (key2 && !prev_key2) worm_controller_apply_command(active_worm, WORM_COMMAND_EQUIP_GRENADE);
    prev_key1 = key1;
    prev_key2 = key2;
    wormState = worm_get_state(active_worm);

    if (wormState != WORM_WEAPON_PULL && wormState != WORM_WEAPON_HOLD && wormState != WORM_WEAPON_RETRACT) {
        worm_controller_apply_keys(active_worm);

        if (input_is_key_pressed(KEY_LEFT)) {
            worm_set_state(active_worm, WORM_WALK);
            worm_set_direction(active_worm, WORM_DIR_LEFT);
        } else if (input_is_key_pressed(KEY_RIGHT)) {
            worm_set_state(active_worm, WORM_WALK);
            worm_set_direction(active_worm, WORM_DIR_RIGHT);
        } else if (input_is_key_pressed(KEY_SPACE)) {
            worm_set_state(active_worm, WORM_JUMP);
        } else {
            worm_set_state(active_worm, WORM_IDLE);
        }
    }

    if (game_context_ticks_left(context) == 0) return STATE_TURN_END;

    game_viewer_draw(viewer, context);
    return STATE_AIM;
}

static GameState state_flight(GameContext *context) {
    EventQueue *queue = game_context_get_queue(context);

    GameEvent event;
    while (!event_queue_empty(queue)) {
        event_queue_pop(queue, &event);
        game_controller_handle_event(context, &event);
    }

    Bazooka *bazooka = game_context_get_bazooka(context);
    if (bazooka == NULL || !bazooka_is_active(bazooka)) return STATE_EXPLOSION;

    game_viewer_draw(viewer, context);
    return STATE_FLIGHT;
}

static GameState state_explosion(GameContext *context) {
    EventQueue *queue = game_context_get_queue(context);

    GameEvent event;
    while (!event_queue_empty(queue)) {
        event_queue_pop(queue, &event);
        game_controller_handle_event(context, &event);
    }

    for (int i = 0; i < MAX_EXPLOSIONS; i++) {
        Explosion *e = game_context_get_explosion(context, i);
        if (e != NULL && explosion_is_active(e)) {
            game_viewer_draw(viewer, context);
            return STATE_EXPLOSION;
        }
    }

    return STATE_TURN_END;
}

static GameState state_turn_end(GameContext *context) {
    if (!game_context_is_team_alive(context, 0) ||
        !game_context_is_team_alive(context, 1)) {
        return STATE_GAME_OVER;
    }

    game_context_next_team_turn(context);
    return STATE_AIM;
}

static GameState state_pause(GameContext *context) {
    EventQueue *queue = game_context_get_queue(context);

    if (pause_cooldown > 0) pause_cooldown--;

    GameEvent event;
    while (!event_queue_empty(queue)) {
        event_queue_pop(queue, &event);
    }

    if (pause_cooldown == 0 &&
        (input_is_key_pressed(KEY_ESC) || input_is_key_pressed(KEY_ENTER))) {
        return STATE_AIM;
    }

    game_viewer_draw(viewer, context);
    return STATE_PAUSE;
}

static GameState state_game_over(GameContext *context) {
    EventQueue *queue = game_context_get_queue(context);

    GameEvent event;
    while (!event_queue_empty(queue)) {
        event_queue_pop(queue, &event);
    }

    game_viewer_draw(viewer, context);

    if (input_is_key_pressed(KEY_ENTER) || input_is_key_pressed(KEY_ESC)) return STATE_QUIT;
    return STATE_GAME_OVER;
}

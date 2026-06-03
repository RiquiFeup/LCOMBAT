#include "state_machine.h"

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

static void collect_events(EventQueue *EventQueue) {
    (void)EventQueue;
}

void state_machine_run(GameContext *context) {
    GameState cur = STATE_SPLASH;
    state_enter(context, cur);
    /* TODO: these will be used once the real game loop is implemented */
    (void)dispatch;
    (void)state_exit;
    (void)collect_events;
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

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
    state_splash,
    state_menu,
    state_settings,
    state_game,
    state_aim,
    state_flight,
    state_explosion,
    state_turn_end,
    state_pause,
    state_game_over,
};

static void state_enter(GameContext *context, GameState state) {}

static void state_exit(GameContext *context, GameState state) {}

static void collect_events(EventQueue *EventQueue) {
    (void)EventQueue;
}

void state_machine_run(GameContext *context) {
    GameState cur = STATE_SPLASH;
    state_enter(context, cur);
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

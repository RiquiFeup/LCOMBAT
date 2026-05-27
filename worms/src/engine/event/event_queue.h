#ifndef EVENT_QUEUE_H
#define EVENT_QUEUE_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    EVENT_NONE,
    EVENT_KEY_DOWN,
    EVENT_KEY_UP,
    EVENT_MOUSE_MOVE,
    EVENT_MOUSE_BTN,
    EVENT_TICK
} EventType;

typedef struct {
    EventType type;
    union {
        uint8_t key;
        struct {
            int16_t x;
            int16_t y;
            uint8_t lb;
            uint8_t rb;
        } mouse;
    };
} GameEvent;

typedef struct EventQueue EventQueue;

EventQueue *event_queue_create(uint16_t capacity);
void event_queue_destroy(EventQueue *q);
int event_queue_push(EventQueue *q, GameEvent *event);
int event_queue_pop(EventQueue *q, GameEvent *event);
bool event_queue_empty(const EventQueue *q);
bool event_queue_full(const EventQueue *q);

#endif

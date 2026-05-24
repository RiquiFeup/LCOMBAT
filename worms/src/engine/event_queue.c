#include "event_queue.h"
#include <stdlib.h>

struct EventQueue { //ring buffer queue, muito basicamente um array circular
    GameEvent *events;
    uint16_t capacity;
    uint16_t head;
    uint16_t tail;
    uint16_t count;
};

EventQueue *event_queue_create(uint16_t capacity) {
    EventQueue *q = malloc(sizeof(EventQueue))

    q->events = malloc(sizeof(GameEvent) * capacity);

    q->capacity = capacity;
    q->head = 0;
    q->tail = 0;
    q->count = 0;
    return q;
}


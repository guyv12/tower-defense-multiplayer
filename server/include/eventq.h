#ifndef EVENTQ_H
#define EVENTQ_H

#include <stdbool.h>

typedef struct EventQueue EventQueue;

struct EventQueue
{
    
};


typedef enum EVENT_TYPE EVENT_TYPE;

enum EVENT_TYPE
{
    INSTANTIATE_TROOP,
    DEAL_DAMAGE,
    MOVE_TROOP,
    END
};


void init_eventq(EventQueue *const eventq);

void submit(EventQueue *const eventq);

void withdraw(EventQueue *const eventq);

bool empty(const EventQueue *const eventq);

#endif
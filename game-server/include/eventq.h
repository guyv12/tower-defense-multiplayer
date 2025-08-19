#ifndef EVENTQ_H
#define EVENTQ_H

#include "event.h"

#include <stdbool.h>
#include <pthread.h>

//--------------------------- Event Queue Struct -----------------------------

typedef struct EventNode EventNode;

struct EventNode
{
    Event event;
    EventNode *next;
};


typedef struct EventQueue EventQueue;

struct EventQueue
{
    EventNode *head;
    EventNode *tail;

    pthread_mutex_t qlock;
};


//------------------------- Event Queue Functions ----------------------------

void init_eventq(EventQueue *const eventq);

void submit(EventQueue *const eventq, const Event new_event);

Event withdraw(EventQueue *const eventq);

bool empty(const EventQueue *const eventq);

#endif
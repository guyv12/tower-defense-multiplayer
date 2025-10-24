#include "eventq.h"

#include <stdlib.h>

//------------------------- Event Queue Functions ----------------------------

void init_eventq(EventQueue *const eventq)
{
    eventq->head = NULL;
    eventq->tail = NULL;

    pthread_mutex_init(&eventq->qlock, NULL);
}


void submit(EventQueue *const eventq, const Event new_event)
{
    pthread_mutex_lock(&eventq->qlock);

    EventNode *new_node = (EventNode *)malloc(sizeof(EventNode));
    if (!new_node)
        return;
    new_node->event = new_event;
    new_node->next = NULL;

    // queue is empty
    if (!eventq->head)
    {
        eventq->head = new_node;
        eventq->tail = new_node;
    }

    else
        eventq->tail->next = new_node;

    eventq->tail = new_node;

    pthread_mutex_unlock(&eventq->qlock);
}


Event withdraw(EventQueue *const eventq)
{
    pthread_mutex_lock(&eventq->qlock);

    EventNode *node = eventq->head;
    Event event = node->event;

    eventq->head = eventq->head->next;
    free(node);

    pthread_mutex_unlock(&eventq->qlock);
    return event;
}


bool empty(const EventQueue *const eventq)
{
    return !eventq->head;
}

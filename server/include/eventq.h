#ifndef EVENTQ_H
#define EVENTQ_H


typedef struct EventQueue EventQueue;

struct EventQueue
{
    
};


void init_eventq(EventQueue *const eventq);

void submit(EventQueue *const eventq);

void withdraw(EventQueue *const eventq);

#endif
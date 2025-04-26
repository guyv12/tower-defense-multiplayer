#ifndef EVENTQ_H
#define EVENTQ_H

#include "game_data.h"

#include <stdbool.h>
#include <pthread.h>

//------------------------------ Event Struct --------------------------------

typedef enum EVENT_TYPE EVENT_TYPE;

enum EVENT_TYPE
{
    MOVE,
    END
};


typedef struct Event Event;

struct Event
{
    int client_id;

    EVENT_TYPE type;
    void *args;
};


//------------------------------- Event Args ---------------------------------

typedef struct MoveArgs MoveArgs;

struct MoveArgs
{
    int obj_id;
    int x;
    int y;
};


//--------------------------- Event Queue Struct -----------------------------

typedef struct EventQueue EventQueue;

struct EventQueue
{
    Event events[1000];
    int head;
    int tail;

    pthread_mutex_t qlock;
};


void init_eventq(EventQueue *const eventq);

void submit(EventQueue *const eventq, const Event new_event);

Event withdraw(EventQueue *const eventq);

bool empty(const EventQueue *const eventq);

void process_event(Event event, GameData *const game_data);

void handle_move(int obj_id, int x, int y, GameData *const game_data);

#endif
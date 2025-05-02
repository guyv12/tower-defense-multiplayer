#ifndef EVENTQ_H
#define EVENTQ_H

#include "game_data.h"

#include <stdbool.h>
#include <pthread.h>

//------------------------------ Event Struct --------------------------------

typedef enum EVENT_TYPE EVENT_TYPE;

enum EVENT_TYPE
{
    SPAWN,
    MOVE,
    DAMAGE,

    END,
    BROKEN
};


typedef struct Event Event;

struct Event
{
    int client_id;

    EVENT_TYPE type;
    void *args;
};


//------------------------------- Event Args ---------------------------------

typedef struct SpawnArgs SpawnArgs;

struct SpawnArgs
{
    int obj_id;
    int x;
    int y;
};


typedef struct MoveArgs MoveArgs;

struct MoveArgs
{
    int obj_id;
    int x;
    int y;
};


typedef struct DamageArgs DamageArgs;

struct DamageArgs
{
    int attacker_obj_id;
    int attacked_obj_id;

    int dmg_val;
};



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


//---------------------------- Event Functions -------------------------------

int allocate_args(Event *const event);

int parse_event(Event *const event, const char *const buffer);

void clear_event(Event event);

void process_event(Event event, GameData *const game_data);

void handle_spawn(int obj_id, GameData *const game_data);

void handle_damage(int obj_id, GameData *const game_data);

void handle_move(int obj_id, GameData *const game_data);


//------------------------- Event Queue Functions ----------------------------

void init_eventq(EventQueue *const eventq);

void submit(EventQueue *const eventq, const Event new_event);

Event withdraw(EventQueue *const eventq);

bool empty(const EventQueue *const eventq);

#endif
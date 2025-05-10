#ifndef EVENT_H
#define EVENT_H

#include "game_data.h"

//------------------------------ Event Struct --------------------------------

typedef enum EVENT_TYPE EVENT_TYPE;

enum EVENT_TYPE
{
    SPAWN_UNIT,
    KILL_UNIT,
    BUILD_TOWER,

    END,
    BROKEN
};


typedef struct Event Event;

struct Event
{
    uint8_t client_id;

    EVENT_TYPE type;
    void *args;
};


//------------------------------- Event Args ---------------------------------

typedef struct SpawnArgs SpawnArgs;

struct SpawnArgs
{
    uint32_t player_id;
    /* Unit type? */
};


typedef struct KillArgs KillArgs;

struct KillArgs
{
    uint32_t player_id;

    uint32_t obj_id;
};


typedef struct BuildArgs BuildArgs;

struct BuildArgs
{
    uint32_t player_id;

    int32_t x;
    int32_t y;
};


//---------------------------- Event Functions -------------------------------

void get_type(Event *const event, const char *const buffer);

int allocate_args(Event *const event);

void init_spawn_args(SpawnArgs *spawn_args, const char *const buffer);

void init_kill_args(KillArgs *kill_args, const char *const buffer);

int init_args(Event *const event, const char *const buffer);

int parse_event(Event *const event, const char *const buffer);

void clear_event(Event event);

char *process_event(Event event, GameData *const game_data);

void handle_spawn(SpawnArgs *args, GameData *const game_data, char *evnt_msg);

void handle_build(BuildArgs *args, GameData *const game_data, char * evnt_msg);

void handle_kill(KillArgs *args, GameData *const game_data, char *evnt_msg);

#endif
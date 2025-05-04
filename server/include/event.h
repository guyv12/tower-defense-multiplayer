#ifndef EVENT_H
#define EVENT_H

#include "game_data.h"

//------------------------------ Event Struct --------------------------------

typedef enum EVENT_TYPE EVENT_TYPE;

enum EVENT_TYPE
{
    SPAWN,
    DAMAGE,
    MOVE,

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
    uint32_t obj_id;

    uint16_t hp;
    int32_t x;
    int32_t y;
};


typedef struct DamageArgs DamageArgs;

struct DamageArgs
{
    uint32_t attacker_obj_id;
    uint16_t attacked_obj_id;

    uint16_t dmg_val;
};


typedef struct MoveArgs MoveArgs;

struct MoveArgs
{
    uint32_t obj_id;
    
    int32_t x;
    int32_t y;
};


//---------------------------- Event Functions -------------------------------

void get_type(Event *const event, const char *const buffer);

int allocate_args(Event *const event);

int parse_event(Event *const event, const char *const buffer);

void clear_event(Event event);

void process_event(Event event, GameData *const game_data);

void handle_spawn(SpawnArgs *args, GameData *const game_data);

void handle_damage(DamageArgs *args, GameData *const game_data);

void handle_move(MoveArgs *args, GameData *const game_data);

#endif
#ifndef EVENT_H
#define EVENT_H

#include "game_data_c_api.h"

//------------------------------ Event Struct --------------------------------

typedef enum EVENT_TYPE EVENT_TYPE;

enum EVENT_TYPE
{
    SPAWN_UNIT,
    DAMAGE_UNIT,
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
    
    uint16_t unit_type;
};


typedef struct DamageArgs DamageArgs;

struct DamageArgs
{
    uint32_t player_id;

    uint32_t obj_id;
    uint16_t dmg_val;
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

void init_damage_args(DamageArgs *kill_args, const char *const buffer);

int init_args(Event *const event, const char *const buffer);

int parse_event(Event *const event, const char *const buffer);

void clear_event(Event event);

char *process_event(Event event, GameData *const game_data);

void handle_spawn(Event event, GameData *const game_data, char *evnt_msg);

void handle_build(Event event, GameData *const game_data, char * evnt_msg);

void handle_damage(Event event, GameData *const game_data, char *evnt_msg);

// void build_spawn_message(const GameObject *const new_object, char *evnt_msg);

#endif
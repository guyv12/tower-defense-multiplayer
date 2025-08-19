#include "event.h"

#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

//---------------------------- Event Functions -------------------------------

void get_type(Event *const event, const char *const buffer)
{
    if (!buffer)
    {
        event->type = BROKEN;
        return;
    }


    switch(buffer[0])
    {
        case 'S':
            event->type = SPAWN_UNIT;
            break;

        case 'D':
            event->type = DAMAGE_UNIT;
            break;

        case 'B':
            event->type = BUILD_TOWER;
            break;

        case 'E':
            event->type = END;
            break;

        default:
            event->type = BROKEN;
    }
}


int allocate_args(Event *const event)
{
    switch(event->type)
    {
        case SPAWN_UNIT:
            event->args = malloc(sizeof(SpawnArgs));
            break;

        case DAMAGE_UNIT:
            event->args = malloc(sizeof(DamageArgs));
            break;

        case BUILD_TOWER:
            event->args = malloc(sizeof(BuildArgs));
            break;

        case END:
            return 0;

        case BROKEN:
        default:
            goto ErrorHandler;
    }

    if (!event->args)
        goto ErrorHandler;

    return 0;

ErrorHandler:
    return -1;
}


void init_spawn_args(SpawnArgs *spawn_args, const char *const buffer)
{
    uint32_t tmpu32;

    memcpy(&tmpu32, &buffer[1], sizeof(uint32_t));
    spawn_args->player_id = ntohl(tmpu32);
}


void init_damage_args(DamageArgs *kill_args, const char *const buffer)
{
    uint32_t tmpu32;

    memcpy(&tmpu32, &buffer[1], sizeof(uint32_t));
    kill_args->obj_id = ntohl(tmpu32);
}


void init_build_args(BuildArgs *build_args, const char *const buffer)
{
    uint32_t tmpu32;
    int32_t tmp32;

    memcpy(&tmpu32, &buffer[1], sizeof(uint32_t));
    build_args->player_id = ntohl(tmpu32);

    memcpy(&tmp32, &buffer[5], sizeof(int32_t));
    build_args->x = ntohl(tmp32);

    memcpy(&tmp32, &buffer[9], sizeof(int32_t));
    build_args->y = ntohl(tmp32);
}


int init_args(Event *const event, const char *const buffer)
{
    if (event->type == BROKEN)
        goto ErrorHandler;
        
        
    switch(event->type)
    {
        case SPAWN_UNIT:
            SpawnArgs *spawn_args = (SpawnArgs *)event->args;
            init_spawn_args(spawn_args, buffer);
            break;

        case DAMAGE_UNIT:
            DamageArgs *damage_args = (DamageArgs *)event->args;
            init_damage_args(damage_args, buffer);
            break;

        case BUILD_TOWER:
            BuildArgs *build_args = (BuildArgs *)event->args;
            init_build_args(build_args, buffer);
            break;

        case END:
            return 0;

        default:
            goto ErrorHandler;
    }

    return 0;

ErrorHandler:
    return -1;
}


int parse_event(Event *const event, const char *const buffer)
{
    get_type(event, buffer);
    int alloc_result = allocate_args(event);
    int init_result = init_args(event, buffer);

    if (event->type == BROKEN || alloc_result == -1 || init_result == -1)
        goto ErrorHandler;

    return 0;

ErrorHandler:
    return -1;
}


void clear_event(Event event)
{
    free(event.args);
}


char *process_event(Event event, GameData *const game_data)
{
    static char evnt_msg[64];
    memset(evnt_msg, 0, 64);

    if (!event.args)
        event.type = BROKEN;

    switch(event.type)
    {
        case SPAWN_UNIT:
            handle_spawn(event, game_data, evnt_msg);
            break;

        case DAMAGE_UNIT:
            handle_damage(event, game_data, evnt_msg);
            break;

        case BUILD_TOWER:
            handle_build(event, game_data, evnt_msg);
            break;

        case END:
            /* handle disconnection */
            break;

        case BROKEN:
            break;
    }

    // proper free of the event args
    clear_event(event);
    
    return evnt_msg;
}


void handle_spawn(Event event, GameData *const game_data, char *evnt_msg)
{
    SpawnArgs *spawn_args = (SpawnArgs *)event.args;

    GameObject *new_obj = (GameObject *)malloc(sizeof(GameObject));

    // id's
    new_obj->owner_id = event.client_id;
    new_obj->id = get_new_id(game_data);

    // hp and speed
    init_stats(new_obj, spawn_args->unit_type);

    // position
    new_obj->x = game_data->game_map.spawn_point.x;
    new_obj->y = game_data->game_map.spawn_point.y;

    for (int i = 0; i < game_data->player_count; i++)
    {
        if (event.client_id != i)
            push_back(&game_data->players_maps[i], new_obj);
    }

    build_spawn_message(new_obj, evnt_msg);
}


void handle_build(Event event, GameData *const game_data, char *evnt_msg)
{

}


void handle_damage(Event event, GameData *const game_data, char *evnt_msg)
{

}


void build_spawn_message(const GameObject *const new_object, char *evnt_msg)
{
    evnt_msg[0] = 'S';
    char *serialized = serialize_game_object(new_object);

    memcpy(evnt_msg + 1, serialized, 15);
}
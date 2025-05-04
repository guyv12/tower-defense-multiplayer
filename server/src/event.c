#include "event.h"

#include <stdlib.h>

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
            event->type = SPAWN;
            break;

        case 'D':
            event->type = DAMAGE;
            break;

        case 'M':
            event->type = MOVE;
            break;

        default:
            event->type = BROKEN;
    }
}


int allocate_args(Event *const event)
{
    switch(event->type)
    {
        case SPAWN:
            event->args = malloc(sizeof(SpawnArgs));
            break;

        case DAMAGE:
            event->args = malloc(sizeof(DamageArgs));
            break;

        case MOVE:
            event->args = malloc(sizeof(MoveArgs));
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


int init_args(Event *const event, const char *const buffer)
{
    if (event->type == BROKEN)
        goto ErrorHandler;

    char *values = (buffer + 1);

    switch(event->type)
    {
        case SPAWN:
            SpawnArgs *spawn_args = (SpawnArgs *)event->args;
            spawn_args->obj_id = values[0];
            spawn_args->hp = values[1];
            spawn_args->x = values[2];
            spawn_args->y = values[3];
            break;

        case DAMAGE:
            DamageArgs *damage_args = (DamageArgs *)event->args;
            damage_args->attacker_obj_id = values[0];
            damage_args->attacked_obj_id = values[1];
            damage_args->dmg_val = values[2];
            break;

        case MOVE:
            MoveArgs *move_args = (MoveArgs *)event->args;
            move_args->obj_id = values[0];
            move_args->x = values[1];
            move_args->y = values[2];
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


void process_event(Event event, GameData *const game_data)
{
    if (!event.args)
        event.type = BROKEN;

    switch(event.type)
    {
        case SPAWN:
            SpawnArgs *spawn_args = (SpawnArgs *)event.args;
            handle_spawn(spawn_args, game_data);
            break;

        case DAMAGE:
            DamageArgs *damage_args = (DamageArgs *)event.args;
            handle_damage(damage_args, game_data);
            break;

        case MOVE:
            MoveArgs *move_args = (MoveArgs *)event.args;
            handle_move(move_args, game_data);
            break;

        case END:
            /* handle disconnection */
            break;

        case BROKEN:
            break;
    }

    // proper free of the event args
    clear_event(event);
}


void handle_spawn(SpawnArgs *args, GameData *const game_data)
{
    GameObject *new_object = malloc(sizeof(GameObject));

    new_object->id = args->obj_id;
    new_object->hp = args->hp;
    new_object->x = args->x;
    new_object->y = args->y;

    push_back(&game_data->objects, new_object);
}


void handle_damage(DamageArgs *args, GameData *const game_data)
{
    GameObject *damaged_object = get_game_obj(&game_data->objects, args->attacked_obj_id),
               *attacker_object = get_game_obj(&game_data->objects, args->attacker_obj_id);
    
    /* TEST CORRECTNESS */

    damaged_object->hp = (damaged_object->hp > args->dmg_val) ? damaged_object->hp - args->dmg_val : 0;

    if (damaged_object->hp == 0)
        remove_game_obj(&game_data->objects, damaged_object->id);
}


void handle_move(MoveArgs *args, GameData *const game_data)
{
    GameObject *moved_object = get_game_obj(&game_data->objects, args->obj_id);

    /* TEST CORRECTNESS */

    moved_object->x = args->x;
    moved_object->y = args->y;
}

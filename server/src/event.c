#include "event.h"

#include <stdlib.h>

//---------------------------- Event Functions -------------------------------

int allocate_args(Event *const event)
{
    switch(event->type)
    {
        case SPAWN:
            event->args = malloc(sizeof(SpawnArgs));
            break;

        case MOVE:
            event->args = malloc(sizeof(MoveArgs));
            break;

        case DAMAGE:
            event->args = malloc(sizeof(DamageArgs));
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


int parse_event(Event *const event, const char *const buffer)
{
    event->type = MOVE;
    int alloc_result = allocate_args(event);

    if (event->type == BROKEN || alloc_result == -1)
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
    switch(event.type)
    {
        case SPAWN:
            if (!event.args)
                break;
                
            SpawnArgs *spawn_args = (SpawnArgs *)event.args;
            /* handle_spawn() */
            break;

        case DAMAGE:
            if (!event.args)
                break;
            
            DamageArgs *damage_args = (DamageArgs *)event.args;
            /* handle_damage() */
            break;

        case MOVE:
            if (!event.args)
                break;
                
            MoveArgs *move_args = (MoveArgs *)event.args;
            handle_move(move_args->obj_id, game_data);
            break;

        case END:
            /* handle disconnection */
            break;
    }

    // proper free of the event
    clear_event(event);
}


void handle_spawn(int obj_id, GameData *const game_data)
{

}


void handle_damage(int obj_id, GameData *const game_data)
{

}


void handle_move(int obj_id, GameData *const game_data)
{

}
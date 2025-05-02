#include "eventq.h"

#include <stdlib.h>

void init_eventq(EventQueue *const eventq)
{
    eventq->head = 0;
    eventq->tail = 0;

    pthread_mutex_init(&eventq->qlock, NULL);
}


void submit(EventQueue *const eventq, const Event new_event)
{
    // TODO wrap around the array

    pthread_mutex_lock(&eventq->qlock);

    eventq->events[++eventq->tail] = new_event;

    pthread_mutex_unlock(&eventq->qlock);
}


Event withdraw(EventQueue *const eventq)
{
    // TODO wrap around the array
    
    pthread_mutex_lock(&eventq->qlock);

    Event event = eventq->events[eventq->head++];

    pthread_mutex_unlock(&eventq->qlock);
    return event;
}


bool empty(const EventQueue *const eventq)
{
    return eventq->head == eventq->tail;
}


void clear_event(Event event)
{
    free(event.args);
}


void process_event(Event event, GameData *const game_data)
{
    switch(event.type)
    {
        case MOVE:
            if (!event.args)
                break;
                
            MoveArgs *move_args = (MoveArgs *)event.args;
            handle_move(move_args->obj_id, move_args->x, move_args->y, game_data);
            break;

        case END:
            /* handle disconnection */
            break;
    }

    // proper free of the event
    clear_event(event);
}


void handle_move(int obj_id, int x, int y, GameData *const game_data)
{
    // todo kurwa cos zeby to skurwysynstwo dzialalo ni
    if (obj_id = 1)
    {
        game_data->x1 = x;
        game_data->y1 = y;
    }

    else
    {
        game_data->x2 = x;
        game_data->y2 = y;
    }
}
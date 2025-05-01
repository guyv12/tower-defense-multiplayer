#include "eventq.h"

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


//------------------------- Event Queue Functions ----------------------------

void init_eventq(EventQueue *const eventq)
{
    eventq->head = NULL;
    eventq->tail = NULL;

    pthread_mutex_init(&eventq->qlock, NULL);
}


void submit(EventQueue *const eventq, const Event new_event)
{
    pthread_mutex_lock(&eventq->qlock);

    EventNode *new_node = (EventNode *)malloc(sizeof(EventNode));
    if (!new_node)
        return;
    new_node->event = new_event;
    new_node->next = NULL;

    // queue is empty
    if (!eventq->head)
    {
        eventq->head = new_node;
        eventq->tail = new_node;
    }

    else
        eventq->tail->next = new_node;

    eventq->tail = new_node;

    pthread_mutex_unlock(&eventq->qlock);
}


Event withdraw(EventQueue *const eventq)
{
    pthread_mutex_lock(&eventq->qlock);

    EventNode *node = eventq->head;
    Event event = node->event;

    eventq->head = eventq->head->next;
    free(node);

    pthread_mutex_unlock(&eventq->qlock);
    return event;
}


bool empty(const EventQueue *const eventq)
{
    return !eventq->head;
}

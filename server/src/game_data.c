#include "game_data.h"

#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>

char *serialize_game_object(const GameObject *const game_obj)
{
    // 14 bytes = 3 * dword + word
    static char buffer[14];
    size_t offset = 0;

    uint32_t net_id = htonl(game_obj->id);
    memcpy(buffer + offset, &net_id, sizeof(net_id));
    offset += sizeof(net_id);

    uint16_t net_hp = htons(game_obj->hp);
    memcpy(buffer + offset, &net_hp, sizeof(net_hp));
    offset += sizeof(net_hp);

    uint32_t net_x = htonl(game_obj->x);
    memcpy(buffer + offset, &net_x, sizeof(net_x));
    offset += sizeof(net_x);

    uint32_t net_y = htonl(game_obj->y);
    memcpy(buffer + offset, &net_y, sizeof(net_y));

    return buffer;
}


void init_vect(GameVector *const vec)
{
    vec->size = 0;

    vec->capacity = 4;
    vec->data = malloc(vec->capacity * sizeof(GameObject *));

    pthread_mutex_init(&vec->vlock, NULL);
}


void free_vect(GameVector *const vec)
{
    for (size_t i = 0; i < vec->size; i++)
        free(vec->data[i]);
        
    free(vec->data);

    pthread_mutex_destroy(&vec->vlock);
}


void push_back(GameVector *const vec, GameObject *data)
{
    pthread_mutex_lock(&vec->vlock);

    if (vec->size == vec->capacity) 
    {
        vec->capacity *= 2;
        vec->data = realloc(vec->data, vec->capacity * sizeof(GameObject *));
    }

    vec->data[vec->size++] = data;

    pthread_mutex_unlock(&vec->vlock);
}


void remove_game_obj(GameVector *const vec, int obj_id)
{
    pthread_mutex_lock(&vec->vlock);

    for (size_t i = 0; i < vec->size; i++)
    {
        GameObject *obj = vec->data[i];

        if (obj->id == obj_id)
        {
            free(obj);

            void *src = (char *)vec->data + (i + 1) * sizeof(GameObject *);
            void *dst = (char *)vec->data + i * sizeof(GameObject *);
            size_t bytes_to_move = (vec->size - i - 1) * sizeof(GameObject *);
            memmove(dst, src, bytes_to_move);
    
            vec->size--;

            pthread_mutex_unlock(&vec->vlock);
            return;
        }
    }

    pthread_mutex_unlock(&vec->vlock);
}


GameObject *get_game_obj(GameVector *const vec, int obj_id)
{
    pthread_mutex_lock(&vec->vlock);

    for (size_t i = 0; i < vec->size; i++)
    {
        GameObject *obj = vec->data[i];

        if (obj->id == obj_id)
        {
            pthread_mutex_unlock(&vec->vlock);
            return obj;
        }
    }

    pthread_mutex_unlock(&vec->vlock);
    return NULL;
}


void init_game_data(GameData *const game_data)
{
   init_vect(&game_data->objects);
}


char *serialize_game_data(const GameData *const game_data)
{
    size_t obj_size = 14;
    size_t total = game_data->objects.size * obj_size;

    char *buffer = calloc(total, 1);
    if (!buffer) 
        return NULL;

    size_t offset = 0;

    for (size_t i = 0; i < game_data->objects.size; i++)
    {
        GameObject *obj = game_data->objects.data[i];

        char *serialized = serialize_game_object(obj);
        memcpy(buffer + offset, serialized, obj_size);
        offset += obj_size;
    }

    return buffer;
}

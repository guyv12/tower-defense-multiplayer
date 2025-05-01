#include "game_data.h"

#include <stdio.h>

void init_vect(Vector *const vec, size_t elem_size)
{
    vec->size = 0;

    vec->capacity = 4;
    vec->data = malloc(vec->capacity * elem_size);

    vec->elem_size = elem_size;
}


void push_back(Vector *const vec, void *data)
{
    if (vec->size == vec->capacity) 
    {
        vec->capacity *= 2;
        vec->data = realloc(vec->data, vec->capacity * vec->elem_size);
    }

    void *dest = (char *)vec->data + vec->size * vec->elem_size;
    memcpy(dest, data, vec->elem_size);
    vec->size++;
}


void remove_game_obj(Vector *const vec, int obj_id)
{
    if (vec->elem_size != sizeof(GameObject))
        return;

    for (size_t i = 0; i < vec->size; i++)
    {
        GameObject *obj = (GameObject *)((char *)vec->data + i * vec->elem_size);
        if (obj->id == obj_id)
        {
            void *src = (char *)vec->data + (i + 1) * vec->elem_size;
            void *dst = (char *)vec->data + i * vec->elem_size;
            size_t bytes_to_move = (vec->size - i - 1) * vec->elem_size;
            memmove(dst, src, bytes_to_move);
    
            vec->size--;
            return;
        }
    }
}


void init_game_data(GameData *const game_data)
{
   init_vect(&game_data->objects, sizeof(GameObject));
}


char *serialize_game_data(const GameData *const game_data)
{
    static char buffer[1024];

    for (size_t i = 0; i < game_data->objects.size; i++)
    {
        
    }

    return buffer;
}

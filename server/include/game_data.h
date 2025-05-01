#ifndef GAME_DATA_H
#define GAME_DATA_H

#include <stdlib.h>

//----------------------------- Vector Struct --------------------------------

typedef struct GameObject GameObject;

struct GameObject
{
    int id;
    int owner_id;
    
    void *components;
};


//----------------------------- Vector Struct --------------------------------

typedef struct Vector Vector;

struct Vector
{
    size_t size;    

    size_t capacity;
    void *data;

    size_t elem_size;
};


void init_vect(Vector *const vec, size_t elem_size);

void push_back(Vector *const vec, void *data);

void remove_game_obj(Vector *const vec, int obj_id);


//--------------------------- Game Data Struct -------------------------------

typedef struct GameData GameData;

struct GameData
{
    Vector objects;
};


void init_game_data(GameData *const game_data);

char *serialize_game_data(const GameData *const game_data);

#endif
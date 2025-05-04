#ifndef GAME_DATA_H
#define GAME_DATA_H

#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

//-------------------------- Game Object Struct ------------------------------

typedef struct GameObject GameObject;

struct GameObject
{
    // only for server's internal use
    int owner_id;

    uint32_t id;
    
    uint16_t hp;
    int32_t x;
    int32_t y;
};


char *serialize_game_object(const GameObject *const game_obj);

//----------------------------- Vector Struct --------------------------------

typedef struct GameVector GameVector;

struct GameVector
{
    size_t size;    

    size_t capacity;
    GameObject **data;

    pthread_mutex_t vlock;
};


void init_vect(GameVector *const vec);

void push_back(GameVector *const vec, GameObject *new_object);

void remove_game_obj(GameVector *const vec, int obj_id);

GameObject *get_game_obj(GameVector *const vec, int obj_id);

//--------------------------- Game Data Struct -------------------------------

typedef struct GameData GameData;

struct GameData
{
    GameVector objects;
};


void init_game_data(GameData *const game_data);

char *serialize_game_data(const GameData *const game_data);

#endif
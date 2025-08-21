#ifndef GAME_DATA_H
#define GAME_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

#define MAX_GOLD 200

//-------------------------- Game Object Struct ------------------------------

typedef struct GameObject GameObject;

struct GameObject
{
    int32_t owner_id;

    uint32_t id;
    
    uint16_t hp;

    int32_t x;
    int32_t y;
};


void init_stats(GameObject *const new_object, int unit_type);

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

void clear_vect(GameVector *const vec);

void push_back(GameVector *const vec, GameObject *new_object);

void remove_game_obj(GameVector *const vec, int obj_id);

GameObject *get_game_obj(GameVector *const vec, int obj_id);


//--------------------------- Game Map Struct -----------------------------

typedef struct Coord Coord;

struct Coord
{
    int32_t x;
    int32_t y;
};


typedef struct GameMap GameMap;

struct GameMap
{
    uint32_t size;

    Coord spawn_point;
    Coord end_point;

    uint32_t path_length;
    Coord *path;

    uint32_t build_spots_count;
    Coord *build_spots;
};


void write_coord(char **ptr, Coord coord);

int get_size(GameMap *const game_map, FILE *map_file);

int get_path_length(GameMap *const game_map, FILE *map_file);

int get_path(GameMap *const game_map, FILE *map_file);

int get_build_spots_count(GameMap *const game_map, FILE *map_file);

int get_build_spots(GameMap *const game_map, FILE *map_file);

void init_game_map(GameMap *const game_map, const char *const file_path);

void clear_game_map(GameMap *const game_map);

char *serialize_game_map(GameMap *const game_map, size_t *out_size);


//--------------------------- Game Data Struct -------------------------------

typedef struct GameData GameData;

struct GameData
{
    uint32_t obj_id_tagger;
    pthread_mutex_t obj_id_tagger_lock;

    int player_count;

    int *players_hps;
    uint16_t *players_gold;
    GameVector *players_maps;

    GameMap game_map;
};


void init_game_data(GameData *const game_data, int player_count);

void clear_game_data(GameData *const game_data);

int get_new_id(GameData *const game_data);

void update_gold(GameData *const game_data);

void update_positions(GameData *const game_data);

char *serialize_gold_data(const GameData *const game_data);

char *serialize_position_data(const GameData *const game_data);

#endif
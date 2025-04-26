#ifndef GAME_DATA_H
#define GAME_DATA_H


// TODO I fucking guess
typedef struct GameObject GameObject;

struct GameObject
{
    int id;
    
    void *components;
};


typedef struct GameData GameData;

struct GameData
{
    int x1;
    int y1;

    int x2;
    int y2;
};


void init_game_data(GameData *const game_data);

char *serialize_game_data(const GameData *const game_data);

#endif
#include "game_data.h"

#include <stdio.h>

void init_game_data(GameData *const game_data)
{
    game_data->x1 = 10;
    game_data->y1 = 10;

    game_data->x2 = 20;
    game_data->y2 = 20;
}


char *serialize_game_data(const GameData *const game_data)
{
    static char buffer[128];

    snprintf(buffer, sizeof(buffer), "0:%d:%d|1:%d:%d",
             game_data->x1, game_data->y1, game_data->x2, game_data->y2);

    return buffer;
}
#ifndef GAME_DATA_HPP
#define GAME_DATA_HPP

#include "game_map.hpp"
#include "game_vector.hpp"

#include <vector>
#include <pthread.h>

#define MAX_GOLD 200

//---------------------------- Game Data Class -------------------------------

class GameData
{
    private:

        const int player_count;
        GameMap game_map;

        std::vector<int32_t> players_hps;

        std::vector<int32_t> players_gold;

        std::vector<GameVector> player_maps;

    public:

        GameData();

        ~GameData();
};


void init_game_data(GameData *const game_data, int player_count);

void clear_game_data(GameData *const game_data);

int get_new_id(GameData *const game_data);

void update_gold(GameData *const game_data);

void update_positions(GameData *const game_data);

char *serialize_gold_data(const GameData *const game_data);

char *serialize_position_data(const GameData *const game_data);

#endif
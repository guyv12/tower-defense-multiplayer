#ifndef GAME_DATA_HPP
#define GAME_DATA_HPP

#include "game_map.hpp"
#include "game_vector.hpp"

#include <vector>
#include <pthread.h>

#define START_HP 5
#define START_GOLD 10
#define MAX_GOLD 200

//---------------------------- Game Data Class -------------------------------

class GameData
{
    private:

        const int player_count;
        GameMap game_map;

        std::vector<int32_t> players_hps;
        std::vector<int32_t> players_gold;

        std::vector<GameVector> players_maps;

    public:

        GameData(int player_count);
        GameData(int player_count, const char *const map_file_path);

        ~GameData();


        //-------- Game Functions ------

        /* Main game loop function */
        void game_tick();

        void update_enemies_hps();
        void update_enemies_positions();

        void update_players_gold();
        void update_players_hps();
};

#endif

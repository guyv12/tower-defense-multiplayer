#include "game_data.hpp"

GameData::GameData(int player_count) : player_count(player_count)
{
    game_map = GameMap(DEFAULT_MAP_PATH);

    players_gold.assign(player_count, START_GOLD);
    players_hps.assign(player_count, START_HP);
    players_maps.assign(player_count, GameVector{});
}

GameData::GameData(int player_count, const char *const map_file_path) : player_count(player_count)
{
    game_map = GameMap(map_file_path);

    players_gold.assign(player_count, START_GOLD);
    players_hps.assign(player_count, START_HP);
    players_maps.assign(player_count, GameVector{});
}


GameData::~GameData()
{
    players_gold.clear();
    players_hps.clear();
    players_maps.clear();
}


//-------- Game Functions ------

void GameData::game_tick()
{
    update_enemies_hps();
    update_enemies_positions();

    update_players_gold();
    update_players_hps();
}


void GameData::update_enemies_hps()
{
    
}


void GameData::update_players_gold()
{
    static double time; // = get_time();

    if (time /* + GOLD_COOLDOWN */ < /* get_time()*/ 0)
        return;

    for (auto& player_gold : players_gold)
        player_gold = player_gold == MAX_GOLD ? player_gold++ : MAX_GOLD;
}

#ifndef GAME_MAP_HPP
#define GAME_MAP_HPP

#include <cstdio>
#include <cstdint>
#include <vector>

//---------------------------- Game Map Class -----------------------------

typedef struct Coord Coord;

struct Coord
{
    int32_t x;
    int32_t y;
};


class GameMap
{
    private:

        int32_t size;

        Coord spawn_point;
        Coord end_point;

        int32_t path_length;
        std::vector<Coord> path;

        int32_t build_spots_count;
        std::vector<Coord> build_spots;

    public:

        GameMap();

        ~GameMap();
};


/* Receives size input from a binary map file. Returns size on success, returns -1 on failure */
int32_t get_size(FILE *map_file);

/* Receives path_length input from a binary map file. Returns size on success, returns -1 on failure */
int get_path_length(FILE *map_file);

int get_path(GameMap *const game_map, FILE *map_file);

int get_build_spots_count(GameMap *const game_map, FILE *map_file);

int get_build_spots(GameMap *const game_map, FILE *map_file);

void init_game_map(GameMap *const game_map, const char *const file_path);

void clear_game_map(GameMap *const game_map);

char *serialize_game_map(GameMap *const game_map, size_t *out_size);

#endif

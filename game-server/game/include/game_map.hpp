#ifndef GAME_MAP_HPP
#define GAME_MAP_HPP

#include <cstdio>
#include <cstdint>
#include <vector>

#ifndef DEFAULT_MAP_PATH
#define DEFAULT_MAP_PATH "."
#endif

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

        int32_t width;
        int32_t length;

        Coord spawn_point;
        Coord end_point;

        int32_t path_length;
        std::vector<Coord> path;

        int32_t build_count;
        std::vector<Coord> build_spots;

    public:

        GameMap(const char *const map_file_path);

        ~GameMap();
};


/* Receives width input from a binary map file. Returns size on success, returns -1 on failure. */
int32_t get_width(FILE *map_file);

/* Receives length input from a binary map file. Returns size on success, returns -1 on failure. */
int32_t get_length(FILE *map_file);

/* Receives path_length input from a binary map file. Returns size on success, returns -1 on failure. */
int get_path_length(FILE *map_file);

/* Initializes path fields read from a map file. Returns 0 on success, returns -1 on failure. */
int init_path(std::vector<Coord>& const path, int32_t path_length, FILE *map_file);

/* Receives build_count input from a binary map file. Returns size on success, returns -1 on failure. */
int32_t get_build_count(int32_t path_length, FILE *map_file);

/* Initializes build spot fields read from a map file. Returns 0 on success, returns -1 on failure. */
int init_build_spots(int32_t path_length, const std::vector<Coord>& build_spots, int32_t build_count, FILE *map_file);

char *serialize_game_map(GameMap *const game_map, size_t *out_size);

#endif

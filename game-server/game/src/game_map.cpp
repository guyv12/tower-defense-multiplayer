#include "game_map.hpp"


// int32_t get_size(FILE *map_file)
// {
//     fseek(map_file, 0, SEEK_SET);

//     int32_t size;
//     size_t read_objs = fread(&size, sizeof(uint32_t), 1, map_file);
//     if (read_objs != 1)
//         goto ErrorHandler;

//     return size;

// ErrorHandler:
//     return -1;
// }


// int32_t get_path_length(FILE *map_file)
// {
//     fseek(map_file, sizeof(uint32_t), SEEK_SET);

//     uint32_t path_length;
//     size_t read_objs = fread(&path_length, sizeof(uint32_t), 1, map_file);
//     if (read_objs != 1)
//         goto ErrorHandler;

//     return path_length;

// ErrorHandler:
//     return -1;
// }


// int get_path(int32_t path_length, FILE *map_file)
// {
//     fseek(map_file, 2 * sizeof(uint32_t), SEEK_SET);

//     size_t read_objs;

//     for (int i = 0; i < path_length; i++)
//     {
//         read_objs = fread(&game_map->path[i].x, sizeof(int32_t), 1, map_file);
//         read_objs += fread(&game_map->path[i].y, sizeof(int32_t), 1, map_file);

//         if (read_objs != 2)
//             goto ErrorHandler;
//     }

//     game_map->spawn_point = game_map->path[0];
//     game_map->end_point = game_map->path[game_map->path_length - 1];

//     return 0;

// ErrorHandler:
//     return -1;
// }


// int get_build_spots_count(GameMap *const game_map, FILE *map_file)
// {
//     fseek(map_file, 2 * sizeof(uint32_t) + game_map->path_length * 2 * sizeof(uint32_t), SEEK_SET);

//     uint32_t build_spots_count;
//     size_t read_objs = fread(&build_spots_count, sizeof(uint32_t), 1, map_file);
//     if (read_objs != 1)
//         goto ErrorHandler;

//     game_map->build_spots_count = build_spots_count;

//     return 0;

// ErrorHandler:
//     return -1;
// }


// int get_build_spots(GameMap *const game_map, FILE *map_file)
// {
//     fseek(map_file, 2 * sizeof(uint32_t) + game_map->path_length * 2 * sizeof(int32_t) + sizeof(uint32_t), SEEK_SET);

//     size_t read_objs;

//     for (int i = 0; i < game_map->build_spots_count; i++)
//     {
//         read_objs = fread(&game_map->build_spots[i].x, sizeof(int32_t), 1, map_file);
//         read_objs += fread(&game_map->build_spots[i].y, sizeof(int32_t), 1, map_file);

//         if (read_objs != 2)
//             goto ErrorHandler;
//     }

//     return 0;

// ErrorHandler:
//     return -1;
// }


// void init_game_map(GameMap *const game_map, const char *const file_path)
// {
//     FILE *map_file = fopen(file_path, "rb");
//     if (!map_file)
//         goto ErrorHandler;

//     int get_size_result = get_size(game_map, map_file);

//     int get_path_length_result = get_path_length(game_map, map_file);

//     game_map->path = (Coord *)malloc(game_map->path_length * sizeof(Coord));

//     int get_path_result = get_path(game_map, map_file);

//     int get_build_spots_count_result = get_build_spots_count(game_map, map_file);

//     game_map->build_spots = (Coord *)malloc(game_map->build_spots_count * sizeof(Coord));

//     int get_build_spots_result = get_build_spots(game_map, map_file);

// ErrorHandler:
//     if (map_file)
//         fclose(map_file);
// }

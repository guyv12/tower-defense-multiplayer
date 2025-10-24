#include "game_map.hpp"

GameMap::GameMap(const char *const map_file_path)
{
    FILE *map_file = fopen(map_file_path, "rb");
    if (!map_file)
        goto ErrorHandler;

    width = get_width(map_file);
    length = get_length(map_file);

    path_length = get_path_length(map_file);
    init_path(path, path_length, map_file);

    build_count = get_build_count(path_length, map_file);
    init_build_spots(path_length, build_spots, build_count, map_file);

ErrorHandler:
    if (map_file)
        fclose(map_file);
}


GameMap::~GameMap()
{
    path.clear();
    build_spots.clear();
}


int32_t get_width(FILE *map_file)
{
    fseek(map_file, 0, SEEK_SET);

    int32_t width;
    size_t read_objs = fread(&width, sizeof(uint32_t), 1, map_file);
    if (read_objs != 1)
        goto ErrorHandler;

    return width;

ErrorHandler:
    return -1;
}


int32_t get_length(FILE *map_file)
{
    fseek(map_file, sizeof(int32_t), SEEK_SET);

    int32_t length;
    size_t read_objs = fread(&length, sizeof(int32_t), 1, map_file);
    if (read_objs != 1)
        goto ErrorHandler;

    return length;

ErrorHandler:
    return -1;
}


int32_t get_path_length(FILE *map_file)
{
    fseek(map_file, 2* sizeof(int32_t), SEEK_SET);

    int32_t path_length;
    size_t read_objs = fread(&path_length, sizeof(int32_t), 1, map_file);
    if (read_objs != 1)
        goto ErrorHandler;

    return path_length;

ErrorHandler:
    return -1;
}


int init_path(std::vector<Coord>& const path, int32_t path_length, FILE *map_file)
{
    path.clear();

    fseek(map_file, 3 * sizeof(int32_t), SEEK_SET);

    size_t read_objs;

    for (int i = 0; i < path_length; i++)
    {
        Coord new_field;
        read_objs = fread(&new_field.x, sizeof(int32_t), 1, map_file);
        read_objs += fread(&new_field.y, sizeof(int32_t), 1, map_file);

        if (read_objs != 2)
            goto ErrorHandler;

        path.push_back(new_field);
    }

    return 0;

ErrorHandler:
    return -1;
}


int32_t get_build_count(int32_t path_length, FILE *map_file)
{
    fseek(map_file, 3 * sizeof(uint32_t) + path_length * 2 * sizeof(uint32_t), SEEK_SET);

    uint32_t build_count;
    size_t read_objs = fread(&build_count, sizeof(uint32_t), 1, map_file);
    if (read_objs != 1)
        goto ErrorHandler;

    return build_count;

ErrorHandler:
    return -1;
}


int init_build_spots(int32_t path_length, std::vector<Coord>& const build_spots, int32_t build_count, FILE *map_file)
{
    build_spots.clear();

    fseek(map_file, 3 * sizeof(uint32_t) + path_length * 2 * sizeof(int32_t) + sizeof(uint32_t), SEEK_SET);

    size_t read_objs;

    for (int i = 0; i < build_count; i++)
    {
        Coord new_field;
        read_objs = fread(&new_field.x, sizeof(int32_t), 1, map_file);
        read_objs += fread(&new_field.y, sizeof(int32_t), 1, map_file);

        if (read_objs != 2)
            goto ErrorHandler;

        build_spots.push_back(new_field);
    }

    return 0;

ErrorHandler:
    return -1;
}

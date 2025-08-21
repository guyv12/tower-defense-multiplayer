#include "game_data.hpp"

// #include <stdio.h>
// #include <string.h>
// #include <arpa/inet.h>

// //-------------------------- Game Object Struct ------------------------------

// void init_stats(GameObject *const new_object, int unit_type)
// {
//     switch(unit_type)
//     {
//         case 0:
//             new_object->hp = 100;
//             // new_object->speed = ...;
//             return;
//     }
// }


// char *serialize_game_object(const GameObject *const game_obj)
// {
//     // 15 bytes = byte + 3 * dword + word
//     static char buffer[15];
//     size_t offset = 0;

//     memcpy(buffer + offset, &game_obj->owner_id, sizeof(game_obj->owner_id));
//     offset += sizeof(game_obj->owner_id);

//     uint32_t net_id = htonl(game_obj->id);
//     memcpy(buffer + offset, &net_id, sizeof(net_id));
//     offset += sizeof(net_id);

//     uint16_t net_hp = htons(game_obj->hp);
//     memcpy(buffer + offset, &net_hp, sizeof(net_hp));
//     offset += sizeof(net_hp);

//     uint32_t net_x = htonl(game_obj->x);
//     memcpy(buffer + offset, &net_x, sizeof(net_x));
//     offset += sizeof(net_x);

//     uint32_t net_y = htonl(game_obj->y);
//     memcpy(buffer + offset, &net_y, sizeof(net_y));

//     return buffer;
// }


// char *serialize_game_object_position(const GameObject *const game_obj)
// {
//     // 12 bytes = 3 * dword
//     static char buffer[12];
//     size_t offset = 0;

//     uint32_t net_id = htonl(game_obj->id);
//     memcpy(buffer + offset, &net_id, sizeof(net_id));
//     offset += sizeof(net_id);

//     uint32_t net_x = htonl(game_obj->x);
//     memcpy(buffer + offset, &net_x, sizeof(net_x));
//     offset += sizeof(net_x);

//     uint32_t net_y = htonl(game_obj->y);
//     memcpy(buffer + offset, &net_y, sizeof(net_y));

//     return buffer;
// }


// //----------------------------- Vector Struct --------------------------------

// void init_vect(GameVector *const vec)
// {
//     vec->size = 0;

//     vec->capacity = 4;
//     vec->data = malloc(vec->capacity * sizeof(GameObject *));

//     pthread_mutex_init(&vec->vlock, NULL);
// }


// void clear_vect(GameVector *const vec)
// {
//     for (size_t i = 0; i < vec->size; i++)
//         free(vec->data[i]);
        
//     free(vec->data);

//     pthread_mutex_destroy(&vec->vlock);
// }


// void push_back(GameVector *const vec, GameObject *data)
// {
//     pthread_mutex_lock(&vec->vlock);

//     static int id_tagger = 1;

//     data->id = id_tagger++;

//     if (vec->size == vec->capacity) 
//     {
//         vec->capacity *= 2;
//         vec->data = realloc(vec->data, vec->capacity * sizeof(GameObject *));
//     }

//     vec->data[vec->size++] = data;

//     pthread_mutex_unlock(&vec->vlock);
// }


// void remove_game_obj(GameVector *const vec, int obj_id)
// {
//     pthread_mutex_lock(&vec->vlock);

//     for (size_t i = 0; i < vec->size; i++)
//     {
//         GameObject *obj = vec->data[i];

//         if (obj->id == obj_id)
//         {
//             free(obj);

//             void *src = (char *)vec->data + (i + 1) * sizeof(GameObject *);
//             void *dst = (char *)vec->data + i * sizeof(GameObject *);
//             size_t bytes_to_move = (vec->size - i - 1) * sizeof(GameObject *);
//             memmove(dst, src, bytes_to_move);
    
//             vec->size--;

//             pthread_mutex_unlock(&vec->vlock);
//             return;
//         }
//     }

//     pthread_mutex_unlock(&vec->vlock);
// }


// GameObject *get_game_obj(GameVector *const vec, int obj_id)
// {
//     pthread_mutex_lock(&vec->vlock);

//     for (size_t i = 0; i < vec->size; i++)
//     {
//         GameObject *obj = vec->data[i];

//         if (obj->id == obj_id)
//         {
//             pthread_mutex_unlock(&vec->vlock);
//             return obj;
//         }
//     }

//     pthread_mutex_unlock(&vec->vlock);
//     return NULL;
// }


// //--------------------------- Game Map Struct -----------------------------

// void write_coord(char **ptr, Coord coord) 
// {
//     int32_t net_x = htonl(coord.x);
//     int32_t net_y = htonl(coord.y);

//     memcpy(*ptr, &net_x, sizeof(int32_t));
//     *ptr += sizeof(int32_t);

//     memcpy(*ptr, &net_y, sizeof(int32_t));
//     *ptr += sizeof(int32_t);
// }


// int get_size(GameMap *const game_map, FILE *map_file)
// {
//     fseek(map_file, 0, SEEK_SET);

//     uint32_t size;
//     size_t read_objs = fread(&size, sizeof(uint32_t), 1, map_file);
//     if (read_objs != 1)
//         goto ErrorHandler;

//     game_map->size = size;

//     return 0;

// ErrorHandler:
//     return -1;
// }


// int get_path_length(GameMap *const game_map, FILE *map_file)
// {
//     fseek(map_file, sizeof(uint32_t), SEEK_SET);

//     uint32_t path_length;
//     size_t read_objs = fread(&path_length, sizeof(uint32_t), 1, map_file);
//     if (read_objs != 1)
//         goto ErrorHandler;

//     game_map->path_length = path_length;

//     return 0;

// ErrorHandler:
//     return -1;
// }


// int get_path(GameMap *const game_map, FILE *map_file)
// {
//     fseek(map_file, 2 * sizeof(uint32_t), SEEK_SET);

//     size_t read_objs;

//     for (int i = 0; i < game_map->path_length; i++)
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


// void clear_game_map(GameMap *const game_map)
// {
//     if (!game_map)
//         return;

//     free(game_map->path);
//     free(game_map->build_spots);
// }


// char *serialize_game_map(GameMap *const game_map, size_t *out_size)
// {
//     size_t buffer_size = sizeof(Coord) * 2 + sizeof(uint32_t) * 3 +
//                          sizeof(Coord) * game_map->path_length +
//                          sizeof(Coord) * game_map->build_spots_count;

//     char *buffer = malloc(buffer_size);
//     if (!buffer) 
//         return NULL;

//     char *ptr = buffer;

//     // size
//     uint32_t net_size = htonl(game_map->size);
//     memcpy(ptr, &net_size, sizeof(uint32_t));
//     ptr += sizeof(uint32_t);

//     // spawn and end
//     write_coord(&ptr, game_map->spawn_point);
//     write_coord(&ptr, game_map->end_point);

//     // path length and path
//     uint32_t net_path_len = htonl(game_map->path_length);
//     memcpy(ptr, &net_path_len, sizeof(uint32_t));
//     ptr += sizeof(uint32_t);

//     for (uint32_t i = 0; i < game_map->path_length; i++)
//         write_coord(&ptr, game_map->path[i]);

//     // build spots count and build spots
//     uint32_t net_build_count = htonl(game_map->build_spots_count);
//     memcpy(ptr, &net_build_count, sizeof(uint32_t));
//     ptr += sizeof(uint32_t);

//     for (uint32_t i = 0; i < game_map->build_spots_count; i++)
//         write_coord(&ptr, game_map->build_spots[i]);

//     *out_size = buffer_size;
//     return buffer;
// }


// //--------------------------- Game Data Struct -------------------------------

// void init_game_data(GameData *const game_data, int player_count)
// {
//     game_data->player_count = player_count;

//     game_data->players_hps = (int *)malloc(player_count * sizeof(int));
//     game_data->players_gold = (uint16_t *)malloc(player_count * sizeof(uint16_t));
//     game_data->players_maps = (GameVector *)malloc(player_count * sizeof(GameVector));
    
//     for (int i = 0; i < player_count; i++)
//         init_vect(&game_data->players_maps[i]);

//     init_game_map(&game_data->game_map, "utils/game.map");
// }


// void clear_game_data(GameData *const game_data)
// {
//     if (!game_data)
//         return;

//     free(game_data->players_hps);
//     free(game_data->players_gold);    

//     for (int i = 0; i < game_data->player_count; i++)
//         clear_vect(&game_data->players_maps[i]);

//     free(game_data->players_maps);

//     clear_game_map(&game_data->game_map);
// }


// int get_new_id(GameData *const game_data)
// {
//     pthread_mutex_lock(&game_data->obj_id_tagger_lock);

//     int new_id = game_data->obj_id_tagger++;

//     pthread_mutex_unlock(&game_data->obj_id_tagger_lock);

//     return new_id;
// }


// void update_gold(GameData *const game_data)
// {
//     for (int i = 0; i < game_data->player_count; i++)
//         game_data->players_gold[i] = game_data->players_gold[i] == MAX_GOLD ? game_data->players_gold[i]++ : MAX_GOLD;
// }


// void update_positions(GameData *const game_data)
// {
//     for (int i = 0; i < game_data->player_count; i++)
//     {     
//         // Move the enemies
//         for (size_t j; j < game_data->players_maps[i].size; j++)
//         {
//             GameObject *obj = game_data->players_maps[i].data[i];

//             /* idk move him */
//             /* if obj on death field decrement life */
//         }
//     }
// }


// char *serialize_gold_data(const GameData *const game_data)
// {
//     size_t buffer_size = game_data->player_count * 3; // 3bytes = byte + word
//     char *buffer = calloc(buffer_size, 1);
//     if (!buffer) 
//         return NULL;

//     size_t offset = 0;

//     for (int i = 0; i < game_data->player_count; i++)
//     {
//         uint8_t player_id = (uint8_t)i;
//         memcpy(buffer + offset, &player_id, sizeof(player_id));
//         offset += sizeof(player_id);

//         uint16_t net_gold = htons(game_data->players_gold[i]);
//         memcpy(buffer + offset, &net_gold, sizeof(net_gold));
//         offset += sizeof(net_gold);
//     }

//     return buffer;
// }


// // TODO fix
// char *serialize_position_data(const GameData *const game_data)
// {
//     size_t buffer_size;
//     for (int i = 0; i < game_data->player_count; i++)
//         buffer_size += 12 * game_data->players_maps[i].size;

//     char *buffer = calloc(buffer_size, 1);
//     if (!buffer) 
//         return NULL;

//     size_t offset = 0, obj_size = 12;

//     for (int i = 0; i < game_data->player_count; i++)
//     {
//         for (size_t j; j < game_data->players_maps[i].size; j++)
//         {
//             GameObject *obj = game_data->players_maps[i].data[i];

//             char *serialized = serialize_game_object_position(obj);
//             memcpy(buffer + offset, serialized, obj_size);
//             offset += obj_size;
//         }
//     }

//     return buffer;
// }

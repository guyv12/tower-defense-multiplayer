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

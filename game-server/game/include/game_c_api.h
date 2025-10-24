#ifndef GAME_DATA_C_API_H
#define GAME_DATA_C_API_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" 
{
#endif

typedef struct GameData GameData;

// lifecycle
GameData* game_data_create();
void game_data_destroy(GameData* gd);

// operations
void game_data_spawn_unit(GameData* gd, uint32_t player_id, uint16_t unit_type);
void game_data_damage_unit(GameData* gd, uint32_t player_id, uint32_t obj_id, uint16_t dmg_val);
void game_data_build_tower(GameData* gd, uint32_t player_id, int32_t x, int32_t y);

// serialization (protobuf)
char* game_data_serialize(const GameData* gd, size_t* out_size);
GameData* game_data_deserialize(const char* data, size_t size);

#ifdef __cplusplus
}
#endif

#endif

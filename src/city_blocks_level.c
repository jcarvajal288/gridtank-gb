#include "level.h"

#include "../res/city_blocks.h"
#include "../res/tileset.h"

#define PLAYER_STARTING_X 10
#define PLAYER_STARTING_Y 9


static Enemy enemy_list[1];


void reset_city_block_enemies(Enemy* enemies) {

}


const Level city_blocks_level = {
    .player_starting_position = { .x = PLAYER_STARTING_X, .y = PLAYER_STARTING_Y },
    .enemies = enemy_list,
    .enemy_count = 0,
    .tiles = tileset_tiles,
    .tile_count = tileset_TILE_COUNT,
    .map = city_blocks_map,
    .reset = reset_city_block_enemies
};
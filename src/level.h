#ifndef GT_LEVEL_H
#define GT_LEVEL_H

#include <stdbool.h>
#include <stdint.h>

#include "enemy.h"
#include "point.h"

typedef struct {
    Point8 player_starting_position;
    Enemy* enemies;
    uint8_t enemy_count;
    uint8_t* tiles;
    uint8_t tile_count;
    uint8_t* map;
    void (*reset)(Enemy*);
} Level;

extern const Level test_level;
extern const Level city_blocks_level;

extern const Level* current_level;


bool is_tile_clear_xy(uint8_t, uint8_t);
bool is_tile_clear(Point8);
bool no_enemy_present(const Level*, Point8);

void init_level(const Level*);

#endif
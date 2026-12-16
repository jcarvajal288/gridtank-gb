#include "level.h"

#include "../res/testlevel.h"
#include "../res/tileset.h"

/** 
 * Turret 1 
 */

#define TURRET1_PATTERN_SIZE 8
#define TURRET1_STARTING_X 5
#define TURRET1_STARTING_Y 5

static const CardinalDirection turret1_pattern[TURRET1_PATTERN_SIZE] = {
    NORTH,
    NORTH,
    EAST,
    EAST,
    SOUTH,
    SOUTH,
    WEST,
    WEST
};


/** 
 * Turret 2 
 */

#define TURRET2_PATTERN_SIZE 4
#define TURRET2_STARTING_X 4
#define TURRET2_STARTING_Y 1

static const CardinalDirection turret2_pattern[TURRET2_PATTERN_SIZE] = {
    EAST,
    EAST,
    SOUTH,
    SOUTH,
};

/** 
 * Tank 1
 */

 #define TANK1_PATTERN_SIZE 14
 #define TANK1_STARTING_X 6
 #define TANK1_STARTING_Y 3

static const TankDirection tank1_pattern[TANK1_PATTERN_SIZE] = {
    ROTATE_RIGHT,
    MOVE_FORWARD,
    MOVE_FORWARD,
    MOVE_FORWARD,
    ROTATE_RIGHT,
    MOVE_FORWARD,
    MOVE_FORWARD,
    ROTATE_RIGHT,
    MOVE_FORWARD,
    MOVE_FORWARD,
    MOVE_FORWARD,
    ROTATE_RIGHT,
    MOVE_FORWARD,
    MOVE_FORWARD,
};


/**
 * Enemy List
 */

#define NUM_ENEMIES 3

static Enemy enemy_list[NUM_ENEMIES] = {
    { // Turret 1
        .is_alive = true,
        .has_fired_this_tick = false,
        .type = TURRET,
        .data.turret = {
            .position = { 
                .x = TURRET1_STARTING_X, 
                .y = TURRET1_STARTING_Y
            },
            .orientation = NORTH,
            .pattern = turret1_pattern,
            .pattern_size = TURRET1_PATTERN_SIZE,
            .old_tick = 0xFF
        },
    },
    { // Turret 2
        .is_alive = true,
        .has_fired_this_tick = false,
        .type = TURRET,
        .data.turret = {
            .position = { 
                .x = TURRET2_STARTING_X, 
                .y = TURRET2_STARTING_Y
            },
            .orientation = NORTH,
            .pattern = turret2_pattern,
            .pattern_size = TURRET2_PATTERN_SIZE,
            .old_tick = 0xFF
        },
    },
    { // Tank 1
        .is_alive = true,
        .has_fired_this_tick = false,
        .type = TANK,
        .data.tank = {
            .position = { 
                .x = TANK1_STARTING_X,
                .y = TANK1_STARTING_Y
            },
            .body_orientation = NORTH,
            .turret_orientation = NORTH,
            .pattern = tank1_pattern,
            .pattern_size = TANK1_PATTERN_SIZE,
            .animation_frame_counter = 0,
            .old_tick = 0xFF,
        },
    }
};


const Level test_level = {
    .enemies = enemy_list,
    .enemy_count = NUM_ENEMIES,
    .tiles = tileset_tiles,
    .tile_count = tileset_TILE_COUNT,
    .map = testlevel_map,
};
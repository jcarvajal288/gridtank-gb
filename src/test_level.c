#include "level.h"

#include "../res/testlevel.h"
#include "../res/tileset.h"

#define PLAYER_STARTING_X 5
#define PLAYER_STARTING_Y 7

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

static EnemyTurret turret1 = {
    .position = { 
        TURRET1_STARTING_X * TILE_SIZE, 
        TURRET1_STARTING_Y * TILE_SIZE 
    },
    .orientation = NORTH,
    .pattern = turret1_pattern,
    .pattern_size = TURRET1_PATTERN_SIZE,
    .old_tick = 0xFF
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

static EnemyTurret turret2 = {
    .position = { 
        TURRET2_STARTING_X * TILE_SIZE, 
        TURRET2_STARTING_Y * TILE_SIZE
    },
    .orientation = NORTH,
    .pattern = turret2_pattern,
    .pattern_size = TURRET2_PATTERN_SIZE,
    .old_tick = 0xFF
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


static EnemyTank tank1 = {
    .position = { 
        TANK1_STARTING_X * TILE_SIZE,
        TANK1_STARTING_Y * TILE_SIZE
    },
    .body_orientation = NORTH,
    .turret_orientation = NORTH,
    .pattern = tank1_pattern,
    .pattern_size = TANK1_PATTERN_SIZE,
    .movement_destination = {
        TANK1_STARTING_X * TILE_SIZE,
        TANK1_STARTING_Y * TILE_SIZE
    },
    .animation_frame_counter = 0,
    .old_tick = 0xFF,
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
        .data.turret = &turret1,
    },
    { // Turret 2
        .is_alive = true,
        .has_fired_this_tick = false,
        .type = TURRET,
        .data.turret = &turret2,
    },
    { // Tank 1
        .is_alive = true,
        .has_fired_this_tick = false,
        .type = TANK,
        .data.tank = &tank1,
    }
};


void reset_enemies(Enemy* enemies) {
    Enemy* turret1 = &enemies[0];
    turret1->is_alive = true;
    turret1->data.turret->position.x = TURRET1_STARTING_X * TILE_SIZE;
    turret1->data.turret->position.y = TURRET1_STARTING_Y * TILE_SIZE;

    Enemy* turret2 = &enemies[1];
    turret2->is_alive = true;
    turret2->data.turret->position.x = TURRET2_STARTING_X * TILE_SIZE;
    turret2->data.turret->position.y = TURRET2_STARTING_Y * TILE_SIZE;

    Enemy* tank1 = &enemies[2];
    tank1->is_alive = true;
    tank1->data.tank->position.x = TANK1_STARTING_X * TILE_SIZE;
    tank1->data.tank->position.y = TANK1_STARTING_Y * TILE_SIZE;
    tank1->data.tank->body_orientation = NORTH;
    tank1->data.tank->turret_orientation = NORTH;
    tank1->data.tank->movement_destination.x = TANK1_STARTING_X * TILE_SIZE;
    tank1->data.tank->movement_destination.y = TANK1_STARTING_Y * TILE_SIZE;
}


const Level test_level = {
    .player_starting_position = { .x = PLAYER_STARTING_X, .y = PLAYER_STARTING_Y },
    .enemies = enemy_list,
    .enemy_count = NUM_ENEMIES,
    .tiles = tileset_tiles,
    .tile_count = tileset_TILE_COUNT,
    .map = testlevel_map,
    .reset = reset_enemies
};
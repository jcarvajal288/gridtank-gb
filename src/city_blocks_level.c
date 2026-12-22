#include "level.h"

#include "../res/city_blocks.h"
#include "../res/tileset.h"

#define PLAYER_STARTING_X 10
#define PLAYER_STARTING_Y 9

/** 
 * Turret 1 
 */

#define TURRET1_PATTERN_SIZE 1
#define TURRET1_STARTING_X 1
#define TURRET1_STARTING_Y 4

static const CardinalDirection turret1_pattern[TURRET1_PATTERN_SIZE] = {
    EAST,
};

static EnemyTurret turret1 = {
    .position = { 
        TURRET1_STARTING_X * TILE_SIZE, 
        TURRET1_STARTING_Y * TILE_SIZE 
    },
    .orientation = EAST,
    .pattern = turret1_pattern,
    .pattern_size = TURRET1_PATTERN_SIZE,
    .old_tick = 0xFF
};

/** 
 * Turret 2 
 */

#define TURRET2_PATTERN_SIZE 1
#define TURRET2_STARTING_X 1
#define TURRET2_STARTING_Y 7

static const CardinalDirection turret2_pattern[TURRET2_PATTERN_SIZE] = {
    EAST,
};

static EnemyTurret turret2 = {
    .position = { 
        TURRET2_STARTING_X * TILE_SIZE, 
        TURRET2_STARTING_Y * TILE_SIZE 
    },
    .orientation = EAST,
    .pattern = turret2_pattern,
    .pattern_size = TURRET2_PATTERN_SIZE,
    .old_tick = 0xFF
};

/** 
 * Turret 3 
 */

#define TURRET3_PATTERN_SIZE 1
#define TURRET3_STARTING_X 4
#define TURRET3_STARTING_Y 9

static const CardinalDirection turret3_pattern[TURRET3_PATTERN_SIZE] = {
    NORTH,
};

static EnemyTurret turret3 = {
    .position = { 
        TURRET3_STARTING_X * TILE_SIZE, 
        TURRET3_STARTING_Y * TILE_SIZE 
    },
    .orientation = NORTH,
    .pattern = turret3_pattern,
    .pattern_size = TURRET3_PATTERN_SIZE,
    .old_tick = 0xFF
};

/** 
 * Turret 4 
 */

#define TURRET4_PATTERN_SIZE 1
#define TURRET4_STARTING_X 7
#define TURRET4_STARTING_Y 9

static const CardinalDirection turret4_pattern[TURRET4_PATTERN_SIZE] = {
    NORTH,
};

static EnemyTurret turret4 = {
    .position = { 
        TURRET4_STARTING_X * TILE_SIZE, 
        TURRET4_STARTING_Y * TILE_SIZE 
    },
    .orientation = NORTH,
    .pattern = turret4_pattern,
    .pattern_size = TURRET4_PATTERN_SIZE,
    .old_tick = 0xFF
};

/** 
 * Tank 1
 */

 #define TANK1_PATTERN_SIZE 5
 #define TANK1_STARTING_X 4
 #define TANK1_STARTING_Y 4

static const TankDirection tank1_pattern[TANK1_PATTERN_SIZE] = {
    MOVE_FORWARD,
    MOVE_FORWARD,
    MOVE_FORWARD,
    ROTATE_LEFT,
    ROTATE_TURRET_RIGHT,
};


static EnemyTank tank1 = {
    .position = { 
        TANK1_STARTING_X * TILE_SIZE,
        TANK1_STARTING_Y * TILE_SIZE
    },
    .body_orientation = EAST,
    .turret_orientation = EAST,
    .pattern = tank1_pattern,
    .pattern_size = TANK1_PATTERN_SIZE,
    .movement_destination = {
        TANK1_STARTING_X * TILE_SIZE,
        TANK1_STARTING_Y * TILE_SIZE
    },
    .animation_frame_counter = 0,
    .old_tick = 0xFF,
};



#define NUM_ENEMIES 5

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
    { // Turret 3
        .is_alive = true,
        .has_fired_this_tick = false,
        .type = TURRET,
        .data.turret = &turret3,
    },
    { // Turret 4
        .is_alive = true,
        .has_fired_this_tick = false,
        .type = TURRET,
        .data.turret = &turret4,
    },
    { // Tank 1
        .is_alive = true,
        .has_fired_this_tick = false,
        .type = TANK,
        .data.tank = &tank1,
    },
};


void reset_city_block_enemies(Enemy* enemies) {
    Enemy* turret1 = &enemies[0];
    turret1->is_alive = true;
    turret1->data.turret->position.x = TURRET1_STARTING_X * TILE_SIZE;
    turret1->data.turret->position.y = TURRET1_STARTING_Y * TILE_SIZE;

    Enemy* turret2 = &enemies[1];
    turret2->is_alive = true;
    turret2->data.turret->position.x = TURRET2_STARTING_X * TILE_SIZE;
    turret2->data.turret->position.y = TURRET2_STARTING_Y * TILE_SIZE;

    Enemy* turret3 = &enemies[2];
    turret3->is_alive = true;
    turret3->data.turret->position.x = TURRET3_STARTING_X * TILE_SIZE;
    turret3->data.turret->position.y = TURRET3_STARTING_Y * TILE_SIZE;

    Enemy* turret4 = &enemies[3];
    turret4->is_alive = true;
    turret4->data.turret->position.x = TURRET4_STARTING_X * TILE_SIZE;
    turret4->data.turret->position.y = TURRET4_STARTING_Y * TILE_SIZE;

    Enemy* tank1 = &enemies[4];
    tank1->is_alive = true;
    tank1->data.tank->position.x = TANK1_STARTING_X * TILE_SIZE;
    tank1->data.tank->position.y = TANK1_STARTING_Y * TILE_SIZE;
    tank1->data.tank->body_orientation = EAST;
    tank1->data.tank->turret_orientation = EAST;
    tank1->data.tank->movement_destination.x = TANK1_STARTING_X * TILE_SIZE;
    tank1->data.tank->movement_destination.y = TANK1_STARTING_Y * TILE_SIZE;
}


const Level city_blocks_level = {
    .player_starting_position = { .x = PLAYER_STARTING_X, .y = PLAYER_STARTING_Y },
    .enemies = enemy_list,
    .enemy_count = NUM_ENEMIES,
    .tiles = tileset_tiles,
    .tile_count = tileset_TILE_COUNT,
    .map = city_blocks_map,
    .reset = reset_city_block_enemies
};
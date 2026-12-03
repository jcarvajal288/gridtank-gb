#ifndef GT_ENEMY_TANK_H
#define GT_ENEMY_TANK_H

#include <stdint.h>

#include "constants.h"
#include "point.h"

typedef enum {
    MOVE_FORWARD,
    MOVE_BACKWARD,
    ROTATE_LEFT,
    ROTATE_RIGHT,
    ROTATE_TURRET_LEFT,
    ROTATE_TURRET_RIGHT
} TankDirection;


typedef struct {
    Point8 position;
    CardinalDirection body_orientation;
    CardinalDirection turret_orientation;
    CardinalDirection movement_direction;
    TankDirection pattern[NUM_TANK_TICKS];
    uint8_t pattern_size;
    Point8 movement_destination;
    uint8_t animation_frame_counter;
    uint8_t old_tick;
} EnemyTank;


uint8_t init_enemy_tank(uint8_t);
uint8_t draw_enemy_tank(EnemyTank*, uint8_t);
void update_enemy_tank(EnemyTank*, uint8_t, uint8_t);

#endif
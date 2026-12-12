#include "tank.h"

#include <gb/gb.h>
#include <gbdk/emu_debug.h>

#include "../res/tank_body.h"
#include "../res/tank_turret.h"

#include "constants.h"
#include "explosion_effect.h"
#include "input.h"
#include "level.h"
#include "point.h"
#include "tank_shell.h"

#define TANK_SPEED 1
#define ANIMATION_FRAME_COUNT 4
#define ANIMATION_SPEED 2

typedef enum {
    IDLE,
    MOVING,
    TURNING
} State;
State state = IDLE;

static uint8_t tank_tile_index = 0;

static Point8 global_position;
static CardinalDirection body_orientation;
static CardinalDirection movement_direction;
static CardinalDirection turret_orientation;
static Point8 movement_destination;
static uint8_t animation_frame_counter;


uint8_t init_tank(uint8_t tile_index) {
    state = IDLE;
    body_orientation = NORTH;
    turret_orientation = NORTH;
    animation_frame_counter = 0;
    global_position.x = 5 * TILE_SIZE;
    global_position.y = 7 * TILE_SIZE;
    movement_destination = global_position;
    set_sprite_data(tile_index, tank_body_TILE_COUNT, tank_body_tiles);
    set_sprite_data(tank_body_TILE_COUNT, tank_turret_TILE_COUNT, tank_turret_tiles);
    tank_tile_index = tile_index;
    return tank_body_TILE_COUNT + tank_turret_TILE_COUNT;
}


uint8_t draw_tank(uint8_t sprite_index) {
    uint8_t turret_start = tank_tile_index + tank_body_TILE_COUNT;
    switch(turret_orientation) {
        case NORTH:
            sprite_index += move_metasprite_ex(tank_turret_metasprites[0], turret_start, 0, sprite_index, global_position.x, global_position.y + 8);
            break;
        case EAST:
            sprite_index += move_metasprite_ex(tank_turret_metasprites[1], turret_start, 0, sprite_index, global_position.x, global_position.y + 8);
            break;
        case SOUTH:
            sprite_index += move_metasprite_flipy(tank_turret_metasprites[0], turret_start, 0, sprite_index, global_position.x, global_position.y + 8);
            break;
        case WEST:
            sprite_index += move_metasprite_flipx(tank_turret_metasprites[1], turret_start, 0, sprite_index, global_position.x, global_position.y + 8);
            break;
    }
    switch(body_orientation) {
        case NORTH:
            sprite_index += move_metasprite_ex(tank_body_metasprites[animation_frame_counter], tank_tile_index, 0, sprite_index, global_position.x, global_position.y + 8);
            break;
        case EAST:
            sprite_index += move_metasprite_ex(tank_body_metasprites[animation_frame_counter + 4], tank_tile_index, 0, sprite_index, global_position.x, global_position.y + 8);
            break;
        case SOUTH:
            sprite_index += move_metasprite_flipy(tank_body_metasprites[animation_frame_counter], tank_tile_index, 0, sprite_index, global_position.x, global_position.y + 8);
            break;
        case WEST:
            sprite_index += move_metasprite_flipx(tank_body_metasprites[animation_frame_counter + 4], tank_tile_index, 0, sprite_index, global_position.x, global_position.y + 8);
            break;
    }
    return sprite_index;
}

void start_move_forward(void) {
    switch(body_orientation) {
        case NORTH:
            movement_destination.x = global_position.x;
            movement_destination.y = global_position.y - TILE_SIZE;
            movement_direction = NORTH;
            break;
        case SOUTH:
            movement_destination.x = global_position.x;
            movement_destination.y = global_position.y + TILE_SIZE;
            movement_direction = SOUTH;
            break;
        case EAST:
            movement_destination.x = global_position.x + TILE_SIZE;
            movement_destination.y = global_position.y;
            movement_direction = EAST;
            break;
        case WEST:
            movement_destination.x = global_position.x - TILE_SIZE;
            movement_destination.y = global_position.y;
            movement_direction = WEST;
            break;
    }
}


void start_move_backward(void) {
    switch(body_orientation) {
        case NORTH:
            movement_destination.x = global_position.x;
            movement_destination.y = global_position.y + TILE_SIZE;
            movement_direction = SOUTH;
            break;
        case SOUTH:
            movement_destination.x = global_position.x;
            movement_destination.y = global_position.y - TILE_SIZE;
            movement_direction = NORTH;
            break;
        case EAST:
            movement_destination.x = global_position.x - TILE_SIZE;
            movement_destination.y = global_position.y;
            movement_direction = WEST;
            break;
        case WEST:
            movement_destination.x = global_position.x + TILE_SIZE;
            movement_destination.y = global_position.y;
            movement_direction = EAST;
            break;
    }
}


void rotate_body_right(void) {
    switch(body_orientation) {
        case NORTH:
            body_orientation = EAST;
            break;
        case EAST:
            body_orientation = SOUTH;
            break;
        case SOUTH:
            body_orientation = WEST;
            break;
        case WEST:
            body_orientation = NORTH;
            break;
    }
}


void rotate_body_left(void) {
    switch(body_orientation) {
        case NORTH:
            body_orientation = WEST;
            break;
        case WEST:
            body_orientation = SOUTH;
            break;
        case SOUTH:
            body_orientation = EAST;
            break;
        case EAST:
            body_orientation = NORTH;
            break;
    }
}


void rotate_turret_right(void) {
    switch(turret_orientation) {
        case NORTH:
            turret_orientation = EAST;
            break;
        case EAST:
            turret_orientation = SOUTH;
            break;
        case SOUTH:
            turret_orientation = WEST;
            break;
        case WEST:
            turret_orientation = NORTH;
            break;
    }
}

void rotate_turret_left(void) {
    switch(turret_orientation) {
        case NORTH:
            turret_orientation = WEST;
            break;
        case WEST:
            turret_orientation = SOUTH;
            break;
        case SOUTH:
            turret_orientation = EAST;
            break;
        case EAST:
            turret_orientation = NORTH;
            break;
    }
}


State handle_idle_state(void) {
    if (up_pressed()) {
        start_move_forward();
        if (is_tile_clear(movement_destination)) {
            return MOVING;
        } else {
            movement_destination = global_position;
            return IDLE;
        }
    } else if (down_pressed()) {
        start_move_backward();
        if (is_tile_clear(movement_destination)) {
            return MOVING;
        } else {
            movement_destination = global_position;
            return IDLE;
        }
    } else if (right_pressed()) {
        rotate_body_right();
        rotate_turret_right();
        return TURNING;
    } else if (left_pressed()) {
        rotate_body_left();
        rotate_turret_left();
        return TURNING;
    }
    return IDLE;
}


State handle_moving_state(uint8_t frame_counter) {
    if (movement_destination.y < global_position.y) { // move north
        global_position.y -= TANK_SPEED;
        if (global_position.y <= movement_destination.y) {
            global_position.y = movement_destination.y;
            return IDLE;
        }
    } else if (movement_destination.y > global_position.y) { // move south
        global_position.y += TANK_SPEED;
        if (global_position.y >= movement_destination.y) {
            global_position.y = movement_destination.y;
            return IDLE;
        }
    } else if (movement_destination.x > global_position.x) { // move east
        global_position.x += TANK_SPEED;
        if (global_position.x >= movement_destination.x) {
            global_position.x = movement_destination.x;
            return IDLE;
        }
    } else if (movement_destination.x < global_position.x) { // move west
        global_position.x -= TANK_SPEED;
        if (global_position.x <= movement_destination.x) {
            global_position.x = movement_destination.x;
            return IDLE;
        }
    }
    if (frame_counter % ANIMATION_SPEED == 0) {
        if (body_orientation == movement_direction) {
            animation_frame_counter--; // this direction is 'backward' but it animates better this way
        } else {
            animation_frame_counter++;
        }
    }
    animation_frame_counter %= ANIMATION_FRAME_COUNT;
    return MOVING;
}


void update_tank(uint8_t frame_counter) {
    if (state == IDLE) {
        if (b_pressed()) { 
            if (right_just_pressed()) {
                rotate_turret_right();
            } else if (left_just_pressed()) {
                rotate_turret_left();
            }
        } else if (a_just_pressed()) {
            fire_tank_shell(global_position.x, global_position.y, turret_orientation);
        } else {
            state = handle_idle_state();
        }
    } else if (state == MOVING) {
        state = handle_moving_state(frame_counter);
    } else if (state == TURNING && no_direction_pressed()) {
        state = IDLE;
    }
}


Point8* get_tank_position(void) {
    return &global_position;
}

void destroy_tank(void) {
    add_explosion_effect(global_position.x, global_position.y);
    global_position.x = 0;
    global_position.y = 0;
}
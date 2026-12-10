#include "tank_shell.h"
#include "../res/tank_shell_sprite.h"

#include <stdbool.h>

#include "constants.h"
#include "level.h"
#include "point.h"

#define TANK_SHELL_MOVEMENT_SPEED 3

static uint8_t tank_shell_tile_index = 0;

static bool active;
static Point8 position;
static CardinalDirection direction;


uint8_t init_tank_shell(uint8_t tile_index) {
    active = false;
    position.x = 0;
    position.y = 0;
    direction = NORTH;

    set_sprite_data(tile_index, tank_shell_sprite_TILE_COUNT, tank_shell_sprite_tiles);
    tank_shell_tile_index = tile_index;
    return tank_shell_sprite_TILE_COUNT;
}


uint8_t draw_tank_shell(uint8_t sprite_index) {
    switch(direction) {
        case NORTH:
            sprite_index += move_metasprite_ex(tank_shell_sprite_metasprites[0], tank_shell_tile_index, 0, sprite_index, position.x, position.y + 8);
            break;
        case EAST:
            sprite_index += move_metasprite_ex(tank_shell_sprite_metasprites[1], tank_shell_tile_index, 0, sprite_index, position.x, position.y + 8);
            break;
        case SOUTH:
            sprite_index += move_metasprite_flipy(tank_shell_sprite_metasprites[0], tank_shell_tile_index, 0, sprite_index, position.x, position.y + 8);
            break;
        case WEST:
            sprite_index += move_metasprite_flipx(tank_shell_sprite_metasprites[1], tank_shell_tile_index, 0, sprite_index, position.x, position.y + 8);
            break;
    }
    return sprite_index;
}



void update_tank_shell(void) {
    switch(direction) {
        case NORTH:
            position.y -= TANK_SHELL_MOVEMENT_SPEED;
            break;
        case SOUTH:
            position.y += TANK_SHELL_MOVEMENT_SPEED;
            break;
        case EAST:
            position.x += TANK_SHELL_MOVEMENT_SPEED;
            break;
        case WEST:
            position.x -= TANK_SHELL_MOVEMENT_SPEED;
            break;
    }
    if (position.x > 160 || position.y > 144) {
        destroy_tank_shell();
    } else if (!is_tile_clear(position)) {
        destroy_tank_shell();
    }
}


void fire_tank_shell(uint8_t x, uint8_t y, CardinalDirection dir) {
    if (!active) {
        active = true;
        position.x = x;
        position.y = y;
        direction = dir;
    }
}


Point8* get_tank_shell_position(void) {
    return &position;
}


void destroy_tank_shell(void) {
    active = false;
    position.x = 0;
    position.y = 0;
}
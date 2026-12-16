#include "enemy_turret.h"

#include <gbdk/emu_debug.h>
#include <gb/gb.h>

#include "../res/enemy_turret_sprite.h"

#include "constants.h"
#include "point.h"

static uint8_t turret_tile_index = 0;

uint8_t init_turret(uint8_t tile_index) {
    set_sprite_data(tile_index, enemy_turret_TILE_COUNT, enemy_turret_tiles);
    turret_tile_index = tile_index;
    return enemy_turret_TILE_COUNT;
}


uint8_t draw_turret(EnemyTurret* turret, uint8_t sprite_index) {
    uint8_t x = turret->position.x;
    uint8_t y = turret->position.y + 8;
    // EMU_printf("%d, %d\n", x, y);
    switch(turret->orientation) {
        case NORTH:
            sprite_index += move_metasprite_ex(enemy_turret_metasprites[0], turret_tile_index, 0, sprite_index, x, y);
            break;
        case EAST:
            sprite_index += move_metasprite_ex(enemy_turret_metasprites[1], turret_tile_index, 0, sprite_index, x, y);
            break;
        case SOUTH:
            sprite_index += move_metasprite_flipy(enemy_turret_metasprites[0], turret_tile_index, 0, sprite_index, x, y);
            break;
        case WEST:
            sprite_index += move_metasprite_flipx(enemy_turret_metasprites[1], turret_tile_index, 0, sprite_index, x, y);
            break;
    }
    return sprite_index;
}


void update_turret(EnemyTurret* turret, uint8_t current_tick) {
    if (current_tick != turret->old_tick) {
        turret->orientation = turret->pattern[current_tick % turret->pattern_size];
        turret->old_tick = current_tick;
    }
}
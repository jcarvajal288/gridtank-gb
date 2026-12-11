#include <gb/gb.h>
#include <gb/metasprites.h>
#include <gbdk/emu_debug.h>

#include "bullet.h"
#include "enemy.h"
#include "explosion_effect.h"
#include "level.h"
#include "input.h"
#include "tank.h"
#include "tank_shell.h"


void init_gfx(void) {
    BGP_REG = 0xE4;
    DISPLAY_ON;
    SHOW_BKG;
    SHOW_SPRITES;
    SPRITES_8x16;
    HIDE_WIN;

    OBP0_REG = DMG_PALETTE(DMG_DARK_GRAY, DMG_WHITE, DMG_LITE_GRAY, DMG_BLACK);

    uint8_t tile_index = 0;
    tile_index += init_tank(tile_index);
    tile_index += init_turret(tile_index);
    tile_index += init_enemy_tank(tile_index);
    tile_index += init_bullet(tile_index);
    tile_index += init_tank_shell(tile_index);
    tile_index += init_explosion_effect(tile_index);
}

void create_enemies(void) {
    CardinalDirection pattern1[8] = {
        NORTH,
        NORTH,
        EAST,
        EAST,
        SOUTH,
        SOUTH,
        WEST,
        WEST
    };
    add_turret(5, 5, pattern1, 8);

    CardinalDirection pattern2[4] = {
        EAST,
        EAST,
        SOUTH,
        SOUTH,
    };
    add_turret(4, 1, pattern2, 4);

    TankDirection pattern3[14] = {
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
    add_tank(6, 3, pattern3, 14);
}

void draw(void) {
    uint8_t sprite_index = 0;
    sprite_index = draw_tank(sprite_index);
    sprite_index = draw_enemies(sprite_index);
    sprite_index = draw_bullets(sprite_index);
    sprite_index = draw_tank_shell(sprite_index);
    sprite_index = draw_explosion_effects(sprite_index);
    hide_sprites_range(sprite_index, MAX_HARDWARE_SPRITES);
}

void main(void) {
    init_gfx();
    draw_level();
    create_enemies();

    uint8_t frame_counter = 0;
    uint8_t current_tick = 0;
    while(1) {
        update_input();
        update_tank(frame_counter);

        frame_counter++;
        if (frame_counter >= GAME_TICK_FRAME_LENGTH) {
            current_tick++;
            frame_counter = 0;
            clear_enemy_shots();
        }
        update_enemies(current_tick, frame_counter);
        update_bullets();
        update_tank_shell();
        update_explosion_effects(frame_counter);

        check_for_shot_at_tank();

        draw();
        vsync();
    }
}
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

static uint8_t frame_counter = 0;
static uint8_t current_tick = 0;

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

void draw(void) {
    uint8_t sprite_index = 0;
    sprite_index = draw_tank(sprite_index);
    sprite_index = draw_enemies(sprite_index);
    sprite_index = draw_bullets(sprite_index);
    sprite_index = draw_tank_shell(sprite_index);
    sprite_index = draw_explosion_effects(sprite_index);
    hide_sprites_range(sprite_index, MAX_HARDWARE_SPRITES);
}

void check_for_game_over(void) {
    if (start_just_pressed() && is_tank_dead()) {
        current_tick = 0;
        current_level->reset(current_level->enemies);
        set_tank_position(&current_level->player_starting_position);
    }
}

void check_for_new_tick(void) {
    if (frame_counter >= GAME_TICK_FRAME_LENGTH) {
        current_tick++;
        frame_counter = 0;
        clear_enemy_shots();
    }
}

void main(void) {
    init_gfx();
    current_level = &city_blocks_level;
    init_level(current_level);
    set_tank_position(&current_level->player_starting_position);

    while(1) {
        update_input();
        update_tank(frame_counter);

        update_enemies(current_tick, frame_counter);
        update_bullets();
        update_tank_shell();
        update_explosion_effects(frame_counter);

        check_for_new_tick();
        check_for_shot_at_tank();
        check_for_game_over();

        draw();
        vsync();
        frame_counter++;
    }
}
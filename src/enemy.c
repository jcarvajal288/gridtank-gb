#include "enemy.h"

#include <gbdk/emu_debug.h>
#include <stdbool.h>

#include "bullet.h"
#include "explosion_effect.h"
#include "level.h"
#include "tank.h"
#include "tank_shell.h"

#define MAX_ENEMIES 3

static Enemy enemies[MAX_ENEMIES];
static uint8_t num_enemies = 0;


void add_turret(uint8_t x, uint8_t y, CardinalDirection* pattern, uint8_t pattern_size) {
    if (num_enemies >= MAX_ENEMIES) {
        return;
    }

    EnemyTurret turret = {
        .position = { .x = x * TILE_SIZE, .y = y * TILE_SIZE},
        .orientation = NORTH,
        .pattern_size = pattern_size,
        .old_tick = 0xFF
    };

    if (pattern) {
        for (uint8_t i = 0; i < pattern_size; i++) {
            turret.pattern[i] = pattern[i];
        }
    }

    uint8_t i = num_enemies++;
    enemies[i].is_alive = true;
    enemies[i].has_fired_this_tick = false;
    enemies[i].type = TURRET;
    enemies[i].data.turret = turret;
}

void add_tank(uint8_t x, uint8_t y, TankDirection* pattern, uint8_t pattern_size) {
    if (num_enemies >= MAX_ENEMIES) {
        return;
    }

    EnemyTank tank = {
        .position = { .x = x * TILE_SIZE, .y = y * TILE_SIZE},
        .body_orientation = NORTH,
        .turret_orientation = NORTH,
        .pattern_size = pattern_size,
        .movement_destination = { .x = x * TILE_SIZE, .y = y * TILE_SIZE},
        .animation_frame_counter = 0,
        .old_tick = 0xFF
    };

    if (pattern) {
        for (uint8_t i = 0; i < pattern_size; i++) {
            tank.pattern[i] = pattern[i];
        }
    }

    uint8_t i = num_enemies++;
    enemies[i].is_alive = true;
    enemies[i].has_fired_this_tick = false;
    enemies[i].type = TANK;
    enemies[i].data.tank = tank;
}


void destroy_enemy(Enemy* enemy) {
    enemy->is_alive = false;
    if (enemy->type == TURRET) {
        add_explosion_effect(enemy->data.turret.position.x, enemy->data.turret.position.y);
        enemy->data.turret.position.x = 0;
        enemy->data.turret.position.y = 0;
    } else if (enemy->type == TANK) {
        add_explosion_effect(enemy->data.tank.position.x, enemy->data.tank.position.y);
        enemy->data.tank.position.x = 0;
        enemy->data.tank.position.y = 0;
    }
}


void update_enemies(uint8_t current_tick, uint8_t frame_counter) {
    Point8* tank_shell_position = get_tank_shell_position();
    for(Enemy *enemy = enemies, *end = enemies + num_enemies; enemy < end; enemy++) { 
        if (!enemy->is_alive) continue;

        if (enemy->type == TURRET) {
            if (in_same_tile(tank_shell_position, &enemy->data.turret.position)) {
                destroy_enemy(enemy);
                destroy_tank_shell();
            } else {
                update_turret(&enemy->data.turret, current_tick);
            }
        } else if (enemy->type == TANK) {
            if (in_same_tile(tank_shell_position, &enemy->data.turret.position)) {
                destroy_enemy(enemy);
                destroy_tank_shell();
            } else {
                update_enemy_tank(&enemy->data.tank, current_tick, frame_counter);
            }
        }
    }
}


uint8_t draw_enemies(uint8_t sprite_index) {
    for(Enemy *enemy = enemies, *end = enemies + num_enemies; enemy < end; enemy++) { 
        if (enemy->type == TURRET) {
            sprite_index = draw_turret(&enemy->data.turret, sprite_index);
        } else if (enemy->type == TANK) {
            sprite_index = draw_enemy_tank(&enemy->data.tank, sprite_index);
        }
    }
    return sprite_index;
}


// only works correctly for horizontal or vertical lines
bool line_clear(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2) {
    if (x1 == x2)  {
        if (y1 < y2) {
            for (uint8_t y = y1; y < y2; y++) {
                if (!is_tile_clear_xy(x1, y)) return false;
            }
        } else {
            for (uint8_t y = y2; y < y1; y++) {
                if (!is_tile_clear_xy(x1, y)) return false;
            }
        }
    } else if (y1 == y2) {
        if (x1 < x2) {
            for (uint8_t x = x1; x < x2; x++) {
                if (!is_tile_clear_xy(x, y1)) return false;
            }
        } else {
            for (uint8_t x = x2; x < x1; x++) {
                if (!is_tile_clear_xy(x, y1)) return false;
            }
        }
    }
    return true;
}


void check_for_shot_at_tank(void) {
    Point8* tank_position = get_tank_position();
    uint8_t tank_tile_x = tank_position->x >> HARDWARE_TILE_SIZE_EXP;
    uint8_t tank_tile_y = tank_position->y >> HARDWARE_TILE_SIZE_EXP;
    for(Enemy *enemy = enemies, *end = enemies + num_enemies; enemy < end; enemy++) {
        if (enemy->has_fired_this_tick) continue; 

        uint8_t enemy_tile_x = 0;
        uint8_t enemy_tile_y = 0;
        uint8_t enemy_orientation = NORTH;
        if (enemy->type == TURRET) {
            enemy_tile_x = enemy->data.turret.position.x >> HARDWARE_TILE_SIZE_EXP;
            enemy_tile_y = enemy->data.turret.position.y >> HARDWARE_TILE_SIZE_EXP;
            enemy_orientation = enemy->data.turret.orientation;
        } else if (enemy->type == TANK) {
            enemy_tile_x = enemy->data.tank.position.x >> HARDWARE_TILE_SIZE_EXP;
            enemy_tile_y = enemy->data.tank.position.y >> HARDWARE_TILE_SIZE_EXP;
            enemy_orientation = enemy->data.tank.turret_orientation;
        } else continue;
        
        bool tank_in_line_of_sight = false;
        if (tank_tile_x == enemy_tile_x) {
            if (tank_tile_y < enemy_tile_y && enemy_orientation == NORTH) {
                tank_in_line_of_sight = true;
            } else if (tank_tile_y > enemy_tile_y && enemy_orientation == SOUTH) {
                tank_in_line_of_sight = true;
            }
        } else if (tank_tile_y == enemy_tile_y) {
            if (tank_tile_x < enemy_tile_x && enemy_orientation == WEST) {
                tank_in_line_of_sight = true;
            } else if (tank_tile_x > enemy_tile_x && enemy_orientation == EAST) {
                tank_in_line_of_sight = true;
            }
        }
        if (tank_in_line_of_sight && line_clear(tank_tile_x, tank_tile_y, enemy_tile_x, enemy_tile_y)) {
            add_bullet(enemy_tile_x, enemy_tile_y, enemy_orientation);
            enemy->has_fired_this_tick = true;
        }
    }
}

void clear_enemy_shots(void) {
    for(Enemy *enemy = enemies, *end = enemies + num_enemies; enemy < end; enemy++) {
        enemy->has_fired_this_tick = false;
    }
}
#include "level.h"

#include "../res/testlevel.h"
#include "../res/tileset.h"
#include <gbdk/emu_debug.h>

#include "constants.h"
#include "enemy.h"

#define SCREEN_TILE_WIDTH 20
#define CLEAR_TILESET_TILE 0x02


unsigned char get_tile_index(uint8_t x, uint8_t y) {
    return testlevel_map[x + (y * SCREEN_TILE_WIDTH)];
}

bool is_tile_clear_xy(uint8_t x, uint8_t y) {
    unsigned char tile_index = get_tile_index(x - 1, y - 1);
    return tile_index == CLEAR_TILESET_TILE;
}

bool is_tile_clear(Point8 tile) {
    if (tile.x == 0 || tile.x > 160) {
        return false;
    } else if (tile.y == 0 || tile.y > 144) {
        return false;
    }
    uint8_t grid_x = (tile.x >> HARDWARE_TILE_SIZE_EXP) - 1;
    uint8_t grid_y = (tile.y >> HARDWARE_TILE_SIZE_EXP) - 1;
    unsigned char tile_index = get_tile_index(grid_x, grid_y);
    return tile_index == CLEAR_TILESET_TILE;
}


void init_test_level(Level* level) {
    set_bkg_data(0, level->tile_count, level->tiles);
    set_bkg_tiles(0, 0, 20, 18, level->map);
    set_enemies(level->enemies, level->enemy_count);
    for(Enemy *enemy = level->enemies, *end = level->enemies + level->enemy_count; enemy < end; enemy++) { 
        if (enemy->type == TURRET) {
            EMU_printf("(%d,%d)\n", enemy->data.turret->position.x, enemy->data.turret->position.y);
        }
    }
}


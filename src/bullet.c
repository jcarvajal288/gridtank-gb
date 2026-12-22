#include "bullet.h"

#include "../res/bullet_sprite.h"

#include "constants.h"
#include "level.h"
#include "tank.h"
#include <gbdk/emu_debug.h>

#define BULLET_MOVEMENT_SPEED 3
#define MAX_BULLETS 4

static uint8_t bullet_tile_index = 0;

static Bullet bullets[MAX_BULLETS];


uint8_t init_bullet(uint8_t tile_index) {
    for (uint8_t i = 0; i < MAX_BULLETS; i++) {
        Bullet bullet;
        bullet.active = false;
        bullet.direction = NORTH;
        bullet.position.x = 0;
        bullet.position.y = 0;
        bullets[i] = bullet;
    }

    set_sprite_data(tile_index, bullet_sprite_TILE_COUNT, bullet_sprite_tiles);
    bullet_tile_index = tile_index;
    return bullet_sprite_TILE_COUNT;
}


uint8_t draw_bullet(Bullet* bullet, uint8_t sprite_index) {
    uint8_t x = bullet->position.x;
    uint8_t y = bullet->position.y + 8;
    sprite_index += move_metasprite_ex(bullet_sprite_metasprites[0], bullet_tile_index, 0, sprite_index, x, y);
    return sprite_index;
}


void update_bullet(Bullet* bullet) {
    switch(bullet->direction) {
        case NORTH:
            bullet->position.y -= BULLET_MOVEMENT_SPEED;
            break;
        case SOUTH:
            bullet->position.y += BULLET_MOVEMENT_SPEED;
            break;
        case EAST:
            bullet->position.x += BULLET_MOVEMENT_SPEED;
            break;
        case WEST:
            bullet->position.x -= BULLET_MOVEMENT_SPEED;
            break;
    }
    if (bullet->position.x > 160 || bullet->position.y > 144 || !is_tile_clear(bullet->position)) {
        bullet->active = false;
        bullet->position.x = 0;
        bullet->position.y = 0;
        return;
    }

    Point8* tank_position = get_tank_position();
    uint8_t tank_tile_x = tank_position->x >> HARDWARE_TILE_SIZE_EXP;
    uint8_t tank_tile_y = tank_position->y >> HARDWARE_TILE_SIZE_EXP;
    uint8_t bullet_tile_x = bullet->position.x >> HARDWARE_TILE_SIZE_EXP;
    uint8_t bullet_tile_y = bullet->position.y >> HARDWARE_TILE_SIZE_EXP;
    if (bullet_tile_x == tank_tile_x && bullet_tile_y == tank_tile_y) {
        bullet->active = false;
        bullet->position.x = 0;
        bullet->position.y = 0;
        destroy_tank();
    }
}


void add_bullet(uint8_t source_x, uint8_t source_y, CardinalDirection direction) {
    for(Bullet *bullet = bullets, *end = bullets + MAX_BULLETS; bullet < end; bullet++) { 
        if (!bullet->active) {
            bullet->active = true;
            bullet->direction = direction;
            bullet->position.x = source_x << HARDWARE_TILE_SIZE_EXP;
            bullet->position.y = source_y << HARDWARE_TILE_SIZE_EXP;
            break;
        }
    }
}


void update_bullets(void) {
    for(Bullet *bullet = bullets, *end = bullets + MAX_BULLETS; bullet < end; bullet++) { 
        if (bullet->active) update_bullet(bullet);
    }
}


uint8_t draw_bullets(uint8_t sprite_index) {
    for(Bullet *bullet = bullets, *end = bullets + MAX_BULLETS; bullet < end; bullet++) { 
        if (bullet->active) draw_bullet(bullet, sprite_index++);
    }
    return sprite_index;
}
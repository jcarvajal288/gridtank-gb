#include "bullet.h"

#include "../res/bullet_sprite.h"

#include "constants.h"
#include <gbdk/emu_debug.h>

#define BULLET_MOVEMENT_SPEED 3
#define MAX_BULLETS 4

static uint8_t bullet_tile_index = 0;

static Bullet bullets[MAX_BULLETS];
static uint8_t num_bullets = 0;

uint8_t init_bullet(uint8_t tile_index) {
    set_sprite_data(tile_index, bullet_sprite_TILE_COUNT, bullet_sprite_tiles);
    bullet_tile_index = tile_index;
    return bullet_sprite_TILE_COUNT;
}


uint8_t draw_bullet(Bullet* bullet, uint8_t sprite_index) {
    uint8_t x = bullet->position.x;
    uint8_t y = bullet->position.y + 8;
    sprite_index += move_metasprite_ex(bullet_sprite_metasprites[0], bullet_tile_index, 0, sprite_index, x, y);
    return sprite_index + 1;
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
}


void add_bullet(uint8_t source_x, uint8_t source_y, CardinalDirection direction) {
    Bullet bullet;
    bullet.direction = direction;
    bullet.position.x = source_x << HARDWARE_TILE_SIZE_EXP;
    bullet.position.y = source_y << HARDWARE_TILE_SIZE_EXP;
    EMU_printf("adding bullet\n");
    bullets[num_bullets++] = bullet;
}


void update_bullets(void) {
    for(Bullet *bullet = bullets, *end = bullets + num_bullets; bullet < end; bullet++) { 
        update_bullet(bullet);
    }
}


uint8_t draw_bullets(uint8_t sprite_index) {
    for(Bullet *bullet = bullets, *end = bullets + num_bullets; bullet < end; bullet++) { 
        draw_bullet(bullet, sprite_index++);
    }
    return sprite_index;
}
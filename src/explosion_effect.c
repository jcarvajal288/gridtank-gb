#include "explosion_effect.h"

#include "../res/explosion.h"

#define MAX_EXPLOSIONS 2
#define EXPLOSION_ANIMATION_FRAME_COUNT 3
#define EXPLOSION_ANIMATION_SPEED 3

static uint8_t explosion_tile_index = 0;
static ExplosionEffect explosions[MAX_EXPLOSIONS];


uint8_t init_explosion_effect(uint8_t tile_index) {
    for (uint8_t i = 0; i < MAX_EXPLOSIONS; i++) {
        ExplosionEffect explosion;
        explosion.active = false;
        explosion.position.x = 0;
        explosion.position.y = 0;
        explosion.animation_frame_counter = 0;
        explosions[i] = explosion;
    }

    set_sprite_data(tile_index, explosion_TILE_COUNT, explosion_tiles);
    explosion_tile_index = tile_index;
    return explosion_TILE_COUNT;
}


uint8_t draw_explosion_effects(uint8_t sprite_index) {
    for (ExplosionEffect *explosion = explosions, *end = explosions + MAX_EXPLOSIONS; explosion < end; explosion++) {
        if (!explosion->active) continue;

        uint8_t x = explosion->position.x;
        uint8_t y = explosion->position.y + 8;
        sprite_index += move_metasprite_ex(explosion_metasprites[explosion->animation_frame_counter], explosion_tile_index, 0, sprite_index, x, y);
    }
    return sprite_index;
}

void update_explosion_effects(uint8_t frame_counter) {
    for (ExplosionEffect *explosion = explosions, *end = explosions + MAX_EXPLOSIONS; explosion < end; explosion++) {
        if (!explosion->active) continue;
        if (explosion->animation_frame_counter > EXPLOSION_ANIMATION_FRAME_COUNT) {
            explosion->active = false;
            explosion->position.x = 0;
            explosion->position.y = 0;
            explosion->animation_frame_counter = 0;
        }

        if (frame_counter % EXPLOSION_ANIMATION_SPEED == 0) {
            explosion->animation_frame_counter++;
        }
    }
}

void add_explosion_effect(uint8_t x, uint8_t y) {
    for (ExplosionEffect *explosion = explosions, *end = explosions + MAX_EXPLOSIONS; explosion < end; explosion++) {
        if (!explosion->active) {
            explosion->active = true;
            explosion->position.x = x;
            explosion->position.y = y;
            explosion->animation_frame_counter = 0;
            break;
        }
    }
}
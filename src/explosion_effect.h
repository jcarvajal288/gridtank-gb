#ifndef GT_EXPLOSION_EFFECT_H
#define GT_EXPLOSION_EFFECT_H

#include <stdint.h>

#include "point.h"

typedef struct {
    bool active;
    Point8 position;
    uint8_t animation_frame_counter;
} ExplosionEffect;

uint8_t init_explosion_effect(uint8_t);
uint8_t draw_explosion_effects(uint8_t);
void update_explosion_effects(uint8_t);
void add_explosion_effect(uint8_t, uint8_t);

#endif
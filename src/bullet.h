#ifndef GT_BULLET_H
#define GT_BULLET_H

#include "point.h"

typedef struct {
    Point8 position;
    CardinalDirection direction;
} Bullet;

uint8_t init_bullet(uint8_t);
void add_bullet(Point8*, CardinalDirection);

void update_bullets(void);
uint8_t draw_bullets(uint8_t);

#endif
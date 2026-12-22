#ifndef GT_TANK_H
#define GT_TANK_H

#include <stdint.h>

#include "point.h"

uint8_t init_tank(uint8_t);
uint8_t draw_tank(uint8_t);
void update_tank(uint8_t);
Point8* get_tank_position(void);
void set_tank_position(const Point8*);
void destroy_tank(void);
bool is_tank_dead(void);

#endif
#ifndef GT_TANK_SHELL_H
#define GT_TANK_SHELL_H

#include <stdint.h>

#include "constants.h"
#include "point.h"


uint8_t init_tank_shell(uint8_t);
void update_tank_shell(void);
uint8_t draw_tank_shell(uint8_t);
void fire_tank_shell(uint8_t, uint8_t, CardinalDirection);
Point8* get_tank_shell_position(void);
void destroy_tank_shell(void);


#endif
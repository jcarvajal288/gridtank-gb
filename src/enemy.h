#ifndef GT_ENEMY_H
#define GT_ENEMY_H

#include "enemy_tank.h"
#include "enemy_turret.h"

#include <stdbool.h>

typedef enum {
    TANK,
    TURRET,
} EnemyType;

typedef union {
    EnemyTank enemy_tank;
    EnemyTurret enemy_turret;
} EnemyUnion;

// TODO: positional data can be a part of Enemy and not part of the type unions
typedef struct {
    bool is_alive;
    bool has_fired_this_tick;
    EnemyType type;
    EnemyUnion data;
} Enemy;

void add_turret(uint8_t, uint8_t, CardinalDirection*, uint8_t);
void add_tank(uint8_t, uint8_t, TankDirection*, uint8_t);
void update_enemies(uint8_t, uint8_t);
uint8_t draw_enemies(uint8_t);

void check_for_shot_at_tank(void);
void clear_enemy_shots(void);

#endif
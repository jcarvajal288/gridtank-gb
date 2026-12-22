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
    EnemyTank* tank;
    EnemyTurret* turret;
} EnemyUnion;

typedef struct {
    bool is_alive;
    bool has_fired_this_tick;
    EnemyType type;
    EnemyUnion data;
} Enemy;

Point8* get_enemy_position(Enemy*);

void set_enemies(Enemy*, uint8_t);
void update_enemies(uint8_t, uint8_t);
uint8_t draw_enemies(uint8_t);

void check_for_shot_at_tank(void);
void clear_enemy_shots(void);

#endif
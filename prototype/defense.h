#ifndef DEFENSE_H
#define DEFENSE_H
#include <stdint.h>

/* Hardware-independent game logic: one 20 x 16 tile field, plus a 2-row HUD. */
#define TD_WIDTH 20
#define TD_HEIGHT 16
#define TD_MAX_TOWERS 12
#define TD_MAX_ENEMIES 10
#define TD_WAVES 5

typedef struct { uint8_t x, y; } TDPoint;
typedef enum { TD_ARCHER, TD_BALLISTA } TDTowerKind;
typedef enum { TD_READY, TD_WAVE, TD_VICTORY, TD_DEFEAT } TDPhase;
typedef enum { TD_OK, TD_BAD_TILE, TD_OCCUPIED, TD_TOO_POOR, TD_FULL, TD_BAD_PHASE, TD_BAD_KIND } TDResult;
typedef struct { uint8_t x, y, kind, cooldown; } TDTower;
typedef struct { uint8_t active, path_index, progress, hp, speed; } TDEnemy;
typedef struct {
    TDTower towers[TD_MAX_TOWERS];
    TDEnemy enemies[TD_MAX_ENEMIES];
    uint16_t gold, defeated;
    uint8_t lives, wave, phase, tower_count, spawned, spawn_delay;
} TDGame;

void td_init(TDGame *g);
uint8_t td_is_path(uint8_t x, uint8_t y);
TDPoint td_enemy_position(const TDEnemy *enemy);
uint8_t td_tower_cost(TDTowerKind kind);
TDResult td_place(TDGame *g, uint8_t x, uint8_t y, TDTowerKind kind);
TDResult td_start_wave(TDGame *g);
void td_tick(TDGame *g);
#endif

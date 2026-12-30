#include "defense.h"
#include <string.h>

static const TDPoint road[] = {
    {0,3},{1,3},{2,3},{3,3},{4,3},{5,3},
    {5,4},{5,5},{5,6},{5,7},{5,8},{5,9},{5,10},
    {6,10},{7,10},{8,10},{9,10},{10,10},{11,10},{12,10},{13,10},
    {13,9},{13,8},{13,7},{13,6},
    {14,6},{15,6},{16,6},{17,6},{18,6},{19,6}
};
#define PATH_LEN ((uint8_t)(sizeof(road) / sizeof(road[0])))
#define STEP_UNITS 8
typedef struct { uint8_t cost, range, damage, reload; } TowerStats;
static const TowerStats stats[] = {{12,3,1,5},{20,4,3,11}};
typedef struct { uint8_t count, hp, speed, interval; } WaveStats;
static const WaveStats waves[TD_WAVES] = {
    {6,4,1,24}, {8,6,1,20}, {10,8,2,20}, {12,12,2,18}, {15,18,2,16}
};

void td_init(TDGame *g) {
    memset(g,0,sizeof(*g));
    g->gold=40; g->lives=10; g->phase=TD_READY;
}
uint8_t td_is_path(uint8_t x,uint8_t y) {
    uint8_t i;
    for(i=0;i<PATH_LEN;i++) if(road[i].x==x && road[i].y==y) return 1;
    return 0;
}
TDPoint td_enemy_position(const TDEnemy *e) {
    return road[e->path_index<PATH_LEN ? e->path_index : PATH_LEN-1];
}
uint8_t td_tower_cost(TDTowerKind kind) {
    return (unsigned)kind <= TD_BALLISTA ? stats[kind].cost : 0;
}
TDResult td_place(TDGame *g,uint8_t x,uint8_t y,TDTowerKind kind) {
    uint8_t i;
    TDTower *t;
    if(g->phase!=TD_READY && g->phase!=TD_WAVE) return TD_BAD_PHASE;
    if((unsigned)kind>TD_BALLISTA) return TD_BAD_KIND;
    if(x>=TD_WIDTH || y>=TD_HEIGHT || td_is_path(x,y)) return TD_BAD_TILE;
    for(i=0;i<g->tower_count;i++)
        if(g->towers[i].x==x && g->towers[i].y==y) return TD_OCCUPIED;
    if(g->tower_count>=TD_MAX_TOWERS) return TD_FULL;
    if(g->gold<stats[kind].cost) return TD_TOO_POOR;
    t=&g->towers[g->tower_count++];
    t->x=x; t->y=y; t->kind=(uint8_t)kind; t->cooldown=0;
    g->gold-=stats[kind].cost;
    return TD_OK;
}
TDResult td_start_wave(TDGame *g) {
    if(g->phase!=TD_READY || g->wave>=TD_WAVES) return TD_BAD_PHASE;
    g->phase=TD_WAVE; g->spawned=0; g->spawn_delay=0; ++g->wave;
    return TD_OK;
}
static uint8_t distance(uint8_t x,uint8_t y,TDPoint p) {
    return (uint8_t)((x>p.x?x-p.x:p.x-x)+(y>p.y?y-p.y:p.y-y));
}
static void spawn(TDGame *g,const WaveStats *w) {
    uint8_t i;
    if(g->spawned>=w->count) return;
    if(g->spawn_delay) { --g->spawn_delay; return; }
    for(i=0;i<TD_MAX_ENEMIES;i++) {
        TDEnemy *e=&g->enemies[i];
        if(!e->active) {
            e->active=1; e->path_index=0; e->progress=0; e->hp=w->hp; e->speed=w->speed;
            ++g->spawned; g->spawn_delay=(uint8_t)(w->interval-1); return;
        }
    }
}
static void move_enemies(TDGame *g) {
    uint8_t i;
    for(i=0;i<TD_MAX_ENEMIES;i++) {
        TDEnemy *e=&g->enemies[i];
        if(!e->active) continue;
        e->progress=(uint8_t)(e->progress+e->speed);
        if(e->progress>=STEP_UNITS) {
            e->progress-=STEP_UNITS; ++e->path_index;
            if(e->path_index>=PATH_LEN) {
                e->active=0;
                if(g->lives) --g->lives;
                if(!g->lives) { g->phase=TD_DEFEAT; return; }
            }
        }
    }
}
static void fire_towers(TDGame *g) {
    uint8_t i,j;
    for(i=0;i<g->tower_count;i++) {
        TDTower *t=&g->towers[i];
        const TowerStats *s=&stats[t->kind];
        uint8_t best=TD_MAX_ENEMIES;
        uint16_t best_progress=0;
        if(t->cooldown) { --t->cooldown; continue; }
        for(j=0;j<TD_MAX_ENEMIES;j++) {
            TDEnemy *e=&g->enemies[j];
            uint16_t p;
            if(!e->active || distance(t->x,t->y,td_enemy_position(e))>s->range) continue;
            p=(uint16_t)e->path_index*STEP_UNITS+e->progress;
            if(best==TD_MAX_ENEMIES || p>best_progress) { best=j; best_progress=p; }
        }
        if(best<TD_MAX_ENEMIES) {
            TDEnemy *e=&g->enemies[best];
            t->cooldown=(uint8_t)(s->reload-1);
            if(e->hp<=s->damage) { e->active=0; e->hp=0; ++g->defeated; g->gold+=3; }
            else e->hp-=s->damage;
        }
    }
}
void td_tick(TDGame *g) {
    const WaveStats *w;
    uint8_t i;
    if(g->phase!=TD_WAVE) return;
    w=&waves[g->wave-1];
    spawn(g,w); move_enemies(g);
    if(g->phase==TD_DEFEAT) return;
    fire_towers(g);
    if(g->spawned<w->count) return;
    for(i=0;i<TD_MAX_ENEMIES;i++) if(g->enemies[i].active) return;
    g->gold+=8;
    for(i=0;i<g->tower_count;i++) g->towers[i].cooldown=0;
    g->phase=g->wave==TD_WAVES ? TD_VICTORY : TD_READY;
}

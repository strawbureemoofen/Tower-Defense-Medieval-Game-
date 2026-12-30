#include "defense.h"
#include <assert.h>
#include <stdio.h>
static void finish_wave(TDGame *g) {
    unsigned i;
    assert(td_start_wave(g)==TD_OK);
    for(i=0;i<20000 && g->phase==TD_WAVE;i++) td_tick(g);
    assert(i<20000);
}
int main(void) {
    TDGame g;
    td_init(&g);
    assert(sizeof(g)<256);
    assert(g.gold==40 && g.lives==10 && g.phase==TD_READY);
    assert(td_is_path(0,3) && td_is_path(19,6) && !td_is_path(7,7));
    assert(td_place(&g,0,3,TD_ARCHER)==TD_BAD_TILE);
    assert(td_place(&g,20,0,TD_ARCHER)==TD_BAD_TILE);
    assert(td_place(&g,4,4,(TDTowerKind)99)==TD_BAD_KIND);
    assert(td_place(&g,4,4,TD_BALLISTA)==TD_OK);
    assert(td_place(&g,4,4,TD_ARCHER)==TD_OCCUPIED);
    assert(td_place(&g,12,8,TD_BALLISTA)==TD_OK);
    assert(td_place(&g,7,7,TD_ARCHER)==TD_TOO_POOR);
    assert(g.gold==0 && g.tower_count==2);
    finish_wave(&g);
    assert(g.phase==TD_READY && g.defeated==6 && g.lives==10 && g.gold==26);
    assert(td_place(&g,6,7,TD_BALLISTA)==TD_OK);
    finish_wave(&g);
    assert(g.phase==TD_READY && g.lives==10);
    assert(td_place(&g,11,9,TD_BALLISTA)==TD_OK);
    finish_wave(&g);
    assert(g.phase==TD_READY && g.lives>0);
    assert(td_place(&g,5,2,TD_ARCHER)==TD_OK);
    assert(td_place(&g,14,8,TD_BALLISTA)==TD_OK);
    finish_wave(&g);
    assert(g.phase==TD_READY && g.lives>0);
    assert(td_place(&g,6,4,TD_BALLISTA)==TD_OK);
    assert(td_place(&g,12,6,TD_BALLISTA)==TD_OK);
    finish_wave(&g);
    assert(g.phase==TD_VICTORY && g.lives>0);
    assert(td_start_wave(&g)==TD_BAD_PHASE);
    assert(td_place(&g,1,1,TD_ARCHER)==TD_BAD_PHASE);
    printf("Victory test: wave %u, %u lives, %u enemies defeated\n",g.wave,g.lives,g.defeated);
    td_init(&g); finish_wave(&g);
    assert(g.phase==TD_READY && g.lives==4 && g.defeated==0);
    finish_wave(&g);
    assert(g.phase==TD_DEFEAT && g.lives==0);
    printf("Defeat test: wave %u, no towers\n",g.wave);
    td_init(&g); g.gold=1000;
    for(unsigned i=0;i<TD_MAX_TOWERS;i++) assert(td_place(&g,(uint8_t)i,0,TD_ARCHER)==TD_OK);
    assert(td_place(&g,15,0,TD_ARCHER)==TD_FULL);
    assert(td_start_wave(&g)==TD_OK && td_start_wave(&g)==TD_BAD_PHASE);
    puts("All gameplay tests passed.");
    return 0;
}

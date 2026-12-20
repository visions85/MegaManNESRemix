/* [MM9] The flow around Mega Man 9's Wily Castle (crossover 84-87 = st09-st0c), mm6_wily9.c.
 *
 * The MM9 select page's centre opens when the eight MM9 Robot Masters are beaten. The stages follow each other; HP and
 * weapons are full at each. After Wily 4 the MM9 select page with the centre marked cleared; choosing it again starts at
 * Wily 1. Continue and the centre resume the stage reached (save version 18).
 * A stage is cleared when its boss calls mm6_wily9_boss_down.
 *
 * QA: MM6_WILY9_OPEN=1 opens the centre; MM6_WILY9_CLEAR=N clears a stage N frames after it loads; MM6_WILY9_TRACE=1. */
#ifndef MM6_WILY9_H
#define MM6_WILY9_H
#include <stdint.h>

uint8_t mm6_wily9_beaten(void);            /* save: stages cleared, bit i = stage 84 + i */
uint8_t mm6_wily9_flags(void);             /* save: bits 0-1 the stage reached, 0x80 cleared */
uint8_t mm6_wily9_refights(void);          /* save: Wily 4's rematches won */
void mm6_wily9_set_progress(uint8_t beaten, uint8_t flags, uint8_t refights);
void mm6_wily9_set_refights(uint8_t mask);
int mm6_wily9_unlocked(void);
int mm6_wily9_cleared(void);
int mm6_wily9_entry_stage(void);           /* the stage the centre enters */
int mm6_wily9_cell_stage(int cell);        /* MM9 page cell -> stage: -2 not ours, -1 closed */
void mm6_wily9_leave(void);                /* EXIT STAGE: nothing pending */
void mm6_wily9_boss_down(int k, int hold); /* the stage's boss is beaten: clear `hold` frames later */
void mm6_wily9_warp(int k, int page);      /* reload at `page` (no life lost) */
/* from mm6_exit.c's hooks: 3E:CD84 the result (1 = RTS taken), 3E:CDC3 a load */
int mm6_wily9_result(void);
void mm6_wily9_stage_begin(void);
void mm6_wily9_frame(void);
void mm6_wily9_enable(int on);
void mm6_wily9_register(void);
#endif

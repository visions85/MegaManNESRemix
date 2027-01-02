/* [MM7] The flow around Mega Man 7's castle (crossover 197-200 = Rockman 7 FC's wily1-wily4), mm6_wily7.c; MM10's is the pattern (mm6_wily10.h).
 *
 * The MM7 select page's centre opens when its eight Robot Masters are beaten. The stages follow each other, energy full at each; after
 * Wily 4 the ending (mm6_ending7.h) and the select page with the centre marked cleared, and choosing it again starts at Wily 1. Continue and the centre resume the
 * stage reached (save version 33). A stage is won when its boss calls mm6_wily7_boss_down: the fanfare, and he beams away.
 *
 * QA: MM6_WILY7_OPEN=1 opens the centre; MM6_WILY7_CLEAR=N clears a stage N frames after it loads; MM6_WILY7_TRACE=1. */
#ifndef MM6_WILY7_H
#define MM6_WILY7_H
#include <stdint.h>

uint8_t mm6_wily7_beaten(void);            /* save: stages cleared, bit i = stage 197 + i */
uint8_t mm6_wily7_flags(void);             /* save: bits 0-1 the stage reached, 0x80 cleared */
uint8_t mm6_wily7_refights(void);          /* save: Wily 4's rematches won, bit = the Robot Master's stage slot */
void mm6_wily7_set_progress(uint8_t beaten, uint8_t flags, uint8_t refights);
void mm6_wily7_set_refights(uint8_t mask);
int mm6_wily7_unlocked(void);
int mm6_wily7_cleared(void);
int mm6_wily7_cell_stage(int cell);        /* the MM7 page's centre: the stage it enters, -1 closed */
uint8_t mm6_wily7_enter(int k);            /* stage k is chosen: $51 */
void mm6_wily7_leave(void);                /* EXIT STAGE: nothing pending */
void mm6_wily7_boss_down(int k, int hold); /* the stage's boss is beaten: the fanfare `hold` frames later */
int mm6_wily7_won(int k);                  /* .. and since then */
void mm6_wily7_warp(int k, int page);      /* reload at `page` (no life lost) */
void mm6_wily7_beam_out(void);             /* he beams away; $F0 = 1 when he is gone */
/* from mm6_exit.c's hooks: 3E:CD84 the result (1 = RTS taken), 3E:CDC3 a load */
int mm6_wily7_result(void);
void mm6_wily7_stage_begin(void);
void mm6_wily7_frame(void);
void mm6_wily7_enable(int on);
void mm6_wily7_register(void);

/* ---- Wily 4's capsules and rematches (mm6_wily7h.c) */
enum { MM6_WILY7H_LAMP = 2, MM6_WILY7H_HUB = 3, MM6_WILY7H_OUT = 12, MM6_WILY7H_LAST = 15 };   /* pages: the first capsule, the eight, the way on after them, the last fight */
int mm6_wily7h_open(int i);                /* capsule i (k_gate) leads somewhere now */
int mm6_wily7h_guest(void);                /* the rematch on now: the Robot Master's own stage (189-196), -1 none (as mm6_wily10h_guest) */
int mm6_wily7h_guest_page(void);
int mm6_wily7h_landing(void);              /* he comes out of a capsule: his place is set */
void mm6_wily7h_leave(void);
int mm6_wily7h_risen(void);                /* $F0 = 1: he has beamed away after a rematch, and warps on: 1 */
void mm6_wily7h_result(void);
void mm6_wily7h_loaded(int warped);
void mm6_wily7h_frame(void);
void mm6_wily7h_enable(int on);
void mm6_wily7h_register(void);
enum { W4_SW_CAPS7 = 0x70 };               /* switch groups (0x70-0x77): a rematch's capsule, closed (w4_change7, mm6_e7_castle.h) */
#endif

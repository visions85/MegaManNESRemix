/* [MM10] The flow around Mega Man 10's Wily Castle (crossover 139-143 = st09-st0d), mm6_wily10.c; MM9's is the pattern (mm6_wily9.h).
 *
 * The MM10 select page's centre opens when its eight Robot Masters are beaten. The stages follow each other, energy full at each;
 * after Wily 5 the select page with the centre marked cleared, and choosing it again starts at Wily 1. Continue and the centre
 * resume the stage reached (save version 24). A stage is cleared when its boss calls mm6_wily10_boss_down.
 *
 * QA: MM6_WILY10_OPEN=1 opens the centre; MM6_WILY10_CLEAR=N clears a stage N frames after it loads; MM6_WILY10_TRACE=1. */
#ifndef MM6_WILY10_H
#define MM6_WILY10_H
#include <stdint.h>

uint8_t mm6_wily10_beaten(void);           /* save: stages cleared, bit i = stage 139 + i */
uint8_t mm6_wily10_flags(void);            /* save: bits 0-2 the stage reached, 0x80 cleared */
uint8_t mm6_wily10_refights(void);         /* save: Wily 4's rematches won, bit = the Robot Master's stage slot */
uint8_t mm6_wily10_before_stage(void);                   /* a Robot Master's stage of MM10 is chosen: the $51 for the scene after four, 0 none */
void mm6_wily10_set_progress(uint8_t beaten, uint8_t flags, uint8_t refights);
void mm6_wily10_set_refights(uint8_t mask);
int mm6_wily10_unlocked(void);
int mm6_wily10_cleared(void);
int mm6_wily10_cell_stage(int cell);       /* the MM10 page's centre: the stage it enters, -1 closed */
uint8_t mm6_wily10_enter(int k);           /* stage k is chosen: $51 */
void mm6_wily10_leave(void);               /* EXIT STAGE: nothing pending */
void mm6_wily10_boss_down(int k, int hold);/* the stage's boss is beaten: clear `hold` frames later */
void mm6_wily10_warp(int k, int page);     /* reload at `page` (no life lost) */
/* from mm6_exit.c's hooks: 3E:CD84 the result (1 = RTS taken), 3E:CDC3 a load */
int mm6_wily10_result(void);
void mm6_wily10_stage_begin(void);
void mm6_wily10_frame(void);
void mm6_wily10_enable(int on);
void mm6_wily10_register(void);

/* ---- Wily 4's teleporters and rematches (mm6_wily10h.c) */
enum { MM6_WILY10H_LAMP = 5, MM6_WILY10H_HUB = 6, MM6_WILY10H_OUT = 7, MM6_WILY10H_LAST = 16 };   /* pages: the first teleporter, the eight, the one after them, the last fight */
int mm6_wily10h_gate(int page, int x, int y);   /* 1 = the teleporter at MM10's (x, y) of that page is there now */
int mm6_wily10h_guest(void);               /* the rematch on now: the Robot Master's own stage (131-138), -1 none (as mm6_wily9h_guest) */
int mm6_wily10h_guest_page(void);
int mm6_wily10h_landing(void);             /* he comes out of a teleporter: his place is set */
void mm6_wily10h_leave(void);
void mm6_wily10h_result(void);
void mm6_wily10h_loaded(int warped);
void mm6_wily10h_frame(void);
void mm6_wily10h_enable(int on);
void mm6_wily10h_register(void);
#endif

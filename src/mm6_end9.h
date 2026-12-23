/* [E9] Mega Man 9's Endless Attack (crossover 89-130): the run (mm6_end9.c). */
#ifndef MM6_END9_H
#define MM6_END9_H
#include <stdint.h>
#include "mm6_endnes.h"

enum { MM6_END9_MAX = 99999 };

/* The best screen count (the save's, version 21) and the last run's (-1 none since the title). */
uint32_t mm6_end9_best(void);
void mm6_end9_set_best(uint32_t n);
int32_t mm6_end9_last(void);
void mm6_end9_forget_last(void);
/* The select cell: the stage a new run starts in (its first segment, MM9's chooser), -1 if Endless is not there. */
int mm6_end9_there(void);
int mm6_end9_start(void);
/* The level a run has reached (0-28; 0 none): MM9 adds it to the damage he takes. */
int mm6_end9_level(void);
/* An arena's fight: the Robot Master's own stage (76-83), whose kinds, sprites and colours the enemy module runs (as
 * mm6_wily9h_guest); -1 none. */
int mm6_end9_guest(void);
int mm6_end9_guest_page(void);
/* [ES] Super Endless: its segments (past them the arenas), one is there, and one played by this module */
int mm6_end9_segs(void);
int mm6_end9_ready(int e);
int mm6_end9_take(const Mm6EndTake *t);
/* from mm6_exit.c: the result hook (1 = handled: back to the select; 2 = handled: a stage loads), a stage loads, the stage is left by the menu */
int mm6_end9_result(void);
void mm6_end9_stage_begin(void);
void mm6_end9_leave(void);
/* from mm6_crossover.c */
void mm6_end9_frame(void);
void mm6_end9_enable(int on);
void mm6_end9_register(void);
#endif

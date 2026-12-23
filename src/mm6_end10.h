/* [E10] Mega Man 10's Endless Attack (crossover 147-188): the run (mm6_end10.c; the functions are mm6_end9.h's). */
#ifndef MM6_END10_H
#define MM6_END10_H
#include <stdint.h>
#include "mm6_endnes.h"
uint32_t mm6_end10_best(void);                            /* the save's, version 27: one record for all characters, as MM10's */
void mm6_end10_set_best(uint32_t n);
int32_t mm6_end10_last(void);
void mm6_end10_forget_last(void);
int mm6_end10_there(void);
int mm6_end10_start(void);
int mm6_end10_level(void);
int mm6_end10_guest(void);
int mm6_end10_guest_page(void);
int mm6_end10_segs(void);
int mm6_end10_ready(int e);
int mm6_end10_take(const Mm6EndTake *t);
int mm6_end10_result(void);
void mm6_end10_stage_begin(void);
void mm6_end10_leave(void);
void mm6_end10_frame(void);
void mm6_end10_enable(int on);
void mm6_end10_register(void);
int mm6_end10_paint(uint32_t *out, int width, int origin); /* the count (mm6_end9_paint calls it) */
#endif

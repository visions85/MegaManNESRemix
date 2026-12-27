/* [H3] MM3 endgame set pieces that are not bosses (mm6_set3.c): Wily 3's conveyor rows. */
#ifndef MM6_SET3_H
#define MM6_SET3_H
#include <stdint.h>
/* MM3's walls for Hard Knuckle ($5D, Wily 1 and Wily 3): the slot of a standing one that meets the world box [x0,x1) x [y0,y1),
 * or -1; break: every one of them, how many. Only through mm6_crossover_crash_blast / _fist_blast and wpn_solid. */
int mm6_set3_wall_at(int x0, int y0, int x1, int y1);
int mm6_set3_wall_break(int x0, int y0, int x1, int y1);
void mm6_set3_enable(int on);   /* from mm6_wily3h_enable */
void mm6_set3_frame(void);      /* frame_end, from mm6_wily3h_frame */
#endif

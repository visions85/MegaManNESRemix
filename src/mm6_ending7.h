/* [MM7] Mega Man 7's ending, as Rockman 7 FC has it (mm6_ending7.c; tools/crossover/mm7/STAGE_wily4.md), in MM6's castle-map screen like mm6_scene7.h:
 * the castle flow (mm6_wily7.c) calls mm6_ending7_begin after Wily 4 and, on a 1, lets MM6 run its castle map ($51 = $0C, $F0 = 4). After it comes
 * the MM7 select page, and the save is written (it was before the ending too). mm6_scene10.c's functions call these first.
 * QA: MM6_ENDING7=castle|flames|bass|bosses|roll|last starts at that part; MM6_ENDING7_SKIP=N starts N frames further in; MM6_ENDING7_TRACE=1. */
#ifndef MM6_ENDING7_H
#define MM6_ENDING7_H
#include <stdint.h>
int mm6_ending7_begin(void);                      /* 0 = no ending (Rockman 7 FC's pictures are missing) */
int mm6_ending7_wanted(void);
int mm6_ending7_active(void);
int mm6_ending7_on_map(void);
int mm6_ending7_on_wait(void);
int mm6_ending7_on_select(void);
int mm6_ending7_skip(int now);                    /* mm6_skip.c, as mm6_scene9_skip_ending */
int mm6_ending7_picture(void);                    /* 1: draws its picture into mm6_scene9.c's */
int mm6_ending7_wide(uint32_t *out, int width, int origin);   /* [WIDE] 1: its picture over the whole width (mm6_view.c, sides) */
void mm6_ending7_enable(int on);
void mm6_ending7_register(void);
#endif

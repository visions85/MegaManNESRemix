/* [MM7] Rockman 7 FC's screen before a boss stage (mm6_intro7.c), run by mm6_intro9.c's hooks. t is the screen's clock. */
#ifndef MM6_INTRO7_H
#define MM6_INTRO7_H
#include <stdint.h>
int mm6_intro7_ready(int stage);                 /* MM7 stage 0-7 (0 Burst Man): its pictures are there */
int mm6_intro7_end(void);                        /* frames until the fade out */
int mm6_intro7_picture(int stage, int t, uint8_t (*dot)[256]);   /* 240 lines of the BG palette's colours 0-3 (mm6_sellook7.c's); 0: none */
/* the boss: his 8 x 8 px pieces (OAM's four bytes; tiles from `first` on) and their patterns; returns how many. His two palettes */
int mm6_intro7_boss(int stage, int t, int first, uint8_t (*oam)[4], uint8_t (*pattern)[16], int most);
void mm6_intro7_colours(int stage, uint8_t pal[8]);
/* [INTRO] the remix's intro (mm6_remix.c): him `tick` frames into the pose he takes there, the last picture held: each of his dots, a NES colour, from
 * his picture's corner. 0: no picture */
int mm6_intro7_pose(int stage, int tick, void (*dot)(int x, int y, uint8_t color));
/* [WIDE] the picture beside the screen, at x < 8 (the console leaves the first columns black) or from 256 on: a colour of the palettes (BG 0-3, sprite 17-23) */
int mm6_intro7_beside(int stage, int t, int x, int y);
#endif

/* [MM10] Mega Man 10's screen before a boss stage (mm6_intro10.c), run by mm6_intro9.c's hooks: present when the player's MM10
 * files are. t is the screen's clock. */
#ifndef MM6_INTRO10_H
#define MM6_INTRO10_H
#include <stdint.h>
int mm6_intro10_load(const char *dir);           /* st_start.bin, beside the stage files; 0 = not usable */
int mm6_intro10_ready(int stage);                /* MM10 stage 0-7 (select order): the picture and his sprites are there */
int mm6_intro10_end(void);                       /* frames until the fade out */
void mm6_intro10_picture(int stage, int t, uint8_t (*dot)[256], uint8_t band[15]);     /* 240 lines of BG colours 0-3; 16-line rows in BG palette 1 */
int mm6_intro10_bg_colors(int stage, int t, uint8_t out[16]);   /* NES colours; 1 = they change in this frame */
/* the boss, out of his silhouette: his set and frame, his origin on the screen, mirrored; 0 = not (or as a silhouette) */
int mm6_intro10_boss(int stage, int t, unsigned *set, int *frame, int *x, int *y, int *flip);
#endif

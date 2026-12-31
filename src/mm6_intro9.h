/* [MM9] Mega Man 9's screen before a boss stage (mm6_intro9.c): present when the player's MM9 files are. */
#ifndef MM6_INTRO9_H
#define MM6_INTRO9_H
int mm6_intro9_load(void);                       /* st_start.bin, beside the stage files; 0 = not usable */
void mm6_intro9_enable(int on);
/* [WGET] the band and stars for MM9's weapon-get screen (mm6_wget9.c): t is the intro's clock (band opens at 16, stars at
 * 48); dot is 240 lines of BG colours 0-3; band[r]: 16-line row r takes BG palette 1 */
#include <stdint.h>
enum { MM6_SCREEN_PIECES = 128 };                /* a figure on such a screen: at most so many sprites (the OAM has room for 64 at a time) */
/* the console's sprite list (256 bytes) and the same pieces from front to back: with "No sprite flicker" the picture has them all (mm6_view.c) */
void mm6_view_screen(const uint8_t *sent, const uint8_t (*piece)[4], int count);
/* a boss's name in Japanese (mm6_lang.c) in the middle of a line, its first letters: 0 it has none */
int mm6_intro_word(const char *name, int most, int line, int ink, uint8_t (*dot)[256]);
int mm6_intro9_ready(void);                      /* st_start.bin and its map 9 ("YOU GOT A NEW WEAPON!") */
void mm6_intro9_picture(int t, uint8_t (*dot)[256], uint8_t band[15]);
void mm6_intro9_got(int col, int line, uint8_t (*dot)[256]);              /* map 9's cell at column col, NES line `line` */
int mm6_intro9_cut(uint8_t (*dot)[256], const uint8_t band[15], uint8_t chr[0x1000], uint8_t nt[0x400]);   /* tiles used */
void mm6_intro9_bg_colors(uint8_t out[16]);      /* the picture's BG colours as NES colours */
int mm6_intro9_beside7(int x, int y);           /* [MM7] [WIDE] mm6_intro7_beside for the picture on the screen, -1: it is another one */
void mm6_intro9_register(void);
#endif

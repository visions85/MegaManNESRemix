/* mm6_title_rock.c: the ROCKMAN titles (user, 2026-12-31): no number, the game's own Japanese subtitle, FAMICOM REMIX under it. In English
 * with Rockman's names the subtitle is translated. Rockman 2-6: rows 6-13 of the title, the rest of the screen stays the USA game's. */
#ifndef MM6_TITLE_ROCK_H
#define MM6_TITLE_ROCK_H
#include <stdint.h>
enum { MM6_ROCK_ROW = 6, MM6_ROCK_ROWS = 8 };                /* rows 6-7 want colours a, 8-11 b, 12-13 c; the number went down to row 17 */
typedef struct {
    int n;                                                   /* its tiles: number and picture */
    uint8_t tile[256], chr[256][16];
    uint8_t nt[MM6_ROCK_ROWS][32];                           /* blank: tile given as such */
    uint8_t a[3], b[3], c[3];                                /* colours 1-3 */
} Mm6Rock;
const uint8_t *mm6_rock_rom(int game);                       /* Rockman 1-6's data behind the header; NULL not there */
int mm6_rock_on(void);                                       /* the titles say ROCKMAN */
/* game 2-6; used: tiles that are not to be touched; NULL: not possible (it says why), the title stays MEGA MAN */
const Mm6Rock *mm6_rock_title(int game, const uint8_t used[256], uint8_t blank);
/* The same, written into a title that stands: the picture, the number's place cleared, the colours pal[0] rows 6-7, [1] 8-11, [2] 12-13;
 * words: the palette of the menu's words becomes another (-1: stays). nt: the screen now. The caller sets the colours. */
const Mm6Rock *mm6_rock_draw(int game, const uint8_t *nt, uint8_t blank, void (*write)(uint16_t at, uint8_t v), const uint8_t pal[3], int words, int to);
/* A nametable's attribute byte with these rows' colours: pal[0] rows 6-7, [1] 8-11, [2] 12-13 */
uint8_t mm6_rock_attr(unsigned at, uint8_t old, const uint8_t pal[3]);   /* at: 0-63 */

/* Rockman 1's whole screen: another picture than Mega Man's. menu: the first row and column for the words */
typedef struct { uint8_t chr[0x2000], nt[0x400], pal[32], oam[44]; } Mm6Rock1;
const Mm6Rock1 *mm6_rock1_page(void);

/* 7, 9 and 10 (drawn by mm6_scene9.c, in their own files' pictures): the caller draws the logo's lines mm6_rock_up() higher than they were;
 * then this takes the number away and puts the words there. dx: the logo's way to its place, line_dx: the last line's; ink: the last line's
 * colours 1-3; wedge, white: the logo's, 0 while they are dark */
int mm6_rock_up(int game);
void mm6_rock_finish(int game, int dx, int line_dx, const uint16_t ink[4], uint16_t wedge, uint16_t white);
#endif

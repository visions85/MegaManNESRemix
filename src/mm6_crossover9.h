/* Mega Man 9 stages for the crossover (mm6_crossover9.c): the player's own unpacked game files, each
 * stage's route as MM6 pages / scroll objects (mm6_crossover4.h's types), and the per-frame terrain
 * runtime (per-page BG palettes, checkpoints). Private to mm6_crossover.c. */
#ifndef MM6_CROSSOVER9_H
#define MM6_CROSSOVER9_H
#include <stdint.h>
#include "mm6_crossover4.h"

/* DIR with MM9's unpacked stage files (stNN.bin), or a folder above them; 0 when none is usable */
int mm6_crossover_set_mm9_dir(const char *dir);
int mm6_crossover_has_mm9(int s);          /* MM9 stage s (0-7, st01-st08) is loaded and has a route here */
int mm6x9_build(void);                     /* analyse the loaded stages; 0 when none */
const M4Layout *mm6x9_layout(int s);       /* after mm6x9_build, or NULL */
const uint8_t *mm6x9_chr(int s);           /* BG CHR (256 tiles) */
int mm6x9_ntiles(int s);                   /* tiles used of the 256 */
const uint8_t *mm6x9_page_palette(int s, int page);   /* 16 BG colours */
int mm6x9_row_free(int s, int page, int r);           /* neither the page nor the next uses BG colour row r */
const uint8_t *mm6x9_palette(int s);       /* the 16 BG colours of page 0 */
/* Metatile of MM6 page `page` cell (x16, y16): BG tiles (TL TR BL BR), palette; returns the MM9 collision
 * attribute (M9_*), -1 outside. */
enum { M9_AIR = 0, M9_WALL = 1, M9_LADDER = 2, M9_LTOP = 3, M9_FRONT = 0x200, M9_SPIKE = 0x801 };
int mm6x9_cell(int s, int page, int x16, int y16, uint8_t tiles[4], uint8_t *pal);
int mm6x9_page_of(int s, int gx, int gy);  /* the MM6 page of a room of the grid, -1 not on the route */
int mm6x9_door_row(int s);                 /* the first of boss door A's 4 rows */
uint8_t mm6x9_beam_y(int s, int page, int (*solid_top)(int s, int page, int x16, int y16));
void mm6x9_frame(int k);                   /* per frame while crossover stage k (76-83) is chosen */
#endif

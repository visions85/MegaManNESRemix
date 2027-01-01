#pragma once
#include <stdint.h>
/* What a boss drawn into the background has right of the console's picture. Some of MM1's to MM4's machines are wider than what fits beside him, or
 * come in from the right: their owners copy only the columns the console shows into the nametable. In widescreen the rest stands in the wide part
 * (mm6_world.c). It is only to look at: what he and his shots meet is the game's as ever, and he cannot go there.
 *   begin   a new picture of stage k's boss (each time the canvas is made)
 *   band    tile rows r0 to r1 - 1 of it are shown with the layer's x scroll at x
 *   put     a tile of it: e columns from the one the console's right edge lies in (of that one the console shows the first x & 7 px)
 *   picture [MM7] the same for one made of dots, each a NES colour: a new one
 *   sprite  a part of him that is an object, hidden while it is past the console's edge: it is drawn at stage x, y (x -1: no longer). Asked for in
 *           every frame its owner runs */
enum { MM6_EDGE_COLS = 40, MM6_EDGE_W = MM6_EDGE_COLS * 8 };
void mm6_edge_begin(int k);
void mm6_edge_band(int r0, int r1, int x);
void mm6_edge_put(int e, int row, int tile, int pal);
void mm6_edge_sprite(int slot, int x, int y);
int mm6_edge_sprite_at(int slot, int *y);              /* its x, -1 none (mm6_sprites.c) */
uint32_t mm6_edge_light(uint32_t colour);              /* one who all at once stands there comes up out of the dark */
int mm6_edge_walled(void);                            /* a wall is drawn there: what waits past it is behind it */
uint8_t *mm6_edge_picture(int k);
uint8_t *mm6_edge_inside(void);                       /* that one's 240 lines of 256 as the console has them, by which it is known again on the screen */                       /* 240 lines of MM6_EDGE_W, all 0: nothing */

#pragma once
#include <stdint.h>
/* The cells of Mega Man 6's own stages that change: ice (type $0D, melted by Flame Blast) and boxes ($0B, 32 x 32, and Mr. X's
 * tall $1B, 16 x 64, broken by Power Mega Man). Here for the other games' weapons (user, 2026-12-27; issue 8): fire weapons
 * melt the ice, Super Arm lifts the boxes. x, y: where the picture shows them (world px; y as an object's $04CB). In every
 * other stage nothing is found. */
int mm6_cells_melt(int x0, int y0, int x1, int y1);            /* the ice that meets the box [x0,x1) x [y0,y1): how many pieces */
int mm6_cells_ice(int x0, int y0, int x1, int y1);             /* 1: some of it is there */
int mm6_cells_solid(int x, int y);                             /* ice or a box (wpn_solid does not see them) */
/* the box at x, y: its number (a byte, tall ones with MM6_BOX_TALL), its left top; -1 none. take: it is gone */
enum { MM6_BOX_TALL = 0x100 };
int mm6_cells_box(int x, int y, int *bx, int *by);
void mm6_cells_box_take(int bx, int by);
void mm6_cells_turn(int s, int t, int x, int y);               /* slot s (a shot) becomes MM6's object t there (3A:81F0) */
/* its picture as sprites: 4 pieces of 16 x 16 (square: 2 x 2, tall: one under the other), 4 tiles each (left top, right top, left,
 * right). chr: n <= MM6_BOX_TILES tiles; tile[]: which of them, attr[]: flips and palette. pal: a sprite palette, -1 = the
 * nearest to the box's own colours. */
enum { MM6_BOX_TILES = 15 };
typedef struct { int n; uint8_t chr[MM6_BOX_TILES][16], tile[16], attr[16]; } Mm6BoxArt;
void mm6_cells_box_art(int box, int pal, Mm6BoxArt *a);
void mm6_cells_block_art(const uint8_t *tiles, int pal, Mm6BoxArt *a);   /* the same of 16 tiles of MM1's (a Guts block: 4 quarters, each down, then right) */

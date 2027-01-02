/* Mega Man 9 stages for the crossover (mm6_crossover9.c): the player's own unpacked game files, each
 * stage's route as MM6 pages / scroll objects (mm6_crossover4.h's types), and the per-frame terrain
 * runtime (per-page BG palettes, checkpoints). Private to mm6_crossover.c. */
#ifndef MM6_CROSSOVER9_H
#define MM6_CROSSOVER9_H
#include <stdint.h>
#include "mm6_crossover4.h"

/* DIR with MM9's unpacked stage files (stNN.bin), or a folder above them; 0 when none is usable */
int mm6_crossover_set_mm9_dir(const char *dir);
int mm6x9_third(int s);                              /* [MM10] a third restart's page, 0 none */
int mm6x9_start_x(int s, int page);                  /* [MM10] the x he restarts at on a page, 0 MM6's */
int mm6_crossover_set_mm10_dir(const char *dir);   /* [MM10] its stages as this module's 55 up (mm6x_x9_stage) */
int mm6_crossover_has_wii(int game);       /* Mega Man 9 / 10: 1 all there, 0 no folder named, -1 the folder does not have the whole game, -2 not all its downloads */
enum { MM6X_WII_DLC = 4 };
int mm6_crossover_wii_dlc(int game, int i, const char **name);   /* its download i is there; its name for the player (name may be NULL) */
void mm6_crossover_forget_wii(int game);   /* before another folder is named (mm6_files.c; not after the first power-on) */
const uint8_t *mm6x7_tile(int k, int x, int tile);   /* [MM7] the 16 bytes BG tile slot `tile` has now about stage x of crossover stage k; NULL: not one of MM7's */
int mm6x7_part(int s, int page);           /* [MM7] which part of the map the camera's page needs (M4Layout.split), by the stage index */
int mm6x7_beyond(int k, int x, int y, uint8_t *tile, uint8_t *pal);   /* [MM7] 1: the cell at stage x, y is in none of the pages the map has at the moment; what it shows */
int mm6x7_colours(int k, int page, uint8_t out[16]);   /* [MM7] a page's own 16 colours; the rows it uses, -1 not one of MM7's */
int mm6x9_colours(int k, int page, uint8_t out[16]);   /* the same for any stage of MM9, MM10 and MM7 */
int mm6x9_moving(int k, int page);                     /* the rows of them that move by themselves */
int mm6_e7_glow(int s, int n, int page, unsigned t);   /* [MM7] (mm6_e7.h) the step of palette cycle n of the stage there, -1 it rests, -2 by the clock */
int mm6_e7_step(int s, int who, unsigned t);          /* [MM7] (mm6_e7.h) which step a cell's own picture (mm6_stage7.h: E7_CELLS) shows now */
int mm6_e7_liquid(int s);                  /* [MM7] (mm6_e7.h) the screen y of the liquid that rises and falls, 192 at rest */
int mm6_e7_dark(int s, int page);                      /* how many steps of $10 darker its background is there */
int mm6_e7_purple(int s);                  /* frames since Burst Man's crab was beaten, 60 at most */
int mm6_crossover_has_mm9(int s);          /* MM9 stage s (0-7, st01-st08) is loaded and has a route here */
int mm6x9_build(void);                     /* analyse the loaded stages; 0 when none */
const M4Layout *mm6x9_layout(int s);       /* after mm6x9_build, or NULL */
const uint8_t *mm6x9_chr(int s);           /* BG CHR (256 tiles) */
const uint8_t *mm6x10_bomb_tiles(int frame, int *first);   /* [MM10] special stage 3's bomb blocks: BOMB10_TILES tiles from BG tile *first on, step 0-3 of their turning; NULL none */
enum { BOMB10_TILES = 16 };
int mm6x9_ntiles(int s);                   /* tiles used of the 256 */
const uint8_t *mm6x9_page_palette(int s, int page);   /* 16 BG colours */
int mm6x9_row_free(int s, int page, int r);           /* neither the page nor the next uses BG colour row r */
int mm6x9_row_own(int s, int page, int r);            /* [MM10] the page itself uses BG colour row r */
const uint8_t *mm6x7_tile(int k, int x, int tile); void mm6x7_used(int k, int x0, int x1, uint64_t used[4]); void mm6x7_lend(int k, const uint64_t *slots); int mm6x7_lent(void); void mm6x7_lend_over(void);   /* [MM7] mm6_stage7.h */
void mm6x9_lend_rows(int page, unsigned rows);        /* [MM10] while the camera is on `page`, BG rows (bits) an object colours: mm6x9_frame leaves them */
const uint8_t *mm6x9_palette(int s);       /* the 16 BG colours of page 0 */
/* Metatile of MM6 page `page` cell (x16, y16): BG tiles (TL TR BL BR), palette; returns the MM9 collision
 * attribute (M9_*), -1 outside. */
enum { M9_AIR = 0, M9_WALL = 1, M9_LADDER = 2, M9_LTOP = 3, M9_FRONT = 0x200, M9_SPIKE = 0x801,
       M9_ICE = 0x1001, M9_WATER = 0x8000 /* a flag */ };
int mm6x9_cell(int s, int page, int x16, int y16, uint8_t tiles[4], uint8_t *pal);
int mm6x7_far_shut(int s, int p, int x, int y);          /* [MM7] a cell of a boss shutter's far half: open (mm6x7_bare) until he is through */
int mm6x7_far_open(int k, int x, int y, int tile);      /* [MM7] stage px x, y is in such a cell, and tile is what it has there while it is open */
int mm6x7_bare(int s, int page, int x16, int y16, uint8_t tiles[4]);   /* [MM7] what a cell looks like without what its stage put there (mm6_stage7.h): its palette, -1: it is none */
int mm6x9_grid(int s, int page, int *gx, int *gy);   /* [MM7] ... and the room of a page, 0: no such page */
int mm6x9_page_of(int s, int gx, int gy);
int mm6x9_beside(int s, int page, int from, int to);   /* [MM7] is the page in the part of the map of pages from .. to - 1? Those, one at either side, and where their ways lead */  /* the MM6 page of a room of the grid, -1 not on the route */
int mm6x9_door_row(int s, int b);          /* the first of boss door A's 4 rows ([MM7] b: of door B's) */
uint8_t mm6x9_beam_y(int s, int page, int (*solid_top)(int s, int page, int x16, int y16));
int mm6x9_front(int x, int y);             /* an 8 x 8 sprite part at stage x, screen y is behind what MM9 draws in front */
int mm6_e10_plug(int x, int y);             /* [MM10] ... but not there: a docked pipe robot closes the water's gap (mm6_e10_pump.h) */
int mm6_c10_archives(void);                 /* [MM10] Wily 1: the Weapons Archives beaten since the last restart, a bit each (its song) */
int mm6_c10_archive_light(int page);        /* [MM10] Wily 1: how far the light of a Weapons Archive's room is on, 0-2 (mm6_c10_archive.h) */
void mm6x9_register(void);                 /* hooks and savestate record */
void mm6x9_frame(int k);                   /* per frame while crossover stage k (76-83) is chosen */
/* Magma Man's lava falls are drawn into the background: the cell (x16, y16) of the page as lava and, for a half that is
 * not (yet) lava, as itself in the lava's colours. Tiles TL TR BL BR, all in BG row MM9_LAVA_ROW. 0 = no lava comes there. */
enum { MM9_LAVA_ROW = 2 };
typedef struct { int8_t page, x, y; uint8_t lava[4], self[4]; } Mm9Lava;
const Mm9Lava *mm6x9_lava(int page, int x16, int y16);
enum { M9_SW_BREAK = 2, M9_SW_SHUT = 3, M9_SW_HATCH = 4, M9_SW_BLOCK = 5, M9_SW_PAINT = 6, M9_SW_WALL = 7, M9_SW_PIT = 8, M10_SW_ICE = 10 };               /* switch groups: blocks Hornet Man's pitcher plants break; the shutters of Jewel Man's mini-boss room */
enum { M9_SW_HORN = 12 };                                /* Hornet Man: the floor behind a party horn, gone while it is rolled in (mm6_gimmicks9x.h) */
enum { M9_SW_TUBE = 1 };                                 /* Wily 4: the ninth teleporter's tube (mm6_wily9h.c) */
enum { M10_SW_EXIT = 1, M10_SW_GOAL = 11 };              /* [MM10] what a mini-boss's defeat opens; the front of Strike Man's goals (mm6_e10_mini.h) */
/* [MM10] Sheep Man's vanishing blocks: switch groups M10_SW_CYBER + set (above mm6_crossover.c's SW_CRASH walls); a set's trigger box
 * lies on cells x0 .. x1 - 1 of row y (stage cells); the tiles of the white blink, of a block or of a hazard */
enum { M10_SW_CYBER = 0x40, M10_SW_BELT = 0x7F };        /* BELT: Wily 2's belts, turned round (mm6_e10_wily.h); shares ids as a set does */
/* [MM10] Wily 3's two shafts (mm6_e10_wily.h, the lift): the floor on their first page goes when the lift leaves, blocks on the last one build
 * the way to the exit. mm6x10_lift: p is a page of shaft 0 or 1 (*first, *last its pages), -1 none; mm6x10_bridge: block i of shaft n's, MM6 px */
enum { M10_SW_ARCHIVE = 13,                             /* Wily 1: the floor under the second Weapons Archive (mm6_c10_archive.h) */
       M10_SW_LIFTFLOOR = 14, M10_SW_BRIDGE = 15 };
enum { M10_SW_BLOCKS = 12 };                             /* [MM10] the Block Devil's six blocks in the floor (mm6_c10_block.h): the other picture is the hole */
int mm6x10_lift(int s, int p, int *first, int *last);
int mm6x10_bridge(int n, int i, int *x, int *y);
typedef struct { uint8_t set, x0, x1, y; } Mm10Cyber;
const Mm10Cyber *mm6x10_cyber(int s, int i);            /* NULL: no more */
const uint8_t *mm6x10_cyber_flash(int s, int spike);
int mm6x9_switch(int s, int page, int x16, int y16);    /* the cell's switch group, 0 none */
int mm6x9_alt(int s, int page, int x16, int y16, uint8_t tiles[4], uint8_t *pal);   /* a switch cell's other picture, when that is not blank: 1, under water 2, solid 3, a belt to the right / left 4 / 5, [MM7] a ladder 6, its top 7 */
/* [MM10] Chill Man's ice blocks (group M10_SW_ICE; broken = the other picture): quadrant q (TL TR BL BR) of the cracked one */
const uint8_t *mm6x9_ice_crack(int s, int q);
/* Wily 2's painting robots (mm6_castle9x.h): place i of robot v, NULL none: n cells from x on in row y of the stage (16 px) */
typedef struct { uint8_t v, y, x, n, block; } Mm9Paint;
const Mm9Paint *mm6x9_paint(int v, int i);
/* Wily 1's lava across the room: its 4 rows of tiles, [1] flowing to the left; BG row MM9_FLOW_ROW, as stone row 0 */
enum { MM9_FLOW_ROW = 3 };
typedef struct { uint8_t body[4], front[2][4], back[2][4]; } Mm9Flow;
const Mm9Flow *mm6x9_flow(void);
/* [E9] Endless Attack stage e (0-33 segments, 34-41 boss arenas): first room of the grid, the way on (R L U D), MM9's start (stage px), facing */
typedef struct { uint8_t x, y; const char *way; uint16_t px, py; uint8_t right; } Mm9End;
const Mm9End *mm6x9_end(int e);
const Mm9End *mm6x10_end(int e);                         /* [E10] MM10's */
#endif

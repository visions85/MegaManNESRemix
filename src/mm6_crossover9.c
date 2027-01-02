/* Mega Man 9 stages in the crossover (crossover stages 76-83 = MM9 stages st01-st08: magma hornet galaxy
 * tornado jewel splash plug concrete; 84-87 = st09-st0c, Wily 1-4; 88 = st0e, the special stage of the DLC): terrain; blocks, items, enemies and bosses: mm6_enemies9x.c;
 * music and sounds: mm6_music9.c.
 *
 * The data: --mm9-dir DIR, the player's own unpacked MM9 (WiiWare, USA) stage files, read at start and
 * checked by FNV. Nothing of them is in this source, which holds offsets and the decoded routes only.
 *
 * stNN.bin (big-endian): u32 count, then count + 1 section offsets stored << 1 (bit 0 a flag).
 * - section 0: three u32 offsets: blocks (4 u16 TL TR BL BR: tile << 6 | flips (bit 4 x, bit 5 y) |
 *   palette), a u16 collision attribute per block, rooms of 16 x 14 u16 block numbers;
 * - section 1: 20-byte header (u16 at 4 = tile bytes / 8), 4bpp 8x8 tiles (LOW nibble left), then
 *   32-byte palettes, RGB 5-5-5 with a 0 bit below (NES-like: colours 0-3; Magma and Tornado also 4);
 * - section 6: u32 offset, then stride, filler room, width, height and the room grid.
 * Collision attributes (seen in st08, read off the map): 0 air, 1 solid, 2 ladder, 3 ladder top, $801 spikes;
 * bit $200 = drawn in front of the player (bushes, waterfalls, clouds, the false floor blocks), solid with bit 0: mm6x9_front.
 *
 * The route (k_route): the rooms of the grid the player goes through, in order. MM9's camera gates (wsc_nrm.bin
 * types 0105xxxx) and spawn records (DOL $802711D4: camera x, y, player x, y, facing) give it.
 * An MM9 room is 14 rows, an MM6 page 15: the rooms sit one row down, and row 0 repeats the row above:
 * the bottom row of the room above when the route goes there (so ladders run through), else the room's own
 * top row. Row 15 (off screen) repeats the bottom row.
 *
 * Blocks: a route needs more 32x32 blocks than MM6's 256, so it is converted in two to four parts, each with the pages on
 * both sides of its splits; mm6_crossover.c points the stage's TSA/map aliases at the part of the camera's page.
 *
 * Palettes: MM9 stages use more than 4 BG palettes, but few per room. fit_palettes gives each a BG row such
 * that no page, and no two pages that can be on screen together, need two palettes in one row; mm6x9_frame loads
 * the rows of the page the camera is on, and leaves a row the page does not use as it is: the page left behind is
 * still in view while a room change scrolls. */
#include "mm6_proto.h"
#include "mm6_lang.h"
#include "mm6_versions.h"
#include "mm6_tall.h"
#include "mm6_crossover9.h"
#include "mm6_rm7fc.h"     /* [MM7] */
#include "mm6_layer4.h"
#include "mm6_net.h"
#include "mm6_music10.h"   /* [MM10] */
#include "mm6_crossover.h"
#include "mm6_enemies9x.h"
#include "mm6_music9.h"
#include "mm6_wget.h"
#include "mm6_wily9h.h"
#include "mm6_scene9.h"
#include "mm6_shop.h"
#include "mm6_weapons.h"
#include "mm6_intro9.h"
#include "mm6_intro10.h"
#include "mm6_scene10.h"
#include "mm6_select.h"
#include "cyc_mod.h"
#include "cyc_core.h"
#include "cyc_render.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include "mm6_keep.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define NST (MM6X_X9_MM7 + MM6X_MM7_STAGES)            /* MM9 0-54, [MM10] 55 up, [MM7] 113 up (mm6x_x9_stage) */
#define MM10 MM6X_X9_MM10
#define MM7 MM6X_X9_MM7
#define ROOM_ROWS 14
#define NPAL 16
enum { SPECIAL = 12 };                                  /* MM6X_SPEC9 */
enum { SPEC10 = MM6X_SPEC10_FIRST - MM6X_MM10_FIRST };   /* [MM10] its special stages: MM10 + 13 up */

typedef struct { uint8_t x, y; } RoomAt;                /* a cell of the room grid */
typedef struct {
    uint32_t fnv;                                       /* of the whole stNN.bin */
    int pages, door_page, door_row;                     /* door A: column 15 of door_page, rows door_row .. + 3 (MM6 rows) */
    int cp[2];                                          /* restart pages (spawn records 1 and 2) */
    int split[M4_MAX_PARTS - 1];                        /* M4Layout.split: MM6 has 256 32x32 blocks, the whole route needs more */
    int spawn_row[3];                                   /* the floor row (MM6 rows) under the start and the two restarts, column 8 */
    RoomAt at[M4_MAX_PAGES];
    uint64_t gates;                                     /* pages with a one-way gate at the right edge (GATE_L): the next is a room of its own */
    /* The castle's routes also go left, so their pages are not in the player's order: pages of a row stand from left to right, */
    uint8_t nlink, link[20][2];                         /* and these ways (from, to) replace the one from a section to the next page */
    uint8_t loose;                                      /* the first page reached by teleporter only (0: none) */
    uint8_t col;                                        /* [E9] the column the beam lands in on page 0 (0: 8, MM6's x $80) */
    uint8_t cpx[2];                                     /* [MM10] ... and on the restart pages */
    uint8_t door_rowb;                                  /* [MM7] boss door B's first row, where it is not door A's (0: it is) */
    uint8_t cp3, row3;                                  /* [MM10] Wily 1's third restart: its page (0: none) and floor row (mm6_wily10.c starts him there) */
} Route;
static Route k_route[NST] = {   /* (13 up, Endless Attack: end9_routes) */
    /* [MM7] Burst Man (Rockman 7 FC's burst): right, down the pipes, right under water into the crab's room (8, 5), up its shaft with
     * the water, right, up, right over the roof, down, right, up to the boss door. His restarts: scenes 8 and 14 of scenedata */
    [MM7 + 0] = {1, 31, 28, 5, {15, 29}, {6, 9, 13, 21, 28}, {8, 5, 9},
           {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {3, 1}, {3, 2}, {3, 3}, {4, 3}, {5, 3}, {5, 4}, {5, 5}, {6, 5}, {7, 5}, {8, 5}, {8, 4},
            {8, 3}, {9, 3}, {10, 3}, {10, 2}, {10, 1}, {11, 1}, {12, 1}, {12, 2}, {12, 3}, {13, 3}, {14, 3}, {15, 3}, {16, 3}, {16, 2}, {17, 2}, {18, 2}}, 1u << 12, .door_rowb = 8},
    /* [MM7] Spring Man (spring): right, down the tall room (4, 1)-(4, 3), right, down, right and up into the big room (11, 2)-(13, 5), three rooms wide and four high: he comes in at
     * (11, 4) and leaves by the ladder of (13, 2). (10, 2) at its side is part of its top row here. Restarts: scenes 6 and 10 */
    [MM7 + 1] = {1, 34, 31, 8, {16, 32}, {0}, {13, 8, 12},
           {{0, 0}, {0, 1}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {4, 2}, {4, 3}, {4, 4}, {5, 4}, {6, 4}, {6, 5}, {7, 5}, {8, 5},
            {9, 5}, {10, 5}, {10, 4}, {11, 4}, {12, 4}, {13, 4}, {11, 5}, {12, 5}, {13, 5}, {11, 3}, {12, 3}, {13, 3}, {10, 2}, {11, 2},
            {12, 2}, {13, 2}, {13, 1}, {14, 1}, {15, 1}, {16, 1}}, 1ull << 4 | 1ull << 14 | 1ull << 16, 10, {{17, 20}, {18, 21}, {19, 22}, {17, 23}, {18, 24}, {19, 25}, {23, 27}, {24, 28}, {25, 29}, {29, 30}}},
    /* [MM7] Freeze Man (freeze): right, up twice, right through the cave with a room over its end (10, 0), down three rooms, right, up into the open. Restarts: scenes 5 and 10 */
    [MM7 + 2] = {1, 29, 26, 7, {14, 27}, {0}, {13, 7, 11},
           {{0, 3}, {1, 3}, {2, 3}, {3, 3}, {3, 2}, {4, 2}, {5, 2}, {5, 1}, {6, 1}, {7, 1}, {8, 1}, {9, 1}, {10, 1}, {10, 0},
            {10, 2}, {10, 3}, {10, 4}, {11, 4}, {12, 4}, {13, 4}, {14, 4}, {15, 4}, {15, 3}, {16, 3}, {17, 3}, {18, 3}, {19, 3}, {20, 3},
            {21, 3}}, 1ull << 2 | 1ull << 20, 2, {{12, 13}, {12, 14}}},
    /* [MM7] Slash Man (slash): right, up twice, right over the spikes, up two ladders into (13, 3)-(14, 3), up to the T. rex's road (page 19 on), up, right through the trees with a
     * room over their end (20, 0), right. Restarts: scenes 4 and 8 */
    [MM7 + 3] = {1, 34, 31, 5, {19, 32}, {0}, {10, 12, 9},
           {{0, 6}, {1, 6}, {2, 6}, {3, 6}, {4, 6}, {5, 6}, {6, 6}, {6, 5}, {6, 4}, {7, 4}, {8, 4}, {9, 4}, {10, 4}, {11, 4},
            {12, 4}, {13, 4}, {14, 4}, {13, 3}, {14, 3}, {14, 2}, {15, 2}, {16, 2}, {17, 2}, {17, 1}, {18, 1}, {19, 1}, {20, 1}, {20, 0},
            {21, 0}, {21, 1}, {22, 1}, {23, 1}, {24, 1}, {25, 1}}, 1ull << 26, 4, {{15, 17}, {16, 18}, {26, 27}, {26, 29}}},
    /* [MM7] Cloud Man (cloud): right, up, right, up, right; from (15, 3) and (16, 3) up to the clouds over them (15, 2), from (17, 3) up the tower with a side room (18, 0), right and up,
     * right through the storm. The boss's room is cut to one screen: col7_of (mm6_stage7.h). Restarts: scenes 2 and 10 */
    [MM7 + 4] = {1, 34, 31, 9, {12, 32}, {0}, {10, 13, 13},
           {{0, 5}, {1, 5}, {2, 5}, {3, 5}, {4, 5}, {5, 5}, {6, 5}, {6, 4}, {7, 4}, {8, 4}, {9, 4}, {10, 4}, {10, 3}, {11, 3},
            {12, 3}, {13, 3}, {14, 3}, {15, 3}, {16, 3}, {17, 3}, {15, 2}, {16, 2}, {17, 2}, {17, 1}, {18, 1}, {18, 0}, {19, 1}, {19, 0},
            {20, 0}, {21, 0}, {22, 0}, {23, 0}, {24, 0}, {25, 0}}, 1ull << 15 | 1ull << 24, 5, {{17, 20}, {18, 21}, {19, 22}, {24, 25}, {24, 26}}, .cpx = {4, 0}},
    /* [MM7] Junk Man (junk): right, down, right (the lift, (4, 7)), and from (7, 7) two ways: down and along the bottom (pages 9-16), up at (12, 6) into (12, 1) (Rockman 7 FC has
     * the same rooms once more in between), or right and up the tall shaft (17-26); they meet at (12, 1). Down at x 15, right. Restarts: scenes 4 and 17 */
    [MM7 + 5] = {1, 35, 32, 6, {6, 33}, {0}, {14, 11, 10},
           {{0, 6}, {1, 6}, {2, 6}, {3, 6}, {3, 7}, {4, 7}, {5, 7}, {6, 7}, {7, 7}, {7, 8}, {8, 8}, {9, 8}, {10, 8}, {10, 7},
            {11, 7}, {12, 7}, {12, 6}, {8, 7}, {8, 6}, {8, 5}, {8, 4}, {8, 3}, {8, 2}, {8, 1}, {9, 1}, {10, 1}, {11, 1}, {12, 1},
            {13, 1}, {14, 1}, {15, 1}, {15, 2}, {16, 2}, {17, 2}, {18, 2}}, 1ull << 4 | 1ull << 5 | 1ull << 8 | 1ull << 13 | 1ull << 14 | 1ull << 26, 4, {{8, 9}, {8, 17}, {16, 27}, {26, 27}}},
    /* [MM7] Turbo Man (turbo): right, up twice, right; at (6, 4) a hole into the side rooms (6, 5)-(5, 6), which come back to (4, 6) through its right edge; up at x 8 with (9, 2) at its side (there and back), right, the long fall
     * (11, 0)-(11, 5) onto the lorry, right. Restarts: scenes 10 and 17 */
    [MM7 + 6] = {1, 36, 33, 7, {18, 34}, {0}, {13, 11, 11},
           {{0, 6}, {1, 6}, {2, 6}, {3, 6}, {4, 6}, {5, 6}, {6, 6}, {4, 5}, {4, 4}, {5, 4}, {6, 4}, {7, 4}, {8, 4}, {6, 5},
            {8, 3}, {8, 2}, {9, 2}, {8, 1}, {8, 0}, {9, 0}, {10, 0}, {11, 0}, {11, 1}, {11, 2}, {11, 3}, {11, 4}, {11, 5}, {11, 6},
            {12, 6}, {13, 6}, {14, 6}, {15, 6}, {16, 6}, {17, 6}, {18, 6}, {19, 6}}, 1ull << 3 | 1ull << 4 | 1ull << 15 | 1ull << 20 | 1ull << 29 | 1ull << 31, 11,
           {{3, 4}, {4, 7}, {5, 4}, {7, 8}, {10, 13}, {13, 6}, {12, 14}, {14, 15}, {15, 16}, {15, 17}, {16, 15}}},
    /* [MM7] Shade Man (shade): right, down twice, right, up twice, right to the hall (11, 3): from there right (pages 28 up) or down (15-27: the cellar, and up its lift (15, 7)-(15, 4));
     * they meet in (16, 4). Restarts: scenes 6 and 22 */
    [MM7 + 7] = {1, 46, 43, 7, {14, 44}, {0}, {11, 13, 11},
           {{2, 4}, {3, 4}, {4, 4}, {5, 4}, {5, 5}, {5, 6}, {6, 6}, {7, 6}, {7, 5}, {7, 4}, {7, 3}, {8, 3}, {9, 3}, {10, 3},
            {11, 3}, {11, 4}, {12, 4}, {13, 4}, {11, 5}, {12, 5}, {12, 6}, {12, 7}, {13, 7}, {14, 7}, {15, 7}, {15, 6}, {15, 5}, {15, 4},
            {12, 3}, {13, 3}, {13, 2}, {14, 2}, {13, 1}, {14, 1}, {13, 0}, {14, 0}, {15, 0}, {15, 1}, {15, 2}, {16, 2}, {16, 3}, {16, 4},
            {17, 4}, {18, 4}, {19, 4}, {20, 4}}, 1ull << 0 | 1ull << 13 | 1ull << 14 | 1ull << 23 | 1ull << 27 | 1ull << 42, 8, {{14, 15}, {14, 28}, {15, 18}, {27, 41}, {30, 32}, {31, 33}, {32, 34}, {40, 41}}, .cpx = {1, 0}},
    /* [MM7] Wily's castle, Wily 1 (wily1): right, up and right over the roof, down twice, right, up three rooms, right into Bass's room (22: a shutter on each side of it), right to
     * the boss door. Restarts: scene 5 [Continue] and the corridor */
    [MM7 + 8] = {1, 28, 25, 6, {21, 26}, {0}, {10, 13, 10},
           {{0, 2}, {1, 2}, {2, 2}, {3, 2}, {4, 2}, {5, 2}, {6, 2}, {7, 2}, {8, 2}, {8, 1}, {9, 1}, {10, 1}, {11, 1}, {11, 2},
            {11, 3}, {12, 3}, {13, 3}, {14, 3}, {15, 3}, {15, 2}, {15, 1}, {15, 0}, {16, 0}, {17, 0}, {18, 0}, {19, 0}, {20, 0}, {21, 0}}, 1ull << 21 | 1ull << 22, .col = 7, .cpx = {7, 0}},
    /* [MM7] Wily 2 (wily2): all the way up, a few screens to the right each time; (5, 7) is where Bass waits with Treble: one screen until he
     * is gone, as there (4B5665, 4B6D86), and a room of its own here. (1, 11), solid rock, is left out */
    [MM7 + 9] = {1, 24, 21, 9, {9, 22}, {0}, {12, 8, 13},
           {{0, 12}, {1, 12}, {2, 12}, {2, 11}, {3, 11}, {3, 10}, {3, 9}, {4, 9}, {4, 8}, {4, 7}, {5, 7}, {6, 7}, {7, 7}, {7, 6},
            {7, 5}, {8, 5}, {8, 4}, {8, 3}, {8, 2}, {9, 2}, {9, 1}, {9, 0}, {10, 0}, {11, 0}}, 1ull << 9 | 1ull << 10 | 1ull << 11 | 1ull << 14, .col = 7, .cpx = {7, 0}},
    /* [MM7] Wily 3 (wily3): up, right, up, right, up, right to (8, 2), which has two ways: up and right to the disc's room (21-22) and down to the door hall (35), or down the flooded
     * shaft, right into the crab's room (29) and up again; they meet at (11, 2) */
    [MM7 + 10] = {1, 38, 35, 9, {17, 36}, {0}, {12, 9, 13},
           {{0, 10}, {0, 9}, {0, 8}, {0, 7}, {1, 7}, {2, 7}, {3, 7}, {3, 6}, {3, 5}, {3, 4}, {4, 4}, {5, 4}, {5, 3}, {5, 2},
            {6, 2}, {7, 2}, {8, 2}, {8, 1}, {8, 0}, {9, 0}, {10, 0}, {10, 1}, {11, 1}, {8, 3}, {8, 4}, {8, 5}, {8, 6}, {8, 7},
            {9, 7}, {10, 7}, {10, 6}, {10, 5}, {10, 4}, {10, 3}, {10, 2}, {11, 2}, {12, 2}, {13, 2}}, 1ull << 3 | 1ull << 28 | 1ull << 34, 4, {{16, 17}, {16, 23}, {22, 35}, {34, 35}}, .col = 7, .cpx = {11, 0}},
    /* [MM7] Wily 4 (wily4): down to the first capsule; the hall of the eight capsules (3), a room for each boss (4-11: Freeze, Slash, Junk, Cloud, Turbo, Spring, Shade, Burst); down to
     * Wily's machine and capsule (15; the empty screen over it is left out). No doors: mm6_wily7h.c sends him through the capsules */
    [MM7 + 11] = {1, 16, -1, 0, {3, 12}, {0}, {7, 10, 5},
           {{0, 0}, {0, 1}, {0, 2}, {0, 4}, {1, 4}, {2, 4}, {1, 5}, {2, 5}, {0, 6}, {1, 6}, {1, 7}, {2, 7}, {4, 0}, {4, 1},
            {4, 2}, {4, 4}}, 0, 3, {{12, 13}, {13, 14}, {14, 15}}, .loose = 3, .col = 7, .cpx = {7, 7}},
    /* Magma Man */
    [0] = {0xed402ea7u, 23, 20, 5, {11, 21}, {9, 16}, {10, 14, 9},
           {{1, 4}, {2, 4}, {3, 4}, {4, 4}, {4, 3}, {4, 2}, {5, 2}, {6, 2}, {7, 2}, {7, 3}, {7, 4}, {8, 4}, {9, 4},
            {10, 4}, {11, 4}, {12, 4}, {12, 3}, {13, 3}, {14, 3}, {15, 3}, {16, 3}, {17, 3}, {18, 3}}, 1u << 10 | 1u << 14},
    /* Hornet Man */
    [1] = {0xbf73ccb6u, 23, 20, 7, {11, 21}, {11}, {13, 11, 11},
           {{2, 3}, {3, 3}, {4, 3}, {4, 2}, {4, 1}, {5, 1}, {6, 1}, {6, 2}, {6, 3}, {6, 4}, {6, 5}, {6, 6}, {7, 6},
            {8, 6}, {9, 6}, {10, 6}, {10, 7}, {10, 8}, {11, 8}, {12, 8}, {13, 8}, {14, 8}, {15, 8}}, 1u << 5 | 1u << 11},
    /* Galaxy Man */
    [2] = {0xafe55496u, 28, 25, 5, {14, 26}, {12, 19}, {14, 13, 9},
           {{2, 7}, {3, 7}, {4, 7}, {5, 7}, {6, 7}, {6, 6}, {6, 5}, {7, 5}, {8, 5}, {9, 5}, {10, 5}, {11, 5},
            {11, 6}, {11, 7}, {12, 7}, {13, 7}, {14, 7}, {14, 6}, {14, 5}, {14, 4}, {15, 4}, {15, 3}, {15, 2},
            {16, 2}, {17, 2}, {18, 2}, {19, 2}, {20, 2}}, 1u << 15},
    /* Tornado Man */
    [3] = {0x710da3abu, 28, 25, 6, {13, 26}, {12, 16, 21}, {12, 12, 10},
           {{2, 5}, {2, 4}, {2, 3}, {2, 2}, {3, 2}, {4, 2}, {5, 2}, {6, 2}, {7, 2}, {8, 2}, {9, 2}, {9, 3}, {9, 4},
            {10, 4}, {11, 4}, {11, 3}, {11, 2}, {12, 2}, {13, 2}, {14, 2}, {15, 2}, {15, 3}, {16, 3}, {17, 3},
            {18, 3}, {19, 3}, {20, 3}, {21, 3}}, 1u << 12 | 1u << 13},
    /* Jewel Man */
    [4] = {0x968c5abdu, 24, 21, 7, {12, 22}, {14}, {6, 14, 11},
           {{1, 2}, {1, 3}, {2, 3}, {3, 3}, {4, 3}, {5, 3}, {5, 4}, {5, 5}, {6, 5}, {7, 5}, {8, 5}, {9, 5}, {10, 5},
            {10, 6}, {10, 7}, {11, 7}, {12, 7}, {13, 7}, {13, 8}, {13, 9}, {14, 9}, {15, 9}, {16, 9}, {17, 9}}, 1u << 7 | 1u << 10 | 1u << 11},
    /* Splash Woman */
    [5] = {0x15ac4d4bu, 27, 24, 9, {13, 25}, {15}, {10, 11, 13},
           {{2, 2}, {3, 2}, {3, 3}, {4, 3}, {4, 4}, {4, 5}, {5, 5}, {5, 6}, {5, 7}, {5, 8}, {5, 9}, {6, 9}, {7, 9},
            {8, 9}, {8, 8}, {8, 7}, {8, 6}, {9, 6}, {10, 6}, {10, 5}, {10, 4}, {10, 3}, {10, 2}, {11, 2}, {11, 3},
            {12, 3}, {13, 3}}, 1u << 12 | 1u << 16},
    /* Plug Man */
    [6] = {0x78e6eaa5u, 25, 22, 8, {10, 23}, {10, 20}, {13, 10, 12},
           {{2, 3}, {3, 3}, {4, 3}, {5, 3}, {5, 2}, {5, 1}, {6, 1}, {7, 1}, {8, 1}, {9, 1}, {9, 2}, {9, 3}, {10, 3},
            {11, 3}, {12, 3}, {13, 3}, {14, 3}, {15, 3}, {16, 3}, {17, 3}, {17, 2}, {17, 1}, {18, 1}, {19, 1},
            {20, 1}}},
    /* Concrete Man (the gates before the elephants' three rooms and behind the last: issue 96): spawns (640, 1072), (2944, 848), (4736, 624); boss doors x 4600 and 4856 */
    [7] = {0xba01bc7cu, 24, 21, 8, {12, 22}, {13}, {12, 12, 12},
           {{2, 4}, {3, 4}, {4, 4}, {5, 4}, {6, 4}, {7, 4}, {7, 3}, {7, 2}, {8, 2}, {9, 2}, {10, 2}, {11, 2}, {11, 3}, {11, 4},
            {12, 4}, {13, 4}, {13, 3}, {13, 2}, {14, 2}, {15, 2}, {16, 2}, {17, 2}, {18, 2}, {19, 2}}, 1u << 7 | 1u << 8 | 1u << 9 | 1u << 10},
    /* Wily 1: right and up; (8, 9) is the dragon's room, (12, 1) the boss's */
    [8] = {0xe972bbe2u, 24, 21, 6, {12, 22}, {9, 17}, {12, 14, 10},
           {{2, 14}, {3, 14}, {4, 14}, {5, 14}, {6, 14}, {6, 13}, {6, 12}, {7, 12}, {8, 12}, {8, 11}, {8, 10}, {8, 9}, {9, 9}, {10, 9},
            {10, 8}, {10, 7}, {10, 6}, {10, 5}, {10, 4}, {10, 3}, {10, 2}, {10, 1}, {11, 1}, {12, 1}}, 1u << 11},
    /* Wily 2: from (10, 5) up into (10, 4) and left, up the shaft, and left again to the boss, who goes on from room to room there. No MM6 doors */
    [9] = {0x7589c658u, 29, -1, -1, {10, 26}, {5, 11, 18}, {13, 11, 12},
           {{1, 8}, {1, 7}, {1, 6}, {2, 6}, {3, 6}, {3, 5}, {3, 4}, {4, 4}, {5, 4}, {5, 5}, {5, 6}, {5, 7}, {6, 7}, {7, 7},
            {7, 6}, {8, 6}, {9, 6}, {10, 6}, {10, 5}, {9, 4}, {10, 4}, {9, 3},
            {3, 2}, {4, 2}, {5, 2}, {6, 2}, {7, 2}, {8, 2}, {9, 2}}, 1u << 2 | 1u << 6 | 1u << 7 | 1u << 14, 3, {{18, 20}, {19, 21}, {21, 28}}},
    /* Wily 3: the two shafts he floats up in are (5, 3)-(5, 6) and (10, 2)-(10, 5); down to the boss through doors in the floor */
    [10] = {0x79418b02u, 29, -1, -1, {14, 26}, {12, 19}, {13, 13, 12},
           {{2, 6}, {3, 6}, {4, 6}, {5, 6}, {5, 5}, {5, 4}, {5, 3}, {5, 2}, {6, 2}, {7, 2}, {7, 3}, {7, 4}, {7, 5}, {8, 5}, {9, 5},
            {10, 5}, {10, 4}, {10, 3}, {10, 2}, {10, 1}, {11, 1}, {12, 1}, {13, 1}, {14, 1}, {15, 1}, {16, 1}, {16, 2}, {16, 3}, {16, 4}}, 1u << 2 | 1u << 14},
    /* Wily 4: down to the teleporters (page 9); 10-17 the eight rooms of the rematches, 18 the last fights' */
    [11] = {0x1084e947u, 19, -1, -1, {9, -1}, {6}, {6, 13, 13},
           {{1, 1}, {1, 2}, {1, 3}, {1, 4}, {1, 5}, {2, 5}, {2, 6}, {2, 7}, {2, 8}, {2, 9},
            {4, 1}, {6, 1}, {4, 3}, {6, 3}, {4, 6}, {6, 5}, {4, 9}, {6, 7}, {7, 10}}, 0, 0, {{0}}, 10},
    /* The special stage (one spawn, no restarts): pages 12 the flower's room, 14 the stone head's, 16 the elephant's, 18 the dragon's; from (15, 4) up into
     * (15, 3) and left to (11, 3), up to the boss doors */
    [12] = {0x7579f73au, 29, 26, 8, {-1, -1}, {8, 13, 18}, {11},
           {{2, 7}, {3, 7}, {4, 7}, {5, 7}, {6, 7}, {7, 7}, {8, 7}, {9, 7}, {9, 6}, {9, 5}, {10, 5}, {11, 5}, {11, 6}, {11, 7},
            {12, 7}, {13, 7}, {13, 6}, {14, 6}, {14, 5}, {15, 5}, {15, 4}, {11, 3}, {12, 3}, {13, 3}, {14, 3}, {15, 3},
            {11, 2}, {12, 2}, {13, 2}}, 1u << 13 | 1u << 14 | 1u << 16 | 1u << 18, 2, {{20, 25}, {21, 26}}},
    /* [MM10] Blade Man (st01): right from (2, 4), up the shaft (6, 3)-(6, 2), right through the fort's room (10, 2: GATE_L_BOSS in,
     * GATE_L out), down at x 11 to (11, 5) and right to the boss doors (GATE_L_BOSS x 4856, 5112). Spawns (DOL $802F2B14): (640, 1088),
     * (2944, 640), (4992, 1312) */
    [MM10 + 0] = {0x3a2a3bcau, 24, 21, 9, {11, 22}, {6, 14}, {13, 13, 13},
           {{2, 4}, {3, 4}, {4, 4}, {5, 4}, {6, 4}, {6, 3}, {6, 2}, {7, 2}, {8, 2}, {9, 2}, {10, 2}, {11, 2}, {11, 3}, {11, 4},
            {11, 5}, {12, 5}, {13, 5}, {14, 5}, {15, 5}, {16, 5}, {17, 5}, {18, 5}, {19, 5}, {20, 5}}, 1u << 9 | 1u << 10},
    /* Pump Man (st02): down to (1, 5) and right to (7, 5), where the way forks: right over the falls (pages 21-31: (8, 5)-(11, 5), up, right,
     * down) or down through the water (10-20: (7, 6)-(9, 9), (9, 8)-(12, 8), up); both come to (13, 7). Spawns (DOL $802F0DD8) (384, 592),
     * (1920, 1280), (3712, 1728) */
    [MM10 + 1] = {0x3c0741deu, 35, 32, 7, {9, 33}, {5, 11, 19, 25}, {10, 11, 11},
           {{1, 2}, {1, 3}, {1, 4}, {1, 5}, {2, 5}, {3, 5}, {4, 5}, {5, 5}, {6, 5}, {7, 5}, {7, 6}, {7, 7}, {7, 8}, {7, 9},
            {8, 9}, {9, 9}, {9, 8}, {10, 8}, {11, 8}, {12, 8}, {12, 7}, {8, 5}, {9, 5}, {10, 5}, {11, 5}, {11, 4}, {11, 3}, {12, 3},
            {13, 3}, {13, 4}, {13, 5}, {13, 6}, {13, 7}, {14, 7}, {15, 7}}, 1ull << 8 | 1ull << 9 | 1ull << 16 | 1ull << 20, 4, {{9, 10}, {9, 21}, {20, 32}, {31, 32}}},
    /* Chill Man (st03): right, down at x 6, right under the ice, up at x 10, right. Spawns ($802F1FC8) (640, 624), (2688, 1536), (4224, 624) */
    [MM10 + 2] = {0x8dd8dab6u, 24, 21, 8, {12, 22}, {6, 8, 13, 15}, {12, 13, 12},
           {{2, 2}, {3, 2}, {4, 2}, {5, 2}, {6, 2}, {6, 3}, {6, 4}, {6, 5}, {6, 6}, {7, 6}, {8, 6}, {9, 6}, {10, 6}, {10, 5},
            {10, 4}, {10, 3}, {10, 2}, {11, 2}, {12, 2}, {13, 2}, {14, 2}, {15, 2}, {16, 2}, {17, 2}}, 1ull << 11},
    /* Commando Man (st04): right to (7, 2), where the way forks: down and along the bottom (pages 6-12) or right along the top and down (13-19);
     * both come to (12, 5). Spawns ($802F1750) (640, 592), (3200, 1312), (7040, 1296) */
    [MM10 + 3] = {0xe23fa97bu, 37, 34, 8, {20, 35}, {6, 17, 26}, {10, 13, 12},
           {{2, 2}, {3, 2}, {4, 2}, {5, 2}, {6, 2}, {7, 2}, {7, 3}, {7, 4}, {7, 5}, {8, 5}, {9, 5}, {10, 5}, {11, 5}, {8, 2},
            {9, 2}, {10, 2}, {11, 2}, {12, 2}, {12, 3}, {12, 4}, {12, 5}, {13, 5}, {14, 5}, {15, 5}, {16, 5}, {17, 5}, {18, 5}, {19, 5},
            {20, 5}, {21, 5}, {22, 5}, {23, 5}, {24, 5}, {25, 5}, {26, 5}, {27, 5}, {28, 5}}, 1ull << 5 | 1ull << 8 | 1ull << 12 | 1ull << 16 | 1ull << 24 | 1ull << 28 | 1ull << 29 | 1ull << 33, 4, {{5, 6}, {5, 13}, {12, 20}, {19, 20}}},
    /* Sheep Man (st05): right, down at x 4, right, down at x 8 (the mini-boss is in (8, 6)), right, up by way of (10, 6), right, down at x 14.
     * Spawns ($802F8508) (384, 384), (2432, 1760), (3968, 1760) */
    [MM10 + 4] = {0xc72a6dddu, 29, 26, 9, {14, 27}, {6, 10, 15, 21}, {11, 13, 13},
           {{1, 1}, {2, 1}, {3, 1}, {4, 1}, {4, 2}, {4, 3}, {4, 4}, {5, 4}, {6, 4}, {7, 4}, {8, 4}, {8, 5}, {8, 6}, {8, 7},
            {9, 7}, {10, 7}, {11, 7}, {10, 6}, {11, 6}, {11, 5}, {11, 4}, {12, 4}, {13, 4}, {14, 4}, {14, 5}, {14, 6}, {14, 7}, {15, 7},
            {16, 7}}, 1ull << 9, 1, {{16, 18}}},
    /* Strike Man (st06): right, down at x 5 (the goal: (5, 4)), right, up at x 8, right, down at x 10 (the second goal), right, up at x 12, right.
     * Spawns ($802F4158) (640, 624), (2176, 864), (4224, 544) */
    [MM10 + 5] = {0x881540a4u, 26, 23, 3, {11, 24}, {6, 11, 19}, {12, 13, 7},
           {{2, 2}, {3, 2}, {4, 2}, {5, 2}, {5, 3}, {5, 4}, {5, 5}, {6, 5}, {7, 5}, {8, 5}, {8, 4}, {8, 3}, {8, 2}, {9, 2},
            {10, 2}, {10, 3}, {10, 4}, {11, 4}, {12, 4}, {12, 3}, {12, 2}, {13, 2}, {14, 2}, {15, 2}, {16, 2}, {17, 2}}, 1ull << 16},
    /* Nitro Man (st07): three roads, each with a way up at its end, a fourth down, the shaft at x 17 and right. All 32 pages of a map bank.
     * Spawns ($802F6568) (640, 1968), (2688, 848), (5248, 1968) */
    [MM10 + 6] = {0x15032195u, 32, 29, 8, {13, 30}, {8, 18}, {12, 12, 12},
           {{2, 8}, {3, 8}, {4, 8}, {4, 7}, {4, 6}, {5, 6}, {6, 6}, {7, 6}, {7, 5}, {7, 4}, {8, 4}, {9, 4}, {10, 4}, {10, 3},
            {10, 2}, {11, 2}, {12, 2}, {13, 2}, {13, 3}, {14, 3}, {15, 3}, {16, 3}, {17, 3}, {17, 4}, {17, 5}, {17, 6}, {17, 7}, {17, 8},
            {18, 8}, {19, 8}, {20, 8}, {21, 8}}},
    /* Solar Man (st08): up at x 1, right through the mini-boss's room (6, 10), up at x 7, right, up at x 11, right.
     * Spawns ($802E9978) (384, 3328), (1920, 2432), (3456, 592) */
    [MM10 + 7] = {0x95e92a04u, 26, 23, 6, {10, 24}, {4, 12, 18, 21}, {13, 13, 10},
           {{1, 14}, {1, 13}, {1, 12}, {1, 11}, {1, 10}, {2, 10}, {3, 10}, {4, 10}, {5, 10}, {6, 10}, {7, 10}, {7, 9}, {7, 8}, {7, 7},
            {8, 7}, {9, 7}, {10, 7}, {11, 7}, {11, 6}, {11, 5}, {11, 4}, {11, 3}, {11, 2}, {12, 2}, {13, 2}, {14, 2}}, 1ull << 8 | 1ull << 9},
    /* Wily 1 (st09): right through the first archive (6, 2), down to (7, 5), where the way forks: left (pages 8-18) or right (19-25), each with a fork of
     * its own ((5, 6) right or down over the spikes, (9, 6) down or right); all come to (8, 8), page 26, down through the second archive (30), down at x 11,
     * right and up to the third (45). MM10's gates to the left are open rows here (pages 8-10, 26-29). Spawns (DOL $80304C10): (640, 624), (1920, 624),
     * (2176, 2432), (3968, 2880) */
    [MM10 + 8] = {0x6539218fu, 46, 43, 9, {5, 31}, {11, 19, 26, 35}, {12, 12, 13},
           {{2, 2}, {3, 2}, {4, 2}, {5, 2}, {6, 2}, {7, 2}, {7, 3}, {7, 4}, {5, 5}, {6, 5}, {7, 5}, {5, 6}, {6, 6}, {7, 6}, {7, 7}, {5, 7},
            {5, 8}, {6, 8}, {7, 8}, {8, 5}, {9, 5}, {9, 6}, {9, 7}, {10, 6}, {11, 6}, {11, 7}, {8, 8}, {9, 8}, {10, 8}, {11, 8}, {8, 9},
            {8, 10}, {9, 10}, {10, 10}, {11, 10}, {11, 11}, {11, 12}, {11, 13}, {11, 14}, {12, 14}, {13, 14}, {14, 14}, {14, 13}, {14, 12}, {15, 12}, {16, 12}},
           1ull << 3 | 1ull << 4 | 1ull << 10 | 1ull << 11 | 1ull << 17 | 1ull << 18 | 1ull << 19 | 1ull << 21, 18,
           {{7, 10}, {10, 19}, {8, 11}, {11, 12}, {11, 15}, {13, 14}, {14, 18}, {15, 16}, {17, 18}, {18, 26}, {19, 20}, {20, 21}, {21, 22}, {21, 23}, {22, 27},
            {24, 25}, {25, 29}, {26, 30}}, .cp3 = 44, .row3 = 13},
    /* Wily 2 (st0a): right under the ice, up at x 6, right through (7, 2), down at x 10, right, up at x 15, right, down to the crab (32).
     * Spawns ($8030591C): (384, 944), (2688, 832), (5312, 1536) */
    [MM10 + 9] = {0x668addbau, 33, -1, -1, {12, 29}, {6, 12, 22}, {4, 11, 13},
           {{1, 4}, {2, 4}, {3, 4}, {4, 4}, {5, 4}, {6, 4}, {6, 3}, {6, 2}, {7, 2}, {8, 2}, {9, 2}, {10, 2}, {10, 3}, {10, 4}, {10, 5}, {10, 6}, {10, 7},
            {10, 8}, {11, 8}, {12, 8}, {13, 8}, {14, 8}, {15, 8}, {15, 7}, {15, 6}, {16, 6}, {17, 6}, {18, 6}, {19, 6}, {20, 6}, {20, 7}, {20, 8}, {20, 9}},
           1ull << 7 | 1ull << 8 | 1ull << 17 | 1ull << 21 | 1ull << 27 | 1ull << 28, .cpx = {0, 12}},
    /* Wily 3 (st0b): right to the first lift (pages 3-9, up), right, down through the water, right, up to the second (22-29), right, down to the Block
     * Devil (35). Spawns ($8030694C): (384, 3328), (1728, 1936), (4304, 864) */
    [MM10 + 10] = {0x9b5118dfu, 36, -1, -1, {11, 34}, {4, 12, 21, 30}, {13, 10, 13},
           {{1, 14}, {2, 14}, {3, 14}, {4, 14}, {4, 13}, {4, 12}, {4, 11}, {4, 10}, {4, 9}, {4, 8}, {5, 8}, {6, 8}, {6, 9}, {6, 10}, {7, 10}, {8, 10},
            {9, 10}, {10, 10}, {11, 10}, {12, 10}, {12, 9}, {12, 8}, {13, 8}, {13, 7}, {13, 6}, {13, 5}, {13, 4}, {13, 3}, {13, 2}, {13, 1}, {14, 1}, {15, 1},
            {15, 2}, {15, 3}, {16, 3}, {16, 4}},
           1ull << 2 | 1ull << 9 | 1ull << 10 | 1ull << 21 | 1ull << 29 | 1ull << 33, .cpx = {12, 13}},
    /* Wily 4 (st0c): up at x 1; by teleporter: 6 the eight lights, 7 the room after them, 8-15 the rematches, 16 the Wily Machine.
     * Spawns ($8030BC04): (384, 3776), (384, 2160), (336, 1760) */
    [MM10 + 11] = {0x4bda37aau, 17, -1, -1, {6, 7}, {6}, {13, 10, 13},
           {{1, 16}, {1, 15}, {1, 14}, {1, 13}, {1, 12}, {1, 11}, {1, 9}, {1, 7}, {3, 4}, {3, 6}, {3, 8}, {3, 10}, {3, 12}, {3, 14}, {3, 16}, {1, 5}, {2, 2}},
           .loose = 6, .cpx = {8, 5}},
    /* Wily 5 (st0d), the space station: right, down at x 7, right, down at x 11 to the capsule (18). Spawns ($8030BE68): (640, 416), (2880, 1488) */
    [MM10 + 12] = {0xa5826021u, 19, -1, -1, {14, -1}, {7, 13}, {13, 10},
           {{2, 1}, {3, 1}, {4, 1}, {5, 1}, {6, 1}, {7, 1}, {7, 2}, {7, 3}, {8, 3}, {9, 3}, {10, 3}, {11, 3}, {11, 4}, {11, 5}, {11, 6}, {11, 7}, {11, 8},
            {11, 9}, {11, 10}}, .cpx = {4, 0}},
    /* The DLC's special stages. 1 (st0e): down all the way, by way of the rows 6, 14, 16, 19 and 21, through two shutters in the floor (pages 28, 29) into the
     * boss's room. Spawns (DOL $80307C74): (384, 608) twice, (2688, 5072) */
    [MM10 + 13] = {0xa4bd4e1fu, 31, -1, -1, {29, -1}, {7, 14, 22}, {11, 10},
           {{1, 2}, {1, 3}, {1, 4}, {1, 5}, {1, 6}, {2, 6}, {3, 6}, {3, 7}, {3, 8}, {3, 9}, {3, 10}, {3, 11}, {3, 12}, {3, 13}, {3, 14}, {4, 14}, {5, 14},
            {5, 15}, {5, 16}, {6, 16}, {6, 17}, {6, 18}, {6, 19}, {7, 19}, {7, 20}, {7, 21}, {8, 21}, {9, 21}, {10, 21}, {10, 22}, {10, 23}}},
    /* 2 (st0f): right, down at x 3, right, up at x 8, right, up at x 11, right, down at x 15 and right to the boss doors.
     * Spawns ($80309ADC): (304, 848), (2176, 1504), (4224, 1088) */
    [MM10 + 14] = {0xd6cef8ffu, 28, 25, 9, {12, 26}, {6, 12, 18}, {12, 11, 13},
           {{1, 3}, {2, 3}, {3, 3}, {3, 4}, {3, 5}, {3, 6}, {3, 7}, {4, 7}, {5, 7}, {6, 7}, {7, 7}, {8, 7}, {8, 6}, {8, 5}, {8, 4}, {9, 4}, {10, 4}, {11, 4},
            {11, 3}, {11, 2}, {12, 2}, {13, 2}, {14, 2}, {15, 2}, {15, 3}, {15, 4}, {16, 4}, {17, 4}}, .col = 3},
    /* 3 (st10): right, up at x 4, right, down at x 11 (page 14, (10, 3), is a side room with an E tank), right to the boss doors.
     * Spawns ($80308AEC): (352, 832), (2944, 1056), (4480, 1296) */
    [MM10 + 15] = {0x875bf640u, 25, 22, 9, {16, 23}, {5, 12, 17}, {12, 11, 12},
           {{1, 3}, {2, 3}, {3, 3}, {4, 3}, {4, 2}, {4, 1}, {5, 1}, {6, 1}, {7, 1}, {8, 1}, {9, 1}, {10, 1}, {11, 1}, {11, 2}, {10, 3}, {11, 3},
            {11, 4}, {11, 5}, {12, 5}, {13, 5}, {14, 5}, {15, 5}, {16, 5}, {17, 5}, {18, 5}}, .nlink = 1, .link = {{13, 15}}, .col = 6},
};

/* [E9] Endless Attack (st0d, MM9 stages 13-54 = crossover 89-130): MM9's segments (DOL $80268C20, 34) and boss arenas ($80268BC0, 8),
 * each a stage of its own: its first room, the way through its rooms (to the room of its teleporter, TRANSFER_AUTO 01051300), and MM9's
 * start: the player's place in the stage (px) and facing (1 right). An arena is a corridor, the boss's room and the teleporter's room. */
#define END9 13
static const Mm9End k_end9[MM6X_END9_STAGES] = {
    { 1,  6, "UUUUR",  304, 1552, 1},
    { 1,  8, "RRRRD",  304, 1904, 1},
    { 1, 10, "DRRRR",  304, 2320, 1},
    { 1, 17, "UUUUR",  304, 4016, 1},
    { 3,  6, "RUUUU",  816, 1408, 1},
    { 3, 17, "RUUUU",  816, 3872, 1},
    { 6, 17, "UURRR", 1568, 4000, 1},
    { 6, 13, "RRRRR", 1584, 3120, 1},
    { 6,  6, "RRRRR", 1600, 1504, 1},
    { 6,  2, "DDRRR", 1680,  512, 0},
    { 7,  8, "RRRRD", 1824, 2000, 1},
    { 7, 10, "DRRRR", 1840, 2320, 1},
    { 8,  2, "RRRDD", 2112,  512, 1},
    { 8, 17, "RRRUU", 2176, 3920, 1},
    {13,  2, "DDRRR", 3376,  512, 1},
    {13, 17, "UURRR", 3392, 3984, 1},
    {13, 13, "RRRRR", 3456, 3088, 1},
    {15,  2, "RRRDD", 3888,  592, 1},
    {15, 17, "RRRUU", 3888, 3872, 1},
    {17, 11, "URRRD", 4496, 2576, 0},
    {20, 13, "RRRRR", 5168, 3088, 1},
    {20, 17, "UURRR", 5312, 3888, 1},
    {20,  2, "DDRRR", 5328,  512, 0},
    {22,  2, "RRR",   5648,  576, 1},
    {22, 17, "RRRUU", 5680, 3936, 1},
    {26, 11, "UUUUU", 6688, 2656, 1},
    {27,  2, "DDRRR", 6960,  544, 1},
    {27, 13, "RRRRR", 6960, 3040, 1},
    {27, 17, "UURRR", 7040, 4016, 1},
    {28, 11, "UUUUU", 7264, 2624, 1},
    {29, 17, "RRRUU", 7456, 4016, 1},
    {29,  2, "RRRDD", 7488,  512, 1},
    {30,  6, "DDDDD", 7712, 1456, 1},
    {32,  6, "DDDDD", 8224, 1456, 1},
    {13, 10, "RR",    3360, 2448, 1},
    {22, 10, "RR",    5664, 2416, 1},
    {22,  6, "RR",    5680, 1408, 1},
    {22,  8, "RR",    5664, 1968, 1},
    {17,  6, "RR",    4384, 1552, 1},
    {13,  6, "RR",    3360, 1536, 1},
    {17,  8, "RR",    4384, 2000, 1},
    {13,  8, "RR",    3392, 1936, 1},
};
const Mm9End *mm6x9_end(int e) { return e >= 0 && e < MM6X_END9_STAGES ? &k_end9[e] : NULL; }
static void end_routes(int first, const Mm9End *table, uint32_t fnv)   /* MM9's, [E10] MM10's: 42 each */
{
    for (int e = 0; e < MM6X_END9_STAGES; ++e) {
        Route *r = &k_route[first + e];
        const Mm9End *d = &table[e];
        memset(r, 0, sizeof *r);
        r->fnv = fnv; r->door_page = r->door_row = -1; r->cp[0] = r->cp[1] = -1;
        int x = d->x, y = d->y;
        r->at[0].x = (uint8_t)x; r->at[0].y = (uint8_t)y; r->pages = 1;
        for (const char *m = d->way; *m && r->pages < M4_MAX_PAGES; ++m) {
            x += *m == 'R' ? 1 : *m == 'L' ? -1 : 0; y += *m == 'D' ? 1 : *m == 'U' ? -1 : 0;
            r->at[r->pages].x = (uint8_t)x; r->at[r->pages++].y = (uint8_t)y;
        }
        r->spawn_row[0] = r->spawn_row[1] = r->spawn_row[2] = d->py % (ROOM_ROWS * 16) / 16 + 1;
        r->col = (uint8_t)(d->px % 256 / 16);
        if (e >= MM6X_END9_SEGS) r->gates = 3;           /* an arena: the Robot Master's room (MM9's GATE_L_BOSS shutters) is one of its own */
    }
}

/* [E10] MM10's Endless Attack (st11): likewise its segments (DOL $802E9368) and boss arenas ($802E9308), teleporters TRANS_AUTO 01051800 */
#define END10 (MM10 + SPEC10 + 3)
#define IS_END10(s) ((s) >= END10 && (s) < END10 + MM6X_END10_STAGES)
static const Mm9End k_end10[MM6X_END10_STAGES] = {
    { 1,  5, "UUUUR",  384, 1312, 1},
    { 1,  7, "RRRRD",  288, 1760, 1},
    { 1,  9, "DRRRR",  288, 2192, 1},
    { 1, 16, "UUUUR",  416, 3664, 1},
    { 3,  5, "RUUUU",  816, 1280, 0},
    { 3, 16, "RUUUU",  816, 3760, 1},
    { 6,  1, "DDRRR", 1584,  384, 1},
    { 6,  5, "RRRRR", 1584, 1312, 1},
    { 6, 12, "RRRRR", 1600, 2800, 1},
    { 6, 16, "UURRR", 1760, 3776, 0},
    { 7,  7, "RRRRD", 1840, 1760, 1},
    { 7,  9, "DRRRR", 1968, 2192, 0},
    { 8,  1, "RRRDD", 2096,  416, 1},
    { 8, 16, "RRRUU", 2096, 3696, 1},
    {13,  1, "DDRRR", 3456,  320, 1},
    {13, 12, "RRRRR", 3360, 2864, 1},
    {13, 16, "UURRR", 3360, 3696, 1},
    {15,  1, "RRRDD", 3888,  400, 1},
    {15, 16, "RRRUU", 3888, 3680, 1},
    {17, 10, "URRRD", 4560, 2432, 0},
    {20,  1, "DDRRR", 5168,  400, 1},
    {20, 12, "RRRRR", 5168, 2880, 1},
    {20, 16, "UURRR", 5184, 3728, 1},
    {22,  1, "RRRDD", 5680,  416, 1},
    {22, 16, "RRRUU", 5680, 3776, 1},
    {26, 10, "UUUUU", 6704, 2320, 1},
    {27,  1, "DDRRR", 7120,  320, 0},
    {27, 12, "RRRRR", 6960, 2880, 1},
    {27, 16, "UURRR", 6944, 3776, 1},
    {28, 10, "UUUUU", 7376, 2432, 0},
    {29,  1, "RRRDD", 7472,  416, 1},
    {29, 16, "RRRUU", 7472, 3776, 1},
    {30,  5, "DDDDD", 7728, 1200, 1},
    {32,  5, "DDDDD", 8256, 1216, 1},
    {13,  5, "RR",    3360, 1200, 1},
    {13,  7, "RR",    3360, 1696, 1},
    {13,  9, "RR",    3360, 2144, 1},
    {17,  7, "RR",    4384, 1664, 1},
    {17,  5, "RR",    4480, 1264, 1},
    {22,  5, "RR",    5664, 1312, 1},
    {22,  7, "RR",    5664, 1760, 1},
    {22,  9, "RR",    5664, 2176, 1},
};
const Mm9End *mm6x10_end(int e) { return e >= 0 && e < MM6X_END10_STAGES ? &k_end10[e] : NULL; }
/* page p's way on is down (its next page is the room below), and the room before it is on its left */
int mm6x9_down(int s, int p)
{
    if (s < 0 || s >= NST || p < 1 || p + 1 >= k_route[s].pages) return 0;
    const Route *r = &k_route[s];
    return r->at[p + 1].x == r->at[p].x && r->at[p + 1].y == r->at[p].y + 1 && r->at[p - 1].y == r->at[p].y && r->at[p - 1].x + 1 == r->at[p].x;
}
/* [MM7] page p's ways out: 1 up, 2 down (the page after it, the one before, or a link's other end is the room above or below) */
int mm6x7_ways(int s, int p)
{
    if (s < MM7 || s >= NST || p < 0 || p >= k_route[s].pages) return 0;
    const Route *r = &k_route[s];
    int w = 0;
    for (int n = -2; n < r->nlink; ++n) {
        const int q = n == -2 ? p + 1 : n == -1 ? p - 1 : r->link[n][0] == p ? r->link[n][1] : r->link[n][1] == p ? r->link[n][0] : -1;
        if (q < 0 || q >= r->pages || r->at[q].x != r->at[p].x) continue;
        w |= r->at[q].y == r->at[p].y - 1 ? 1 : r->at[q].y == r->at[p].y + 1 ? 2 : 0;
    }
    return w;
}
/* an arena stage: the shutters between its rooms are columns 15 | 0 */
static int is_arena(int s) { return (s >= END9 + MM6X_END9_SEGS && s < END9 + MM6X_END9_STAGES) || (s >= END10 + MM6X_END10_SEGS && s < END10 + MM6X_END10_STAGES); }

enum { ROOM_PX = ROOM_ROWS * 16 };
static uint8_t *s_file[NST];
static uint32_t s_size[NST];
static uint8_t s_have[NST];
static M4Layout s_lay[NST];
static uint8_t s_chr[NST][0x1000];
static uint8_t s_pal[NST][M4_MAX_PAGES][16];            /* the 16 BG colours per page */
static uint8_t s_src[NST][M4_MAX_PAGES][16];            /* where a BG colour comes from: MM9 palette << 4 | colour, $FF nowhere */
static uint8_t s_free[NST][M4_MAX_PAGES];               /* bit r: neither the page nor the next of its section uses BG row r */
static uint8_t s_own[NST][M4_MAX_PAGES];                /* [MM10] bit r: the page itself uses BG row r */
static int s_lent_page = -1;                            /* [MM10] rows an object colours itself while the camera is on that page (lent again every frame) */
static uint8_t s_lent;
typedef struct { uint16_t attr; uint8_t tile[4], pal; } Cell9;   /* (attr: $8000 is the water flag) */
static Cell9 s_cell[NST][M4_MAX_PAGES][16][16];

static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static unsigned be16(const uint8_t *p) { return (unsigned)p[0] << 8 | p[1]; }
static uint32_t fnv(const uint8_t *p, size_t n)
{
    uint32_t h = 2166136261u;
    while (n--) h = (h ^ *p++) * 16777619u;
    return h;
}

/* ---- the files ------------------------------------------------------------ */
static int load_stage(int s, const char *name)
{
    const int game = s >= MM10 ? 10 : 9;
    uint32_t n = 0;
    uint8_t *d = mm6_wii_file(game, 0, k_route[s].fnv, &n);
    if (!d) { fprintf(stderr, "[crossover] Mega Man %d's stage file %s was not found, or is changed\n", game, name); return 0; }
    mm6_net_file(k_route[s].fnv);
    free(s_file[s]);
    s_file[s] = d; s_size[s] = n;
    return 1;
}
static uint8_t s_whole9, s_whole10, s_given9, s_given10;   /* every file of the game itself was good; a folder was named */
/* [REQ] mm6_files.c: Mega Man 9 / 10 is all there with its downloads (MM9: Hero and Superhero, the special stage, Endless Attack; MM10:
 * its three special stages, Endless Attack): 1; 0 no folder was named, -1 the folder does not have the whole game, -2 not every download */
int mm6_crossover_has_wii(int game)
{
    if (!(game == 9 ? s_whole9 : s_whole10)) return -(game == 9 ? s_given9 : s_given10);
    for (int i = 0; i < MM6X_WII_DLC; ++i) if (!mm6_crossover_wii_dlc(game, i, NULL)) return -2;
    return 1;
}
/* download i (0-3: packages 02-05, each with all its files) of the folder is there; package 01, Proto Man's / Bass's mode, is not used */
int mm6_crossover_wii_dlc(int game, int i, const char **name)
{
    static const char *const k_name[2][MM6X_WII_DLC] = {{"Hero Mode", "Superhero Mode", "Endless Attack", "Fake Man's stage"},
                                                        {"Endless Attack", "Enker's stage", "Punk's stage", "Ballade's stage"}};
    if (name) *name = k_name[game == 10][i];
    if (game == 10) return s_file[i ? MM10 + SPEC10 + i - 1 : END10] != NULL;
    return i < 2 ? mm6_en9x_modes() >> (i + 1) & 1 : s_file[i == 2 ? END9 : SPECIAL] != NULL;
}
/* As before any folder was named: the next one answers for itself (mm6_files.c, before the first power-on; the parts that replace
 * their files as a whole keep the old ones until then: they are the same, or the game is not complete) */
void mm6_crossover_forget_wii(int game)
{
    const int from = game == 10 ? MM10 : 0, to = game == 10 ? MM7 : MM10;
    for (int s = from; s < to; ++s) {
        const int shared = (s > END9 && s < END9 + MM6X_END9_STAGES) || (s > END10 && s < END10 + MM6X_END10_STAGES);
        if (!shared) free(s_file[s]);
        s_file[s] = NULL; s_size[s] = 0;
    }
    if (game == 10) { s_whole10 = s_given10 = 0; mm6_en10x_forget(); } else { s_whole9 = s_given9 = 0; mm6_en9x_forget(); }
    mm6_wii_close(game);
}
/* a folder with the player's own Mega Man 9 (WiiWare, any region), unpacked: mm6_versions.c finds the files in it. 1: some stage is there */
static void stage_name(char out[16], int s) { snprintf(out, 16, "st%02x.bin", s + 1); }
int mm6_crossover_set_mm9_dir(const char *dir)
{
    int any = 0, all = 1, parts = 0;
    char name[16];
    s_given9 = 1;
    mm6_wii_open(9, dir);
    for (int s = 0; s < MM10; ++s) {
        if (!k_route[s].pages || s >= SPECIAL) continue;
        stage_name(name, s);
        if (load_stage(s, name)) {
            if (!any && mm6_en9x_load()) parts = !!mm6_shop_load() & !!mm6_intro9_load() & !!mm6_scene9_load() & !!mm6_music9_load();
            any = 1;
        } else if (!any) break;                          /* (not the game at all) */
        all &= s_file[s] != NULL;
    }
    s_whole9 |= any && all && parts;
    if (!any) fprintf(stderr, "[crossover] no usable Mega Man 9 stage files in %s\n", dir);
    if (any && mm6_en9x_has_special()) load_stage(SPECIAL, "st0e.bin");   /* the DLC's special stage */
    if (any && mm6_en9x_has_endless()) {                 /* [E9] Endless Attack: one file for all its stages */
        end_routes(END9, k_end9, 0xa9e99be5u);
        if (load_stage(END9, "st0d.bin"))
            for (int s = END9 + 1; s < END9 + MM6X_END9_STAGES; ++s) { s_file[s] = s_file[END9]; s_size[s] = s_size[END9]; }
    }
    return any;
}
/* [MM10] --mm10-dir DIR: the player's own unpacked MM10 (WiiWare, any region), as MM9's */
int mm6_crossover_set_mm10_dir(const char *dir)
{
    int any = 0, all = 1, parts = 0;
    char name[16];
    s_given10 = 1;
    mm6_wii_open(10, dir);
    for (int s = MM10; s < MM7; ++s) {
        if (!k_route[s].pages || s >= MM10 + SPEC10) continue;
        stage_name(name, s - MM10);
        if (load_stage(s, name)) {
            if (!any && mm6_en10x_load()) parts = !!mm6_music10_load() & !!mm6_intro10_load() & !!mm6_scene10_load(), mm6_wget10_load();   /* its objects, its sounds, its boss screen, its castle map and ending */
            any = 1;
        } else if (!any) break;
        all &= s_file[s] != NULL;
    }
    s_whole10 |= any && all && parts;
    if (!any) fprintf(stderr, "[crossover] no usable Mega Man 10 stage files in %s\n", dir);
    for (int i = 0; any && i < MM6X_SPEC10_STAGES; ++i)  /* the DLC's special stages, each with its placements */
        if (mm6_en10x_has_special(i)) { stage_name(name, 13 + i); load_stage(MM10 + SPEC10 + i, name); }
    if (any && mm6_en10x_has_endless()) {                /* [E10] */
        end_routes(END10, k_end10, 0x75ff2b67u);
        if (load_stage(END10, "st11.bin"))
            for (int s = END10 + 1; s < END10 + MM6X_END10_STAGES; ++s) { s_file[s] = s_file[END10]; s_size[s] = s_size[END10]; }
    }
    return any;
}
int mm6_crossover_has_mm9(int s) { return s >= 0 && s < NST && (s >= MM7 ? k_route[s].pages && mm6_rm7_map(s - MM7) : s_file[s] != NULL); }

/* section i of the file: its data, *len its length; NULL when it is not inside the file */
static const uint8_t *section(int s, unsigned i, uint32_t *len)
{
    const uint8_t *d = s_file[s];
    if (s_size[s] < 4 || i >= be32(d) || 4 + 4 * (i + 2) > s_size[s]) return NULL;
    uint32_t a = be32(d + 4 + 4 * i) >> 1, b = be32(d + 8 + 4 * i) >> 1;
    if (a > b || b > s_size[s]) return NULL;
    *len = b - a;
    return d + a;
}

/* ---- analysis --------------------------------------------------------------- */
const M4Layout *mm6x9_layout(int s) { return s >= 0 && s < NST && s_have[s] ? &s_lay[s] : NULL; }
const uint8_t *mm6x9_chr(int s) { return s_chr[s]; }
static int s_ntiles[NST];
int mm6x9_ntiles(int s) { return s_ntiles[s]; }
const uint8_t *mm6x9_page_palette(int s, int page) { return s_pal[s][page]; }
int mm6x9_row_free(int s, int page, int r) { return s_free[s][page] >> r & 1; }
int mm6x9_row_own(int s, int page, int r) { return s_own[s][page] >> r & 1; }
void mm6x9_lend_rows(int page, unsigned rows) { s_lent_page = page; s_lent = (uint8_t)rows; }   /* (bit 4: the backdrop too, [MM7] Wily 4) */
const uint8_t *mm6x9_palette(int s) { return s_pal[s][0]; }
int mm6x9_grid(int s, int page, int *gx, int *gy)
{
    if (s < 0 || s >= NST || !s_have[s] || page < 0 || page >= k_route[s].pages) return 0;
    *gx = k_route[s].at[page].x; *gy = k_route[s].at[page].y;
    return 1;
}
int mm6x9_page_of(int s, int gx, int gy)
{
    for (int p = 0; s >= 0 && s < NST && s_have[s] && p < k_route[s].pages; ++p)
        if (k_route[s].at[p].x == gx && k_route[s].at[p].y == gy) return p;
    return -1;
}
/* [MM10] the third restart's page (0: none); the x he starts at on a restart page (0: MM6's, $80) */
int mm6x9_third(int s) { return s >= 0 && s < NST && s_have[s] ? k_route[s].cp3 : 0; }
/* QA: MM6_QA_BEAM=x:y, px: where the beam lands on a restart page of Wily's castle, any (tools/crossover/mm10/links.py) */
static int qa_beam(int i)
{
    static int at[2] = {-1, 0};
    if (at[0] < 0) { const char *e = getenv("MM6_QA_BEAM"); if (!e || sscanf(e, "%d:%d", &at[0], &at[1]) != 2) at[0] = at[1] = 0; }
    return at[i];
}
int mm6x9_start_x(int s, int page)
{
    if (page && qa_beam(0)) return qa_beam(0);
    const int c = s < 0 || s >= NST || !s_have[s] || !page ? 0 : page == k_route[s].cp[0] ? k_route[s].cpx[0] : page == k_route[s].cp[1] ? k_route[s].cpx[1] : 0;
    return c ? c * 16 + 8 : 0;
}
int mm6x9_door_row(int s, int b) { return s >= 0 && s < NST && s_have[s] ? b && k_route[s].door_rowb ? k_route[s].door_rowb : k_route[s].door_row : -1; }
int mm6x9_cell(int s, int page, int x16, int y16, uint8_t tiles[4], uint8_t *pal)
{
    if (s < 0 || s >= NST || !s_have[s] || page < 0 || page >= s_lay[s].pages || x16 < 0 || x16 > 15 || y16 < 0 || y16 > 15) return -1;
    const Cell9 *c = &s_cell[s][page][y16][x16];
    if (tiles) memcpy(tiles, c->tile, 4);
    if (pal) *pal = c->pal;
    return c->attr;
}

static void add_exit(M4Obj *o, int kind, int dest) { if (o->n < 6) { o->kind[o->n] = (uint8_t)kind; o->dest[o->n++] = (uint8_t)(dest < 0 ? 0xFF : dest); } }
/* the way from page a to b: MM6's kind (1 fall, 2 climb: to the next page; 3 fall, 4 climb: to the page before), with a page byte
 * when b is neither */
static void exit_to(M4Obj *o, int dir, int a, int b)
{
    if (dir == 'R') add_exit(o, 5, b == a + 1 ? -1 : b - 1);
    else if (dir == 'L') add_exit(o, 6, b == a - 1 ? -1 : b + 1);   /* ([MM7] MM6 has it, $D6AF, and does not use it) */
    else if (b == a + 1) add_exit(o, dir == 'D' ? 1 : 2, -1);
    else if (b == a - 1) add_exit(o, dir == 'D' ? 3 : 4, -1);
    else if (b > 0) add_exit(o, dir == 'D' ? 1 : 2, b - 1);
    else add_exit(o, dir == 'D' ? 3 : 4, b + 1);
}
static int is_door(const Route *r, int p) { return r->door_page >= 0 && p >= r->door_page; }   /* at its end or past it */
/* the way out of section end page l: the page it goes to, -1 none */
static int way_from(const Route *r, int l, int i)
{
    int own = 0;
    for (int n = 0; n < r->nlink; ++n) own |= r->link[n][0] == l || r->link[n][1] == l + 1;
    for (int n = 0; n < r->nlink; ++n) if (r->link[n][0] == l && !i--) return r->link[n][1];
    return own || i || l + 1 >= r->pages || is_door(r, l) || (r->loose && l + 1 >= r->loose) ? -1 : l + 1;
}
int mm6x10_lift(int s, int p, int *first, int *last)
{
    static const uint8_t k[2][2] = {{3, 9}, {22, 29}};
    for (int n = 0; s == MM10 + 10 && n < 2; ++n)
        if (p >= k[n][0] && p <= k[n][1]) { if (first) *first = k[n][0]; if (last) *last = k[n][1]; return n; }
    return -1;
}
/* (tables $80305A10 / $80305A60: stage cells; blocks $99 down to $90 and $B6 down to $B0, $803059A8 / $803059D0) */
int mm6x10_bridge(int n, int i, int *x, int *y)
{
    if (i < 0 || i >= (n ? 7 : 10)) return 0;
    *x = ((n ? 9 : 6) + i) * 16 + 8; *y = (n && i >= 4 ? 7 : 10) * 16 + 8;
    return 1;
}
static uint64_t s_near[NST][M4_MAX_PAGES];              /* bit q: page q comes after or before page p: side by side, or a room change */
/* pages -> sections (a row of rooms scrolls; another grid row, a gate or a boss door starts a new one) and scroll objects:
 * one per single-page section, else its first (x $40, may scroll right) and last page (x $C0, left) */
int mm6x9_beside(int s, int page, int from, int to)
{
    if (page >= from - 1 && page <= to) return 1;
    if (s < MM7) return 0;
    for (int p = from; p < to && p < M4_MAX_PAGES; ++p) if (s_near[s][p] >> page & 1) return page + 32 < from - 1 || page + 32 > to ? page - 32 < from - 1 || page - 32 > to : 0;   /* (a part has room for 32 pages, by their numbers) */
    return 0;
}
static int nofit(int s, int line) { if (getenv("MM6X_DEBUG")) fprintf(stderr, "[crossover] stage index %d refused at line %d\n", s, line); return 0; }
static int build_layout(int s)
{
    const Route *r = &k_route[s];
    M4Layout *L = &s_lay[s];
    M4Obj *of[M4_MAX_PAGES] = {0};
    memset(L, 0, sizeof *L); memset(s_near[s], 0, sizeof s_near[s]);
    memset(L->page_of, -1, sizeof L->page_of);
    L->pages = r->pages; L->door_page = r->door_page; memcpy(L->split, r->split, sizeof L->split);
    for (int p = 0, n = 0; p < r->pages; ++p) {
        if (p && (r->at[p].y != r->at[p - 1].y || r->at[p].x != r->at[p - 1].x + 1 || (r->loose && p >= r->loose) || is_door(r, p - 1) || r->gates >> (p - 1) & 1)) ++n;
        L->section[p] = (int8_t)n; L->screen[p] = (int8_t)p; L->page_of[p] = (int8_t)p;
        if (p && !(r->loose && p >= r->loose) && (!r->nlink || (s >= MM7 && is_door(r, p - 1)))) {   /* ([MM7] a boss door: both pages are to be seen while it scrolls) */
            s_near[s][p] |= 1ull << (p - 1); s_near[s][p - 1] |= 1ull << p; }
        else if (p && L->section[p - 1] == n) { s_near[s][p] |= 1ull << (p - 1); s_near[s][p - 1] |= 1ull << p; }
    }
    for (int cp = 0; cp < 2; ++cp) L->cp_trigger[cp] = L->cp_start[cp] = r->cp[cp];
    for (int f = 0, l; f < r->pages; f = l + 1) {
        for (l = f; l + 1 < r->pages && L->section[l + 1] == L->section[f]; ++l) {}
        for (int p = f; p <= l; ++p) {
            int in = p == f || p == l;                   /* ([MM10] and in the middle of a row where a link comes in) */
            for (int n = 0; n < r->nlink; ++n) in |= r->link[n][1] == p || (s >= MM7 && r->link[n][0] == p);   /* ([MM7] and where one goes out) */
            if (!in) continue;
            if (L->nobj + 2 > M4_MAX_OBJS) return nofit(s, __LINE__);
            /* ([MM7] Spring Man's big room has ways up and down everywhere, and MM6 knows a way only while its object is on the screen: more of them, no gap wider than that) */
            const int more = s == MM7 + 1 && p >= 17 && p < 30 ? p == f ? 0xF0 : 0x20 : 0;
            if (more == 0x20) L->obj[L->nobj++] = (M4Obj){.page = (uint8_t)p, .x = 0x20, .flags = p == l ? 2 : 3};
            M4Obj *o = of[p] = &L->obj[L->nobj++];
            o->page = (uint8_t)p; o->x = f == l || (p != f && p != l) ? 0x80 : p == f ? 0x40 : 0xC0;
            o->flags = f == l ? 0 : p == f ? 1 : p == l ? 2 : 3;
            o->door = r->door_page < 0 ? 0 : p == r->pages - 1 ? 3 : p == r->door_page ? 1 : p == r->door_page + 1 ? 2 : 0;
            if (more == 0xF0) L->obj[L->nobj++] = (M4Obj){.page = (uint8_t)p, .x = 0xF0, .flags = 1};
        }
    }
    for (int pass = 0; pass < 2; ++pass)                /* the ways out of each page, then the ways back */
        for (int a = 0; a < r->pages; ++a) {
            for (int i = 0, b; of[a] && (b = way_from(r, a, i)) >= 0; ++i) {
                if (b == a + 1 && L->section[b] == L->section[a]) break;
                const int dir = r->gates >> a & 1 && r->at[b].y == r->at[a].y && r->at[b].x == r->at[a].x + 1 ? 'R' :   /* ([MM10] a fork: a link to the right) */
                                r->gates >> b & 1 && r->at[b].y == r->at[a].y && r->at[b].x == r->at[a].x - 1 ? 'L' :
                                r->at[b].y < r->at[a].y ? 'U' : 'D';
                if (!of[b] || (dir != 'R' && dir != 'L' && r->at[b].x != r->at[a].x)) return nofit(s, __LINE__);
                if (!pass) exit_to(of[a], dir, a, b);
                else if (dir != 'R' && dir != 'L' && !(mm6x10_lift(s, a, NULL, NULL) >= 0 && dir == 'U')) exit_to(of[b], dir == 'D' ? 'U' : 'D', b, a);
                s_near[s][a] |= 1ull << b; s_near[s][b] |= 1ull << a;
            }
        }
    for (int i = 0; s == MM7 + 1 && i < L->nobj; ++i) {  /* (the ways of those more: as their page's) */
        M4Obj *o = &L->obj[i];
        const M4Obj *a = of[o->page == 26 ? 27 : o->page];   /* (page 26 has none, but the picture reaches over it from the next) */
        if (o->x == 0x20 || o->x == 0xF0) { o->n = a->n; memcpy(o->kind, a->kind, sizeof o->kind); memcpy(o->dest, a->dest, sizeof o->dest); }
    }
    return 1;
}

/* BG tile for MM9 tile t with the flips of its block word: allocated on first use (tile 0 stays blank) */
static int add_tile(int s, const uint8_t *src, unsigned flips, const uint8_t slot[16], int *n)
{
    uint8_t t[16];
    for (int y = 0; y < 8; ++y) {
        uint8_t lo = 0, hi = 0;
        for (int x = 0; x < 8; ++x) {
            int sx = flips & 0x10 ? 7 - x : x, sy = flips & 0x20 ? 7 - y : y;
            int c = src[sy * 4 + sx / 2] >> (sx & 1 ? 4 : 0) & 15;
            c = slot[c];
            lo = (uint8_t)(lo << 1 | (c & 1)); hi = (uint8_t)(hi << 1 | c >> 1);
        }
        t[y] = lo; t[y + 8] = hi;
    }
    for (int i = 0; i < *n; ++i) if (!memcmp(s_chr[s] + i * 16, t, 16)) return i;
    if (*n == 256) return -1;
    memcpy(s_chr[s] + *n * 16, t, 16);
    return (*n)++;
}

static uint8_t bg_color(unsigned c) { return mm6_select_mm9_color(c); }

/* a BG row for each MM9 palette in need[page] (bit masks), by backtracking; clash[p] = palettes p may not share with */
static int place(unsigned todo, const uint16_t clash[NPAL], int8_t row[NPAL])
{
    if (!todo) return 1;
    int p = 0;
    while (!(todo >> p & 1)) ++p;
    for (int r = 0; r < 4; ++r) {
        int ok = 1;
        for (int q = 0; q < NPAL; ++q) if (row[q] == r && (clash[p] >> q & 1)) ok = 0;
        if (!ok) continue;
        row[p] = (int8_t)r;
        if (place(todo & (todo - 1), clash, row)) return 1;
        row[p] = -1;
    }
    return 0;
}
static int rows_for(int s, int pages, const uint16_t need[M4_MAX_PAGES], int8_t row[NPAL])
{
    uint16_t clash[NPAL] = {0};
    unsigned all = 0;
    for (int p = 0; p < pages; ++p) {
        for (int o = p; o < pages; ++o) {               /* side by side, or in view while a room change scrolls */
            const unsigned m = need[p] | need[o];
            if (o != p && !(s_near[s][p] >> o & 1)) continue;
            for (int q = 0; q < NPAL; ++q) if (m >> q & 1) clash[q] |= (uint16_t)m;
        }
        all |= need[p];
    }
    for (int q = 0; q < NPAL; ++q) { clash[q] &= (uint16_t)~(1u << q); row[q] = -1; }
    return place(all, clash, row);
}
/* The last resort: a palette on pages that see each other is one thing with one row; which row each of those things has, by backtracking */
enum { MOST_APART = 256 };
static struct { int n, tries; int8_t row[MOST_APART]; uint8_t clash[MOST_APART][MOST_APART]; } s_apart;
static int apart_from(int done)
{
    int b = -1, bt = 0, bn = -1;
    if (done == s_apart.n) return 1;
    if (++s_apart.tries > 200000) return 0;
    for (int i = 0; i < s_apart.n; ++i) {                 /* the one with the fewest rows left, then the most neighbours */
        int taken = 0, n = 0, left = 4;
        if (s_apart.row[i] >= 0) continue;
        for (int j = 0; j < s_apart.n; ++j) if (s_apart.clash[i][j]) { ++n; if (s_apart.row[j] >= 0) taken |= 1 << s_apart.row[j]; }
        for (int r = 0; r < 4; ++r) left -= taken >> r & 1;
        if (b < 0 || 4 - left > bt || (4 - left == bt && n > bn)) { b = i; bt = 4 - left; bn = n; }
    }
    for (int r = 0; r < 4; ++r) {
        int ok = 1;
        for (int j = 0; j < s_apart.n; ++j) ok &= !(s_apart.clash[b][j] && s_apart.row[j] == r);
        if (!ok) continue;
        s_apart.row[b] = (int8_t)r;
        if (apart_from(done + 1)) return 1;
        s_apart.row[b] = -1;
    }
    return 0;
}
static int rows_apart(int s, int pages, const uint16_t need[M4_MAX_PAGES], int8_t row[M4_MAX_PAGES][NPAL])
{
    static int16_t of[M4_MAX_PAGES][NPAL];
    memset(of, -1, sizeof of); memset(&s_apart, 0, sizeof s_apart); memset(s_apart.row, -1, sizeof s_apart.row); memset(row, -1, M4_MAX_PAGES * NPAL);
    for (int p = 0; p < pages; ++p) for (int q = 0; q < NPAL; ++q) {
        if (!(need[p] >> q & 1) || of[p][q] >= 0) continue;
        if (s_apart.n == MOST_APART) return 0;
        of[p][q] = (int16_t)s_apart.n;
        for (int more = 1; more; ) {
            more = 0;
            for (int a = 0; a < pages; ++a) for (int b = 0; b < pages; ++b)
                if (of[a][q] == s_apart.n && of[b][q] < 0 && need[b] >> q & 1 && (s_near[s][a] >> b & 1 || s_near[s][b] >> a & 1)) { of[b][q] = (int16_t)s_apart.n; more = 1; }
        }
        ++s_apart.n;
    }
    for (int a = 0; a < pages; ++a) for (int b = 0; b < pages; ++b) {
        if (a != b && !(s_near[s][a] >> b & 1) && !(s_near[s][b] >> a & 1)) continue;
        for (int q = 0; q < NPAL; ++q) for (int o = 0; o < NPAL; ++o) if (of[a][q] >= 0 && of[b][o] >= 0 && of[a][q] != of[b][o]) s_apart.clash[of[a][q]][of[b][o]] = s_apart.clash[of[b][o]][of[a][q]] = 1;
    }
    if (!apart_from(0)) return 0;
    for (int p = 0; p < pages; ++p) for (int q = 0; q < NPAL; ++q) if (of[p][q] >= 0) row[p][q] = s_apart.row[of[p][q]];
    return 1;
}
static int bits(unsigned m) { int n = 0; while (m) { m &= m - 1; ++n; } return n; }
static int mm9_dist(unsigned a, unsigned b)
{
    int r = (int)(a >> 11) - (int)(b >> 11), g = (int)(a >> 6 & 31) - (int)(b >> 6 & 31), c = (int)(a >> 1 & 31) - (int)(b >> 1 & 31);
    return 3 * r * r + 6 * g * g + c * c;
}
static int cells_of(uint8_t pal9[16][16], int q)
{
    int n = 0;
    for (int i = 0; i < 15 * 16; ++i) n += pal9[i >> 4][i & 15] == q;
    return n;
}
/* ---- moving colours ------------------------------------------------------------- */
/* MM9 moves its water, lava and lights with palette cycles. Sections 4 and 5 of stNN.bin: u32 offsets, a set each.
 * - 4, the colours: u8 frames, first and last colour, 0; then the frames' colours (u16 as the palettes').
 * - 5, when: u16 offsets (from the set), a sequence each, of u8 frame, u8 ticks; ticks $FE starts again, $FF stays.
 * Which palette a set colours is in the DOL (the stages' handlers $8009F900-$800A3300, call $800BB4E8). Splash Woman's third set
 * has no such call. Four sets do not simply run:
 * - DEPTH (Splash Woman's water, map $802785BC): the frame is the room's depth;
 * - STORM (Tornado Man's clouds, zone map $802775F8): the sequence goes with the sky: clear, storm, night;
 * - LIGHTS (Plug Man, $800A1860): out in the rooms x 9-18, y 3 of the grid: sequence 0 on, 2 going out, 1 out, 3 coming on;
 * - ZONE (Wily 1's sky, map $80279CAC / $8027D2D1, $800A2060): the sequence goes with the room: darker on the way up, then a storm.
 * The handlers get the view's top left corner ($8009E06C: the camera less 128, 112), not its middle: read as the middle, every one of these
 * was half a room out (F9 190105: Plug Man's two shafts were dark).
 * [MM10] The same files; the handlers $8005C858-$801092A0 call $80070D24 (Endless Attack's $8011B858: palettes from the table $8067B4F0).
 * BELT: the green belts, a cycle of three greens, 6 frames each; it runs as others do, but keeps its row where a room has too many
 * palettes (fit_palettes). Not simply running:
 * - ARCHIVE (Wily 1, $8010FE10): a Weapons Archive's room is dark until it wakes, then lit in three steps (mm6_c10_archive.h);
 * - WAKE and EIGHT (Wily 4, $801092A0): the eight lights' room is black for a second, then its light comes on; the lights flash alone
 *   meanwhile (sequence 1), then go round (0). Not after a restart there: it is lit at once. */
enum { CY_RUN, CY_DEPTH, CY_STORM, CY_LIGHTS, CY_ZONE, CY_ARCHIVE, CY_WAKE, CY_EIGHT, CY_BELT };
typedef struct { uint8_t stage, set, pal, kind; } CycleAt;
static const CycleAt k_cycle[] = {
    {0, 0, 2, CY_RUN}, {0, 1, 4, CY_RUN}, {2, 0, 2, CY_RUN}, {2, 1, 3, CY_RUN}, {2, 2, 4, CY_RUN}, {3, 0, 4, CY_RUN}, {3, 1, 1, CY_RUN},
    {3, 2, 2, CY_STORM}, {3, 3, 5, CY_RUN}, {4, 0, 0, CY_RUN}, {4, 1, 2, CY_RUN}, {5, 0, 0, CY_RUN}, {5, 1, 2, CY_DEPTH}, {6, 0, 3, CY_RUN},
    {6, 1, 4, CY_RUN}, {6, 2, 0, CY_LIGHTS}, {6, 3, 1, CY_LIGHTS}, {6, 4, 2, CY_LIGHTS}, {7, 0, 4, CY_RUN}, {7, 1, 5, CY_RUN},
    {8, 0, 5, CY_RUN}, {8, 1, 4, CY_RUN}, {8, 2, 1, CY_ZONE}, {9, 0, 0, CY_RUN}, {9, 1, 3, CY_RUN}, {10, 0, 0, CY_RUN}, {10, 1, 1, CY_RUN},
    {10, 2, 3, CY_RUN}, {11, 0, 0, CY_RUN}, {11, 1, 5, CY_RUN}, {11, 2, 1, CY_RUN}, {11, 3, 3, CY_RUN}, {11, 4, 7, CY_RUN},
    {SPECIAL, 0, 4, CY_RUN}, {END9, 0, 3, CY_RUN}, {END9, 1, 6, CY_RUN},                      /* Fake Man; Endless Attack, all of it */
    {MM10 + 1, 0, 2, CY_RUN}, {MM10 + 1, 1, 3, CY_RUN}, {MM10 + 2, 0, 1, CY_RUN}, {MM10 + 2, 1, 3, CY_RUN}, {MM10 + 3, 0, 2, CY_RUN},
    {MM10 + 4, 0, 0, CY_RUN}, {MM10 + 6, 0, 2, CY_RUN}, {MM10 + 6, 1, 3, CY_RUN},
    {MM10 + 7, 0, 0, CY_RUN}, {MM10 + 7, 1, 1, CY_RUN}, {MM10 + 7, 2, 2, CY_RUN}, {MM10 + 7, 3, 3, CY_BELT}, {MM10 + 7, 4, 6, CY_RUN},
    {MM10 + 8, 0, 4, CY_RUN}, {MM10 + 8, 1, 3, CY_RUN}, {MM10 + 8, 2, 7, CY_ARCHIVE},
    {MM10 + 9, 0, 3, CY_RUN}, {MM10 + 9, 1, 1, CY_BELT}, {MM10 + 10, 0, 2, CY_RUN}, {MM10 + 10, 1, 3, CY_RUN}, {MM10 + 10, 2, 4, CY_RUN},
    {MM10 + 11, 0, 0, CY_WAKE}, {MM10 + 11, 1, 1, CY_EIGHT}, {MM10 + 11, 2, 2, CY_WAKE}, {MM10 + 11, 3, 3, CY_WAKE},
    {MM10 + 11, 4, 4, CY_RUN}, {MM10 + 11, 5, 5, CY_RUN}, {MM10 + 12, 0, 0, CY_RUN},
    {MM10 + 13, 0, 1, CY_BELT}, {MM10 + 14, 0, 3, CY_RUN}, {MM10 + 14, 1, 2, CY_RUN}, {MM10 + 14, 2, 4, CY_RUN}, {MM10 + 14, 3, 5, CY_RUN},
    {MM10 + 15, 0, 4, CY_BELT},                                                               /* Enker, Punk, Ballade; Endless Attack: */
    {END10, 0, 5, CY_RUN}, {END10, 1, 8, CY_BELT}, {END10, 2, 9, CY_RUN}, {END10, 3, 10, CY_RUN}, {END10, 4, 1, CY_RUN},
    {END10, 5, 11, CY_RUN}, {END10, 6, 12, CY_RUN}, {END10, 7, 0, CY_RUN},
};
static const uint8_t k_zone[24] = {0, 0, 0, 0, 0, 1, 2, 2, 2, 3, 4, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5};
enum { NCYCLE = sizeof k_cycle / sizeof k_cycle[0], FADE_OUT = 2, FADE_IN = 3 };
enum { W4_LIGHTS = 6, W4_AFTER = 7, W4_DARK = 60, W4_LIT = 200 };   /* Wily 4's two rooms; frames */
/* the stage in k_cycle: an Endless Attack's segments are one stage there */
static int cycle_stage(int s) { return s >= END9 && s < END9 + MM6X_END9_STAGES ? END9 : IS_END10(s) ? END10 : s; }
typedef struct { uint8_t ok, frames, first, last; const uint8_t *colour, *seq, *end; } Cycle;
static Cycle s_cycle[NCYCLE];
static void build_cycles(int s)
{
    uint32_t n4, n5;
    const uint8_t *c4 = section(s, 4, &n4), *c5 = section(s, 5, &n5);
    for (int i = 0; i < NCYCLE; ++i) {
        const unsigned at = 4u * k_cycle[i].set;
        Cycle *c = &s_cycle[i];
        if (k_cycle[i].stage != cycle_stage(s)) continue;
        memset(c, 0, sizeof *c);
        if (!c4 || !c5 || at + 4 > n4 || at + 4 > n5) continue;
        uint32_t a = be32(c4 + at), b = be32(c5 + at);
        if (a + 4 > n4 || b + 2 > n5) continue;
        c->frames = c4[a]; c->first = c4[a + 1]; c->last = c4[a + 2];
        c->colour = c4 + a + 4; c->seq = c5 + b; c->end = c5 + n5;
        c->ok = c->first <= c->last && a + 4 + 2u * c->frames * (c->last - c->first + 1u) <= n4;
        if (!c->ok) fprintf(stderr, "[crossover] MM%s stage %d: palette cycle %d not usable\n", s < MM10 ? "9" : "10", s < MM10 ? s + 1 : s - MM10 + 1, k_cycle[i].set);
    }
}
/* does cycle n move stage colour src (palette << 4 | colour)? its colour in frame f */
static int in_cycle(int n, int src) { return src != 0xFF && src >> 4 == k_cycle[n].pal && (src & 15) >= s_cycle[n].first && (src & 15) <= s_cycle[n].last; }
static unsigned cycle_colour(int n, int f, int src)
{
    const Cycle *c = &s_cycle[n];
    return be16(c->colour + 2 * (f * (c->last - c->first + 1) + (src & 15) - c->first));
}
static int moves(int s, int pal)                         /* 1: palette pal has a cycle, 2: it is the belts' */
{
    for (int i = 0; i < NCYCLE; ++i) if (k_cycle[i].stage == cycle_stage(s) && k_cycle[i].pal == pal && s_cycle[i].ok) return k_cycle[i].kind == CY_BELT ? 2 : 1;
    return 0;
}
/* how far palette q's colours are from palette bq's; one that moves (and bq does not): in its farthest frame, so a still wall takes still colours if any are as near.
 * used: the places in the file's palette that the blocks have (bits). MM9's stages and castle, done by eye before this, and MM7's: the plain sum */
static int pal_dist(int s, const uint16_t colour[NPAL][4], const uint8_t source[NPAL][4], unsigned used, int bq, int q)
{
    int d = 0;
    const int plain = s < SPECIAL || s >= MM7;
    for (int i = 1; plain && i < 4; ++i) d += mm9_dist(colour[bq][i], colour[q][i]);
    for (int i = 1; !plain && i < 4; ++i) {
        if (source[bq][i] == 0xFF || !(used >> (source[bq][i] & 15) & 1)) continue;
        int most = mm9_dist(colour[bq][i], colour[q][i]);
        for (int n = 0; n < NCYCLE && !moves(s, bq); ++n) {
            if (k_cycle[n].stage != cycle_stage(s) || !s_cycle[n].ok || !in_cycle(n, source[q][i])) continue;
            for (int f = 0; f < s_cycle[n].frames; ++f) {
                const int far = mm9_dist(colour[bq][i], cycle_colour(n, f, source[q][i]));
                if (far > most) most = far;
            }
        }
        d += most;
    }
    return d;
}
/* [MM10] Wily 2's first page has five palettes, and its ice box (4 cells) is the one that gives way: orange (issue 144). Its cells, its own colours and
 * the palette it is shown in, for mm6x_ice10_paint */
static struct { uint8_t on, as, color[4], cell[16][16]; } s_ice10;
/* Rows per page: one row per palette for the whole stage when that works, else a palette keeps its row only while it is in
 * view from page to page (always possible with at most four palettes in each pair of neighbouring pages). Some pairs have five:
 * the palette with the fewest cells in the pair (a belt's last of all) gives them to the nearest other one of its page. */
static int fit_palettes(int s, uint16_t need[M4_MAX_PAGES], uint8_t pal9[M4_MAX_PAGES][16][16], const uint16_t used9[M4_MAX_PAGES][16][16], const uint16_t colour[NPAL][4], const uint8_t source[NPAL][4],
                        int8_t row[M4_MAX_PAGES][NPAL])
{
    const int pages = s_lay[s].pages;
    int8_t one[NPAL];
    for (int bp = 0; bp < pages; ++bp) for (int np = bp + 1; np < pages; ++np) {
        unsigned pair;
        if (!(s_near[s][bp] >> np & 1)) continue;
        while (bits(pair = (unsigned)need[bp] | need[np]) > 4) {
            int bq = -1, bn = 0;
            for (int q = 0; q < NPAL; ++q) {
                if (!(pair >> q & 1)) continue;
                int n = cells_of(pal9[bp], q) + cells_of(pal9[np], q) + (moves(s, q) == 2 ? 1000 : 0);
                if (bq < 0 || n < bn) { bq = q; bn = n; }
            }
            for (int p = bp; p <= np; p += np - bp) {
                if (!(need[p] >> bq & 1)) continue;
                unsigned from = need[p] & ~(1u << bq);
                if (!from) from = pair & ~(1u << bq);
                int to = -1, best = 0;
                unsigned used = 0;
                for (int i = 0; i < 15 * 16; ++i) if (pal9[p][i >> 4][i & 15] == bq) used |= used9[p][i >> 4][i & 15];
                for (int q = 0; q < NPAL; ++q) {
                    if (!(from >> q & 1)) continue;
                    const int d = pal_dist(s, colour, source, used, bq, q);
                    if (to < 0 || d < best) { to = q; best = d; }
                }
                if (getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM9 stage %d page %d: %d cells of palette %d shown in palette %d\n", s + 1, p, cells_of(pal9[p], bq), bq, to);
                if (s == MM10 + 9 && !p) {
                    s_ice10.on = 1; s_ice10.as = (uint8_t)to;
                    for (int i = 0; i < 4; ++i) s_ice10.color[i] = bg_color(colour[bq][i]);
                    for (int i = 0; i < 16 * 16; ++i) s_ice10.cell[i >> 4][i & 15] = pal9[0][i >> 4][i & 15] == bq;
                }
                for (int i = 0; i < 16 * 16; ++i) if (pal9[p][i >> 4][i & 15] == bq) pal9[p][i >> 4][i & 15] = (uint8_t)to;
                need[p] = (uint16_t)((need[p] & ~(1u << bq)) | 1u << to);
            }
        }
    }
    if (rows_for(s, pages, need, one)) {
        for (int p = 0; p < pages; ++p) for (int q = 0; q < NPAL; ++q) row[p][q] = need[p] >> q & 1 ? one[q] : -1;
        return 1;
    }
    int8_t last[NPAL];                                  /* the row a palette had before: taken again when free (fewer blocks) */
    memset(last, -1, sizeof last); memset(row, -1, M4_MAX_PAGES * NPAL);
    for (int p = 0; p < pages; ++p) {
        unsigned taken = 0, fresh = 0;
        for (int q = 0; q < NPAL; ++q) {
            int was = -1;
            for (int o = 0; o < p; ++o) {
                if (!(s_near[s][p] >> o & 1) || !(need[o] >> q & 1)) continue;
                if (was >= 0 && was != row[o][q]) return rows_apart(s, pages, need, row);   /* (two pages before it that do not agree) */
                taken |= 1u << (was = row[o][q]);
            }
            if (!(need[p] >> q & 1)) continue;
            if (was >= 0) row[p][q] = (int8_t)was;
            else fresh |= 1u << q;
        }
        for (int pass = 0; pass < 2; ++pass)
            for (int q = 0; q < NPAL; ++q) {
                if (!(fresh >> q & 1) || row[p][q] >= 0) continue;
                int at = pass ? 0 : last[q];
                while (pass && at < 4 && taken >> at & 1) ++at;
                if (at < 0 || at > 3 || taken >> at & 1) { if (pass) return rows_apart(s, pages, need, row); continue; }
                row[p][q] = (int8_t)at; taken |= 1u << at;
            }
        for (int q = 0; q < NPAL; ++q) if (row[p][q] >= 0) last[q] = row[p][q];
    }
    return 1;
}
static void build_palettes(int s, unsigned backdrop, const uint16_t need[M4_MAX_PAGES], const uint16_t colour[NPAL][4], const uint8_t source[NPAL][4], const int8_t row[M4_MAX_PAGES][NPAL])
{
    const M4Layout *L = &s_lay[s];
    for (int p = 0; p < L->pages; ++p)
        for (int r = 0; r < 4; ++r) {
            /* (a gate too: the next room scrolls in sideways, in its own colours) */
            const int beside = p + 1 < L->pages && (L->section[p + 1] == L->section[p] || k_route[s].gates >> p & 1);
            int in_row = 0;
            for (int q = 0; q < NPAL; ++q) in_row |= (row[p][q] == r && (need[p] >> q & 1)) || (beside && row[p + 1][q] == r && (need[p + 1] >> q & 1));
            s_free[s][p] = (uint8_t)((r ? s_free[s][p] : 0) | (in_row ? 0 : 1 << r));
            int own = 0;
            for (int q = 0; q < NPAL; ++q) own |= row[p][q] == r && (need[p] >> q & 1);
            s_own[s][p] = (uint8_t)((r ? s_own[s][p] : 0) | own << r);
            /* the page's own palette in the row, else that of the nearest page ahead, else behind */
            int from = -1;
            for (int d = 0; d < L->pages && from < 0; ++d)
                for (int q = 0; q < NPAL; ++q) if (p + d < L->pages && row[p + d][q] == r && (need[p + d] >> q & 1)) from = q;
            for (int d = 1; d < L->pages && from < 0; ++d)
                for (int q = 0; q < NPAL; ++q) if (p - d >= 0 && row[p - d][q] == r && (need[p - d] >> q & 1)) from = q;
            uint8_t *c = s_pal[s][p] + r * 4;
            c[0] = backdrop ? bg_color(backdrop) : 0x0F;   /* palette 0's colour 0: black, but Tornado Man's blue sky */
            for (int i = 1; i < 4; ++i) {
                c[i] = bg_color(from < 0 ? 0 : colour[from][i]);
                s_src[s][p][r * 4 + i] = from < 0 ? 0xFF : source[from][i];
            }
            s_src[s][p][r * 4] = 0xFF;
        }
}
/* MM6X_DEBUG=1: the pages whose colours each cycle moves (how many of a row's); one with none is worth a look */
static void list_cycles(int s)
{
    for (int i = 0; i < NCYCLE; ++i) {
        const Cycle *c = &s_cycle[i];
        if (k_cycle[i].stage != cycle_stage(s) || !c->ok) continue;
        fprintf(stderr, "[crossover] stage index %d, colour cycle %d, palette %d, pages:", s, k_cycle[i].set, k_cycle[i].pal);
        for (int p = 0; p < s_lay[s].pages; ++p) {
            int n = 0;
            for (int q = 0; q < 16; ++q) n += s_own[s][p] >> (q >> 2) & 1 && in_cycle(i, s_src[s][p][q]);
            if (n) fprintf(stderr, " %d(%d)", p, n);
        }
        fprintf(stderr, "\n");
    }
}

/* Wily 4's ninth teleporter: MM9 shows its light alone. Its map has eight blank blocks there, $32, $33 .. $62, $63, where the other eight have a tube, $30, $31 ..
 * $60, $61 (head and base solid, the glass in front of Mega Man). Ours has the tube too, once the eight are beaten (user, issue 137: "Add a tube") */
enum { WILY4_9 = 11, TUBE_X = 7, TUBE_Y = 3 };           /* 2 x 4 cells on page MM6_WILY9H_HUB */
static int tube(int s, int page, int x16, int y16) { return s == WILY4_9 && page == MM6_WILY9H_HUB && x16 >= TUBE_X && x16 < TUBE_X + 2 && y16 >= TUBE_Y && y16 < TUBE_Y + 4; }

static uint16_t s_breaks[M4_MAX_PAGES][16];             /* Hornet Man's placed blocks, a bit per cell */
/* Jewel Man's mini-boss room (page 11): shutters, rows 10-13, at the right edge of the page before and of its own */
/* Wily 2's corridor to the boss (page 26): rows 8-11, at its left edge and over its right one */
static int shutter9w(int s, int page, int x16, int y16) { return s == 9 && y16 >= 8 && y16 < 12 && ((x16 == 0 && (page == 26 || page == 27)) || (x16 == 15 && page == 26)); }
/* Wily 3's two, in the floors of pages 26 and 27: the last row, and again as the top of the page below; page 27's own first row is a shutter too */
static int shutter9f(int s, int page, int x16, int y16) { return s == 10 && x16 >= 6 && x16 < 10 && ((y16 == 14 && (page == 26 || page == 27)) || (!y16 && (page == 27 || page == 28)) || (y16 == 1 && page == 27)); }
/* (the special stage has the same room) */
static int shutter(int s, int page, int y16) { return ((s == 4 && (page == 10 || page == 11)) || (s == SPECIAL && (page == 13 || page == 14))) && y16 >= 10 && y16 < 14; }
/* The flower's room (Hornet Man's page 10, Wily 2's page 9): 3 x 2 blocks of its spike floor open when it is beaten ($C6-$CB or
 * $66-$6B, the lists at $802621B8); the last row is there twice, and once more as the top of the page below */
enum { HATCH_X = 1, HATCH_Y = 13 };
static Cell9 s_hatch[3][6];                             /* Hornet Man's, Wily 2's, the special stage's */
static int hatch_no(int s) { return s == 9 ? 1 : s == SPECIAL ? 2 : 0; }
static int hatch_page(int s) { return s == 1 ? 10 : s == 9 ? 9 : s == SPECIAL ? 12 : -1; }
static unsigned hatch_open(int s) { return s == 9 ? 0x66 : 0xC6; }
static int hatch(int s, int page, int x16, int y16) { return page >= 0 && page == hatch_page(s) && y16 >= HATCH_Y && x16 >= HATCH_X && x16 < HATCH_X + 3; }
/* The castle's cells that change: Wily 1's and 2's blocks for the Laser Trident (object $01050100: 2 x 2 cells, block b becomes
 * b + 4) and the floors Wily 2's robots paint (DOL, class of $01021D00) */
typedef struct { uint8_t s, page, x, y, group, pal9; uint16_t block, attr; Cell9 c; } Alt9;
static Alt9 s_alt[4096];                                  /* (all stages: 2235 with MM7's) */
static int s_nalt;
static const Mm9Paint k_paint[] = {{0, 0x4F, 0x33, 1, 0x71}, {0, 0x4F, 0x36, 1, 0x72}, {0, 0x4F, 0x39, 1, 0x73}, {1, 0x4A, 0x3D, 2, 0x74},
    {2, 0x3E, 0x33, 3, 0x77}, {3, 0x3D, 0x3A, 3, 0x7A}, {4, 0x40, 0x48, 1, 0x80}, {4, 0x40, 0x4A, 1, 0x81}, {4, 0x40, 0x4C, 1, 0x82},
    {5, 0x43, 0x45, 1, 0x83}, {5, 0x43, 0x4B, 1, 0x84}, {5, 0x43, 0x4D, 1, 0x85}, {6, 0x3E, 0xA5, 2, 0x86}, {6, 0x3E, 0xA8, 1, 0x88},
    {6, 0x3E, 0xAA, 1, 0x89}, {6, 0x3E, 0xAC, 2, 0x8A}, {7, 0x41, 0xA5, 2, 0x8C}, {7, 0x41, 0xAB, 1, 0x8E}, {7, 0x41, 0xAD, 1, 0x8F}};
const Mm9Paint *mm6x9_paint(int v, int i)
{
    for (unsigned n = 0; n < sizeof k_paint / sizeof k_paint[0]; ++n) if (k_paint[n].v == v && !i--) return &k_paint[n];
    return NULL;
}
static Alt9 *alt_at(int s, int page, int x16, int y16)
{
    for (int i = 0; i < s_nalt; ++i) if (s_alt[i].s == s && s_alt[i].page == page && s_alt[i].x == x16 && s_alt[i].y == y16) return &s_alt[i];
    return NULL;
}
static void add_alt(int s, int cx, int cy, int group, unsigned block)   /* cx, cy: the stage's cells */
{
    for (int p = 0; p < k_route[s].pages; ++p)
        if (k_route[s].at[p].x == cx >> 4 && k_route[s].at[p].y == cy / ROOM_ROWS) {
            if (s_nalt == (int)(sizeof s_alt / sizeof s_alt[0])) { fprintf(stderr, "[crossover] MM9 stage %d: too many changing cells\n", s + 1); return; }
            Alt9 *a = &s_alt[s_nalt++];
            memset(a, 0, sizeof *a);
            a->s = (uint8_t)s; a->page = (uint8_t)p; a->x = (uint8_t)(cx & 15); a->y = (uint8_t)(cy % ROOM_ROWS + 1); a->group = (uint8_t)group; a->block = (uint16_t)block;
        }
}
/* [MM10] one of a page's 16 rows (row 0 is the room above's last or the first again, 15 the last again) */
static void add_alt_at(int s, int p, int x, int y, int group, unsigned block)
{
    if (s_nalt == (int)(sizeof s_alt / sizeof s_alt[0])) { fprintf(stderr, "[crossover] MM9 stage %d: too many changing cells\n", s + 1); return; }
    Alt9 *a = &s_alt[s_nalt++];
    memset(a, 0, sizeof *a);
    a->s = (uint8_t)s; a->page = (uint8_t)p; a->x = (uint8_t)x; a->y = (uint8_t)y; a->group = (uint8_t)group; a->block = (uint16_t)block;
}
/* [MM10] The mini-boss rooms' cells that change (their shutters: shutter10). Beaten, the goalkeeper ($800B6D90) clears 4 x 2 cells of the first goal's
 * floor, or the wall right of the second goal, 3 cells high; the light bulb ($800D4D3C) puts $194-$197 / $19C-$19F over its base.
 * The goal's front ($800B5EEC): $154-$157 / $164-$167 close the gap in the crossbar, $15A, $15B / $16A, $16B lie on it. */
static void mini_cells10(int s)
{
    if (s == MM10 + 5) {
        for (int q = 0; q < 4; ++q) {
            for (int y = 13; y < 16; ++y) add_alt_at(s, 5, 2 + q, y, M10_SW_EXIT, 0);
            add_alt_at(s, 6, 2 + q, 0, M10_SW_EXIT, 0);
            add_alt_at(s, 5, 6 + q, 4, M10_SW_GOAL, 0x157u - (unsigned)(q == 1 ? 2 : q == 2 ? 1 : q));
            add_alt_at(s, 16, 6 + q, 4, M10_SW_GOAL, 0x167u - (unsigned)(q == 1 ? 2 : q == 2 ? 1 : q));
        }
        for (int q = 0; q < 2; ++q) { add_alt_at(s, 5, 7 + q, 3, M10_SW_GOAL, 0x15Au + (unsigned)q); add_alt_at(s, 16, 7 + q, 3, M10_SW_GOAL, 0x16Au + (unsigned)q); }
        for (int y = 10; y < 13; ++y) { add_alt_at(s, 16, 14, y, M10_SW_EXIT, 0); add_alt_at(s, 16, 15, y, M10_SW_EXIT, 0); add_alt_at(s, 17, 0, y, M10_SW_EXIT, 0); }
    }
    const int wily2 = s == MM10 + 9, bp = wily2 ? 13 : 12;
    const unsigned b0 = wily2 ? 0xB4 : 0x194;            /* (Wily 2's second bulb: $B4-$B7 / $BC-$BF) */
    for (int q = 0; (wily2 || s == MM10 + 4) && q < 4; ++q) {
        add_alt_at(s, bp, 6 + q, 13, M10_SW_EXIT, b0 + (unsigned)q);
        add_alt_at(s, bp, 6 + q, 14, M10_SW_EXIT, b0 + 8u + (unsigned)q); add_alt_at(s, bp, 6 + q, 15, M10_SW_EXIT, b0 + 8u + (unsigned)q);
        add_alt_at(s, bp + 1, 6 + q, 0, M10_SW_EXIT, b0 + 8u + (unsigned)q);
    }
}
/* [MM10] Blade Man's stage: the four blocks for the Commando Bomb (objects 02050F00-3, tables $80303640 / $80303688): the map
 * has them broken; the block numbers of the whole ones are 4 (2 x 2 cells) or 2 (1 x 2) lower */
static const uint8_t k_cblock10[9] = {0x54, 0x62, 0x66, 0x5C, 0xB2, 0xC2, 0x72, 0x76, 0x32};   /* (4: Solar Man's, 02050F04; 5 Wily 2's, 6 and 7 Wily 3's, 8 Wily 5's two) */
static int cblock10_wide(int k) { return k == 0 || k == 3 || k == 5; }
static int cblock10_in(int s, int k) { return s == (k < 4 ? MM10 : k == 4 ? MM10 + 7 : k == 5 ? MM10 + 9 : k < 8 ? MM10 + 10 : MM10 + 12); }
static unsigned cblock10_broken(int k, int q) { return k_cblock10[k] + (unsigned)(k == 5 ? (q & 1) + (q >> 1) * 4 : q); }
static unsigned cblock10_whole(int s, int cx, int cy)    /* Wily's castle: the whole block's cell at a stage cell, 0 none */
{
    int x, y;
    for (int k = 5; k < 9; ++k)
        for (int j = 0; cblock10_in(s, k) && mm6_en9x_place(s, 0x42050F00u + (unsigned)k, j, &x, &y); ++j) {
            const int dx = cx - (x >> 4), dy = cy - (y >> 4), wide = cblock10_wide(k) ? 2 : 1;
            if (dx >= 0 && dx < wide && dy >= 0 && dy < 2) return cblock10_broken(k, dy * wide + dx) - 2;
        }
    return 0;
}
static unsigned cblock10(unsigned b)                     /* the whole block's cell for a broken one's, 0 none */
{
    return (b >= 0x54 && b < 0x58) || (b >= 0x5C && b < 0x60) ? b - 4 : b == 0x62 || b == 0x63 || b == 0x66 || b == 0x67 ? b - 2 : 0;
}
/* [MM10] Chill Man's ice blocks (class 5 index 2, $802F3280; mm6_e10_chill.h): 2 x 2 cells $100-$103, cracked $104-$107; a broken
 * one's cells by its variant (id 010502xx). 10050208 (variant 3) is not in the map: the object writes it */
static unsigned ice10_broken(int v, unsigned q) { return v == 1 ? 0x109 + q / 2 : v == 2 ? 0x10A + q / 2 : v == 4 ? 0x10C + q : 0x110; }
#define ICE10_STAGE(s) ((s) == MM10 + 2 || (s) == MM10 + 9)
/* Wily 2's ice: $200-$203, cracked $204-$207, broken $110's empty twin $208 (its variants are all 3 and 8: nothing behind) */
static unsigned ice10_block(int s) { return s == MM10 + 2 ? 0x100 : 0x200; }
static int ice10_place(int s, int i, int *v, int *x, int *y)    /* block i: its variant, its top left cell */
{
    static struct { int v, x, y; } at2[2][64];
    static int n2[2] = {-1, -1};
    #define at at2[s != MM10 + 2]
    #define n n2[s != MM10 + 2]
    if (n < 0) {
        n = 0;
        for (int k = 1; k <= 5; ++k)
            for (int j = 0; n < 64 && mm6_en9x_place(s, k < 5 ? 0x41050200u + (unsigned)k : 0x50050208u, j, &at[n].x, &at[n].y); ++j)
                at[n++].v = k < 5 ? k : 3;
    }
    if (i >= n) return 0;
    *v = at[i].v; *x = at[i].x >> 4; *y = at[i].y >> 4;
    return 1;
    #undef at
    #undef n
}
const uint8_t *mm6x9_ice_crack(int s, int q)
{
    for (int i = 0; i < s_nalt; ++i) if (s_alt[i].s == s && s_alt[i].block == ice10_block(s) + 4u + (unsigned)q) return s_alt[i].c.tile;
    return NULL;
}
/* [MM10] Sheep Man's stage: the coloured blocks that vanish when stepped on (objects 01050D00-3D, class $802F9880; the rules: ai in
 * mm6_e10_sheep.h). A set is every block cell of one colour ($101-$104 blocks, $F1-$F4 hazards) that touches, corners too, one below its
 * trigger boxes: that gives MM10's own cell lists ($802FBA48 / $802FC6E0) for all 33 placed sets. The boxes ($803005D8), in the
 * stage's cells: set, x of the first and past the last, the row they lie on. */
static const Mm10Cyber k_cyber[] = {
    {0x00, 34, 44, 24}, {0x01, 46, 52, 22}, {0x02, 48, 56, 24}, {0x03, 66, 69, 24}, {0x03, 69, 71, 22}, {0x04, 73, 76, 20}, {0x07, 70, 76, 47},
    {0x08, 72, 74, 48}, {0x09, 84, 96, 65}, {0x0A, 88, 94, 64}, {0x0B, 94, 102, 62}, {0x0B, 90, 94, 63}, {0x0B, 102, 104, 63}, {0x0B, 102, 103, 66},
    {0x0B, 104, 107, 62}, {0x0C, 91, 93, 62}, {0x0C, 93, 95, 61}, {0x0D, 99, 103, 61}, {0x0D, 103, 104, 62}, {0x11, 138, 140, 65}, {0x11, 136, 138, 66},
    {0x12, 130, 132, 76}, {0x12, 132, 136, 74}, {0x13, 136, 142, 76}, {0x13, 134, 136, 75}, {0x14, 134, 136, 78}, {0x1D, 187, 189, 81}, {0x20, 226, 238, 89},
    {0x21, 226, 228, 90}, {0x21, 230, 236, 90}, {0x22, 228, 230, 91}, {0x22, 230, 235, 92}, {0x23, 226, 229, 92}, {0x23, 232, 236, 93}, {0x23, 236, 238, 91},
    {0x32, 68, 71, 32}, {0x33, 69, 73, 33}, {0x34, 73, 74, 35}, {0x34, 69, 70, 35}, {0x34, 70, 73, 34}, {0x34, 68, 69, 36}, {0x35, 66, 68, 35},
    {0x35, 68, 69, 34}, {0x36, 68, 72, 37}, {0x36, 72, 78, 36}, {0x37, 76, 78, 34}, {0x38, 226, 230, 73}, {0x39, 230, 234, 73}, {0x3A, 230, 236, 74},
    {0x3B, 234, 238, 73}, {0x3B, 234, 236, 79}, {0x3B, 230, 232, 79}, {0x3C, 229, 231, 78}, {0x3C, 232, 234, 75}, {0x3D, 229, 230, 79}, {0x3D, 228, 230, 77}};
/* Wily 1's (st09: 01050D25-30, WILY_SET_1-12): the same blocks and rules */
static const Mm10Cyber k_cyber_w[] = {
    {0x25, 114, 120, 49}, {0x25, 120, 126, 49}, {0x26, 116, 122, 50}, {0x26, 124, 126, 50}, {0x27, 117, 119, 52}, {0x27, 120, 122, 52}, {0x27, 122, 124, 51},
    {0x28, 114, 116, 51}, {0x28, 116, 120, 53}, {0x28, 123, 126, 52}, {0x29, 146, 152, 103}, {0x29, 152, 156, 103}, {0x2A, 148, 151, 104}, {0x2A, 153, 156, 104},
    {0x2A, 156, 158, 103}, {0x2B, 146, 148, 106}, {0x2B, 151, 153, 106}, {0x2C, 148, 151, 107}, {0x2C, 154, 156, 107}, {0x2C, 156, 158, 105},
    {0x2D, 179, 185, 171}, {0x2D, 185, 188, 171}, {0x2E, 183, 186, 172}, {0x2E, 188, 190, 172}, {0x2F, 179, 183, 174}, {0x2F, 186, 188, 174},
    {0x30, 184, 186, 176}, {0x30, 188, 190, 175}, {0x30, 179, 182, 176}};
const Mm10Cyber *mm6x10_cyber(int s, int i)
{
    if (s == MM10 + 4) return i >= 0 && i < (int)(sizeof k_cyber / sizeof k_cyber[0]) ? &k_cyber[i] : NULL;
    return s == MM10 + 8 && i >= 0 && i < (int)(sizeof k_cyber_w / sizeof k_cyber_w[0]) ? &k_cyber_w[i] : NULL;
}
static uint8_t s_cyflash[2][2][4];                       /* the white block's and hazard's tiles, Sheep Man's stage and Wily 1 */
const uint8_t *mm6x10_cyber_flash(int s, int spike) { return s_cyflash[s != MM10 + 4][spike != 0]; }
static int cyber_block(unsigned b) { return (b >= 0x101 && b <= 0x104) || (b >= 0xF1 && b <= 0xF4); }
static int cyber_cell(const uint32_t block9[M4_MAX_PAGES][16][16], int s, int cx, int cy, int *page)   /* a stage cell's block number, 0 off the route */
{
    for (int p = 0; p < k_route[s].pages; ++p)
        if (k_route[s].at[p].x == cx >> 4 && k_route[s].at[p].y == cy / ROOM_ROWS) { *page = p; return (int)block9[p][cy % ROOM_ROWS + 1][cx & 15]; }
    return 0;
}
static void cyber_fill(const uint32_t block9[M4_MAX_PAGES][16][16], int s, int set, int cx, int cy, unsigned colour)
{
    int p, q;
    const unsigned b = (unsigned)cyber_cell(block9, s, cx, cy, &p);
    if (!cyber_block(b) || (colour && (b & 15) != colour) || s_nalt == (int)(sizeof s_alt / sizeof s_alt[0])) return;
    for (int i = 0; i < s_nalt; ++i) if (s_alt[i].s == s && s_alt[i].page == p && s_alt[i].x == (cx & 15) && s_alt[i].y == cy % ROOM_ROWS + 1) return;
    /* gone, the wall behind it shows: $140, or $130 in the shadow of something solid above */
    const unsigned above = (unsigned)cyber_cell(block9, s, cx, cy - 1, &q);
    add_alt(s, cx, cy, M10_SW_CYBER + set, above >= 0x33 && above <= 0x10E && !cyber_block(above) ? 0x130 : 0x140);
    if (cyber_cell(block9, s, cx, cy + 1, &q) == 0x130) add_alt(s, cx, cy + 1, M10_SW_CYBER + set, 0x140);   /* its own shadow */
    for (int d = 0; d < 9; ++d) if (d != 4) cyber_fill(block9, s, set, cx + d % 3 - 1, cy + d / 3 - 1, b & 15);
}
static int shutter10(int s, int p, int x, int y, unsigned b)
{
    const int n = s - MM10, side = x == 0 || x == 15;
    if (n >= SPEC10) return n == SPEC10 && p >= 28 && (y > 13 || y < 2) && b >= 0x10 && b <= 0x1F;   /* the special stages: the first one's two, in the floors of pages 28 and 29; $1C-$1F: the lower half of the second in the boss room (it stayed shut: he stuck in it, some died) */
    if (n >= 8 && (k_route[s].door_page < 0 || p < k_route[s].door_page))   /* Wily's castle: $10-$1F, $30-$3F, $50-$57 in a floor, on Wily 3 $50-$53, $C0-$C7, $E0-$E7 at a side too */
        return side ? (b >= 0x10 && b <= 0x1B) || (b >= 0x30 && b <= 0x3F) || (n == 10 && ((b >= 0xC0 && b <= 0xC7) || (b >= 0x50 && b <= 0x53) || (b >= 0xE0 && b <= 0xE7))) :
               (y > 13 || y < 2) && ((b >= 0x10 && b <= 0x1F) || (b >= 0x50 && b <= 0x57));
    if (k_route[s].door_page >= 0 && p >= k_route[s].door_page) return 0;
    if (!n) return p == 9 && x == 15 && y >= 9 && y < 13;   /* Blade Man: into the fort's room */
    if (n == 7 && side && (p == 8 || p == 9 || p == 10)) return b >= 0x30 && b <= 0x3B;
    if (n == 4 && (p == 11 || p == 12)) return y > 13 || !y ? b >= 0x30 && b <= 0x33 : y == 1 && b >= 0x34 && b <= 0x37;
    if (n == 5 && (p == 4 || p == 5 || p == 15 || p == 16)) return y > 13 || !y ? (b >= 0x30 && b <= 0x33) || (b >= 0x50 && b <= 0x53) : y == 1 && ((b >= 0x34 && b <= 0x37) || (b >= 0x54 && b <= 0x57));
    return 0;
}
int mm6x9_alt(int s, int page, int x16, int y16, uint8_t tiles[4], uint8_t *pal)
{
    const Alt9 *a = alt_at(s, page, x16, y16);
    if (a) { memcpy(tiles, a->c.tile, 4); *pal = a->c.pal; return s >= MM7 && a->attr == M9_ICE ? 6 : s >= MM7 && (a->attr & 15) == M9_LADDER ? 7 : s >= MM7 && (a->attr & 15) == M9_LTOP ? 8 : a->group == M10_SW_BELT ? (a->attr & 0x2000 ? 4 : 5) : a->attr & M9_WATER ? 2 : (a->attr & 15) == 4 || a->group == M10_SW_BRIDGE || (s == WILY4_9 && a->attr & 1) || (a->group == M10_SW_GOAL && a->attr & 1) ? 3 : 1; }
    if (!hatch(s, page, x16, y16)) return 0;
    const Cell9 *c = &s_hatch[hatch_no(s)][(y16 > HATCH_Y ? 3 : 0) + x16 - HATCH_X];
    memcpy(tiles, c->tile, 4); *pal = c->pal;
    return 1;
}
int mm6x9_switch(int s, int page, int x16, int y16)
{
    const Alt9 *a = alt_at(s, page, x16, y16);
    if (a) return a->group;
    if (hatch(s, page, x16, y16)) return M9_SW_HATCH;
    if (s == 1 && s_breaks[page][y16] >> x16 & 1) return M9_SW_BREAK;
    return (x16 == 15 && shutter(s, page, y16)) || shutter9w(s, page, x16, y16) || shutter9f(s, page, x16, y16) ? M9_SW_SHUT : 0;
}

/* ---- Magma Man's lava falls (mm6_gimmicks9x.h): their cells' tiles, made here so that they load with the stage's ---- */
static Mm9Lava s_lava[640];
static int s_nlava;
const Mm9Lava *mm6x9_lava(int page, int x16, int y16)
{
    for (int i = 0; i < s_nlava; ++i) if (s_lava[i].page == page && s_lava[i].x == x16 && s_lava[i].y == y16) return &s_lava[i];
    return NULL;
}
static int rgb_dist(uint8_t a, uint8_t b)
{
    unsigned x = mm6_select_nes_rgb(a), y = mm6_select_nes_rgb(b);
    int r = (int)(x >> 16 & 255) - (int)(y >> 16 & 255), g = (int)(x >> 8 & 255) - (int)(y >> 8 & 255), c = (int)(x & 255) - (int)(y & 255);
    return 2 * r * r + 4 * g * g + 3 * c * c;
}
static int lava_tile(int s, const uint8_t px[64], int *full)
{
    uint8_t t[16] = {0};
    for (int i = 0; i < 64; ++i) { t[i >> 3] |= (uint8_t)((px[i] & 1) << (7 - (i & 7))); t[8 + (i >> 3)] |= (uint8_t)((px[i] >> 1) << (7 - (i & 7))); }
    for (int i = 0; i < s_ntiles[s]; ++i) if (!memcmp(s_chr[s] + i * 16, t, 16)) return i;
    if (s_ntiles[s] == 256) { *full = 1; return 0; }
    memcpy(s_chr[s] + s_ntiles[s] * 16, t, 16);
    return s_ntiles[s]++;
}
static void build_lava(int s)
{
    int x, y, full = 0;
    s_nlava = 0;
    for (int n = 0; mm6_en9x_place(s, 0x01050602u, n, &x, &y); ++n)
        for (int p = 0; p < k_route[s].pages; ++p)
            for (int c = (x - 16) >> 4; c <= (x + 15) >> 4; ++c) {
                if (k_route[s].at[p].x != c >> 4 || k_route[s].at[p].y != y / ROOM_PX) continue;
                for (int r = (y % ROOM_PX >> 4) + 1; r < 15; ++r) {
                    if (mm6x9_lava(p, c & 15, r) || s_nlava == (int)(sizeof s_lava / sizeof s_lava[0])) continue;
                    Mm9Lava *l = &s_lava[s_nlava++];
                    const Cell9 *cell = &s_cell[s][p][r][c & 15];
                    const uint8_t *pal = s_pal[s][p], *lp = pal + 4 * MM9_LAVA_ROW;
                    l->page = (int8_t)p; l->x = (int8_t)(c & 15); l->y = (int8_t)r;
                    for (int q = 0; q < 4; ++q) {
                        uint8_t self[64], lava[64];
                        for (int i = 0; i < 64; ++i) {
                            const uint8_t *b = s_chr[s] + cell->tile[q] * 16 + (i >> 3);
                            int v = (b[0] >> (7 - (i & 7)) & 1) | (b[8] >> (7 - (i & 7)) & 1) << 1, at = 0;
                            for (int k = 1; v && k < 4; ++k) if (rgb_dist(pal[cell->pal * 4 + v], lp[k]) < rgb_dist(pal[cell->pal * 4 + v], lp[at])) at = k;
                            self[i] = (uint8_t)at;
                            /* MM9's column is 30 px wide: 8 px of light edge, 14 of red, 8 of edge */
                            int dx = c * 16 + (q & 1) * 8 + (i & 7) - (x - 16);
                            lava[i] = (uint8_t)(dx < 1 || dx > 30 ? at : dx >= 9 && dx <= 22 ? 1 : 3);
                        }
                        l->self[q] = (uint8_t)lava_tile(s, self, &full); l->lava[q] = (uint8_t)lava_tile(s, lava, &full);
                    }
                }
            }
    if (full) fprintf(stderr, "[crossover] MM9 stage %d: no room for all the lava's tiles\n", s + 1);
}

/* ---- Wily 1's lava across the room: its sprites' tiles (set $64) in a BG row of their own, light / orange / red as row 0's
 * light / grey / dark grey, which is the stone */
static Mm9Flow s_flow;
const Mm9Flow *mm6x9_flow(void) { return &s_flow; }
static void build_flow(int s)
{
    static const uint32_t ids[5] = {0x01050600u, 0x01050601u, 0x01050609u, 0x0105060au, 0x0105060bu};
    uint32_t n;
    const uint8_t *f = mm6_en9x_part(1, 0x64, &n);
    int full = 0, x, y;
    if (!f || n < 20 + 16 * 32) return;
    for (int k = 0; k < 20; ++k) {                       /* body, front right / left, back right / left; 4 rows each */
        const int w = k / 4, r = k & 3, flip = w == 1 || w == 3, down = w && r > 1;
        const uint8_t *t = f + 20 + 32 * (!w ? 2 * r : (w < 3 ? 12 : 14) + (down ? 3 - r : r));
        uint8_t p[64];
        for (int i = 0; i < 64; ++i) {
            int c = flip ? 7 - (i & 7) : i & 7, l = down ? 7 - (i >> 3) : i >> 3, v = t[l * 4 + c / 2] >> (c & 1 ? 4 : 0) & 15;
            p[i] = (uint8_t)(v && v < 4 ? 4 - v : 0);
        }
        (!w ? s_flow.body : w < 3 ? s_flow.front[w - 1] : s_flow.back[w - 3])[r] = (uint8_t)lava_tile(s, p, &full);
    }
    for (int i = 0; i < 5; ++i)
        for (int q = 0; mm6_en9x_place(s, ids[i], q, &x, &y); ++q)
            for (int p = 0; p < k_route[s].pages; ++p) {
                if (k_route[s].at[p].x != x >> 8 || k_route[s].at[p].y != y / ROOM_PX) continue;
                uint8_t *c = s_pal[s][p] + 4 * MM9_FLOW_ROW;
                for (int r = 0; r < 15; ++r) for (int b = 0; b < 16; ++b) full |= s_cell[s][p][r][b].pal == MM9_FLOW_ROW;
                c[1] = 0x37; c[2] = 0x27; c[3] = 0x16;
                s_free[s][p] &= (uint8_t)~(1 << MM9_FLOW_ROW);
            }
    if (full) fprintf(stderr, "[crossover] MM9 stage %d: no room for all the lava's tiles or colours\n", s + 1);
}

/* ---- [MM10] Solar Man's flame vents (objects 01050B00-0A, mm6_e10_solar.h): MM10 draws them as sprites, 32 x 24 px each in the
 * floor, the ceiling or a wall; here their pixels go into the map's cells, in the BG colour row that is nearest (the metal's) */
static void vent_cell(int s, int cx, int cy, const uint8_t c[32][32], int x0, int y0, int *full)
{
    for (int p = 0; p < k_route[s].pages; ++p) {
        if (k_route[s].at[p].x != cx >> 4 || k_route[s].at[p].y != cy / ROOM_ROWS) continue;
        Cell9 *cell = &s_cell[s][p][cy % ROOM_ROWS + 1][cx & 15];
        const uint8_t *pal = s_pal[s][p];
        uint8_t want[4][64];
        int best = 0, bd = 0;
        for (int q = 0; q < 4; ++q)
            for (int i = 0; i < 64; ++i) {
                const uint8_t *b = s_chr[s] + cell->tile[q] * 16 + (i >> 3);
                const int v = (b[0] >> (7 - (i & 7)) & 1) | (b[8] >> (7 - (i & 7)) & 1) << 1;
                const int x = cx * 16 + (q & 1) * 8 + (i & 7) - x0, y = cy * 16 + (q >> 1) * 8 + (i >> 3) - y0;
                want[q][i] = x >= 0 && x < 32 && y >= 0 && y < 32 && c[y][x] ? c[y][x] : pal[cell->pal * 4 + v];
            }
        for (int r = 0; r < 4; ++r) {
            int d = 0;
            for (int i = 0; i < 256; ++i) {
                int m = 1 << 30;
                for (int k = 0; k < 4; ++k) { const int e = rgb_dist(want[i >> 6][i & 63], pal[r * 4 + k]); if (e < m) m = e; }
                d += m >> 4;
            }
            if (!r || d < bd) { bd = d; best = r; }
        }
        for (int q = 0; q < 4; ++q) {
            uint8_t t[64];
            for (int i = 0; i < 64; ++i) {
                int at = 0;
                for (int k = 1; k < 4; ++k) if (rgb_dist(want[q][i], pal[best * 4 + k]) < rgb_dist(want[q][i], pal[best * 4 + at])) at = k;
                t[i] = (uint8_t)at;
            }
            cell->tile[q] = (uint8_t)lava_tile(s, t, full);
        }
        cell->pal = (uint8_t)best;
    }
}
static void build_vents(int s)
{
    int full = 0, x, y;
    for (unsigned v = 0; v < 7; ++v)
        for (int n = 0; mm6_en9x_place(s, 0x41050B00u + v, n, &x, &y); ++n)
            for (int k = 0; k < 2; ++k) {
                uint8_t c[32][32];
                int vx, vy, dir;                         /* its middle on the surface */
                mm6_en10x_vent(v, k, x, y, &vx, &vy, &dir);
                const int x0 = dir == 2 ? vx - 24 : dir == 3 ? vx : vx - 16, y0 = dir == 0 ? vy : dir == 1 ? vy - 24 : vy - 16;
                if (!mm6_en10x_vent_picture(dir, c)) return;
                for (int cy = y0 >> 4; cy <= (y0 + (dir < 2 ? 23 : 31)) >> 4; ++cy)
                    for (int cx = x0 >> 4; cx <= (x0 + (dir < 2 ? 31 : 23)) >> 4; ++cx) vent_cell(s, cx, cy, c, x0, y0, &full);
            }
    if (full) fprintf(stderr, "[crossover] MM10 stage %d: no room for all the flame vents' tiles\n", s - MM10 + 1);
}

static uint8_t s_taken9;                                 /* [E9] (bits 8-15: numbers given to groups in this stage) */
static int groups(int s, unsigned q, unsigned none, const uint8_t *pals, unsigned npals, const uint16_t in_pal[NPAL], uint8_t pal9[M4_MAX_PAGES][16][16],
                  const uint16_t used9[M4_MAX_PAGES][16][16], uint8_t slot[NPAL][16], uint16_t colour[NPAL][4], uint8_t source[NPAL][4])
{
    const Route *r = &k_route[s];
    unsigned grp[NPAL] = {0}, ng = 0, canon[16];
    int id[NPAL];
    for (int i = 0; i < 16; ++i) {                       /* (colour numbers of the same colour count as one) */
        canon[i] = (unsigned)i;
        for (int j = 1; j < i && canon[i] == (unsigned)i; ++j) if (be16(pals + 32 * q + 2 * i) == be16(pals + 32 * q + 2 * j)) canon[i] = (unsigned)j;
    }
#define CANON(m) ({ unsigned c_ = 0; for (int i_ = 1; i_ < 16; ++i_) if ((m) >> i_ & 1) c_ |= 1u << canon[i_]; c_; })
    for (int want = 15; want >= 1; --want)               /* the masks with most colours first */
        for (int p = 0; p < r->pages; ++p)
            for (int i = 0; i < 256; ++i) {
                if (pal9[p][i >> 4][i & 15] != q) continue;
                const unsigned m = CANON(used9[p][i >> 4][i & 15] & ~none & 0xFFFEu);
                if (bits(m) != want) continue;
                if (want > 3) return 0;
                unsigned g = 0;
                while (g < ng && bits(grp[g] | m) > 3) ++g;
                if (g == ng) { if (ng == NPAL) return 0; grp[ng++] = 0; }
                grp[g] |= m;
            }
    if (!ng) return 1;
    id[0] = (int)q;
    for (unsigned g = 1; g < ng; ++g) {
        int v = 15;
        while (v >= 8 && (in_pal[v] || (unsigned)v < npals || (s_taken9 >> (v - 8) & 1))) --v;
        if (v < 8)                                       /* [E10] none: one of the file's that this stage does not show */
            for (v = 15; v >= 8 && (in_pal[v] || (s_taken9 >> (v - 8) & 1)); ) --v;
        if (v < 8) return 0;
        id[g] = v; s_taken9 |= (uint8_t)(1u << (v - 8));
    }
    for (unsigned g = 0; g < ng; ++g) {
        const int v = id[g];
        memset(slot[v], 0, 16); memset(colour[v], 0, sizeof colour[0]); memset(source[v], 0xFF, sizeof source[0]);
        for (int i = 1, n = 1; i < 16; ++i)
            if (grp[g] >> i & 1) { colour[v][n] = (uint16_t)be16(pals + 32 * q + 2 * i); source[v][n] = (uint8_t)(q << 4 | (unsigned)i); slot[v][i] = (uint8_t)n++; }
        for (int i = 1; i < 16; ++i) if (canon[i] != (unsigned)i && (grp[g] >> canon[i] & 1)) slot[v][i] = slot[v][canon[i]];
    }
    for (int p = 0; p < r->pages; ++p)
        for (int i = 0; i < 256; ++i) {
            if (pal9[p][i >> 4][i & 15] != q) continue;
            const unsigned m = CANON(used9[p][i >> 4][i & 15] & ~none & 0xFFFEu);
            unsigned g = 0;
            while (g + 1 < ng && (grp[g] | m) != grp[g]) ++g;
            pal9[p][i >> 4][i & 15] = (uint8_t)id[g];
        }
#undef CANON
    return 1;
}
/* [MM10] Special stage 3's bomb blocks (BOMB_LAND 01051500 / 01, class 5 index $15, record $8030AB88; mm6_e10_special.h): 32 x 16 px, 60 of them.
 * The map has a solid black block there ($001) and MM10 draws the object over it (set $6A: frames 0-3 one lying on others, 4-7 one on
 * the ground, a step of the turning every 12 frames). Here they are the background's: blocks added to the stage's file in memory. */
static uint8_t *s_bomb0, *s_bomb1;                       /* sections 0 and 1 with the blocks */
static uint32_t s_bomb0n, s_bomb1n;
static unsigned s_bombblk;                               /* the first of the blocks: variant * 2 + right half; 0 none */
static uint8_t s_bombchr[4][BOMB10_TILES * 16];
static int s_bombtile;
static int bomb10_at(int s, int cx, int cy)              /* the block at a stage cell: variant * 2 + right half, -1 none */
{
    int x, y;
    for (int v = 0; s == MM10 + SPEC10 + 2 && v < 2; ++v)
        for (int i = 0; mm6_en9x_place(s, 0x41051500u + (unsigned)v, i, &x, &y); ++i)
            if (cy == y >> 4 && (cx == (x >> 4) - 1 || cx == x >> 4)) return v * 2 + (cx == x >> 4);
    return -1;
}
static void put16(uint8_t *p, unsigned v) { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)v; }
static void put32(uint8_t *p, uint32_t v) { put16(p, v >> 16); put16(p + 2, v & 0xFFFF); }
static void bomb10_add(const uint8_t **s0, uint32_t *n0, const uint8_t **s1, uint32_t *n1)
{
    enum { NB = 4, NT = BOMB10_TILES };
    static uint8_t c[16][32], pal[32];
    const uint32_t blocks = be32(*s0), attrs = be32(*s0 + 4), rooms = be32(*s0 + 8), tiles = be16(*s1 + 4) * 8u;
    free(s_bomb0); free(s_bomb1); s_bomb0 = s_bomb1 = NULL; s_bombblk = 0;
    if (blocks > attrs || attrs > rooms || rooms > *n0 || 20 + tiles > *n1) return;
    uint8_t *a = malloc(*n0 + NB * 10), *b = malloc(*n1 + NT * 32 + 32);
    int ok = a && b;
    if (ok) {
        const unsigned nb = (attrs - blocks) / 8, nt = tiles / 32, np = (*n1 - 20 - tiles) / 32;
        memcpy(a, *s0, attrs); memcpy(b, *s1, 20 + tiles);
        for (unsigned v = 0; ok && v < 2; ++v) {
            ok = mm6_en10x_bomb_picture(v ? 0 : 4, c, pal);
            for (unsigned h = 0; h < 2; ++h)
                for (unsigned q = 0; q < 4; ++q) {
                    const unsigned t = (v * 2 + h) * 4 + q;
                    uint8_t *to = b + 20 + tiles + t * 32;
                    for (unsigned i = 0; i < 64; ++i) {
                        const uint8_t p = c[(q >> 1) * 8 + i / 8][h * 16 + (q & 1) * 8 + i % 8];
                        to[i / 2] = (uint8_t)(i & 1 ? to[i / 2] | p << 4 : p);
                    }
                    put16(a + attrs + (v * 2 + h) * 8 + q * 2, (nt + t) << 6 | np);
                }
        }
        const uint32_t at = attrs + NB * 8, old = rooms - attrs, room = at + nb * 2 + NB * 2;
        ok = ok && old >= nb * 2 && np < 8;
        if (ok) {
            memcpy(a + at, *s0 + attrs, nb * 2);
            for (unsigned i = 0; i < NB; ++i) memcpy(a + at + (nb + i) * 2, *s0 + attrs + 2, 2);   /* solid as block 1 */
            memcpy(a + room, *s0 + rooms, *n0 - rooms);
            put32(a + 4, at); put32(a + 8, room);
            put16(b + 4, (tiles + NT * 32) / 8);
            memcpy(b + 20 + tiles + NT * 32, *s1 + 20 + tiles, np * 32); memcpy(b + 20 + tiles + NT * 32 + np * 32, pal, 32);
            s_bomb0 = a; s_bomb1 = b; s_bomb0n = room + *n0 - rooms; s_bomb1n = 20 + tiles + NT * 32 + (np + 1) * 32; s_bombblk = nb;
            *s0 = a; *n0 = s_bomb0n; *s1 = b; *n1 = s_bomb1n;
        }
    }
    if (!ok) { free(a); free(b); fprintf(stderr, "[crossover] MM10 special stage 3: no bomb blocks\n"); }
}
/* their tiles get numbers of their own (they turn: the tiles are written anew), and the four steps' pictures */
static int bomb10_tiles(int s, const uint8_t slot[NPAL][16], unsigned pal, int *n)
{
    static uint8_t c[16][32], raw[32];
    int id[BOMB10_TILES];
    s_bombtile = 0;
    if (*n + BOMB10_TILES > 256) return 0;
    for (int step = 0; step < 4; ++step)
        for (int t = 0; t < BOMB10_TILES; ++t) {
            if (!mm6_en10x_bomb_picture((unsigned)(t < 8 ? 7 - step : 3 - step), c, raw)) return 0;   /* (motions 1 and 2) */
            uint8_t *to = s_bombchr[step] + t * 16;
            for (int y = 0; y < 8; ++y) {
                unsigned lo = 0, hi = 0;
                for (int x = 0; x < 8; ++x) { const unsigned v = slot[pal][c[(t >> 1 & 1) * 8 + y][(t >> 2 & 1) * 16 + (t & 1) * 8 + x]]; lo = lo << 1 | (v & 1); hi = hi << 1 | v >> 1; }
                to[y] = (uint8_t)lo; to[y + 8] = (uint8_t)hi;
            }
        }
    for (int t = 0; t < BOMB10_TILES; ++t) { id[t] = *n + t; memcpy(s_chr[s] + id[t] * 16, s_bombchr[0] + t * 16, 16); }
    s_bombtile = *n; *n += BOMB10_TILES;
    return 1;
}
const uint8_t *mm6x10_bomb_tiles(int frame, int *first) { *first = s_bombtile; return s_bombtile ? s_bombchr[frame & 3] : NULL; }
#include "mm6_stage7.h"                                 /* [MM7] */
static int build_stage(int s)
{
    if (s >= MM7) return build_stage7(s);
    const Route *r = &k_route[s];
    uint32_t n0, n1, n6;
    const uint8_t *s0 = section(s, 0, &n0), *s1 = section(s, 1, &n1), *s6 = section(s, 6, &n6);
    if (!s0 || !s1 || !s6 || n0 < 12 || n1 < 20 || n6 < 8 || !build_layout(s)) return nofit(s, __LINE__);
    if (s == MM10 + SPEC10 + 2) bomb10_add(&s0, &n0, &s1, &n1);
    uint32_t blocks = be32(s0), attrs = be32(s0 + 4), rooms = be32(s0 + 8), tiles = be16(s1 + 4) * 8u, g0 = be32(s6);
    if (blocks > attrs || attrs > rooms || rooms > n0 || 20 + tiles > n1 || g0 + 4 > n6) return nofit(s, __LINE__);
    const uint32_t nblock = (attrs - blocks) / 8 < (rooms - attrs) / 2 ? (attrs - blocks) / 8 : (rooms - attrs) / 2;
    const uint32_t nroom = (n0 - rooms) / (16 * ROOM_ROWS * 2);
    const uint8_t *grid = s6 + g0 + 4;
    const unsigned stride = s6[g0], w = s6[g0 + 2], h = s6[g0 + 3];
    if (w > stride || g0 + 4 + stride * h > n6) return nofit(s, __LINE__);

    memset(s_chr[s], 0, sizeof s_chr[s]);
    s_taken9 = 0;
    int ntiles = 1;
    uint16_t need[M4_MAX_PAGES] = {0};
    static uint8_t pal9[M4_MAX_PAGES][16][16];
    static uint32_t block9[M4_MAX_PAGES][16][16];
    static uint16_t used9[M4_MAX_PAGES][16][16];        /* the colours each cell uses, bit 0 = backdrop */
    const uint8_t *pals = s1 + 20 + tiles;
    const unsigned npals = (n1 - 20 - tiles) / 32;
    uint16_t in_pal[NPAL] = {0};
    int baked[64][2], nbaked = 0;
    if (s == 1) memset(s_breaks, 0, sizeof s_breaks);
    while (nbaked < 64 && mm6_en9x_place(s, 0x01051100u, nbaked, &baked[nbaked][0], &baked[nbaked][1])) ++nbaked;
    unsigned floor10[2][16] = {{0}};                     /* [MM10] Wily 3's shafts: what is under the first floor */
    for (int p = 0; p < r->pages; ++p) {
        if (r->at[p].x >= w || r->at[p].y >= h) return nofit(s, __LINE__);
        int above = 0;
        for (int o = 0; o < r->pages; ++o) above |= (s_near[s][p] >> o & 1) && r->at[o].x == r->at[p].x && r->at[o].y + 1 == r->at[p].y;
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                int gy = r->at[p].y, ry = y - 1, first10 = -1;
                if (ry < 0) { ry = 0; if (above) { --gy; ry = ROOM_ROWS - 1; } }
                if (ry >= ROOM_ROWS) ry = ROOM_ROWS - 1;
                if (s == 4 && p == 11 && y == 0) ry = 5;   /* Jewel Man's mini-boss room: one row of rocks, not one and a half (F9 reports 152729, 152749) */
                uint32_t room = grid[(unsigned)gy * stride + r->at[p].x];
                if (room >= nroom) return nofit(s, __LINE__);
                uint32_t b = be16(s0 + rooms + room * (16 * ROOM_ROWS * 2) + (uint32_t)(ry * 16 + x) * 2);
                /* Hornet Man: blocks that MM9 places as objects, and writes into the map when they come into view */
                for (int n = 0; n < nbaked; ++n)
                    if (baked[n][0] >> 4 == r->at[p].x * 16 + x && baked[n][1] >> 4 == gy * ROOM_ROWS + ry && b < nblock && be16(s0 + attrs + b * 2) != 0x31) { b = 0x150; s_breaks[p][y] |= (uint16_t)(1u << x); }
                if (s == MM10 + 7 && (b == 0xB2 || b == 0xB3)) b -= 2;
                if (s >= MM10 + 8) { const unsigned w = cblock10_whole(s, r->at[p].x * 16 + x, gy * ROOM_ROWS + ry); if (w) b = w; }
                if (s == MM10 && cblock10(b)) b = cblock10(b);   /* [MM10] the blocks MM10 writes into the map as they come into view */
                for (int n = 0, v, X, Y; ICE10_STAGE(s) && ice10_place(s, n, &v, &X, &Y); ++n) {   /* [MM10] (all of them: three are objects only) */
                    const int dx = r->at[p].x * 16 + x - X, dy = gy * ROOM_ROWS + ry - Y;
                    if (dx >= 0 && dx < 2 && dy >= 0 && dy < 2) b = ice10_block(s) + (unsigned)(dy * 2 + dx);
                }
                if (y == ROOM_ROWS && mm6x10_lift(s, p, &first10, NULL) >= 0 && p == first10) { floor10[p > 20][x] = b; b = 0x98u - (unsigned)(x & 7); }
                if (s == MM10 + 10 && p == 35 && y == 12 && 0x318C >> x & 1) b = 0x261;   /* [MM10] the Block Devil's blocks in the floor (the map has the holes) */
                if (hatch(s, p - 1, x, y + HATCH_Y + 1) && !y) b = hatch_open(s) + 3u + (unsigned)(x - HATCH_X);
                { const int v = bomb10_at(s, r->at[p].x * 16 + x, gy * ROOM_ROWS + ry); if (v >= 0 && s_bombblk) b = s_bombblk + (unsigned)v; }
                if (b >= nblock) return nofit(s, __LINE__);
                Cell9 *c = &s_cell[s][p][y][x];
                c->attr = (uint16_t)be16(s0 + attrs + b * 2);
                /* the half of a boss shutter on the far side of the page edge: MM6's door is one cell wide */
                if (x == 0 && ((r->door_page >= 0 && p > r->door_page && y >= r->door_row && y < r->door_row + 4) || (p && shutter(s, p - 1, y)))) c->attr &= M9_WATER;
                /* [E9] an arena's shutters (GATE_L_BOSS, columns 15 | 0 between its rooms): open in the rows both rooms are open
                 * beside them, columns 14 and 1 (mm6_end9.c keeps him in the fight) */
                if (is_arena(s) && ((x == 15 && p < 2) || (x == 0 && p > 0))) {
                    const int lp = x ? p : p - 1;           /* the room left of the shutter */
                    const uint32_t lroom = grid[(unsigned)r->at[lp].y * stride + r->at[lp].x], rroom = grid[(unsigned)r->at[lp + 1].y * stride + r->at[lp + 1].x];
                    const uint32_t li = lroom < nroom ? be16(s0 + rooms + lroom * (16 * ROOM_ROWS * 2) + (uint32_t)(ry * 16 + 14) * 2) : nblock;
                    const uint32_t ri = rroom < nroom ? be16(s0 + rooms + rroom * (16 * ROOM_ROWS * 2) + (uint32_t)(ry * 16 + 1) * 2) : nblock;
                    if (li < nblock && ri < nblock && !(be16(s0 + attrs + li * 2) & 1) && !(be16(s0 + attrs + ri * 2) & 1)) c->attr &= M9_WATER;
                }
                /* [MM10] a mini-boss's shutters (blocks $10-$1B at a side, $30-$3B on Solar Man's stage; $30-$37, $50-$53 in a floor): but for
                 * the boss doors: switch cells, mm6_e10_mini.h opens them */
                if (s >= MM10 && shutter10(s, p, x, y, b)) { if (s != MM10 + 11) add_alt_at(s, p, x, y, M9_SW_SHUT, 0); else c->attr &= M9_WATER; }   /* (Wily 4 has none that move) */
                block9[p][y][x] = b;
                used9[p][y][x] = 0;
                int pal = -1;
                unsigned before = 0;
                for (int q = 0; q < 4; ++q) {
                    unsigned v = be16(s0 + blocks + b * 8 + (unsigned)q * 2), t = v >> 6;
                    if (t * 32 + 32 > tiles) return nofit(s, __LINE__);
                    unsigned m = 0;
                    for (int i = 0; i < 32; ++i) { uint8_t two = s1[20 + t * 32 + (unsigned)i]; m |= 1u << (two >> 4) | 1u << (two & 15); }
                    if (!(m >> 1)) continue;            /* blank: any palette */
                    used9[p][y][x] |= (uint16_t)m;
                    const unsigned np = v & 15;           /* one palette per 16x16 (true of every MM9 stage) */
                    if (pal >= 0 && pal != (int)np) {     /* [MM10] (Wily 2 has cells whose second palette's colours are the first's too) */
                        int same[2] = {(unsigned)pal < npals && np < npals, (unsigned)pal < npals && np < npals};   /* this quarter's colours, those before it */
                        for (int i = 1; i < 16; ++i)
                            for (int k = 0; k < 2; ++k) if ((k ? before : m) >> i & 1) same[k] &= be16(pals + 32 * (unsigned)pal + 2 * i) == be16(pals + 32 * np + 2 * i);
                        if (!same[0] && !same[1]) return nofit(s, __LINE__);
                        if (same[0]) { before |= m; continue; }
                    }
                    before |= m;
                    pal = (int)np;
                }
                pal9[p][y][x] = (uint8_t)(pal < 0 ? 0xFF : pal);
                if (pal >= 0) in_pal[pal] |= used9[p][y][x];
            }
    }
    if (s == 8 || s == 9 || (s >= END9 && s < END9 + MM6X_END9_STAGES)) {               /* the castle's cells that change; [E9] Endless Attack's breakable blocks too */
        int x, y;
        for (int i = 0; mm6_en9x_place(s, 0x01050100u, i, &x, &y); ++i)
            for (int p = 0; p < r->pages; ++p)
                if (r->at[p].x == x >> 8 && r->at[p].y == y / ROOM_PX)
                    for (unsigned q = 0; q < 4; ++q) add_alt(s, (x >> 4) + (int)(q & 1), (y >> 4) + (int)(q >> 1), M9_SW_BLOCK, block9[p][y % ROOM_PX / 16 + 1][x >> 4 & 15] + 4 + q);
        for (unsigned q = 0; s == 8 && q < 8; ++q)        /* the wall the totems of Wily 1 come through (12, 1); only its picture is used: mm6_castleboss9x.h */
            add_alt(s, 12 * 16 + 15, ROOM_ROWS + 1 + (int)(q / 2 * 3 + (q & 1)), M9_SW_WALL, 0xC2 + q / 2 * 4 + (q & 1));
        for (unsigned i = 0; s == 9 && i < sizeof k_paint / sizeof k_paint[0]; ++i)
            for (unsigned q = 0; q < k_paint[i].n; ++q) add_alt(s, k_paint[i].x + (int)q, k_paint[i].y, M9_SW_PAINT, k_paint[i].block + q);
    }
    for (int c = 0; s == 1 && c < r->pages * 256; ++c) {  /* Hornet Man's eight party horns: $xD0-$xD7 without the floor, $xD8-$xDA with it, and $10 on for each */
        const uint32_t b = block9[c >> 8][c >> 4 & 15][c & 15];
        if (b >= 0xD0 && b < 0x150 && (b & 15) >= 8 && (b & 15) <= 10) add_alt_at(s, c >> 8, c & 15, c >> 4 & 15, M9_SW_HORN, b - 8);
    }
    for (unsigned q = 0; s == WILY4_9 && q < 8; ++q)
        add_alt_at(s, MM6_WILY9H_HUB, TUBE_X + (int)(q & 1), TUBE_Y + (int)(q >> 1), M9_SW_TUBE, 0x30 + (q >> 1) * 16 + (q & 1));
    for (int k = 0; k < 9; ++k)                          /* [MM10] ... and their cells broken, as the map has them */
        for (int j = 0, x, y; cblock10_in(s, k) && mm6_en9x_place(s, 0x42050F00u + (unsigned)k, j, &x, &y); ++j)
            for (int q = 0, wide = cblock10_wide(k) ? 2 : 1; q < 2 * wide; ++q)
                add_alt(s, (x >> 4) + q % wide, (y >> 4) + q / wide, 0x10 + (k + j) % 4, cblock10_broken(k, q));   /* (0x10 on: mm6_crossover.c's SW_CRASH) */
    int mx, my;                                          /* [MM10] the pits Commando Man's mines (01020900) blow: 3 x 5 cells, blocks $30-$3E */
    for (int i = 0; s == MM10 + 3 && mm6_en9x_place(s, 0x41020900u, i, &mx, &my); ++i)
        for (int q = 0; q < 15; ++q) add_alt(s, (mx >> 4) - 1 + q % 3, (my >> 4) + q / 3, M9_SW_PIT, 0x30 + (unsigned)q);
    for (int k = 0; s == MM10 + 5 && k < 4; ++k)         /* [MM10] Strike Man: a locker shot open stays empty (block $A8 in the wet rooms, $277) */
        for (int n = 0, x, y; mm6_en9x_place(s, 0x41021D00u + (unsigned)k, n, &x, &y); ++n)
            add_alt(s, x >> 4, y >> 4, M9_SW_BLOCK, x >> 8 == 5 ? 0xA8 : 0x277);
    for (int n = 0, v, x, y; ICE10_STAGE(s) && ice10_place(s, n, &v, &x, &y); ++n)   /* [MM10] the ice blocks broken, and (once, in a row nothing shows) cracked */
        for (unsigned q = 0; q < 4; ++q) {
            add_alt(s, x + (int)(q & 1), y + (int)(q >> 1), M10_SW_ICE, s == MM10 + 2 ? ice10_broken(v, q) : 0x208);
            if (n) continue;
            add_alt(s, x + (int)(q & 1), y, 0, ice10_block(s) + 4 + q);
            s_alt[s_nalt - 1].y = 15; s_alt[s_nalt - 1].x = (uint8_t)q;
        }
    for (int v = 0; s == MM10 + SPEC10 + 2 && s_bombblk && v < 2; ++v)   /* [MM10] ... a bomb block's hole */
        for (int n = 0, x, y; mm6_en9x_place(s, 0x41051500u + (unsigned)v, n, &x, &y); ++n)
            for (int q = 0; q < 2; ++q) add_alt(s, (x >> 4) - 1 + q, y >> 4, M10_SW_ICE, 0);
    for (int x = 0; s == MM10 + 10 && x < 16; ++x) if (0x318C >> x & 1) add_alt(s, 16 * 16 + x, 4 * ROOM_ROWS + 11, M10_SW_BLOCKS, 0);   /* [MM10] the Block Devil's */
    for (int q = 0; s == MM10 + 8 && q < 16; ++q) {      /* [MM10] Wily 1: the floor under the second Weapons Archive, gone ($80110628) */
        add_alt(s, 8 * 16 + 6 + q % 4, 9 * ROOM_ROWS + (q < 4 ? 12 : 13), M10_SW_ARCHIVE, 0);
        if (q >= 8 && s_nalt) s_alt[s_nalt - 1].y = 15;  /* (the row again, under the page and over the next) */
        if (q >= 12 && s_nalt) { s_alt[s_nalt - 1].page = 31; s_alt[s_nalt - 1].y = 0; }
    }
    for (int p = 0; s == MM10 + 9 && p < r->pages; ++p)  /* [MM10] Wily 2's belts ($10C-$10E left, $11C-$11E right), turned round */
        for (int i = 16; i < 240; ++i) {
            const unsigned b = block9[p][i >> 4][i & 15];
            if ((b & ~0x10u) >= 0x10C && (b & ~0x10u) <= 0x10E) add_alt(s, r->at[p].x * 16 + (i & 15), r->at[p].y * ROOM_ROWS + (i >> 4) - 1, M10_SW_BELT, b ^ 0x10);
        }
    for (int n = 0; s == MM10 + 10 && n < 2; ++n) {      /* [MM10] Wily 3's shafts */
        const int cx = n ? 13 * 16 : 4 * 16, cy = n ? 8 * ROOM_ROWS : 14 * ROOM_ROWS;
        for (int q = 0; q < 16; ++q) add_alt(s, cx + q, cy + 13, M10_SW_LIFTFLOOR, floor10[n][q]);
        for (int q = 0; q < (n ? 7 : 10); ++q) add_alt(s, cx + (n ? 9 : 6) + q, (n ? 1 : 8) * ROOM_ROWS + (n && q >= 4 ? 6 : 9), M10_SW_BRIDGE, (n ? 0xB6u : 0x99u) - (unsigned)q);
    }
    for (const Mm10Cyber *c = mm6x10_cyber(s, 0); c; c = mm6x10_cyber(s, (int)(c - mm6x10_cyber(s, 0)) + 1))   /* [MM10] the blocks that vanish */
        for (int x = c->x0; x < c->x1; ++x) cyber_fill((const uint32_t (*)[16][16])block9, s, c->set, x, c->y, 0);
    if (s > MM10) mini_cells10(s);
    for (int i = 0; i < s_nalt; ++i) {
        Alt9 *a = &s_alt[i];
        if (a->s != s) continue;
        if (a->block >= nblock) return nofit(s, __LINE__);
        a->attr = (uint16_t)be16(s0 + attrs + a->block * 2u); a->pal9 = 0xFF;
        for (unsigned q = 0; q < 4; ++q) {
            unsigned v = be16(s0 + blocks + a->block * 8u + q * 2), m = 0;
            if ((v >> 6) * 32 + 32 > tiles) return nofit(s, __LINE__);
            for (unsigned b = 0; b < 32; ++b) { uint8_t two = s1[20 + (v >> 6) * 32 + b]; m |= 1u << (two >> 4) | 1u << (two & 15); }
            if (!(m >> 1)) continue;
            a->pal9 = (uint8_t)(v & 15); in_pal[v & 15] |= (uint16_t)m; need[a->page] |= (uint16_t)(1u << (v & 15));
        }
    }
    /* Colours. A tile's are 0 (the backdrop) and 1-3, but Magma's and Tornado's palettes have a fourth: a colour that
     * looks like the backdrop becomes 0, and what still does not fit in one palette goes to a second one (q + 8). */
    uint8_t slot[NPAL][16];
    uint16_t colour[NPAL][4];
    uint8_t source[NPAL][4];                            /* the same colours' places in the file: palette << 4 | colour */
    memset(source, 0xFF, sizeof source);
    memset(slot, 0, sizeof slot); memset(colour, 0, sizeof colour);
    for (unsigned q = 0; q < NPAL; ++q)                  /* (first, all: a palette's second half, q + 8, is filled in while q's turn) */
        for (int i = 1; i < 4; ++i) { slot[q][i] = (uint8_t)i; colour[q][i] = q < npals ? (uint16_t)be16(pals + 32 * q + 2 * i) : 0; source[q][i] = (uint8_t)(q << 4 | (unsigned)i); }
    for (unsigned q = 0; q < NPAL; ++q) {
        if (!in_pal[q]) continue;
        if (q >= npals) return nofit(s, __LINE__);
        if (!(in_pal[q] >> 4)) continue;
        unsigned none = 1, set[2] = {0, 0};
        for (int i = 1; i < 16; ++i) if (be16(pals + 32 * q + 2 * i) == be16(pals)) none |= 1u << i;
        for (int p = 0; p < r->pages; ++p)
            for (int i = 0; i < 256; ++i) {
                if (pal9[p][i >> 4][i & 15] != q) continue;
                unsigned m = used9[p][i >> 4][i & 15] & ~none;
                set[m >> 4 ? 1 : 0] |= m;
            }
        int two = bits(set[0] | set[1]) > 3;
        if (!two) { set[0] |= set[1]; set[1] = 0; }
        if (bits(set[0]) > 3 || bits(set[1]) > 3 || (two && (q >= 8 || in_pal[q + 8] || (s_taken9 >> q & 1)))) {
            /* [E9] Endless Attack's palettes hold up to five themes' colours: the cells go into groups of at most three colours, the first
             * keeps q, the others take free numbers from 15 down (not those of the file's palettes or of their second halves, q + 8) */
            if (!groups(s, q, none, pals, npals, in_pal, pal9, used9, slot, colour, source)) return nofit(s, __LINE__);
            continue;
        }
        if (two) s_taken9 |= (uint8_t)(1u << q);
        for (int k = 0; k <= two; ++k) {
            memset(slot[q + 8u * (unsigned)k], 0, 16); memset(colour[q + 8u * (unsigned)k], 0, sizeof colour[0]); memset(source[q + 8u * (unsigned)k], 0xFF, sizeof source[0]);
            for (int i = 1, n = 1; i < 16; ++i) if (set[k] >> i & 1) { colour[q + 8u * (unsigned)k][n] = (uint16_t)be16(pals + 32 * q + 2 * i); source[q + 8u * (unsigned)k][n] = (uint8_t)(q << 4 | (unsigned)i); slot[q + 8u * (unsigned)k][i] = (uint8_t)n++; }
        }
        for (int p = 0; two && p < r->pages; ++p)
            for (int i = 0; i < 256; ++i)
                if (pal9[p][i >> 4][i & 15] == q && (used9[p][i >> 4][i & 15] & ~none) >> 4) pal9[p][i >> 4][i & 15] = (uint8_t)(q + 8);
    }
    int bombs = -1;
    if (s == MM10 + SPEC10 + 2 && s_bombblk) { bombs = ntiles; if (!bomb10_tiles(s, slot, npals - 1, &ntiles)) return nofit(s, __LINE__); }
    for (int p = 0; p < r->pages; ++p)
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                int pal = pal9[p][y][x];
                for (int q = 0; q < 4; ++q) {
                    unsigned v = be16(s0 + blocks + block9[p][y][x] * 8 + (unsigned)q * 2);
                    int id = pal == 0xFF ? 0 : add_tile(s, s1 + 20 + (v >> 6) * 32, v & 0x30, slot[pal], &ntiles);
                    if (id < 0) return nofit(s, __LINE__);
                    s_cell[s][p][y][x].tile[q] = (uint8_t)id;
                }
                if (bombs >= 0 && block9[p][y][x] >= s_bombblk && block9[p][y][x] < s_bombblk + 4)
                    for (int q = 0; q < 4; ++q) s_cell[s][p][y][x].tile[q] = (uint8_t)(bombs + (int)(block9[p][y][x] - s_bombblk) * 4 + q);
                if (pal != 0xFF && y < 15) need[p] |= (uint16_t)(1u << pal);
            }
    uint8_t hpal[6];
    for (unsigned i = 0; hatch_page(s) >= 0 && i < 6; ++i) {
        if (hatch_open(s) + i >= nblock) return nofit(s, __LINE__);
        hpal[i] = 0;
        for (unsigned q = 0; q < 4; ++q) {
            unsigned v = be16(s0 + blocks + (hatch_open(s) + i) * 8 + q * 2);
            if (v >> 6) hpal[i] = (uint8_t)(v & 15);    /* (palettes of three colours: no second one) */
            int id = v >> 6 ? add_tile(s, s1 + 20 + (v >> 6) * 32, v & 0x30, slot[v & 15], &ntiles) : 0;
            if (id < 0) return nofit(s, __LINE__);
            s_hatch[hatch_no(s)][i].tile[q] = (uint8_t)id;
        }
    }
    for (int i = 0; i < s_nalt; ++i)
        for (unsigned q = 0; s_alt[i].s == s && s_alt[i].pal9 != 0xFF && q < 4; ++q) {
            unsigned v = be16(s0 + blocks + s_alt[i].block * 8u + q * 2);
            int id = add_tile(s, s1 + 20 + (v >> 6) * 32, v & 0x30, slot[v & 15], &ntiles);
            if (id < 0) return nofit(s, __LINE__);
            s_alt[i].c.tile[q] = (uint8_t)id;
        }
    for (int k = 0; mm6x10_cyber(s, 0) && k < 8; ++k) {       /* [MM10] ... blink white (blocks $100, $F0), in any row: white is colour 3 of both */
        const unsigned v = be16(s0 + blocks + (k < 4 ? 0x100u : 0xF0u) * 8u + (unsigned)(k & 3) * 2);
        const int id = (v >> 6) * 32 + 32 > tiles ? -1 : add_tile(s, s1 + 20 + (v >> 6) * 32, v & 0x30, slot[v & 15], &ntiles);
        if (id < 0) return nofit(s, __LINE__);
        s_cyflash[s != MM10 + 4][k >> 2][k & 3] = (uint8_t)id;
    }
    s_ntiles[s] = ntiles;
    int8_t row[M4_MAX_PAGES][NPAL];
    build_cycles(s);
    if (!fit_palettes(s, need, pal9, used9, colour, source, row)) return nofit(s, __LINE__);
    build_palettes(s, npals ? be16(pals) : 0, need, colour, source, row);
    if (getenv("MM6X_DEBUG")) list_cycles(s);
    for (int p = 0; p < r->pages; ++p)
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                int q = pal9[p][y][x];
                s_cell[s][p][y][x].pal = (uint8_t)(q == 0xFF || row[p][q] < 0 ? 0 : row[p][q]);
            }
    for (int i = 0; hatch_page(s) >= 0 && i < 6; ++i) s_hatch[hatch_no(s)][i].pal = (uint8_t)(row[hatch_page(s)][hpal[i]] < 0 ? 0 : row[hatch_page(s)][hpal[i]]);
    for (int i = 0; i < s_nalt; ++i)
        if (s_alt[i].s == s && s_alt[i].pal9 != 0xFF) {
            int q = row[s_alt[i].page][s_alt[i].pal9];
            if (q < 0) fprintf(stderr, "[crossover] MM9 stage %d page %d: no colours for a cell that changes\n", s + 1, s_alt[i].page);
            s_alt[i].c.pal = (uint8_t)(q < 0 ? 0 : q);
        }
    if (s == 0) { build_lava(s); ntiles = s_ntiles[s]; }
    if (s == 8) { build_flow(s); ntiles = s_ntiles[s]; }
    if (s == MM10 + 7 || IS_END10(s)) { build_vents(s); ntiles = s_ntiles[s]; }
    if (s == 9) s_free[s][25] |= 1;                      /* (the shark's first room: the corridor beside it is out of view then) */
    if (getenv("MM6X_LAYOUT")) {                        /* QA: the page / object plan */
        const M4Layout *L = &s_lay[s];
        fprintf(stderr, "[crossover] MM9 stage %d: %d pages, %d tiles, door page %d, checkpoints %d %d", s + 1, L->pages, ntiles, L->door_page, L->cp_start[0], L->cp_start[1]);
        for (int p = 0; p < L->pages; ++p) {
            fprintf(stderr, "\n  page %d (%d,%d) section %d:", p, r->at[p].x, r->at[p].y, L->section[p]);
            for (int i = 0; i < 16; ++i) fprintf(stderr, " %02X", s_pal[s][p][i]);
            fprintf(stderr, "  rows");
            for (int q = 0; q < NPAL; ++q) if (row[p][q] >= 0) fprintf(stderr, " %d->%d", q, row[p][q]);
        }
        for (int i = 0; i < L->nobj; ++i) {
            const M4Obj *o = &L->obj[i];
            fprintf(stderr, "\n  obj p%d x%02X fl%d door%d:", o->page, o->x, o->flags, o->door);
            for (int e = 0; e < o->n; ++e) fprintf(stderr, " k%d", o->kind[e]);
        }
        fprintf(stderr, "\n");
    }
    return 1;
}
static const char *const k_front_hook[5] = {"mm6.mm9.front0", "mm6.mm9.front1", "mm6.mm9.front2", "mm6.mm9.front3", "mm6.mm9.palette"};
int mm6x9_build(void)
{
    int any = 0;
    s_nalt = 0;
    for (int s = 0; s < NST; ++s) {
        s_have[s] = (uint8_t)(mm6_crossover_has_mm9(s) && build_stage(s));
        if (mm6_crossover_has_mm9(s) && !s_have[s]) fprintf(stderr, "[crossover] MM%d stage %d: layout does not fit MM6\n", s >= MM7 ? 7 : s >= MM10 ? 10 : 9, s >= MM7 ? s - MM7 + 1 : s >= MM10 ? s - MM10 + 1 : s + 1);
        any |= s_have[s];
    }
    for (int i = 0; i < 5; ++i) nes_mod_set_function_hook_enabled(k_front_hook[i], any);
    return any;
}

/* MM6's first floor test of the teleport (3F:E092, feet + $0B): in the cell above the spawn's floor on the pages
 * MM9 spawns on, else (QA jumps) above the first floor or ladder top at or below Y $70, then from the top */
uint8_t mm6x9_beam_y(int s, int page, int (*solid_top)(int s, int page, int x16, int y16))
{
    if (page && s >= MM10 + 8 && qa_beam(0)) return (uint8_t)qa_beam(1);
    if (s < 0 || s >= NST || !s_have[s]) return 0x70;
    const Route *r = &k_route[s];
    const int col = s == 10 && page == r->cp[1] ? 5 : !page && r->col ? r->col : page && page == r->cp[0] && r->cpx[0] ? r->cpx[0] : page && page == r->cp[1] && r->cpx[1] ? r->cpx[1] : 8;   /* Wily 3's second restart is beside the shutter, at x $50; [E9] MM9's start */
    int from = page == 0 ? r->spawn_row[0] : page == r->cp[0] ? r->spawn_row[1] : page == r->cp[1] ? r->spawn_row[2] : page && page == r->cp3 ? r->row3 : 7;
    for (int pass = 0; pass < 2; ++pass, from = 1)
        for (int y16 = from; y16 < 15; ++y16)
            if ((solid_top(s, page, col, y16) && !solid_top(s, page, col, y16 - 1)) || mm6x9_cell(s, page, col, y16, NULL, NULL) == M9_LTOP) {
                int y = y16 * 16 - 0x0B - 15;
                return (uint8_t)(y < 0x20 ? 0x20 : y);
            }
    return 0x70;
}

/* ---- moving colours: the clocks ------------------------------------------------- */
static const uint8_t k_depth[M4_MAX_PAGES] = {0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 3, 3, 3, 3, 2, 1};
/* Tornado Man's skies ($802778A4; 5-5-5): clear, two steps to night, night, storm. A change goes through those between. */
enum { SKY_CLEAR = 0, SKY_NIGHT = 3, SKY_STORM = 4, SKY_STEP = 16 };
static const uint16_t k_sky[5] = {0x01DD, 0x2013, 0x0CEB, 0x0000, 0x0CEB};
static struct { uint16_t t, lights_t; uint8_t stage, page, lights, sky, sky_t, pad; } A = {.stage = 0xFF};
static unsigned t7(void) { return A.t; }                /* [MM7] */

/* the frame of sequence q at time t; *over = it has come to its end and stays */
static int cycle_frame(const Cycle *c, int q, unsigned t, int *over)
{
    const uint8_t *p = c->seq + 2 * q;
    unsigned all = 0;
    int f = 0;
    *over = 0;
    if (p + 2 > c->end) return 0;
    const uint8_t *p0 = c->seq + be16(p);
    for (p = p0; p + 2 <= c->end && p[1] < 0x80; p += 2) all += p[1];
    if (p == p0 || !all) return 0;
    int loops = p + 2 <= c->end && p[1] == 0xFE;
    if (loops) t %= all;
    else if (t >= all) { *over = 1; return p[-2]; }
    for (p = p0; t >= p[1]; p += 2) t -= p[1];
    f = p[0];
    return f;
}
static int sky_of(int page) { return page < 11 ? SKY_CLEAR : page < 16 ? SKY_NIGHT : SKY_STORM; }
static int dark(int page) { const RoomAt r = k_route[6].at[page]; return r.x >= 9 && r.x <= 18 && r.y == 3; }
/* a frame of the stage's clocks */
static void cycles_step(int s, int page)
{
    const int jump = A.stage != s || abs(page - A.page) > 1;
    if (A.stage != s) { A.t = 0; if (s == MM10 + 11) A.lights = 0; }
    A.stage = (uint8_t)s; A.page = (uint8_t)page;
    ++A.t;
    if (s == 3) {
        const int to = sky_of(page);
        if (jump || A.sky > SKY_STORM) { A.sky = (uint8_t)to; A.sky_t = 0; }
        else if (A.sky != to && ++A.sky_t >= SKY_STEP) { A.sky = (uint8_t)(A.sky + (to > A.sky ? 1 : -1)); A.sky_t = 0; }
    }
    if (s == 6) {
        const int out = dark(page);
        int over = 0;
        if (jump) { A.lights = (uint8_t)out; A.lights_t = 0; }
        if (A.lights_t < 0xFFFF) ++A.lights_t;
        if (A.lights < 2) { if (A.lights != out) { A.lights = out ? FADE_OUT : FADE_IN; A.lights_t = 0; } }
        else {
            for (int i = 0; i < NCYCLE && !over; ++i) if (k_cycle[i].kind == CY_LIGHTS && s_cycle[i].ok) { cycle_frame(&s_cycle[i], A.lights, A.lights_t, &over); break; }
            if (over) { A.lights = A.lights == FADE_OUT; A.lights_t = 0; }
        }
    }
    if (s == MM10 + 11) {                       /* lights: he came from the room below; lights_t: since then (page 0 for some frames in between) */
        if (page == W4_LIGHTS - 1) { A.lights = 1; A.lights_t = 0; }
        else if (page >= W4_LIGHTS && !A.lights) A.lights_t = W4_LIT;
        else if (page >= W4_LIGHTS && A.lights_t < W4_LIT) ++A.lights_t;
    }
}
/* the frame of cycle n on this page now; -1: the page's own colours */
static int cycle_now(int n, int page)
{
    const Cycle *c = &s_cycle[n];
    int over;
    switch (k_cycle[n].kind) {
    case CY_DEPTH: return k_depth[page];
    case CY_STORM: return cycle_frame(c, A.sky == SKY_CLEAR || A.sky == 1 ? 0 : A.sky == SKY_STORM ? 1 : 2, A.t, &over);
    case CY_LIGHTS: return cycle_frame(c, A.lights, A.lights_t, &over);
    case CY_ZONE: return cycle_frame(c, page < 24 ? k_zone[page] : 0, A.t, &over);
    case CY_ARCHIVE: return mm6_c10_archive_light(page);
    case CY_WAKE: return page == W4_LIGHTS || page == W4_AFTER ? cycle_frame(c, 0, A.lights_t, &over) : -1;
    case CY_EIGHT: return page != W4_LIGHTS && page != W4_AFTER ? -1 : A.lights_t <= W4_DARK ? cycle_frame(c, 1, A.lights_t, &over) : cycle_frame(c, 0, A.t, &over);
    default: return cycle_frame(c, 0, A.t, &over);
    }
}
/* the 16 BG colours of the page now */
static void page_colours(int s, int page, uint8_t out[16])
{
    memcpy(out, s_pal[s][page], 16);
    if (s >= MM7) { colours7(s, page, out); return; }    /* [MM7] */
    if (s == 3) for (int i = 0; i < 16; i += 4) out[i] = bg_color((unsigned)k_sky[A.sky] << 1);
    for (int n = 0; n < NCYCLE; ++n) {
        const Cycle *c = &s_cycle[n];
        if (k_cycle[n].stage != cycle_stage(s) || !c->ok) continue;
        const int f = cycle_now(n, page);
        if (f < 0 || f >= c->frames) continue;
        for (int i = 0; i < 16; ++i) {
            const int src = s_src[s][page][i];
            if (in_cycle(n, src)) out[i] = bg_color(cycle_colour(n, f, src));
        }
    }
}
/* [MM7] the colours of a page of crossover stage k; which of its four rows it uses, -1: not one of MM7's. A wide picture shows the pages beside the camera's in
 * their own (mm6_world.c): a boss's room behind the door has others than the corridor */
int mm6x9_colours(int k, int page, uint8_t out[16])
{
    const int s = mm6x_x9_stage(k);
    if (s < 0 || !s_have[s] || R(0x51) || page < 0 || page >= s_lay[s].pages) return -1;
    page_colours(s, page, out);
    return s_own[s][page] & 15;
}
/* ...and which of the four rows move by themselves (lava, water): the console has them a picture later than mm6x9_colours says */
int mm6x9_moving(int k, int page)
{
    const int s = mm6x_x9_stage(k);
    int rows = 0;
    if (s < 0 || !s_have[s] || page < 0 || page >= s_lay[s].pages) return 0;
    if (s >= MM7) return moving7(s, page);
    for (int n = 0; n < NCYCLE; ++n) {
        if (k_cycle[n].stage != cycle_stage(s) || !s_cycle[n].ok) continue;
        for (int i = 0; i < 16; ++i) if (in_cycle(n, s_src[s][page][i])) rows |= 1 << (i >> 2);
    }
    return rows;
}
int mm6x7_colours(int k, int page, uint8_t out[16]) { return mm6x_x9_stage(k) < MM7 ? -1 : mm6x9_colours(k, page, out); }
/* the clocks are the only state here the NES does not have */
static int ss_get(uint8_t *out, int cap)
{
    if (A.stage == 0xFF) return 0;
    if (cap < (int)sizeof A) return -1;
    memcpy(out, &A, sizeof A);
    return (int)sizeof A;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len != (int)sizeof A) return 0;
    __typeof__(A) a;
    memcpy(&a, in, sizeof a);
    return a.stage < NST && a.page < M4_MAX_PAGES && a.lights < 4 && a.sky <= SKY_STORM;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&A, 0, sizeof A); A.stage = 0xFF;
    if (len) memcpy(&A, in, sizeof A);
    return 1;
}

/* ---- in front of the sprites --------------------------------------------------------- */
/* An 8 x 8 sprite part at stage x, screen y goes behind the BG when it is over cells MM9 draws in front (M9_FRONT): the NES's
 * priority bit, whose transparent colour is the backdrop's, as MM9's is there. Over other cells with a picture too, the larger share counts. */
int mm6x9_front(int x, int y)
{
    const int s = mm6x_x9_stage(mm6_crossover_current());
    int front = 0, other = 0;
    if (s < 0 || !s_have[s] || x < 0 || R(0x51) != 0) return 0;
    mm6_tall_look(&x, &y);
    for (int i = 0; i < 4; ++i) {
        const int cx = x + (i & 1 ? 7 : 0), cy = y + (i & 2 ? 7 : 0);
        uint8_t t[4];
        if (cy < 0 || cy >= 240) continue;
        int a = mm6x9_cell(s, cx >> 8, cx >> 4 & 15, cy >> 4, t, NULL);
        if (a < 0) continue;
        if (tube(s, cx >> 8, cx >> 4 & 15, cy >> 4) && mm6x_group_on(mm6_crossover_current(), M9_SW_TUBE)) {
            const Alt9 *c = alt_at(s, cx >> 8, cx >> 4 & 15, cy >> 4);
            if (c) { a = c->attr; memcpy(t, c->c.tile, 4); }
        }
        const int w = (i & 1 ? (cx & 15) < 7 ? (cx & 15) + 1 : 8 : (cx & 15) > 8 ? 16 - (cx & 15) : 8) * (i & 2 ? (cy & 15) < 7 ? (cy & 15) + 1 : 8 : (cy & 15) > 8 ? 16 - (cy & 15) : 8);
        if (a & M9_FRONT && s >= MM7 && mm6_en9x_cell(mm6_crossover_current(), cx >> 8, cx >> 4 & 15, cy >> 4, NULL, NULL) == 2) continue;   /* (Slash Man's trees, burnt) */
        const int part = s >= MM7 && cy >> 4 < 16 && s_part7[s - MM7][cx >> 8][(cy & ~15) + (cx >> 4 & 15)] >> ((cy >> 3 & 1) * 2 + (cx >> 3 & 1)) & 1;
        if (a & M9_FRONT || part) front += w;
        else if (t[(cy >> 3 & 1) * 2 + (cx >> 3 & 1)]) other += w;
    }
    return front && front >= other && !mm6_e10_plug(x, y);
}
/* MM6's sprite pass has just written a part of an object (the OAM offset + 4 in X) */
static int on_part9(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated() || mm6x_x9_stage(mm6_crossover_current()) < 0 || R(0x58)) return 0;   /* (not while a room change scrolls) */
    CycModRegs r;
    cyc_mod_regs(&r);
    const int o = (r.x + 252) & 255;
    if (R(0x0200 + o) < 0xF0 && mm6x9_front((R(0x57) << 8 | R(0x56)) + R(0x0203 + o), R(0x0200 + o) + 1)) W(0x0202 + o, R(0x0202 + o) | 0x20);
    return 0;
}
/* A ladder that ends one cell above an ice floor (Freeze Man's page 6): the climb (38:837A) takes the higher type of the cells under his feet and at
 * his chest, and only a wall (1) and water (8, put to 0 here) give way to the ladder (4). Ice (5) did not: he was let go, took it again, and again in
 * the same frame, two bytes of the stack each time, until the game broke down. Ice is put to 0 like water. */
static uint8_t s_feet;                                   /* what is under his feet, for the look at his chest right after (38:8391) */
static int on_ladder_ice(uint16_t addr)
{
    (void)addr;
    if (mm6_crossover_current() >= 0 && R(0x11) == 5) W(0x11, 0);
    s_feet = R(0x11);
    return 0;
}
/* A ladder of two cells (Slash Man's page 5, issue 47): his chest is in its top cell (3) while his feet, 20 px lower, hang under its end. MM6 has no such
 * ladder and takes the 3 for his feet's: he had climbed out, was let go, fell, took it again. Only his feet can stand on a top: his chest's is a ladder. */
static int on_ladder_short(uint16_t addr)
{
    (void)addr;
    if (mm6_crossover_current() >= 0 && R(0x11) == 3 && s_feet != 3) W(0x11, 4);
    /* A ladder's top under water (Pump Man's first, Star Man's; issue 104): the higher type of the two is the water's (8) round his chest, not the
     * ladder's at his feet, and he was let go below the top each time. MM6 puts only the water at his feet to 0; here his chest's too. */
    if (mm6_crossover_current() >= 0 && R(0x11) == 8 && (s_feet == 3 || s_feet == 4)) W(0x11, s_feet);
    /* A ladder that ends in the air (MM1's Wily 2, the way down; issue 129): MM6 lets him go into its standing loop, and he falls only once his speed
     * is 1.00: for three frames he stood on nothing and could jump off it. MM6's own ladders all end over a floor. With this speed he falls at once. */
    if (mm6_crossover_current() >= 0 && !R(0x11) && !s_feet && R(0x05C8) == 0 && R(0x05B1) < 0xC0) W(0x05B1, 0xC0);
    return 0;
}
/* The BG colours of mm6x9_frame go straight to the PPU in MM6's NMI (3E:C02E, before its own uploads). MM6's way ($46) sends all 32 in some 750 cycles;
 * with colours that move every few frames that made a full room lose a frame now and then. And it sends graphics ($84 rows left, 3E:C79C) only in
 * frames without $46: a restart in Galaxy Man's stage, whose grid changes every frame, waited for them forever. So these colours never set $46. */
static uint8_t s_due;
static int on_nmi9(uint16_t addr)
{
    (void)addr;
    if (!s_due || cyc_mod_isolated()) return 0;
    s_due = 0;
    if (mm6x_x9_stage(mm6_crossover_current()) < 0) return 0;
    cyc_mod_io_write(0x2006, 0x3F); cyc_mod_io_write(0x2006, 0);
    for (int i = 0; i < 16; ++i) {                       /* as 3E:C6B3: less the fade's level $48 */
        const int v = R(0x0360 + i) - R(0x48);
        cyc_mod_io_write(0x2007, (uint8_t)(v < 0 ? 0x0F : v));
    }
    cyc_mod_io_write(0x2006, 0x3F);
    for (int i = 0; i < 3; ++i) cyc_mod_io_write(0x2006, 0);
    return 0;
}
void mm6x9_register(void)
{
    static const uint16_t at[4] = {0xE349, 0xE387, 0xE3C6, 0xE40E};
    nes_mod_register_function_entry_plugin("mm6.crossover.ladder-ice", 0x837A, on_ladder_ice);
    nes_mod_set_function_hook_enabled("mm6.crossover.ladder-ice", 1);
    nes_mod_register_function_entry_plugin("mm6.crossover.ladder-short", 0x8391, on_ladder_short);
    nes_mod_set_function_hook_enabled("mm6.crossover.ladder-short", 1);
    for (int i = 0; i < 4; ++i) nes_mod_register_function_entry_plugin(k_front_hook[i], at[i], on_part9);
    nes_mod_register_function_entry_plugin(k_front_hook[4], 0xC02E, on_nmi9);
    nes_mod_register_savestate_hook("mm6.mm9.colours", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.mm9.colours", ss_valid);
}

/* ---- runtime ------------------------------------------------------------------ */
/* The BG colours follow from the camera's page, the clocks above and MM6's own palette RAM. */
void mm6x9_frame(int k)
{
    int s = mm6x_x9_stage(k);
    if (s >= MM7) mm6x4_layer_frame(k);                  /* [MM7] the bands of the picture an object asked for (mm6_layer4.c) */
    if (s < 0 || !s_have[s] || cyc_mod_isolated() || R(0x51) != 0) return;
    /* in play: a scroll object, or the player (MM6 types 3 / 4); not on the weapon-get screen */
    if ((R(0x03A0 + 0x16) != 0x80 && R(0x03A0) != 0x03 && R(0x03A0) != 0x04) || R(0x0698)) return;
    if (mm6_crossover_menu()) return;           /* the pause menu's colours are up */
    const M4Layout *L = &s_lay[s];
    int page = R(0x57), changed = 0;
    if (page >= L->pages) return;
    uint8_t now[16];
    cycles_step(s, page);
    page_colours(s, page, now);
    if (s >= MM7) tiles7(s, page);                       /* [MM7] */
    const int door = s >= MM7 && page + 1 < L->pages && L->section[page + 1] != L->section[page] && s_near[s][page] >> (page + 1) & 1 && R(0x0486) >= 0xE0;   /* ([MM7] a boss door: the room behind it scrolls in in its own colours) */
    const unsigned left = (s_free[s][page] & ~(door ? s_own[s][page + 1] : 0u)) | (page == s_lent_page ? s_lent : 0u) | (s >= MM7 ? stays7(s, page) : 0u);   /* (rows lent to an object, [MM10] the fort: for a frame) */
    s_lent_page = -1;
    for (int i = 0; i < 16; ++i)
        if (!(left >> (i >> 2) & 1 && (i & 3 || left & 16)) && (R(0x0360 + i) & 0x3F) != now[i]) { W(0x0360 + i, now[i]); changed = 1; }
    if (!(left & 16) && R(0x0370) != now[0]) { W(0x0370, now[0]); changed = 1; }   /* (the same place in the PPU) */
    if (changed) s_due = 1;
    /* checkpoints: MM6 restarts at $0684 (0 = the stage start) */
    for (int cp = 0; cp < 2; ++cp)
        if (page == L->cp_trigger[cp] && R(0x0684) < L->cp_start[cp]) { W(0x0684, L->cp_start[cp]); W(0x0685, 0); W(0x0686, 0); }
}
/* (in every save state: mm6_keep.h) */
NES_MOD_CONSTRUCTOR(keep_mm6_crossover9)
{
    MM6_KEEP("x9.lent-page", s_lent_page);
    MM6_KEEP("x9.lent-rows", s_lent);
    MM6_KEEP("x9.lent-slots7", s_lent7);
    MM6_KEEP("x9.colours-due", s_due);
}

/* the ice box in its own blue in the presented picture (mm6_view.c). out NULL: is it to be painted? left: the stage's column at `origin`, -1 where the
 * console's lines are. bg: the console's picture without its sprites, which are in `out` already; NULL: they are not */
int mm6x_ice10_paint(uint32_t *out, int width, int origin, int left, const uint32_t *bg)
{
    const int k = mm6_crossover_current(), s = MM10 + 9;
    if (!s_ice10.on || k < 0 || mm6x_x9_stage(k) != s || cyc_mod_peek(0x57) > 1 || mm6_weapons_menu_open() || cyc_mod_isolated()) return 0;
    if (!out) return 1;
    int r = 0;
    while (r < 4 && (s_src[s][0][r * 4 + 1] == 0xFF || s_src[s][0][r * 4 + 1] >> 4 != s_ice10.as)) ++r;
    if (r > 3) return 0;
    uint32_t from[4], to[4];
    for (int i = 1; i < 4; ++i) {                            /* as dark as its row is now */
        const int now = cyc_render_palette(r * 4 + i), dark = (s_pal[s][0][r * 4 + i] >> 4) - (now >> 4), c = s_ice10.color[i] - 16 * dark;
        from[i] = cyc_render_color(r * 4 + i);
        to[i] = cyc_render_color_value((uint8_t)(now == 0x0F || c < 0 ? 0x0F : c));
    }
    for (int y = 0; y < 240; ++y) {
        const int x0 = origin - (left < 0 ? cyc_render_line_scroll_x(y) : left);
        for (int x = 0; x < 256; ++x) {
            if (!s_ice10.cell[y >> 4][x >> 4] || x0 + x < 0 || x0 + x >= width) continue;
            uint32_t *p = out + y * width + x0 + x;
            const int at = x0 + x - origin;
            if (bg && (at < 0 || at > 255 || bg[y * 256 + at] != *p)) continue;
            for (int i = 1; i < 4; ++i) if (*p == from[i]) { *p = to[i]; break; }
        }
    }
    return 1;
}

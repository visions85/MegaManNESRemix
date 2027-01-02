/* [HUB] The boss rematch room (see mm6_hub.h).
 *
 * A tower of five or six floors, each two pages wide (floor f = MM6 pages 2f, 2f + 1), built at install from MM6's
 * own Wily 3 capsule hall art (TSA bank $2A: tile planes $9200 + plane * $100, flags $9600; BG CHR = the
 * 4 KB at PRG $33000). A floor is a corridor (rows 5-7, floor row 8) with seven cubicles above it (rows
 * 1-3, floor row 4) and seven below (rows 9-11, floor row 12); each cubicle holds one capsule and is
 * entered by its own ladder from the corridor, so no capsule is ever passed on the way to another. The
 * way up is a shaft at the right page's column 13 (global 29) into the next floor's left page column
 * 13 (its lower cubicle 3 is the shaft); scroll objects: left page x $40 flags 1 (+ kind 3, down to the
 * previous page), right page x $C0 flags 2 (+ kind 2, up to the next).
 *
 * The capsules carry no names: the slot -> Robot Master order is a fixed shuffle (k_order) with no two
 * neighbours of a row from the same game. Walking into a lit capsule (standing on its floor, |dx| <= 6)
 * beams Mega Man out (MM6's teleport, as mm6_wily3h.c); CD84 then loads the Robot Master's stage at
 * its boss corridor (crossover: mm6_crossover_boss_corridor; MM6's own: k_mm6_corr) with $F0 = 2 (no
 * life lost) after CE58's clears, weapons refilled. In the boss room MM6's beaten test (F523) answers
 * "not beaten" (mm6_bosses.c asks mm6_hub_rematch), so the fight runs; no weapon get follows. A win
 * sets the slot's bit, saves, refills and reloads the hall at the capsule's page with Mega Man beamed
 * onto the corridor under / over it; a death goes back there too, a game over continues in the hall.
 * A won capsule is dark: its four glass cells are switch cells (the converter's $0340 mechanism, set
 * at every hall load, 3E:CDC3), alternate tiles = the same glass with the light taken out. The exit
 * capsule (top floor, upper right) is dark until every available Robot Master is won; touching it
 * marks the room cleared, clears the won mask and returns to the select (the SPECIAL page shows CLEAR).
 * [MM7] [MM9] [MM10] MM7's are always there: five floors and 54 Robot Masters (k_order7), 63 with MM9's (k_order79), 65 with
 * MM10's (k_order710); with both six floors and 74 (k_order_all). BOSSROOM_DESIGN.md.
 * QA: MM6_HUB_OPEN=1 opens the room without the bosses beaten; MM6_HUB_TRACE=1 traces; MM6_HUB_FAKE=1 the guests (Fake
 * Man, Enker, Punk, Ballade) beaten, or =m<hex> those of the mask (bit 0 Fake Man);
 * MM6_HUB_WON=<hex mask> sets the won bits at the first hall load; MM6_HUB_GO=<rm> (0-37 crossover k, 38-45
 * MM6 $51 + 38, 46-54 MM9's and Fake Man, 55-65 MM10's, 66-73 MM7's; 99 = the exit) beams him into that capsule. */
#include "mm6_hub.h"
#include "mm6_coop.h"
#include "mm6_proto.h"
#include "mm6_crossover.h"
#include "mm6_crossover9.h"
#include "mm6_bosses.h"
#include "mm6_weapons.h"
#include "mm6_save.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W_(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define NONE 0xFF
/* the hall's size (plan) */
static int s_mm9, s_mm10, s_floors = MM6_HUB_FLOORS, s_nrm = MM6_HUB_RMS7, s_slots = MM6_HUB_RMS7 + 1;
#define EXIT_SLOT (s_slots - 1)
#define PAGES (2 * s_floors)

/* ---- layout ------------------------------------------------------------------------------------ */
/* Wily 3 metatiles used */
enum {
    M_BLACK = 0x00, M_PIPE_L = 0x30, M_PIPE_R = 0x31, M_GIRDER = 0x2F,
    M_CAP_L = 0x18, M_CAP_R = 0x19, M_BASE_L = 0x1E, M_BASE_R = 0x1F,
    M_GLASS_TL = 0x40, M_GLASS_TR = 0x41, M_GLASS_BL = 0x42, M_GLASS_BR = 0x43,
    M_LTOP = 0x16, M_LADDER = 0x17, M_EDGE_L0 = 0x9B, M_EDGE_L1 = 0x93, M_EDGE_R0 = 0x9A, M_EDGE_R1 = 0x92
};
static const uint8_t k_ground[4] = {0x04, 0x05, 0x06, 0x07};      /* rows 13-15: (col & 1) + 2 (row & 1) */
/* a pillar between cubicles: the hall's edge column (by row & 1); an empty cubicle: the ground's pattern */
#define PILLAR(r) ((r) & 1 ? M_EDGE_L1 : M_EDGE_L0)
#define FILL(c, r) k_ground[((c) & 1) + 2 * ((r) & 1)]
static const uint8_t k_used[] = {M_BLACK, M_PIPE_L, M_PIPE_R, M_GIRDER, M_CAP_L, M_CAP_R, M_BASE_L, M_BASE_R,
                                 M_GLASS_TL, M_GLASS_TR, M_GLASS_BL, M_GLASS_BR, M_LTOP, M_LADDER,
                                 M_EDGE_L0, M_EDGE_L1, M_EDGE_R0, M_EDGE_R1, 0x04, 0x05, 0x06, 0x07};
enum { T_AIR = 0, T_WALL = 1, T_LTOP = 3, T_LADDER = 4 };

/* the first hall's 46 Robot Masters in slot order (0-37 crossover k, 38-45 MM6 $51 0-7): a fixed shuffle. The save's won bits are by it (bit_of) */
static const uint8_t k_order[MM6_HUB_RMS] = {29, 13, 24, 4, 26, 38, 17, 40, 14, 36, 0, 41, 19, 25, 16, 5, 30, 37, 8, 22, 32, 21, 35, 43,
                                             12, 3, 27, 9, 45, 6, 33, 42, 23, 1, 10, 20, 15, 31, 7, 18, 39, 2, 44, 34, 28, 11};
/* [MM7] the hall as it is since MM7's are in it (66-73, always: its files are needed to play; a headless run in the hall wants --mm7-dir): with MM1-6 alone, [MM9] with MM9's (46-53, 54 Fake Man),
 * [MM10] with MM10's (55-62, 63-65 Enker, Punk, Ballade), with both: the same kind of shuffle */
static const uint8_t k_order7[MM6_HUB_RMS7] = {67, 35, 24, 21, 26, 41, 15, 68, 45, 4, 14, 34, 28, 17, 27, 66, 36, 7, 30, 42, 37, 13, 71, 31, 6, 18,
                                               73, 40, 70, 19, 72, 2, 10, 22, 8, 29, 23, 33, 25, 12, 16, 38, 3, 43, 11, 5, 69, 1, 9, 44, 0, 39, 32,
                                               20};
static const uint8_t k_order79[MM6_HUB_RMS79] = {33, 70, 46, 68, 25, 49, 12, 37, 3, 72, 2, 34, 17, 35, 18, 41, 5, 31, 53, 45, 15, 30, 7, 42, 50, 26,
                                                 71, 13, 27, 36, 73, 19, 51, 6, 20, 32, 0, 29, 69, 1, 40, 9, 24, 14, 21, 66, 48, 8, 52, 43, 10, 28,
                                                 54, 23, 39, 16, 44, 22, 11, 67, 38, 47, 4};
static const uint8_t k_order710[MM6_HUB_RMS710] = {24, 58, 43, 69, 41, 23, 57, 72, 64, 38, 18, 6, 34, 70, 20, 2, 13, 71, 10, 32, 44, 62, 8, 21, 0,
                                                   68, 56, 9, 61, 73, 45, 59, 33, 5, 66, 3, 60, 40, 17, 55, 27, 65, 22, 39, 67, 26, 16, 14, 7, 28,
                                                   12, 63, 31, 1, 25, 4, 37, 19, 29, 11, 36, 30, 42, 15, 35};
static const uint8_t k_order_all[MM6_HUB_RMS_MAX] = {36, 42, 24, 49, 60, 11, 54, 69, 7, 30, 53, 67, 31, 66, 6, 41, 68, 34, 19, 62, 4, 72, 25, 43, 18,
                                                     29, 37, 45, 63, 22, 46, 1, 70, 21, 13, 3, 55, 12, 35, 73, 50, 16, 15, 65, 26, 38, 9, 71, 64, 8,
                                                     2, 47, 58, 0, 61, 32, 52, 20, 10, 28, 17, 51, 33, 59, 48, 5, 44, 27, 23, 39, 56, 40, 14, 57};
static const uint8_t *order(void) { return s_mm10 ? s_mm9 ? k_order_all : k_order710 : s_mm9 ? k_order79 : k_order7; }
/* MM6's stages: the page before the boss room (MM6's own restart there, 3F:FA1C $0684 = $57 - 1) */
static const uint8_t k_mm6_corr[8] = {23, 20, 22, 22, 22, 22, 22, 22};

/* cubicles: floor f, level v (0 upper, 1 lower), j 0-6 (ladder column 4j + 1, capsule 4j + 2..3,
 * pillar 4j + 4, global columns of the floor) -> slot, or -1 empty, -2 the shaft */
static int8_t s_cub[MM6_HUB_FLOORS_MAX][2][7];
static struct { uint8_t f, v, j; } s_slot[MM6_HUB_SLOTS_MAX];
static int cub_kind(int f, int v, int j)
{
    if (v == 1 && j == 3 && f > 0) return -2;                      /* the shaft from the floor below */
    static const uint8_t empty7[MM6_HUB_FLOORS][2] = {{0x01, 0x40}, {0x08, 0x01}, {0x40, 0x01}, {0x01, 0x40}, {0x09, 0x40}};   /* bit j */
    static const uint8_t empty79[MM6_HUB_FLOORS][2] = {{0x00, 0x00}, {0x08, 0x00}, {0x00, 0x00}, {0x00, 0x01}, {0x00, 0x00}};
    static const uint8_t empty_all[MM6_HUB_FLOORS_MAX][2] = {{0x01, 0x00}, {0x00, 0x00}, {0x40, 0x00}, {0x00, 0x01}, {0x00, 0x00}, {0x00, 0x40}};
    if (s_mm10 && !s_mm9) return 0;                                /* (all of them taken) */
    return (s_mm10 ? empty_all : s_mm9 ? empty79 : empty7)[f][v] >> j & 1 ? -1 : 0;
}
static void plan(void)
{
    s_floors = s_mm9 && s_mm10 ? MM6_HUB_FLOORS_MAX : MM6_HUB_FLOORS;
    s_nrm = s_mm10 ? s_mm9 ? MM6_HUB_RMS_MAX : MM6_HUB_RMS710 : s_mm9 ? MM6_HUB_RMS79 : MM6_HUB_RMS7;
    s_slots = s_nrm + 1;
    int n = 0;
    for (int f = 0; f < s_floors; ++f)
        for (int v = 1; v >= 0; --v)                               /* lower row first */
            for (int j = 0; j < 7; ++j) {
                int k = cub_kind(f, v, j);
                if (k == 0 && n < s_slots) {
                    s_cub[f][v][j] = (int8_t)n;
                    s_slot[n].f = (uint8_t)f; s_slot[n].v = (uint8_t)v; s_slot[n].j = (uint8_t)j;
                    ++n;
                } else s_cub[f][v][j] = (int8_t)(k == 0 ? -1 : k);
            }
    /* the exit: the top floor's upper right cubicle (the last slot) */
    if (n != s_slots || !(s_slot[EXIT_SLOT].f == s_floors - 1 && s_slot[EXIT_SLOT].v == 0 && s_slot[EXIT_SLOT].j == 6))
        fprintf(stderr, "[hub] layout: exit not top right\n");
}

/* [MM9] the guests, whose capsules come only once they are beaten in their special stages: 0 Fake Man, [MM10] 1-3 Enker, Punk,
 * Ballade; their slots (-1: not in this hall). While bit g of s_hide is set, guest g's cubicle is drawn as an empty one */
static int s_guest_slot[MM6_HUB_GUESTS] = {-1, -1, -1, -1}, s_hide;
static int guest_of(int rm) { return rm == MM6_HUB_FAKE ? 0 : rm >= MM6_HUB_SPEC10 && rm < MM6_HUB_MM7 ? 1 + rm - MM6_HUB_SPEC10 : -1; }
static int kind_of(int f, int v, int j)
{
    int k = s_cub[f][v][j];
    for (int g = 0; k >= 0 && g < MM6_HUB_GUESTS; ++g) if (s_hide >> g & 1 && k == s_guest_slot[g]) return -1;
    return k;
}
/* the metatile and type at global column c (0-31) and row r of floor f */
static int cell_at(int f, int c, int r, int *type, int *slot)
{
    *type = T_AIR; *slot = -1;
    if (c == 0) { *type = T_WALL; return r & 1 ? M_EDGE_L1 : M_EDGE_L0; }
    if (c == 31) { *type = T_WALL; return r & 1 ? M_EDGE_R1 : M_EDGE_R0; }
    const int up = f < s_floors - 1, down = f > 0;
    if (c == 29 && up && r <= 7) { *type = r == 7 ? T_AIR : T_LADDER; return M_LADDER; }   /* the way up */
    if (r >= 13) {
        if (c == 13 && down) { *type = T_LADDER; return M_LADDER; }
        *type = T_WALL; return k_ground[(c & 1) + 2 * (r & 1)];
    }
    if (r == 0) { *type = T_WALL; return M_GIRDER; }
    if (r >= 5 && r <= 7) {                                         /* the corridor */
        if (c <= 28 && (c & 3) == 1 && kind_of(f, 0, c / 4) >= 0) { *type = r == 7 ? T_AIR : T_LADDER; return M_LADDER; }
        return (c & 3) == 1 ? M_PIPE_L : (c & 3) == 2 ? M_PIPE_R : M_BLACK;
    }
    const int v = r >= 8, top = v ? 8 : 0;                          /* the cubicle row: rows top + 1..3, floor top + 4 */
    const int rr = r - top;                                          /* 0 (row 0 / 8): ceiling, 1-3, 4: floor */
    if (c >= 29) {                                                   /* right of the last cubicle */
        if (rr == 0 || rr == 4) { *type = T_WALL; return M_GIRDER; }
        *type = T_WALL; return FILL(c, r);
    }
    const int j = (c - 1) / 4, x = (c - 1) & 3, kind = kind_of(f, v, j);
    if (rr == 0) {                                                   /* row 8: the corridor's floor */
        if (x == 0 && (kind >= 0 || kind == -2)) { *type = T_LTOP; return M_LTOP; }
        *type = T_WALL; return M_GIRDER;
    }
    if (x == 3) { *type = T_WALL; return rr == 4 ? M_GIRDER : PILLAR(r); }
    if (kind == -2) {                                                /* the shaft from below */
        if (x == 0) { *type = T_LADDER; return M_LADDER; }
        *type = T_WALL; return rr == 4 ? M_GIRDER : FILL(c, r);
    }
    if (kind == -1) { *type = T_WALL; return rr == 4 ? M_GIRDER : FILL(c, r); }   /* an empty cubicle: solid */
    if (x == 0) {                                                    /* the cubicle's ladder column */
        if (v) { *type = rr == 4 ? T_WALL : rr == 3 ? T_AIR : T_LADDER; return rr == 4 ? M_GIRDER : M_LADDER; }
        if (rr == 4) { *type = T_LTOP; return M_LTOP; }
        return M_BLACK;
    }
    /* the capsule */
    *slot = kind;
    if (rr == 1) { *type = T_WALL; return x == 1 ? M_CAP_L : M_CAP_R; }
    if (rr == 4) { *type = T_WALL; return x == 1 ? M_BASE_L : M_BASE_R; }
    return rr == 2 ? (x == 1 ? M_GLASS_TL : M_GLASS_TR) : (x == 1 ? M_GLASS_BL : M_GLASS_BR);
}

/* ---- art ------------------------------------------------------------------------------------- */
#define TSA_AT (0x2Au * 0x2000u)
#define CHR_AT 0x33000u
static uint8_t s_chr[0x1000];
static uint8_t s_mt[256][5];          /* Wily 3 metatile: 4 tiles, flags */
static uint8_t s_dark[256];           /* glass tile -> its dark copy */
static int s_built;
static const uint8_t k_palette[16] = {0x0F, 0x00, 0x10, 0x30, 0x0F, 0x20, 0x28, 0x18, 0x0F, 0x0C, 0x1C, 0x15, 0x0F, 0x20, 0x27, 0x17};

int mm6_hub_build(const uint8_t *img, size_t size)
{
    s_built = 0;
    if (!img || size < CHR_AT + 0x1000u || size < TSA_AT + 0x2000u) return 0;
    s_mm9 = 0;                                                       /* [MM9] the bigger hall when MM9's stages are there */
    for (int i = 0; i < MM6X_MM9_RMS; ++i) s_mm9 |= mm6_crossover_has_mm9(i);
    s_mm10 = 0;                                                      /* [MM10] */
    for (int i = 0; i < MM6X_MM10_RMS; ++i) s_mm10 |= mm6_crossover_has_mm9(MM6X_X9_MM10 + i);
    plan();
    for (int g = 0; g < MM6_HUB_GUESTS; ++g) s_guest_slot[g] = -1;
    for (int i = 0; i < s_nrm; ++i) if (guest_of(order()[i]) >= 0) s_guest_slot[guest_of(order()[i])] = i;
    memcpy(s_chr, img + CHR_AT, sizeof s_chr);
    for (int m = 0; m < 256; ++m) {
        for (int p = 0; p < 4; ++p) s_mt[m][p] = img[TSA_AT + 0x1200u + 0x100u * (unsigned)p + (unsigned)m];
        s_mt[m][4] = img[TSA_AT + 0x1600u + (unsigned)m];
    }
    /* the tiles in use; the dark glass goes into free ones (colour 1, the light, -> 0; 2 -> 3) */
    uint8_t used[256] = {0};
    for (unsigned i = 0; i < sizeof k_used; ++i)
        for (int p = 0; p < 4; ++p) used[s_mt[k_used[i]][p]] = 1;
    memset(s_dark, 0, sizeof s_dark);
    int next = 255;
    for (int m = M_GLASS_TL; m <= M_GLASS_BR; ++m)
        for (int p = 0; p < 4; ++p) {
            uint8_t t = s_mt[m][p];
            if (s_dark[t]) continue;
            while (next > 0 && used[next]) --next;
            if (next <= 0) return 0;
            used[next] = 1;
            const uint8_t *src = s_chr + 16 * t;
            uint8_t *dst = s_chr + 16 * next;
            for (int y = 0; y < 8; ++y) {
                uint8_t lo = src[y], hi = src[8 + y];
                uint8_t c2 = (uint8_t)(~lo & hi), c3 = lo & hi;       /* pixels of colour 2 / 3 */
                dst[y] = (uint8_t)(c2 | c3); dst[8 + y] = (uint8_t)(c2 | c3);
            }
            s_dark[t] = (uint8_t)next--;
        }
    s_built = 1;
    return 1;
}
int mm6_hub_pages(void) { return s_built ? PAGES : 0; }
const uint8_t *mm6_hub_chr(void) { return s_chr; }
const uint8_t *mm6_hub_palette(void) { return k_palette; }
int mm6_hub_cell(int page, int x16, int y16, uint8_t tiles[4], uint8_t *pal, int *type, uint8_t alt[4],
                 uint8_t hid[4], uint8_t *hpal, int *htype)
{
    const int f = page >> 1, c = (page & 1) * 16 + x16;
    int slot, hslot, m, h, g = 0;
    s_hide = 0; m = h = cell_at(f, c, y16, type, &slot);
    *htype = *type;
    for (int i = 0; i < MM6_HUB_GUESTS && h == m && *htype == *type; ++i) {   /* a cell is of one cubicle at most */
        if (s_guest_slot[i] < 0) continue;
        s_hide = 1 << i; h = cell_at(f, c, y16, htype, &hslot);
        g = i;
    }
    s_hide = 0;
    for (int p = 0; p < 4; ++p) { tiles[p] = s_mt[m][p]; alt[p] = tiles[p]; hid[p] = s_mt[h][p]; }
    *pal = s_mt[m][4] & 3; *hpal = s_mt[h][4] & 3;
    int r = h != m || *htype != *type ? 2 | g << 2 : 0;
    /* the glass: switch cells (dark when won), but not all four, as their ids would not fit: without MM9's and MM10's all but the
     * lower right one (it keeps its few lit pixels), else the left two, which hold the light (the right ones keep the edge's one lit line) */
    if (m >= M_GLASS_TL && m <= M_GLASS_BR && m != M_GLASS_BR && !((s_mm9 || s_mm10) && m == M_GLASS_TR)) {
        for (int p = 0; p < 4; ++p) alt[p] = s_dark[tiles[p]];
        r |= 1;
    }
    return r;
}

/* ---- state ------------------------------------------------------------------------------------- */
static struct {
    uint8_t version;
    uint8_t won[6];        /* Robot Master bits (bit_of): 0-45 the four-floor hall's slots, 46-47 MM9's first two */
    uint8_t flags;         /* bit 0: cleared; bits 1-7: Robot Master bits 48-54 */
    uint8_t rm;            /* the rematch running: k_order value (NONE) */
    uint8_t back;          /* its slot (the hall reloads there) */
    uint8_t slot;          /* a teleport out runs from this slot (NONE) */
    uint8_t land, lx, ly;  /* the reload lands him at (lx, ly) without READY */
    uint8_t live;          /* the hall loaded and playing */
    uint8_t left;          /* EXIT STAGE left the room or a rematch */
    uint8_t qa;            /* MM6_HUB_WON applied */
    uint8_t won10[MM6_HUB_SAVE10];   /* [MM10] Robot Master bits 55-65 (version 1 states: none) */
    uint8_t won7;          /* [MM7] 66-73 (version 2 states: none) */
} S;
#define SS_VERSION 3
#define SS_LEN2 ((int)sizeof S - 1)
#define SS_LEN1 (SS_LEN2 - MM6_HUB_SAVE10)
static int s_on;
static int trace(void) { static int t = -1; if (t < 0) t = getenv("MM6_HUB_TRACE") != NULL; return t; }
static int cur(void) { return mm6_crossover_current(); }
/* a Robot Master's won bit: the first 46 by their slot in the four-floor hall (the save's old meaning), MM9's by rm */
static int bit_of(int rm)
{
    if (rm >= MM6_HUB_RMS) return rm;
    for (int i = 0; i < MM6_HUB_RMS; ++i) if (k_order[i] == rm) return i;
    return 0;
}
static uint8_t *bit_at(int b, uint8_t *m)                             /* the byte of bit b, its mask */
{
    if (b >= MM6_HUB_MM7) { *m = (uint8_t)(1u << (b - MM6_HUB_MM7)); return &S.won7; }   /* [MM7] */
    if (b >= MM6_HUB_MM10) { b -= MM6_HUB_MM10; *m = (uint8_t)(1u << (b & 7)); return &S.won10[b >> 3]; }   /* [MM10] */
    if (b >= 48) { *m = (uint8_t)(1u << (b - 47)); return &S.flags; }
    *m = (uint8_t)(1u << (b & 7));
    return &S.won[b >> 3];
}
static int bit_get(int b) { uint8_t m; const uint8_t *p = bit_at(b, &m); return (*p & m) != 0; }
static void bit_set(int b) { uint8_t m; uint8_t *p = bit_at(b, &m); *p |= m; }
static void won_clear(void) { memset(S.won, 0, sizeof S.won); memset(S.won10, 0, sizeof S.won10); S.won7 = 0; S.flags &= 1; }
static int won(int s) { return s < s_nrm && bit_get(bit_of(order()[s])); }

/* MM6 boss n beaten: $0692 + F6AF[n] & F6B7[n] (3F:F4E7) */
static int mm6_beaten(int n)
{
    static const uint8_t x[8] = {0, 1, 3, 2, 1, 0, 3, 2}, bit[8] = {1, 1, 1, 1, 2, 2, 2, 2};
    return (R(0x0692 + x[n]) & bit[n]) != 0;
}
/* the crossover stage of a Robot Master (-1: MM6's own, $51 = rm - 38) */
static int stage_of(int rm)
{
    if (rm >= MM6_HUB_MM7) return MM6X_MM7_FIRST + rm - MM6_HUB_MM7;   /* [MM7] */
    if (rm >= MM6_HUB_MM10) return rm < MM6_HUB_SPEC10 ? MM6X_MM10_FIRST + rm - MM6_HUB_MM10 : MM6X_SPEC10_FIRST + rm - MM6_HUB_SPEC10;   /* [MM10] */
    return rm < 38 ? rm : rm < MM6_HUB_RMS ? -1 : rm == MM6_HUB_FAKE ? MM6X_SPEC9 : MM6X_MM9_FIRST + rm - MM6_HUB_RMS;
}
/* [MM9] guest g beaten in his special stage (QA: MM6_HUB_FAKE=1 all, m<hex> those of the mask) */
static int guest_beaten(int g)
{
    static int qa = -1;
    if (qa < 0) { const char *e = getenv("MM6_HUB_FAKE"); qa = !e ? 0 : *e == '1' ? 15 : *e == 'm' ? (int)strtol(e + 1, NULL, 16) : 0; }
    return (qa >> g & 1) || (g ? mm6_bosses_special10() >> (g - 1) & 1 : mm6_bosses_special9());
}
/* the Robot Master has a stage to fight in; [MM9] a guest once beaten in his special stage */
static int available(int rm)
{
    if (rm >= 38 && rm < MM6_HUB_RMS) return 1;
    if (guest_of(rm) >= 0 && !guest_beaten(guest_of(rm))) return 0;
    return mm6_crossover_stage_ready(stage_of(rm));
}
static int all_won(void)
{
    for (int s = 0; s < s_nrm; ++s) if (available(order()[s]) && !won(s)) return 0;
    return 1;
}
int mm6_hub_unlocked(void)
{
    static int open = -1;
    if (open < 0) { const char *e = getenv("MM6_HUB_OPEN"); open = e && *e == '1'; }
    if (!s_on || !s_built || !mm6_crossover_stage_ready(MM6X_HUB)) return 0;
    if (open) return 1;
    uint64_t b = mm6_bosses_beaten();
    for (int i = 0; i < s_nrm; ++i) {                                /* [MM9] MM9's eight too, [MM10] and MM10's; the guests are not needed */
        const int rm = order()[i];
        if (guest_of(rm) >= 0 || !available(rm)) continue;
        if (rm >= MM6_HUB_MM7) { if (!(mm6_bosses_clears7() >> (rm - MM6_HUB_MM7) & 1)) return 0; continue; }   /* [MM7] */
        if (rm >= MM6_HUB_MM10) { if (!(mm6_bosses_clears10() >> (rm - MM6_HUB_MM10) & 1)) return 0; continue; }   /* (as the select's page) */
        if (rm < 38 ? !(b >> rm & 1) : rm < MM6_HUB_RMS ? !mm6_beaten(rm - 38) : !(mm6_bosses_beaten9() >> (rm - MM6_HUB_RMS) & 1)) return 0;
    }
    return 1;
}
int mm6_hub_cleared(void) { return S.flags & 1; }
int mm6_hub_won_count(void) { int n = 0; for (int s = 0; s < s_nrm; ++s) n += won(s) && available(order()[s]); return n; }
int mm6_hub_total(void) { int n = 0; for (int s = 0; s < s_nrm; ++s) n += available(order()[s]); return n; }
static int rematch_stage(void)
{
    if (S.rm == NONE) return 0;
    const int k = stage_of(S.rm);
    return k >= 0 ? cur() == k && R(0x51) == 0 : cur() < 0 && R(0x51) == S.rm - 38;
}
int mm6_hub_rematch(void) { return s_on && rematch_stage(); }
void mm6_hub_enter(void) { S.rm = NONE; S.slot = NONE; S.land = 0; S.live = 0; }
void mm6_hub_leave(void)
{
    if (cur() == MM6X_HUB || rematch_stage()) S.left = 1;
    S.rm = NONE; S.back = NONE; S.slot = NONE; S.land = 0; S.live = 0;
}
int mm6_hub_take_left(void) { int l = S.left; S.left = 0; return l; }
void mm6_hub_save(uint8_t out[7]) { memcpy(out, S.won, 6); out[6] = S.flags; }
void mm6_hub_load(const uint8_t in[7]) { memcpy(S.won, in, 6); S.flags = in[6]; }
void mm6_hub_save10(uint8_t out[MM6_HUB_SAVE10]) { memcpy(out, S.won10, MM6_HUB_SAVE10); }
void mm6_hub_load10(const uint8_t in[MM6_HUB_SAVE10]) { memcpy(S.won10, in, MM6_HUB_SAVE10); }
int mm6_hub_won7(void) { return S.won7; }
void mm6_hub_set_won7(int mask) { S.won7 = (uint8_t)mask; }

/* ---- geometry ------------------------------------------------------------------------------------- */
static int slot_page(int s) { return 2 * s_slot[s].f + ((4 * s_slot[s].j + 3) >> 4); }
static int slot_x(int s) { return ((4 * s_slot[s].j + 3) * 16) & 0xFF; }   /* the capsule's centre on its page */
static int slot_stand(int s) { return s_slot[s].v ? 12 * 16 - 12 : 4 * 16 - 12; }
/* [MM9] a guest's capsule before he is beaten: not there (his cubicle is drawn empty), so not dark either */
static int hidden(int s)
{
    const int g = s < s_nrm ? guest_of(order()[s]) : -1;
    return g >= 0 && !guest_beaten(g);
}
static int dark(int s) { return s == EXIT_SLOT ? !all_won() : hidden(s) ? 0 : won(s) || !available(order()[s]); }

/* ---- the hall's $0340 bits: a dark capsule's glass ------------------------------------------------- */
static void set_glass(void)
{
    for (int i = 0; i < 0x20; ++i) W_(0x0340 + i, 0);
    for (int s = 0; s < s_slots; ++s) {
        if (!dark(s)) continue;
        int page = slot_page(s), x16 = (4 * s_slot[s].j + 2) & 15, y16 = s_slot[s].v ? 10 : 2;
        for (int q = 0; q < 4; ++q) {
            int id = mm6_crossover_switch_id(MM6X_HUB, page, x16 + (q & 1), y16 + (q >> 1));
            if (id >= 0) W_(0x0340 + (id >> 3), R(0x0340 + (id >> 3)) | 1 << (id & 7));
        }
    }
}

/* [MM9] the cubicles of guests not beaten drawn empty (mm6_crossover.c reads another of the hall's metatile tables) */
static int s_hidden = -1;
static void hide_guests(void)
{
    int h = 0;
    for (int g = 0; g < MM6_HUB_GUESTS; ++g) if (s_guest_slot[g] >= 0 && hidden(s_guest_slot[g])) h |= 1 << g;
    if (h != s_hidden) { mm6_crossover_hub_hide(h); s_hidden = h; }
}

/* ---- loads ------------------------------------------------------------------------------------- */
/* CE58's clears (3E:CE58: a new stage), for a stage loaded by $F0 = 2 */
static void new_stage_clears(void)
{
    W_(0x0642, 0); W_(0xEF, 0); W_(0x06A0, 0); W_(0x069E, 0);
    W_(0x0684, 0); W_(0x0685, 0); W_(0x0686, 0);
    for (int i = 0x0650; i < 0x0670; ++i) W_(i, 0);
    for (int i = 0x0340; i < 0x0360; ++i) W_(i, 0);
}
static void refill(void)
{
    for (int i = 0; i < 64 && mm6_weapons_refill_all(1); ++i) mm6_weapons_refill_all(0);
    for (int i = 0; i < 9; ++i) if (R(0x0689 + i) & 0x80) W_(0x0689 + i, 0x9C);   /* MM6's own: owned -> full */
}
static void to_hall(int s)
{
    new_stage_clears();
    mm6_crossover_choose(MM6X_HUB);
    W_(0x51, 0);
    if (s >= 0 && s < s_slots) {
        W_(0x0684, slot_page(s));
        S.land = 1; S.lx = (uint8_t)slot_x(s); S.ly = (uint8_t)(8 * 16 - 12 - 9);
    }
    S.rm = NONE; S.slot = NONE;
    W_(0xF0, 2);
}
int mm6_hub_result(void)
{
    if (!s_on || cyc_mod_isolated()) return 0;
    int f = R(0xF0);
    if (cur() == MM6X_HUB && R(0x51) == 0) {
        int s = S.slot;
        S.live = 0; S.slot = NONE;
        if (f != 1 || s == NONE) return 0;                          /* a game over in the hall: MM6's menu */
        if (s == EXIT_SLOT) {
            won_clear(); S.flags |= 1;
            S.left = 1;
            mm6_save_write();
            fprintf(stderr, "[hub] the rematch room is cleared\n");
            return 2;
        }
        int rm = order()[s], k = stage_of(rm);
        new_stage_clears();
        if (k >= 0) {
            if (mm6x_is_x9(k)) mm6_crossover_set_mm9_mode(0);        /* [MM9] the normal version's stage ([MM10] too) */
            if (!mm6_crossover_choose(k)) { to_hall(s); return 1; }
            W_(0x51, 0); W_(0x0684, mm6_crossover_boss_corridor(k));
        }
        else { mm6_crossover_choose(-1); W_(0x51, rm - 38); W_(0x0684, k_mm6_corr[rm - 38]); mm6_crossover_own_sets(rm - 38, k_mm6_corr[rm - 38]); }
        refill();
        S.rm = (uint8_t)rm; S.back = (uint8_t)s; S.land = 0;
        W_(0xF0, 2);
        if (trace()) fprintf(stderr, "[hub] capsule %d: rematch %d at page %d\n", s, rm, R(0x0684));
        return 1;
    }
    if (!rematch_stage()) { S.rm = NONE; return 0; }
    int s = S.back;
    if (f == 1) {                                                    /* won */
        bit_set(bit_of(S.rm));
        if (!mm6_coop_enabled()) mm6_controls_rearm(MM6_REARM_OUT);   /* (two players: mm6_coop.c, global_scene) */
        refill();
        if (trace()) fprintf(stderr, "[hub] rematch %d won (%d/%d)\n", S.rm, mm6_hub_won_count(), mm6_hub_total());
        to_hall(s);
        mm6_save_write();
        return 1;
    }
    if (f == 2) {                                                    /* a death: back to the hall */
        if (trace()) fprintf(stderr, "[hub] rematch %d lost\n", S.rm);
        to_hall(s);
        return 1;
    }
    /* a game over: MM6's menu; CONTINUE restarts the hall (CD49) */
    mm6_crossover_choose(MM6X_HUB);
    W_(0x51, 0);
    S.rm = NONE; S.slot = NONE; S.land = 0;
    return 0;
}
void mm6_hub_stage_begin(void)
{
    if (!s_on || cyc_mod_isolated()) return;
    if (rematch_stage() || (cur() == MM6X_HUB && S.land)) mm6_controls_rearm(MM6_REARM_IN);   /* a capsule's other end, or back from a rematch won (after a lost one nothing is noted) */
    if (cur() != MM6X_HUB || R(0x51) != 0) { S.live = 0; return; }
    if (!S.qa) {
        const char *e = getenv("MM6_HUB_WON");
        if (e && *e) {                                               /* bits by Robot Master bit (bit_of) */
            const int n = (int)strlen(e);
            won_clear();
            for (int b = 0; b < MM6_HUB_RMS_MAX && b / 4 < n; ++b) {
                const char d[2] = {e[n - 1 - b / 4], 0};
                if (strtol(d, NULL, 16) >> (b & 3) & 1) bit_set(b);
            }
        }
        S.qa = 1;
    }
    set_glass();
    hide_guests();
    S.live = 1; S.slot = NONE;
    if (trace()) fprintf(stderr, "[hub] hall loads at page %d (%d won)\n", R(0x0684), mm6_hub_won_count());
}

/* ---- play ------------------------------------------------------------------------------------- */
static int player_free(void)
{
    int hp = R(0x03E5);
    return R(0x03A0) == 0x04 && R(0x0441) == 0x38 && R(0x04B4) == 0 && !(hp & 0x80);
}
/* MM6's teleport out where he stands (38:923A; mm6_wily3h.c's beam_out), then CD84 */
static void beam_out(int s)
{
    mm6_controls_rearm(MM6_REARM_OUT);                               /* (his energy is full at every capsule: no mm6_coop_warp) */
    S.slot = (uint8_t)s;
    W_(0x060D, 0); W_(0x0624, 0);
    W_(0x05DF, 0); W_(0x05F6, 0); W_(0x05B1, 0); W_(0x05C8, 0);
    W_(0x0413, 0x92); W_(0x042A, 0x3A);
    if (trace()) fprintf(stderr, "[hub] capsule %d touched at %02X:%02X,%02X\n", s, R(0x046F), R(0x0486), R(0x04CB));
}
static int touch(void)                                               /* this player in a capsule: 1 */
{
    if (!player_free()) return 0;
    int page = R(0x046F), x = R(0x0486), y = R(0x04CB);
    for (int s = 0; s < s_slots; ++s) {
        if (slot_page(s) != page || abs(x - slot_x(s)) > 6 || abs(y - slot_stand(s)) > 2 || dark(s) || hidden(s)) continue;
        W_(0x0486, slot_x(s));                                       /* snapped to the capsule */
        beam_out(s);
        return 1;
    }
    return 0;
}
void mm6_hub_frame(void)
{
    if (!s_on || cyc_mod_isolated() || cur() != MM6X_HUB || R(0x51) != 0 || !S.live || R(0xF0) != 0) return;
    hide_guests();                                                   /* (a savestate loaded in the hall) */
    /* the teleport's rise ends at once */
    if (S.slot != NONE && R(0x03A0) == 0x04 && (R(0x0624) & 0x80) && R(0x04CB) >= 8 && R(0x04CB) < 0xF0) W_(0x04CB, 4);
    /* back from a rematch: READY cut, the beam moved to the capsule's x and down near the corridor */
    if (S.land && R(0x03A0) == 0x03) {
        unsigned c = (unsigned)R(0x0413) << 8 | R(0x042A);
        if (R(0x0486) != S.lx) { W_(0x0486, S.lx); W_(0x9F, S.lx); }
        if (c == 0x8DFD && R(0x05B1) > 1) W_(0x05B1, 1);
        else if (c != 0x8DFD && c != 0x8DE2 && R(0x04CB) <= 0x30 && R(0x04CB) < S.ly) { W_(0x04CB, S.ly); S.land = 0; }
    }
    /* $FB = 0: a scroll between floors runs. The camera ($56) is not asked: it stands between the floor's two
     * pages at most capsules */
    if (S.slot != NONE) mm6_beam_keep();
    if (S.slot != NONE || R(0xFB) == 0) return;
    static int go = -2;
    if (go == -2) { const char *e = getenv("MM6_HUB_GO"); go = e && *e ? atoi(e) : -1; }
    if (go >= 0 && player_free()) {                                                   /* QA: straight into one capsule (99: the exit) */
        int s = go == 99 ? EXIT_SLOT : -1;
        for (int i = 0; i < s_nrm && s < 0; ++i) if (order()[i] == go) s = i;
        go = -1;
        if (s >= 0 && !dark(s) && !hidden(s)) { beam_out(s); return; }
    }
    mm6_coop_touch(touch);
}

/* ---- no boss intro screen for the hall (3C:80C5, far call from 3F:F1A8) ----------------------------- */
static int on_boss_show(uint16_t addr)
{
    (void)addr;
    return s_on && !cyc_mod_isolated() && cur() == MM6X_HUB && R(0x51) == 0;   /* RTS */
}

/* ---- savestate ----------------------------------------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < (int)sizeof S) return -1;
    S.version = SS_VERSION;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && ((len == (int)sizeof S && in[0] == SS_VERSION) || (len == SS_LEN2 && in[0] == 2) || (len == SS_LEN1 && in[0] == 1))); }
static void reset(void) { memset(&S, 0, sizeof S); S.rm = S.back = S.slot = NONE; }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    reset();
    if (len) memcpy(&S, in, (size_t)len);
    return 1;
}
void mm6_hub_enable(int on)
{
    s_on = on;
    uint8_t keep[7], keep10[MM6_HUB_SAVE10], keep7 = S.won7; mm6_hub_save(keep); mm6_hub_save10(keep10);
    reset();
    mm6_hub_load(keep); mm6_hub_load10(keep10); S.won7 = keep7;
    nes_mod_set_function_hook_enabled("mm6.hub.boss-show", on);
}
void mm6_hub_register(void)
{
    reset();
    nes_mod_register_function_entry_plugin("mm6.hub.boss-show", 0x80C5, on_boss_show);
    nes_mod_register_savestate_hook("mm6.hub", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.hub", ss_valid);
}

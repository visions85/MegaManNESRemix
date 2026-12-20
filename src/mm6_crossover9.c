/* Mega Man 9 stages in the crossover (crossover stages 76-83 = MM9 stages st01-st08: magma hornet galaxy
 * tornado jewel splash plug concrete): terrain; blocks, items, enemies and bosses: mm6_enemies9x.c;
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
#include "mm6_crossover9.h"
#include "mm6_crossover.h"
#include "mm6_enemies9x.h"
#include "mm6_music9.h"
#include "mm6_shop.h"
#include "mm6_select.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define NST MM6X_MM9_STAGES
#define ROOM_ROWS 14
#define NPAL 16

typedef struct { uint8_t x, y; } RoomAt;                /* a cell of the room grid */
typedef struct {
    uint32_t fnv;                                       /* of the whole stNN.bin */
    int pages, door_page, door_row;                     /* door A: column 15 of door_page, rows door_row .. + 3 (MM6 rows) */
    int cp[2];                                          /* restart pages (spawn records 1 and 2) */
    int split[M4_MAX_PARTS - 1];                        /* M4Layout.split: MM6 has 256 32x32 blocks, the whole route needs more */
    int spawn_row[3];                                   /* the floor row (MM6 rows) under the start and the two restarts, column 8 */
    RoomAt at[M4_MAX_PAGES];
    uint32_t gates;                                     /* pages with a one-way gate at the right edge (GATE_L): the next is a room of its own */
} Route;
static const Route k_route[NST] = {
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
    /* Concrete Man (his gates, pages 8-11, are left out: the elephants lock the camera there): spawns (640, 1072), (2944, 848), (4736, 624); boss doors x 4600 and 4856 */
    [7] = {0xba01bc7cu, 24, 21, 8, {12, 22}, {13}, {12, 12, 12},
           {{2, 4}, {3, 4}, {4, 4}, {5, 4}, {6, 4}, {7, 4}, {7, 3}, {7, 2}, {8, 2}, {9, 2}, {10, 2}, {11, 2}, {11, 3}, {11, 4},
            {12, 4}, {13, 4}, {13, 3}, {13, 2}, {14, 2}, {15, 2}, {16, 2}, {17, 2}, {18, 2}, {19, 2}}},
};

enum { ROOM_PX = ROOM_ROWS * 16 };
static uint8_t *s_file[NST];
static uint32_t s_size[NST];
static uint8_t s_have[NST];
static M4Layout s_lay[NST];
static uint8_t s_chr[NST][0x1000];
static uint8_t s_pal[NST][M4_MAX_PAGES][16];            /* the 16 BG colours per page */
static uint8_t s_src[NST][M4_MAX_PAGES][16];            /* where a BG colour comes from: MM9 palette << 4 | colour, $FF nowhere */
static uint8_t s_free[NST][M4_MAX_PAGES];               /* bit r: neither the page nor the next of its section uses BG row r */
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
static int load_stage(int s, const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    long n = fseek(f, 0, SEEK_END) ? -1 : ftell(f);
    uint8_t *d = n > 0 && n < 0x100000 ? malloc((size_t)n) : NULL;
    int ok = d && !fseek(f, 0, SEEK_SET) && fread(d, 1, (size_t)n, f) == (size_t)n && fnv(d, (size_t)n) == k_route[s].fnv;
    fclose(f);
    if (!ok) { free(d); fprintf(stderr, "[crossover] %s is not Mega Man 9 (USA, WiiWare)'s stage file\n", path); return 0; }
    free(s_file[s]);
    s_file[s] = d; s_size[s] = (uint32_t)n;
    return 1;
}
int mm6_crossover_set_mm9_dir(const char *dir)
{
    static const char *const sub[] = {"", "/02_0000000d", "/game/02_0000000d"};
    int any = 0;
    for (int s = 0; s < NST; ++s) {
        if (!k_route[s].pages) continue;
        for (unsigned i = 0; i < sizeof sub / sizeof sub[0]; ++i) {
            char path[1024];
            if (snprintf(path, sizeof path, "%s%s/st%02x.bin", dir, sub[i], s + 1) < (int)sizeof path && load_stage(s, path)) {
                if (!any && snprintf(path, sizeof path, "%s%s", dir, sub[i]) < (int)sizeof path && mm6_en9x_load(path)) { mm6_shop_load(path); mm6_music9_load(path); }
                any = 1;
                break;
            }
        }
    }
    if (!any) fprintf(stderr, "[crossover] no usable Mega Man 9 stage files in %s\n", dir);
    return any;
}
int mm6_crossover_has_mm9(int s) { return s >= 0 && s < NST && s_file[s] != NULL; }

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
const uint8_t *mm6x9_palette(int s) { return s_pal[s][0]; }
int mm6x9_page_of(int s, int gx, int gy)
{
    for (int p = 0; s >= 0 && s < NST && s_have[s] && p < k_route[s].pages; ++p)
        if (k_route[s].at[p].x == gx && k_route[s].at[p].y == gy) return p;
    return -1;
}
int mm6x9_door_row(int s) { return s >= 0 && s < NST && s_have[s] ? k_route[s].door_row : -1; }
int mm6x9_cell(int s, int page, int x16, int y16, uint8_t tiles[4], uint8_t *pal)
{
    if (s < 0 || s >= NST || !s_have[s] || page < 0 || page >= s_lay[s].pages || x16 < 0 || x16 > 15 || y16 < 0 || y16 > 15) return -1;
    const Cell9 *c = &s_cell[s][page][y16][x16];
    if (tiles) memcpy(tiles, c->tile, 4);
    if (pal) *pal = c->pal;
    return c->attr;
}

static void add_exit(M4Obj *o, int kind) { if (o->n < 6) { o->kind[o->n] = (uint8_t)kind; o->dest[o->n++] = 0xFF; } }
/* pages -> sections (a row of rooms scrolls; another grid row, a gate or a boss door starts a new one) and scroll objects:
 * one per single-page section, else its first (x $40, may scroll right) and last page (x $C0, left) */
static int build_layout(int s)
{
    const Route *r = &k_route[s];
    M4Layout *L = &s_lay[s];
    memset(L, 0, sizeof *L);
    memset(L->page_of, -1, sizeof L->page_of);
    L->pages = r->pages; L->door_page = r->door_page; memcpy(L->split, r->split, sizeof L->split);
    for (int p = 0, n = 0; p < r->pages; ++p) {
        if (p && (r->at[p].y != r->at[p - 1].y || p > r->door_page || r->gates >> (p - 1) & 1)) ++n;
        L->section[p] = (int8_t)n; L->screen[p] = (int8_t)p; L->page_of[p] = (int8_t)p;
    }
    for (int cp = 0; cp < 2; ++cp) L->cp_trigger[cp] = L->cp_start[cp] = r->cp[cp];
    int dir = 0;                                        /* how the section was entered: 'U', 'D', 'R' */
    for (int f = 0, l; f < r->pages; f = l + 1) {
        for (l = f; l + 1 < r->pages && L->section[l + 1] == L->section[f]; ++l) {}
        int next = l + 1 == r->pages || l >= r->door_page ? 0 : r->gates >> l & 1 ? 'R' : r->at[l + 1].y < r->at[l].y ? 'U' : 'D';
        if (next && next != 'R' && r->at[l + 1].x != r->at[l].x) return 0;
        for (int p = f; p <= l; p = p == l ? l + 1 : l) {
            if (L->nobj == M4_MAX_OBJS) return 0;
            M4Obj *o = &L->obj[L->nobj++];
            o->page = (uint8_t)p; o->x = f == l ? 0x80 : p == f ? 0x40 : 0xC0;
            o->flags = f == l ? 0 : p == f ? 1 : 2;
            o->door = p == r->pages - 1 ? 3 : p == r->door_page ? 1 : p == r->door_page + 1 ? 2 : 0;
            if (p == l && next) add_exit(o, next == 'D' ? 1 : next == 'U' ? 2 : 5);
            if (p == f && dir && dir != 'R') add_exit(o, dir == 'D' ? 4 : 3);
        }
        dir = next;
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

/* an MM9 colour of the background. Its sky (11,18,31) is as near to $22 as to $21 in the select screen's table, but
 * shown, $22 is purple: $21 */
static uint8_t bg_color(unsigned c) { return (c >> 1 & 0x7FFF) == (11u << 10 | 18u << 5 | 31u) ? 0x21 : mm6_select_mm9_color(c); }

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
static int rows_for(int pages, const uint16_t need[M4_MAX_PAGES], int8_t row[NPAL])
{
    uint16_t clash[NPAL] = {0};
    unsigned all = 0;
    for (int p = 0; p < pages; ++p) {
        unsigned m = need[p];
        if (p + 1 < pages) m |= need[p + 1];            /* side by side, or in view while a room change scrolls */
        for (int q = 0; q < NPAL; ++q) if (need[p] >> q & 1 || (p + 1 < pages && need[p + 1] >> q & 1)) clash[q] |= (uint16_t)m;
        all |= need[p];
    }
    for (int q = 0; q < NPAL; ++q) { clash[q] &= (uint16_t)~(1u << q); row[q] = -1; }
    return place(all, clash, row);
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
/* Rows per page: one row per palette for the whole stage when that works, else a palette keeps its row only while it is in
 * view from page to page (always possible with at most four palettes in each pair of neighbouring pages). Some pairs have five:
 * the palette with the fewest cells in the pair gives them to the nearest other one of its page. */
static int fit_palettes(int s, uint16_t need[M4_MAX_PAGES], uint8_t pal9[M4_MAX_PAGES][16][16], const uint16_t colour[NPAL][4], int8_t row[M4_MAX_PAGES][NPAL])
{
    const int pages = s_lay[s].pages;
    int8_t one[NPAL];
    for (int bp = 0; bp + 1 < pages; ++bp) {
        unsigned pair;
        while (bits(pair = (unsigned)need[bp] | need[bp + 1]) > 4) {
            int bq = -1, bn = 0;
            for (int q = 0; q < NPAL; ++q) {
                if (!(pair >> q & 1)) continue;
                int n = cells_of(pal9[bp], q) + cells_of(pal9[bp + 1], q);
                if (bq < 0 || n < bn) { bq = q; bn = n; }
            }
            for (int p = bp; p <= bp + 1; ++p) {
                if (!(need[p] >> bq & 1)) continue;
                unsigned from = need[p] & ~(1u << bq);
                if (!from) from = pair & ~(1u << bq);
                int to = -1, best = 0;
                for (int q = 0; q < NPAL; ++q) {
                    if (!(from >> q & 1)) continue;
                    int d = 0;
                    for (int i = 1; i < 4; ++i) d += mm9_dist(colour[bq][i], colour[q][i]);
                    if (to < 0 || d < best) { to = q; best = d; }
                }
                if (getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM9 stage %d page %d: %d cells of palette %d shown in palette %d\n", s + 1, p, cells_of(pal9[p], bq), bq, to);
                for (int i = 0; i < 16 * 16; ++i) if (pal9[p][i >> 4][i & 15] == bq) pal9[p][i >> 4][i & 15] = (uint8_t)to;
                need[p] = (uint16_t)((need[p] & ~(1u << bq)) | 1u << to);
            }
        }
    }
    if (rows_for(pages, need, one)) {
        for (int p = 0; p < pages; ++p) for (int q = 0; q < NPAL; ++q) row[p][q] = need[p] >> q & 1 ? one[q] : -1;
        return 1;
    }
    int8_t last[NPAL];                                  /* the row a palette had before: taken again when free (fewer blocks) */
    memset(last, -1, sizeof last); memset(row, -1, M4_MAX_PAGES * NPAL);
    for (int p = 0; p < pages; ++p) {
        unsigned taken = 0, fresh = 0;
        for (int q = 0; q < NPAL; ++q) {
            if (p && need[p - 1] >> q & 1) taken |= 1u << row[p - 1][q];
            if (!(need[p] >> q & 1)) continue;
            if (p && need[p - 1] >> q & 1) row[p][q] = row[p - 1][q];
            else fresh |= 1u << q;
        }
        for (int pass = 0; pass < 2; ++pass)
            for (int q = 0; q < NPAL; ++q) {
                if (!(fresh >> q & 1) || row[p][q] >= 0) continue;
                int at = pass ? 0 : last[q];
                while (pass && at < 4 && taken >> at & 1) ++at;
                if (at < 0 || at > 3 || taken >> at & 1) { if (pass) return 0; continue; }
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

static uint16_t s_breaks[M4_MAX_PAGES][16];             /* Hornet Man's placed blocks, a bit per cell */
/* Jewel Man's mini-boss room (page 11): shutters, rows 10-13, at the right edge of the page before and of its own */
static int shutter(int s, int page, int y16) { return s == 4 && (page == 10 || page == 11) && y16 >= 10 && y16 < 14; }
/* Hornet Man's mini-boss room (page 10): 3 x 2 blocks of its spike floor open when it is beaten ($C6-$CB, the list at
 * $802621B8); the last row is there twice, and once more as the top of the page below */
enum { HATCH_PAGE = 10, HATCH_X = 1, HATCH_Y = 13, HATCH_OPEN = 0xC6 };
static Cell9 s_hatch[6];
static int hatch(int s, int page, int x16, int y16) { return s == 1 && page == HATCH_PAGE && y16 >= HATCH_Y && x16 >= HATCH_X && x16 < HATCH_X + 3; }
int mm6x9_alt(int s, int page, int x16, int y16, uint8_t tiles[4], uint8_t *pal)
{
    if (!hatch(s, page, x16, y16)) return 0;
    const Cell9 *c = &s_hatch[(y16 > HATCH_Y ? 3 : 0) + x16 - HATCH_X];
    memcpy(tiles, c->tile, 4); *pal = c->pal;
    return 1;
}
int mm6x9_switch(int s, int page, int x16, int y16)
{
    if (hatch(s, page, x16, y16)) return M9_SW_HATCH;
    if (s == 1 && s_breaks[page][y16] >> x16 & 1) return M9_SW_BREAK;
    return x16 == 15 && shutter(s, page, y16) ? M9_SW_SHUT : 0;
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

static void build_cycles(int s);
static int build_stage(int s)
{
    const Route *r = &k_route[s];
    uint32_t n0, n1, n6;
    const uint8_t *s0 = section(s, 0, &n0), *s1 = section(s, 1, &n1), *s6 = section(s, 6, &n6);
    if (!s0 || !s1 || !s6 || n0 < 12 || n1 < 20 || n6 < 8 || !build_layout(s)) return 0;
    uint32_t blocks = be32(s0), attrs = be32(s0 + 4), rooms = be32(s0 + 8), tiles = be16(s1 + 4) * 8u, g0 = be32(s6);
    if (blocks > attrs || attrs > rooms || rooms > n0 || 20 + tiles > n1 || g0 + 4 > n6) return 0;
    const uint32_t nblock = (attrs - blocks) / 8 < (rooms - attrs) / 2 ? (attrs - blocks) / 8 : (rooms - attrs) / 2;
    const uint32_t nroom = (n0 - rooms) / (16 * ROOM_ROWS * 2);
    const uint8_t *grid = s6 + g0 + 4;
    const unsigned stride = s6[g0], w = s6[g0 + 2], h = s6[g0 + 3];
    if (w > stride || g0 + 4 + stride * h > n6) return 0;

    memset(s_chr[s], 0, sizeof s_chr[s]);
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
    for (int p = 0; p < r->pages; ++p) {
        if (r->at[p].x >= w || r->at[p].y >= h) return 0;
        int above = (p && r->at[p - 1].x == r->at[p].x && r->at[p - 1].y + 1 == r->at[p].y) ||
                    (p + 1 < r->pages && r->at[p + 1].x == r->at[p].x && r->at[p + 1].y + 1 == r->at[p].y);
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                int gy = r->at[p].y, ry = y - 1;
                if (ry < 0) { ry = 0; if (above) { --gy; ry = ROOM_ROWS - 1; } }
                if (ry >= ROOM_ROWS) ry = ROOM_ROWS - 1;
                uint32_t room = grid[(unsigned)gy * stride + r->at[p].x];
                if (room >= nroom) return 0;
                uint32_t b = be16(s0 + rooms + room * (16 * ROOM_ROWS * 2) + (uint32_t)(ry * 16 + x) * 2);
                /* Hornet Man: blocks that MM9 places as objects, and writes into the map when they come into view */
                for (int n = 0; n < nbaked; ++n)
                    if (baked[n][0] >> 4 == r->at[p].x * 16 + x && baked[n][1] >> 4 == gy * ROOM_ROWS + ry && b < nblock && be16(s0 + attrs + b * 2) != 0x31) { b = 0x150; s_breaks[p][y] |= (uint16_t)(1u << x); }
                if (hatch(s, p - 1, x, y + HATCH_Y + 1) && !y) b = HATCH_OPEN + 3u + (unsigned)(x - HATCH_X);
                if (b >= nblock) return 0;
                Cell9 *c = &s_cell[s][p][y][x];
                c->attr = (uint16_t)be16(s0 + attrs + b * 2);
                /* the half of a boss shutter on the far side of the page edge: MM6's door is one cell wide */
                if (x == 0 && ((p > r->door_page && y >= r->door_row && y < r->door_row + 4) || (p && shutter(s, p - 1, y)))) c->attr &= M9_WATER;
                block9[p][y][x] = b;
                used9[p][y][x] = 0;
                int pal = -1;
                for (int q = 0; q < 4; ++q) {
                    unsigned v = be16(s0 + blocks + b * 8 + (unsigned)q * 2), t = v >> 6;
                    if (t * 32 + 32 > tiles) return 0;
                    unsigned m = 0;
                    for (int i = 0; i < 32; ++i) { uint8_t two = s1[20 + t * 32 + (unsigned)i]; m |= 1u << (two >> 4) | 1u << (two & 15); }
                    if (!(m >> 1)) continue;            /* blank: any palette */
                    used9[p][y][x] |= (uint16_t)m;
                    if (pal >= 0 && pal != (int)(v & 15)) return 0;   /* one palette per 16x16 (true of every MM9 stage) */
                    pal = (int)(v & 15);
                }
                pal9[p][y][x] = (uint8_t)(pal < 0 ? 0xFF : pal);
                if (pal >= 0) in_pal[pal] |= used9[p][y][x];
            }
    }
    /* Colours. A tile's are 0 (the backdrop) and 1-3, but Magma's and Tornado's palettes have a fourth: a colour that
     * looks like the backdrop becomes 0, and what still does not fit in one palette goes to a second one (q + 8). */
    uint8_t slot[NPAL][16];
    uint16_t colour[NPAL][4];
    uint8_t source[NPAL][4];                            /* the same colours' places in the file: palette << 4 | colour */
    memset(source, 0xFF, sizeof source);
    memset(slot, 0, sizeof slot); memset(colour, 0, sizeof colour);
    for (unsigned q = 0; q < NPAL; ++q) {
        for (int i = 1; i < 4; ++i) { slot[q][i] = (uint8_t)i; colour[q][i] = q < npals ? (uint16_t)be16(pals + 32 * q + 2 * i) : 0; source[q][i] = (uint8_t)(q << 4 | (unsigned)i); }
        if (!in_pal[q]) continue;
        if (q >= npals) return 0;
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
        if (bits(set[0]) > 3 || bits(set[1]) > 3 || (two && (q >= 8 || in_pal[q + 8]))) return 0;
        for (int k = 0; k <= two; ++k) {
            memset(slot[q + 8u * (unsigned)k], 0, 16); memset(colour[q + 8u * (unsigned)k], 0, sizeof colour[0]); memset(source[q + 8u * (unsigned)k], 0xFF, sizeof source[0]);
            for (int i = 1, n = 1; i < 16; ++i) if (set[k] >> i & 1) { colour[q + 8u * (unsigned)k][n] = (uint16_t)be16(pals + 32 * q + 2 * i); source[q + 8u * (unsigned)k][n] = (uint8_t)(q << 4 | (unsigned)i); slot[q + 8u * (unsigned)k][i] = (uint8_t)n++; }
        }
        for (int p = 0; two && p < r->pages; ++p)
            for (int i = 0; i < 256; ++i)
                if (pal9[p][i >> 4][i & 15] == q && (used9[p][i >> 4][i & 15] & ~none) >> 4) pal9[p][i >> 4][i & 15] = (uint8_t)(q + 8);
    }
    for (int p = 0; p < r->pages; ++p)
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                int pal = pal9[p][y][x];
                for (int q = 0; q < 4; ++q) {
                    unsigned v = be16(s0 + blocks + block9[p][y][x] * 8 + (unsigned)q * 2);
                    int id = pal == 0xFF ? 0 : add_tile(s, s1 + 20 + (v >> 6) * 32, v & 0x30, slot[pal], &ntiles);
                    if (id < 0) return 0;
                    s_cell[s][p][y][x].tile[q] = (uint8_t)id;
                }
                if (pal != 0xFF && y < 15) need[p] |= (uint16_t)(1u << pal);
            }
    uint8_t hpal[6];
    for (unsigned i = 0; s == 1 && i < 6; ++i) {
        if (HATCH_OPEN + i >= nblock) return 0;
        hpal[i] = 0;
        for (unsigned q = 0; q < 4; ++q) {
            unsigned v = be16(s0 + blocks + (HATCH_OPEN + i) * 8 + q * 2);
            if (v >> 6) hpal[i] = (uint8_t)(v & 15);    /* (palettes of three colours: no second one) */
            int id = v >> 6 ? add_tile(s, s1 + 20 + (v >> 6) * 32, v & 0x30, slot[v & 15], &ntiles) : 0;
            if (id < 0) return 0;
            s_hatch[i].tile[q] = (uint8_t)id;
        }
    }
    s_ntiles[s] = ntiles;
    int8_t row[M4_MAX_PAGES][NPAL];
    if (!fit_palettes(s, need, pal9, colour, row)) return 0;
    build_palettes(s, npals ? be16(pals) : 0, need, colour, source, row);
    build_cycles(s);
    for (int p = 0; p < r->pages; ++p)
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                int q = pal9[p][y][x];
                s_cell[s][p][y][x].pal = (uint8_t)(q == 0xFF || row[p][q] < 0 ? 0 : row[p][q]);
            }
    for (int i = 0; s == 1 && i < 6; ++i) s_hatch[i].pal = (uint8_t)(row[HATCH_PAGE][hpal[i]] < 0 ? 0 : row[HATCH_PAGE][hpal[i]]);
    if (s == 0) { build_lava(s); ntiles = s_ntiles[s]; }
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
static const char *const k_front_hook[4] = {"mm6.mm9.front0", "mm6.mm9.front1", "mm6.mm9.front2", "mm6.mm9.front3"};
int mm6x9_build(void)
{
    int any = 0;
    for (int s = 0; s < NST; ++s) {
        s_have[s] = (uint8_t)(s_file[s] && build_stage(s));
        if (s_file[s] && !s_have[s]) fprintf(stderr, "[crossover] MM9 stage %d: layout does not fit MM6\n", s + 1);
        any |= s_have[s];
    }
    for (int i = 0; i < 4; ++i) nes_mod_set_function_hook_enabled(k_front_hook[i], any);
    return any;
}

/* MM6's first floor test of the teleport (3F:E092, feet + $0B): in the cell above the spawn's floor on the pages
 * MM9 spawns on, else (QA jumps) above the first floor or ladder top at or below Y $70, then from the top */
uint8_t mm6x9_beam_y(int s, int page, int (*solid_top)(int s, int page, int x16, int y16))
{
    if (s < 0 || s >= NST || !s_have[s]) return 0x70;
    const Route *r = &k_route[s];
    int from = page == 0 ? r->spawn_row[0] : page == r->cp[0] ? r->spawn_row[1] : page == r->cp[1] ? r->spawn_row[2] : 7;
    for (int pass = 0; pass < 2; ++pass, from = 1)
        for (int y16 = from; y16 < 15; ++y16)
            if ((solid_top(s, page, 8, y16) && !solid_top(s, page, 8, y16 - 1)) || mm6x9_cell(s, page, 8, y16, NULL, NULL) == M9_LTOP) {
                int y = y16 * 16 - 0x0B - 15;
                return (uint8_t)(y < 0x20 ? 0x20 : y);
            }
    return 0x70;
}

/* ---- moving colours ------------------------------------------------------------- */
/* MM9 moves its water, lava and lights with palette cycles. Sections 4 and 5 of stNN.bin: u32 offsets, a set each.
 * - 4, the colours: u8 frames, first and last colour, 0; then the frames' colours (u16 as the palettes').
 * - 5, when: u16 offsets (from the set), a sequence each, of u8 frame, u8 ticks; ticks $FE starts again, $FF stays.
 * Which palette a set colours is in the DOL (the stages' handlers $8009F900-$800A3300, call $800BB4E8). Splash Woman's third set
 * has no such call. Three sets do not simply run:
 * - DEPTH (Splash Woman's water, map $802785BC): the frame is the room's depth;
 * - STORM (Tornado Man's clouds, zone map $802775F8): the sequence goes with the sky: clear, storm, night;
 * - LIGHTS (Plug Man, $800A1860): out in the rooms x 8-17, y 2-3 of the grid: sequence 0 on, 2 going out, 1 out, 3 coming on. */
enum { CY_RUN, CY_DEPTH, CY_STORM, CY_LIGHTS };
typedef struct { uint8_t stage, set, pal, kind; } CycleAt;
static const CycleAt k_cycle[] = {
    {0, 0, 2, CY_RUN}, {0, 1, 4, CY_RUN}, {2, 0, 2, CY_RUN}, {2, 1, 3, CY_RUN}, {2, 2, 4, CY_RUN}, {3, 0, 4, CY_RUN}, {3, 1, 1, CY_RUN},
    {3, 2, 2, CY_STORM}, {3, 3, 5, CY_RUN}, {4, 0, 0, CY_RUN}, {4, 1, 2, CY_RUN}, {5, 0, 0, CY_RUN}, {5, 1, 2, CY_DEPTH}, {6, 0, 3, CY_RUN},
    {6, 1, 4, CY_RUN}, {6, 2, 0, CY_LIGHTS}, {6, 3, 1, CY_LIGHTS}, {6, 4, 2, CY_LIGHTS}, {7, 0, 4, CY_RUN}, {7, 1, 5, CY_RUN},
};
enum { NCYCLE = sizeof k_cycle / sizeof k_cycle[0], FADE_OUT = 2, FADE_IN = 3 };
typedef struct { uint8_t ok, frames, first, last; const uint8_t *colour, *seq, *end; } Cycle;
static Cycle s_cycle[NCYCLE];
static const uint8_t k_depth[27] = {0, 0, 0, 0, 1, 1, 1, 2, 2, 3, 3, 3, 3, 3, 3, 2, 1, 1, 1};
/* Tornado Man's skies ($802778A4; 5-5-5): clear, two steps to night, night, storm. A change goes through those between. */
enum { SKY_CLEAR = 0, SKY_NIGHT = 3, SKY_STORM = 4, SKY_STEP = 16 };
static const uint16_t k_sky[5] = {0x01DD, 0x2013, 0x0CEB, 0x0000, 0x0CEB};
static struct { uint16_t t, lights_t; uint8_t stage, page, lights, sky, sky_t, pad; } A = {.stage = 0xFF};

static void build_cycles(int s)
{
    uint32_t n4, n5;
    const uint8_t *c4 = section(s, 4, &n4), *c5 = section(s, 5, &n5);
    for (int i = 0; i < NCYCLE; ++i) {
        const unsigned at = 4u * k_cycle[i].set;
        Cycle *c = &s_cycle[i];
        if (k_cycle[i].stage != s) continue;
        memset(c, 0, sizeof *c);
        if (!c4 || !c5 || at + 4 > n4 || at + 4 > n5) continue;
        uint32_t a = be32(c4 + at), b = be32(c5 + at);
        if (a + 4 > n4 || b + 2 > n5) continue;
        c->frames = c4[a]; c->first = c4[a + 1]; c->last = c4[a + 2];
        c->colour = c4 + a + 4; c->seq = c5 + b; c->end = c5 + n5;
        c->ok = c->first <= c->last && a + 4 + 2u * c->frames * (c->last - c->first + 1u) <= n4;
        if (!c->ok) fprintf(stderr, "[crossover] MM9 stage %d: palette cycle %d not usable\n", s + 1, k_cycle[i].set);
    }
}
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
static int dark(int page) { const RoomAt r = k_route[6].at[page]; return r.x >= 8 && r.x < 18 && (r.y == 2 || r.y == 3); }
/* a frame of the stage's clocks */
static void cycles_step(int s, int page)
{
    const int jump = A.stage != s || abs(page - A.page) > 1;
    if (A.stage != s) A.t = 0;
    A.stage = (uint8_t)s; A.page = (uint8_t)page;
    /* MM6's NMI sends graphics ($84 rows left, 3E:C79C) only in frames without a palette upload ($46). Galaxy Man's grid has new
     * colours in every frame: a restart waited for its graphics forever. So the clock stands still while there are any. */
    if (!R(0x84)) ++A.t;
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
}
/* the 16 BG colours of the page now */
static void page_colours(int s, int page, uint8_t out[16])
{
    memcpy(out, s_pal[s][page], 16);
    if (s == 3) for (int i = 0; i < 16; i += 4) out[i] = bg_color((unsigned)k_sky[A.sky] << 1);
    for (int n = 0; n < NCYCLE; ++n) {
        const Cycle *c = &s_cycle[n];
        if (k_cycle[n].stage != s || !c->ok) continue;
        int over, f = k_cycle[n].kind == CY_DEPTH ? k_depth[page] : k_cycle[n].kind == CY_STORM ? cycle_frame(c, A.sky == SKY_CLEAR || A.sky == 1 ? 0 : A.sky == SKY_STORM ? 1 : 2, A.t, &over) :
                      k_cycle[n].kind == CY_LIGHTS ? cycle_frame(c, A.lights, A.lights_t, &over) : cycle_frame(c, 0, A.t, &over);
        if (f >= c->frames) continue;
        for (int i = 0; i < 16; ++i) {
            const int src = s_src[s][page][i], k = src & 15;
            if (src == 0xFF || src >> 4 != k_cycle[n].pal || k < c->first || k > c->last) continue;
            out[i] = bg_color(be16(c->colour + 2 * (f * (c->last - c->first + 1) + k - c->first)));
        }
    }
}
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
    const int s = mm6x_mm9_stage(mm6_crossover_current());
    int front = 0, other = 0;
    if (s < 0 || !s_have[s] || x < 0 || R(0x51) != 0) return 0;
    for (int i = 0; i < 4; ++i) {
        const int cx = x + (i & 1 ? 7 : 0), cy = y + (i & 2 ? 7 : 0);
        uint8_t t[4];
        if (cy < 0 || cy >= 240) continue;
        const int a = mm6x9_cell(s, cx >> 8, cx >> 4 & 15, cy >> 4, t, NULL);
        if (a < 0) continue;
        const int w = (i & 1 ? (cx & 15) < 7 ? (cx & 15) + 1 : 8 : (cx & 15) > 8 ? 16 - (cx & 15) : 8) * (i & 2 ? (cy & 15) < 7 ? (cy & 15) + 1 : 8 : (cy & 15) > 8 ? 16 - (cy & 15) : 8);
        if (a & M9_FRONT) front += w;
        else if (t[(cy >> 3 & 1) * 2 + (cx >> 3 & 1)]) other += w;
    }
    return front && front >= other;
}
/* MM6's sprite pass has just written a part of an object (the OAM offset + 4 in X) */
static int on_part9(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated() || mm6x_mm9_stage(mm6_crossover_current()) < 0 || R(0x58)) return 0;   /* (not while a room change scrolls) */
    CycModRegs r;
    cyc_mod_regs(&r);
    const int o = (r.x + 252) & 255;
    if (R(0x0200 + o) < 0xF0 && mm6x9_front((R(0x57) << 8 | R(0x56)) + R(0x0203 + o), R(0x0200 + o) + 1)) W(0x0202 + o, R(0x0202 + o) | 0x20);
    return 0;
}
void mm6x9_register(void)
{
    static const uint16_t at[4] = {0xE349, 0xE387, 0xE3C6, 0xE40E};
    for (int i = 0; i < 4; ++i) nes_mod_register_function_entry_plugin(k_front_hook[i], at[i], on_part9);
    nes_mod_register_savestate_hook("mm6.mm9.colours", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.mm9.colours", ss_valid);
}

/* ---- runtime ------------------------------------------------------------------ */
/* The BG colours follow from the camera's page, the clocks above and MM6's own palette RAM. */
void mm6x9_frame(int k)
{
    int s = mm6x_mm9_stage(k);
    if (s < 0 || !s_have[s] || cyc_mod_isolated() || R(0x51) != 0) return;
    /* in play: a scroll object, or the player (MM6 types 3 / 4); not on the weapon-get screen */
    if ((R(0x03A0 + 0x16) != 0x80 && R(0x03A0) != 0x03 && R(0x03A0) != 0x04) || R(0x0698)) return;
    const M4Layout *L = &s_lay[s];
    int page = R(0x57), changed = 0;
    if (page >= L->pages) return;
    uint8_t now[16];
    cycles_step(s, page);
    page_colours(s, page, now);
    for (int i = 0; i < 16; ++i)
        if (!(s_free[s][page] >> (i >> 2) & 1 && i & 3) && (R(0x0360 + i) & 0x3F) != now[i]) { W(0x0360 + i, now[i]); changed = 1; }
    if (R(0x0370) != now[0]) { W(0x0370, now[0]); changed = 1; }   /* MM6 uploads it after the BG's */
    if (changed) W(0x46, 1);
    /* checkpoints: MM6 restarts at $0684 (0 = the stage start) */
    for (int cp = 0; cp < 2; ++cp)
        if (page == L->cp_trigger[cp] && R(0x0684) < L->cp_start[cp]) { W(0x0684, L->cp_start[cp]); W(0x0685, 0); W(0x0686, 0); }
}

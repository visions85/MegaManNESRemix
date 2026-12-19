/* Mega Man 9 stages in the crossover (crossover stages 76-83 = MM9 stages st01-st08: magma hornet galaxy
 * tornado jewel splash plug concrete). Only Concrete Man has a route so far; terrain, and its
 * blocks, items and enemies (mm6_enemies9x.c); no MM9 boss or music yet: MM6's stock boss waits in the boss room.
 *
 * The data: --mm9-dir DIR, the player's own unpacked MM9 (WiiWare, USA) stage files, read at start and
 * checked by FNV. Nothing of them is in this source, which holds offsets and the decoded routes only.
 *
 * stNN.bin (big-endian): u32 count, then count + 1 section offsets stored << 1 (bit 0 a flag).
 * - section 0: three u32 offsets: blocks (4 u16 TL TR BL BR: tile << 6 | flips (bit 4 x, bit 5 y) |
 *   palette), a u16 collision attribute per block, rooms of 16 x 14 u16 block numbers;
 * - section 1: 20-byte header (u16 at 4 = tile bytes / 8), 4bpp 8x8 tiles (high nibble left), then
 *   32-byte palettes, RGB565 (NES-like: colours 0-3);
 * - section 6: u32 offset, then stride, filler room, width, height and the room grid.
 * Collision attributes (seen in st08, read off the map): 0 air, 1 solid, 2 ladder, 3 ladder top, $801 spikes;
 * bit $200 = drawn in front of the player (bushes, waterfalls, the false floor blocks), solid with bit 0. The
 * front drawing has no MM6 counterpart yet: the player is shown before those cells.
 *
 * The route (k_route): the rooms of the grid the player goes through, in order. MM9's camera gates (wsc_nrm.bin
 * types 0105xxxx) and spawn records (DOL $802711D4: camera x, y, player x, y, facing) give it.
 * An MM9 room is 14 rows, an MM6 page 15: the rooms sit one row down, and row 0 repeats the row above:
 * the bottom row of the room above when the route goes there (so ladders run through), else the room's own
 * top row. Row 15 (off screen) repeats the bottom row.
 *
 * Blocks: the route needs more 32x32 blocks than MM6's 256, so it is converted in two parts, each with the pages on
 * both sides of the split; mm6_crossover.c points the stage's TSA/map aliases at the part of the camera's page.
 *
 * Palettes: MM9 stages use more than 4 BG palettes, but few per room. build_palettes gives each a BG row such
 * that no page, and no two pages that can be on screen together, need two palettes in one row; mm6x9_frame loads
 * the rows of the page the camera is on, and leaves a row the page does not use as it is: the page left behind is
 * still in view while a room change scrolls. */
#include "mm6_crossover9.h"
#include "mm6_crossover.h"
#include "mm6_enemies9x.h"
#include "mm6_shop.h"
#include "mm6_select.h"
#include "cyc_mod.h"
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
    int split;                                          /* M4Layout.split: MM6 has 256 32x32 blocks, the whole route needs more */
    int spawn_row;                                      /* the floor row under the spawns (MM6 rows), column 8 */
    RoomAt at[M4_MAX_PAGES];
} Route;
static const Route k_route[NST] = {
    /* Concrete Man: spawns (640, 1072), (2944, 848), (4736, 624); boss doors x 4600 and 4856 */
    [7] = {0xba01bc7cu, 24, 21, 8, {12, 22}, 13, 12,
           {{2, 4}, {3, 4}, {4, 4}, {5, 4}, {6, 4}, {7, 4}, {7, 3}, {7, 2}, {8, 2}, {9, 2}, {10, 2}, {11, 2}, {11, 3}, {11, 4},
            {12, 4}, {13, 4}, {13, 3}, {13, 2}, {14, 2}, {15, 2}, {16, 2}, {17, 2}, {18, 2}, {19, 2}}},
};

static uint8_t *s_file[NST];
static uint32_t s_size[NST];
static uint8_t s_have[NST];
static M4Layout s_lay[NST];
static uint8_t s_chr[NST][0x1000];
static uint8_t s_pal[NST][M4_MAX_PAGES][16];            /* the 16 BG colours per page */
static uint8_t s_free[NST][M4_MAX_PAGES];               /* bit r: neither the page nor the next of its section uses BG row r */
typedef struct { int16_t attr; uint8_t tile[4], pal; } Cell9;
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
                if (!any && snprintf(path, sizeof path, "%s%s", dir, sub[i]) < (int)sizeof path && mm6_en9x_load(path)) mm6_shop_load(path);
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
/* pages -> sections (a row of rooms scrolls; another grid row or a boss door starts a new one) and scroll objects:
 * one per single-page section, else its first (x $40, may scroll right) and last page (x $C0, left) */
static int build_layout(int s)
{
    const Route *r = &k_route[s];
    M4Layout *L = &s_lay[s];
    memset(L, 0, sizeof *L);
    memset(L->page_of, -1, sizeof L->page_of);
    L->pages = r->pages; L->door_page = r->door_page; L->split = r->split;
    for (int p = 0, n = 0; p < r->pages; ++p) {
        if (p && (r->at[p].y != r->at[p - 1].y || p > r->door_page)) ++n;
        L->section[p] = (int8_t)n; L->screen[p] = (int8_t)p; L->page_of[p] = (int8_t)p;
    }
    for (int cp = 0; cp < 2; ++cp) L->cp_trigger[cp] = L->cp_start[cp] = r->cp[cp];
    int dir = 0;                                        /* how the section was entered: 'U', 'D', 'R' */
    for (int f = 0, l; f < r->pages; f = l + 1) {
        for (l = f; l + 1 < r->pages && L->section[l + 1] == L->section[f]; ++l) {}
        int next = l + 1 == r->pages || l >= r->door_page ? 0 : r->at[l + 1].y < r->at[l].y ? 'U' : 'D';
        if (next && r->at[l + 1].x != r->at[l].x) return 0;
        for (int p = f; p <= l; p = p == l ? l + 1 : l) {
            if (L->nobj == M4_MAX_OBJS) return 0;
            M4Obj *o = &L->obj[L->nobj++];
            o->page = (uint8_t)p; o->x = f == l ? 0x80 : p == f ? 0x40 : 0xC0;
            o->flags = f == l ? 0 : p == f ? 1 : 2;
            o->door = p == r->pages - 1 ? 3 : p == r->door_page ? 1 : p == r->door_page + 1 ? 2 : 0;
            if (p == l && next) add_exit(o, next == 'D' ? 1 : 2);
            if (p == f && dir) add_exit(o, dir == 'D' ? 4 : 3);
        }
        dir = next;
    }
    return 1;
}

/* BG tile for MM9 tile t with the flips of its block word: allocated on first use (tile 0 stays blank) */
static int add_tile(int s, const uint8_t *src, unsigned flips, int *n)
{
    uint8_t t[16];
    for (int y = 0; y < 8; ++y) {
        uint8_t lo = 0, hi = 0;
        for (int x = 0; x < 8; ++x) {
            int sx = flips & 0x10 ? 7 - x : x, sy = flips & 0x20 ? 7 - y : y;
            int c = src[sy * 4 + sx / 2] >> (sx & 1 ? 0 : 4) & 15;
            if (c > 3) return -1;                       /* not a 4-colour tile */
            lo = (uint8_t)(lo << 1 | (c & 1)); hi = (uint8_t)(hi << 1 | c >> 1);
        }
        t[y] = lo; t[y + 8] = hi;
    }
    for (int i = 0; i < *n; ++i) if (!memcmp(s_chr[s] + i * 16, t, 16)) return i;
    if (*n == 256) return -1;
    memcpy(s_chr[s] + *n * 16, t, 16);
    return (*n)++;
}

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
static int build_palettes(int s, const uint16_t need[M4_MAX_PAGES], const uint8_t *pals, unsigned npals, int8_t row[NPAL])
{
    const M4Layout *L = &s_lay[s];
    uint16_t clash[NPAL] = {0};
    unsigned all = 0;
    for (int p = 0; p < L->pages; ++p) {
        unsigned m = need[p];
        if (p + 1 < L->pages) m |= need[p + 1];         /* side by side, or in view while a room change scrolls */
        for (int q = 0; q < NPAL; ++q) if (need[p] >> q & 1 || (p + 1 < L->pages && need[p + 1] >> q & 1)) clash[q] |= (uint16_t)m;
        all |= need[p];
    }
    for (int q = 0; q < NPAL; ++q) { clash[q] &= (uint16_t)~(1u << q); row[q] = -1; }
    if (npals < NPAL && all >> npals) return 0;
    if (!place(all, clash, row)) return 0;
    for (int p = 0; p < L->pages; ++p)
        for (int r = 0; r < 4; ++r) {
            unsigned used = need[p] | (p + 1 < L->pages && L->section[p + 1] == L->section[p] ? need[p + 1] : 0);
            int in_row = 0;
            for (int q = 0; q < NPAL; ++q) in_row |= row[q] == r && (used >> q & 1);
            s_free[s][p] = (uint8_t)((r ? s_free[s][p] : 0) | (in_row ? 0 : 1 << r));
            /* the page's own palette in the row, else that of the nearest page ahead, else behind */
            int from = -1;
            for (int d = 0; d < L->pages && from < 0; ++d)
                for (int q = 0; q < NPAL; ++q) if (row[q] == r && p + d < L->pages && (need[p + d] >> q & 1)) from = q;
            for (int d = 1; d < L->pages && from < 0; ++d)
                for (int q = 0; q < NPAL; ++q) if (row[q] == r && p - d >= 0 && (need[p - d] >> q & 1)) from = q;
            uint8_t *c = s_pal[s][p] + r * 4;
            c[0] = 0x0F;
            for (int i = 1; i < 4; ++i) {
                unsigned v = from < 0 ? 0 : be16(pals + 32 * from + 2 * i);
                c[i] = mm6_select_nes_color((int)(v >> 11) * 255 / 31, (int)(v >> 5 & 63) * 255 / 63, (int)(v & 31) * 255 / 31);
            }
        }
    return 1;
}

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
                if (b >= nblock) return 0;
                Cell9 *c = &s_cell[s][p][y][x];
                c->attr = (int16_t)be16(s0 + attrs + b * 2);
                /* the half of a boss shutter on the far side of the page edge: MM6's door is one cell wide */
                if (p > r->door_page && x == 0 && y >= r->door_row && y < r->door_row + 4) c->attr = M9_AIR;
                int pal = -1;
                for (int q = 0; q < 4; ++q) {
                    unsigned v = be16(s0 + blocks + b * 8 + (unsigned)q * 2), t = v >> 6;
                    if (t * 32 + 32 > tiles) return 0;
                    int id = add_tile(s, s1 + 20 + t * 32, v & 0x30, &ntiles);
                    if (id < 0) return 0;
                    c->tile[q] = (uint8_t)id;
                    if (!id) continue;                  /* blank: any palette */
                    if (pal >= 0 && pal != (int)(v & 15)) return 0;   /* one palette per 16x16 (true of every MM9 stage) */
                    pal = (int)(v & 15);
                }
                pal9[p][y][x] = (uint8_t)(pal < 0 ? 0xFF : pal);
                if (pal >= 0 && y < 15) need[p] |= (uint16_t)(1u << pal);
            }
    }
    s_ntiles[s] = ntiles;
    int8_t row[NPAL];
    if (!build_palettes(s, need, s1 + 20 + tiles, (n1 - 20 - tiles) / 32, row)) return 0;
    for (int p = 0; p < r->pages; ++p)
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                int q = pal9[p][y][x];
                s_cell[s][p][y][x].pal = (uint8_t)(q == 0xFF || row[q] < 0 ? 0 : row[q]);
            }
    if (getenv("MM6X_LAYOUT")) {                        /* QA: the page / object plan */
        const M4Layout *L = &s_lay[s];
        fprintf(stderr, "[crossover] MM9 stage %d: %d pages, %d tiles, door page %d, checkpoints %d %d\n  palette rows:", s + 1, L->pages, ntiles, L->door_page, L->cp_start[0], L->cp_start[1]);
        for (int q = 0; q < NPAL; ++q) if (row[q] >= 0) fprintf(stderr, " %d->%d", q, row[q]);
        for (int p = 0; p < L->pages; ++p) {
            fprintf(stderr, "\n  page %d (%d,%d) section %d:", p, r->at[p].x, r->at[p].y, L->section[p]);
            for (int i = 0; i < 16; ++i) fprintf(stderr, " %02X", s_pal[s][p][i]);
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
int mm6x9_build(void)
{
    int any = 0;
    for (int s = 0; s < NST; ++s) {
        s_have[s] = (uint8_t)(s_file[s] && build_stage(s));
        if (s_file[s] && !s_have[s]) fprintf(stderr, "[crossover] MM9 stage %d: layout does not fit MM6\n", s + 1);
        any |= s_have[s];
    }
    return any;
}

/* MM6's first floor test of the teleport (3F:E092, feet + $0B): in the cell above the spawn's floor on the pages
 * MM9 spawns on, else (QA jumps) above the first floor or ladder top at or below Y $70, then from the top */
uint8_t mm6x9_beam_y(int s, int page, int (*solid_top)(int s, int page, int x16, int y16))
{
    if (s < 0 || s >= NST || !s_have[s]) return 0x70;
    const Route *r = &k_route[s];
    int from = page == 0 || page == r->cp[0] || page == r->cp[1] ? r->spawn_row : 7;
    for (int pass = 0; pass < 2; ++pass, from = 1)
        for (int y16 = from; y16 < 15; ++y16)
            if ((solid_top(s, page, 8, y16) && !solid_top(s, page, 8, y16 - 1)) || mm6x9_cell(s, page, 8, y16, NULL, NULL) == M9_LTOP) {
                int y = y16 * 16 - 0x0B - 15;
                return (uint8_t)(y < 0x20 ? 0x20 : y);
            }
    return 0x70;
}

/* ---- runtime ------------------------------------------------------------------ */
/* The BG colours follow from the camera's page and MM6's own palette RAM, so nothing here needs a savestate record. */
void mm6x9_frame(int k)
{
    int s = mm6x_mm9_stage(k);
    if (s < 0 || !s_have[s] || cyc_mod_isolated() || R(0x51) != 0) return;
    /* in play: a scroll object, or the player (MM6 types 3 / 4); not on the weapon-get screen */
    if ((R(0x03A0 + 0x16) != 0x80 && R(0x03A0) != 0x03 && R(0x03A0) != 0x04) || R(0x0698)) return;
    const M4Layout *L = &s_lay[s];
    int page = R(0x57), changed = 0;
    if (page >= L->pages) return;
    for (int i = 0; i < 16; ++i)
        if (!(s_free[s][page] >> (i >> 2) & 1 && i & 3) && (R(0x0360 + i) & 0x3F) != s_pal[s][page][i]) { W(0x0360 + i, s_pal[s][page][i]); changed = 1; }
    if (R(0x0370) != s_pal[s][page][0]) { W(0x0370, s_pal[s][page][0]); changed = 1; }   /* MM6 uploads it after the BG's */
    if (changed) W(0x46, 1);
    /* checkpoints: MM6 restarts at $0684 (0 = the stage start) */
    for (int cp = 0; cp < 2; ++cp)
        if (page == L->cp_trigger[cp] && R(0x0684) < L->cp_start[cp]) { W(0x0684, L->cp_start[cp]); W(0x0685, 0); W(0x0686, 0); }
}

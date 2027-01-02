/* [MM7] Mega Man 7's stages from Rockman 7 FC (mm6_rm7fc.h): a part of mm6_crossover9.c, whose pages, scroll
 * objects and palette rows they use; stage index s = MM7 + i. What is not MM9's:
 *
 * - The map is one picture of chips, not blocks; rooms are 16 x 14 cells there too. The colours are NES colours already.
 * - A stage has more tiles than the 256 of the BG's half of CHR-RAM (Burst Man's 780), but never on the screen at once. So a tile
 *   has its place in CHR-RAM (slot) only for the columns about it, and tiles7 writes those of the camera's. mm6_world.c, which
 *   draws further columns beside them in a wide picture, asks mm6x7_tile for their pixels.
 *   Where more than 256 are on the screen (Burst Man's third page, 277), those most alike, a few pixels apart, are drawn as one.
 * - The rising liquid (rm7fc.exe $4D0A5C) fills the cells that have nothing: their tiles (n 0) are drawn from its height.
 * - Some chips move (ChipAnim): such a tile has its steps' pixels, and its slot is written again at each step. */
enum { T7_MAX = 1536, T7_SLOTS = 256 };
typedef struct { uint8_t px[RM7_FRAMES][16]; uint8_t n, who; } Tile7;   /* who: whose step it shows (mm6_e7_step), 0 the clock's */
static Tile7 s_t7[MM6X_MM7_STAGES][T7_MAX];
static int s_nt7[MM6X_MM7_STAGES];
static int16_t (*s_slot7[MM6X_MM7_STAGES])[T7_SLOTS];     /* [page * 32 + column]: the tile a slot has when that column is in the middle of the screen, -1 none */
static uint64_t s_own7[MM6X_MM7_STAGES][M4_MAX_PAGES * 32][T7_SLOTS / 64];   /* [page * 32 + column]: the slots of that column's own tiles */
/* The palette cycles of the stages (pc/NAME.pc): a row's first number is the picture colour it is for, and its first step. Which of its stage's
 * cycles runs on a page, and how far it is, mm6_e7_glow says (the stage's file), else they run by the clock. */
static const struct { uint8_t i7; const char *name; } k_cycle7[] = {
    {0, "burst"},
#define E7_CYCLES
#include "mm6_e7_all.h"
#undef E7_CYCLES
};
enum { NCYC7 = sizeof k_cycle7 / sizeof k_cycle7[0] };
static Rm7Cycle s_cyc7[NCYC7], s_turn7;
static int glows7(int i7, uint8_t v)                     /* picture colour v is one of a cycle's */
{
    for (int n = 0; n < NCYC7; ++n) for (int q = 0; k_cycle7[n].i7 == i7 && q < s_cyc7[n].rows; ++q) if (s_cyc7[n].c[q][0] == v) return 1;
    return 0;
}
/* a picture's colour as the stage keeps it: a cycle's as it is, else the NES colour, all blacks one */
static uint8_t own7_(int i7, uint8_t v)
{
    if (glows7(i7, v)) return v;
    if ((v & 15) >= 13) return 0x0F;
    if (i7 && (v & 0x3F) == 0x20) return 0x30;           /* (two whites, one to the eye) */
    if (i7 == 6 && (v & 0x3F) == 0x28) return 0x27;      /* Turbo Man's beams: gold there, the remix's $28 is lime (its $27 is that gold) */
    return v & 0x3F;
}
static uint8_t own7(int i7, uint8_t v)
{
    static uint8_t t[256]; static int of = -1;
    if (of != i7) { for (int i = 0; i < 256; ++i) t[i] = own7_(i7, (uint8_t)i); of = i7; }
    return t[v];
}
/* where a cell of a page is in the map */
static int col7_of(int s, int p, int col)
{
    const Route *r = &k_route[s];
    if (((s == MM7 + 4 && p == r->pages - 1) || (s == MM7 + 11 && p == 7)) && col >= 8) col += 8;   /* Cloud Man's room is one and a half screens wide there: 8 cells out of the middle of its floor are left out (and in Wily 4) */
    return r->at[p].x * 16 + col;
}
enum { ANIM7_T = 10 };                                  /* frames a step of ChipAnim ($4CC9F4) */

static uint8_t s_own7c[MM6X_MM7_STAGES][NPAL][4];       /* the demake's own colour of a palette's colour 1-3 ($8D-$8F: black that glows) */
static unsigned t7(void);                               /* the stage's clock */

static unsigned nes7(unsigned v) { return ((v & 15) >= 13 ? 0x0Fu : v & 0x3F) << 1 | 1; }   /* an NES colour as mm6_select_mm9_color takes it */
/* stage cells: what the map has at (x, y); outside: solid */
static int hit7(const Rm7Map *m, int x, int y) { return x < 0 || y < 0 || x >= m->w || y >= m->h ? RM7_WALL : m->hit[y * m->w + x]; }
static int wet7(const Rm7Map *m, int x, int y)          /* spikes and ladders have no word for water: what is beside them has */
{
    for (int i = 1; i < 16; ++i) {
        const int a = hit7(m, x - i, y), b = hit7(m, x + i, y), c = hit7(m, x, y - 1), d = hit7(m, x, y + 1);
        if (a == RM7_WATER || b == RM7_WATER || c == RM7_WATER || d == RM7_WATER) return 1;
        if (a == RM7_AIR || b == RM7_AIR || c == RM7_AIR || (a == RM7_WALL && b == RM7_WALL)) return 0;
    }
    return 0;
}
/* Wily 2's and 3's belts, chips of the front map ($48F72D): 0.4 px a frame to the left and to the right */
enum { BELT7_L = 0x4001, BELT7_R = 0x2001 };             /* (as MM10's: mm9_cell_type) */
static uint16_t attr7(const Rm7Map *m, int x, int y)
{
    const int belt = m == mm6_rm7_map(9) ? 718 : m == mm6_rm7_map(10) ? 510 : -2, c = belt < 0 ? 0 : m->chip[1][y * m->w + x];
    if (belt > 0 && (c == belt || c == belt + 1)) return c == belt ? BELT7_L : BELT7_R;
    switch (hit7(m, x, y)) {
    case RM7_AIR: return M9_AIR;
    case RM7_WATER: return M9_WATER;
    case RM7_SPIKE: return (uint16_t)(M9_SPIKE | (wet7(m, x, y) ? M9_WATER : 0));
    case RM7_LADDER: return hit7(m, x, y - 1) == RM7_LADDER ? M9_LADDER : M9_LTOP;
    case RM7_ICE: return M9_ICE;
    default: return M9_WALL;
    }
}
/* The map's second layer is in front of everything, Mega Man too. The NES has no such layer: a cell more than half of which it covers is in front as
 * a whole (M9_FRONT); of any other, those of its four tiles are that it covers more than half of (*part, a bit for each: the rims of Junk Man's
 * floors and his scrap, which hide the feet), if the rest of the tile is black (build_stage7). */
static uint16_t front7(const Rm7Map *m, int x, int y, uint8_t *part)
{
    const unsigned c = m->chip[1][y * m->w + x];
    int n[4] = {0};
    *part = 0;
    if ((int)(c >> 4) >= m->ph / 16 || (hit7(m, x, y) != RM7_AIR && hit7(m, x, y) != RM7_WALL && hit7(m, x, y) != RM7_WATER)) return 0;
    for (int i = 0; i < 256; ++i) n[(i >> 7) * 2 + (i >> 3 & 1)] += m->pic[((c >> 4) * 16u + (unsigned)(i >> 4)) * 256u + (c & 15) * 16u + (i & 15)] != 255;
    if (n[0] + n[1] + n[2] + n[3] > 128) return M9_FRONT;
    for (int t = 0; t < 4; ++t) if (n[t] > 32) *part |= (uint8_t)(1u << t);
    return 0;
}
static uint8_t s_part7[MM6X_MM7_STAGES][M4_MAX_PAGES][256];   /* front7's tiles; a switch's cells have none */
/* ---- what changes: the mini-boss rooms' cells and the liquid ---- */
enum { OWN7C = 0x7F00 };                                 /* (chips from here on are only for NAME_cell7) */
static int s_top7; static int s_attr7 = -1; static uint8_t s_who7;          /* the cell's NAME_cell7 has just made: its kind, -1 the map's; whose step it shows. s_top7: it is on the page's row 0, which repeats the row below */
#define E7_TERRAIN                                       /* the other stages' own: static int NAME_change7(int p, int x, int y, int *chip, uint16_t *attr) */
#include "mm6_e7_all.h"
#undef E7_TERRAIN
static int (*const k_change7[MM6X_MM7_STAGES])(int p, int x, int y, int *chip, uint16_t *attr) = {
    [0] = NULL,
#define E7_CHANGES
#include "mm6_e7_all.h"
#undef E7_CHANGES
};
/* The half of a boss shutter on the far side of the page edge (page p, column 0): the map has it shut, and it is open until he is through ($4CD4D6, $4D6DC5) */
int mm6x7_far_shut(int s, int p, int x, int y)
{
    if (s < MM7 || s >= MM7 + MM6X_MM7_STAGES || k_route[s].door_page < 0) return 0;   /* (asked while the stage is built, too) */
    const Route *r = &k_route[s];
    const int b = p - r->door_page - 1, top = b > 0 && r->door_rowb ? r->door_rowb : r->door_row;
    return x == 0 && (b == 0 || b == 1) && y >= top && y < top + 4;
}
/* The switch group of a cell, and what it becomes: a chip or RM7_BACK (the map without its shutter), of kind *hit */
static int change7(int s, int p, int x, int y, int *chip, uint16_t *attr)
{
    if (s == MM7) {                                      /* Burst Man: the shutter into the crab's room; the spikes over it, open once it is beaten ($4D0F63) */
        *attr = M9_WATER;
        if (y >= 9 && y < 13 && ((p == 12 && x == 15) || (p == 13 && x == 0))) { *chip = RM7_BACK; return M9_SW_SHUT; }
        if (p == 13 && y == 1 && x > 0 && x < 15) { *chip = 0x7C; return M10_SW_EXIT; }
    }
    if (mm6x7_far_shut(s, p, x, y)) { *chip = RM7_BACK; *attr = M9_AIR; return -1; }   /* (no switch: mm6_e7.h puts it there) */
    return s >= MM7 && k_change7[s - MM7] ? k_change7[s - MM7](p, x, y, chip, attr) : 0;
}
/* Cells whose layer-1 look, or an earlier one, a stage's file wants to draw itself (change7 gives a group below 0: they are no switch cells): what they
 * become, for mm6x7_bare. */
static struct { uint8_t on, pal, tile[4]; } s_bare7[MM6X_MM7_STAGES][M4_MAX_PAGES][256];
int mm6x7_bare(int s, int page, int x16, int y16, uint8_t tiles[4])
{
    if (s < MM7 || s >= MM7 + MM6X_MM7_STAGES || !s_have[s] || page < 0 || page >= k_route[s].pages || x16 < 0 || x16 > 15 || y16 < 0 || y16 > 15 || !s_bare7[s - MM7][page][y16 * 16 + x16].on) return -1;
    memcpy(tiles, s_bare7[s - MM7][page][y16 * 16 + x16].tile, 4);
    return s_bare7[s - MM7][page][y16 * 16 + x16].pal;
}
int mm6x7_far_open(int k, int x, int y, int tile)
{
    uint8_t t[4];
    const int s = mm6x_x9_stage(k);
    return mm6x7_far_shut(s, x >> 8, x >> 4 & 15, y >> 4) && mm6x7_bare(s, x >> 8, 0, y >> 4, t) >= 0 && t[(y >> 2 & 2) | (x >> 3 & 1)] == tile;
}
/* the pages with the liquid that rises and falls: its highest line there (screen y), 0 none, and where it is always full below */
static int rises7(int s, int p) { return s == MM7 && ((p >= 15 && p <= 17) || (p >= 23 && p <= 27)) ? 80 : 0; }
enum { LOW7 = 224 };                                     /* (the map's own is under this) */
static const uint8_t *s_liquid7; static int s_liquid7w, s_liquid7h;   /* image/yakueki.bmp: three pictures of 32 px, its first 16 lines move */
static unsigned step7l(void) { return t7() % 60 / 20; }
/* the tile of 8-px row r (screen) and column c (0-3) */
static const uint8_t *liquid7(int s, int r, int c)
{
    static uint8_t out[32][4][16];
    const int top = mm6_e7_liquid(s);
    uint8_t *t = out[r & 31][c & 3];
    memset(t, 0, 16);
    for (int j = 0; j < 64; ++j) {
        const int y = r * 8 + (j >> 3) - top;
        int v = 2;
        if (y < 0) continue;
        if (y < 16 && s_liquid7) { const uint8_t n = s_liquid7[y * s_liquid7w + (int)step7l() * 32 + (c & 3) * 8 + (j & 7)]; v = n == 255 ? 0 : (n & 0x3F) == 0x03 ? 1 : (n & 0x3F) == 0x33 ? 3 : 2; }
        t[j >> 3] |= (uint8_t)((v & 1) << (7 - (j & 7))); t[8 + (j >> 3)] |= (uint8_t)((v >> 1) << (7 - (j & 7)));
    }
    return t;
}
static int step7(int s, unsigned t, unsigned n) { (void)s; return (int)(t / ANIM7_T % n); }

/* what is behind the map in cells x0 to x1, y0 to y1 of it: a picture colour (elsewhere black) */
static const struct { uint8_t i7; uint16_t x0, y0, x1, y1; uint8_t colour; } k_base7[] = {
#define E7_BASE
#include "mm6_e7_all.h"
#undef E7_BASE
    {0xFF, 0, 0, 0, 0, 0}};
static uint8_t base7(int i7, int x, int y)
{
    for (int i = 0; k_base7[i].i7 != 0xFF; ++i) if (k_base7[i].i7 == i7 && x >= k_base7[i].x0 && x <= k_base7[i].x1 && y >= k_base7[i].y0 && y <= k_base7[i].y1) return k_base7[i].colour;
    return 255;
}
/* The palettes of the stage: every cell's colours (at most three beside black) are inside one of them */
typedef struct { uint8_t n, c[3]; } Pal7;
static int in7(const Pal7 *a, const Pal7 *b) { int n = 0; for (int i = 0; i < a->n; ++i) for (int j = 0; j < b->n; ++j) n += a->c[i] == b->c[j]; return n == a->n; }
static unsigned apart7c(uint8_t v, uint8_t w);
/* Cells with pictures of their own (E7_CELLS): NAME_cell7(x, y of the map, chip: what change7 made of it, RM7_BOTH the map's own, the step f, px: what the map has
 * there, *who) gives how many steps there are, 0: not one of them, and draws step f into px; who says which is shown: mm6_e7_step(s, *who). It may put another kind
 * than the map's (M9_...) into s_attr7: such a cell keeps its colours before the others on a page with too many */
static int (*const k_cell7[MM6X_MM7_STAGES])(int x, int y, int chip, int f, uint8_t px[16][16], uint8_t *who) = {
    [0] = NULL,
#define E7_CELLS
#include "mm6_e7_all.h"
#undef E7_CELLS
};
static int cell7(int i7, int x, int y, int chip, int f, uint8_t px[16][16]) { s_who7 = 0; s_attr7 = -1; return k_cell7[i7] ? k_cell7[i7](x, y, chip, f, px, &s_who7) : 0; }
static int pal7_px(int i7, int x, int y, Pal7 *p, uint8_t px[RM7_FRAMES][16][16], const int *steps)   /* (px as they are drawn) */
{
    enum { MOST = 8 };
    uint8_t c[MOST]; int num[MOST], n = 0;
    const uint8_t base = base7(i7, x, y);
    for (int f = 0; f < *steps; ++f) {
        for (int i = 0; i < 256; ++i) {
            uint8_t *v = &px[f][i >> 4][i & 15];
            int k = 0;
            if (*v == 0x0F && base != 255) *v = base;    /* (nothing: a chip's own black is $8D there) */
            if ((*v = own7(i7, *v)) == 0x0F) continue;   /* (black that will move is not black) */
            while (k < n && c[k] != *v) ++k;
            if (k == MOST) return 0;
            if (k == n) { c[n] = *v; num[n++] = 0; }
            ++num[k];
        }
    }
    while (n > 3) {                                      /* both layers' colours in one cell: what there is least of takes the most like it */
        int least = 0, to = -1; unsigned best = ~0u;
        for (int k = 1; k < n; ++k) if (num[k] < num[least]) least = k;
        for (int k = 0; k < n; ++k) { const unsigned d = apart7c(c[k], c[least]); if (k != least && d < best) { best = d; to = k; } }
        for (int f = 0; f < *steps; ++f) for (int i = 0; i < 256; ++i) if (px[f][i >> 4][i & 15] == c[least]) px[f][i >> 4][i & 15] = c[to];
        if (getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM7 stage %d: four colours at %d, %d: %02X becomes %02X (%d px)\n", i7 + 1, x, y, c[least], c[to], num[least]);
        num[to] += num[least]; c[least] = c[n - 1]; num[least] = num[n - 1]; --n;
    }
    p->n = (uint8_t)n; memcpy(p->c, c, (size_t)n);
    for (int i = 0; i < p->n; ++i) for (int j = i + 1; j < p->n; ++j) if (p->c[j] < p->c[i]) { uint8_t t = p->c[i]; p->c[i] = p->c[j]; p->c[j] = t; }
    return 1;
}
static int pal7_new(int i7, const Rm7Map *m, int x, int y, int chip, Pal7 *p, uint8_t px[RM7_FRAMES][16][16], int *steps)
{
    const int own = cell7(i7, x, y, chip, 0, px[0]), map = own && chip >= OWN7C ? RM7_BOTH : chip;
    *steps = own ? own : mm6_rm7_steps(m, x, y, chip);
    for (int f = 0; f < *steps; ++f) {
        mm6_rm7_cell(m, x, y, own ? 0 : f, map, px[f]);
        if (own) cell7(i7, x, y, chip, f, px[f]);
    }
    return pal7_px(i7, x, y, p, px, steps);
}
/* (the same chips are the same picture: each is made once a stage) */
static struct { uint64_t key; uint8_t (*px)[16][16]; Pal7 p; int8_t steps, ok; } s_seen7[4096];
static void forget7(void) { for (int i = 0; i < 4096; ++i) free(s_seen7[i].px); memset(s_seen7, 0, sizeof s_seen7); }
static int pal7_of(int i7, const Rm7Map *m, int x, int y, int chip, Pal7 *p, uint8_t px[RM7_FRAMES][16][16], int *steps)
{
    if (cell7(i7, x, y, chip, 0, px[0])) return pal7_new(i7, m, x, y, chip, p, px, steps);
    const uint64_t key = 1ull << 63 | (uint64_t)(base7(i7, x, y) != 255) << 48 | (uint64_t)(uint16_t)(chip + 2) << 32 | (uint64_t)m->chip[0][y * m->w + x] << 16 | m->chip[1][y * m->w + x];
    unsigned i = (unsigned)((key * 0x9E3779B97F4A7C15ull) >> 52), n = 0;
    while (n++ < 4096 && s_seen7[i].key && s_seen7[i].key != key) i = (i + 1) & 4095;
    if (s_seen7[i].key != key) {
        const int ok = pal7_new(i7, m, x, y, chip, p, px, steps);
        uint8_t (*keep)[16][16];
        if (s_seen7[i].key || !(keep = malloc((size_t)*steps * 256))) return ok;
        memcpy(keep, px, (size_t)*steps * 256);
        s_seen7[i].key = key; s_seen7[i].px = keep; s_seen7[i].p = *p; s_seen7[i].steps = (int8_t)*steps; s_seen7[i].ok = (int8_t)ok;
        return ok;
    }
    *p = s_seen7[i].p; *steps = s_seen7[i].steps;
    memcpy(px, s_seen7[i].px, (size_t)*steps * 256);
    return s_seen7[i].ok;
}
static unsigned apart7c(uint8_t v, uint8_t w)            /* how unlike two colours are */
{
    const uint32_t a = mm6_select_nes_rgb(v & 0x3F), b = mm6_select_nes_rgb(w & 0x3F);
    unsigned d = 0;
    for (int h = 0; h < 24; h += 8) { const int e = (int)(a >> h & 255) - (int)(b >> h & 255); d += (unsigned)(e * e); }
    return d;
}
static int like7(const Pal7 *p, uint8_t v, unsigned *off)   /* the palette's value for colour v, else for the one most like it (off: how far that is) */
{
    int n = 0; unsigned best;
    if (off) *off = 0;
    if (v == 0x0F) return 0;
    for (int i = 0; i < p->n; ++i) if (p->c[i] == v) return i + 1;
    best = apart7c(v, 0x0F);
    for (int i = 0; i < p->n; ++i) { const unsigned d = apart7c(v, p->c[i]); if (d < best) { best = d; n = i + 1; } }
    if (off) *off = best;
    return n;
}
/* The parts the stage's map is made in (M4Layout.split; k_route has none for these stages): each as far as MM6's 256 ids of 32x32 and of 16x16
 * blocks go, with the pages at both sides of it and those a way leads to from it (mm6x9_beside: mm6_crossover.c takes the same) */
static int parts7(int s)
{
    static uint32_t c32[M4_MAX_PAGES * 64][4]; static uint64_t c16[M4_MAX_PAGES * 256];
    static uint8_t sw[M4_MAX_PAGES][16][16];
    M4Layout *L = &s_lay[s];
    int part = 0, nsw = 0;
    if (L->split[0]) return 1;
    memset(sw, 0, sizeof sw);
    for (int i = 0; i < s_nalt; ++i) {
        if (s_alt[i].s != s) continue;
        const Cell9 *c = &s_cell[s][s_alt[i].page][s_alt[i].y][s_alt[i].x];
        int one = sw[s_alt[i].page][s_alt[i].y][s_alt[i].x];
        for (int j = 0; j < i && !one; ++j) {            /* (a group's cells with the same picture before and after share an id: mm6_crossover.c, `cyber`) */
            const Cell9 *o = &s_cell[s][s_alt[j].page][s_alt[j].y][s_alt[j].x];
            one = s_alt[j].s == s && s_alt[j].group == s_alt[i].group && (s_alt[i].group >= M10_SW_CYBER || s_alt[i].group == M9_SW_SHUT || s_alt[i].group == M10_SW_EXIT || s_alt[i].group == M10_SW_GOAL) &&
                  !memcmp(o->tile, c->tile, 4) && o->pal == c->pal && o->attr == c->attr && !memcmp(s_alt[j].c.tile, s_alt[i].c.tile, 4) && s_alt[j].c.pal == s_alt[i].c.pal && s_alt[j].attr == s_alt[i].attr;
        }
        nsw += !one; sw[s_alt[i].page][s_alt[i].y][s_alt[i].x] = 1;
    }
    for (int a = 0; a < L->pages; ) {
        int b = a, n16 = 0, n32 = 0, t16 = 0, t32 = 0;
        for (int e = a; e < L->pages; ++e) {              /* to page e: does it still fit? */
            n16 = n32 = 0;
            for (int p = 0; p < L->pages; ++p) {
                if (!mm6x9_beside(s, p, a, e + 1)) continue;
                for (int k = 0; k < 64; ++k) {
                    uint32_t key[4];
                    for (int q = 0; q < 4; ++q) {
                        const int x = (k & 7) * 2 + (q & 1), y = (k >> 3) * 2 + (q >> 1);
                        const Cell9 *c = &s_cell[s][p][y][x];
                        const uint64_t v = c->tile[0] | (uint64_t)c->tile[1] << 8 | (uint64_t)c->tile[2] << 16 | (uint64_t)c->tile[3] << 24 | (uint64_t)c->pal << 32 | (uint64_t)c->attr << 40;
                        int i = 0;
                        if (sw[p][y][x]) { key[q] = 0x10000u + (uint32_t)(p * 256 + y * 16 + x); continue; }
                        while (i < n16 && c16[i] != v) ++i;
                        if (i == n16) c16[n16++] = v;
                        key[q] = (uint32_t)i;
                    }
                    int i = 0;
                    while (i < n32 && memcmp(c32[i], key, sizeof key)) ++i;
                    if (i == n32) memcpy(c32[n32++], key, sizeof key);
                }
            }
            if (n32 > (s >= MM7 + 8 ? 248 : 256) || n16 + nsw > 252) break;   /* (Wily's castle: its gates and doors are a few blocks more there) */
            b = e + 1; t16 = n16; t32 = n32;
        }
        if (getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM7 stage %d part %d: pages %d to %d, %d 16x16 and %d switches, %d 32x32 blocks\n", s - MM7 + 1, part, a, b - 1, t16, nsw, t32);
        if (b == a && getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM7 stage %d: page %d has too many blocks (%d 16x16, %d switches, %d 32x32)\n", s - MM7 + 1, a, n16, nsw, n32);
        if (b == a || (b < L->pages && part == M4_MAX_PARTS - 1)) return 0;
        if (b < L->pages) L->split[part++] = b;
        a = b;
    }
    return 1;
}
enum { ROWS7 = 32 };                                     /* a page's cells as they are (rows 0-15) and as they become (16-31) */
static int build_tiles7(int i7, int pages, int16_t (*id)[ROWS7][16][4], uint8_t (*pal9)[ROWS7][16], const Pal7 *pal, uint8_t (*slot)[ROWS7][16][4]);
/* Two rooms that need more than four palettes between them: while the picture goes up or down from the one (from) to the other (to), a row they do not agree on has the colours of
 * the one that would look worse in the other's. Bit r: the old room's stay in row r until the picture stands */
static uint8_t s_stay7[MM6X_MM7_STAGES][M4_MAX_PAGES][M4_MAX_PAGES];   /* [to][from] */
static uint16_t s_often7c[M4_MAX_PAGES][256][4];         /* how many pixels of a cell have colour 0-3 of its palette */
static void stay7(int s, int pages, const uint64_t near_[M4_MAX_PAGES])
{
    static uint32_t n[M4_MAX_PAGES][4][4];
    memset(n, 0, sizeof n); memset(s_stay7[s - MM7], 0, sizeof s_stay7[0]);
    for (int p = 0; p < pages; ++p) for (int c = 16; c < 240; ++c) for (int i = 1; i < 4; ++i) n[p][s_cell[s][p][c >> 4][c & 15].pal & 3][i] += s_often7c[p][c][i];
    for (int to = 0; to < pages; ++to) for (int from = 0; from < pages; ++from) {
        if (to == from || !(near_[to] >> from & 1)) continue;
        for (int r = 0; r < 4; ++r) {
            uint64_t worse[2] = {0, 0};                  /* the old room in the new one's colours, the new one in the old one's */
            if (!(s_own[s][to] & s_own[s][from] & 1 << r)) continue;
            for (int i = 1; i < 4; ++i) {
                const unsigned d = apart7c(s_pal[s][from][r * 4 + i], s_pal[s][to][r * 4 + i]);
                worse[0] += (uint64_t)n[from][r][i] * d; worse[1] += (uint64_t)n[to][r][i] * d;
            }
            if (worse[1] < worse[0]) s_stay7[s - MM7][to][from] |= (uint8_t)(1 << r);
            if (worse[0] && getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM7 stage %d: from page %d to %d row %d: %u or %u\n", s - MM7 + 1, from, to, r, (unsigned)(worse[0] >> 8), (unsigned)(worse[1] >> 8));
        }
    }
}
/* the rows (bits) that keep what they have now: that is an old room's (nothing else says which room he comes from) */
static unsigned stays7(int s, int page)
{
    unsigned rows = 0;
    if (!R(0x58)) return 0;
    for (int from = 0; from < s_lay[s].pages; ++from)
        for (int r = 0; r < 4; ++r) {
            if (!(s_stay7[s - MM7][page][from] >> r & 1)) continue;
            int same = 1;
            for (int i = 1; i < 4; ++i) same &= (R(0x0360 + r * 4 + i) & 0x3F) == s_pal[s][from][r * 4 + i];
            rows |= (unsigned)same << r;
        }
    return rows;
}
static int build_stage7(int s)
{
    static uint8_t done[MM6X_MM7_STAGES];                /* (asked again whenever another game's files are named) */
    const int i7 = s - MM7;
    const Route *r = &k_route[s];
    const Rm7Map *m = mm6_rm7_map(i7);
    static Alt9 alts[MM6X_MM7_STAGES][128]; static int nalts[MM6X_MM7_STAGES];
    if (done[i7]) {
        for (int i = 0; i < nalts[i7] && s_nalt < (int)(sizeof s_alt / sizeof s_alt[0]); ++i) s_alt[s_nalt++] = alts[i7][i];
        return 1;
    }
    static uint8_t px[RM7_FRAMES][16][16], pal9[M4_MAX_PAGES][16][16], pal7[M4_MAX_PAGES][ROWS7][16], owns[M4_MAX_PAGES][ROWS7][16];
    static int16_t id[M4_MAX_PAGES][ROWS7][16][4];
    static uint8_t slot[M4_MAX_PAGES][ROWS7][16][4];
    static const Pal7 liquid = {3, {0x03, 0x13, 0x33}};
    Pal7 pal[NPAL]; int npal = 0, steps;
    nalts[i7] = 0;
    for (int p = 0; p < r->pages; ++p) if (rises7(s, p) && !s_liquid7) s_liquid7 = mm6_rm7_sheet("yakueki", &s_liquid7w, &s_liquid7h);
    if (s_liquid7w < 96 || s_liquid7h < 16) s_liquid7 = NULL;
    if (!m || !build_layout(s)) return nofit(s, __LINE__);
    if (i7 == 1 && !sp_dress7((Rm7Map *)m)) return nofit(s, __LINE__);   /* (Spring Man's coils at rest are background: mm6_e7_spring.h) */
    if (i7 == 9 && !w2_dress7((Rm7Map *)m)) return nofit(s, __LINE__);   /* (mm6_e7_wily2.h) */
    for (int n = 0; n < NCYC7; ++n) if (k_cycle7[n].i7 == i7 && !mm6_rm7_cycle(k_cycle7[n].name, &s_cyc7[n])) return nofit(s, __LINE__);
    forget7();
    memset(s_chr[s], 0, sizeof s_chr[s]);
    memset(&s_t7[i7][0], 0, sizeof s_t7[i7][0]); s_t7[i7][0].n = 1; s_nt7[i7] = 1;   /* (tile 0: nothing) */
#define CELL7(p, col_, row_) const int cx = col7_of(s, p, (col_)), top7 = r->at[p].y * ROOM_ROWS; \
        int above = 0; for (int o = 0; o < r->pages; ++o) above |= (s_near[s][p] >> o & 1) && r->at[o].x == r->at[p].x && r->at[o].y + 1 == r->at[p].y; \
        if (s == MM7 + 6 && p == 27) above = 0;          /* (the sky there moves: mm6_e7_turbo.h) */ \
        const int cy = top7 + (((row_) & 15) ? ((row_) & 15) > ROOM_ROWS ? ROOM_ROWS - 1 : ((row_) & 15) - 1 : above ? -1 : 0); \
        int chip = RM7_BOTH; uint16_t turns = 0; s_top7 = !((row_) & 15) && !above; \
        if (cx >= m->w || cy >= m->h) return nofit(s, __LINE__); \
        if ((row_) > 15 && !change7(s, p, (col_), (row_) & 15, &chip, &turns)) continue; \
        const int wet = (row_) < 16 && rises7(s, p) && s_liquid7 && (row_) * 16 >= rises7(s, p) && (row_) * 16 < LOW7 && !m->chip[0][cy * m->w + cx] && m->chip[1][cy * m->w + cx] == RM7_NONE
#define PAL7(q) s_who7 = 0; s_attr7 = -1; if (wet) q = liquid; else if (!pal7_of(i7, m, cx, cy, chip, &q, px, &steps)) return nofit(s, __LINE__)
    for (int pass = 0; pass < 3; ++pass)                 /* the palettes of three colours, then those of two and one that are in none of them */
        for (int p = 0; p < r->pages; ++p)
            for (int c = 0; c < ROWS7 * 16; ++c) {
                Pal7 q;
                CELL7(p, c & 15, c >> 4);
                PAL7(q);
                if (q.n != 3 - pass) continue;
                int k = 0;
                while (k < npal && !in7(&q, &pal[k])) ++k;
                if (k < npal) continue;
                if (i7) {                                /* (two that make three colours together are one) */
                    for (k = 0; k < npal; ++k) {
                        Pal7 u = pal[k];
                        for (int i = 0; i < q.n; ++i) { int j = 0; while (j < u.n && u.c[j] != q.c[i]) ++j; if (j == u.n) { if (u.n == 3) { u.n = 9; break; } u.c[u.n++] = q.c[i]; } }
                        if (u.n <= 3) { pal[k] = u; break; }
                    }
                    if (k < npal) continue;
                }
                if (npal == NPAL && getenv("MM6X_LAYOUT")) {
                    for (int i = 0; i < NPAL; ++i) fprintf(stderr, "[crossover] MM7 stage %d palette %d: %02X %02X %02X\n", i7 + 1, i, pal[i].c[0], pal[i].n > 1 ? pal[i].c[1] : 0x0F, pal[i].n > 2 ? pal[i].c[2] : 0x0F);
                    fprintf(stderr, "[crossover] MM7 stage %d: one palette too many, %d colours %02X %02X %02X at page %d cell %d, %d\n", i7 + 1, q.n, q.c[0], q.c[1], q.c[2], p, c & 15, c >> 4);
                }
                if (npal == NPAL) return nofit(s, __LINE__);
                pal[npal++] = q;
            }
    uint16_t need[M4_MAX_PAGES] = {0}, colour[NPAL][4] = {{0}};
    uint8_t source[NPAL][4];
    int8_t row[M4_MAX_PAGES][NPAL];
    memset(source, 0xFF, sizeof source);
    for (int q = 0; q < npal; ++q) for (int k = 0; k < 3; ++k) { colour[q][k + 1] = (uint16_t)nes7(k < pal[q].n ? pal[q].c[k] : 0x0F); source[q][k + 1] = k < pal[q].n ? (uint8_t)(q << 4 | (k + 1)) : 0xFF; }
    memset(s_own7c[i7], 0, sizeof s_own7c[i7]);
    for (int q = 0; q < npal; ++q) for (int k = 0; k < pal[q].n; ++k) s_own7c[i7][q][k + 1] = pal[q].c[k];
    memset(pal7, 0xFF, sizeof pal7); memset(owns, 0, sizeof owns);
    for (int pass_ = 0; pass_ < (i7 ? 4 : 2); ++pass_)   /* first the cells only one palette has, then the others: from those the page needs anyhow; the rows at the screen's edges, the rooms' above, after all */
        for (int p = 0; p < r->pages; ++p)
            for (int c = 0; c < ROWS7 * 16; ++c) {
                const int pass = pass_ & 1;
                if (i7 && ((c >> 4 & 15) == 0 || (c >> 4 & 15) == 15) != pass_ >> 1) continue;
                Pal7 q;
                uint8_t *to = &pal7[p][c >> 4][c & 15];
                CELL7(p, c & 15, c >> 4);
                PAL7(q);
                owns[p][c >> 4][c & 15] = s_attr7 >= 0;
                int k, fits = 0, best = -1;
                unsigned has = need[p];
                if (i7 == 6) for (int o = 0; o < r->pages; ++o) if (s_near[s][p] >> o & 1 && s_lay[s].section[o] == s_lay[s].section[p]) has |= (unsigned)need[o] << 16;   /* (Turbo Man: else one the page beside it needs) */
                for (k = 0; k < npal; ++k) if (q.n && in7(&q, &pal[k])) { ++fits; if (best < 0 || (!(has >> best & 1) && (has >> k & 1 || (has >> k >> 16 & 1 && !(has >> best >> 16 & 1))))) best = k; }
                if (!pass) { *to = (uint8_t)(best < 0 ? 0xFF : fits == 1 ? best : 0xFE); if (fits == 1) need[p] |= (uint16_t)(1u << best); }
                else if (*to == 0xFE) { *to = (uint8_t)best; need[p] |= (uint16_t)(1u << best); }
            }
    uint64_t near_[M4_MAX_PAGES];
    memcpy(near_, s_near[s], sizeof near_);
    for (int bp = 0; i7 && bp < r->pages; ++bp)          /* pages in view together have four at most: what fewest cells need goes, those take the most like theirs */
        for (int np = bp; np < r->pages; ++np) {
            unsigned pair;
            if (np != bp && !(s_near[s][bp] >> np & 1)) continue;
            if (np != bp && s_lay[s].section[bp] != s_lay[s].section[np] && bits((unsigned)need[bp] | need[np]) > 4 && !(i7 == 6 && r->at[np].y == r->at[bp].y)) {   /* (Turbo Man's rooms side by side come in slowly: both right) */
                s_near[s][bp] &= ~(1ull << np); s_near[s][np] &= ~(1ull << bp);   /* (but for a change of rooms: the new room has its own at once, for that half second the old one is in the wrong ones) */
                continue;
            }
            while (bits(pair = (unsigned)need[bp] | need[np]) > 4) {
                int bq = -1, bn = 0;
                for (int q = 0; q < npal; ++q) {
                    int n = 0;
                    if (!(pair >> q & 1)) continue;
                    for (int c = 0; c < ROWS7 * 16; ++c) n += ((c >> 4 & 15) && (c >> 4 & 15) < 15 ? 8 : 1) * ((pal7[bp][c >> 4][c & 15] == q) * (owns[bp][c >> 4][c & 15] ? 8 : 1) + (np != bp && pal7[np][c >> 4][c & 15] == q) * (owns[np][c >> 4][c & 15] ? 8 : 1));
                    if (bq < 0 || n < bn) { bq = q; bn = n; }
                }
                for (int p = bp;; p = np) {
                    unsigned from = (s == MM7 + 6 ? pair : need[p]) & ~(1u << bq);   /* (Turbo Man: one the other page has will do) */
                    if (!from) from = pair & ~(1u << bq);
                    if (need[p] >> bq & 1) need[p] = (uint16_t)(need[p] & ~(1u << bq));
                    for (int c = 0; c < ROWS7 * 16; ++c) {
                        Pal7 mine;
                        if (pal7[p][c >> 4][c & 15] != bq) continue;
                        CELL7(p, c & 15, c >> 4);
                        PAL7(mine);
                        int to = -1; uint64_t least = 0;
                        for (int q = 0; q < npal; ++q) {
                            uint64_t d = 0;
                            if (!(from >> q & 1)) continue;
                            for (int i = 0; i < 256; ++i) { unsigned off = 0; (void)like7(&pal[q], wet ? 0x13 : px[0][i >> 4][i & 15], &off); d += off; }
                            if (to < 0 || d < least) { to = q; least = d; }
                        }
                        pal7[p][c >> 4][c & 15] = (uint8_t)to; need[p] |= (uint16_t)(1u << to);
                        if (getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM7 stage %d page %d: cell %d, %d in palette %d for %d (%u)\n", i7 + 1, p, c & 15, c >> 4, to, bq, (unsigned)(least / 256));
                    }
                    if (p == np) break;
                }
            }
        }
    memset(id, 0xFF, sizeof id);
    for (int p = 0; p < r->pages; ++p)
        for (int c = 0; c < ROWS7 * 16; ++c) {
            const int x = c & 15, y = c >> 4, q = pal7[p][y][x];
            Pal7 mine;
            CELL7(p, x, y);
            s_who7 = 0;
            PAL7(mine);
            const uint8_t who = s_who7;
            if (y < 16) memset(s_often7c[p][c], 0, sizeof s_often7c[p][c]);
            if (y < 16 && q != 0xFF && !wet) for (int j = 0; j < 256; ++j) ++s_often7c[p][c][like7(&pal[q], px[0][j >> 4][j & 15], NULL) & 3];
            uint8_t part = 0;
            const uint16_t front = i7 && !mm6x7_far_shut(s, p, x, y) && !(x == 15 && mm6x7_far_shut(s, p + 1, 0, y)) ? front7(m, cx, cy, &part) : 0;   /* (he goes through them while they are open) */
            for (int t = 0; t < 4; ++t) {                                   /* not where the rest of the tile is a colour, which would cover him as well (Slash Man's sky) */
                const unsigned fc = m->chip[1][cy * m->w + cx];
                int shown = 0;
                if (!(part >> t & 1)) continue;
                for (int j = 0; j < 64; ++j) {
                    const int py = (t >> 1) * 8 + (j >> 3), pxx = (t & 1) * 8 + (j & 7);
                    shown += m->pic[((fc >> 4) * 16u + (unsigned)py) * 256u + (fc & 15) * 16u + (unsigned)pxx] == 255 && (q == 0xFF || (like7(&pal[q], px[0][py][pxx], NULL) & 3));
                }
                if (shown > 4) part &= (uint8_t)~(1u << t);
            }
            if (y < 16) s_cell[s][p][y][x].attr = (uint16_t)(((s_attr7 >= 0 ? s_attr7 : attr7(m, cx, cy)) & ~(rises7(s, p) ? M9_WATER : 0)) | front);   /* (where it rises: mm6_e7.h) */
            if (y < 16) s_part7[i7][p][c] = part;
            for (int t = 0; t < 4; ++t) {
                static Tile7 a;
                int moves = 0, k = 0;
                memset(&a, 0, sizeof a);
                if (wet) { a.px[0][0] = (uint8_t)(y * 2 + (t >> 1)); a.px[0][1] = (uint8_t)((x * 2 + (t & 1)) & 3); a.px[0][2] = 1; }
                for (int f = 0; f < steps && !wet; ++f)
                    for (int j = 0; j < 64; ++j) {
                        const uint8_t v = px[f][(t >> 1) * 8 + (j >> 3)][(t & 1) * 8 + (j & 7)];
                        const int n = q == 0xFF ? 0 : like7(&pal[q], v, NULL);
                        a.px[f][j >> 3] |= (uint8_t)((n & 1) << (7 - (j & 7))); a.px[f][8 + (j >> 3)] |= (uint8_t)((n >> 1) << (7 - (j & 7)));
                    }
                for (int f = 1; f < steps && !wet; ++f) moves |= memcmp(a.px[f], a.px[0], 16) != 0;
                a.n = (uint8_t)(wet ? 0 : moves ? steps : 1); a.who = moves ? who : 0;
                if (!moves) memset(a.px[1], 0, sizeof a.px - 16);
                while (k < s_nt7[i7] && memcmp(&s_t7[i7][k], &a, sizeof a)) ++k;
                if (k == T7_MAX) return nofit(s, __LINE__);
                if (k == s_nt7[i7]) s_t7[i7][s_nt7[i7]++] = a;
                id[p][y][x][t] = (int16_t)k;
            }
        }
    forget7();
    for (int p = 0; p < r->pages; ++p) memcpy(pal9[p], pal7[p], sizeof pal9[p]);
    if (getenv("MM6X_LAYOUT")) {
        fprintf(stderr, "[crossover] MM7 stage %d: %d tiles, %d palettes\n", i7 + 1, s_nt7[i7], npal);
        for (int q = 0; q < npal; ++q) fprintf(stderr, "  palette %d: %02X %02X %02X\n", q, pal[q].c[0], pal[q].n > 1 ? pal[q].c[1] : 0xF, pal[q].n > 2 ? pal[q].c[2] : 0xF);
        for (int p = 0; p < r->pages; ++p) { fprintf(stderr, "  page %d needs", p); for (int q = 0; q < npal; ++q) if (need[p] >> q & 1) fprintf(stderr, " %d(%d)", q, cells_of(pal9[p], q)); fprintf(stderr, "\n"); }
    }
    uint64_t loose_[M4_MAX_PAGES];
    memcpy(loose_, s_near[s], sizeof loose_); memcpy(s_near[s], near_, sizeof near_);
    if (!build_tiles7(i7, r->pages, id, pal7, pal, slot)) return nofit(s, __LINE__);
    memcpy(s_near[s], loose_, sizeof loose_);
    static uint16_t used_[M4_MAX_PAGES][16][16];          /* (every colour of a cell counts) */
    memset(used_, 0xFF, sizeof used_);
    const int fits_ = fit_palettes(s, need, pal9, used_, colour, source, row);
    memcpy(s_near[s], near_, sizeof near_);
    if (!fits_) return nofit(s, __LINE__);
    build_palettes(s, 0, need, colour, source, row);
    for (int p = 0; p < r->pages; ++p)
        for (int c = 0; c < 256; ++c) {
            Cell9 *to = &s_cell[s][p][c >> 4][c & 15];
            const int q = pal9[p][c >> 4][c & 15];
            to->pal = (uint8_t)(q == 0xFF || row[p][q] < 0 ? 0 : row[p][q]);
            memcpy(to->tile, slot[p][c >> 4][c & 15], 4);
            int chip; uint16_t attr;
            const int group = change7(s, p, c & 15, c >> 4, &chip, &attr);
            if (!group) continue;
            s_part7[i7][p][c] = 0;
            const int v = pal7[p][16 + (c >> 4)][c & 15];
            if (group < 0) {
                s_bare7[i7][p][c].on = 1; s_bare7[i7][p][c].pal = (uint8_t)(v == 0xFF || row[p][v] < 0 ? 0 : row[p][v]);
                memcpy(s_bare7[i7][p][c].tile, slot[p][16 + (c >> 4)][c & 15], 4);
                continue;
            }
            add_alt_at(s, p, c & 15, c >> 4, group, 0);
            Alt9 *a = &s_alt[s_nalt - 1];
            a->attr = attr; a->c.attr = attr; a->c.pal = (uint8_t)(v == 0xFF || row[p][v] < 0 ? 0 : row[p][v]);
            memcpy(a->c.tile, slot[p][16 + (c >> 4)][c & 15], 4);
            if (nalts[i7] == (int)(sizeof alts[0] / sizeof alts[0][0])) return nofit(s, __LINE__);
            alts[i7][nalts[i7]++] = *a;
        }
    stay7(s, r->pages, near_);
    for (int k = 0; k < T7_SLOTS; ++k) {                 /* (what the stage starts with: tiles7 looks after the rest) */
        const int t = s_slot7[i7][16][k];
        if (t >= 0) memcpy(s_chr[s] + k * 16, s_t7[i7][t].px[0], 16);
    }
    if (!parts7(s)) return nofit(s, __LINE__);
    if (!i7 || i7 == 10) mm6_rm7_cycle("yakueki", &s_turn7);
    if (getenv("MM6X_LAYOUT")) {
        fprintf(stderr, "[crossover] MM7 stage %d: %d pages, %d tiles, %d palettes\n", i7 + 1, r->pages, s_nt7[i7], npal);
        for (int p = 0; p < r->pages; ++p) {
            fprintf(stderr, "  page %d (%d,%d) section %d: rows", p, r->at[p].x, r->at[p].y, s_lay[s].section[p]);
            for (int q = 0; q < NPAL; ++q) if (row[p][q] >= 0) fprintf(stderr, " %d->%d", q, row[p][q]);
            fprintf(stderr, "\n");
        }
    }
    done[i7] = 1;
    return 1;
}
/* Which columns (page * 32 + 0-31) are on the screen with column at: those less than a screen away in its room, and, where the way goes up or
 * down from its page, all of the other page's. */
enum { VIEW7 = 35, POS7 = M4_MAX_PAGES * 32 };           /* 33 columns are on the screen, two more for the camera's way in a frame */
/* Spring Man's big room (11, 2)-(13, 5): rooms change up and down there with the picture anywhere between two pages (mm6_e7_spring.h, sp_room7) */
static int big7(int s, int p) { return s == MM7 + 1 && p >= 17 && p < 30; }
static int with7(int s, int at, int c)
{
    const int p = at >> 5, q = c >> 5;
    const RoomAt *g = k_route[s].at;
    if (big7(s, p) && big7(s, q) && abs(g[p].y - g[q].y) == 1) return abs(g[p].x * 32 + (at & 31) - g[q].x * 32 - (c & 31)) < VIEW7;
    if (s_lay[s].section[p] == s_lay[s].section[q]) return abs(at - c) < VIEW7;
    return (int)(s_near[s][p] >> q & 1);
}
/* How far apart the colours of two tiles are to the eye, over every palette the first is drawn with (uses: a bit each) */
static int apart7(const Tile7 *a, const Tile7 *b, unsigned uses, const Pal7 *pal, int most)
{
    int d = 0;
    for (int q = 0; q < NPAL && d < most; ++q) {
        unsigned rgb[4] = {0};
        if (!(uses >> q & 1)) continue;
        for (int i = 0; i < pal[q].n; ++i) {             /* (the glowing ones at about their middle) */
            const uint8_t c = pal[q].c[i];
            rgb[i + 1] = mm6_select_nes_rgb(uses >> 16 ? c & 0x3F : c == 0x8F ? 0x12 : c >= 0x80 ? 0x2B : c);
        }
        for (int j = 0; j < 64 && d < most; ++j) {
            const int sh = 7 - (j & 7), y = j >> 3;
            const unsigned u = rgb[(a->px[0][y] >> sh & 1) | (a->px[0][8 + y] >> sh & 1) << 1], v = rgb[(b->px[0][y] >> sh & 1) | (b->px[0][8 + y] >> sh & 1) << 1];
            if (u != v) d += abs((int)(u >> 16 & 255) - (int)(v >> 16 & 255)) + abs((int)(u >> 8 & 255) - (int)(v >> 8 & 255)) + abs((int)(u & 255) - (int)(v & 255));
        }
    }
    return d;
}
/* The columns on the screen with its left edge at column at (of a room), or (other >= 0) those of the page and of other, in the big room those of both rooms: column i of
 * span7's, -1: none there */
static int span7(int s, int at, int other) { return other < 0 ? VIEW7 : big7(s, at >> 5) ? 2 * VIEW7 : 64; }
static int col7_at(int s, int at, int other, int i)
{
    const int half = span7(s, at, other) / 2, from = other >= 0 && i >= half ? other * 32 + (at & 31) : at, col = from + (other >= 0 ? i % half : i);
    return col >= k_route[s].pages * 32 || s_lay[s].section[col >> 5] != s_lay[s].section[from >> 5] ? -1 : col;
}
/* rooms can change from page at / 32 to p, with the picture's edge at column at (each pair once) */
static int turn7_at(int s, int at, int p)
{
    return (!(at & 31) || (big7(s, at >> 5) && big7(s, p))) && p > at >> 5 && (s_near[s][at >> 5] >> p & 1) && s_lay[s].section[p] != s_lay[s].section[at >> 5];
}
/* Tiles that share a slot though both can be on the screen (Wily's castle): only while rooms change, and then the one of the room the camera is
 * in shows in both. So neither room has to do with fewer tiles for good. The number of the first of them. */
static int16_t s_cls7[T7_MAX];
/* the tiles on it (those that share a slot are one): their number */
static int seen7(int s, int pages, int16_t (*id)[ROWS7][16][4], int at, int other, uint8_t *on)
{
    int n = 0;
    memset(on, 0, T7_MAX);
    on[0] = 1; n = 1;                                    /* (every page has the empty tile) */
    for (int i = 0; i < span7(s, at, other); ++i) {
        const int col = col7_at(s, at, other, i);
        if (col < 0) continue;
        for (int r = 0; r < 2 * ROWS7; ++r) {
            const int t = id[col >> 5][r >> 1][col >> 1 & 15][(r & 1) << 1 | (col & 1)];
            if (t >= 0) { n += !on[s_cls7[t]]; on[s_cls7[t]] = 1; }
        }
    }
    return n;
}
/* (Wily's castle) Tile a becomes b for good: how much that is seen, by what the tiles looked like before anything was merged and by how often they are there */
static int16_t s_with7[T7_MAX];                          /* the next one that became the same, -1 */
static int s_often7[T7_MAX];
static int cost7(int i7, int a, int b, const uint16_t *uses, const Pal7 *pal, int32_t *apart, int most)
{
    const int nt = s_nt7[i7];
    int64_t d = 0;
    for (int m = a; m >= 0 && d < most; m = s_with7[m]) {
        int32_t *const e = &apart[m * nt + b];
        if (*e < 0) *e = apart7(&s_t7[i7][m], &s_t7[i7][b], uses[m] | 1u << 16, pal, 1 << 24);
        d += (int64_t)*e * (8 + (s_often7[m] < 24 ? s_often7[m] : 24)) / 8;
    }
    return d < most ? (int)d : most;
}
static void join7(int a, int b) { int m = b; while (s_with7[m] >= 0) m = s_with7[m]; s_with7[m] = (int16_t)a; }
/* Where rooms change and both have more than 256: the most alike of the one and the other, never seen together otherwise, share a slot */
static int share7(int s, int pages, int16_t (*id)[ROWS7][16][4], const uint16_t *uses, const Pal7 *pal, int32_t *apart)
{
    enum { WORDS = POS7 / 64 };
    const int i7 = s - MM7, n = pages * 32, nt = s_nt7[i7];
    static uint64_t col[T7_MAX][WORDS], by[T7_MAX][WORDS];   /* the columns with a tile (or one that shares its slot), and those on the screen with them in a room */
    static uint8_t on[T7_MAX], in[2][T7_MAX];
    static int16_t next[T7_MAX];                         /* the next one with its slot, -1 */
    enum { FOR_GOOD = 32 };                               /* how much more a difference counts that stays */
    int shared = 0, worst = 0, peak = 0, fewer = 0, most = 0;
    memset(col, 0, sizeof col); memset(by, 0, sizeof by); memset(next, -1, sizeof next);
    for (int c = 0; c < n; ++c) for (int r = 0; r < 2 * ROWS7; ++r) {
        const int t = id[c >> 5][r >> 1][c >> 1 & 15][(r & 1) << 1 | (c & 1)];
        if (t <= 0 || col[t][c >> 6] >> (c & 63) & 1) continue;
        col[t][c >> 6] |= 1ull << (c & 63);
        for (int q = c - VIEW7 + 1; q < c + VIEW7; ++q) if (q >= 0 && q < n && s_lay[s].section[q >> 5] == s_lay[s].section[c >> 5]) by[t][q >> 6] |= 1ull << (q & 63);
    }
    for (int at = 0; at < n; at += 32) for (int p = 0; p < pages; ++p) {
        if (!turn7_at(s, at, p)) continue;
        for (int have; (have = seen7(s, pages, id, at, p, on)) > T7_SLOTS; ) {
            int from = 0, to = 0, least = 1 << 24;
            memset(in, 0, sizeof in);
            for (int i = 0; i < 64; ++i) for (int r = 0; r < 2 * ROWS7; ++r) {
                const int c = (i < 32 ? at : p * 32) + (i & 31), t = id[c >> 5][r >> 1][c >> 1 & 15][(r & 1) << 1 | (c & 1)];
                if (t > 0) in[i >> 5][s_cls7[t]] = 1;
            }
            for (int a = 1; a < nt; ++a) for (int b = 1; in[0][a] && !in[1][a] && b < nt; ++b) {
                uint64_t both = 0;
                int d = 0;
                if (!in[1][b] || in[0][b] || !s_t7[i7][a].n || !s_t7[i7][b].n) continue;
                for (int w = 0; w < WORDS; ++w) both |= col[a][w] & by[b][w];
                if (both) continue;
                for (int x = a; x >= 0 && d < least; x = next[x]) for (int y = b; y >= 0 && d < least; y = next[y]) {   /* (as far as the two least alike) */
                    int32_t *const e = &apart[x * nt + y], *const f = &apart[y * nt + x];
                    if (*e < 0) *e = apart7(&s_t7[i7][x], &s_t7[i7][y], uses[x] | 1u << 16, pal, 1 << 24);
                    if (*f < 0) *f = apart7(&s_t7[i7][y], &s_t7[i7][x], uses[y] | 1u << 16, pal, 1 << 24);
                    if (*e > d) d = *e;
                    if (*f > d) d = *f;
                }
                if (d < least) { least = d; from = a; to = b; }
            }
            /* .. or two of them become one for good, where that is hardly seen */
            int one = 0, two = 0, close = least / FOR_GOOD;
            for (int a = 1; a < nt; ++a) for (int b = 1; on[s_cls7[a]] && s_cls7[a] == a && next[a] < 0 && s_t7[i7][a].n == 1 && b < nt; ++b) {
                if (a == b || !on[b] || s_cls7[b] != b || next[b] >= 0 || s_t7[i7][b].n != 1 || !(in[0][a] | in[1][a]) || !(in[0][b] | in[1][b])) continue;
                const int d = cost7(i7, a, b, uses, pal, apart, close);
                if (d < close) { close = d; one = a; two = b; }
            }
            if (one) {
                for (int i = 0; i < pages * ROWS7 * 64; ++i) { int16_t *t = &id[i / (ROWS7 * 64)][i >> 6 & (ROWS7 - 1)][i >> 2 & 15][i & 3]; if (*t == one) *t = (int16_t)two; }
                join7(one, two);
                for (int w = 0; w < WORDS; ++w) { col[two][w] |= col[one][w]; by[two][w] |= by[one][w]; }
                ++fewer; if (close > most) most = close;
                continue;
            }
            if (!from) return 0;
            int last = from;
            for (int x = from; x >= 0; x = next[x]) { s_cls7[x] = (int16_t)to; last = x; }
            next[last] = next[to]; next[to] = (int16_t)from;
            for (int w = 0; w < WORDS; ++w) { col[to][w] |= col[from][w]; by[to][w] |= by[from][w]; }
            ++shared;
            if (least > worst) worst = least;
            if (have > peak) peak = have;
        }
    }
    if (getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM7 stage %d: %d tiles share a slot while rooms change (at most %d on the screen; the least alike %d apart), %d more merged (%d apart)\n", i7 + 1, shared, peak, worst, fewer, most);
    return 1;
}
/* A page and those it changes to have more 16x16 blocks than MM6 has numbers for (Wily's castle): the most alike of them become one, on these pages */
static void blocks7(int s, int pages, int16_t (*id)[ROWS7][16][4], uint8_t (*pal9)[ROWS7][16], const Pal7 *pal, const uint16_t *uses, int32_t *apart)
{
    enum { MOST = 240, ALL = 1024 };
    typedef struct { int16_t t[4]; uint8_t pal; uint16_t attr; } Block;
    static Block b[ALL];
    const int i7 = s - MM7, nt = s_nt7[i7];
    int fewer = 0, most = 0;
    for (int p = 0; p < pages; ++p) for (;;) {
        int n = 0, one = -1, two = -1, least = 1 << 24;
#define EACH7(q, c) for (int q = 0; q < pages; ++q) if (mm6x9_beside(s, q, p, p + 1)) for (int c = 0; c < 256; ++c)
#define SAME7(e, q, c) (!memcmp((e).t, id[q][(c) >> 4][(c) & 15], sizeof (e).t) && (e).pal == pal9[q][(c) >> 4][(c) & 15] && (e).attr == s_cell[s][q][(c) >> 4][(c) & 15].attr)
        EACH7(q, c) {
            int i = 0;
            while (i < n && !SAME7(b[i], q, c)) ++i;
            if (i < n || n == ALL) continue;
            memcpy(b[n].t, id[q][c >> 4][c & 15], sizeof b[n].t); b[n].pal = pal9[q][c >> 4][c & 15]; b[n++].attr = s_cell[s][q][c >> 4][c & 15].attr;
        }
        if (n <= MOST) break;
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) {
            int d = 0;
            if (i == j || b[i].pal != b[j].pal || b[i].attr != b[j].attr) continue;
            for (int k = 0; k < 4 && d < least; ++k) {
                const int x = b[i].t[k], y = b[j].t[k];
                if (x == y) continue;
                if (x < 0 || y < 0 || s_t7[i7][x].n != 1 || s_t7[i7][y].n != 1) { d = 1 << 24; break; }
                int32_t *const e = &apart[x * nt + y];
                if (*e < 0) *e = apart7(&s_t7[i7][x], &s_t7[i7][y], uses[x] | 1u << 16, pal, 1 << 24);
                d += *e;
            }
            if (d < least) { least = d; one = i; two = j; }
        }
        if (one < 0) break;
        EACH7(q, c) if (SAME7(b[one], q, c)) memcpy(id[q][c >> 4][c & 15], b[two].t, sizeof b[two].t);
        ++fewer; if (least > most) most = least;
#undef EACH7
#undef SAME7
    }
    if (fewer && getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM7 stage %d: %d 16x16 blocks merged (the least alike %d apart)\n", i7 + 1, fewer, most);
}
static int build_tiles7(int i7, int pages, int16_t (*id)[ROWS7][16][4], uint8_t (*pal9)[ROWS7][16], const Pal7 *pal, uint8_t (*slot)[ROWS7][16][4])
{
    enum { WORDS = POS7 / 64 };
    const int s = MM7 + i7, n = pages * 32, MOST = i7 == 1 ? 248 : 256;   /* (Spring Man: with fewer to a screen the slots go round) */
    static uint16_t uses[T7_MAX];
    static uint8_t on[T7_MAX];
    static int often[T7_MAX];                            /* (Spring Man: the plain wall is one tile and the sky nine, and a whole room would get what those are merged into) */
    int merged = 0, worst = 0, peak = 0;
    memset(often, 0, sizeof often);
    int32_t *const apart = malloc(sizeof *apart * (size_t)s_nt7[i7] * (size_t)s_nt7[i7]);   /* (how far two are apart, -1 not known yet) */
    if (!apart) return 0;
    memset(apart, 0xFF, sizeof *apart * (size_t)s_nt7[i7] * (size_t)s_nt7[i7]);
    memset(uses, 0, sizeof uses);
    for (int p = 0; p < pages; ++p) for (int c = 0; c < ROWS7 * 16; ++c) for (int t = 0; t < 4; ++t)
        if (id[p][c >> 4][c & 15][t] >= 0) { uses[id[p][c >> 4][c & 15][t]] |= (uint16_t)(pal9[p][c >> 4][c & 15] == 0xFF ? 0 : 1u << pal9[p][c >> 4][c & 15]); ++often[id[p][c >> 4][c & 15][t]]; }
    /* Spring Man's stars, the ends of his consoles and the dials of his screens: a few thin lines, and without some of them the picture is broken */
    static const uint16_t k_dear[] = {0x38, 0x39, 0x48, 0x49, 0x78, 0x7B, 0x88, 0x8B, 0xE9, 0xEA, 0xED, 0xEE, 0x10A, 0x11A};
    static uint8_t dear[T7_MAX];
    memset(dear, 0, sizeof dear);
    for (int p = 0; i7 == 1 && p < pages; ++p) for (int c = 16; c < 240; ++c) {
        const Rm7Map *m = mm6_rm7_map(i7);
        const RoomAt *g = &k_route[s].at[p];
        const int16_t *to = id[p][c >> 4][c & 15];
        unsigned i = 0;
        while (i < sizeof k_dear / sizeof k_dear[0] && k_dear[i] != m->chip[0][(g->y * ROOM_ROWS + (c >> 4) - 1) * m->w + g->x * 16 + (c & 15)]) ++i;
        for (int t = 0; i < sizeof k_dear / sizeof k_dear[0] && t < 4; ++t) if (to[t] > 0 && often[to[t]] < 200) dear[to[t]] = 1;   /* (not the plain wall) */
    }
    for (int t = 0; t < T7_MAX; ++t) s_cls7[t] = (int16_t)t;
    memset(s_with7, -1, sizeof s_with7); memcpy(s_often7, often, sizeof s_often7);
    if (i7 >= 8) blocks7(s, pages, id, pal9, pal, uses, apart);
    for (int at = 0; at < n; ++at) for (int p = -1; p < pages; ++p) {
        if (p >= 0 && (i7 >= 8 || !turn7_at(s, at, p))) continue;
        for (int have; (have = seen7(s, pages, id, at, p, on)) > MOST; ++merged) {
            int from = 0, to = 0, least = 1 << 24;
            for (int a = 1; a < s_nt7[i7]; ++a) for (int b = 1; on[a] && s_t7[i7][a].n == 1 && b < s_nt7[i7]; ++b) {
                if (a == b || !on[b] || s_t7[i7][b].n != 1) continue;
                if (i7 >= 8) {
                    const int d = cost7(i7, a, b, uses, pal, apart, least);
                    if (d < least) { least = d; from = a; to = b; }
                    continue;
                }
                int32_t *const d_ = &apart[a * s_nt7[i7] + b];
                if (*d_ < 0) *d_ = apart7(&s_t7[i7][a], &s_t7[i7][b], uses[a] | (i7 ? 1u << 16 : 0), pal, 1 << 24);
                const int d = i7 == 1 ? *d_ * (often[a] > 200 ? 8 : often[a] > 24 ? 5 : 1) * (dear[a] ? 8 : 1) : *d_;
                if (d < least) { least = d; from = a; to = b; }
            }
            if (!from) { free(apart); return 0; }
            if (i7 >= 8) join7(from, to);
            for (int i = 0; i < pages * ROWS7 * 64; ++i) { int16_t *t = &id[i / (ROWS7 * 64)][i >> 6 & (ROWS7 - 1)][i >> 2 & 15][i & 3]; if (*t == from) *t = (int16_t)to; }
            if (uses[to] != (uses[to] | uses[from])) for (int b = 0; b < s_nt7[i7]; ++b) apart[to * s_nt7[i7] + b] = -1;
            uses[to] |= uses[from]; often[to] += often[from];
            if (least > worst) worst = least;
            if (have > peak) peak = have;
        }
    }
    if (i7 >= 8 && !share7(s, pages, id, uses, pal, apart)) { free(apart); return 0; }
    free(apart);
    /* the uses of a tile that can be on the screen together are one, with one slot */
    static struct { int16_t tile; uint64_t at[WORDS]; } use[T7_MAX * 2];
    int nuse = 0;
    static uint64_t view[POS7][WORDS], full[T7_SLOTS][WORDS];
    static uint8_t of[T7_MAX * 2];                       /* its slot */
    static int16_t last[T7_MAX];
    memset(view, 0, sizeof view); memset(full, 0, sizeof full); memset(last, -1, sizeof last);
    for (int a = 0; a < n; ++a) for (int b = 0; b < n; ++b) if (with7(s, a, b)) view[a][b >> 6] |= 1ull << (b & 63);
    memset(use, 0, sizeof use[0]); of[0] = 0; nuse = 1;  /* (the empty tile: slot 0 everywhere) */
    for (int c = 0; c < n; ++c) for (int r = 0; r < 2 * ROWS7; ++r) {
        const int own = id[c >> 5][r >> 1][c >> 1 & 15][(r & 1) << 1 | (c & 1)], t = own < 0 ? own : s_cls7[own];
        int mine = -1;
        if (t < 0) continue;
        for (int u = nuse - 1; t && u >= 0; --u) {
            uint64_t both = 0;
            if (use[u].tile != t) continue;
            for (int w = 0; w < WORDS; ++w) both |= use[u].at[w] & view[c][w];
            if (!both) continue;
            if (mine < 0) { mine = u; use[u].at[c >> 6] |= 1ull << (c & 63); continue; }
            for (int w = 0; w < WORDS; ++w) use[mine].at[w] |= use[u].at[w];
            use[u].tile = -1;                            /* (two that this column joins) */
        }
        if (!t || mine >= 0) continue;
        if (nuse == T7_MAX * 2) return 0;
        memset(&use[nuse], 0, sizeof use[0]); use[nuse].tile = (int16_t)t; use[nuse++].at[c >> 6] |= 1ull << (c & 63);
    }
    /* Slots: first where the screen is nearly full, in the order of their first columns (then the slots are enough when the screen's
     * tiles are); then each other tile, the widest spread first, for all its uses at once where a slot is free for them (one slot a
     * tile: fewer of MM6's blocks), else for one after the other. */
    static uint64_t about[T7_MAX * 2][WORDS];
    static uint8_t tight[POS7], placed[T7_MAX * 2];
    static struct { int16_t t; int16_t n; } order[T7_MAX];
    static int16_t many[POS7];                           /* the most tiles that column is seen with */
    static uint8_t first[T7_MAX * 2];                    /* the uses that found no slot in an earlier try */
    int real = 0, norder = 0, tries = 0;
    memset(first, 0, sizeof first);
    memset(about, 0, sizeof about); memset(many, 0, sizeof many);
    for (int at = 0; at < n; ++at) for (int p = -1; p < pages; ++p) {
        if (p >= 0 && !turn7_at(s, at, p)) continue;
        const int have = seen7(s, pages, id, at, p, on);
        for (int i = 0, c; i < span7(s, at, p); ++i) if ((c = col7_at(s, at, p, i)) >= 0 && have > many[c]) many[c] = (int16_t)have;
    }
    for (int u = 1; u < nuse; ++u) for (int c = 0; use[u].tile >= 0 && c < n; ++c) if (use[u].at[c >> 6] >> (c & 63) & 1) for (int w = 0; w < WORDS; ++w) about[u][w] |= view[c][w];
    static int16_t head[T7_MAX], next[T7_MAX * 2], spread[T7_MAX];   /* a tile's uses in order, and the columns of all of them */
    static struct { uint8_t from, to; } word[T7_MAX * 2];            /* the words of about[] that are not 0 */
    memset(head, -1, sizeof head); memset(spread, 0, sizeof spread);
    for (int u = nuse - 1; u > 0; --u) {
        if (use[u].tile < 0) continue;
        next[u] = head[use[u].tile]; head[use[u].tile] = (int16_t)u;
        word[u].from = WORDS; word[u].to = 0;
        for (int w = 0; w < WORDS; ++w) {
            for (uint64_t b = use[u].at[w]; b; b &= b - 1) ++spread[use[u].tile];
            if (about[u][w]) { if (word[u].from == WORDS) word[u].from = (uint8_t)w; word[u].to = (uint8_t)(w + 1); }
        }
    }
#define FREE7(k, u) free_ = 1; for (int w = word[u].from; w < word[u].to && free_; ++w) free_ = !(full[k][w] & about[u][w])
#define PUT7(k, u) { for (int w = word[u].from; w < word[u].to; ++w) full[k][w] |= use[u].at[w]; of[u] = (uint8_t)(k); placed[u] = 1; last[use[u].tile] = (int16_t)(k); ++real; }
again:
    real = norder = 0;
    memset(placed, 0, sizeof placed); memset(order, 0, sizeof order); memset(full, 0, sizeof full); memset(last, -1, sizeof last);
    for (int c = 0; c < n; ++c) tight[c] = many[c] > 236;
    for (int pass = -1; pass < 2; ++pass) {
        for (int u = 1; u < nuse; ++u) {
            int in = pass > 0, k = -1, free_;
            if (use[u].tile < 0 || placed[u] || (pass < 0 && !first[u])) continue;
            in |= first[u];
            for (int c = 0; c < n && !in; ++c) in = tight[c] && (use[u].at[c >> 6] >> (c & 63) & 1);
            if (!in) continue;
            if (last[use[u].tile] > 0) { FREE7(last[use[u].tile], u); if (free_) k = last[use[u].tile]; }
            for (int q = 1; q < T7_SLOTS && k < 0; ++q) { FREE7(q, u); if (free_) k = q; }
            if (k < 0) {                                 /* no slot left: this one first, all again */
                if (++tries == 100) return 0;
                first[u] = 1;
                goto again;
            }
            PUT7(k, u)
        }
        if (pass) continue;
        for (int t = 1; t < s_nt7[i7]; ++t) {
            const int wide = spread[t];
            int at = norder++;
            for (; at && order[at - 1].n < wide; --at) order[at] = order[at - 1];
            order[at].t = (int16_t)t; order[at].n = (int16_t)wide;
        }
        for (int i = 0; i < norder; ++i) {
            const int t = order[i].t;
            for (int q = last[t] > 0 ? 0 : 1, done = 0; q < T7_SLOTS && !done; ++q) {
                const int k = q ? q : last[t];
                int free_ = 1;
                for (int u = head[t]; u >= 0 && free_; u = next[u]) if (!placed[u]) { FREE7(k, u); }
                if (!free_) continue;
                for (int u = head[t]; u >= 0; u = next[u]) if (!placed[u]) PUT7(k, u)
                done = 1;
            }
        }
    }
#undef FREE7
#undef PUT7
    if (!s_slot7[i7] && !(s_slot7[i7] = malloc(POS7 * sizeof *s_slot7[i7]))) return 0;
    static int far_[POS7][T7_SLOTS];
    memset(s_own7[i7], 0, sizeof s_own7[i7]);
    for (int c = 0; c < n; ++c) for (int k = 0; k < T7_SLOTS; ++k) { s_slot7[i7][c][k] = (int16_t)(k ? -1 : 0); far_[c][k] = k ? 1 << 20 : 0; }
    for (int a = 0; a < n; ++a) for (int r = 0; r < 2 * ROWS7; ++r) {   /* (the tile of its class that a column has) */
        const int t = id[a >> 5][r >> 1][a >> 1 & 15][(r & 1) << 1 | (a & 1)];
        int u = 1;
        if (t <= 0) continue;
        while (u < nuse && (use[u].tile != s_cls7[t] || !(use[u].at[a >> 6] >> (a & 63) & 1))) ++u;
        if (u == nuse) return 0;
        s_own7[i7][a][of[u] >> 6] |= 1ull << (of[u] & 63);
        for (int c = 0; c < n; ++c) {                    /* the nearest: in the room, over the way up or down, elsewhere */
            const int d = s_lay[s].section[a >> 5] == s_lay[s].section[c >> 5] ? abs(a - c) : 64 + abs(a - c);
            if (d < far_[c][of[u]]) { far_[c][of[u]] = d; s_slot7[i7][c][of[u]] = (int16_t)t; }
        }
    }
    for (int i = 0; i < pages * ROWS7 * 64; ++i) {
        const int p = i / (ROWS7 * 64), y = i >> 6 & (ROWS7 - 1), x = i >> 2 & 15, t = id[p][y][x][i & 3], c = p * 32 + x * 2 + (i & 1);
        int k = 0;
        if (t < 0) continue;
        while (k < T7_SLOTS && (s_slot7[i7][c][k] != t || (k && !(full[k][c >> 6] >> (c & 63) & 1)))) ++k;
        if (k == T7_SLOTS) return 0;
        slot[p][y][x][i & 3] = (uint8_t)k;
    }
    if (getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM7 stage %d: %d tiles merged (at most %d on the screen; the least alike %d apart), %d uses\n", i7 + 1, merged, peak, worst, real);
    if (tries && getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM7 stage %d: the slots needed %d more tries\n", i7 + 1, tries);
    return 1;
}

/* the 16 bytes slot k has now when column c is in the middle */
static const uint8_t *slot7(int i7, int c, int k)
{
    const int t = s_slot7[i7][c][k];
    if (t < 0) return NULL;
    const Tile7 *a = &s_t7[i7][t];
    if (!a->n) return liquid7(MM7 + i7, a->px[0][0], a->px[0][1]);
    return a->px[a->who ? mm6_e7_step(MM7 + i7, a->who, t7()) % a->n : a->n > 1 ? step7(MM7 + i7, t7(), a->n) : 0];
}
const uint8_t *mm6x7_tile(int k, int x, int tile)
{
    const int s = mm6x_x9_stage(k);
    return s < MM7 || !s_have[s] || x < 0 || x >= k_route[s].pages * 256 || tile < 0 || tile >= T7_SLOTS ? NULL : slot7(s - MM7, x >> 3, tile);
}
/* The part of the map for the camera at page `page`. It has that page, those beside it and where a way leads from it. In a room higher and wider than the picture he can be over or under
 * the page beside it too (Spring Man's big room: the camera on page 17, he at its right, over page 21), which that part may not have: MM6 read there what it had of an older page, and he
 * was crushed in the air (F9 report 18ff65). Then the part that has all of them; the pages over the picture's as well if one has (only he at the picture's very top looks there). */
static int part7_has(int s, int part, int page)
{
    const int *sp = s_lay[s].split, to = part < M4_MAX_PARTS - 1 ? sp[part] : 0;
    return page < 0 || mm6x9_beside(s, page, part ? sp[part - 1] : 0, to ? to : s_lay[s].pages);
}
int mm6x7_part(int s, int page)
{
    static uint8_t known[MM6X_MM7_STAGES][M4_MAX_PAGES];  /* the part + 1 (by the stage's data alone: no state) */
    const int usual = m4_part(s_lay[s].split, page);
    if (s < MM7 || !s_have[s] || page < 0 || page >= k_route[s].pages || !mm6_tall_same(s, page, page + 1)) return usual;
    uint8_t *const is = &known[s - MM7][page];
    if (*is) return *is - 1;
    const RoomAt g = k_route[s].at[page];
    int best = usual;
    for (int over = 1; over >= 0; --over) for (int n = -1; n < M4_MAX_PARTS; ++n) {
        const int part = n < 0 ? usual : n;              /* (the usual one if it will do) */
        int all = !part || s_lay[s].split[part - 1];
        for (int dx = 0; dx < 2 && all; ++dx) for (int dy = -over; dy < 2 && all; ++dy) {
            const int q = mm6x9_page_of(s, g.x + dx, g.y + dy);
            all = q < 0 || !mm6_tall_same(s, page, q) || part7_has(s, part, q);
        }
        if (all) { best = part; over = -1; break; }
    }
    *is = (uint8_t)(best + 1);
    if (getenv("MM6X_LAYOUT")) fprintf(stderr, "[crossover] MM7 stage %d page %d: part %d for %d\n", s - MM7 + 1, page, best, usual);
    return best;
}
/* A wide picture sees into pages two away, which the part of the map for the camera's page may not have: those cells from the stage itself. 0: it has them */
int mm6x7_beyond(int k, int x, int y, uint8_t *tile, uint8_t *pal)
{
    const int s = mm6x_x9_stage(k), page = x >> 8, cam = R(0x57);
    uint8_t t[4];
    if (s < MM7 || !s_have[s]) return 0;
    if (part7_has(s, mm6x7_part(s, cam), page) || mm6x9_cell(s, page, x >> 4 & 15, y >> 4, t, pal) < 0) return 0;
    *tile = t[(y >> 2 & 2) | (x >> 3 & 1)];
    return 1;
}
/* CHR-RAM's BG half has the tiles of the columns on the screen while it has the stage's tiles at all (not a menu's): then nothing in
 * it is something else than one of the tiles that slot can have. All other slots keep what they had: in a change of rooms up or down
 * $57 is the next room's page, and the page he leaves is still to be seen (no slot has a tile of both: with7). */
static struct { uint64_t slot[T7_SLOTS / 64]; int64_t s; } s_lent7;   /* the slots something else has now, a big picture (mm6x7_lend), in stage s (0 none) */
static void tiles7(int s, int page)
{
    const int i7 = s - MM7, n = k_route[s].pages * 32;
    size_t len = 0;
    const uint8_t *ram = cyc_chr_ram(&len), *want[T7_SLOTS];
    int differ = 0, strange = 0;
    const int x = page * 256 + (R(0x58) && !big7(s, page) ? 0 : R(0x56));
    if (!ram || len < 0x1000) return;
    memset(want, 0, sizeof want);
    for (int c = x >> 3; c <= (x + 255) >> 3 && c < n; ++c)
        for (int k = 0; k < T7_SLOTS; ++k)
            if (!want[k] && s_own7[i7][c][k >> 6] >> (k & 63) & 1) differ += (want[k] = slot7(i7, c, k)) && memcmp(ram + k * 16, want[k], 16);
    const Route *r = &k_route[s];                        /* (the room behind a boss door to the right comes in with its own tiles) */
    if (page + 1 < r->pages && s_lay[s].section[page + 1] != s_lay[s].section[page] && s_near[s][page] >> (page + 1) & 1 && r->at[page + 1].x == r->at[page].x + 1 && r->at[page + 1].y == r->at[page].y)
        for (int c = (page + 1) * 32; c < (page + 2) * 32; ++c)
            for (int k = 0; k < T7_SLOTS; ++k)
                if (!want[k] && s_own7[i7][c][k >> 6] >> (k & 63) & 1) differ += (want[k] = slot7(i7, c, k)) && memcmp(ram + k * 16, want[k], 16);
    if (!differ) return;
    for (int k = 0; k < T7_SLOTS && strange <= 16; ++k) {
        int known = 0, was = -1;
        if (s_lent7.s == s && s_lent7.slot[k >> 6] >> (k & 63) & 1) continue;
        for (int at = 0; at < n && !known; ++at) {
            const int t = s_slot7[i7][at][k];
            if (t == was) continue;
            was = t;
            if (t >= 0 && !s_t7[i7][t].n) known = 1;     /* (the liquid: as high as it was) */
            for (int f = 0; t >= 0 && f < s_t7[i7][t].n && !known; ++f) known = !memcmp(ram + k * 16, s_t7[i7][t].px[f], 16);
        }
        strange += was >= 0 && !known;
    }
    if (strange > 16) return;
    for (int k = 0; k < T7_SLOTS; ++k)
        for (int b = 0; want[k] && b < 16; ++b) if (ram[k * 16 + b] != want[k][b]) cyc_mod_chr_poke((uint16_t)(k * 16 + b), want[k][b]);
}
/* For a big picture in the background: the slots that have tiles of the columns from world x0 to x1; and which it takes (NULL: it is gone, they get theirs again) */
void mm6x7_used(int k, int x0, int x1, uint64_t used[4])
{
    const int s = mm6x_x9_stage(k);
    memset(used, 0, 32);
    for (int c = x0 < 0 ? 0 : x0 >> 3; s >= MM7 && c <= x1 >> 3 && c < k_route[s].pages * 32; ++c) for (int i = 0; i < 4; ++i) used[i] |= s_own7[s - MM7][c][i];
}
void mm6x7_lend(int k, const uint64_t *slots)
{
    const int s = mm6x_x9_stage(k), c0 = (R(0x57) << 8 | R(0x56)) >> 3;
    if (s >= MM7 && s_lent7.s == s)                      /* (at once: tiles7 takes more than 16 strange ones for a menu's, and waits) */
        for (int i = 1; i < T7_SLOTS; ++i) {
            const uint64_t bit = 1ull << (i & 63);
            const uint8_t *t = NULL;
            if (!(s_lent7.slot[i >> 6] & bit) || (slots && slots[i >> 6] & bit)) continue;
            for (int c = c0; c < c0 + 36 && c < k_route[s].pages * 32 && !t; ++c) if (s_own7[s - MM7][c][i >> 6] & bit) t = slot7(s - MM7, c, i);
            if (!t && c0 < k_route[s].pages * 32) t = slot7(s - MM7, c0, i);
            for (int b = 0; t && b < 16; ++b) cyc_mod_chr_poke((uint16_t)(i * 16 + b), t[b]);
        }
    if (slots) { memcpy(s_lent7.slot, slots, sizeof s_lent7.slot); s_lent7.s = s; }
    else memset(&s_lent7, 0, sizeof s_lent7);
}
int mm6x7_lent(void) { return s_lent7.s != 0; }
/* The stage is over, the next screen loads its own tiles: nothing is given back (the Wily Machine's went over the select page's, F9 a033dd) */
void mm6x7_lend_over(void) { memset(&s_lent7, 0, sizeof s_lent7); }
/* Black that glows (pc/NAME.pc): the colours a cycle names, at time t7() */
/* Burst Man's crab beaten: the orange liquid of its room and the shaft turns purple once (pc/yakueki.pc, rm7fc.exe $4D0F63) */
static void turn7(int s, int page, uint8_t out[16])
{
    const int at = (s == MM7 && (page == 13 || page == 14)) || (s == MM7 + 10 && page >= 29 && page <= 33) ? mm6_e7_purple(s) : 0;   /* (and Wily 3's) */
    if (at <= 0 || !s_turn7.rows) return;
    int f = at * s_turn7.n / s_turn7.frames;
    if (f >= s_turn7.n) f = s_turn7.n - 1;
    for (int i = 0; i < 16; ++i)
        for (int q = 0; q < s_turn7.rows; ++q) if (out[i] == (s_turn7.c[q][0] & 0x3F)) { out[i] = s_turn7.c[q][f] & 0x3F; break; }
}
static int moving7(int s, int page)                      /* the rows of a page that move (mm6x9_moving) */
{
    int rows = 0;
    for (int n = 0; n < NCYC7; ++n) {
        const Rm7Cycle *c = &s_cyc7[n];
        if (k_cycle7[n].i7 != s - MM7 || !c->rows) continue;
        for (int i = 0; i < 16; ++i) {
            const int src = s_src[s][page][i];
            const uint8_t own = src == 0xFF ? 0 : s_own7c[s - MM7][src >> 4][src & 15];
            for (int q = 0; q < c->rows; ++q) if (own && own == c->c[q][0]) rows |= 1 << (i >> 2);
        }
    }
    return rows;
}
static void colours7(int s, int page, uint8_t out[16])
{
    turn7(s, page, out);
    for (int n = 0, mine = 0; n < NCYC7; ++n) {
        const Rm7Cycle *c = &s_cyc7[n];
        if (k_cycle7[n].i7 != s - MM7 || !c->rows) continue;
        int f = mm6_e7_glow(s, mine++, page, t7());
        if (f == -1) continue;
        if (f < 0) f = c->frames >= c->n ? (int)(t7() % (unsigned)c->frames) / (c->frames / c->n) : 0;   /* ($458471: whole frames, the last step has what is left) */
        if (f >= c->n) f = c->n - 1;
        for (int i = 0; i < 16; ++i) {
            const int src = s_src[s][page][i];
            if (src == 0xFF) continue;
            const uint8_t own = s_own7c[s - MM7][src >> 4][src & 15];
            for (int q = 0; q < c->rows; ++q) if (own && own == c->c[q][0]) { const uint8_t v = c->c[q][f]; out[i] = (v & 15) >= 13 || (v & 0xC0) == 0x40 ? 0x0F : v & 0x3F; }   /* (its colours 64-127 are black: teruteru.pc) */
        }
    }
    for (int d = mm6_e7_dark(s, page); d > 0; --d)       /* (4582D0: a row of the NES palette down for each) */
        for (int i = 0; i < 16; ++i) out[i] = (uint8_t)(out[i] < 0x10 ? 0x0F : out[i] - 0x10);
}

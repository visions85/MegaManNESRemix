/* MM6's own ice and boxes for the other games' weapons (mm6_cells.h). What MM6 does: a shot probes the terrain (3E:D9CD: type in
 * $11, the 16 x 16 cell's number in $13), then
 * - ice, 38:8DB5 (Flame Blast only): the two cells of the 32 px row become their alternate entries (3E:DB94 sets the number's
 *   bit in $0340, 3E:D92E draws the cell from $9B00-$9F00), and the shot becomes object $76, the steam;
 * - boxes, 3F:E14F and 38:8DF8 (Power Mega Man only): the four cells the same way.
 * Here the cells are drawn at once, with the attribute shadow at $0300 MM6 keeps. */
#include "mm6_cells.h"
#include "mm6_world.h"
#include "mm6_crossover.h"
#include "mm6_enemies9x.h"
#include "mm6_proto.h"
#include "mm6_select.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
enum { ICE = 0x0D, BOX = 0x0B, BOX_TALL = 0x1B, STEAM = 0x76 };
void en_put_cell(int x, int y, const uint8_t tiles[4], int pal);   /* mm6_enemies.c */

static int own_stage(void) { return mm6_crossover_current() < 0 && R(0x51) < 16 && !cyc_mod_isolated(); }
static int trace(void) { static int t = -1; if (t < 0) t = getenv("MM6_CELL_TRACE") != NULL; return t; }

/* The split pictures of slots 0, 6 and 7 (while the IRQ runs, $F4): the stage is shown moved, 3E:DA11. The stage's y for the
 * picture's, -1: the part MM6 takes for air; *moved: picture - stage */
static int stage_y(int y, int *moved)
{
    const int s = R(0x51);
    int d = 0;
    if (R(0xF4) && y >= 0) {
        if (s == 0 && y >= 0x38 && y < 0xC0) { d = R(0x067B); if (y < 0x40 + d) return -1; }
        else if ((s == 6 && y < 0xBF) || (s == 7 && y < 0x7F)) { if (y >= R(0x0672)) return -1; d = y - ((y + R(0x069C)) & 255); }
    }
    *moved = d;
    y -= d;
    return y < 0 || y >= 240 ? -1 : y;
}
static int type_of(const Mm6WorldTile *t)
{
    const int set = mm6_controls_prg(0x3E, 0xDAFFu + R(0x51));
    return mm6_controls_prg(0x3E, 0xDB0Fu + (unsigned)(set << 4 | t->flags >> 4));
}
/* the type at x, y (0 = air or nothing), the cell in *t, picture - stage in *moved */
static int type_at(int x, int y, Mm6WorldTile *t, int *moved)
{
    const int sy = x < 0 ? -1 : stage_y(y, moved);
    return sy < 0 || !mm6_world_tile(x, sy, t) ? 0 : type_of(t);
}
/* as en_put_cell has it: the cell is one the camera's nametable shows */
static int shown(int x) { const int cam = R(0x57) << 8 | R(0x56), cx = x & ~15; return cx > cam - 8 && cx <= cam + 248; }

static void change(int x, int sy)                              /* the cell at stage x, y: its alternate entry from now on */
{
    Mm6WorldTile t;
    if (!mm6_world_tile(x, sy, &t)) return;
    const uint16_t a = (uint16_t)(0x0340 + (t.metatile >> 3));
    W(a, R(a) | 1 << (t.metatile & 7));
    uint8_t tiles[4];
    x &= ~15; sy &= ~15;
    for (int q = 0; q < 4; ++q) { if (!mm6_world_tile(x + (q & 1) * 8, sy + (q >> 1) * 8, &t)) return; tiles[q] = t.tile; }
    if (!shown(x)) return;                                     /* (MM6 draws it so when it comes into the picture) */
    en_put_cell(x, sy, tiles, t.palette);
    const uint16_t at = (uint16_t)(0x0300 + (sy >> 5) * 8 + ((x & 255) >> 5));
    const int sh = (sy & 16 ? 4 : 0) | (x & 16 ? 2 : 0);
    W(at, (R(at) & ~(3 << sh)) | t.palette << sh);
}

/* slot s is object t from now on, at x, y: MM6's 3A:81F0 */
void mm6_cells_turn(int s, int t, int x, int y)
{
    W(0x03A0 + s, t);
    W(0x042A + s, mm6_controls_prg(0x3A, 0x82C9u + (unsigned)t)); W(0x0413 + s, mm6_controls_prg(0x3A, 0x83C9u + (unsigned)t));
    W(0x0441 + s, mm6_controls_prg(0x3A, 0x84C9u + (unsigned)t)); W(0x0458 + s, mm6_controls_prg(0x3A, 0x85C9u + (unsigned)(t >> 4)));
    W(0x03B7 + s, 1);
    static const uint16_t clr[] = {0x05DF, 0x05F6, 0x060D, 0x0624, 0x0583, 0x056C, 0x04B4};
    for (unsigned c = 0; c < sizeof clr / sizeof clr[0]; ++c) W(clr[c] + s, 0);
    W(0x046F + s, x >> 8); W(0x0486 + s, x); W(0x04CB + s, y);
}
/* object t where the shot was (the shot itself becomes it in MM6) */
static void object(int t, int x, int y)
{
    int s = 0x15;
    while (s >= 8 && R(0x03A0 + s)) --s;
    if (s < 8) return;
    mm6_cells_turn(s, t, x, y);
    W(0x03FC + s, 0xFF); W(0x03E5 + s, 0xFF);
    static const uint16_t clr[] = {0x05B1, 0x05C8, 0x049D, 0x04E2};
    for (unsigned c = 0; c < sizeof clr / sizeof clr[0]; ++c) W(clr[c] + s, 0);
}

/* ---- ice ------------------------------------------------------------------- */
static int ice(int x0, int y0, int x1, int y1, int melt)
{
    if (!own_stage()) return 0;
    int n = 0;
    for (int cx = x0 & ~15; cx < x1; cx += 16) {
        if (!shown(cx)) continue;
        for (int y = y0; y < y1; y = y + 8 < y1 || y == y1 - 1 ? y + 8 : y1 - 1) {
            Mm6WorldTile t;
            int d;
            if (type_at(cx, y, &t, &d) != ICE) continue;
            if (!melt) return 1;
            const int row = (y - d) & ~31;                     /* 38:8DB5: both cells of the 32 px row */
            for (int i = 0; i < 2; ++i) if (mm6_world_tile(cx, row + 16 * i, &t) && type_of(&t) == ICE) change(cx, row + 16 * i);
            object(STEAM, cx + 8, row + 16 + d);
            if (trace()) fprintf(stderr, "[cells] ice melted at %d,%d\n", cx, row);
            ++n;
        }
    }
    return n;
}
int mm6_cells_melt(int x0, int y0, int x1, int y1)      /* ([MM7] and lights Slash Man's trees) */
{
    mm6_en9x_fire((x0 + x1) >> 1, (y0 + y1) >> 1);
    return ice(x0, y0, x1, y1, 1) + mm6_en7x_melt(x0, y0, x1, y1);
}
int mm6_cells_ice(int x0, int y0, int x1, int y1) { return ice(x0, y0, x1, y1, 0); }

int mm6_cells_solid(int x, int y)
{
    Mm6WorldTile t;
    int d, c = own_stage() ? type_at(x, y, &t, &d) : 0;
    return c == ICE || c == BOX || c == BOX_TALL;
}

/* ---- boxes ----------------------------------------------------------------- */
static int box_at(int x, int y, int *bx, int *sy, int *moved)
{
    Mm6WorldTile t;
    const int c = own_stage() ? type_at(x, y, &t, moved) : 0;
    if (c != BOX && c != BOX_TALL) return -1;
    y -= *moved;
    if (c == BOX) { *bx = x & ~31; *sy = y & ~31; return t.metatile & 0xFC; }
    *bx = x & ~15; *sy = ((y - 0x20) & ~63) + 0x20;
    return (t.metatile & 0xFC) | MM6_BOX_TALL;
}
int mm6_cells_box(int x, int y, int *bx, int *by)
{
    int sy, d, b = box_at(x, y, bx, &sy, &d);
    if (b >= 0) *by = sy + d;
    return b;
}
void mm6_cells_box_take(int bx, int by)
{
    int x, sy, d, b = box_at(bx, by, &x, &sy, &d);
    if (b < 0) return;
    for (int i = 0; i < 4; ++i) { if (b & MM6_BOX_TALL) change(x, sy + 16 * i); else change(x + (i & 1) * 16, sy + (i >> 1) * 16); }
    if (trace()) fprintf(stderr, "[cells] box %03X taken at %d,%d\n", b, x, sy);
}

static long apart(int a, int b)                                 /* two of the console's colours */
{
    const unsigned p = (a & 63) == 0x0F ? 0 : mm6_select_nes_rgb(a), q = (b & 63) == 0x0F ? 0 : mm6_select_nes_rgb(b);
    const long r = (long)(p >> 16 & 255) - (long)(q >> 16 & 255), g = (long)(p >> 8 & 255) - (long)(q >> 8 & 255), l = (long)(p & 255) - (long)(q & 255);
    return 3 * r * r + 5 * g * g + 2 * l * l;
}
static int diff(const uint8_t a[64], const uint8_t b[64], int flip)   /* px that differ, b turned */
{
    int n = 0;
    for (int i = 0; i < 64; ++i) n += a[i] != b[i ^ (flip & 0x40 ? 7 : 0) ^ (flip & 0x80 ? 56 : 0)];
    return n;
}
/* 16 tiles of sprite colours -> at most MM6_BOX_TILES different ones */
static void pack(uint8_t px[16][64], int pal, Mm6BoxArt *a)
{
    memset(a, 0, sizeof *a);
    uint8_t kept[16][64];
    int n = 0;
    for (int i = 0; i < 16; ++i) {
        int at = -1, flip = 0;
        for (int k = 0; k < n && at < 0; ++k) for (int f = 0; f < 4 && at < 0; ++f) if (!diff(px[i], kept[k], f << 6)) { at = k; flip = f << 6; }
        if (at < 0) { at = n; memcpy(kept[n++], px[i], 64); }
        a->tile[i] = (uint8_t)at; a->attr[i] = (uint8_t)(flip | pal);
    }
    while (n > MM6_BOX_TILES) {                                 /* one too many: the two most alike become one */
        int x = 0, y = 1, f = 0, d = 65;
        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) for (int t = 0; t < 4; ++t) {
            const int e = diff(kept[j], kept[i], t << 6);
            if (e < d) { d = e; x = i; y = j; f = t << 6; }
        }
        for (int i = 0; i < 16; ++i) {
            if (a->tile[i] == y) { a->tile[i] = (uint8_t)x; a->attr[i] ^= (uint8_t)f; }
            if (a->tile[i] == n - 1 && y != n - 1) a->tile[i] = (uint8_t)y;
        }
        if (y != n - 1) memcpy(kept[y], kept[n - 1], 64);
        --n;
        if (trace()) { static int said; if (!said++) fprintf(stderr, "[cells] 16 tiles, two of them %d dots apart made one\n", d); }
    }
    a->n = n;
    for (int k = 0; k < n; ++k) for (int i = 0; i < 64; ++i) {
        const int bit = 0x80 >> (i & 7);
        if (kept[k][i] & 1) a->chr[k][i >> 3] |= (uint8_t)bit;
        if (kept[k][i] & 2) a->chr[k][8 + (i >> 3)] |= (uint8_t)bit;
    }
}
void mm6_cells_block_art(const uint8_t *tiles, int pal, Mm6BoxArt *a)
{
    static const uint8_t to[4] = {0, 2, 3, 1}, order[4] = {0, 2, 1, 3};   /* MM1's colour order (tile_bytes, mm6_weapons.c); its tiles go down */
    uint8_t px[16][64];
    for (int i = 0; i < 16; ++i) {
        const uint8_t *t = tiles + 16 * ((i & ~3) + order[i & 3]);
        for (int c = 0; c < 64; ++c) px[i][c] = to[(t[c >> 3] >> (7 - (c & 7)) & 1) | (t[8 + (c >> 3)] >> (7 - (c & 7)) & 1) << 1];
    }
    pack(px, pal, a);
}
void mm6_cells_box_art(int box, int pal, Mm6BoxArt *a)
{
    uint8_t px[16][64];                                         /* background palette * 4 + colour, then the sprite's colour */
    long seen[16] = {0};
    const int art = R(0x6E), tiles = mm6_controls_prg(0x3E, 0xDF61u + R(0x51));
    for (int i = 0; i < 16; ++i) {
        const unsigned id = (unsigned)((box & 0xFF) + (i >> 2));
        const int tile = mm6_controls_prg((unsigned)art, (unsigned)((tiles + (i & 3)) << 8) + id), own = mm6_controls_prg((unsigned)art, (unsigned)((tiles + 4) << 8) + id) & 3;
        for (int y = 0; y < 8; ++y) {
            const int lo = cyc_render_chr((uint16_t)(tile * 16 + y)), hi = cyc_render_chr((uint16_t)(tile * 16 + y + 8));
            for (int x = 0; x < 8; ++x) {
                const int v = (lo >> (7 - x) & 1) | (hi >> (7 - x) & 1) << 1;
                px[i][y * 8 + x] = (uint8_t)(own * 4 + v);
                ++seen[own * 4 + v];
            }
        }
    }
    uint8_t to[16] = {0};
    long best = -1;
    const int p0 = pal < 0 ? 0 : pal, p1 = pal < 0 ? 3 : pal;
    for (int p = p0; p <= p1; ++p) {
        uint8_t m[16];
        long sum = 0;
        for (int c = 0; c < 16; ++c) {
            const int colour = R(0x0360 + (c & 3 ? c : 0));
            long e = -1;
            for (int s = 1; s < 4; ++s) { const long w = apart(colour, R(0x0370 + p * 4 + s)); if (e < 0 || w < e) { e = w; m[c] = (uint8_t)s; } }
            sum += seen[c] * (e >> 4);
        }
        if (best < 0 || sum < best) { best = sum; pal = p; memcpy(to, m, sizeof to); }
    }
    for (int i = 0; i < 16; ++i) for (int c = 0; c < 64; ++c) px[i][c] = to[px[i][c]];
    pack(px, pal, a);
}

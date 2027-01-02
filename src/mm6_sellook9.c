/* [SL] MM9's page in MM9's own stage select (tools/crossover/select/SELECT_MM9.md, notes SELECT_MM9.md beside it).
 *
 * Everything comes from the player's MM9 files at run time, nothing of them is in here: the picture is st_sel00.bin
 * (mm6_scene9.c reads it: a 32x28 map of 4bpp tiles, blue field, light-blue stripes, the nine frames, the names and the
 * bottom bar), the portraits, Mega Man's faces, the W, the cursor dots and the shop icon are sprite set 3 (obj_dat.bin /
 * obj_fnt.bin, through mm6_enemies9x.c / mm6_shop.c), the letters are font_pal.bin's (mm6_scene9.c). The indices below
 * (which motion, which colour row, which cell) are as mm6_select.c's k_mm9_boss and SELECT_MM9.md give them.
 *
 * MM9 is not an NES game, so its select is cut down to NES tiles and colours here, as mm6_intro9.c / mm6_wget9.c do.
 * Drawn 16 lines lower (MM9's picture is 224 high), its 3x3 lands exactly on MM6's grid; lines 0-15 repeat its plain row 0.
 * - BG palette 0 is MM9's own four: black, blue, light blue, white (its black outlines and its black frame insides are
 *   both the backdrop). The map needs nothing else.
 * - The portraits (6-10 colours each) are fitted once: three BG palettes chosen for the 32 16x16 blocks (k-means over
 *   their colours), then overlay sprites in the sprite palettes (one fixed: the face's skin and a free colour; two free)
 *   where they help most, within 8 sprites a line and the OAM. What sticks out above Magma's and Splash's frames
 *   (MM9 draws them as sprites over the frame) is sprites too.
 * - The centre (Mega Man's face looking toward the cursor, MM9's 9 faces; the W once the eight are beaten) is 16 BG
 *   tiles of palette 0 rewritten when it changes, its skin a sprite overlay.
 * - The title row: MM9 has no title at the top. Ours stands there as on every other page: MEGA MAN 9 between the arrows, white on
 *   the blue in the bar's letters (font_pal.bin's). The bar keeps MM9's own STAGE [shop box] SELECT. (Until 0.99.3 the bar read
 *   MEGA MAN [shop box] 9 and the top was empty: issue 58.)
 * - The cursor: MM9's four white dots on the frame's bolts, 8 frames on, 8 off (the counter is not reset on a move).
 * - Beaten: the portrait is hidden, the frame empty and black, the name stays. All eight beaten: the backdrop flashes
 *   white 4 times in 64 frames when the page opens, then the centre is the W.
 * - The shop box shows MM9's animated shop icon (B opens the shop); with Proto Man (or no shop) MM9's map 1.
 * - Choosing: SE_SELECT, the song stops; a boss not beaten: the backdrop flashes white 3 times in 48 frames; then MM9's
 *   16-frame fade (the flash goes on through it); beaten bosses and the castle only fade. Moving: SE_CURSOR.
 * - The version menu (mm6_select.c) is written with font_pal.bin's letters, white on the black tile, palette 0.
 * The flash on the NES: the backdrop is shared, so MM9's black frame insides and the portraits' black flash too
 * (MM9 flashes only its outlines). */
#ifndef SL10
#define SL10 0                                      /* [MM10] mm6_sellook10.c builds this file again with SL10 1: MM10's page */
#endif
#include "mm6_versions.h"
#include "mm6_lang.h"
#include "mm6_sellook.h"
#include "mm6_net.h"
#include "mm6_scene9.h"
#include "mm6_enemies9x.h"
#include "mm6_shop.h"
#include "mm6_select.h"
#include "mm6_music9.h"
#include "mm6_music10.h"
#include "mm6_zero.h"
#include "mm6_char.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* [MM10] MM10's select (scene at DOL $80135950, objects $800D650C; MM10_SELECT.md) is MM9's with its own files: the map is
 * st_sel_00.bin (a newer layout: font, map, colours), 224 lines with the 3x3 at the NES grid already (so drawn at line 0, its
 * last 8 lines repeated), the title bar at the top (STAGE SELECT, a sprite of set $37); the portraits, faces and W are set $38
 * with MM9's motion numbers; the cursor is set $37's bracket box (motion 6), 12 frames on and 12 off, shown again on a move;
 * no shop box (MM10 names the shop's button under the centre: not drawn, START opens it here). */
enum { TOP = 16, SET = SL10 ? 0x38 | (int)MM6_EN9X_SET10 : 3, CSET = SL10 ? 0x37 | (int)MM6_EN9X_SET10 : 3, BLACK = 0x0F, WHITE_FLASH = 0x30 };
enum { PIC_TOP = SL10 ? 0 : TOP, BLINK = SL10 ? 12 : 8 };   /* the map's line 0 on the screen; the cursor's half period */
enum { M_CURSOR = SL10 ? 6 : 0, M_W = 9, M_FACE = 0x0A, M_SHOP = 0x13, FACE_ROW = 5, SHOP_X = 128, SHOP_Y = 208 + TOP };
enum { T_CENTRE = 1, S_SKIN = 16, S_ARROW = 2, S_FIRST = 32 };      /* BG ids 1-16: the centre; sprite ids 16-31: its skin */
enum { C_BLANK = 9, C_W = 10, CONTENTS = 11 };                         /* centre contents: 0-8 the faces by cell, the W, none */
/* the other faces of the set: Proto Man's and the glint on his visor after a move, Mega Man's without his helmet, [MM10] Bass's; the nine
 * in M_FACE's order; their colour rows ([MM10] bytes at $80679CBC; MM9's set is the same, without Bass) */
enum { M_PROTO = 0x15, M_HAIR = 0x16, M_GLINT = 0x1F, M_BASS = 0x20, PROTO_ROW = 0, BASS_ROW = 6 };
enum { TITLE_LINE = SL10 ? 12 : 16,                                   /* [MM10] its top bar's black inside: lines 12-19 (STAGE SELECT there) */
       ENTRY_FLASH = 64, CHOOSE_FLASH = 48, FADE = 16, MAX_OVER = 96 };
/* motion 1-8 of set 3: the cell it is drawn in and the set's colour row (DOL $80280760 / $80280790 as SELECT_MM9.md reads them) */
#if SL10   /* [MM10] motion 1-8 = Blade, Pump, Chill, Commando, Sheep, Strike, Nitro, Solar ($802F96A4); rows $802F96B0; cells from $80313C54/60 */
static const struct { uint8_t cell, row; } k_portrait[8] = {{0, 2}, {8, 3}, {3, 3}, {5, 4}, {2, 1}, {7, 4}, {6, 1}, {1, 2}};
#define TAG "[sellook10]"
#else
static const struct { uint8_t cell, row; } k_portrait[8] = {{0, 1}, {1, 3}, {2, 1}, {3, 2}, {5, 1}, {6, 3}, {7, 4}, {8, 5}};
#define TAG "[sellook9]"
#endif

static int dbg(void) { static int d = -1; if (d < 0) d = getenv("MM6_SELLOOK_DEBUG") != NULL; return d; }
static unsigned be16(const uint8_t *p) { return (unsigned)(p[0] << 8 | p[1]); }
static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static int cx(int cell) { return 48 + 80 * (cell % 3); }
static int cy(int cell) { return 32 + TOP + 64 * (cell / 3); }   /* (MM10's cells are 16 lower in its picture: the same NES lines) */

/* ---- the files ----------------------------------------------------------------------------------------------- */
static const uint8_t *s_map[2], *s_tiles, *s_bgpal;
static unsigned s_ntiles;
static const uint8_t *s_set;                       /* set 3's obj_fnt.bin part */
static uint32_t s_set_len, s_set_tiles;
static const uint8_t *s_cset;                      /* the cursor's set ([MM10] $37; MM9: set 3 too) */
static uint32_t s_cset_len, s_cset_tiles;
#if SL10
static uint8_t *s_file[2];                         /* st_sel_00.bin, font_pal.bin from MM10's folder */
static const uint8_t *font_glyph(int g) { return s_file[1] && g > 0 && 0x20 + 8 * (g + 1) <= 1000 ? s_file[1] + 0x20 + 8 * g : NULL; }
static uint8_t *load(const char *name, uint32_t size, uint32_t fnv)
{
    uint8_t *d = mm6_wii_file(10, size, fnv, NULL);
    if (d) mm6_net_file(fnv); else if (dbg()) fprintf(stderr, TAG " %s: missing or not MM10's\n", name);
    return d;
}
static int files(void)
{
    static int tried;
    if (!tried) { tried = 1; s_file[0] = load("st_sel_00.bin", 4028, 0xcf7ad3c0u); s_file[1] = load("font_pal.bin", 1000, 0x9b7fc5e0u); }
    const uint8_t *d = s_file[0];
    s_set = mm6_en9x_part(1, SET, &s_set_len);
    s_cset = mm6_en9x_part(1, CSET, &s_cset_len);
    if (!d || !s_file[1] || !s_set || s_set_len < 20 || !s_cset || s_cset_len < 20) return 0;
    s_set_tiles = be16(s_set + 4) * 8u;
    s_cset_tiles = be16(s_cset + 4) * 8u;
    if (20 + s_set_tiles + 6 * 32 > s_set_len || 20 + s_cset_tiles + 32 > s_cset_len) return 0;
    if (be32(d) != 3) return 0;                    /* three parts: the font (tiles, colours), the map, colour cycles */
    const uint32_t f = be32(d + 4) >> 1, m = be32(d + 8) >> 1;
    if (f + 20 > 4028 || m + 4 + 8 + 32 * 28 * 2 > 4028) return 0;
    const uint32_t at = m + be32(d + m);
    if (at + 8 + 32 * 28 * 2 > 4028 || be16(d + at + 4) != 32 || be16(d + at + 6) != 28) return 0;
    s_map[0] = s_map[1] = d + at + 8;
    s_ntiles = be16(d + f + 4) / 4;
    s_tiles = d + f + be32(d + f);
    s_bgpal = s_tiles + s_ntiles * 32;
    return s_bgpal + 32 <= d + 4028;
}
#else
static const uint8_t *font_glyph(int g) { return mm6_scene9_font_glyph(g); }
static int files(void)
{
    uint32_t n;
    const uint8_t *d = mm6_scene9_select_file(&n);
    s_set = mm6_en9x_part(1, SET, &s_set_len);
    if (!d || n < 0x20 || !s_set || s_set_len < 20 || !mm6_scene9_font_glyph(11)) return 0;
    s_set_tiles = be16(s_set + 4) * 8u;
    if (20 + s_set_tiles + 6 * 32 > s_set_len) return 0;
    s_cset = s_set; s_cset_len = s_set_len; s_cset_tiles = s_set_tiles;
    if (be32(d) != 2) return 0;
    const uint32_t m = be32(d + 4) >> 1, f = be32(d + 8) >> 1;
    if (m + 8 > n || f + 20 > n) return 0;
    for (int k = 0; k < 2; ++k) {
        const uint32_t at = m + be32(d + m + 4 * k);
        if (at + 8 + 32 * 28 * 2 > n || be16(d + at + 4) != 32 || be16(d + at + 6) != 28) return 0;
        s_map[k] = d + at + 8;
    }
    s_ntiles = be16(d + f + 4) / 4;
    s_tiles = d + f + 20;
    s_bgpal = s_tiles + s_ntiles * 32;
    return s_bgpal + 32 <= d + n;
}
#endif
#if SL10
void mm6_sellook10_files(void) { (void)files(); }
#else
void mm6_sellook9_files(void) { (void)files(); }
#endif
static int map_px(const uint8_t *map, int x, int y)          /* MM9's colour index 0-15 */
{
    const unsigned v = be16(map + 2 * ((y >> 3) * 32 + (x >> 3))), t = v >> 6;
    int u = x & 7, w = y & 7;
    if (v & 0x10) u = 7 - u;
    if (v & 0x20) w = 7 - w;
    return t < s_ntiles ? s_tiles[t * 32 + (unsigned)(w * 4 + u / 2)] >> (u & 1 ? 4 : 0) & 15 : 0;
}
static int set_px(int tile, int x, int y)
{
    const uint32_t at = 20 + (uint32_t)tile * 32 + (uint32_t)(y * 4 + x / 2);
    return tile >= 0 && at < 20 + s_set_tiles ? s_set[at] >> (x & 1 ? 4 : 0) & 15 : 0;
}
/* [MM10] The page is made with the codes it had until 0.99.5 (mm6_select_mm10_look), when the renderer's hues were others (issue 94). `now` tells the
 * code that looks like one of them today, for the PPU. What the player sees of the portraits and the centre is MM10's own picture, every dot in its
 * own colour, painted over these (mm6_sellook10_paint): three palettes for 32 blocks leave Chill Man no skin and Solar Man one orange. */
#if SL10
#define NES_COLOR mm6_select_mm10_look
static uint8_t now(uint8_t c) { return c == 0x2C ? 0x21 : c == 0x36 ? 0x37 : c == 0x3B ? 0x3C : c; }
#else
#define NES_COLOR mm6_select_mm9_color
static uint8_t now(uint8_t c) { return c; }
#endif
static uint8_t set_color(int row, int c) { return NES_COLOR(be16(s_set + 20 + s_set_tiles + 32 * row + 2 * c)); }
static int cset_px(int tile, int x, int y)                    /* the cursor's set: its tiles, colour row 0 */
{
    const uint32_t at = 20 + (uint32_t)tile * 32 + (uint32_t)(y * 4 + x / 2);
    return tile >= 0 && at < 20 + s_cset_tiles ? s_cset[at] >> (x & 1 ? 4 : 0) & 15 : 0;
}
static uint8_t cset_color(int c) { return NES_COLOR(be16(s_cset + 20 + s_cset_tiles + 2 * c)); }
/* a motion's frame at `tick` drawn into a 64x64 canvas, the object at (32, 32): the set's colour indices (0: nothing) */
static void pieces(int motion, int tick, uint8_t can[64][64])
{
    Mm6Spr9 sp[64];
    memset(can, 0, 64 * 64);
    const int n = mm6_shop_frame_sprites(SET, mm6_shop_motion_frame(SET, motion, tick), sp, 64);
    for (int i = n - 1; i >= 0; --i)                         /* the first piece on top */
        for (int y = 0; y < 8; ++y)
            for (int x = 0; x < 8; ++x) {
                const int c = set_px(sp[i].tile, sp[i].flip & 0x40 ? 7 - x : x, sp[i].flip & 0x80 ? 7 - y : y);
                const int X = 32 + sp[i].x + x, Y = 32 + sp[i].y + y;
                if (c && X >= 0 && X < 64 && Y >= 0 && Y < 64) can[Y][X] = (uint8_t)c;
            }
}
static void raster(int motion, int row, int tick, uint8_t can[64][64])   /* ... NES colours + 1 */
{
    pieces(motion, tick, can);
    for (int y = 0; y < 64; ++y) for (int x = 0; x < 64; ++x) if (can[y][x]) can[y][x] = (uint8_t)(set_color(row, can[y][x]) + 1);
}

/* ---- colours ------------------------------------------------------------------------------------------------- */
static int s_d[64][64];
static void dist_init(void)
{
    for (int a = 0; a < 64; ++a)
        for (int b = 0; b < 64; ++b) {
            const unsigned p = mm6_select_nes_rgb(a), q = mm6_select_nes_rgb(b);
            const int r1 = p >> 16 & 255, g1 = p >> 8 & 255, b1 = p & 255, r2 = q >> 16 & 255, g2 = q >> 8 & 255, b2 = q & 255, rm = (r1 + r2) / 2;
            s_d[a][b] = (((512 + rm) * (r1 - r2) * (r1 - r2)) >> 8) + 4 * (g1 - g2) * (g1 - g2) + (((767 - rm) * (b1 - b2) * (b1 - b2)) >> 8);
        }
}
static int nearest(int c, const uint8_t *pal, int n, int *err)   /* index of the nearest of n colours */
{
    int best = 0, e = s_d[c][pal[0]];
    for (int i = 1; i < n; ++i) if (s_d[c][pal[i]] < e) { e = s_d[c][pal[i]]; best = i; }
    if (err) *err = e;
    return best;
}
static long hist_err(const uint16_t *h, const uint8_t pal[4])
{
    long e = 0;
    int d;
    for (int c = 0; c < 64; ++c) if (h[c]) { nearest(c, pal, 4, &d); e += (long)h[c] * d; }
    return e;
}
static void best3(const uint32_t *h, uint8_t out[3])          /* the three colours that draw a histogram best (with black) */
{
    uint8_t cand[64];
    int n = 0;
    for (int c = 0; c < 64; ++c) if (h[c] && c != BLACK) cand[n++] = (uint8_t)c;
    uint32_t order[64];                                        /* the 24 most used, at most */
    for (int i = 0; i < n; ++i) order[i] = h[cand[i]] << 8 | cand[i];
    for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) if (order[j] > order[i]) { const uint32_t t = order[i]; order[i] = order[j]; order[j] = t; }
    if (n > 24) n = 24;
    for (int i = 0; i < n; ++i) cand[i] = (uint8_t)(order[i] & 255);
    out[0] = out[1] = out[2] = n ? cand[0] : BLACK;
    if (n <= 3) { for (int i = 0; i < n; ++i) out[i] = cand[i]; return; }
    long best = -1;
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b)
            for (int c = b + 1; c < n; ++c) {
                const uint8_t pal[4] = {BLACK, cand[a], cand[b], cand[c]};
                long e = 0;
                int d;
                for (int k = 0; k < n && (best < 0 || e < best); ++k) { nearest(cand[k], pal, 4, &d); e += (long)h[cand[k]] * d; }
                if (best < 0 || e < best) { best = e; out[0] = cand[a]; out[1] = cand[b]; out[2] = cand[c]; }
            }
}

/* ---- the fit (once: it depends on the files only) ------------------------------------------------------------ */
typedef struct { int8_t cell, tx, ty; uint8_t pal, id; long gain; } Over;   /* an overlay sprite: tile (tx, ty) of the interior */
static struct {
    int ok, tried;
    uint8_t bg0[4], bg[3][4], spr[4][4];           /* BG palettes; sprite palettes: 0 white / light blue / blue, 1 skin, 2-3 free */
    uint8_t px[8][32][32], block[8][4];            /* the portraits' BG: 2bpp index, palette per 16x16 block */
    int nover; Over over[MAX_OVER + 32];           /* overlays and what sticks out of the frames */
    uint8_t chr[256][16]; int nchr;                /* the sprite tiles from S_FIRST */
    uint8_t dot_id, shop_id[256];                  /* sprite ids of the cursor dot and of set 3's tiles in the shop icon */
    uint8_t cur_id[512];                           /* [MM10] its cursor's tiles (set $37) */
    uint8_t centre_bg[CONTENTS][16][16], centre_spr[CONTENTS][16][16];
} F;

static int spr_tile(const uint8_t t[16])                      /* a sprite tile id (deduplicated) */
{
    for (int i = 0; i < F.nchr; ++i) if (!memcmp(F.chr[i], t, 16)) return S_FIRST + i;
    if (S_FIRST + F.nchr > 255) return -1;
    memcpy(F.chr[F.nchr], t, 16);
    return S_FIRST + F.nchr++;
}
static void put2(uint8_t t[16], int x, int y, int v) { if (v & 1) t[y] |= (uint8_t)(0x80 >> x); if (v & 2) t[y + 8] |= (uint8_t)(0x80 >> x); }
static int piece_tile(int tile, int row, const uint8_t pal[3])   /* one of set 3's tiles in an NES sprite palette */
{
    uint8_t t[16] = {0};
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x) {
            const int c = set_px(tile, x, y);
            if (c) put2(t, x, y, 1 + nearest(set_color(row, c), pal, 3, NULL));
        }
    return spr_tile(t);
}
/* the centre: face k (0-8 by cell), the W, or nothing, as BG palette 0 tiles and a skin overlay in sprite palette 1 */
static void centre(int k)
{
    uint8_t can[64][64];
    memset(F.centre_bg[k], 0, sizeof F.centre_bg[k]);
    memset(F.centre_spr[k], 0, sizeof F.centre_spr[k]);
    if (k == C_BLANK) return;
    raster(k == C_W ? M_W : M_FACE + (k < 4 ? k : k == 4 ? 8 : k - 1), FACE_ROW, 0, can);
    for (int y = 0; y < 32; ++y)
        for (int x = 0; x < 32; ++x) {
            const int v = can[16 + y][16 + x], t = y / 8 * 4 + x / 8;
            if (!v) continue;
            int eb, es;
            const int ib = nearest(v - 1, F.bg0, 4, &eb), is = nearest(v - 1, F.spr[1], 2, &es);
            if (k != C_W && es < eb) put2(F.centre_spr[k][t], x & 7, y & 7, 1 + is);
            else put2(F.centre_bg[k][t], x & 7, y & 7, ib);
        }
}
static int skin_count(int k, int r)                          /* skin sprites of centre k in tile row r of the interior */
{
    int n = 0;
    for (int x = 0; x < 4; ++x) { const uint8_t *t = F.centre_spr[k][r * 4 + x]; int any = 0; for (int b = 0; b < 16; ++b) any |= t[b]; n += any != 0; }
    return n;
}
static long tile_gain(const uint8_t img[32][32], const uint8_t shown[32][32], int tx, int ty, const uint8_t pal[3])
{
    long g = 0;
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x) {
            const int a = img[ty * 8 + y][tx * 8 + x], b = shown[ty * 8 + y][tx * 8 + x];
            int e;
            if (a == b) continue;
            nearest(a, pal, 3, &e);
            if (e < s_d[a][b]) g += s_d[a][b] - e;
        }
    return g;
}
#if !SL10
static long blocks_err(uint16_t hist[32][64], uint8_t pals[4][4])   /* the portraits' 32 blocks, each in the palette that draws it best */
{
    long all = 0;
    for (int b = 0; b < 32; ++b) {
        long e = -1;
        for (int q = 0; q < 4; ++q) { const long v = hist_err(hist[b], pals[q]); if (e < 0 || v < e) e = v; }
        all += e;
    }
    return all;
}
#endif
static int over_cmp(const void *a, const void *b)
{
    const Over *x = a, *y = b;
    if (x->gain != y->gain) return x->gain > y->gain ? -1 : 1;
    return (x->cell * 16 + x->ty * 4 + x->tx) - (y->cell * 16 + y->ty * 4 + y->tx);
}
static int fit(void)
{
    if (F.tried) return F.ok;
    F.tried = 1;
    dist_init();
    /* BG palette 0: MM9's map colours 1, 2, 4 (blue, light blue, white) */
    F.bg0[0] = BLACK;
    for (int i = 0; i < 3; ++i) F.bg0[1 + i] = NES_COLOR(be16(s_bgpal + 2 * (i == 2 ? 4 : i + 1)));
    for (int i = 1; i < 4; ++i) if (F.bg0[i] == 0x12) F.bg0[i] = 0x11;   /* the field: $12 shows violet; $11 is the blue MM6's and MM4's selects use ([MM10]: its colour 2) */
    F.spr[0][0] = F.bg0[3]; F.spr[0][1] = F.bg0[2]; F.spr[0][2] = F.bg0[1];
    /* the skin: the front face's colours that palette 0 has not */
    static uint8_t can[64][64];
    uint32_t h[64] = {0};
    raster(M_FACE + 8, FACE_ROW, 0, can);
    for (int y = 0; y < 64; ++y) for (int x = 0; x < 64; ++x) if (can[y][x]) {
        const int c = can[y][x] - 1;
        if (c != BLACK && c != F.bg0[1] && c != F.bg0[2] && c != F.bg0[3]) h[c]++;
    }
    for (int k = 0; k < 2; ++k) {
        int best = -1;
        for (int c = 0; c < 64; ++c) if (h[c] && (best < 0 || h[c] > h[best])) best = c;
        F.spr[1][k] = best < 0 ? 0x27 : (uint8_t)best;
        if (best >= 0) h[best] = 0;
    }
    if (F.spr[1][1] == 0x27 && F.spr[1][0] != 0x27) F.spr[1][1] = F.spr[1][0];
    /* the portraits */
    static uint8_t img[8][32][32], shown[8][32][32];
    static uint16_t hist[32][64];
    static uint8_t out[8][64][64];
    memset(hist, 0, sizeof hist);
    for (int i = 0; i < 8; ++i) {
        raster(1 + i, k_portrait[i].row, 0, out[i]);
        for (int y = 0; y < 32; ++y)
            for (int x = 0; x < 32; ++x) {
                const int v = out[i][16 + y][16 + x];
                img[i][y][x] = v ? (uint8_t)(v - 1) : BLACK;
                hist[i * 4 + y / 16 * 2 + x / 16][img[i][y][x]]++;
            }
    }
    /* three BG palettes: the worst-drawn block seeds each, then k-means */
    int assign[32];
    uint8_t pals[4][4];
    memcpy(pals[0], F.bg0, 4);
    int npal = 1;
    for (int p = 1; p < 4; ++p) {
        long worst = -1;
        int at = 0;
        for (int b = 0; b < 32; ++b) {
            long e = -1;
            for (int q = 0; q < npal; ++q) { const long v = hist_err(hist[b], pals[q]); if (e < 0 || v < e) e = v; }
            if (e > worst) { worst = e; at = b; }
        }
        uint32_t hh[64];
        for (int c = 0; c < 64; ++c) hh[c] = hist[at][c];
        pals[p][0] = BLACK;
        best3(hh, pals[p] + 1);
        npal++;
    }
    for (int it = 0; it < 8; ++it) {
        for (int b = 0; b < 32; ++b) {
            long e = -1;
            for (int q = 0; q < 4; ++q) { const long v = hist_err(hist[b], pals[q]); if (e < 0 || v < e) { e = v; assign[b] = q; } }
        }
        for (int p = 1; p < 4; ++p) {
            uint32_t hh[64] = {0};
            int any = 0;
            for (int b = 0; b < 32; ++b) if (assign[b] == p) { any = 1; for (int c = 0; c < 64; ++c) hh[c] += hist[b][c]; }
            if (any) best3(hh, pals[p] + 1);
        }
    }
#if !SL10                                                  /* ([MM10] as it was) */
    uint8_t used[64] = {0};                                    /* the portraits' own colours */
    for (int b = 0; b < 32; ++b) for (int c = 0; c < 64; ++c) used[c] |= hist[b][c] != 0;
    /* k-means rests where the first guess led it: then colour by colour, while that draws the 32 blocks better (as mm6_select.c's fit_list) */
    long all = blocks_err(hist, pals);
    for (int pass = 0, better = 1; pass < 4 && better; ++pass) {
        better = 0;
        for (int p = 1; p < 4; ++p) for (int j = 1; j < 4; ++j) for (int c = 0; c < 64; ++c) {
            const uint8_t old = pals[p][j];
            if (c == old || !used[c]) continue;
            pals[p][j] = (uint8_t)c;
            const long e = blocks_err(hist, pals);
            if (e < all) { all = e; better = 1; } else pals[p][j] = old;
        }
    }
#endif
    for (int b = 0; b < 32; ++b) {
        long e = -1;
        for (int q = 0; q < 4; ++q) { const long v = hist_err(hist[b], pals[q]); if (e < 0 || v < e) { e = v; assign[b] = q; } }
    }
    for (int p = 1; p < 4; ++p) memcpy(F.bg[p - 1], pals[p] + 1, 3);
    for (int i = 0; i < 8; ++i) {
        for (int k = 0; k < 4; ++k) F.block[i][k] = (uint8_t)assign[i * 4 + k];
        for (int y = 0; y < 32; ++y)
            for (int x = 0; x < 32; ++x) {
                const uint8_t *pal = pals[assign[i * 4 + y / 16 * 2 + x / 16]];
                F.px[i][y][x] = (uint8_t)nearest(img[i][y][x], pal, 4, NULL);
                shown[i][y][x] = pal[F.px[i][y][x]];
            }
    }
    /* sprite palettes: skin's third colour, then 2 and 3, each the one that gains most over all the tiles */
    long have[8][16];
    for (int i = 0; i < 8; ++i) for (int t = 0; t < 16; ++t) have[i][t] = tile_gain(img[i], shown[i], t % 4, t / 4, F.spr[0]);
    uint32_t res[64] = {0};
    for (int i = 0; i < 8; ++i) for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) res[img[i][y][x]] += (uint32_t)s_d[img[i][y][x]][shown[i][y][x]] / 64;
    uint8_t cand[16];
    int ncand = 0;
    for (; ncand < 16; ++ncand) {
        int best = -1;
        for (int c = 0; c < 64; ++c) if (res[c] && c != BLACK && (best < 0 || res[c] > res[best])) best = c;
        if (best < 0) break;
        cand[ncand] = (uint8_t)best; res[best] = 0;
    }
    for (int p = 1; p < 4; ++p) {
        long best = -1;
        uint8_t keep[3] = {F.spr[1][0], F.spr[1][1], F.spr[1][1]};
        for (int a = 0; a < ncand; ++a)                        /* (palette 1: only its third colour is free) */
            for (int b = p == 1 ? 0 : a + 1; b < (p == 1 ? 1 : ncand); ++b)
                for (int c = p == 1 ? 0 : b + 1; c < (p == 1 ? 1 : ncand); ++c) {
                    const uint8_t pal[3] = {p == 1 ? F.spr[1][0] : cand[a], p == 1 ? F.spr[1][1] : cand[b], p == 1 ? cand[a] : cand[c]};
                    long g = 0;
                    for (int i = 0; i < 8; ++i) for (int t = 0; t < 16; ++t) { const long v = tile_gain(img[i], shown[i], t % 4, t / 4, pal); g += v > have[i][t] ? v : have[i][t]; }
                    if (g > best) { best = g; memcpy(keep, pal, 3); }
                }
        memcpy(F.spr[p], keep, 3);
        for (int i = 0; i < 8; ++i) for (int t = 0; t < 16; ++t) { const long v = tile_gain(img[i], shown[i], t % 4, t / 4, F.spr[p]); if (v > have[i][t]) have[i][t] = v; }
    }
    /* the centre's contents, its skin per row at most */
    int skin_row[4] = {0}, skin_max = 0;
    for (int k = 0; k < CONTENTS; ++k) {
        centre(k);
        int n = 0;
        for (int r = 0; r < 4; ++r) { const int c = skin_count(k, r); n += c; if (c > skin_row[r]) skin_row[r] = c; }
        if (n > skin_max) skin_max = n;
    }
    /* the sprite tiles: the cursor dot, the shop icon, what sticks out of the frames, the overlays */
    F.nchr = 0;
    Mm6Spr9 sp[64];
    int n = mm6_shop_frame_sprites(SET, mm6_shop_motion_frame(SET, M_CURSOR, 0), sp, 64);
    F.dot_id = (uint8_t)(n ? piece_tile(sp[0].tile, FACE_ROW, F.spr[0]) : 0);
#if SL10
    n = mm6_shop_frame_sprites(CSET, mm6_shop_motion_frame(CSET, M_CURSOR, 0), sp, 64);
    memset(F.cur_id, 0, sizeof F.cur_id);
    for (int i = 0; i < n; ++i) if (sp[i].tile >= 0 && sp[i].tile < 512 && !F.cur_id[sp[i].tile]) {
        uint8_t t[16] = {0};
        for (int y = 0; y < 8; ++y)
            for (int x = 0; x < 8; ++x) { const int c = cset_px(sp[i].tile, x, y); if (c) put2(t, x, y, 1 + nearest(cset_color(c), F.spr[0], 3, NULL)); }
        const int id = spr_tile(t);
        F.cur_id[sp[i].tile] = (uint8_t)(id < 0 ? 0 : id);
    }
#endif
    memset(F.shop_id, 0, sizeof F.shop_id);
    int shop_max = 0;
    for (int t = 0; t < 64; ++t) {
        n = mm6_shop_frame_sprites(SET, mm6_shop_motion_frame(SET, M_SHOP, t), sp, 64);
        if (n > shop_max) shop_max = n;
        for (int i = 0; i < n; ++i) if (sp[i].tile >= 0 && sp[i].tile < 256 && !F.shop_id[sp[i].tile]) {
            const int id = piece_tile(sp[i].tile, FACE_ROW, F.spr[0]);
            F.shop_id[sp[i].tile] = (uint8_t)(id < 0 ? 0 : id);
        }
    }
    int budget[30];                                            /* sprites a tile row may still take */
    for (int r = 0; r < 30; ++r) budget[r] = 8;
#if SL10
    for (int c = 0; c < 9; c += 3) {                          /* (the bracket: 4 across its top and bottom rows, 2 down its sides; one cell at a time) */
        budget[cy(c) / 8 - 3] -= 4; budget[cy(c) / 8 + 2] -= 4;
        for (int r = -2; r < 2; ++r) budget[cy(c) / 8 + r] -= 2;
    }
#else
    for (int c = 0; c < 9; ++c) { budget[cy(c) / 8 - 3] -= 2; budget[cy(c) / 8 + 2] -= 2; }   /* (the dots: lines -24..-17, 16..23) */
#endif
    for (int r = 0; r < 4; ++r) budget[12 + r] -= skin_row[r];
    budget[26] -= 4; budget[27] -= 4; budget[28] -= 4;         /* (the shop icon) */
    int left = SL10 ? 60 - 16 - skin_max : 60 - 4 - shop_max - skin_max;   /* ([MM10] the bracket's 16; no shop icon) */
    F.nover = 0;
    for (int i = 0; i < 8; ++i)                                /* what sticks out of the 32x32: sprites in the palette that draws it best */
        for (int ty = -2; ty < 6; ++ty)
            for (int tx = -2; tx < 6; ++tx) {
                if (tx >= 0 && tx < 4 && ty >= 0 && ty < 4) continue;
                int any = 0;
                for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) any |= out[i][16 + ty * 8 + y][16 + tx * 8 + x];
                if (!any || F.nover >= MAX_OVER + 32) continue;
                long best = -1;
                int bp = 0;
                for (int p = 0; p < 4; ++p) {
                    long e = 0;
                    for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) { const int v = out[i][16 + ty * 8 + y][16 + tx * 8 + x]; int d; if (v) { nearest(v - 1, F.spr[p], 3, &d); e += d; } }
                    if (best < 0 || e < best) { best = e; bp = p; }
                }
                uint8_t t[16] = {0};
                for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) { const int v = out[i][16 + ty * 8 + y][16 + tx * 8 + x]; if (v) put2(t, x, y, 1 + nearest(v - 1, F.spr[bp], 3, NULL)); }
                const int id = spr_tile(t), row = cy(k_portrait[i].cell) / 8 - 2 + ty;
                if (id < 0) continue;
                F.over[F.nover++] = (Over){(int8_t)i, (int8_t)tx, (int8_t)ty, (uint8_t)bp, (uint8_t)id, 0};
                if (row >= 0 && row < 30) budget[row]--;
                left--;
            }
    const int fixed = F.nover;
    Over cand_over[8 * 16];
    int nc = 0;
    for (int i = 0; i < 8; ++i)
        for (int t = 0; t < 16; ++t) {
            long best = 0;
            int bp = -1;
            for (int p = 0; p < 4; ++p) { const long g = tile_gain(img[i], shown[i], t % 4, t / 4, F.spr[p]); if (g > best) { best = g; bp = p; } }
            if (bp >= 0 && best > 2000) cand_over[nc++] = (Over){(int8_t)i, (int8_t)(t % 4), (int8_t)(t / 4), (uint8_t)bp, 0, best};
        }
    qsort(cand_over, (size_t)nc, sizeof *cand_over, over_cmp);
    for (int k = 0; k < nc && left > 0 && F.nover < MAX_OVER + 32; ++k) {
        Over o = cand_over[k];
        const int row = cy(k_portrait[o.cell].cell) / 8 - 2 + o.ty;
        if (budget[row] <= 0) continue;
        uint8_t t[16] = {0};
        for (int y = 0; y < 8; ++y)
            for (int x = 0; x < 8; ++x) {
                const int a = img[o.cell][o.ty * 8 + y][o.tx * 8 + x], b = shown[o.cell][o.ty * 8 + y][o.tx * 8 + x];
                int e;
                const int at = nearest(a, F.spr[o.pal], 3, &e);
                if (a != b && e < s_d[a][b]) put2(t, x, y, 1 + at);
            }
        const int id = spr_tile(t);
        if (id < 0) break;
        o.id = (uint8_t)id;
        F.over[F.nover++] = o;
        budget[row]--; left--;
    }
    if (dbg()) fprintf(stderr, TAG " fit: BG %02X %02X %02X / %02X %02X %02X / %02X %02X %02X, sprites %02X %02X %02X / %02X %02X %02X / %02X %02X %02X, "
                       "%d outside, %d overlays, %d sprite tiles, skin %d\n", F.bg[0][0], F.bg[0][1], F.bg[0][2], F.bg[1][0], F.bg[1][1], F.bg[1][2],
                       F.bg[2][0], F.bg[2][1], F.bg[2][2], F.spr[1][0], F.spr[1][1], F.spr[1][2], F.spr[2][0], F.spr[2][1], F.spr[2][2],
                       F.spr[3][0], F.spr[3][1], F.spr[3][2], fixed, F.nover - fixed, F.nchr, skin_max);
    return F.ok = 1;
}

/* ---- the picture --------------------------------------------------------------------------------------------- */
static int s_centre = -1;                                     /* the centre contents in the pattern memory now (-1: unknown) */
static int s_map_shop;                                        /* map 0 (the shop box) is drawn */
static struct { uint8_t on, motion, row; int tick; } s_face;     /* the centre's face now, painted (mm6_sellook9_face) */
/* mm6_selkeep.from: since when Proto Man's visor glints */
static int contents(const SelState *s, int cell, uint32_t t);
static int bg_index(int c) { return c == 1 ? 1 : c == 2 ? 2 : c == 4 ? 3 : 0; }   /* MM9's map colours in palette 0 */
static void title_text(uint8_t (*dot)[256], int centre, const char *s)   /* font_pal.bin's letters, white */
{
    static const char k_glyphs[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    s = mm6_tr(s);
    const int len = mm6_lang_cells(s, 0), x0 = centre - len * 4;
    for (int i = 0; i < len; ++i) {
        uint8_t kana[2][8];
        const int c = mm6_lang_dots(&s, kana[0], kana[1]);
        const char *at = c < 128 ? strchr(k_glyphs, c) : NULL;
        const uint8_t *g = c != ' ' && at ? font_glyph(1 + (int)(at - k_glyphs)) : NULL;
        for (int y = -2; c > 127 && y < 8; ++y)
            for (int x = 0; x < 8; ++x)
                if (((y >= 0 ? kana[0][y] : 0) | (y < 1 ? kana[1][y + 7] : 0)) << x & 0x80) dot[TITLE_LINE - 1 + y][x0 + 8 * i + x] = 3;
        for (int y = 1; g && y < 8; ++y)
            for (int x = 0; x < 8; ++x)
                if (g[y] >> x & 1 && x0 + 8 * i + x >= 0 && x0 + 8 * i + x < 256) dot[TITLE_LINE - 1 + y][x0 + 8 * i + x] = 3;
    }
}
static void kana_text(uint8_t (*dot)[256], int x0, int top, const char *s)   /* Japanese only, white */
{
    for (; *s; x0 += 8) {
        uint8_t kana[2][8];
        if (mm6_lang_dots(&s, kana[0], kana[1]) < 128) continue;
        for (int y = -2; y < 8; ++y)
            for (int x = 0; x < 8; ++x)
                if (((y >= 0 ? kana[0][y] : 0) | (y < 1 ? kana[1][y + 7] : 0)) << x & 0x80) dot[top + y][x0 + x] = 3;
    }
}
/* in Japanese the names are too, as on the NES games' pages: the English ones are part of the picture, 16 lines of plain blue under each frame */
static void names_ja(uint8_t (*dot)[256])
{
    static const char *const k_name[9] =
#if SL10
        {"BLADE", "SOLAR", "SHEEP", "CHILL", NULL, "COMMANDO", "NITRO", "STRIKE", "PUMP"};
#else
        {"CONCRETE", "JEWEL", "HORNET", "TORNADO", NULL, "PLUG", "GALAXY", "MAGMA", "SPLASH"};
#endif
    if (mm6_lang() != MM6_LANG_JAPANESE) return;
    for (int c = 0; c < 9; ++c) {
        if (!k_name[c]) continue;
        const int x = cx(c), top = cy(c) + 24;
        const char *const name = mm6_robot(k_name[c]), *const man = mm6_tr(!SL10 && c == 8 ? "WOMAN" : "MAN");
        const int n = mm6_lang_cells(name, 0);
        for (int y = top; y < top + 16; ++y) memset(dot[y] + x - 34, dot[y][x - 36], 68);
        kana_text(dot, n > 6 ? x - 4 * n : x - 24, top, name);
        kana_text(dot, x + 24 - 8 * mm6_lang_cells(man, 0), top + 8, man);
    }
}
static int glyph_of(char c)
{
    if (c >= 'A' && c <= 'Z') return 11 + c - 'A';
    if (c >= '0' && c <= '9') return 1 + c - '0';
    return c == '-' ? 49 : c == '.' ? 50 : 0;
}
static void centre_chr(uint8_t *chr, int k)                    /* centre k into a pattern memory */
{
    for (int t = 0; t < 16; ++t) {
        memcpy(chr + (T_CENTRE + t) * 16, F.centre_bg[k][t], 16);
        memcpy(chr + 0x1000 + (S_SKIN + t) * 16, F.centre_spr[k][t], 16);
    }
}
static SelState qa(const SelState *s)                          /* QA: MM6_SELLOOK9_BEATEN=<cell mask, hex> shows those cells beaten */
{
    SelState q = *s;
    const char *e = getenv("MM6_SELLOOK9_BEATEN");
    if (e) q.beaten |= (uint16_t)(strtoul(e, NULL, 16) & q.present);
    return q;
}
static int build(SelPic *p, const SelState *st)
{
    if (!files() || !fit()) return 0;
    const SelState q = qa(st), *s = &q;
    static uint8_t dot[240][256];
    uint8_t attr[15][16];
    memset(attr, 0, sizeof attr);
    s_map_shop = !SL10 && mm6_char_who() == MM6_CHAR_MEGA && mm6_shop_ready();
    const uint8_t *map = s_map[s_map_shop ? 0 : 1];
    for (int y = 0; y < 240; ++y)                              /* (MM9: lines 0-15 repeat its row 0; [MM10] 224-239 its last row) */
        for (int x = 0; x < 256; ++x) dot[y][x] = (uint8_t)bg_index(map_px(map, x, SL10 ? (y < 224 ? y : 216 + (y & 7)) : y < TOP ? y & 7 : y - TOP));
    title_text(dot, 128, SL10 ? "MEGA MAN 10" : "MEGA MAN 9");   /* [MM10] in its top bar, where it writes STAGE SELECT (a sprite) */
    names_ja(dot);
    /* the portraits */
    for (int i = 0; i < 8; ++i) {
        const int c = k_portrait[i].cell;
        if (!(s->present >> c & 1) || (s->beaten >> c & 1)) continue;
        const int x0 = cx(c) - 16, y0 = cy(c) - 16;
        for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) dot[y0 + y][x0 + x] = F.px[i][y][x];
        for (int k = 0; k < 4; ++k) attr[y0 / 16 + k / 2][x0 / 16 + k % 2] = F.block[i][k];
    }
    /* cut into tiles: 0 black, 1-16 the centre, then the picture's, then the letters */
    memset(p->chr, 0, sizeof p->chr);
    int n = T_CENTRE + 16, lost = 0;
    for (int c = 0; c < 960; ++c) {
        const int row = c / 32, col = c % 32;
        if (row >= 12 && row < 16 && col >= 14 && col < 18) { p->nt[c] = (uint8_t)(T_CENTRE + (row - 12) * 4 + col - 14); continue; }
        uint8_t t[16] = {0};
        for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) put2(t, x, y, dot[row * 8 + y][col * 8 + x]);
        int id = 0;
        static const uint8_t zero[16];
        if (memcmp(t, zero, 16)) {
            id = T_CENTRE + 16;
            while (id < n && memcmp(p->chr + 16 * id, t, 16)) ++id;
            if (id == n) { if (n < 256) memcpy(p->chr + 16 * n++, t, 16); else { id = 0; lost++; } }
        }
        p->nt[c] = (uint8_t)id;
    }
    const int picture = n;
    static const char k_font[] = "ACDEGHIJLMNOPRSTUWXY.234BFKQVZ015678-9";   /* the version menu's letters first */
    memset(p->font, 0, sizeof p->font);
    for (const char *c = k_font; *c && n < 256; ++c) {
        const uint8_t *g = font_glyph(glyph_of(*c));
        if (!g) continue;
        uint8_t t[16] = {0};
        for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) if (g[y] >> x & 1) put2(t, x, y, 3);
        memcpy(p->chr + 16 * n, t, 16);
        p->font[(unsigned char)*c] = (uint8_t)n++;
    }
    for (int r = 0; r < 15; ++r)
        for (int c = 0; c < 16; ++c) p->nt[0x3C0 + r / 2 * 8 + c / 2] |= (uint8_t)(attr[r][c] << ((r & 1) * 4 + (c & 1) * 2));
    /* the sprites' tiles; the centre as it will be (sprites() writes it when it changes) */
    for (int i = 0; i < F.nchr; ++i) memcpy(p->chr + 0x1000 + (S_FIRST + i) * 16, F.chr[i], 16);
    const int cell = cyc_mod_peek(0x05) * 3 + cyc_mod_peek(0x04);   /* (MM6's cursor) */
    centre_chr(p->chr, contents(s, cell >= 0 && cell < 9 ? cell : 4, s->open ? ENTRY_FLASH : 0));
    mm6_selkeep.last = -1;
    s_face.on = 0; mm6_selkeep.from = UINT32_MAX;
    s_centre = -1;                                             /* (sprites() writes it again: after a load the PPU may hold another) */
    /* colours */
    memcpy(p->pal, F.bg0, 4);
    for (int k = 0; k < 3; ++k) { p->pal[4 + 4 * k] = BLACK; memcpy(p->pal + 5 + 4 * k, F.bg[k], 3); }
    for (int k = 0; k < 4; ++k) { p->pal[16 + 4 * k] = BLACK; memcpy(p->pal + 17 + 4 * k, F.spr[k], 3); }
    for (int i = 0; i < 32; ++i) p->pal[i] = now(p->pal[i]);
    p->ctrl = 0x08;
    p->arrow_tile = S_ARROW; p->arrow_attr = 0; p->arrow_fg = 1; p->arrow_shadow = 0;   /* white, on the plain blue ([MM10] the bar's black) */
    p->arrow_y = TITLE_LINE;
    p->black = 0; p->blank = 0;
    p->icon_x = 112; p->icon_y = 96;
    if (dbg()) fprintf(stderr, TAG " build: map %d, %d BG tiles for the picture (%d lost), %d with the letters\n", s_map_shop ? 0 : 1, picture, lost, n);
    return 1;
}

/* ---- every frame --------------------------------------------------------------------------------------------- */
static int put(uint8_t *oam, int n, int y, int t, int a, int x)
{
    if (n >= 60 || y < 0 || y > 239 || x < 0 || x > 255) return n;
    oam[4 * n] = (uint8_t)(y - 1); oam[4 * n + 1] = (uint8_t)t; oam[4 * n + 2] = (uint8_t)a; oam[4 * n + 3] = (uint8_t)x;
    return n + 1;
}
static int contents(const SelState *s, int cell, uint32_t t)
{
    if (s->open && t >= ENTRY_FLASH) return C_W;
    return cell < 0 ? 4 : cell;
}
/* the character's own face in the centre, which needs more colours than the NES picture has left there: painted over it. Mega Man's
 * with his helmet is the picture's ([MM10] and painted over all the same, as is the W); Bass in MM9, which has none of him: MM10's */
enum { ZEROS = 2, TENS = 3 };                             /* s_face.on: mm6_zero_icon; MM10's Bass */
static int face_of(int k, uint32_t t)
{
    const int who = mm6_char_who(), way = k < 4 ? k : k == 4 ? 8 : k - 1;
    s_face.on = 0;
#if SL10
    if (k == C_W || (k <= 8 && who == MM6_CHAR_MEGA && !mm6_shop_hair())) {
        s_face.motion = (uint8_t)(k == C_W ? M_W : M_FACE + way); s_face.row = FACE_ROW; s_face.tick = 0; s_face.on = 1;
        return 0;
    }
#endif
    if (k > 8 || (who == MM6_CHAR_MEGA && !mm6_shop_hair())) return 0;
    s_face.row = FACE_ROW; s_face.tick = 0;
    if (who == MM6_CHAR_ZERO) { s_face.motion = 0; return s_face.on = ZEROS; }   /* [ZERO] his icon */
    if (who == MM6_CHAR_BASS && !SL10) return s_face.on = TENS;
    if (who == MM6_CHAR_PROTO) {
        const int glint = mm6_selkeep.from != UINT32_MAX && t >= mm6_selkeep.from && !mm6_shop_motion_over(SET, M_GLINT, (int)(t - mm6_selkeep.from));
        s_face.motion = glint ? M_GLINT : M_PROTO; s_face.row = PROTO_ROW;
        if (glint) s_face.tick = (int)(t - mm6_selkeep.from);
    } else if (who == MM6_CHAR_BASS) { s_face.motion = (uint8_t)(M_BASS + way); s_face.row = BASS_ROW; }
    else s_face.motion = (uint8_t)(M_HAIR + way);
    return s_face.on = 1;
}
#if SL10
/* Who plays, for the centres of the other games' pages (user, 2027-01-02: "whatever character you selected unless castle is unlocked"):
 * MM10's faces, looking toward the cursor; nothing clear */
int mm6_sellook10_who(uint8_t px[32 * 32])
{
    static uint8_t can[64][64], kept[32 * 32];
    static int made = -1;
    const int who = mm6_char_who(), at = cyc_mod_peek(0x05) * 3 + cyc_mod_peek(0x04), way = at < 4 ? at : at == 4 || at > 8 ? 8 : at - 1;
    if (who == MM6_CHAR_ZERO) { memcpy(px, mm6_zero_icon(), 32 * 32); return 1; }
    const int motion = who == MM6_CHAR_PROTO ? M_PROTO : (who == MM6_CHAR_BASS ? M_BASS : mm6_shop_hair() ? M_HAIR : M_FACE) + way;
    if (made != motion) {
        if (!files()) return 0;
        raster(motion, who == MM6_CHAR_PROTO ? PROTO_ROW : who == MM6_CHAR_BASS ? BASS_ROW : FACE_ROW, 0, can);
        for (int i = 0; i < 32 * 32; ++i) { const int v = can[16 + i / 32][16 + i % 32]; kept[i] = !v ? BLACK : v - 1 == 0x12 && who == MM6_CHAR_MEGA ? 0x11 : v - 1 == 0x26 && who == MM6_CHAR_BASS ? 0x27 : v - 1 == 0x36 ? 0x37 : (uint8_t)(v - 1); }   /* (the nearest of the console's by number look purple and pink beside the games' own) */
        made = motion;
    }
    memcpy(px, kept, sizeof kept);
    return 1;
}
#endif
#if !SL10
int mm6_sellook9_face(uint8_t px[32 * 32])
{
    static uint8_t can[64][64];
    if (!s_face.on) return 0;
    if (s_face.on == ZEROS) { memcpy(px, mm6_zero_icon(), 32 * 32); return 1; }
    if (s_face.on == TENS) return mm6_sellook10_who(px);
    raster(s_face.motion, s_face.row, s_face.tick, can);
    for (int i = 0; i < 32 * 32; ++i) {                       /* (black: the backdrop, which flashes with the frame) */
        const int v = can[16 + i / 32][16 + i % 32];
        px[i] = (uint8_t)(!v || v - 1 == BLACK ? 0xFF : v - 1);
    }
    return 1;
}
#endif
static int draw(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, int cursor)
{
    int k = contents(s, cell, t);
    if (face_of(k, t)) k = C_BLANK;
    if (k != s_centre) {                                      /* the centre's 16 BG tiles and its skin */
        centre_chr(p->chr, k);
        for (int i = 0; i < 16 * 16; ++i) {
            cyc_mod_chr_poke((uint16_t)(T_CENTRE * 16 + i), p->chr[T_CENTRE * 16 + i]);
            cyc_mod_chr_poke((uint16_t)(0x1000 + S_SKIN * 16 + i), p->chr[0x1000 + S_SKIN * 16 + i]);
        }
        s_centre = k;
    }
    int n = 0;
    Mm6Spr9 sp[64];
    if (cursor && cell >= 0) {                                /* MM9's four dots on the frame's bolts; [MM10] its bracket box */
        const int m = mm6_shop_frame_sprites(CSET, mm6_shop_motion_frame(CSET, M_CURSOR, 0), sp, 64);
        for (int i = 0; i < m; ++i)
            n = put(oam, n, cy(cell) + sp[i].y, SL10 ? (sp[i].tile >= 0 && sp[i].tile < 512 ? F.cur_id[sp[i].tile] : 0) : F.dot_id, sp[i].flip & 0xC0, cx(cell) + sp[i].x);
    }
    for (int i = 0; i < 16; ++i) {                            /* the face's skin */
        int any = 0;
        for (int b = 0; b < 16; ++b) any |= F.centre_spr[k][i][b];
        if (any) n = put(oam, n, 96 + 8 * (i / 4), S_SKIN + i, 1, 112 + 8 * (i % 4));
    }
    for (int i = 0; i < F.nover; ++i) {                       /* the portraits' overlays, what sticks out of their frames */
        const Over *o = &F.over[i];
        const int c = k_portrait[o->cell].cell;
        if (!(s->present >> c & 1) || (s->beaten >> c & 1)) continue;
        n = put(oam, n, cy(c) - 16 + 8 * o->ty, o->id, o->pal, cx(c) - 16 + 8 * o->tx);
    }
    if (s_map_shop) {                                          /* the shop icon in its box */
        const int m = mm6_shop_frame_sprites(SET, mm6_shop_motion_frame(SET, M_SHOP, (int)t), sp, 64);
        for (int i = 0; i < m; ++i)
            if (sp[i].tile >= 0 && sp[i].tile < 256 && F.shop_id[sp[i].tile]) n = put(oam, n, SHOP_Y + sp[i].y, F.shop_id[sp[i].tile], sp[i].flip & 0xC0, SHOP_X + sp[i].x);
    }
    return n;
}
static int sprites(SelPic *p, const SelState *st, int cell, uint32_t t, uint8_t *oam, uint8_t *pal)
{
    const SelState q = qa(st), *s = &q;
    if (t && cell >= 0 && mm6_selkeep.last >= 0 && cell != mm6_selkeep.last) { if (!SL10 || !mm6_music10_sfx(SE10_CURSOR)) (void)mm6_music9_sfx(SE9_CURSOR); }   /* (id 0: the host's move_sfx can't say it) */
    if (cell != mm6_selkeep.last) { mm6_selkeep.moved = t; if (mm6_selkeep.last >= 0) mm6_selkeep.from = t; }
    mm6_selkeep.last = cell;
    const int n = draw(p, s, cell, t, oam, ((SL10 ? t - mm6_selkeep.moved : t) % (2 * BLINK)) < BLINK);   /* [MM10] its cursor shows again on a move (MM9's dots keep their count) */
    if (s->open && t < ENTRY_FLASH && !(((ENTRY_FLASH - 1 - t) >> 3) & 1)) pal[0] = pal[16] = WHITE_FLASH;   /* all eight beaten: 4 white pulses */
    return n;
}
static int choose(SelPic *p, const SelState *st, int cell, uint32_t t, uint8_t *oam, int *n, uint8_t *pal)
{
    const SelState q = qa(st), *s = &q;
    if (t == 0) mm6_music9_stop();                            /* MM9 stops the song on a choice */
    mm6_selkeep.last = -1; mm6_selkeep.from = UINT32_MAX;
    *n = draw(p, s, cell, ENTRY_FLASH + t, oam, 1);
    const int flash = cell != 4 && cell >= 0 && cell < 9 && !(s->beaten >> cell & 1);   /* a boss not beaten: 3 white pulses */
    const uint32_t end = (flash ? CHOOSE_FLASH : 0) + FADE;
    if (flash && (t >> 3 & 1) && t < end) pal[0] = pal[16] = WHITE_FLASH;
    const int f = (int)t - (flash ? CHOOSE_FLASH : 0);
    if (f >= 0) {                                             /* MM9's fade: 16 frames, here 4 NES steps */
        const int step = f / 4 + 1 > 4 ? 4 : f / 4 + 1;
        for (int i = 0; i < 32; ++i) { const int c = pal[i] - 0x10 * step; pal[i] = (uint8_t)(c < 0 || (pal[i] & 0x0F) >= 0x0D ? BLACK : c); }
    }
    return t < end;
}
#if SL10
static int cell_on(int i)                                     /* is portrait i in the picture (not beaten, its tiles as made here)? */
{
    const int c = k_portrait[i].cell, row = cy(c) / 8 - 2, col = cx(c) / 8 - 2;
    int any = 0;
    for (int ty = 0; ty < 4; ++ty) for (int tx = 0; tx < 4; ++tx) {
        const int id = cyc_render_nametable((uint16_t)(0x2000 + (row + ty) * 32 + col + tx));
        uint8_t t[16] = {0};
        for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) put2(t, x, y, F.px[i][ty * 8 + y][tx * 8 + x]);
        for (int b = 0; b < 16; ++b) { if (cyc_render_chr((uint16_t)(id * 16 + b)) != t[b]) return 0; any |= t[b]; }
    }
    return any != 0;
}
static void own(uint32_t *out, int width, int x0, int y0, int motion, int row, int tick, unsigned light)   /* MM10's picture in MM10's colours, `light` of 255 */
{
    static uint8_t can[64][64];
    pieces(motion, tick, can);
    for (int y = 0; y < 64; ++y)
        for (int x = 0; x < 64; ++x) {
            const int X = x0 + x - 32, Y = y0 + y - 32;
            const unsigned c = can[y][x] ? be16(s_set + 20 + s_set_tiles + 32 * row + 2 * can[y][x]) & 0xFFFEu : 0;
            if (!c || X < 0 || X >= width || Y < 0 || Y >= 240) continue;   /* (black: the backdrop, which flashes with the frame) */
            const unsigned r = (c >> 11) * light / 31, g = (c >> 6 & 31) * light / 31, b = (c >> 1 & 31) * light / 31;
            out[Y * width + X] = 0xFF000000u | r << 16 | g << 8 | b;
        }
}
int mm6_sellook10_paint(uint32_t *out, int width, int origin)   /* the eight portraits and the centre as MM10 shows them; NULL: is there anything to paint */
{
    if (!F.ok) return 0;
    if (!out) return 1;
    int white = 1;
    while (white < 3 && F.bg0[white] != 0x20) ++white;
    const unsigned light = cyc_render_color_value(cyc_render_palette(white)) & 0xFF;   /* as bright as the page's white is now (the fades) */
    if (!light) return 1;
    for (int i = 0; i < 8; ++i) if (cell_on(i)) own(out, width, origin + cx(k_portrait[i].cell), cy(k_portrait[i].cell), 1 + i, k_portrait[i].row, 0, light);
    if (s_face.on == ZEROS) for (int i = 0; i < 32 * 32; ++i) {
        const int X = origin + cx(4) - 16 + i % 32, Y = cy(4) - 16 + i / 32;
        const uint32_t c = cyc_render_color_value(mm6_zero_icon()[i]);
        if (X >= 0 && X < width && Y >= 0 && Y < 240) out[Y * width + X] = 0xFF000000u | (c >> 16 & 255) * light / 255 << 16 | (c >> 8 & 255) * light / 255 << 8 | (c & 255) * light / 255;
    }
    else if (s_face.on) own(out, width, origin + cx(4), cy(4), s_face.motion, s_face.row, s_face.tick, light);
    return 1;
}
const SelLook mm6_sellook10 = {build, sprites, choose, 0, SE10_SELECT, 0};   /* (MM10's select screen: cursor $2E, choose $2F; $80135DE0 on) */
#else
const SelLook mm6_sellook9 = {build, sprites, choose, 0, SE9_SELECT, 0};
#endif

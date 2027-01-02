/* [MM9] Mega Man 9's screen before a boss stage, in place of MM6's "boss show" (3C:80C5).
 *
 * Data: the player's own MM9 (WiiWare, USA) files: st_start.bin (the picture: a 32x28 map of 4bpp tiles, then one-line maps;
 * 1-8 are the bosses' names) and the bosses' sprite sets (mm6_enemies9x.c). Without them MM6's own screen comes.
 *
 * MM9 (8008B414): black sky, fade in 16 frames; a band with borders opens from the middle in 32 frames; the stars come and
 * drift, every 3 lines with their own speed (8008BAF0; its 32 speeds lie between 1.5 and 3.4 px/frame, ours are made up in that
 * range); 15 frames later the boss arrives: a flash (sprite set 0, motion $0D, 17 frames), then his pose (800D8E48); 32 frames;
 * his name, a letter in 10 frames for 128 frames; 192 frames; fade out. The weapon-get screen of MM9 uses the same file and
 * routines: mm6_wget9.c draws it with this picture (mm6_intro9_picture / _got / _cut / _bg_colors).
 *
 * How: at 3C:80C5 a second return address goes on the stack, so this RTS lands in the routine's own last loop (3C:825B: draw the
 * sprites, wait a frame, count $05B1 down), which then fades out and returns as after MM6's screen. The drawing of the
 * sprites in that loop (3F:E1E1) is ours: the whole picture follows from the tick. MM9's picture is 224 lines high: 8 lines
 * lower here. State: savestate record "mm6.intro9" (the tick). */
#include "mm6_lang.h"
#include "mm6_versions.h"
#include "mm6_intro9.h"
#include "mm6_net.h"
#include "mm6_intro10.h"
#include "mm6_intro7.h"
#include "mm6_crossover.h"
#include "mm6_enemies9x.h"
#include "mm6_select.h"
#include "mm6_shop.h"
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include "mm6_keep.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

enum { FILE_SIZE = 4880, TILES = 40, TOP = 8, LINES = 224 };
enum { T_OPEN = 16, T_STARS = T_OPEN + 32, T_BOSS = T_STARS + 15, T_NAME = T_BOSS + 32, T_HOLD = T_NAME + 128, T_END = T_HOLD + 192 };
enum { FLASH = 17, NAME_COL = 10, NAME_LEN = 12, NAME_LINE = 18 * 8 };
enum { PAL_BUF = 0x0360, PAL_DIRTY = 0x46, FADE = 0x48, MASK = 0xFD, OAM = 0x0200, LOOP = 0x825B, COUNT = 0x05B1 };
/* stage slot 0-7: his sprite set, pose and height ($80280CA8, $804ED378, $804ED380) */
static const uint8_t k_boss[8][2] = {{0x37, 1}, {0x4A, 7}, {0x3F, 12}, {0x3B, 6}, {0x44, 1}, {0x3A, 8}, {0x3D, 4}, {0x40, 6}};
static const uint8_t k_name[8] = {8, 7, 1, 5, 2, 6, 3, 4};
static uint8_t *s_file;
static const uint8_t *s_map, *s_tiles, *s_names[8], *s_got;   /* s_got: map 9, "YOU GOT A NEW WEAPON!" (the weapon-get screen) */
static int s_on;
static struct { uint8_t on, pad; uint16_t tick; } S;

static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static unsigned be16(const uint8_t *p) { return (unsigned)(p[0] << 8 | p[1]); }

#define FILE_FNV 0xF810A4F1u
int mm6_intro9_load(void)
{
    uint8_t *d = mm6_wii_file(9, FILE_SIZE, FILE_FNV, NULL);
    int ok = d != NULL;
    if (ok) {                                                /* sections 0 (maps) and 1 (tiles), each offset checked */
        uint32_t m = be32(d + 4) >> 1, g = be32(d + 8) >> 1, e = be32(d + 12) >> 1;
        ok = m >= 32 && m + 72 <= g && g + 20 + TILES * 32 + 64 <= e && e <= FILE_SIZE && be32(d + m) + 8 + 2048 <= g - m;
        for (int i = 0; ok && i < 8; ++i) ok = be32(d + m + 4 * k_name[i]) + 8 + 64 <= g - m;
        if (ok) {
            s_map = d + m + be32(d + m) + 8; s_tiles = d + g + 20;
            for (int i = 0; i < 8; ++i) s_names[i] = d + m + be32(d + m + 4 * k_name[i]) + 8;
            s_got = be32(d + m + 4 * 9) + 8 + 64 <= g - m ? d + m + be32(d + m + 4 * 9) + 8 : NULL;
        }
    }
    if (!ok) {
        free(d);
        fprintf(stderr, "[intro9] Mega Man 9's st_start.bin was not found, or is changed: MM6's boss screen\n");
        return 0;
    }
    mm6_net_file(FILE_FNV);
    free(s_file);
    s_file = d;
    return 1;
}
static int slot(void) { int k = mm6_crossover_current(); return mm6x_is_wily9(k) || mm6x_is_spec9(k) || mm6x_is_end9(k) ? -1 : mm6x_mm9_stage(k); }   /* (its castle and the special stage have no intro) */

/* [MM10] its stage, 0-7, when its own screen can be shown (mm6_intro10.c), else -1 */
static int slot10(void) { int k = mm6_crossover_current(); return mm6x_is_mm10(k) && !mm6x_is_wily10(k) && !mm6x_is_spec10(k) && !mm6x_is_end10(k) && mm6_intro10_ready(k - MM6X_MM10_FIRST) ? k - MM6X_MM10_FIRST : -1; }

/* [MM7] likewise: its stage with a screen of its own (mm6_intro7.c) */
static int slot7(void) { int k = mm6_crossover_current(); return mm6x_is_mm7(k) && !mm6x_is_wily7(k) && mm6_intro7_ready(k - MM6X_MM7_FIRST) ? k - MM6X_MM7_FIRST : -1; }

/* ---- the background: every line as MM9 scrolls it, then cut into tiles ----------------------------- */
static int map_dot(const uint8_t *cell, int x, int y)
{
    unsigned t = be16(cell) >> 6;
    return t < TILES ? s_tiles[t * 32 + (unsigned)(y * 4 + x / 2)] >> (x & 1 ? 4 : 0) & 3 : 0;
}
static int star_speed(int strip) { return 391 + (strip * 197 + 83) % 482; }          /* 1/256 px a frame */
/* band and stars at tick t into dot (BG colours 0-3, 240 NES lines); band[r]: 16-line row r is in the band's palette */
static void picture(int t, uint8_t (*dot)[256], uint8_t band[15])
{
    int half = t < T_OPEN ? 0 : t < T_STARS ? (t - T_OPEN + 1) * 8 * 24 >> 8 : 24;
    const int moving = t >= T_STARS;
    memset(dot, 0, 240 * 256);
    memset(band, 0, 15);
    for (int y = 0; y < LINES; ++y) {
        int v, sx = 0;
        if (!moving) v = y >= 0x88 + half ? 0 : y >= 0x70 + half ? y + 24 - half : y >= 0x70 - half ? 0x58 : y >= 0x58 - half ? y - 24 + half : 0;
        else {
            v = y >= 0x58 && y < 0x88 ? 0x58 + (y - 0x58) % 32 : y;   /* (the band: 4 rows of the map, again and again) */
            if ((y >= 16 && y < 64) || (y >= 160 && y < 208)) sx = star_speed(y < 64 ? (y - 16) / 3 : 16 + (y - 160) / 3) * (t - T_STARS) >> 8;
        }
        for (int x = 0; x < 256; ++x) {
            const uint8_t *cell = s_map + 2 * (v / 8 * 32 + ((x + sx) >> 3 & 31));
            dot[y + TOP][x] = (uint8_t)map_dot(cell, (x + sx) & 7, v & 7);
            if (!x && (cell[1] & 1)) band[(y + TOP) / 16] = 1;
        }
    }
}
static void cell_draw(const uint8_t *cell, int col, int line, uint8_t (*dot)[256])     /* a text cell over the picture (its 0 shows through) */
{
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x) {
            int d = map_dot(cell, x, y);
            if (d) dot[line + y][col * 8 + x] = (uint8_t)d;
        }
}
/* the picture cut into NES tiles (<= 256: more fall back to tile 0) and one nametable screen; returns the tiles used */
static int cut(uint8_t (*dot)[256], const uint8_t band[15], uint8_t chr[0x1000], uint8_t nt[0x400])
{
    int n = 1;
    memset(nt, 0, 0x400);
    memset(chr, 0, 16);
    for (int c = 0; c < 960; ++c) {
        uint8_t b[16] = {0};
        for (int y = 0; y < 8; ++y)
            for (int x = 0; x < 8; ++x) {
                int d = dot[c / 32 * 8 + y][c % 32 * 8 + x];
                b[y] |= (uint8_t)((d & 1) << (7 - x)); b[y + 8] |= (uint8_t)((d >> 1) << (7 - x));
            }
        int i = 0;
        while (i < n && memcmp(chr + 16 * i, b, 16)) ++i;
        if (i == n) { if (n == 256) i = 0; else memcpy(chr + 16 * n++, b, 16); }
        nt[c] = (uint8_t)i;
    }
    for (int r = 0; r < 15; ++r) if (band[r]) for (int i = 0; i < 8; ++i) nt[0x3C0 + r / 2 * 8 + i] |= r & 1 ? 0x50 : 0x05;
    return n;
}
int mm6_intro_word(const char *name, int most, int line, int ink, uint8_t (*dot)[256])
{
    const char *s = mm6_tr(name);
    if (!(s[0] & 0x80)) return 0;
    uint8_t b[16];
    for (int x = 128 - 4 * mm6_lang_cells(s, 0); most-- > 0 && mm6_lang_dots(&s, b + 8, b); x += 8)
        for (int k = 0; k < 128; ++k) if (b[k / 8] << k % 8 & 0x80 && x + k % 8 >= 0 && x + k % 8 < 256) dot[line - 8 + k / 8][x + k % 8] = (uint8_t)ink;
    return 1;
}
static void background(int t)
{
    static const char *const k_who[8] = {"MAGMA MAN", "HORNET MAN", "GALAXY MAN", "TORNADO MAN", "JEWEL MAN", "SPLASH WOMAN", "PLUG MAN", "CONCRETE MAN"};
    static uint8_t dot[240][256], chr[0x1000];
    uint8_t nt[0x400], band[15];
    picture(t, dot, band);
    if (t >= T_NAME) {
        int len = (t - T_NAME) / 10 + 1;
        const uint8_t *cell = s_names[slot()] + 2 * NAME_COL;
        if (!mm6_intro_word(k_who[slot()], len, NAME_LINE + TOP, 3, dot)) for (int i = 0; i < len && i < NAME_LEN; ++i)
            for (int y = 0; y < 8; ++y)
                for (int x = 0; x < 8; ++x) dot[NAME_LINE + TOP + y][(NAME_COL + i) * 8 + x] = (uint8_t)map_dot(cell + 2 * i, x, y);
    }
    const int n = cut(dot, band, chr, nt);
    for (int i = 0; i < n * 16; ++i) cyc_mod_chr_poke((uint16_t)i, chr[i]);
    cyc_mod_ciram_upload(0, nt, sizeof nt);
}

/* [WGET] the same picture for MM9's weapon-get screen (mm6_wget9.c, MM9 scene 6: band and stars by the same routines) */
int mm6_intro9_ready(void) { return s_file != NULL && s_got != NULL; }
void mm6_intro9_picture(int t, uint8_t (*dot)[256], uint8_t band[15]) { if (s_file) picture(t, dot, band); }
void mm6_intro9_got(int col, int line, uint8_t (*dot)[256]) { if (s_got && col >= 0 && col < 32) cell_draw(s_got + 2 * col, col, line, dot); }
int mm6_intro9_cut(uint8_t (*dot)[256], const uint8_t band[15], uint8_t chr[0x1000], uint8_t nt[0x400]) { return cut(dot, band, chr, nt); }
void mm6_intro9_bg_colors(uint8_t out[16])
{
    const uint8_t *p = s_tiles + be16(s_tiles - 16) * 8;
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c) out[4 * r + c] = c ? mm6_select_mm9_color(be16(p + 2 * (16 * (r & 1) + c))) : 0x0F;
}

/* ---- the boss: a sprite for every row of colours a tile uses, MM9's 16 colours as the four rows ---------- */
static unsigned boss_color(int c)                            /* as 5-5-5-0; 0 without a palette */
{
    uint32_t n;
    const uint8_t *f = mm6_en9x_part(1, k_boss[slot()][0], &n);
    uint32_t p = f && n >= 20 ? 20 + be16(f + 4) * 8u + 2u * (unsigned)c : 0;
    return p && p + 2 <= n ? be16(f + p) : 0;
}
/* Colour c of a set goes to place c of the sprite palettes' 16. Places 4, 8 and 12 show nothing on the console: a colour of a figure that is there
 * (Strike Man's orange, Chill Man's and Splash Woman's light blue) takes the first place that is free. out: colours left out of the sprites
 * (their places are free), kept: places another picture needs */
static void places(unsigned set, unsigned out, unsigned kept, uint8_t at[16])
{
    uint32_t n;
    const uint8_t *f = mm6_en9x_part(1, set, &n);
    unsigned has = 0;
    for (int i = 0; i < 16; ++i) at[i] = (uint8_t)i;
    for (uint32_t i = 20, end = f && n >= 20 ? 20 + be16(f + 4) * 8u : 0; i < end && i < n; ++i) has |= 1u << (f[i] & 15) | 1u << (f[i] >> 4);
    has &= ~(out | 1u);
    for (int c = 4; c < 16; c += 4)
        for (int j = 1; j < 16 && (has >> c & 1); ++j)
            if ((j & 3) && !((has | kept) >> j & 1)) { at[c] = (uint8_t)j; has = (has | 1u << j) & ~(1u << c); }
}
static void palettes(void)
{
    uint8_t bg[16], at[16];
    places(k_boss[slot()][0], 0, 0xCC, at);                  /* (kept: the flash he comes in, set 0) */
    mm6_intro9_bg_colors(bg);
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c) {
            W(PAL_BUF + 4 * r + c, bg[4 * r + c]);
            W(PAL_BUF + 16 + 4 * r + c, c ? mm6_select_mm9_color(boss_color(4 * r + c)) : 0x0F);
        }
    for (int c = 4; c < 16; c += 4) if (at[c] != c) W(PAL_BUF + 16 + at[c], mm6_select_mm9_color(boss_color(c)));
}
static void oam_out(uint8_t (*oam)[4], int n, int t)
{
    uint8_t sent[256];
    for (int i = 0; i < 64; ++i)                             /* another first one each frame: more than 8 in a line, or 64 in all, take turns */
        for (int q = 0; q < 4; ++q) W(OAM + 4 * i + q, sent[4 * i + q] = i < n ? oam[(i + t * 7) % n][q] : 0xF8);
    mm6_view_screen(sent, oam, n);
}
#define NO_SET 0xFFFFFFFFu
static void sprites(unsigned set, int frame, int x0, int y0, int flip, unsigned skip, const uint8_t at[16], int first, int t)      /* set NO_SET: none; skip: colours left out, a bit each; at: their places; first: tile */
{
    uint8_t oam[MM6_SCREEN_PIECES][4];
    int n = 0, free_tile = first;
    if (set != NO_SET) {
        Mm6Spr9 sp[MM6_SCREEN_PIECES];
        uint32_t size;
        const int count = mm6_shop_frame_sprites(set, frame, sp, MM6_SCREEN_PIECES);
        const uint8_t *f = mm6_en9x_part(1, set, &size);
        for (int i = 0; f && i < count; ++i) {
            uint32_t src = 20 + (uint32_t)sp[i].tile * 32;
            if (src + 32 > size) continue;
            for (int r = 0; r < 4 && n < MM6_SCREEN_PIECES && free_tile < 256; ++r) {
                uint8_t b[16] = {0};
                int any = 0;
                for (int y = 0; y < 8; ++y)
                    for (int x = 0; x < 8; ++x) {
                        int c = f[src + (unsigned)(y * 4 + x / 2)] >> (x & 1 ? 4 : 0) & 15;
                        if (skip >> c & 1) continue;
                        c = at[c];
                        if (c >> 2 != r || !(c & 3)) continue;
                        any = 1;
                        b[y] |= (uint8_t)((c & 1) << (7 - x)); b[y + 8] |= (uint8_t)((c >> 1 & 1) << (7 - x));
                    }
                if (!any) continue;
                for (int q = 0; q < 16; ++q) cyc_mod_chr_poke((uint16_t)(0x1000 + free_tile * 16 + q), b[q]);
                oam[n][0] = (uint8_t)(y0 + sp[i].y - 1); oam[n][1] = (uint8_t)free_tile++;
                oam[n][2] = (uint8_t)(r | (sp[i].flip ^ (flip ? 0x40 : 0))); oam[n++][3] = (uint8_t)(flip ? x0 - 8 - sp[i].x : x0 + sp[i].x);
            }
        }
    }
    oam_out(oam, n, t);
}
static void boss(int t)
{
    const int k = slot(), time = t - T_BOSS, flash = time < FLASH;
    if (time < 0) { sprites(NO_SET, 0, 0, 0, 0, 0, NULL, 0, t); return; }
    const unsigned set = flash ? 0 : k_boss[k][0];
    uint8_t at[16];
    places(set, 0, 0xCC, at);
    sprites(set, mm6_shop_motion_frame(set, flash ? 0xD : k_boss[k][1], flash ? time : time - FLASH), 128, 128 + TOP + (!flash && k == 5 ? -12 : 0), 0, 0, at, 0, t);
}

/* ---- [MM10] ---------------------------------------------------------------------------------------- */
static unsigned s_was;                                       /* the set shown last frame: his colours come and go with him */
NES_MOD_CONSTRUCTOR(keep_was) { MM6_KEEP("intro9.was", s_was); }
static void frame10(int k, int t)
{
    static uint8_t dot[240][256], chr[0x1000];
    uint8_t nt[0x400], band[15], bg[16];
    unsigned set = 0;
    uint32_t n = 0;
    int frame = 0, x = 0, y = 0, flip = 0;
    mm6_intro10_picture(k, t, dot, band);
    const int used = cut(dot, band, chr, nt);
    for (int i = 0; i < used * 16; ++i) cyc_mod_chr_poke((uint16_t)i, chr[i]);
    cyc_mod_ciram_upload(0, nt, sizeof nt);
    const int on = mm6_intro10_boss(k, t, &set, &frame, &x, &y, &flip), dirty = mm6_intro10_bg_colors(k, t, bg);
    const uint8_t *f = on ? mm6_en9x_part(1, set, &n) : NULL;
    const uint32_t p = f && n >= 20 ? 20 + be16(f + 4) * 8u : 0;
    unsigned black = 0;                                      /* (mm6_intro10_picture draws it) */
    for (int i = 0; i < 16; ++i) {
        W(PAL_BUF + i, bg[i]);
        const uint8_t v = p && p + 32 <= n ? mm6_select_mm9_color(be16(f + p + 2 * i)) : 0x0F;
        W(PAL_BUF + 16 + i, i & 3 ? v : 0x0F);
        if (v == 0x0F) black |= 1u << i;
    }
    uint8_t at[16];
    places(set, black, 0, at);
    for (int c = 4; c < 16 && on; c += 4) if (at[c] != c) W(PAL_BUF + 16 + at[c], mm6_select_mm9_color(be16(f + p + 2 * c)));
    sprites(on ? set : NO_SET, frame, x, y, flip, black, at, t & 1 ? 128 : 0, t);     /* (the tiles are there at once, the sprites a frame later: two places in turn) */
    if (dirty || set != s_was) W(PAL_DIRTY, 1);
    s_was = set;
}

/* ---- [MM7] ----------------------------------------------------------------------------------------- */
static void frame7(int k, int t)
{
    static uint8_t dot[240][256], chr[0x1000];
    static const uint8_t k_pal[4] = {0x0F, 0x20, 0x21, 0x11}, k_band[15];
    uint8_t pal[8], nt[0x400], oam[64][4], pattern[64][16];
    if (!mm6_intro7_picture(k, t, dot)) return;
    const int used = cut(dot, k_band, chr, nt), first = t & 1 ? 128 : 0, n = mm6_intro7_boss(k, t, first, oam, pattern, 64);
    for (int i = 0; i < used * 16; ++i) cyc_mod_chr_poke((uint16_t)i, chr[i]);
    cyc_mod_ciram_upload(0, nt, sizeof nt);
    for (int i = 0; i < n * 16; ++i) cyc_mod_chr_poke((uint16_t)(0x1000 + first * 16 + i), pattern[i / 16][i % 16]);
    mm6_intro7_colours(k, pal);
    for (int i = 0; i < 32; ++i) W(PAL_BUF + i, i < 16 ? k_pal[i & 3] : pal[i & 7]);
    if (!t) W(PAL_DIRTY, 1);
    oam_out(oam, n, t);
}
static uint32_t s_out7 = ~0u;                               /* the frame it ended in: MM6 fades it out (for the wide picture only) */
int mm6_intro9_beside7(int x, int y)
{
    if (!S.on && (uint32_t)cyc_ring_frame - s_out7 >= 24) return -1;
    const int k = slot7();
    if (k < 0) return -1;
    return mm6_intro7_beside(k, !S.on ? mm6_intro7_end() - 1 : S.tick ? S.tick - 1 : 0, x, y);
}

/* ---- hooks -------------------------------------------------------------------------------------- */
static int on_boss_show(uint16_t addr)                       /* 3C:80C5 */
{
    (void)addr;
    S.on = 0;
    if (!s_on || cyc_mod_isolated() || (slot7() < 0 && slot10() < 0 && (!s_file || slot() < 0)) || R(0x51) != 0) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    W(0x0100 | r.s, (LOOP - 1) >> 8); W(0x0100 | (uint8_t)(r.s - 1), LOOP - 1);
    r.s = (uint8_t)(r.s - 2);
    cyc_mod_set_regs(&r);
    for (int i = 1; i < 0x17; ++i) W(0x03A0 + i, 0);
    for (int i = 0; i < 0x20; ++i) W(PAL_BUF + i, 0x0F);
    W(PAL_DIRTY, 1);
    W(0xDC, 0x10);                                           /* the song, as MM6's routine */
    W(COUNT, 2);
    S.on = 1; S.tick = 0;
    return 1;
}
static int on_sprites(uint16_t addr)                         /* 3F:E1E1 */
{
    (void)addr;
    if (!S.on || cyc_mod_isolated()) return 0;
    const int k10 = slot10(), k7 = slot7();
    if (k7 < 0 && k10 < 0 && (!s_file || slot() < 0)) { S.on = 0; return 0; }
    int t = S.tick;
    if (k7 >= 0) frame7(k7, t);
    else if (k10 >= 0) frame10(k10, t);
    else { background(t); boss(t); palettes(); }
    W(MASK, 0x1E);
    W(FADE, t < T_OPEN ? 0x40 - t / 4 * 0x10 : 0);
    if (t <= T_OPEN && t % 4 == 0) W(PAL_DIRTY, 1);
    if (++S.tick >= (k7 >= 0 ? mm6_intro7_end() : k10 >= 0 ? mm6_intro10_end() : T_END)) { S.on = 0; W(COUNT, 1); if (k7 >= 0) s_out7 = (uint32_t)cyc_ring_frame; } else W(COUNT, 2);
    return 1;
}
static int ss_get(uint8_t *out, int cap)
{
    if (!S.on) return 0;
    if (cap < 4) return -1;
    out[0] = 1; out[1] = 0; out[2] = (uint8_t)S.tick; out[3] = (uint8_t)(S.tick >> 8);
    return 4;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && len == 4 && in[0] == 1 && (in[2] | in[3] << 8) < 600); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    S.on = len != 0 && s_on; S.tick = (uint16_t)(len ? in[2] | in[3] << 8 : 0);
    return 1;
}
void mm6_intro9_enable(int on)
{
    s_on = on && (s_file || mm6_intro10_ready(0) || mm6_intro7_ready(0));
    S.on = 0;
    nes_mod_set_function_hook_enabled("mm6.intro9.show", s_on);
    nes_mod_set_function_hook_enabled("mm6.intro9.sprites", s_on);
}
void mm6_intro9_register(void)
{
    nes_mod_register_function_entry_plugin("mm6.intro9.show", 0x80C5, on_boss_show);
    nes_mod_register_function_entry_plugin("mm6.intro9.sprites", 0xE1E1, on_sprites);
    nes_mod_register_savestate_hook("mm6.intro9", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.intro9", ss_valid);
}

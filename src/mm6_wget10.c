/* [WGET] Mega Man 10's weapon-get screen as a look of the remix's (mm6_wget.c). MM10's scene 6: $800570E8 begins it, $80057254 a frame,
 * $8005792C where each line comes from. Notes: tools/crossover/wget/WGET_MM10.md.
 *
 * Its frames: the big picture of who plays (sets $55 Mega Man, $56 Proto Man, $57 Bass) comes in from the right, 4 px a frame, to x 128; it
 * changes between its own and the weapon's colours every 7 frames, nine times; 60 frames later the screen goes white for two seconds. Then a grid
 * in perspective, its lines changing colour; two strips come in from the left, closed, YOU GOT A NEW WEAPON! on one and its name on the other, and
 * open 40 px each way like a shutter. In the band between them MM10 lets the small one fire the weapon: here MM6's demo does (user: a demo on
 * every look).
 *
 * The picture comes from w_get.bin (an archive of tiles, maps and colours). Grid, strips and words are NES tiles: no 16 lines of it need more than
 * three colours and black, and MM6's demo sprites draw over them. The big picture has ten colours: painted (mm6_wget_bass.c calls it).
 *
 * The remix's changes: any weapon's name, in the same letters; one of MM10's own has its colours on the big picture, another its two NES colours; a
 * second thing won is typed below the lower strip, as on MM9's. MM10's picture is 224 lines high: 8 lines lower here. */
#include "mm6_wget.h"
#include "mm6_zero.h"
#include "mm6_bass.h"
#include "mm6_char.h"
#include "mm6_enemies9x.h"
#include "mm6_intro9.h"
#include "mm6_lang.h"
#include "mm6_scene9.h"
#include "mm6_select.h"
#include "mm6_versions.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define s_w (*mm6_wget_current())                        /* the weapon (mm6_wget.c keeps it: savestates) */
enum { M_F4 = 0xF4, M_F7 = 0xF7, M_F8 = 0xF8, M_F9 = 0xF9, M_FA = 0xFA, M_FC = 0xFC, M_FD = 0xFD, M_SY = 0x069C, M_SX = 0x069D };
enum { TOP = 8, LINES = 224, MEGA_X = 64, MEGA_Y = 124, WEAPON10 = 58,     /* where the small one stands; TRIPLE BLADE */
       FILE_SIZE = 8400, TILES = 48, MAP = 3632, STEPS = 8216,             /* w_get.bin: its tiles, maps, the grid's and the strips' colours */
       FIG_W = 144, FIG_H = 184, FIG_X = 64, FIG_Y = 88 };                 /* room for the largest, and its middle in there */
enum { T_GLOW = 64, GLOW = 7, T_FLASH = T_GLOW + 9 * GLOW + 60, T_GRID = T_FLASH + 60, T_SLIDE = T_GRID + 121, T_CLOSED = T_SLIDE + 64,
       T_OPEN = T_CLOSED + 21, T_END = T_OPEN + 48, T_END_EXTRA = T_CLOSED + 136 };
#define FNV 0x5F02B7D1u
static struct { uint8_t on, pad; uint16_t t; } S;
static int s_shown = -1, s_sides = -1;                   /* the tick of the picture on the screen, and of its sides (the demo's too); not state */
static uint8_t *s_file;
static uint8_t s_map[LINES][256];                        /* the picture's left half (the right one is black), 0-3; filled once */

static unsigned be16(const uint8_t *p) { return (unsigned)(p[0] << 8 | p[1]); }
static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
void mm6_wget10_load(void)
{
    uint8_t *d = mm6_wii_file(10, FILE_SIZE, FNV, NULL);
    if (!d) { fprintf(stderr, "[wget10] Mega Man 10's w_get.bin was not found, or is changed: its weapon screen is left out\n"); return; }
    free(s_file);
    s_file = d;
    const uint8_t *map = d + MAP + be32(d + MAP) + 8;
    for (int i = 0; i < LINES * 256; ++i) {              /* the file is known: its numbers need no check */
        const int x = i & 255, y = i >> 8;
        const unsigned cell = be16(map + 2 * (y / 8 * 64 + x / 8)), u = cell & 0x10 ? 7 - (x & 7) : x & 7, v = cell & 0x20 ? 7 - (y & 7) : y & 7;
        const int c = d[TILES + (cell >> 6) * 32 + v * 4 + u / 2] >> (u & 1 ? 4 : 0) & 15;
        s_map[y][x] = (uint8_t)(c < 4 ? c : 0);
    }
}
int mm6_wget10_ready(void)
{
    uint32_t n;
    return s_file && mm6_en9x_part(0, MM6_EN9X_SET10 | 0x55u, &n) && mm6_scene9_font_glyph(11);
}

/* ---- grid, strips and words -------------------------------------------------------------------------------- */
enum { LINE_GOT = 56, LINE_NAME = 160, LINE_EXTRA = 184 };
/* which line of the picture line y shows, *x how far it is moved to the left: closed, the strips stand against each other in the middle; open 0-40 */
static int source(int y, int t, int *x)
{
    *x = 0;
    if (y < 0x30 || y > 0xB1) return y;
    if (t < T_OPEN) {
        *x = t < T_SLIDE ? 256 : t < T_CLOSED ? 256 - 4 * (t - T_SLIDE) : 0;
        return y < 0x58 ? 0x2F : y <= 0x70 ? y - 40 : y <= 0x88 ? y + 40 : 0xB0;
    }
    const int o = t - T_OPEN < 40 ? t - T_OPEN : 40;
    if (y <= 0x70) return y > 0x70 - o ? y : y >= 0x58 - o ? y + o - 40 : 0x2F;
    return y < 0x71 + o ? y : y <= 0x89 + o ? y + 40 - o : 0xB0;
}
static const char *second(void)                          /* "AND" and the second thing won; NULL none */
{
    static char b[80];
    if (!s_w.extra_name) return NULL;
    snprintf(b, sizeof b, "%s %s", mm6_tr("AND"), s_w.extra_ja ? s_w.extra_ja : s_w.extra_name);
    return b;
}
static uint8_t s_chr[0x1000], s_nt[0x400], s_page[240][256];   /* the page: the picture with its words */
static void picture(int t)
{
    enum { ALL = 10000 };                                /* (typed long ago) */
    static uint8_t dot[240][256];
    static const uint8_t k_band[15] = {0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0};   /* the colours of each 16 lines: the grid's or the strips' */
    memset(dot, 0, sizeof dot);
    if (t >= T_GRID) {
        memset(s_page, 0, sizeof s_page);
        memcpy(s_page, s_map, sizeof s_map);
        mm6_wget9_line(s_page, mm6_tr("YOU GOT A NEW WEAPON!"), LINE_GOT, 0, ALL, 0);
        mm6_wget9_line(s_page, s_w.ja ? s_w.ja : s_w.name ? s_w.name : "", LINE_NAME, 0, ALL, 0);
        if (second() && t >= T_CLOSED) mm6_wget9_line(s_page, second(), LINE_EXTRA, T_CLOSED, t, 1);
        for (int y = 0; y < LINES; ++y) {
            int x;
            const int from = source(y, t, &x);
            if (x < 256) memcpy(dot[TOP + y], s_page[from] + x, (size_t)(256 - x));
        }
    }
    memset(s_chr, 0, sizeof s_chr);
    mm6_intro9_cut(dot, k_band, s_chr, s_nt);
    for (int i = 0; i < 8; ++i) s_nt[0x3F0 + i] |= 0x0A;  /* a second thing stands on the grid: a row of its colours and white */
}
void mm6_wget10_colours(int t, uint8_t pal[16])          /* the grid's lines change places every 15 frames, in the demo too */
{
    const int who = s_w.who == MM6_CHAR_PROTO ? 1 : s_w.who == MM6_CHAR_BASS ? 2 : 0;
    const uint8_t *grid = s_file + STEPS + be32(s_file + STEPS) + 4 + 8 * (3 * who + t / 15 % 3), *strip = s_file + STEPS + be32(s_file + STEPS + 4) + 4 + 4 * who;
    memset(pal, 0x0F, 16);
    for (int i = 0; i < 3; ++i) pal[1 + i] = mm6_select_mm9_color(be16(grid + 2 * i));
    pal[5] = mm6_select_mm9_color(be16(strip)); pal[6] = mm6_select_mm9_color(be16(strip + 2)); pal[7] = 0x30;
    pal[9] = pal[1]; pal[10] = pal[2]; pal[11] = 0x30;
}

/* [WIDE] What is beside the picture: the grid's lines go on (they meet in its middle, 61.75 px apart at the top and .611 less on each line), the
 * strips reach both edges, the right one in the time before they open. opaque: the view's list of dots that hide a sprite */
static int grid_dot(int x, int y)
{
    const int v = s_map[y][127];
    if (!v || (s_map[y][100] && s_map[y][101])) return v;                              /* (nothing, or a line across) */
    const float apart = 61.75f - .611f * (float)(y < LINES / 2 ? y : LINES - 1 - y), out = x < 128 ? 127.5f - (float)x : (float)x - 127.5f;
    const float n = out / apart;
    const float k = n < 2.6f ? (float)(int)(n + .5f) : 3.25f + 1.25f * (float)(int)((n - 3.25f) / 1.25f + .5f);   /* (MM10's third is further out, and so are ours) */
    const float off = out - k * apart, thick = k > 1.f ? .306f * k : .5f;              /* (the outer ones lie flatter) */
    return off < thick && off > -thick ? v : 0;
}
int mm6_wget10_sides(uint32_t *out, int width, int origin, const uint32_t *bg, uint8_t *opaque)
{
    const int t = s_sides, step = origin > 80 ? (origin + 20) / 21 : 4;
    if (t < T_GRID) return 0;
    for (int y = 0; y < 240; ++y) {
        const int Y = y - TOP, in = Y >= 0 && Y < LINES;
        int x = 0;
        const int from = in ? source(Y, t, &x) : 0, grid = Y < 0x30 || Y > 0xB1;
        for (int X = -origin; X < width - origin; ++X) {
            if (X == 8) X = 256;
            if (X >= width - origin) break;
            const int at = X + x, v = !in ? 0 : grid ? X < 0 || X >= 8 ? grid_dot(X, Y) : s_map[Y][X] :
                                X >= 256 ? (t >= T_CLOSED && X - 256 < step * (t - T_CLOSED + 1) ? s_map[from][0] : 0) :
                                at >= 256 ? 0 : at < 0 ? s_map[from][0] : s_page[from][at];
            uint32_t *const o = &out[y * width + origin + X];
            if (X >= 0 && X < 8 && *o != 0xFF000000u && *o != bg[y * 256 + X]) continue;   /* (the console hides these eight; a sprite stands there) */
            *o = cyc_render_color(grid ? v : 4 + v);
            if (opaque) opaque[y * width + origin + X] = v != 0;
        }
    }
    return 1;
}

/* ---- the big picture ---------------------------------------------------------------------------------------- */
static uint8_t s_figure[FIG_H][FIG_W];                   /* MM10's colours 1-15 */
static int s_figure_who = -1;
static void dot(void *ctx, int x, int y, int c)
{
    (void)ctx;
    if (x >= 0 && x < FIG_W && y >= 0 && y < FIG_H && !s_figure[y][x]) s_figure[y][x] = (uint8_t)c;
}
static unsigned set_of(int who) { return MM6_EN9X_SET10 | (who == MM6_CHAR_PROTO ? 0x56u : who == MM6_CHAR_BASS ? 0x57u : 0x55u); }
static int figure_x(int t) { return t < T_GLOW ? 384 - 4 * t : 128; }
static uint32_t flash(int t)                             /* the whole screen: dark, grey, white, and back; 0 no */
{
    const int f = t - T_FLASH;
    return f < 0 || f >= 152 ? 0 : 0xFF000000u | cyc_render_color_value(f < 8 || f >= 144 ? 0x00 : f < 16 || f >= 136 ? 0x10 : 0x30);
}
static uint32_t nes(int c) { return 0xFF000000u | cyc_render_color_value((uint8_t)((c & 15) >= 13 ? 0x0F : c)); }
/* colour c with the weapon. MM10 has a row of colours for each of its own, in an order of its own ($80306C08); its DLC's only for Mega Man */
static uint32_t armed(int who, int c)
{
    static const uint8_t k_row[11] = {1, 2, 4, 3, 5, 6, 7, 8, 9, 10, 11};
    const int own = s_w.weapon - WEAPON10;
    if (own >= 0 && own < (who == MM6_CHAR_MEGA ? 11 : 8)) return mm6_bass_own_color(set_of(who), 16 * k_row[own] + c);
    enum { KEEP, LIGHT, BODY, SHADE };
    static const uint8_t k_part[3][12] = {{0, LIGHT, BODY, SHADE}, {0, BODY, SHADE, 0, 0, 0, 0, 0, 0, BODY, LIGHT}, {0, BODY, LIGHT, SHADE, 0, BODY, LIGHT}};
    const int part = c < 12 ? k_part[who == MM6_CHAR_PROTO ? 1 : who == MM6_CHAR_BASS ? 2 : 0][c] : KEEP, d = s_w.dark;
    return part == LIGHT ? nes(s_w.light) : part == BODY ? nes(d) : part == SHADE ? nes(d == 0x11 ? 0x02 : d >= 0x10 ? d - 0x10 : 0x0F) : mm6_bass_own_color(set_of(who), c);
}
void mm6_wget10_show(int on)                             /* after the frame: its tiles show one frame later, and so does this; 2: the demo over it */
{
    s_shown = on == 1 && S.on ? (S.t ? S.t - 1 : 0) : -1;
    s_sides = on == 2 ? T_END : s_shown - 1;             /* (the console's picture is one tick behind) */
}
int mm6_wget10_paint(uint32_t *out, int width, int origin)
{
    const int t = s_shown, who = s_w.who;
    if (t < 0 || (t >= T_FLASH && !flash(t))) return 0;
    if (!out) return 1;
    if (flash(t)) { const uint32_t c = flash(t); for (int i = 0; i < width * 240; ++i) out[i] = c; return 1; }
    if (who == MM6_CHAR_ZERO) {                              /* [ZERO] PLAYER SELECT's portrait, on the lower strip's edge */
        int w, h;
        const uint32_t *p = mm6_zero_portrait(&w, &h), to = nes(s_w.dark);
        const int lit = t >= T_GLOW && (t >= T_GLOW + 8 * GLOW || !((t - T_GLOW) / GLOW & 1)), x0 = origin + figure_x(t) + origin * (figure_x(t) - 128) / 256 - 55;
        for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
            uint32_t c = p[y * w + x];
            const unsigned r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255;
            if (!c || x0 + x < 0 || x0 + x >= width) continue;
            if (lit && r > 110 && g < r / 2 && b < r / 2) { const unsigned k = 96 + r * 160 / 255; c = 0xFF000000u | (to >> 16 & 255) * k / 256 << 16 | (to >> 8 & 255) * k / 256 << 8 | (to & 255) * k / 256; }
            out[(TOP + 0xB2 - h + y) * width + x0 + x] = c;
        }
        return 1;
    }
    if (s_figure_who != who) {
        memset(s_figure, 0, sizeof s_figure);
        mm6_bass_plot(set_of(who), 0, FIG_X, FIG_Y, dot, NULL);
        s_figure_who = who;
    }
    uint32_t color[16];
    for (int c = 0; c < 16; ++c) color[c] = t >= T_GLOW && (t >= T_GLOW + 8 * GLOW || !((t - T_GLOW) / GLOW & 1)) ? armed(who, c) : mm6_bass_own_color(set_of(who), c);
    const int left = origin + figure_x(t) + origin * (figure_x(t) - 128) / 256 - FIG_X;   /* [WIDE] he comes from the picture's own edge */
    for (int y = 0; y < FIG_H; ++y)
        for (int x = 0; x < FIG_W; ++x) {
            const int Y = TOP + 128 - FIG_Y + y;
            if (s_figure[y][x] && Y >= 0 && Y < 240 && left + x >= 0 && left + x < width) out[Y * width + left + x] = color[s_figure[y][x]];
        }
    return 1;
}

/* ---- one frame into MM6's shadows --------------------------------------------------------------------------- */
static int end_tick(void) { return second() ? T_END_EXTRA : T_END; }
static void present(int t)
{
    uint8_t pal[16];
    picture(t);
    for (unsigned a = 0; a < sizeof s_chr; ++a) cyc_mod_chr_poke((uint16_t)a, s_chr[a]);
    cyc_mod_ciram_upload(0, s_nt, sizeof s_nt);
    for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
    mm6_wget10_colours(t, pal);
    for (int i = 0; i < 16; ++i) { W(0x0360 + i, pal[i]); W(0x0370 + i, 0x0F); }   /* (the sprites' too: $0370 is the background again, and MM6's hidden screen flashes it) */
    W(0x46, 1);
    W(0x48, 0);
    W(M_F7, 0); W(M_F9, 0); W(M_SX, 0); W(M_SY, 0); W(M_F4, 0); W(M_F8, 0); W(M_FA, 0);
    W(M_FC, 0x88);                                       /* NMI, BG $0000, sprites $1000, 8x8 */
    W(M_FD, 0x1E);
}

/* ---- the look's interface (mm6_wget.h) ---------------------------------------------------------------------- */
int mm6_wget10_begin(const MM6Wget *w)
{
    (void)w;
    memset(&S, 0, sizeof S);
    if (cyc_mod_isolated() || !mm6_wget10_ready()) return 0;
    S.on = 1;
    return 1;
}
int mm6_wget10_frame(void)
{
    if (!S.on) return 1;
    if (cyc_mod_isolated()) return 0;
    const int last = end_tick() - 1;
    present(S.t < last ? S.t : last);                    /* (held on its last picture if MM6 is not there yet) */
    if (S.t >= last) return 1;
    ++S.t;
    return 0;
}
void mm6_wget10_backdrop(MM6WgetBackdrop *b)
{
    picture(end_tick() - 1);
    memcpy(b->chr, s_chr, sizeof b->chr);
    memcpy(b->nt, s_nt, sizeof b->nt);
    mm6_wget10_colours(end_tick() - 1, b->pal);
    b->dx = MEGA_X - 0xA0;                               /* MM6's Mega Man (x $A0, his feet at $7F) where MM10's stands */
    b->dy = MEGA_Y + TOP - 0x7F;
}
void mm6_wget10_end(void) { memset(&S, 0, sizeof S); }

/* ---- savestate ---------------------------------------------------------------------------------------------- */
static const uint8_t TAG = 0xA1;
static int ss_get(uint8_t *out, int cap)
{
    if (!S.on) return 0;
    if (cap < 4) return -1;
    out[0] = TAG; out[1] = 0; out[2] = (uint8_t)S.t; out[3] = (uint8_t)(S.t >> 8);
    return 4;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (s_file && in && len == 4 && in[0] == TAG && (in[2] | in[3] << 8) < T_END_EXTRA); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    S.on = len != 0; S.t = (uint16_t)(len ? in[2] | in[3] << 8 : 0);
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_wget10)
{
    nes_mod_register_savestate_hook("mm6.wget10", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wget10", ss_valid);
}

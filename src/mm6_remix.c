/* [INTRO] The remix's own intro, in place of MM6's ("IN THE YEAR 20XX": the first annual Robot Tournament): Dr. Wily,
 * beaten game after game with eight robots at a time, switches on all of them at once.
 *
 *   A  stars: the years of building and losing; the saucers of MM1, MM3, MM4 and MM5 flee, each with its game's sounds
 *   B  Dr. Wily in MM4's open saucer has his idea, letter by letter
 *   C  a dark hall: every Robot Master as a shape with lit eyes; MM3's title theme's eight big hits light the games' rows
 *   D  the roll call, one bar of the theme (88 frames) a game: its eight (six) masters in their own intro poses
 *   E  the whole army before MM3's skull castle
 *   F  MM2's rooftop, Mega Man, and MM6's title moon where the title has it; he beams up, white, the NES REMIX title
 *
 * MM7's, MM9's and MM10's masters join in where their files are, and with MM10's downloads its special stages' three bosses, on a card of
 * their own. Everything on screen is a function of the tick t alone,
 * painted straight into the compositor's picture (the whole width: stars and rows go on past MM6's 256 pixels), with
 * the players' own ROMs' graphics (mm6_intro.c, mm6_scene3.c, mm6_title2.c, mm6_scene9.c, mm6_remix_data.h) in NES
 * colours; fades step NES colour rows. MM6's title waits underneath.
 * START or A ends it at any time; the title left alone for 22 s plays it again. Notes and timings: tools/crossover/title/REMIX_INTRO.md.
 * State: savestate record "mm6.remix". QA: MM6_REMIX_AT=N starts at tick N. */
#include "mm6_remix.h"
#include "mm6_lang.h"
#include "mm6_remix_data.h"
#include "mm6_crossover.h"
#include "mm6_crossover5.h"
#include "mm6_enemies9x.h"
#include "mm6_intro.h"
#include "mm6_intro7.h"
#include "mm6_music.h"
#include "mm6_music10.h"
#include "mm6_music7.h"
#include "mm6_music9.h"
#include "mm6_scene3.h"
#include "mm6_scene9_int.h"
#include "mm6_shop.h"
#include "mm6_title2.h"
#include "mm6_title_part.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void mm6_view_overlay_remix(int on);                                 /* mm6_view.c */

/* ---- the clock ------------------------------------------------------------------------------------------------
 * MM3's title theme starts at SONG; its marks, in frames from there: the drums build from 1442, eight big hits
 * (k_hit), the theme proper from 1823 in bars of 88 frames */
enum { SONG = 2, BAR = 88, T_B = 822, T_C = SONG + 1444, T_D = SONG + 1823, E_BARS = 4, F_LEN = 264, FLASH = 16 };
static const uint16_t k_hit[8] = {1650, 1673, 1696, 1719, 1736, 1754, 1771, 1788};

static struct { uint8_t version, on, prev, pad; uint16_t t, idle; } S;   /* prev: the buttons held last frame; idle: frames without one on the title */
enum { SS_VERSION = 1, IDLE = 1330 };                                    /* (MM6 plays its own intro again after about as long) */

/* ---- the cast -------------------------------------------------------------------------------------------------- */
enum { CARDS = 10, MOST = 11, THREE = 8 };                               /* THREE: MM10's masters 8-10, Enker, Punk and Ballade */
typedef struct { uint8_t game, count, dark, mid, light; const char *title, *line; const char *name[8]; uint8_t from; } Game;   /* from: his first master */
static const Game k_game[CARDS] = {
    {1, 6, 0x01, 0x11, 0x21, "MEGA MAN", "LIGHT'S FIRST SIX", {"CUT", "ICE", "BOMB", "FIRE", "ELEC", "GUTS"}},
    {2, 8, 0x0C, 0x1C, 0x2C, "MEGA MAN 2", "WILY'S OWN EIGHT", {"HEAT", "AIR", "WOOD", "BUBBLE", "QUICK", "FLASH", "METAL", "CRASH"}},
    {3, 8, 0x05, 0x15, 0x25, "MEGA MAN 3", "THE EIGHT FROM THE MINES", {"NEEDLE", "MAGNET", "GEMINI", "HARD", "TOP", "SNAKE", "SPARK", "SHADOW"}},
    {4, 8, 0x08, 0x18, 0x28, "MEGA MAN 4", "DR. COSSACK'S EIGHT", {"BRIGHT", "TOAD", "DRILL", "PHARAOH", "RING", "DUST", "DIVE", "SKULL"}},
    {5, 8, 0x04, 0x14, 0x24, "MEGA MAN 5", "THE EIGHT WHO FRAMED PROTO MAN", {"GRAVITY", "WAVE", "STONE", "GYRO", "STAR", "CHARGE", "NAPALM", "CRYSTAL"}},
    {6, 8, 0x06, 0x16, 0x26, "MEGA MAN 6", "MR. X'S TOURNAMENT EIGHT", {"BLIZZARD", "WIND", "PLANT", "FLAME", "YAMATO", "TOMAHAWK", "KNIGHT", "CENTAUR"}},
    {7, 8, 0x07, 0x17, 0x27, "MEGA MAN 7", "THE JAILBREAK EIGHT", {"BURST", "SPRING", "FREEZE", "SLASH", "CLOUD", "JUNK", "TURBO", "SHADE"}},
    {9, 8, 0x0A, 0x1A, 0x2A, "MEGA MAN 9", "THE SCRAPYARD EIGHT", {"MAGMA", "HORNET", "GALAXY", "TORNADO", "JEWEL", "SPLASH", "PLUG", "CONCRETE"}},
    {10, 8, 0x03, 0x13, 0x23, "MEGA MAN 10", "THE ROBOENZA EIGHT", {"BLADE", "PUMP", "CHILL", "COMMANDO", "SHEEP", "STRIKE", "NITRO", "SOLAR"}},
    {10, 3, 0x0B, 0x1B, 0x2B, "MEGA MAN 10", "THE MEGA MAN KILLERS", {"ENKER", "PUNK", "BALLADE"}, THREE}};
static const uint8_t k_nine[8][2] = {{0x37, 1}, {0x4A, 7}, {0x3F, 12}, {0x3B, 6}, {0x44, 1}, {0x3A, 8}, {0x3D, 4}, {0x40, 6}};   /* MM9's sets and poses (mm6_intro9.c) */
static const uint8_t k_three[3][2] = {{0x63, 5}, {0x61, 5}, {0x64, 4}};   /* theirs, as they come in (mm6_b10_enker.h, _punk.h, _ballade.h) */

static int first_of(int game) { return mm6x_game_first(game); }
static unsigned set_of(int game, int i) { return game == 9 ? k_nine[i][0] : MM6_EN9X_SET10 | (i >= THREE ? k_three[i - THREE][0] : 0x4Cu + (unsigned)i); }
static int pose_of(int game, int i) { return game == 9 ? k_nine[i][1] : i >= THREE ? k_three[i - THREE][1] : 3; }
/* the cards there, in order; returns the count (6-10) */
static int cast(const Game *out[CARDS])
{
    int n = 0;
    for (int g = 0; g < CARDS; ++g) {
        const int from = k_game[g].from;
        uint32_t len;
        int there = 1;
        for (int i = 0; k_game[g].game == 7 && i < k_game[g].count; ++i) there &= mm6_intro7_ready(i);
        if (k_game[g].game > 7 && (!mm6_en9x_part(0, set_of(k_game[g].game, from), &len) || !mm6_en9x_part(1, set_of(k_game[g].game, from), &len))) continue;
        for (int i = 0; from && i < k_game[g].count; ++i) there &= mm6_crossover_stage_ready(MM6X_SPEC10_FIRST + i) != 0;
        if (!there) continue;
        out[n++] = &k_game[g];
    }
    return n;
}
static int cards(void) { const Game *g[CARDS]; return cast(g); }
static int t_e(void) { return T_D + BAR * cards(); }
static int t_f(void) { return t_e() + BAR * E_BARS; }
static int t_end(void) { return t_f() + F_LEN; }

/* ---- drawing: x counts from MM6's own left edge ---------------------------------------------------------------- */
static uint32_t *O;                                                  /* the picture being painted (paint only, not state) */
static int OW, OX, LV, SOLID;                                        /* LV: fade steps, 4 black .. -4 white; SOLID: one NES colour for every dot, or -1 */

static uint8_t faded(uint8_t c)
{
    if ((c & 0x0F) >= 0x0D) c = 0x0F;
    if (LV > 0) return c == 0x0F || c < LV * 0x10 ? 0x0F : (uint8_t)(c - LV * 0x10);
    if (LV < 0) {
        if (c == 0x0F) return LV == -1 ? 0x00 : LV == -2 ? 0x10 : 0x30;
        return c - LV * 0x10 > 0x3F ? 0x30 : (uint8_t)(c - LV * 0x10);
    }
    return c;
}
static uint32_t nes(uint8_t c) { return cyc_render_color_value(faded(c)) | 0xFF000000u; }
static void put(int x, int y, uint32_t c) { x += OX; if (x >= 0 && x < OW && y >= 0 && y < 240) O[y * OW + x] = c; }
static void rect(int x0, int y0, int x1, int y1, uint8_t c)
{
    const uint32_t v = nes(c);
    x0 += OX; x1 += OX;
    if (x0 < 0) x0 = 0;
    if (x1 > OW) x1 = OW;
    if (y0 < 0) y0 = 0;
    if (y1 > 240) y1 = 240;
    for (int y = y0; y < y1; ++y) for (int x = x0; x < x1; ++x) O[y * OW + x] = v;
}
static void fill(uint8_t c) { rect(-OX, 0, OW - OX, 240, c); }
static int left(void) { return -OX; }
static int right(void) { return OW - OX; }
static void tile(const uint8_t *p, int x, int y, uint8_t flags, const uint8_t pal[4], int opaque)
{
    uint32_t c[4];
    for (int i = 0; i < 4; ++i) c[i] = nes(SOLID >= 0 ? (uint8_t)SOLID : pal[i]);
    for (int b = 0; b < 64; ++b) {
        const int u = b & 7, v = b >> 3, k = (p[v] >> (7 - u) & 1) | (p[8 + v] >> (7 - u) & 1) << 1;
        if (k || opaque) put(x + (flags & 0x40 ? 7 - u : u), y + (flags & 0x80 ? 7 - v : v), c[k]);
    }
}
/* MM6's own letters (its text tiles, file $21010) */
static const uint8_t *glyph(char c)
{
    static const char k_mark[] = ".- ?!  ':,";                       /* from $25 */
    size_t n = 0;
    const uint8_t *prg = cyc_mod_prg_data(&n);
    int t = 0;
    if (c >= '0' && c <= '9') t = 0x01 + c - '0';
    else if (c >= 'A' && c <= 'Z') t = 0x0B + c - 'A';
    else if (c > ' ') { const char *m = strchr(k_mark, c); t = m ? 0x25 + (int)(m - k_mark) : 0; }
    return t && prg && n > 0x21000u + 0x400u ? prg + 0x21000u + (unsigned)t * 16u : NULL;
}
/* s in the language in use (mm6_lang.c), n letters of it; the voicing marks of the Japanese ones in the lines above */
static void letters(const char *s, int n, int x, int y, uint8_t color, int outline)
{
    const uint8_t black[4] = {0x0F, 0x0F, 0x0F, 0x0F}, pal[4] = {0x0F, color, color, color};
    for (int pass = outline ? 0 : 1; pass < 2; ++pass) {
        const char *p = s;
        for (int i = 0; i < n; ++i) {
            uint8_t dots[2][16] = {{0}};
            const int c = mm6_lang_dots(&p, dots[0], dots[1]);
            if (!c) break;
            for (int k = 0; k < 2; ++k) {
                const uint8_t *g = c < 128 ? k ? NULL : glyph((char)c) : dots[k];
                const int up = y - 8 * k + (k ? 1 : 0);
                if (!g) continue;
                if (pass) tile(g, x + 8 * i, up, 0, pal, 0);
                else for (int d = 0; d < 9; ++d) if (d != 4) tile(g, x + 8 * i + d % 3 - 1, up + d / 3 - 1, 0, black, 0);
            }
        }
    }
}
static int half(const char *s) { return 4 * mm6_lang_cells(s, 0); }  /* (its width) */
static void centred(const char *s, int y, uint8_t color, int outline) { s = mm6_tr(s); letters(s, 99, 128 - half(s), y, color, outline); }
/* a line that fades in at t0 and out before t1 */
static void line(const char *s, int y, int t, int t0, int t1)
{
    const int keep = LV, in = (t - t0) / 6, out = (t1 - 1 - t) / 6;
    if (t < t0 || t >= t1) return;
    LV = in < 4 ? 4 - in : out < 4 ? 4 - out : keep;
    if (LV < 4) centred(s, y, 0x30, 1);
    LV = keep;
}

/* ---- the figures */
static const uint8_t *rom_of(int game)
{
    size_t n = 0;
    return game == 1 ? mm6_crossover_mm1() : game == 2 ? mm6_crossover_mm2() : game == 3 ? mm6_crossover_mm3() : game == 4 ? mm6_crossover_mm4() :
           game == 5 ? mm6_crossover_mm5() : cyc_mod_prg_data(&n);
}
/* a figure of mm6_remix_data.h, `tick` frames into its pose */
static void figure(int f, int tick, int x, int y, int flip)
{
    const RemixFigure *r = &k_remix_figures[f];
    const uint8_t *rom = rom_of(r->game);
    unsigned i = 0;
    if (!rom) return;
    for (; i + 1u < r->frames; ++i) {
        const int d = i ? k_remix_frames[r->frame + i].ticks : 8;    /* (the first: the wait for his drop-in) */
        if (tick < d) break;
        tick -= d;
    }
    const RemixFrame *a = &k_remix_frames[r->frame + i];
    for (int s = a->sprites - 1; s >= 0; --s) {                      /* the first is in front */
        const RemixSprite *p = &k_remix_sprites[a->sprite + s];
        tile(rom + p->tile - 16, x + (flip ? -p->x - 8 : p->x), y + p->y, (uint8_t)(p->flags ^ (flip ? 0x40 : 0)), r->pal[p->flags & 3], 0);
    }
}
static int s_dx, s_dy;                                               /* where the MM9 / MM10 dots go */
static uint32_t shade(uint32_t c)                                    /* the fade for their colours */
{
    if (SOLID >= 0) return nes((uint8_t)SOLID);
    if (!LV) return c;
    uint32_t r = 0xFF;
    for (int s = 16; s >= 0; s -= 8) { const int v = (int)(c >> s & 255); r = r << 8 | (uint32_t)(LV > 0 ? v * (4 - LV) / 4 : v + (255 - v) * -LV / 4); }
    return r;
}
static void dot(int x, int y, uint32_t c) { put(s_dx + x, s_dy + y, shade(c)); }
static int s_x0, s_x1, s_y1;                                         /* the measured picture */
static void measure(int x, int y, uint32_t c) { (void)c; if (x < s_x0) s_x0 = x; if (x > s_x1) s_x1 = x; if (y > s_y1) s_y1 = y; }

static void dot7(int x, int y, uint8_t c) { put(s_dx + x, s_dy + y, nes(SOLID >= 0 ? (uint8_t)SOLID : c)); }   /* MM7's: NES colours */
static void measure7(int x, int y, uint8_t c) { measure(x, y, c); }

static int pose_parts(int game, int i, int tick, Mm6PosePart out[64], uint8_t pal[4][4]) { return mm6_intro_pose(first_of(game) + i, tick, out, pal); }
/* the line under a master's feet, and his middle, from his pose's origin: measured once (the ROMs do not change) */
static const int8_t *foot(int game, int i)
{
    static int8_t s_foot[11][MOST][2];
    static uint8_t s_known[11][MOST];
    int8_t *f = s_foot[game][i];
    if (s_known[game][i]) return f;
    s_x0 = 999; s_x1 = -999; s_y1 = -999;
    if (game <= 5) {
        Mm6PosePart p[64];
        uint8_t pal[4][4];
        for (int n = pose_parts(game, i, 0, p, pal) - 1; n >= 0; --n)
            for (int b = 0; b < 64; ++b) if ((p[n].tile[b >> 3] | p[n].tile[8 + (b >> 3)]) >> (7 - (b & 7)) & 1) measure(0, p[n].y + (p[n].flags & 0x80 ? 7 - (b >> 3) : b >> 3), 0);
    } else if (game == 6) {
        const RemixFrame *a = &k_remix_frames[k_remix_figures[R6_BLIZZARD + i].frame];
        for (int n = 0; n < a->sprites; ++n) {
            const RemixSprite *p = &k_remix_sprites[a->sprite + n];
            const uint8_t *q = rom_of(6) + p->tile - 16;
            for (int b = 0; b < 64; ++b) if ((q[b >> 3] | q[8 + (b >> 3)]) >> (7 - (b & 7)) & 1) measure(0, p->y + (p->flags & 0x80 ? 7 - (b >> 3) : b >> 3), 0);
        }
    } else if (game == 7) mm6_intro7_pose(i, 0, measure7);
    else mm6_s9_sprite_dots(set_of(game, i), pose_of(game, i), 0, measure);
    if (s_y1 == -999) return f;
    f[0] = (int8_t)((s_x0 + s_x1 + 1) / 2);
    f[1] = (int8_t)(s_y1 + 1);
    s_known[game][i] = 1;
    return f;
}
/* master i of a game, `tick` frames into his intro pose, his feet at x, y */
static void master(int game, int i, int tick, int x, int y)
{
    const int8_t *f = foot(game, i);
    x -= f[0]; y -= f[1];
    if (tick < 0) tick = 0;
    if (game <= 5) {
        Mm6PosePart p[64];
        uint8_t pal[4][4];
        for (int n = pose_parts(game, i, tick, p, pal) - 1; n >= 0; --n) tile(p[n].tile, x + p[n].x, y + p[n].y, p[n].flags, pal[p[n].flags & 3], 0);
    } else if (game == 6) figure(R6_BLIZZARD + i, tick, x, y, 0);
    else if (game == 7) { s_dx = x; s_dy = y; mm6_intro7_pose(i, tick, dot7); }
    else { s_dx = x; s_dy = y; mm6_s9_sprite_dots(set_of(game, i), pose_of(game, i), tick, dot); }
}

/* ---- odds and ends */
static unsigned mix(unsigned v) { v = (v ^ 61) ^ v >> 16; v *= 9; v ^= v >> 4; v *= 0x27D4EB2Du; return v ^ v >> 15; }
static double ease(int t, int n) { const double u = t <= 0 ? 0 : t >= n ? 1 : (double)t / n; return 1 - (1 - u) * (1 - u) * (1 - u); }
static int wave(int t, int period, int size) { return (int)lround(sin(6.2831853 * t / period) * size); }
/* three depths of stars drifting left, over any width */
static void stars(int t, int fast, int y1)
{
    static const uint8_t color[3] = {0x30, 0x21, 0x00};
    for (unsigned i = 0; i < 210; ++i) {
        const unsigned h = mix(i + 1), d = i % 3, step = (unsigned)t * (unsigned)fast * (d == 0 ? 6 : d == 1 ? 3 : 1);
        const int x = (int)(((h & 1023) * 16 - step) >> 4 & 1023) - 384 + 128 - 128, y = (int)(h >> 12) % 236 + 2;
        if (y >= y1 || ((unsigned)t / 6 + i) % 23 == 0) continue;
        rect(x, y, x + (d == 0 && !(i % 9) ? 2 : 1), y + 1, color[d]);
    }
}
/* a round puff: smoke grey, or fire while it is young */
static void puff(int x, int y, int r, uint8_t rim, uint8_t core)
{
    const uint32_t a = nes(rim), b = nes(core);
    for (int v = -r; v <= r; ++v) for (int u = -r; u <= r; ++u) {
        const int q = u * u + v * v;
        if (q <= r * r + r / 2) put(x + u, y + v, q > (r - 2) * (r - 2) ? a : b);
    }
}

/* ---- A: the years ------------------------------------------------------------------------------------------------ */
enum { FLEE = 500, FLEE_GAP = 72, FLEE_LEN = 104 };
static const struct { uint8_t game, figure, y; } k_flee[4] = {{1, RF_SAUCER1, 150}, {3, RF_SAUCER3, 196}, {4, RF_SAUCER4, 140}, {5, RF_SAUCER5, 184}};
static const uint8_t k_boom[7] = {0, 0x12, 0x2B, 0x32, 0x28, 0x2C, 0}, k_beam[7] = {0, 0x20, 0x30, 0x34, 0x33, 0x2D, 0};   /* explosion and beam-in of MM1-MM5 (mm6_music.c) */
static int flee_x(int t) { return left() - 40 + (OW + 80) * t / FLEE_LEN; }
static int flee_y(int i, int t) { return k_flee[i].y + wave(t, 46, 9) - t / 6; }
static void scene_a(int t)
{
    LV = t < 16 ? 4 - t / 4 : t > T_B - 17 ? 4 - (T_B - 1 - t) / 4 : 0;
    fill(0x0F);
    stars(t, 3, 240);
    line("IN THE YEAR 20XX...", 112, t, 24, 200);
    if (t >= 222 && t < 482) {                                       /* the proud one: in, a look around, off */
        const int u = t - 222, x = u < 60 ? left() - 40 + (int)((168 - left()) * ease(u, 60)) : u < 214 ? 128 : 128 + (u - 214) * (u - 214) / 6;
        figure(RF_SAUCER1, 0, x, 158 + wave(u, 64, 5) - (u > 214 ? (u - 214) * 2 : 0), 0);
    }
    for (int i = 0; i < 4; ++i) {                                    /* the beaten ones */
        const int u = t - FLEE - i * FLEE_GAP;
        if (u < 0 || u >= FLEE_LEN + 40) continue;
        for (int j = 9; j >= 1; --j) {                               /* the smoke stays where it was let go */
            const int v = u / 4 * 4 - 4 * j, age = u - v;
            if (v < 0 || v >= FLEE_LEN) continue;
            puff(flee_x(v) - 8, flee_y(i, v) - 14 - age / 5, age < 10 ? 6 : age < 22 ? 5 : age < 30 ? 3 : 2, age < 8 ? 0x16 : age < 16 ? 0x00 : 0x0F, age < 8 ? 0x38 : age < 16 ? 0x10 : 0x00);
        }
        if (u < FLEE_LEN) {
            figure(k_flee[i].figure, 0, flee_x(u) + (u >> 1 & 1), flee_y(i, u) + (u >> 1 & 1), 1);
            for (int h = 0; h < 2; ++h) {                            /* the two hits its sounds are for */
                const int a = u - (h ? 50 : 14);
                if (a >= 0 && a < 16) puff(flee_x(u) + (h ? 10 : -8), flee_y(i, u) - (h ? 12 : 20), 3 + (a < 8 ? a : 16 - a), a & 2 ? 0x30 : 0x16, a & 2 ? 0x38 : 0x27);
            }
        }
    }
    line("TIME AND TIME AGAIN,", 56, t, 215, 470);
    line("DR. WILY BUILT A ROBOT ARMY.", 72, t, 239, 470);
    line("AND TIME AND TIME AGAIN,", 56, t, 486, T_B - 14);
    line("MEGA MAN TOOK IT APART.", 72, t, 510, T_B - 14);
}

/* ---- B: the idea --------------------------------------------------------------------------------------------------- */
enum { TYPE = 3, OPEN = 14, DOME = 544, AWAY = 572, LID = 30, LIFT = 9 };   /* LID: the dome shut on the saucer, LIFT: up, from its place in the data */
static const struct { uint16_t at, until; const char *s; } k_say[4] = {
    {30, 168, "EIGHT ROBOTS AT A TIME..."}, {180, 316, "WHY IS IT ALWAYS EIGHT?"}, {330, 424, "THIS TIME..."}, {436, 572, "...I SWITCH THEM ALL ON!"}};
static void scene_b(int u)
{
    const int y = 132 + wave(u, 80, 4) - (u > AWAY ? (u - AWAY) * (u - AWAY) / 3 : 0), len = T_C - T_B;
    LV = u < 16 ? 4 - u / 4 : u > len - 17 ? 4 - (len - 1 - u) / 4 : u >= 436 && u < 444 ? -(4 - (u - 436) / 2) : 0;
    fill(0x0F);
    stars(u + T_B, 1, 240);
    const int lid = u < OPEN ? LID : u < OPEN + LID - LIFT ? LID - (u - OPEN) : u < DOME ? LIFT : LIFT + (u - DOME) * 2;
    if (lid < LID) { figure(RF_WILY4, 0, 128, y, 0); figure(RF_DOME4, 0, 128, y + lid, 0); }
    else figure(RF_SAUCER4, 0, 128, y, 0);
    for (int i = 0; i < 4; ++i)
        if (u >= k_say[i].at && u < k_say[i].until) letters(mm6_tr(k_say[i].s), (u - k_say[i].at) / TYPE + 1, 128 - half(mm6_tr(k_say[i].s)), 176, 0x30, 1);
}

/* ---- C: the hall ----------------------------------------------------------------------------------------------------- */
static int hit_of(const Game *g, int r) { r -= g->from != 0; return r < 7 ? r : 7; }   /* the hit that lights row r: the three come with their game's eight; nine games, eight hits: the last is for two */
static void scene_c(int t)
{
    const Game *g[CARDS];
    const int n = cast(g), v = t - T_C, dy = n > 9 ? 18 : n > 8 ? 20 : n > 6 ? 23 : 29, back = 232 - dy * (n - 1), rise = (int)(56 * (1 - ease(v, 200)));
    int s = (OW - 24) / 8, all = 0;
    if (s > 46) s = 46;
    LV = v < 24 ? 4 - v / 6 : t >= T_D - 12 ? -((t - T_D + 12) / 3 + 1) : 0;
    for (int h = hit_of(g[n - 1], n - 1) + 1; h < 8; ++h) if (t - SONG >= k_hit[h] && t - SONG < k_hit[h] + 5) all = 1;         /* (hits without a game: everyone) */
    fill(0x0F);
    for (int x = -13 * 32; x < 21 * 32; x += 32) {                   /* the hall: ribs and lamps */
        rect(x + 15, 0, x + 17, 240, 0x0C);
        rect(x + 13, 26, x + 19, 30, t - SONG >= k_hit[0] ? 0x21 : 0x0C);
    }
    for (int r = 0; r < n; ++r) {
        const int hit = t - SONG - k_hit[hit_of(g[r], r)], y = back + r * dy + rise;
        const int lit = hit >= 0;
        SOLID = !lit ? 0x0F : hit < 5 || all ? 0x30 : -1;             /* a shape, a flash, himself */
        for (int pass = 0; pass < 2; ++pass)                         /* the edge (a rim of light round a shape), then the row */
            for (int i = 0; i < g[r]->count; ++i) {
                const int x = 128 + (int)((i - (g[r]->count - 1) / 2.0) * s * (g[r]->count < 8 ? 1.25 : 1)) + (r & 1 ? s / 4 : -s / 4), tick = lit ? hit : 0;
                if (!pass) {
                    const int keep = SOLID;
                    SOLID = lit ? 0x0F : r & 1 ? 0x0C : 0x01;
                    master(g[r]->game, g[r]->from + i, tick, x - 1, y); master(g[r]->game, g[r]->from + i, tick, x + 1, y); master(g[r]->game, g[r]->from + i, tick, x, y - 1);
                    SOLID = keep;
                } else {
                    master(g[r]->game, g[r]->from + i, tick, x, y);
                    const unsigned at = 30 + mix((unsigned)(r * 8 + i + 77)) % 150;
                    if (!lit && v >= (int)at) {                      /* they wake up: eyes in the dark */
                        const uint8_t c = v < (int)at + 4 ? 0x30 : (v + (int)at) % 97 < 4 ? 0x0F : 0x28;
                        rect(x - 5, y - 21, x - 2, y - 19, c); rect(x + 2, y - 21, x + 5, y - 19, c);
                    }
                }
            }
    }
    SOLID = -1;
}

/* ---- D: the roll call -------------------------------------------------------------------------------------------------- */
static void scene_d(int n, int b)
{
    const Game *all[CARDS], *g = (cast(all), all[n]);
    const int way = n & 1 ? -1 : 1;
    LV = b < 6 ? -(4 - b * 2 / 3) : 0;
    fill(g->dark);
    for (unsigned i = 0; i < 64; ++i) {                              /* the wind of it */
        const unsigned h = mix(i + 1000u * (unsigned)n + 5);
        const int y = 38 + (int)(h % 164), len = 40 + (int)(h >> 8 & 127), speed = 7 + (int)(h >> 16 & 7), span = OW + 200;
        const int x = (int)((h >> 3) + (unsigned)(b * speed)) % span;
        const int p = way > 0 ? left() - 170 + x : right() + 170 - x - len;
        rect(p, y, p + len, y + 1 + (int)(h >> 20 & 1), i % 4 ? g->mid : g->light);
    }
    rect(left(), 0, right(), 34, 0x0F); rect(left(), 34, right(), 36, g->light);
    rect(left(), 204, right(), 206, g->light); rect(left(), 206, right(), 240, 0x0F);
    const int ranks = g->count > 4 ? 2 : 1, per = g->count / ranks, room = (OW - 256) / 6, gap = (per == 4 ? 62 : 76) + (room > 30 ? 30 : room);
    for (int i = 0; i < g->count; ++i) {
        const int rank = i / per, dir = rank ? -way : way;
        const int in = (int)((right() - 128 + 140) * (1 - ease(b - 1, 16))), out = b > BAR - 9 ? (b - BAR + 9) * (b - BAR + 9) * 4 : 0;
        const int x = 128 + (int)((i % per - (per - 1) / 2.0) * gap) - dir * in + dir * out, y = ranks == 1 ? 143 : rank ? 182 : 104;
        for (int e = 0; e < 4; ++e) { SOLID = 0x0F; master(g->game, g->from + i, b - 12, x + (e == 0) - (e == 1), y + (e == 2) - (e == 3)); }
        SOLID = -1;
        master(g->game, g->from + i, b - 12, x, y);
        letters(mm6_robot(g->name[i]), 9, x - half(mm6_robot(g->name[i])), y + 6, 0x30, 1);
    }
    centred(g->title, 16, g->light, 0);
    centred(g->line, 216, 0x30, 0);
}

/* ---- E: the army --------------------------------------------------------------------------------------------------------- */
static void picture(const uint8_t *chr, const uint8_t *nt, const uint8_t *pal, int mirror, int r0, int r1)
{
    for (int r = r0; r < r1; ++r) for (int c = 0; c < 32; ++c) {
        const int a = nt[0x3C0 + r / 4 * 8 + c / 4] >> ((r & 2) * 2 + (c & 2)) & 3;
        const uint8_t p[4] = {pal[0], pal[a * 4 + 1], pal[a * 4 + 2], pal[a * 4 + 3]};
        tile(chr + nt[r * 32 + c] * 16, mirror ? 248 - c * 8 : c * 8, r * 8, mirror ? 0x40 : 0, p, 1);
    }
}
static void scene_e(int b)
{
    static uint8_t chr[0x2000], nt[0x400], pal[32], oam[40];
    static int known;
    const Game *g[CARDS];
    const int n = cast(g);
    const int len = BAR * E_BARS, fade = b < 8 ? -(4 - b / 2) : b > len - 13 ? 4 - (len - 1 - b) / 3 : 0;
    LV = fade;
    if (!known) known = mm6_scene3_castle_screen(chr, nt, pal, oam);
    fill(0x0F);
    if (OW > 256) stars(400, 0, 200);
    if (known) picture(chr, nt, pal, 0, 0, 30);
    if (known) for (int i = 9; i >= 0; --i) tile(chr + 0x1000 + oam[i * 4 + 1] * 16, oam[i * 4 + 3], oam[i * 4] + 1, oam[i * 4 + 2], pal + 16 + 4 * (oam[i * 4 + 2] & 3), 0);
    if (b >= 100) figure(RF_WILY4, 0, 40 - (int)((40 - left() + 40) * (1 - ease(b - 100, 50))), 96 + wave(b, 80, 4), 0);
    /* everyone, row behind row, hopping on the theme's beat; the front row comes first */
    int who = 0, total = 0;
    struct { uint8_t game, i; } all[CARDS * 8];
    for (int i = 0; i < 8; ++i) for (int k = 0; k < n; ++k) {
        const int j = g[k]->from ? i - (8 - g[k]->count) : i;        /* (the three: in the front rows) */
        if (j >= 0 && j < g[k]->count) { all[total].game = g[k]->game; all[total++].i = (uint8_t)(g[k]->from + j); }
    }
    const int rows = 4, per = (total + rows - 1) / rows;
    for (int r = 0; r < rows; ++r) {
        const int count = r < rows - 1 ? per : total - who;
        const double s = (OW - 20.0) / count;
        LV = fade > 1 - r ? fade : fade < 0 ? fade : r == 0 ? 1 : 0;
        for (int i = 0; i < count; ++i, ++who) {
            const int beat = (b + ((r + i) & 1) * 11) % 22, hop = beat < 8 ? (beat < 4 ? beat : 8 - beat) : 0;
            const int x = left() + 10 + (int)((i + 0.5 + (r & 1 ? 0.25 : -0.25)) * s), y = 189 + r * 16 - hop + (int)(90 * (1 - ease(b - 10 - 22 * (rows - 1 - r), 20)));
            SOLID = 0x0F;
            master(all[who].game, all[who].i, 0, x - 1, y); master(all[who].game, all[who].i, 0, x + 1, y); master(all[who].game, all[who].i, 0, x, y - 1);
            SOLID = -1;
            master(all[who].game, all[who].i, b - 60, x, y);
        }
    }
    LV = fade;
    char s[32];
    snprintf(s, sizeof s, mm6_tr("%d ROBOT MASTERS."), total);
    line(s, 9, b, BAR, len - 12);
    line("ONE ARMY.", 21, b, 2 * BAR, len - 12);
}

/* ---- F: one blue robot ----------------------------------------------------------------------------------------------------- */
enum { F_BEAM = 176, F_UP = F_BEAM + 52 };
static void scene_f(int b)
{
    static uint8_t chr[0x2000], nt[0x400], pal[32];
    static int known;
    LV = b < 20 ? 4 - b / 5 : b >= F_LEN - 16 ? -((b - F_LEN + 16) / 4 + 1) : 0;
    if (!known) known = mm6_title2_roof(chr, nt, pal);
    fill(0x0F);
    stars(400, 0, 240);
    size_t len = 0, clen = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len), *c6 = cyc_chr_ram(&clen);
    static const uint8_t moon[4] = {0x0F, 0x3C, 0x21, 0x11};
    if (ci && c6 && len >= 0x400 && clen >= 0x1000)                  /* the title's moon, where the title will show it */
        for (int r = 15; r < 27; ++r) for (int c = 19; c < 32; ++c) if (ci[r * 32 + c]) tile(c6 + ci[r * 32 + c] * 16, c * 8, r * 8, 0, moon, 1);
    if (known) {
        const uint8_t *bg = chr + 0x1000;                            /* MM2's title: the backdrop's tiles in the second table, the sprites' in the first */
        for (int r = 14; r < 30; ++r) for (int c = 20; c < 32; ++c) {
            const int q = nt[r * 32 + c], a = nt[0x3C0 + r / 4 * 8 + c / 4] >> ((r & 2) * 2 + (c & 2)) & 3;
            const uint8_t p[4] = {0x0F, pal[a * 4 + 1], pal[a * 4 + 2], pal[a * 4 + 3]};
            if (q) tile(bg + q * 16, 248 - c * 8, r * 8, 0x40, p, 1);
            if (c >= 28) for (int x = -8 * (c - 27); x > left() - 8; x -= 32) tile(bg + nt[r * 32 + (r < 20 ? 31 : c)] * 16, x, r * 8, 0x40, p, 1);   /* the roof goes on (without its vent) */
        }
        for (int f = RF_PILLAR2; f <= RF_WINDOW2; ++f) figure(f, 0, 256, 0, 1);
        uint8_t o[64][4];
        const int up = b - F_UP, frame = b < F_BEAM ? b / 5 & 1 : up < 0 ? -(24 - (b - F_BEAM) / 2 > 0 ? 25 - (b - F_BEAM) / 2 : 1) : 0x0A;
        for (int i = mm6_title2_megaman(frame, o) - 1; i >= 0; --i)
            tile(chr + o[i][1] * 16, 248 - o[i][3], (int)(0x77 + (int8_t)o[i][0]) + 1 - (up > 0 ? up * 8 : 0), o[i][2] ^ 0x40, pal + 16 + 4 * (o[i][2] & 3), 0);
    }
    if (b < F_LEN - 16) line("AND ONE BLUE ROBOT.", 56, b, 40, F_BEAM + 30);
}

/* ---- the compositor ---------------------------------------------------------------------------------------------------------- */
int mm6_remix_paint(uint32_t *out, int width, int origin)
{
    if (!S.on) return 0;
    if (!out) return 1;
    const int t = S.t, end = t_end();
    O = out; OW = width; OX = origin; LV = 0; SOLID = -1;
    if (t >= end) {                                                  /* the white goes: MM6's title */
        const int k = 4 - (t - end) * 4 / FLASH;
        for (int i = 0; i < width * 240; ++i) {
            uint32_t r = 0xFF;
            for (int s = 16; s >= 0; s -= 8) { const int v = (int)(out[i] >> s & 255); r = r << 8 | (uint32_t)(v + (255 - v) * k / 4); }
            out[i] = r;
        }
        return 1;
    }
    if (t < T_B) scene_a(t);
    else if (t < T_C) scene_b(t - T_B);
    else if (t < T_D) scene_c(t);
    else if (t < t_e()) scene_d((t - T_D) / BAR, (t - T_D) % BAR);
    else if (t < t_f()) scene_e(t - t_e());
    else scene_f(t - t_f());
    return 1;
}

/* ---- sounds, at their ticks ---------------------------------------------------------------------------------------------------- */
static void mm6_sound(uint8_t id) { cyc_mod_poke(0x00DC, id); }
static void beam_in(int game)
{
    if (game == 6) mm6_sound(0x37);
    else if (game == 7) (void)mm6_music7_sfx(SE7_teleportin);
    else if (game == 9) (void)mm6_music9_sfx(SE9_BEAM_IN);
    else if (game == 10) (void)mm6_music10_sfx(SE10_APPEAR);
    else (void)mm6_music_fx(game, k_beam[game]);
}
static void sounds(int t)
{
    if (t == 0) mm6_sound(0x1A);                                     /* MM6: its silent track, not the title's song; it is taken after this frame */
    if (t == SONG) mm6_music_mm3_scene(0x00);
    for (int i = 0; i < 4; ++i) if (t == FLEE + i * FLEE_GAP + 14 || t == FLEE + i * FLEE_GAP + 50) (void)mm6_music_fx(k_flee[i].game, k_boom[k_flee[i].game]);
    const int u = t - T_B;
    for (int i = 0; i < 4; ++i) {
        const int c = u - k_say[i].at;
        if (c >= 0 && c % (2 * TYPE) == 0 && mm6_lang_letter(mm6_tr(k_say[i].s), c / TYPE) > ' ') mm6_sound(0x27);
    }
    if (u == AWAY) (void)mm6_music_fx(4, 0x41);
    if (t >= T_C && t < T_D) {
        const Game *g[CARDS];
        const int n = cast(g);
        for (int i = 0; i < n; ++i) if (!g[i]->from && t == SONG + k_hit[hit_of(g[i], i)]) beam_in(g[i]->game);
    }
    if (t == t_f() + F_UP) (void)mm6_music_fx(2, 0x3A);
    if (t == t_end()) mm6_sound(0x19);                               /* MM6's title song (it ends MM3's) */
}

/* ---- the host ------------------------------------------------------------------------------------------------------------------- */
int mm6_remix_can_play(void)
{
    return mm6_crossover_mm1() && mm6_crossover_mm2() && mm6_crossover_mm3() && mm6_crossover_mm4() && mm6_crossover_mm5();
}
static void start(unsigned t)
{
    S.version = SS_VERSION;
    S.on = 1;
    S.t = (uint16_t)t;
    S.idle = 0;
    mm6_view_overlay_remix(1);
}
void mm6_remix_begin(void)
{
    const char *at = getenv("MM6_REMIX_AT");
    S.prev = 0xFF;                                                   /* (a button still held from the logo skips nothing) */
    start(at ? (unsigned)atoi(at) : 0);
    if (S.t) mm6_sound(0x1A);
}
void mm6_remix_stop(void) { if (S.on) { S.on = 0; mm6_view_overlay_remix(0); } }
int mm6_remix_blocking(void) { return S.on && S.t <= t_end(); }
int mm6_remix_frame(uint8_t held, int menu)
{
    const uint8_t pressed = (uint8_t)(held & ~S.prev);
    S.prev = held;
    cyc_mod_poke(0x05DF, 6); cyc_mod_poke(0x05F6, 0x40);             /* MM6's idle timer held: its end is MM6's own intro; this one plays again instead */
    if (!S.on) {
        S.idle = held || menu ? 0 : (uint16_t)(S.idle + 1);
        if (S.idle < IDLE) return 0;
        start(0);
    }
    const int end = t_end();
    if (S.t < end && pressed & 0x90) S.t = (uint16_t)end;            /* START or A */
    if (S.t >= end && mm6_title_part() == MM6_INTRO_ONLY) { mm6_remix_stop(); return 1; }
    sounds(S.t);
    if (++S.t >= end + FLASH) mm6_remix_stop();
    return 0;
}

static int ss_get(uint8_t *out, int cap) { if (cap < (int)sizeof S) return -1; memcpy(out, &S, sizeof S); return (int)sizeof S; }
static int ss_valid(const uint8_t *in, int len) { return !len || (in && len == (int)sizeof S && (!in[1] || (in[0] == SS_VERSION && in[1] == 1))); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) memcpy(&S, in, sizeof S); else memset(&S, 0, sizeof S);
    mm6_view_overlay_remix(S.on);
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_remix_state)
{
    nes_mod_register_savestate_hook("mm6.remix", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.remix", ss_valid);
}

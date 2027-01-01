/* [WGET] MM9's weapon-get screen as a look of the remix's weapon-get screen (mm6_wget.c). Research:
 * tools/crossover/wget/WGET_MM9.md. Everything comes from the player's MM9 files at run time: the picture (st_start.bin,
 * through mm6_intro9.c: the band and stars are the boss intro's, MM9's scene 6 draws them with byte copies of its
 * routines), the letters (font_pal.bin, through mm6_scene9.c) and Mega Man (sprite sets $140, the beam's set 0 and the
 * colours of sets $59 / $5C, through mm6_enemies9x.c / mm6_shop.c).
 *
 * MM9 (80097FCC, NTSC frames): fade in (1-15), the band opens from the middle (16-46), the stars drift (from 47); Mega Man
 * beams in at (128, 124) facing right, stands 120 frames (motion $13), closes his eyes ($14); "YOU GOT A NEW WEAPON!" (map
 * 9) is typed on row 9 a cell every 4 frames from column 2 (frames 93-219); at 220 he flashes white 4 times (8 frames
 * white, 8 his own, 80098B10 ticks 0-48), at 276 glows into the weapon's colours ($1A) and stands (motion 0); the name is
 * typed on row 18 from frame 291, a cell every 4 frames, done ~407. At 419 MM9's demo (his shots) begins: this look ends
 * there and MM6's demo takes its place (user: a demo on every look).
 *
 * The remix's changes: any weapon's full name in MM9's own letters (font_pal.bin has the st_start letters and F, Q, V,
 * digits, '-' and '.'), centred as MM9 centres its names; the weapon's two NES colours on Mega Man (MM9 changes only his
 * colours 2 and 3: light and dark); a second thing won is typed after the name on row 20, "AND" + its name, in the same
 * way. Proto Man (s_w.proto): set $5C's colours (his light grey and red) on Mega Man until the glow. Pictures are NES
 * tiles (the band, stars and letters cut into <= 256 BG tiles, as the boss intro; Mega Man as sprites, one sprite per
 * NES palette a tile uses), so MM6's demo sprites draw over the backdrop. The song (M9_GETWEAPON) is mm6_music.c's.
 * The backdrop for the demo: the last picture (band, stars where they stopped, the text). MM9's picture is 224 lines
 * high: 8 lines lower here. State: savestate record "mm6.wget9" (the tick). */
#include "mm6_lang.h"
#include "mm6_bass.h"
#include "mm6_wget.h"
#include "mm6_intro9.h"
#include "mm6_scene9.h"
#include "mm6_enemies9x.h"
#include "mm6_select.h"
#include "mm6_shop.h"
#include "cyc_mod.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

enum { M_F4 = 0xF4, M_F7 = 0xF7, M_F8 = 0xF8, M_F9 = 0xF9, M_FA = 0xFA, M_FC = 0xFC, M_FD = 0xFD, M_SY = 0x069C, M_SX = 0x069D,
       PAL_BUF = 0x0360, PAL_DIRTY = 0x46, FADE = 0x48, OAM = 0x0200 };
enum { TOP = 8, MEGA_X = 128, MEGA_Y = 124,                            /* MM9's place for him (8.8 0x8000, 0x7C00) */
       SET_MEGA = 0x140, SET_FX = 0, SET_COL = 0x59, SET_PROTO = 0x5C };
/* ticks: tick t is MM9's frame t + 1 */
enum { T_OPEN = 16, T_GOT = 92, T_FLASH = 219, T_GLOW = T_FLASH + 56, T_NAME = T_FLASH + 71, T_EXTRA = T_NAME + 120,
       T_STAND = 120, T_HOLD = 12, EVERY = 4, CELLS = 30, FIRST_COL = 2,
       T_END = T_NAME + EVERY * (CELLS - 1) + T_HOLD + 1,               /* 419: where MM9's demo would begin */
       T_END_EXTRA = T_EXTRA + EVERY * (CELLS - 1) + T_HOLD + 1,
       LINE_GOT = 9 * 8 + TOP, LINE_NAME = 18 * 8 + TOP, LINE_EXTRA = 20 * 8 + TOP, MAX_LEN = 28 };

#define s_w (*mm6_wget_current())                                     /* the weapon (mm6_wget.c keeps it: savestates) */
static struct { uint8_t on, pad; uint16_t t; } S;
static int dbg(void) { static int v = -1; if (v < 0) v = getenv("MM6_WGET_DEBUG") ? atoi(getenv("MM6_WGET_DEBUG")) : 0; return v; }
static unsigned be16(const uint8_t *p) { return (unsigned)(p[0] << 8 | p[1]); }
static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

/* ---- the names ----------------------------------------------------------------------------------------------- */
static const char *name(void) { return s_w.ja ? s_w.ja : s_w.name ? s_w.name : ""; }
static const char *extra(void)                                       /* "AND" + the second thing, NULL none */
{
    static char b[80];
    if (!s_w.extra_name) return NULL;
    snprintf(b, sizeof b, "%s %s", mm6_tr("AND"), s_w.extra_ja ? s_w.extra_ja : s_w.extra_name);
    return b;
}
static int glyph_of(char c)                                          /* font_pal.bin */
{
    if (c >= 'A' && c <= 'Z') return 11 + c - 'A';
    if (c >= '0' && c <= '9') return 1 + c - '0';
    return c == '-' ? 49 : c == '.' ? 50 : c == '!' ? 37 : 0;
}
/* a line typed as MM9 types its line 2: centred at (32 - len) / 2, a cell every 4 frames from column 2 from tick t0;
 * opaque: a typed cell hides the stars behind it (row 20 lies in the lower star strips). MM10's look writes with it too */
void mm6_wget9_line(uint8_t (*dot)[256], const char *s, int line, int t0, int t, int opaque)
{
    int len = mm6_lang_cells(s, 0);
    if (len > MAX_LEN) len = MAX_LEN;
    const int c0 = (32 - len) / 2;
    for (int i = 0; i < len; ++i) {
        const int col = c0 + i;
        if (t < t0 + EVERY * (col - FIRST_COL)) break;
        int mark;
        const int letter = mm6_lang_next(&s, &mark);
        if (letter > 127) {                              /* Japanese: its bits from the left, the dots above */
            uint8_t b[16];
            mm6_lang_mark(mark, 1, b);
            if (!mm6_lang_glyph(letter, b + 8)) continue;
            for (int y = 0; opaque && y < 8; ++y) memset(&dot[line + y][col * 8], 0, 8);
            for (int k = 0; k < 128; ++k) if (b[k / 8] << k % 8 & 0x80) dot[line - 8 + k / 8][col * 8 + k % 8] = 3;
            continue;
        }
        const uint8_t *g = mm6_scene9_font_glyph(glyph_of((char)letter));
        for (int y = 0; opaque && y < 8; ++y) memset(&dot[line + y][col * 8], 0, 8);
        for (int y = 0; g && y < 8; ++y)
            for (int x = 0; x < 8; ++x) if (g[y] >> x & 1) dot[line + y][col * 8 + x] = 3;   /* colour 3, white */
    }
}

/* ---- the picture: band, stars, text as BG tiles -------------------------------------------------------------- */
static uint8_t s_chr[0x1000], s_nt[0x400];
static void picture(int t)
{
    static uint8_t dot[240][256];
    uint8_t band[15];
    mm6_intro9_picture(t, dot, band);
    const int other = mm6_lang() != MM6_LANG_ENGLISH;
    if (other && t >= T_GOT) mm6_wget9_line(dot, mm6_tr("YOU GOT A NEW WEAPON!"), LINE_GOT, T_GOT, t, 0);
    for (int k = 0; !other && k < CELLS && t >= T_GOT + EVERY * k; ++k) mm6_intro9_got(FIRST_COL + k, LINE_GOT, dot);
    if (t >= T_NAME) mm6_wget9_line(dot, name(), LINE_NAME, T_NAME, t, 0);
    if (extra() && t >= T_EXTRA) mm6_wget9_line(dot, extra(), LINE_EXTRA, T_EXTRA, t, 1);
    memset(s_chr, 0, sizeof s_chr);
    mm6_intro9_cut(dot, band, s_chr, s_nt);
}

/* ---- Mega Man ------------------------------------------------------------------------------------------------ */
static const uint8_t *set_tiles(unsigned set, uint32_t *bytes, const uint8_t **pal)   /* (one font header: $140, 0, $59, $5C) */
{
    uint32_t n;
    const uint8_t *f = mm6_en9x_part(1, set, &n);
    *pal = NULL;
    if (!f || n < 20) return NULL;
    const uint32_t h = be32(f) == 12 ? 12 : 20, b = be16(f + 4) * 8u;
    if (h == 20 && h + b + 32 <= n) *pal = f + h + b;
    *bytes = h + b <= n ? b : n - h;
    return f + h;
}
static uint8_t colour(unsigned set, int c, uint8_t none)            /* a set's own colour c as an NES colour */
{
    uint32_t b;
    const uint8_t *p;
    return set_tiles(set, &b, &p) && p ? mm6_select_mm9_color(be16(p + 2 * c)) : none;
}
/* where his beam is: 0 falling (y in 1/256 px), 1 landing (tick in it), 2 landed (tick since) - as mm6_ending9.c's beam */
static int beam(int t, int *y, int *tick)
{
    int yy = 0, v = 0x200, i = 0;
    for (; i < t && yy < MEGA_Y * 256; ++i) { yy += v; if ((v += 0x80) > 0x600) v = 0x600; }
    if (yy < MEGA_Y * 256) { *y = yy; *tick = t; return 0; }
    int land = 0;
    while (!mm6_shop_motion_over(SET_FX, 7, land) && land < 32) ++land;
    if (t - i <= land) { *y = MEGA_Y * 256; *tick = t - i; return 1; }
    *y = MEGA_Y * 256; *tick = t - i - land - 1;
    return 2;
}
static void palettes(int t, uint8_t pal[32])
{
    mm6_intro9_bg_colors(pal);
    const int proto = s_w.proto;
    const unsigned own = proto ? SET_PROTO : SET_COL;
    uint8_t light = colour(own, 2, proto ? 0x10 : 0x2C), dark = colour(own, 3, proto ? 0x16 : 0x11), line = 0x0F;
    if (proto && s_w.own_light != 0x10) { light = s_w.own_light; dark = s_w.own_dark; }   /* [BASS] MM9 has none for him */
    if (t >= T_GLOW) { light = s_w.light; dark = s_w.dark; }
    else if (t >= T_FLASH && !((t - T_FLASH) / 8 & 1)) light = dark = line = 0x30;   /* MM9 loads FFFE into colours 0-3 */
    const uint8_t spr[16] = {0x0F, line, light, dark,
                             0x0F, colour(SET_COL, 5, 0x0F), colour(SET_COL, 6, 0x30), colour(SET_COL, 7, 0x27),
                             0x0F, colour(SET_FX, 9, 0x0F), colour(SET_FX, 10, 0x0F), colour(SET_FX, 11, 0x0F),
                             0x0F, colour(SET_FX, 13, 0x0F), colour(SET_FX, 14, 0x0F), colour(SET_FX, 15, 0x37)};
    memcpy(pal + 16, spr, 16);
}
/* his pieces at frame `frame` of set `set` as NES sprites: a sprite per palette row (MM9 colour >> 2) a piece uses */
static int sprites(unsigned set, int frame, int y, uint8_t oam[MM6_SCREEN_PIECES][4])
{
    Mm6Spr9 sp[MM6_SCREEN_PIECES];
    uint32_t bytes;
    const uint8_t *pal, *tiles = set_tiles(set, &bytes, &pal);
    int count = tiles ? mm6_shop_frame_sprites(set, frame, sp, MM6_SCREEN_PIECES) : 0, n = 0;
    for (int i = 0; i < count; ++i) {
        const uint32_t src = (uint32_t)sp[i].tile * 32;
        if (src + 32 > bytes) continue;
        const int fx = !(sp[i].flip & 0x40), ox = -sp[i].x - 8;      /* facing right: MM9's flip flag */
        for (int r = 0; r < 4 && n < MM6_SCREEN_PIECES; ++r) {
            uint8_t b[16] = {0};
            int any = 0;
            for (int v = 0; v < 8; ++v)
                for (int u = 0; u < 8; ++u) {
                    const int c = tiles[src + (unsigned)(v * 4 + u / 2)] >> (u & 1 ? 4 : 0) & 15;
                    if (c >> 2 != r || !(c & 3)) continue;
                    any = 1;
                    b[v] |= (uint8_t)((c & 1) << (7 - u)); b[v + 8] |= (uint8_t)((c >> 1 & 1) << (7 - u));
                }
            if (!any) continue;
            const int X = MEGA_X + ox, Y = (y >> 8) + TOP + sp[i].y - 1;
            if (X < -7 || X > 255 || Y < -7 || Y >= 0xEF) continue;
            for (int q = 0; q < 16; ++q) cyc_mod_chr_poke((uint16_t)(0x1000 + n * 16 + q), b[q]);
            oam[n][0] = (uint8_t)(Y < 0 ? 0xF8 : Y); oam[n][1] = (uint8_t)n;
            oam[n][2] = (uint8_t)(r | (sp[i].flip & 0x80) | (fx ? 0x40 : 0)); oam[n][3] = (uint8_t)(X < 0 ? 0 : X);
            ++n;
        }
    }
    return n;
}
static void mega(int t)
{
    uint8_t oam[MM6_SCREEN_PIECES][4], sent[256];
    int y, tick, n;
    const int st = beam(t, &y, &tick);
    if (st == 0) n = sprites(SET_FX, mm6_shop_motion_frame(SET_FX, 6, tick), y, oam);
    else if (st == 1) n = sprites(SET_FX, mm6_shop_motion_frame(SET_FX, 7, tick), y, oam);
    else {
        const unsigned mega = mm6_hair_set() ? mm6_hair_set() : SET_MEGA;   /* [HAIR] */
        int motion, mt;
        if (t >= T_GLOW) {                                           /* $1A (glow, sparkles), then standing (motion 0) */
            mt = t - T_GLOW; motion = 0x1A;
            int g = 0;
            while (!mm6_shop_motion_over(SET_MEGA, 0x1A, g) && g < 64) ++g;
            if (mt > g) { mt -= g + 1; motion = 0; }
        } else if (tick < T_STAND) { motion = 0x13; mt = tick; }
        else { motion = 0x14; mt = tick - T_STAND; }
        n = sprites(mega, mm6_shop_motion_frame(mega, motion, mt), y, oam);
    }
    for (int i = 0; i < 64; ++i)                                     /* another first one each frame: more than 8 in a line, or 64 in all, take turns */
        for (int q = 0; q < 4; ++q) W(OAM + 4 * i + q, sent[4 * i + q] = i < n ? oam[(i + t * 7) % n][q] : 0xF8);
    mm6_view_screen(sent, oam, n);
}

/* ---- one frame into MM6's shadows ---------------------------------------------------------------------------- */
static int end_tick(void) { return extra() ? T_END_EXTRA : T_END; }
static void present(int t)
{
    uint8_t pal[32];
    picture(t);
    for (unsigned a = 0; a < sizeof s_chr; ++a) cyc_mod_chr_poke((uint16_t)a, s_chr[a]);
    cyc_mod_ciram_upload(0, s_nt, sizeof s_nt);
    mega(t);
    palettes(t, pal);
    for (int i = 0; i < 32; ++i) W(PAL_BUF + i, pal[i]);
    W(PAL_DIRTY, 1);
    W(FADE, t < T_OPEN ? 0x40 - t / 4 * 0x10 : 0);
    W(M_F7, 0); W(M_F9, 0); W(M_SX, 0); W(M_SY, 0); W(M_F4, 0);
    W(M_F8, 0); W(M_FA, 0);
    W(M_FC, 0x88);                                                   /* NMI, BG $0000, sprites $1000, 8x8 */
    W(M_FD, 0x1E);
    if (dbg() > 1 && !(t % 20)) fprintf(stderr, "[wget9] tick %d of %d\n", t, end_tick());
}

/* [BASS] the same moment in MM10's pictures of Bass (his set has MM9's motions) */
int mm6_wget9_pose(int *feet)
{
    const unsigned set = MM6_EN9X_SET10 | 0x143u;
    const int t = S.t ? S.t - 1 : 0;
    int y, tick;
    if (!S.on || beam(t, &y, &tick) != 2) return -1;
    *feet = (y >> 8) + TOP;
    if (t < T_GLOW) return mm6_shop_motion_frame(set, tick < T_STAND ? 0x13 : 0x14, tick < T_STAND ? tick : tick - T_STAND);
    int g = 0;
    while (!mm6_shop_motion_over(set, 0x1A, g) && g < 64) ++g;
    return t - T_GLOW > g ? mm6_shop_motion_frame(set, 0, t - T_GLOW - g - 1) : mm6_shop_motion_frame(set, 0x1A, t - T_GLOW);
}

/* ---- the look's interface (mm6_wget.h) ----------------------------------------------------------------------- */
int mm6_wget9_begin(const MM6Wget *w)
{
    uint32_t n;
    (void)w;
    memset(&S, 0, sizeof S);
    if (cyc_mod_isolated() || !mm6_intro9_ready() || !mm6_scene9_font_glyph(11) || !mm6_en9x_part(1, SET_MEGA, &n) ||
        !mm6_en9x_part(1, SET_FX, &n)) {
        if (dbg()) fprintf(stderr, "[wget9] MM9's files are not all there\n");
        return 0;
    }
    S.on = 1;
    return 1;
}
int mm6_wget9_frame(void)
{
    if (!S.on) return 1;
    if (cyc_mod_isolated()) return 0;
    const int last = end_tick() - 1;
    present(S.t < last ? S.t : last);                                /* (held on its last picture if MM6 is not there yet) */
    if (S.t >= last) return 1;
    ++S.t;
    return 0;
}
void mm6_wget9_backdrop(MM6WgetBackdrop *b)
{
    int t = end_tick() - 1;
    uint8_t pal[32];
    picture(t);
    memcpy(b->chr, s_chr, sizeof b->chr);
    memcpy(b->nt, s_nt, sizeof b->nt);
    palettes(t, pal);
    memcpy(b->pal, pal, sizeof b->pal);
    b->dx = MEGA_X - 0xA0;                                           /* MM6's Mega Man (x $A0, y $74) where MM9's stood */
    b->dy = MEGA_Y + TOP - 0x74 - 11;                               /* (his feet on MM9's line, checked on screen) */
}
void mm6_wget9_end(void) { memset(&S, 0, sizeof S); }

/* ---- savestate ----------------------------------------------------------------------------------------------- */
static const uint8_t WGET9_TAG = 0x91;
static int ss_get(uint8_t *out, int cap)
{
    if (!S.on) return 0;
    if (cap < 4) return -1;
    out[0] = WGET9_TAG; out[1] = 0; out[2] = (uint8_t)S.t; out[3] = (uint8_t)(S.t >> 8);
    return 4;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && len == 4 && in[0] == WGET9_TAG && (in[2] | in[3] << 8) < T_END_EXTRA); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    S.on = len != 0; S.t = (uint16_t)(len ? in[2] | in[3] << 8 : 0);
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_wget9)
{
    nes_mod_register_savestate_hook("mm6.wget9", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wget9", ss_valid);
}

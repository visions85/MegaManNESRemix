/* [WGET] Rockman 7 FC's weapon-get screen as a look of the remix's (mm6_wget.c): rm7fc.exe $4DBDF8 (the scene), $4DC27C (a frame).
 *
 * Its frames: the metal frame (wpget_back.bmp) comes in from the right, 6 px a frame, then the big Mega Man (wpget_r.bmp, a picture for each
 * weapon) from the left, 6 px a frame, to x 98; the sound start and 32 frames of flashing; then the weapon's colours with YOU GET and its name; after
 * 60 frames he goes dark in 16, and 60 later the small one shows the weapon in the empty frame: here MM6's demo takes his place (user: a demo
 * on every look).
 *
 * The frame and the words are NES tiles, one palette of greys, so MM6's demo sprites draw over them; the big Mega Man has five colours and more
 * than the NES could show there: painted (mm6_wget_bass.c calls it, which puts Bass in his place while he plays).
 *
 * The remix's changes: any weapon's name, its last word on the second line; one of MM7's own has its picture's colours, another its two NES
 * colours on him; Proto Man's colours before the flash; only he flashes, not the whole screen, and at half the speed; a second thing won below. */
#include "mm6_lang.h"
#include "mm6_wget.h"
#include "mm6_music7.h"
#include "mm6_rm7fc.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define s_w (*mm6_wget_current())                        /* the weapon (mm6_wget.c keeps it: savestates) */
enum { M_F4 = 0xF4, M_F7 = 0xF7, M_F8 = 0xF8, M_F9 = 0xF9, M_FA = 0xFA, M_FC = 0xFC, M_FD = 0xFD, M_SY = 0x069C, M_SX = 0x069D };
enum { TOP = 8, FIG_W = 158, FIG_H = 143, FIG_X = 98, FIG_Y = 48 + TOP, STEP = 6, OWN_CELL = 4, WEAPON7 = 69,
       T_FIG = 44, T_FLASH = T_FIG + 44, T_NAME = T_FLASH + 33, T_DARK = T_NAME + 60, T_END = T_DARK + 16 + 59 };
static struct { uint8_t on, pad; uint16_t t; } S;
static int s_shown = -1;                                 /* the tick of the picture on the screen (not state) */

/* ---- the frame and the words ------------------------------------------------------------------------------- */
static uint8_t s_chr[0x1000], s_nt[0x400];
static uint8_t s_dot[240][256];
static int glyph(char c)
{
    return c >= 'A' && c <= 'Z' ? 65 + c - 'A' : c >= '0' && c <= '9' ? 128 + c - '0' : c == '.' ? 91 : c == '\'' ? 92 : c == '-' ? 93 : -1;
}
static void word(const char *s, int len, int x, int y)
{
    int w, h;
    const uint8_t *f = mm6_rm7_sheet("text", &w, &h);
    for (int i = 0; f && i < len && x + i * 8 < 248; ++i) {
        const int g = glyph(s[i]);
        for (int j = 0; g >= 0 && j < 64; ++j) if (f[(g / 16 * 8 + j / 8) * w + g % 16 * 8 + j % 8] == 48) s_dot[TOP + y + j / 8][x + i * 8 + j % 8] = 3;
    }
}
static void japanese(const char *s, int x, int y)         /* mm6_lang.c's letters, the dots above */
{
    uint8_t g[16];
    for (; mm6_lang_dots(&s, g + 8, g) && x < 248; x += 8)
        for (int j = 0; j < 128; ++j) if (g[j / 8] >> (7 - j % 8) & 1) s_dot[TOP + y - 8 + j / 8][x + j % 8] = 3;
}
static void name(const char *s, int y)                   /* its last word on a line of its own, as far in as there */
{
    const char *cut = strrchr(s, ' ');
    const int all = (int)strlen(s), first = cut ? (int)(cut - s) : all, last = cut ? all - first - 1 : 0, in = 9 - last;
    word(s, first, 16, y);
    if (cut) word(cut + 1, last, 16 + 8 * (in < 1 ? 1 : in > 4 ? 4 : in), y + 10);
}
static void picture(int t)
{
    int w, h, n = 1;
    const int x = t < T_FIG && 256 - STEP * t > 0 ? 256 - STEP * t : 0;
    const uint8_t *f = mm6_rm7_sheet("wpget_back", &w, &h);
    memset(s_dot, 0, sizeof s_dot);
    for (int j = 0; f && j < 224; ++j)
        for (int i = x; i < 256; ++i) { const uint8_t c = f[j * 256 + i - x]; s_dot[TOP + j][i] = c == 0 ? 1 : c == 16 ? 2 : c == 48 ? 3 : 0; }
    if (t >= T_NAME) {
        if (mm6_lang() == MM6_LANG_JAPANESE) {
            japanese(s_w.ja, 16, 58); if (s_w.extra_ja) { japanese(mm6_tr("AND"), 16, 74); japanese(s_w.extra_ja, 16, 90); }
            japanese(mm6_tr_in("MM7", "YOU GOT"), 16, s_w.extra_ja ? 106 : 74);
        } else {
            const char *const got = mm6_tr("YOU GET"), *const and_ = mm6_tr("AND");        /* (Spanish has no accents here) */
            word(got, (int)strlen(got), 16, 54); name(s_w.ja ? s_w.ja : s_w.name ? s_w.name : "", 70);
            if (s_w.extra_name) { word(and_, (int)strlen(and_), 16, 98); name(s_w.extra_ja ? s_w.extra_ja : s_w.extra_name, 114); }
        }
    }
    memset(s_chr, 0, sizeof s_chr);
    memset(s_nt, 0, sizeof s_nt);
    for (int c = 0; c < 960; ++c) {
        uint8_t b[16] = {0};
        for (int p = 0; p < 64; ++p) {
            const int v = s_dot[c / 32 * 8 + p / 8][c % 32 * 8 + p % 8];
            b[p / 8] |= (uint8_t)((v & 1) << (7 - p % 8)); b[8 + p / 8] |= (uint8_t)((v >> 1) << (7 - p % 8));
        }
        int k = 0;
        while (k < n && memcmp(s_chr + 16 * k, b, 16)) ++k;
        if (k == n) { if (n == 256) continue; memcpy(s_chr + 16 * n++, b, 16); }
        s_nt[c] = (uint8_t)k;
    }
}

/* ---- the big Mega Man -------------------------------------------------------------------------------------- */
static int figure_x(int t) { const int x = STEP * (t - T_FIG) - FIG_W; return x < FIG_X ? x : FIG_X; }
int mm6_wget7_lead(int x, int origin) { return x < FIG_X ? -origin * (FIG_X - x) / (FIG_X + FIG_W) : 0; }   /* [WIDE] he comes from the picture's own edge, `origin` px further left */
static int flashing(int t) { return t >= T_FLASH && t < T_NAME - 1 && !((t - T_FLASH) & 4); }
static int light(int t) { return t < T_DARK ? 16 : t < T_DARK + 16 ? 15 - (t - T_DARK) : 0; }
static void colours(int t, uint8_t *bright, uint8_t *dark)
{
    *bright = 0x2C; *dark = 0x11;
    if (t >= T_NAME) { *bright = s_w.light; *dark = s_w.dark; }
    else if (s_w.proto) { *bright = s_w.own_light; *dark = s_w.own_dark; }
}
int mm6_wget7_figure(int *x)                             /* for Bass: where the figure is; 0 there is none */
{
    const int t = S.t ? S.t - 1 : 0;
    *x = figure_x(t);
    return S.on && t >= T_FIG && light(t) > 0;
}
void mm6_wget7_show(int on) { s_shown = on && S.on ? (S.t ? S.t - 1 : 0) : -1; }   /* after the look's frame: its tiles show one frame later, and so does he */
int mm6_wget7_paint(uint32_t *out, int width, int origin)
{
    /* the pictures of MM7's weapons: 69 Danger Wrap, Wild Coil, Freeze Cracker, Slash Claw, Thunder Bolt, Junk Shield, Scorch Wheel, Noise Crush */
    static const uint8_t k_cell[8] = {7, 0, 5, 8, 2, 3, 6, 1};
    int w, h;
    const int t = s_shown;
    if (t < T_FIG || light(t) <= 0) return 0;
    if (!out) return 1;
    const uint8_t *f = mm6_rm7_sheet("wpget_r", &w, &h);
    if (!f || w != 5 * FIG_W || h != 2 * FIG_H) return 1;
    const int own = t >= T_NAME && s_w.weapon >= WEAPON7 && s_w.weapon < WEAPON7 + 8, cell = own ? k_cell[s_w.weapon - WEAPON7] : OWN_CELL;
    const unsigned by = (unsigned)light(t);
    uint8_t bright, dark;
    colours(t, &bright, &dark);
    const int left = figure_x(t) + mm6_wget7_lead(figure_x(t), origin);
    for (int y = 0; y < FIG_H; ++y)
        for (int x = 0; x < FIG_W; ++x) {
            const int X = left + x;
            int c = f[(cell / 5 * FIG_H + y) * w + cell % 5 * FIG_W + x];
            if (c == 255 || X >= 256 || origin + X < 0 || origin + X >= width) continue;
            if (!own) c = c == 0x91 ? dark : c == 0x82 ? (dark == 0x11 ? 0x02 : dark >= 0x10 ? dark - 0x10 : 0x0F) : c == 0xAC ? bright : c;   /* $11, $02, $2C there */
            c &= 63;
            const uint32_t v = flashing(t) ? 0xFFFFFFu : cyc_render_color_value((uint8_t)((c & 15) >= 13 ? 0x0F : c));
            out[(FIG_Y + y) * width + origin + X] = 0xFF000000u | (v >> 16 & 255) * by / 16 << 16 | (v >> 8 & 255) * by / 16 << 8 | (v & 255) * by / 16;
        }
    return 1;
}

/* ---- one frame into MM6's shadows --------------------------------------------------------------------------- */
static void present(int t)
{
    static const uint8_t k_grey[4] = {0x0F, 0x00, 0x10, 0x30};
    uint8_t bright, dark;
    picture(t);
    for (unsigned a = 0; a < sizeof s_chr; ++a) cyc_mod_chr_poke((uint16_t)a, s_chr[a]);
    cyc_mod_ciram_upload(0, s_nt, sizeof s_nt);
    for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
    colours(t, &bright, &dark);
    const int down = (16 - light(t)) / 4 * 16;           /* (his sprites' colours: Bass's picture takes its own from them) */
    const uint8_t pal[8] = {0x0F, 0x0F, bright, dark, 0x0F, 0x0F, 0x30, 0x27};
    for (int i = 0; i < 16; ++i) W(0x0360 + i, k_grey[i & 3]);
    for (int i = 0; i < 16; ++i) { const int c = flashing(t) && (i & 3) ? 0x30 : pal[i & 7]; W(0x0370 + i, c < down ? 0x0F : c - down); }
    W(0x46, 1);
    W(0x48, 0);
    W(M_F7, 0); W(M_F9, 0); W(M_SX, 0); W(M_SY, 0); W(M_F4, 0); W(M_F8, 0); W(M_FA, 0);
    W(M_FC, 0x88);                                       /* NMI, BG $0000, sprites $1000, 8x8 */
    W(M_FD, 0x1E);
    if (t == T_FLASH) (void)mm6_music7_sfx(SE7_start);
}

/* ---- the look's interface (mm6_wget.h) ---------------------------------------------------------------------- */
int mm6_wget7_ready(void) { int w, h; return mm6_music7_ready() && mm6_rm7_sheet("wpget_back", &w, &h) && w == 256 && h == 224 && mm6_rm7_sheet("wpget_r", &w, &h); }
int mm6_wget7_begin(const MM6Wget *w)
{
    (void)w;
    memset(&S, 0, sizeof S);
    if (cyc_mod_isolated() || !mm6_wget7_ready()) return 0;
    S.on = 1;
    return 1;
}
int mm6_wget7_frame(void)
{
    if (!S.on) return 1;
    if (cyc_mod_isolated()) return 0;
    present(S.t < T_END - 1 ? S.t : T_END - 1);          /* (held on its last picture if MM6 is not there yet) */
    if (S.t >= T_END - 1) return 1;
    ++S.t;
    return 0;
}
void mm6_wget7_backdrop(MM6WgetBackdrop *b)
{
    picture(T_END - 1);
    memcpy(b->chr, s_chr, sizeof b->chr);
    memcpy(b->nt, s_nt, sizeof b->nt);
    for (int i = 0; i < 16; ++i) { static const uint8_t k_grey[4] = {0x0F, 0x00, 0x10, 0x30}; b->pal[i] = k_grey[i & 3]; }
    b->dx = 56 - 0xA0;                                   /* MM6's Mega Man (x $A0, his feet at $7F) on the frame's lower edge */
    b->dy = 191 + TOP - 0x7F;
}
void mm6_wget7_end(void) { memset(&S, 0, sizeof S); }

/* ---- savestate ---------------------------------------------------------------------------------------------- */
static const uint8_t TAG = 0x71;
static int ss_get(uint8_t *out, int cap)
{
    if (!S.on) return 0;
    if (cap < 4) return -1;
    out[0] = TAG; out[1] = 0; out[2] = (uint8_t)S.t; out[3] = (uint8_t)(S.t >> 8);
    return 4;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && len == 4 && in[0] == TAG && (in[2] | in[3] << 8) < T_END); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    S.on = len != 0; S.t = (uint16_t)(len ? in[2] | in[3] << 8 : 0);
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_wget7)
{
    nes_mod_register_savestate_hook("mm6.wget7", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wget7", ss_valid);
}

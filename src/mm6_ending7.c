/* [MM7] Mega Man 7's ending, as Rockman 7 FC has it (rm7fc.exe $4DECEC the scene, $4DF4AC a frame of it; F9 report 085810).
 *
 *   CASTLE  1560 frames: Wily's castle explodes (ed_castle, ed_bomb). At 480 the song, and all colours go to white (pc/flash.pc, in 60 frames); at 540
 *           it is in flames, before it Mega Man walks on a rock (ed_rockman, ed_ground); from 600 on the colours come back. Out at 1500
 *   BASS    690: Bass and Treble on a cliff (ed_forte1) come in from x 128, 1 px a frame; at 300 his eyes open (ed_forte2). Out at 660
 *   BOSSES  under moving stars (ed_star) the band (sel_start1): BOSS CHARACTERS 360 frames, then each of the eight 480: 60 nothing, his pose, 120 later
 *           his number and name, a letter every 8 frames
 *   ROLL    from 30 on, in the band's place, the staff (ed_staff), from 60 on 1 px up every other frame, 3640 frames
 *   LAST    its end stands until A or START. OUT: dark, and 30 frames more
 * Brightness has 16 steps, and the colours go down a row of the NES's every 4 of them, as the program does it.
 *
 * The staff are the makers of Rockman 7 FC and of Rockman 7: the picture is shown as it is, in every language.
 * All of it follows from the part and its clocks, which are the state ("mm6.ending7"); what is a throw of dice there is a hash here.
 * [WIDE] draw() draws any width: the stars, the band, the white and the cliff go on at the sides, the rest is black there as in the picture.
 * Host: as mm6_scene7.c, through mm6_scene9.c's hook functions, and after it the select page, as mm6_scene10.c's ending. */
#include "mm6_ending7.h"
#include "mm6_lang.h"
#include "mm6_music7.h"
#include "mm6_rm7fc.h"
#include "mm6_save.h"
#include "mm6_scene9_int.h"
#include "mm6_select.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
void mm6_view_overlay_scene9(int on);                    /* mm6_view.c */

enum { PH_OFF, PH_PENDING, PH_RUN, PH_FIN, PH_SELECT };
enum { CASTLE, BASS, BOSSES, ROLL, LAST, OUT };
enum { FULL = 16, VERSION = 1, PAD_A = 0x80, PAD_START = 0x10 };
enum { CRACKED = 180, BOOM = 60, SONG = 480, FLAMES = 540, BACK = 600, FLASH = 60, CASTLE_OUT = 1500, CASTLE_END = 1560 };
enum { EYES = 300, BASS_OUT = 660, BASS_END = 690 };
enum { EACH = 180, POSE = 60, STAND = 300, BOSSES_N = 8, LETTER = 8, NUMBER = 9 };
enum { STAFF = 30, UP = 60, STAFF_H = 1820, LINES = 224, UP_END = UP + 2 * STAFF_H };
enum { LEAVE = 50, STARS = 18, WIDEST = 864 };
static const uint16_t k_saved[9] = {0xFB, 0xFC, 0xFA, 0xF7, 0xF9, 0xF8, 0xF4, 0x069C, 0x069D};
static struct {
    uint8_t version, phase, part, bright, dark, saved[9];
    int16_t typed;                                       /* BOSSES: how long the words have been written */
    int32_t t;                                           /* of the part */
    uint32_t stars, frames;
} S;
static int s_on;
static int trace(void) { static int v = -1; if (v < 0) v = getenv("MM6_ENDING7_TRACE") != NULL; return v; }
static uint32_t dice(uint32_t v) { v *= 0x9E3779B1u; v ^= v >> 15; v *= 0x85EBCA6Bu; return v ^ v >> 13; }

/* number 49 on; his sheet's cells and how long each (the last one stays), as mm6_intro7.c has them; where: $4DFEDC */
static const struct { const char *sheet, *name; uint8_t w, h; int8_t dx, dy; uint8_t n, frame[15], ticks[15]; } k_boss[BOSSES_N] = {
    {"freezeman", "FREEZE MAN", 48, 48, -8, -7, 10, {7, 8, 7, 9, 10, 11, 12, 13, 14, 10}, {30, 10, 10, 4, 4, 4, 4, 4, 4, 0}},
    {"junkman", "JUNK MAN", 64, 64, -8, -3, 3, {1, 2, 3}, {30, 5, 0}},
    {"burstman", "BURST MAN", 48, 48, 0, -3, 5, {0, 1, 2, 3, 4}, {30, 6, 6, 3, 0}},
    {"cloudman", "CLOUD MAN", 48, 48, 0, 0, 4, {6, 7, 8, 9}, {30, 5, 5, 0}},
    {"springman", "SPRING MAN", 48, 48, 0, -7, 15, {11, 4, 5, 4, 5, 4, 5, 4, 5, 6, 11, 2, 12, 13, 14}, {30, 3, 3, 3, 3, 3, 3, 2, 2, 30, 5, 5, 5, 5, 0}},
    {"slashman", "SLASH MAN", 64, 48, -8, -7, 12, {4, 3, 2, 9, 8, 7, 6, 5, 6, 2, 3, 4}, {30, 5, 5, 5, 5, 5, 5, 5, 5, 30, 7, 0}},
    {"shademan", "SHADE MAN", 48, 48, 0, -7, 12, {0, 1, 2, 3, 4, 5, 4, 6, 7, 4, 1, 0}, {30, 10, 30, 5, 5, 15, 5, 10, 10, 60, 10, 0}},
    {"turboman", "TURBO MAN", 48, 48, 0, -7, 10, {16, 18, 12, 0, 2, 3, 4, 5, 6, 7}, {30, 2, 2, 2, 15, 2, 2, 10, 2, 0}},
};

static const Rm7Cycle *flash(void)
{
    static Rm7Cycle c;
    static int got;
    if (!got) got = mm6_rm7_cycle("flash", &c) && c.frames == FLASH && c.rows == 64 && c.n == 5 ? 1 : 2;
    return got == 1 ? &c : NULL;
}
static int ready(void)
{
    static const struct { const char *name; int w, h; } k[] = {{"ed_castle", 576, 96}, {"ed_rockman", 384, 112}, {"ed_ground", 288, 112}, {"ed_bomb", 64, 16},
        {"ed_forte1", 256, 224}, {"ed_forte2", 256, 224}, {"ed_star", 48, 16}, {"ed_staff", 256, STAFF_H}, {"sel_start1", 256, 64}, {"text", 128, 128}};
    int w, h;
    if (!s_on || !flash()) return 0;
    for (unsigned i = 0; i < sizeof k / sizeof *k; ++i) if (!mm6_rm7_sheet(k[i].name, &w, &h) || w != k[i].w || h != k[i].h) return 0;
    for (int i = 0; i < BOSSES_N; ++i) if (!mm6_rm7_sheet(k_boss[i].sheet, &w, &h)) return 0;
    return 1;
}
int mm6_ending7_wanted(void) { return s_on && mm6_rm7_ready(); }
int mm6_ending7_active(void) { return S.phase == PH_RUN || S.phase == PH_FIN; }
static void overlay(void) { mm6_view_overlay_scene9(mm6_ending7_active()); }

/* ---- the clocks ---- */
static void part(int p)
{
    S.part = (uint8_t)p; S.t = p == BOSSES ? -60 : 0; S.typed = 0; S.dark = p == ROLL || p == OUT;
    if (p == BOSSES) S.stars = 0;
    if (trace()) fprintf(stderr, "[ending7] frame %u: part %d\n", (unsigned)S.frames, p);
}
static int boom(int k) { int t = BOOM; while (k-- > 0) { const int gap = 30 - (t - BOOM) / 6; t += gap > 6 ? gap : 6; } return t; }   /* when explosion k comes */
static int step(uint8_t pressed)                         /* 1: over */
{
    ++S.t; ++S.stars;
    switch (S.part) {
    case CASTLE:
        for (int k = 0, at; (at = boom(k)) <= S.t && at < SONG; ++k) if (at == S.t) (void)mm6_music7_sfx(SE7_explosion4);
        if (S.t == SONG) { mm6_music7_sfx_stop(SE7_explosion4); mm6_music7_start(M7_ending); }
        if (S.t == CASTLE_OUT) S.dark = 1;
        if (S.t == CASTLE_END) part(BASS);
        break;
    case BASS:
        if (S.t == BASS_OUT) S.dark = 1;
        if (S.t == BASS_END) part(BOSSES);
        break;
    case BOSSES:
        if (S.t % EACH) break;
        if (++S.typed < STAND) { --S.t; break; }         /* the clock stands while they write */
        S.typed = 0;
        if (S.t == EACH * BOSSES_N) part(ROLL);
        break;
    case ROLL:
        if (S.t == STAFF) S.dark = 0;
        if (S.t == UP_END) part(LAST);
        break;
    case LAST:
        if (pressed & (PAD_A | PAD_START)) { part(OUT); mm6_music7_stop(); }
        break;
    default:
        if (S.t >= LEAVE) return 1;
    }
    if (S.dark) { if (S.bright) --S.bright; } else if (S.bright < FULL) ++S.bright;
    return 0;
}

/* ---- the picture ---- */
static uint32_t s_pix[LINES][WIDEST];
static int s_wide, s_left;                               /* this drawing's width, and where the screen's x 0 is in it */
static int s_step;                                       /* how far the colours $80 and up are to white, a column of flash.pc */
static uint32_t rgb(int v)
{
    if (v >= 128) v = flash()->c[v - 128 & 63][s_step];
    v = (v & 63) - 16 * ((FULL - S.bright) >> 2);
    if (v < 0 || !S.bright) v = 0x0F;
    if (v == 0x2D || v == 0x3D) v -= 0x2D;               /* its greys: 50505x and A0A0A0 */
    else if ((v & 15) >= 13) v = 0x0F;
    return v == 0x28 ? 0xFFE8D020u : 0xFF000000u | cyc_render_color_value((uint8_t)v);   /* (NES yellow is greenish: its own, as mm6_title7.c) */
}
static void dot(int x, int y, uint32_t c) { x += s_left; if (x >= 0 && x < s_wide && y >= 0 && y < LINES) s_pix[y][x] = c; }
static void cell(const char *name, int sx, int sy, int w, int h, int x, int y, int turned)
{
    int W7, H7;
    const uint8_t *f = mm6_rm7_sheet(name, &W7, &H7);
    if (!f || sx < 0 || sy < 0 || sx + w > W7 || sy + h > H7 || x + s_left >= s_wide || x + s_left + w <= 0) return;
    for (int j = y < 0 ? -y : 0; j < h && y + j < LINES; ++j)
        for (int i = 0; i < w; ++i) {
            const int v = f[(sy + j) * W7 + sx + (turned ? w - 1 - i : i)];
            if (v != 255) dot(x + i, y + j, rgb(v));
        }
}
static int glyph(char c) { return c >= 'A' && c <= 'Z' ? 65 + c - 'A' : c >= '0' && c <= '9' ? 128 + c - '0' : c == '.' ? 91 : c == '-' ? 194 : -1; }   /* (194: the kana's long line, as there) */
static void words(const char *s, int x, int y, int most)
{
    for (; *s && most > 0; x += 8, --most) {
        if (*s & 0x80) {                                 /* Japanese (mm6_lang.c), the dots above */
            uint8_t b[16];
            (void)mm6_lang_dots(&s, b + 8, b);
            for (int k = 0; k < 128; ++k) if (b[k / 8] << k % 8 & 0x80) dot(x + k % 8, y - 8 + k / 8, rgb(0x30));
            continue;
        }
        const int g = glyph(*s++);
        if (g >= 0) cell("text", g % 16 * 8, g / 16 * 8, 8, 8, x, y, 0);
    }
}
static void castle(void)
{
    enum { X = 80, Y = 16, LOW = 112 };
    const int t = S.t, f = t - FLAMES;
    cell("ed_castle", 96 * (f >= 0 ? 2 + f / 8 % 4 : t >= CRACKED), 0, 96, 96, X, Y, 0);
    if (f >= 0) {
        cell("ed_ground", 96 * (f / 12 % 3), 0, 96, 112, X, LOW, 0);
        cell("ed_rockman", 48 * (f / 9 % 8), 0, 48, 112, X + 24, LOW, 0);
    }
    for (int k = 0, at; (at = boom(k)) <= t && at < FLAMES; ++k)
        if (t - at < 16) cell("ed_bomb", 16 * ((t - at) / 4), 0, 16, 16, X + 4 + 8 * (int)(dice(2 * k) % 10), Y + 20 + 6 * (int)(dice(2 * k + 1) % 10), 0);
}
static void bass(void)
{
    enum { TOP = 144, WORN = 252, TILE = 208, ROCK = 32, SKY = 90, FIRST = 119, SPAN = 134 };
    const char *name = S.t >= EYES ? "ed_forte2" : "ed_forte1";
    const int x = S.t < 128 ? 128 - S.t : 0;
    int w, h;
    const uint8_t *f = mm6_rm7_sheet(name, &w, &h);
    cell(name, 0, 0, 256, 224, x, 0, 0);
    if (!f || s_wide == 256) return;
    /* [WIDE] the rock goes on to the right (its edge has a pattern of 32 px; the picture's last 4 columns are empty), and so do the stars */
    for (int i = WORN; x + i + s_left < s_wide; ++i) {
        for (int y = TOP; y < LINES; ++y) { const int v = f[y * w + TILE + (i - TILE) % ROCK]; if (v != 255) dot(x + i, y, rgb(v)); }
        for (int y = 0; y < SKY && i >= FIRST + SPAN; ++y) { const int v = f[(y + 37 * ((i - FIRST) / SPAN)) % SKY * w + FIRST + (i - FIRST) % SPAN]; if (v != 255) dot(x + i, y, rgb(v)); }
    }
}
static void stars(void)                                  /* TMoveStar: six of each kind, 1, 2 and 3 px a frame */
{
    for (int i = 0; i < STARS; ++i) {
        const int kind = i / 6, gone = (int)(dice(100 + i) & 255) - (int)(S.stars * (kind + 1) % 0x10000);
        for (int k = (-s_left - 16 - gone) / 256 - 1, x; (x = gone + 256 * k) < s_wide - s_left; ++k)   /* (one a screen; each is at its own height all the way) */
            if (x > -s_left - 16) cell("ed_star", 16 * kind, 0, 16, 16, x, (int)(dice((uint32_t)(1000 + 64 * k + i)) & 63) + 144 * (i % 6 / 3), 0);
    }
}
static void band(void)
{
    for (int x = -((s_left + 255) / 256) * 256; x < s_wide - s_left; x += 256) cell("sel_start1", 0, 0, 256, 64, x, 80, 0);
}
static void boss(void)
{
    const int k = S.t / EACH, at = S.t % EACH;
    if (S.t < 0) { words("BOSS CHARACTERS", 68, 108, 99); return; }
    if (at < POSE || k >= BOSSES_N) return;
    int w, h, left = at - POSE + S.typed, i = 0;
    const int bw = k_boss[k].w, bh = k_boss[k].h;
    if (!mm6_rm7_sheet(k_boss[k].sheet, &w, &h)) return;
    while (i + 1 < k_boss[k].n && left >= k_boss[k].ticks[i]) left -= k_boss[k].ticks[i++];
    const int c = k_boss[k].frame[i], across = w / bw;
    cell(k_boss[k].sheet, c % across * bw, c / across * bh, bw, bh, (256 - bw) / 2 + k_boss[k].dx, 143 - bh - 8 + k_boss[k].dy, 1);
    char no[12];
    snprintf(no, sizeof no, "DWN.NO-%d", 49 + k);
    words(no, 24, 104, S.typed / LETTER);
    words(mm6_tr(k_boss[k].name), 160, 104, S.typed / LETTER - NUMBER);
}
static void draw(int width, int left)
{
    const int f = S.part != CASTLE || S.t < SONG ? 0 : S.t < BACK ? S.t - SONG + 1 : BACK + FLASH - 1 - S.t;
    const int on = f < 1 ? 0 : f > FLASH ? FLASH : f;
    s_wide = width; s_left = left;
    s_step = on ? (on - 1) / (FLASH / 5) : 0;
    const uint32_t black = S.phase == PH_FIN || S.frames < 3 ? 0xFF000000u : rgb(141);
    for (int y = 0; y < LINES; ++y) for (int x = 0; x < width; ++x) s_pix[y][x] = black;
    if (S.phase == PH_FIN || S.frames < 3) return;
    switch (S.part) {
    case CASTLE: castle(); break;
    case BASS: bass(); break;
    case BOSSES: band(); boss(); stars(); break;
    default: {
        const int up = S.part != ROLL ? STAFF_H : S.t > UP ? (S.t - UP) / 2 : 0;
        if (S.part == ROLL && S.t < STAFF) band(); else cell("ed_staff", 0, 0, 256, STAFF_H, 0, LINES - up, 0);
        stars();
    } }
}
int mm6_ending7_picture(void)
{
    if (!mm6_ending7_active()) return 0;
    draw(256, 0);
    mm6_s9_clear();
    for (int y = 0; y < LINES; ++y) for (int x = 0; x < 256; ++x) mm6_s9_argb(x, y, s_pix[y][x]);
    return 1;
}
int mm6_ending7_wide(uint32_t *out, int width, int origin)
{
    if (!mm6_ending7_active() || width > WIDEST || origin < 0) return 0;
    draw(width, origin);
    for (int y = 0; y < LINES; ++y) memcpy(out + (y + P9_TOP) * width, s_pix[y], (size_t)width * sizeof *out);
    return 1;
}

/* ---- the host (mm6_scene7.c and mm6_scene10.c have the same) ---- */
int mm6_ending7_begin(void)
{
    static const char *const k_part[] = {"castle", "flames", "bass", "bosses", "roll", "last"};
    const char *qa = getenv("MM6_ENDING7");
    if (!ready() || cyc_mod_isolated()) return 0;
    memset(&S, 0, sizeof S);
    S.phase = PH_PENDING;
    for (int i = 0; qa && i < 6; ++i) if (!strcmp(qa, k_part[i])) { part(i ? i - 1 : 0); if (i == 1) S.t = SONG - 1; }
    return 1;
}
static void back_to(uint16_t addr)                       /* the hook's RTS goes there */
{
    CycModRegs r;
    cyc_mod_regs(&r);
    const uint8_t s = (uint8_t)(r.s - 2);
    W(0x0100 + (uint8_t)(s + 1), (uint8_t)(addr - 1)); W(0x0100 + (uint8_t)(s + 2), (uint8_t)((addr - 1) >> 8));
    r.s = s;
    cyc_mod_set_regs(&r);
}
int mm6_ending7_on_map(void)                             /* 3B:BB4C: take MM6's castle map over */
{
    if (S.phase != PH_PENDING || cyc_mod_isolated()) return 0;
    for (int i = 0; i < 9; ++i) S.saved[i] = R(k_saved[i]);
    S.phase = PH_RUN;
    W(0xFD, 0);
    cyc_mod_io_write(0x2001, 0);
    for (int i = 0; i < 0x20; ++i) W(0x0360 + i, 0x0F);
    W(0x46, 1);
    W(0xDC, 0x1A);                                       /* MM6: its silent track */
    overlay();
    if (trace()) fprintf(stderr, "[ending7] starts\n");
    back_to(0xBB4F);
    return 1;
}
int mm6_ending7_on_wait(void)                            /* 3E:C5F6, from BB51: one frame */
{
    if (!mm6_ending7_active() || cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    const uint16_t lo = (uint16_t)(0x0100 + (uint8_t)(r.s + 1)), hi = (uint16_t)(0x0100 + (uint8_t)(r.s + 2));
    if ((R(lo) | R(hi) << 8) != 0xBB53) return 0;
    if (S.phase == PH_FIN) {
        for (int i = 0; i < 9; ++i) W(k_saved[i], S.saved[i]);
        for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
        W(0xFD, 0);
        W(0x48, 0x50);                                   /* the NMI turns rendering off */
        mm6_music7_stop();
        mm6_music7_sfx_stop(SE7_explosion4);
        if (trace()) fprintf(stderr, "[ending7] done after %u frames\n", (unsigned)S.frames);
        S.phase = PH_SELECT;
        overlay();
        W(lo, 0x9D); W(hi, 0xBB);                        /* after the wait: BB9E RTS */
    } else {
        ++S.frames;                                      /* the first two only let MM6's silent track in */
        if (S.frames == 3) {
            const char *skip = getenv("MM6_ENDING7_SKIP");
            if (S.part) mm6_music7_start(M7_ending);     /* (QA: a later part first) */
            for (int n = skip ? atoi(skip) : 0; n > 0; --n) if (step(0)) break;
        }
        if (S.frames > 2 && step(R(0x42) | R(0x43))) S.phase = PH_FIN;
        W(lo, 0x4E); W(hi, 0xBB);                        /* after the wait: BB4F again */
        cyc_mod_io_write(0x2001, 0);
    }
    r.a = 1;
    cyc_mod_set_regs(&r);
    return 1;
}
int mm6_ending7_on_select(void)                          /* 3E:CDC0 after it: MM6's stage select (CD41), MM7's page */
{
    if (S.phase != PH_SELECT || cyc_mod_isolated()) return 0;
    memset(&S, 0, sizeof S);
    W(0x51, 0);
    mm6_select_show_game(7);
    mm6_save_write();
    back_to(0xCD41);
    return 1;
}
int mm6_ending7_skip(int now)
{
    if (S.phase != PH_RUN) return 0;
    if (now) S.phase = PH_FIN;
    return 1;
}

/* ---- savestate ---- */
static int ss_get(uint8_t *out, int cap)
{
    if (S.phase == PH_OFF) return 0;
    if (cap < (int)sizeof S) return -1;
    S.version = VERSION;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len != (int)sizeof S) return 0;
    uint8_t s[sizeof S];
    int16_t typed;
    int32_t t;
    memcpy(s, in, sizeof s);
    memcpy(&typed, s + ((uint8_t *)&S.typed - (uint8_t *)&S), sizeof typed);
    memcpy(&t, s + ((uint8_t *)&S.t - (uint8_t *)&S), sizeof t);
    return s[0] == VERSION && s[1] >= PH_PENDING && s[1] <= PH_SELECT && s[2] <= OUT && s[3] <= FULL && s[4] <= 1 && typed >= 0 && typed < STAND && t >= -60 &&
           (s[2] == LAST || t <= UP_END);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    const int was = mm6_ending7_active();
    memset(&S, 0, sizeof S);
    if (len) memcpy(&S, in, sizeof S);
    if (was || mm6_ending7_active()) overlay();
    return 1;
}
void mm6_ending7_enable(int on) { s_on = on; memset(&S, 0, sizeof S); }
void mm6_ending7_register(void)
{
    nes_mod_register_savestate_hook("mm6.ending7", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.ending7", ss_valid);
}

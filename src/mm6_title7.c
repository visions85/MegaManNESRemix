/* [T7] Mega Man 7's opening and title as Rockman 7 FC has them (rm7fc.exe $4D2B1C the scene, $4D2E9C a frame of it), as the remix's
 * title: mm6_title.c picks a game at power-on; this paints over MM6's title loop, one frame per loop frame, as MM9's and MM10's do.
 *
 * The parts, in its frames (n counts from 1 in each; the numbers are the program's own):
 *   YEAR   the year, 450 frames, dark, then seven pictures of Dr. Wily's defeats, 150 frames each (song op1)
 *   PAPER  the last picture until 240, the newspaper 360-840, BUT... 900-1080 (the song fades out), the next words from 1110
 *   EIGHT  the eight robots, 100 frames each (song op2); at 400 its second words
 *   TOWN   the city attacked: an explosion every 5 frames until 540; Dr. Wily flies out from 240 on
 *   MEET   Mega Man from the right, Bass from the left, half a pixel a frame; WHO ARE YOU at 480; at 660 the title
 *   DARK   60 frames
 *   TITLE  the title and its song; without a choice for a while the opening comes again
 * A picture's colours of $80 and more come and go by the tables pc/fade.pc and pc/op_boss.pc; everything else by the screen's brightness, 16 steps.
 *
 * The remix's changes: English words, typed twice as fast (they are longer); its first screen (ROCKMAN 20th ANNIVERSARY) is left out; the
 * logo is Mega Man 9's (user, 2026-12-28: Rockman 7 FC's says ROCKMAN; no 7 either), from the player's title_usa.bin at run time, in MM7's colours, with
 * MM6's NES REMIX strip under it in the colours of its 7; the menu is the remix's (mm6_save.c owns it) in its letters with its cursor. */
#include "mm6_title7.h"
#include "mm6_lang.h"
#include "mm6_music7.h"
#include "mm6_rm7fc.h"
#include "mm6_scene9_int.h"
#include "mm6_title_logo.h"
#include "mm6_title_rock.h"
#include "mm6_title_part.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
void mm6_view_overlay_scene9(int on);                    /* mm6_view.c */
void mm6_save_title_menu(int *rows, int *row);           /* mm6_save.c: 0 rows = no menu yet */
const char *mm6_save_title_label(int i);

enum { YEAR, PAPER, EIGHT, TOWN, MEET, DARK, TITLE, OUT };
enum { X_NONE, X_YEAR, X_PLANS, X_ARREST, X_PEACE, X_BUT, X_LAB, X_WOKE, X_TOWN, X_WILY, X_BASS, X_WHO, TEXTS };
enum { FULL = 16, TYPE = 4, IDLE = 1800, PAD_START = 0x10, PIC_Y = 16, MENU_X = 48, MENU_Y = 128 };
static const struct { int16_t x, y; uint8_t whole; const char *s; } k_text[TEXTS] = {
    {0, 0, 0, ""}, {-1, 108, 1, "IN THE YEAR 20XX AD"},
    {32, 160, 0, "DR.WILY'S PLANS TO RULE\nTHE WORLD WERE STOPPED\nBY MEGA MAN EVERY TIME,"},
    {32, 160, 0, "AND WITH DR.WILY'S ARREST\nTHEY CAME TO AN END."},
    {32, 160, 0, "THE WORLD WAS AT PEACE\nONCE AGAIN, OR SO\nIT SEEMED."},
    {-1, 108, 1, "BUT..."},
    {32, 168, 0, "DR.WILY'S SEALED SECRET\nLABORATORY CAME BACK\nTO LIFE IN THE DARK"},
    {32, 168, 0, "AND WOKE EIGHT\nCOMBAT ROBOTS..."},
    {32, 168, 0, "THE ROBOTS ATTACKED THE\nCITY. IN THE CONFUSION,"},
    {32, 168, 0, "DR.WILY BROKE OUT\nOF PRISON."},
    {32, 160, 0, "MEGA MAN RUSHED IN, AND A\nSTRANGE ROBOT STOOD IN\nHIS WAY. HE CALLED\nHIMSELF BASS."},
    {32, 168, 0, "\"WHO ARE YOU!?\""}};
static const char *const k_eight[8] = {"op_freeze", "op_junk", "op_burst", "op_cloud", "op_spring", "op_slash", "op_shade", "op_turbo"};
static const uint16_t k_saved[9] = {0xFB, 0xFC, 0xFA, 0xF7, 0xF9, 0xF8, 0xF4, 0x069C, 0x069D};

static struct {                                          /* savestate record "mm6.title7" */
    uint8_t version, on, st, text, bright, down, prev, saved[9];
    uint16_t n, typed;
    uint32_t frames, t;
} T;
enum { VERSION = 1 };
static int trace(void) { static int v = -1; if (v < 0) v = getenv("MM6_TITLE_DEBUG") != NULL; return v; }

/* ---- the script ------------------------------------------------------------------------------------------- */
static void go(int st) { T.st = (uint8_t)st; T.n = 0; if (trace()) fprintf(stderr, "[title7] frame %u: part %d\n", (unsigned)T.frames, st); }
static void say(int x) { T.text = (uint8_t)x; T.typed = 0; }
static void light(void) { T.down = 0; T.bright = 0; }
static void dark(void) { T.down = 1; }
static void step(void)
{
    const int n = ++T.n;
    switch (T.st) {
    case YEAR:
        if (n == 1) { mm6_music7_start(M7_op1); say(X_YEAR); light(); }
        if (n == 450) dark();
        if (n == 480) { say(X_NONE); light(); }
        if (n == 480 + 2 * 150) say(X_PLANS);
        if (n == 480 + 6 * 150) say(X_ARREST);
        if (n == 480 + 6 * 150 + 149) go(PAPER);
        break;
    case PAPER:
        if (n == 240) dark();
        if (n == 360) { say(X_PEACE); light(); }
        if (n == 840) dark();
        if (n == 900) { say(X_BUT); light(); mm6_music7_fade_frames(120); }
        if (n == 1080) dark();
        if (n == 1110) { say(X_LAB); light(); }
        if (n == 1140) { mm6_music7_start(M7_op2); go(EIGHT); }
        break;
    case EIGHT:
        if (n == 400) say(X_WOKE);
        if (n == 770) dark();
        if (n == 799) { say(X_TOWN); light(); go(TOWN); }
        break;
    case TOWN:
        if (n == 210) say(X_WILY);
        if (n == 510) dark();
        if (n == 570) go(MEET);
        break;
    case MEET:
        if (n == 1) { say(X_BASS); light(); }
        if (n == 480) say(X_WHO);
        if (n == 660) go(DARK);
        break;
    case DARK:
        if (n == 1) { dark(); mm6_music7_stop(); }
        if (n == 60) { say(X_NONE); if (mm6_title_part() == MM6_INTRO_ONLY) mm6_title_over(); else go(TITLE); }
        break;
    case TITLE:
        if (n == 1) { light(); mm6_music7_start(M7_title); }
        if (n == IDLE) { dark(); mm6_music7_fade_frames(30); go(OUT); }
        break;
    default:
        if (n == 40) { mm6_music7_stop(); if (mm6_title_part() == MM6_TITLE_ONLY) mm6_title_over(); else go(YEAR); }
        break;
    }
    ++T.typed;
    if (T.down) { if (T.bright) --T.bright; }
    else if (T.bright < FULL) ++T.bright;
}

/* ---- the picture ------------------------------------------------------------------------------------------ */
static int s_warm;                                       /* the title: NES yellow $28 is greenish; Rockman 7 FC's own (its picture's palette) */
static uint32_t rgb(int c) { if (c == 0x28 && s_warm) return 0xFFE8D020u; return 0xFF000000u | cyc_render_color_value((uint8_t)c); }
static int plain(int v) { return v == 0x2D || v == 0x3D ? 0x00 : (v & 15) >= 13 ? 0x0F : v & 63; }
/* w x h px of a picture from (sx, sy) at (x, y); its colours $80 and up k frames into table c (NULL: as they are) */
static void draw(const char *name, int sx, int sy, int w, int h, int x, int y, const Rm7Cycle *c, int k)
{
    int W7, H7;
    const uint8_t *f = mm6_rm7_sheet(name, &W7, &H7);
    if (!f || sx + w > W7 || sy + h > H7) return;
    int col = c && c->frames ? k * c->n / c->frames : 0;
    if (c && col >= c->n) col = c->n - 1;
    for (int j = 0; j < h; ++j)
        for (int i = 0; i < w; ++i) {
            int v = f[(sy + j) * W7 + sx + i];
            if (v == 255) continue;
            if (v >= 128) {
                for (int r = 0; c && r < c->rows; ++r) if (c->c[r][0] == v) { v = c->c[r][col]; break; }
                v &= 63;
            }
            mm6_s9_argb(x + i, y + j, rgb(plain(v)));
        }
}
static int glyph(char c)
{
    return c >= 'A' && c <= 'Z' ? 65 + c - 'A' : c >= '0' && c <= '9' ? 128 + c - '0' : c == '.' ? 91 : c == '\'' ? 92 : c == '-' ? 93 : c == ',' ? 92 :
           c == '!' ? 196 : c == '?' ? 197 : c == '"' ? 192 : -1;
}
static void words(const char *s, int x, int y, int most)
{
    int at = x;
    while (*s && most > 0) {
        if (*s == '\n') { at = x; y += 10; ++s; continue; }
        if (*s & 0x80) {                                 /* Japanese (mm6_lang.c), the dots above */
            uint8_t b[16];
            (void)mm6_lang_dots(&s, b + 8, b);
            for (int k = 0; k < 128; ++k) if (b[k / 8] << k % 8 & 0x80) mm6_s9_argb(at + k % 8, y - 8 + k / 8, rgb(0x30));
            at += 8; --most;
            continue;
        }
        const int g = glyph(*s);
        if (g >= 0) draw("text", g % 16 * 8, g / 16 * 8, 8, 8, at, *s == ',' ? y + 5 : y, NULL, 0);   /* (its comma is Japanese: the apostrophe, lower) */
        at += 8; --most; ++s;
    }
}
static const Rm7Cycle *cycle(int boss)
{
    static Rm7Cycle c[2];
    static uint8_t got[2];
    if (!got[boss]) got[boss] = mm6_rm7_cycle(boss ? "op_boss" : "fade", &c[boss]) ? 1 : 2;
    return got[boss] == 1 ? &c[boss] : NULL;
}
/* m frames after a picture came; it goes from `out` on: how far into its table */
static int fade(const Rm7Cycle *c, int m, int out) { return !c ? 0 : m >= out ? (m - out < c->frames ? m - out : c->frames) : m < c->frames ? c->frames - m : 0; }
static uint32_t mix(uint32_t v) { v *= 0x9E3779B1u; v ^= v >> 15; v *= 0x85EBCA6Bu; return v ^ v >> 13; }

/* Mega Man 9's logo in MM7's colours: mm6_title9.c draws it in its own */
static uint16_t code9(int nes) { const uint32_t c = rgb(nes); return (uint16_t)((c >> 19 & 31) << 11 | (c >> 11 & 31) << 6 | (c >> 3 & 31) << 1); }
static uint16_t wedge7(void)                             /* the colour behind Rockman 7 FC's letters */
{
    int w, h;
    const uint8_t *f = mm6_rm7_sheet("op_title", &w, &h);
    return f && w > 60 && h > 72 ? code9(plain(f[72 * w + 60])) : 0;
}
static void logo(void)
{
    if (mm6_rock_on()) {                                 /* Rockman 7 FC's own */
        const uint16_t c[4] = {0, code9(0x28), code9(0x26), code9(0x16)};
        draw("op_title", 0, mm6_rock_up(7), 256, 84 - mm6_rock_up(7), 0, 0, NULL, 0);
        mm6_s9_black(0, 0, 256, 34 - mm6_rock_up(7));
        mm6_rock_finish(7, 0, 0, c, wedge7(), code9(0x30));
        return;
    }
    static const uint8_t k_as[][2] = {{1, 0x11}, {2, 0x21}, {3, 0x01}, {4, 0x16}, {5, 0x26}, {6, 0x26}, {7, 0x30}, {8, 0x28}, {10, 0x30}, {11, 0x16}};
    const uint16_t still[] = {72, 0, 0xFFFF, 0};
    mm6_s9_palette(F9_TITLE, 0);
    mm6_s9_colors(F9_TITLE, 0, 0, 1);
    for (unsigned i = 0; i < sizeof k_as / sizeof k_as[0]; ++i) mm6_s9_pal[1][k_as[i][0]] = code9(k_as[i][1]);
    mm6_s9_clip(0, 72);
    mm6_s9_screen(F9_TITLE, 0, 0, 0, 0, 0, 0, still, 256);
    mm6_s9_clip(0, P9_LINES);
    mm6_s9_black(201, 8, 256, 72);                       /* the 9 (the ® stays), as mm6_title9.c. Rockman 7 FC's 7 was tried there: the user wants none */
    mm6_s9_black(197, 46, 201, 72);
    const uint16_t c[4] = {0, code9(0x28), code9(0x26), code9(0x16)};
    for (int r = 0; r < 2; ++r)
        for (int k = 0; k < MM6_LOGO_COLS; ++k) mm6_s9_nes_tile(k_logo_chr[k_logo_nt[r][k] - MM6_LOGO_FIRST_TILE], 36 + k * 8, 72 + r * 8, c);
}
static void title(void)
{
    enum { FX = 148, FY = 98, FW = 84, FH = 104 };       /* him in op_title.bmp */
    int rows = 0, row = 0;
    s_warm = 1;
    logo();
    s_warm = 0;
    draw("op_title", FX, FY, FW, FH, FX, FY, NULL, 0);
    if (T.st != TITLE || T.bright < FULL) return;
    mm6_save_title_menu(&rows, &row);
    for (int i = 0; i < rows; ++i) words(mm6_tr(mm6_save_title_label(i)), MENU_X, MENU_Y + i * 16, 99);
    if (rows) draw("op_cursor", 0, 0, 4, 8, MENU_X - 8, MENU_Y + row * 16 - 1, NULL, 0);
}
void mm6_title7_picture(void)
{
    const int n = T.n, figures = !mm6_s9_plain_on();
    char name[16];
    mm6_s9_clear();
    if (!figures && T.st != TOWN) return;                /* [WIDE] beside them: only the city goes on */
    switch (T.st) {
    case YEAR:
        if (n >= 480) {
            const int k = (n - 480) / 150 + 1, m = (n - 480) % 150;
            snprintf(name, sizeof name, "op_wily%d", k > 7 ? 7 : k);
            draw(name, 0, 0, 192, 128, k == 7 ? 32 : k & 1 ? 0 : 64, PIC_Y, cycle(0), fade(cycle(0), m, k == 7 ? 9999 : 120));
        }
        break;
    case PAPER:
        if (n < 330) draw("op_wily7", 0, 0, 192, 128, 32, PIC_Y, cycle(0), fade(cycle(0), 9998, 9999) + (n >= 240 ? n - 240 : 0));
        else if (n >= 360 && n < 900) draw("op_newspaper", 0, 0, 256, 128, 0, PIC_Y, cycle(0), fade(cycle(0), n - 360, 9999));
        break;
    case EIGHT: {
        const int m = n % 100;
        if (n && n < 800 && m) draw(k_eight[n / 100], 0, 0, 128, 96, 64, 64, cycle(1), fade(cycle(1), m - 1, 69));
        break;
    }
    case TOWN:
        draw("op_town", 0, 0, 256, 128, 0, PIC_Y, NULL, 0);
        for (int j = n - n % 5; figures && j > 0 && n - j < 20; j -= 5) {
            const uint32_t h = mix((uint32_t)j);
            const int two = h & 1, c = (n - j) / 5 + (two ? 4 : 0);
            if (j < 540 && c < (two ? 7 : 4)) draw("op_mini", c % 4 * 16, c / 4 * 16, 16, 16, 32 + (int)(h >> 4) % 176, 32 + (int)(h >> 14) % 96, NULL, 0);
        }
        if (figures && n > 210) {
            const int f = n < 241 ? 0 : (n < 450 ? n : 449) - 240, c = 8 + n / 10 % 2;
            draw("op_mini", c % 4 * 16, c / 4 * 16, 16, 16, 256 - f * 3 / 2, 24, NULL, 0);
        }
        break;
    case MEET: {
        const int f = (n < 420 ? n : 419) / 2;
        draw("op_rock", 0, 0, 64, 64, f < 208 ? 256 - f : 48, 83, NULL, 0);
        draw("op_forte", 0, 0, 96, 64, f < 208 ? f - 96 : 112, 22, NULL, 0);
        break;
    }
    case TITLE: case OUT: title(); break;
    default: break;
    }
    if (figures && T.text && T.text < TEXTS) {
        const char *s = mm6_tr(k_text[T.text].s);
        words(s, k_text[T.text].x < 0 ? (256 - 8 * mm6_lang_cells(s, 0)) / 2 : k_text[T.text].x, k_text[T.text].y, k_text[T.text].whole ? 999 : T.typed / TYPE);
    }
    mm6_s9_fade(T.bright * 2);
}

/* ---- the host's calls (mm6_title.c), as mm6_scene10_title_* ----------------------------------------------- */
int mm6_title7_active(void) { return T.on; }
static void overlay(int on) { mm6_view_overlay_scene9(on); }
int mm6_title7_can_play(void)
{
    int w, h;
    return mm6_music7_ready() && mm6_s9_has(F9_TITLE) && mm6_rm7_sheet("op_title", &w, &h) && w == 256 && h == 224;
}
int mm6_title7_begin(void)
{
    if (!mm6_title7_can_play() || cyc_mod_isolated()) return 0;
    memset(&T, 0, sizeof T);
    for (int i = 0; i < 9; ++i) T.saved[i] = R(k_saved[i]);
    T.on = 1; T.prev = 0xFF;
    if (mm6_title_part() == MM6_TITLE_ONLY) go(TITLE);   /* [STYLE] another game's intro was before it */
    W(0xDC, 0x1A);                                       /* MM6: its silent track (not the title's) */
    overlay(1);
    return 1;
}
int mm6_title7_in_intro(void) { return T.on && (T.st != TITLE || T.bright < FULL); }
void mm6_title7_frame(uint8_t held)
{
    if (!T.on || cyc_mod_isolated()) return;
    overlay(1);                                          /* (back from MM6's options screen) */
    if (T.frames++ == 0) return;                         /* MM6's title asks for its silent track this frame: it would stop a song */
    const uint8_t pressed = (uint8_t)(held & ~T.prev);
    T.prev = held;
    if (T.st < DARK && (pressed & PAD_START)) go(DARK);
    step();
}
void mm6_title7_pause(void)                              /* MM6's own screen for a while */
{
    if (!T.on) return;
    for (int i = 0; i < 9; ++i) W(k_saved[i], T.saved[i]);
    overlay(0);
}
void mm6_title7_end(void)
{
    if (!T.on) return;
    for (int i = 0; i < 9; ++i) W(k_saved[i], T.saved[i]);
    W(0x48, 0x50);                                       /* the NMI turns rendering off */
    memset(&T, 0, sizeof T);
    overlay(0);
}

/* ---- savestate -------------------------------------------------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    if (!T.on) return 0;
    if (cap < (int)sizeof T) return -1;
    T.version = VERSION;
    memcpy(out, &T, sizeof T);
    return (int)sizeof T;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    return in && len == (int)sizeof T && in[0] == VERSION && in[1] == 1 && in[2] <= OUT && in[3] < TEXTS && in[4] <= FULL && in[5] <= 1;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    const int was = T.on;
    memset(&T, 0, sizeof T);
    if (len) memcpy(&T, in, sizeof T);
    if (was || T.on) overlay(T.on);
    return 1;
}
void mm6_title7_register(void)
{
    nes_mod_register_savestate_hook("mm6.title7", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.title7", ss_valid);
}

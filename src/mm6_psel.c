/* [PSEL] Who plays: Mega Man 10's PLAYER SELECT (user, 2026-12-23), after the save slot is chosen, for NEW GAME and CONTINUE.
 *
 * MM10's screen (object $800F5708, input $800F59C0, picture $800F5B2C; notes: tools/crossover/mm10/PLAYER_SELECT.md): a frame with
 * OK and BACK, a panel per character, and three rows: his name, OK, BACK. Data: the player's own game_lv_en.bin (screen 0 the
 * frame, 1-3 the panels) and the sprite sets $59 (cursors, arrows), $5A (names), $AD (the running help line). Nothing of them is
 * in here. MM10 leaves with a system message for Proto Man and Bass; that is not here.
 *
 * The remix's own: only characters the shop has sold can be reached (mm6_save.c gives the mask), the arrows show when there is
 * more than one, and after OK the picture stays black until MM6's stage select begins, over the title's last frames.
 *
 * Painted through mm6_scene9.c (its picture and drawing). State: savestate record "mm6.psel".
 *
 * [ZERO] A fourth panel (user, 2027-01-02): Zero, who is in none of the games (mm6_zero.c plays him). His
 * pictures are not read from a game (tools/crossover/zero); they are drawn over Mega Man's panel, its stripes turned green. */
#include "mm6_versions.h"
#include "mm6_psel.h"
#include "mm6_bass.h"
#include "mm6_char.h"
#include "mm6_lang.h"
#include "mm6_coop.h"
#include "mm6_net.h"
#include "mm6_scene10_int.h"
#include "mm6_zero.h"
#include "mm6_zero_art.h"
#include "mm6_music10.h"
#include "cyc_mod.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
void mm6_view_overlay_scene9(int on);         /* mm6_view.c */
int mm6_scene9_active(void);
int mm6_scene10_active(void);

enum { PAD_RIGHT = 0x01, PAD_LEFT = 0x02, PAD_DOWN = 0x04, PAD_UP = 0x08, PAD_START = 0x10, PAD_B = 0x40, PAD_A = 0x80 };
enum { FILE_SIZE = 26328 };
enum { SE_MOVE = 0x2E, SE_OK = 0x3B, SFX_MOVE = 0x32, SFX_TAKE = 0x33 };      /* MM10's; MM6's stand in without its sounds */
enum { SET_CURSOR = 0x59, SET_NAME = 0x5A, SET_HELP = 0xAD };
enum { WHO_ZERO = MM6_CHAR_ZERO, WHOS = MM6_CHARS };
enum { P_OFF, P_IN, P_RUN, P_OUT, P_BLACK };
enum { R_NAME, R_OK, R_BACK };
enum { BLACK_MAX = 240, HELP_WAIT = 60, HELP_STEP = 21, HELP_X = 40, HELP_Y = 200, HELP_TEXT = 1, PIECE = 128 };
static struct {
    uint8_t version, phase, who, mask, row, fade, pick;       /* pick: who + 1, 0 none */
    uint16_t t, help_t, black;                                /* t: the arrows' blink; help_t: since the row was chosen */
} S;
enum { SS_VERSION = 1 };
static uint8_t *s_file;

void mm6_psel_load(void)
{
    uint8_t *d = mm6_wii_file(10, FILE_SIZE, 0x867EB6D9u, NULL);
    if (!d) { fprintf(stderr, "[psel] Mega Man 10's game_lv_en.bin was not found, or is changed: a plain list of the players\n"); return; }
    mm6_net_file(0x867EB6D9u);
    mm6_s9_put_file(F10_PLAYER, d);
    free(s_file);
    s_file = d;
    mm6_s9_put_ja(F10_PLAYER, mm6_wii_file(10, FILE_SIZE, 0x8B2C4F0Du, NULL));   /* [JA] game_lv.bin: the Japanese game's */
}
int mm6_psel_ready(void) { return s_file && mm6_bass_ready(); }   /* (his sets come from the same archive as the cursor's) */
int mm6_psel_wanted(void)
{
    return !mm6_coop_enabled() && !mm6_net_locked() && !cyc_mod_isolated() && (!cyc_mod_headless() || getenv("MM6_SLOT_SCREEN"));
}
int mm6_psel_is_open(void) { return S.phase != P_OFF; }
void mm6_psel_pick(int who) { S.pick = (uint8_t)(who >= 0 && who < MM6_CHARS ? who + 1 : 0); }
static void overlay(void) { mm6_view_overlay_scene9(S.phase != P_OFF || mm6_scene9_active() || mm6_scene10_active()); }
void mm6_psel_overlay(void) { if (S.phase != P_OFF) overlay(); }
int mm6_psel_take(void)
{
    const int who = S.pick - 1;
    S.pick = 0;
    if (S.phase != P_OFF) { S.phase = P_OFF; overlay(); }
    return who;
}
static int choices(void) { int n = 0; for (int i = 0; i < WHOS; ++i) n += S.mask >> i & 1; return n; }

void mm6_psel_open(int who, int mask)
{
    memset(&S, 0, sizeof S);
    S.mask = (uint8_t)((mask | 1) & ((1 << MM6_CHARS) - 1));
    S.who = (uint8_t)(who >= 0 && who < MM6_CHARS && S.mask >> who & 1 ? who : MM6_CHAR_MEGA);
    S.phase = P_IN;
    overlay();
}
static void sound(int ten, uint8_t six) { if (!mm6_music10_sfx(ten)) W(0x00DC, six); }
static void to_row(int row) { if (S.row != row) S.help_t = 0; S.row = (uint8_t)row; }
static void input(uint8_t pressed)
{
    if (pressed & (PAD_A | PAD_START)) {
        sound(SE_OK, SFX_TAKE);
        if (S.row == R_NAME) to_row(R_OK); else S.phase = P_OUT;
    } else if (pressed & PAD_B) {
        if (S.row != R_BACK) { sound(SE_MOVE, SFX_MOVE); to_row(R_BACK); }
    } else if (pressed & (PAD_UP | PAD_DOWN)) {
        sound(SE_MOVE, SFX_MOVE);
        if (pressed & PAD_UP) to_row(S.row == R_BACK ? R_NAME : S.row == R_NAME ? R_OK : R_NAME);   /* OK and BACK are side by side */
        else to_row(S.row == R_NAME ? R_OK : R_NAME);
    } else if (pressed & (PAD_LEFT | PAD_RIGHT)) {
        if (S.row != R_NAME) { sound(SE_MOVE, SFX_MOVE); to_row(S.row == R_OK ? R_BACK : R_OK); return; }
        if (choices() < 2) return;
        do S.who = (uint8_t)((S.who + (pressed & PAD_RIGHT ? 1 : WHOS - 1)) % WHOS); while (!(S.mask >> S.who & 1));
        sound(SE_MOVE, SFX_MOVE);
    }
}
int mm6_psel_frame(uint8_t pressed)
{
    if (S.phase == P_OFF || cyc_mod_isolated()) return 0;
    W(0x05F6, 0x40); W(0x05DF, 6);                            /* MM6's demo timer held, as mm6_options.c */
    ++S.t;
    switch (S.phase) {
    case P_IN: if ((S.fade = (uint8_t)(S.fade + 2)) >= 32) { S.fade = 32; S.phase = P_RUN; } break;
    case P_RUN: ++S.help_t; input(pressed); break;
    case P_OUT:
        if (S.fade > 2) { S.fade = (uint8_t)(S.fade - 2); break; }
        S.fade = 0;
        if (S.row == R_BACK) { S.phase = P_OFF; overlay(); return -1; }
        mm6_psel_pick(S.who);
        S.phase = P_BLACK; S.black = BLACK_MAX;
        return 1;
    default: break;
    }
    return 0;
}
void mm6_psel_frame_end(void)
{
    if (S.phase != P_BLACK || cyc_mod_isolated()) return;
    if (!S.black || !--S.black) S.phase = P_OFF;              /* (the stage select should have come long ago) */
    overlay();
}

/* ---- the picture ------------------------------------------------------------------------------------ */
static void help_ja(void)                                     /* [JA] the same line in another language: MM10's files have it in English only. 46 letters at most */
{
    static const char *const k_help[3] = {"PLAYER SELECT: NAME", "PLAYER SELECT: OK", "PLAYER SELECT: BACK"};
    static const uint16_t k_white[4] = {0, 0xFFFF, 0xFFFF, 0xFFFF};
    const int round = PIECE * 3, moved = S.help_t < HELP_WAIT ? 0 : (S.help_t - HELP_WAIT) / HELP_STEP + 1;
    if (S.phase == P_IN) return;
    int x = HELP_X - 8 * moved % round;
    uint8_t t[16] = {0}, m[16] = {0};
    for (const char *s = mm6_tr(k_help[S.row]); mm6_lang_dots(&s, t + 8, m + 8); x += 8) {
        const int at = x < -8 ? x + round : x;
        if (at >= 256) continue;
        mm6_s9_nes_tile(t, at, HELP_Y + HELP_TEXT, k_white);
        mm6_s9_nes_tile(m, at, HELP_Y + HELP_TEXT - 8, k_white);
    }
}
static void help(void)                                        /* pieces of 128 px, 8 px to the left every 21 frames, round and round */
{
    static const uint8_t first[3] = {0, 0x0C, 0x0D}, pieces[3] = {4, 3, 3};
    const int n = pieces[S.row], moved = S.help_t < HELP_WAIT ? 0 : (S.help_t - HELP_WAIT) / HELP_STEP + 1;
    if (S.phase == P_IN) return;
    for (int i = 0; i < n; ++i) {
        int x = HELP_X + PIECE * i - 8 * moved;
        while (x < -PIECE) x += PIECE * n;
        if (x < 256) mm6_s9_sprite(S10(SET_HELP), first[S.row] * 4 + i, 0, x, HELP_Y, 0, 0);
    }
}
/* ---- [ZERO] his panel -------------------------------------------------------------------------------- */
const uint32_t *mm6_zero_portrait(int *w, int *h)
{
    static uint32_t px[ZERO_PORTRAIT_W * ZERO_PORTRAIT_H];
    static int done;
    *w = ZERO_PORTRAIT_W; *h = ZERO_PORTRAIT_H;
    for (; !done; done = 1) for (int i = 0; i < ZERO_PORTRAIT_W * ZERO_PORTRAIT_H; ++i) px[i] = k_zero_colors[k_zero_portrait[i]];
    return px;
}
static void zero_picture(const uint8_t *px, int w, int h, int x0, int y0, int y_end)
{
    for (int y = 0; y < h && y0 + y < y_end; ++y)
        for (int x = 0; x < w; ++x)
            if (px[y * w + x]) mm6_s9_argb(x0 + x, y0 + y, k_zero_colors[px[y * w + x]]);
}
static uint32_t green(uint32_t c)                             /* Mega Man's blues: the stripes only, not the cyan letters */
{
    const int r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255;
    return b > g + 40 ? 0xFF000000u | (uint32_t)r << 16 | (uint32_t)(b * 3 / 4) << 8 | (uint32_t)(g / 2) : c;
}
static void zero_panel(void)
{
    enum { STRIPES = 16, CLEAN = 33, FLOOR = 128, EDGE = 250,     /* rows of the panel (8 below on the screen); a column of stripes only */
           BASE = 107 };                                                 /* the moves' feet, as the others' */
    for (int y = CLEAN; y < FLOOR; ++y) { const uint32_t c = mm6_s9_at(EDGE, y); for (int x = 0; x < 256; ++x) mm6_s9_argb(x, y, c); }
    for (int y = STRIPES; y < FLOOR; ++y) for (int x = 0; x < 256; ++x) mm6_s9_argb(x, y, green(mm6_s9_at(x, y)));
    zero_picture(k_zero_portrait, ZERO_PORTRAIT_W, ZERO_PORTRAIT_H, 2, 32, FLOOR);
    zero_picture(k_zero_saber, ZERO_SABER_W, ZERO_SABER_H, 128, BASE - ZERO_SABER_H, FLOOR);
    zero_picture(k_zero_jump, ZERO_JUMP_W, ZERO_JUMP_H, 194 - ZERO_JUMP_W / 2, BASE - 27 - ZERO_JUMP_H, FLOOR);
    zero_picture(k_zero_dash, ZERO_DASH_W, ZERO_DASH_H, 226 - ZERO_DASH_W / 2, BASE - ZERO_DASH_H, FLOOR);
}
static void zero_name(void)                                   /* MM10 has no such name: the same letters' places */
{
    static const uint16_t k_white[4] = {0, 0xFFFF, 0xFFFF, 0xFFFF};
    uint8_t t[16] = {0};
    int x = 128 - 4 * 8 / 2;
    for (const char *s = "ZERO"; *s; ++s, x += 8)             /* MM9's letters */
        if (mm6_lang_pal_glyph(mm6_lang_pal(*s), t + 8)) mm6_s9_nes_tile(t, x, 140, k_white);
}
int mm6_psel_draw(void)
{
    if (S.phase == P_OFF) return 0;
    mm6_s9_clear();
    if (S.phase == P_BLACK || !s_file) return 1;
    mm6_s9_palette(F10_PLAYER, 0);
    mm6_s9_screen(F10_PLAYER, 0, 0, 0, 0, 0, 0, NULL, 0);
    mm6_s9_screen(F10_PLAYER, S.who == WHO_ZERO ? 1 : 1 + S.who, 0, 0, 2, 0, 0, NULL, 0);
    if (S.who == WHO_ZERO) zero_panel();
    if (mm6_lang() != MM6_LANG_ENGLISH) help_ja(); else help();
    if (S.who == WHO_ZERO) zero_name();
    else mm6_s9_sprite(S10(SET_NAME), (mm6_lang_rockman() ? 0 : 3) + S.who, S.t, 128, 144, 0, 0);
    if (choices() > 1 && (S.row != R_NAME || S.t & 16)) {
        mm6_s9_sprite(S10(SET_CURSOR), 0, S.t, 184, 140, 0, 0);
        mm6_s9_sprite(S10(SET_CURSOR), 0, S.t, 72, 140, 1, 0);
    }
    if (S.row == R_NAME) mm6_s9_sprite(S10(SET_CURSOR), 3, S.t, 120, 144, 0, 0);
    else mm6_s9_sprite(S10(SET_CURSOR), 2, S.t, S.row == R_OK ? 128 : 208, 180, 0, 0);
    mm6_s9_fade(S.fade);
    return 1;
}

/* ---- savestate -------------------------------------------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    if (S.phase == P_OFF && !S.pick) return 0;
    if (cap < (int)sizeof S) return -1;
    S.version = SS_VERSION;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len)
{
    return !len || (in && len == (int)sizeof S && in[0] == SS_VERSION && in[1] <= P_BLACK && in[2] < WHOS && (in[3] & 1) &&
                    in[3] < 1 << WHOS && in[4] <= R_BACK && in[5] <= 32 && in[6] <= MM6_CHARS);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) memcpy(&S, in, sizeof S); else memset(&S, 0, sizeof S);
    overlay();
    return 1;
}
void mm6_psel_power(void) { memset(&S, 0, sizeof S); overlay(); }
void mm6_psel_register(void)
{
    nes_mod_register_savestate_hook("mm6.psel", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.psel", ss_valid);
}

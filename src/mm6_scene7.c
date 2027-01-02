/* [MM7] The castle before each Wily stage, as Rockman 7 FC has it (rm7fc.exe $4DCFB8 the scene, $4DD260 a frame of it; F9 report c71852).
 *
 *   CASTLE  750 frames: the castle (wily_castle1) out of the dark, its song from 30 on; at 630 and 690 lightning: pc/wily_castle.pc has the black white every other step
 *   ROAD    it is night (wily_castle2). After 60 frames the road to the stage grows from the one before, 8 px every 4 frames, with a sound of its own. The roads before are there
 *   STAY    90 frames, then out
 * The five marks are there all the time (wily_mark: four balls and a skull), the one he goes to blinks, 10 frames and 10. A road is a word in the
 * program ($4DD178 on), one letter for 4 px of it: k_road. E and F have a second line beside it in between: a loop round a tower.
 *
 * Here: START goes on to the road, and from there out (there it cannot be left out).
 * Host: as mm6_scene10.c, through mm6_scene9.c's hook functions, its picture and drawing. State: "mm6.scene7". */
#include "mm6_scene7.h"
#include "mm6_music7.h"
#include "mm6_rm7fc.h"
#include "mm6_scene9_int.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_savestate.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
void mm6_view_overlay_scene9(int on);                    /* mm6_view.c */

enum { PH_OFF, PH_PENDING, PH_RUN, PH_FIN };
enum { CASTLE, ROAD, STAY, OUT };
enum { FULL = 16, SONG = 30, FLASH1 = 630, FLASH2 = 690, FLASH_N = 30, NIGHT = 750, WAITS = 60, STAYS = 90, HUSH = 5, PAD_START = 0x10, VERSION = 1 };
static const uint16_t k_saved[9] = {0xFB, 0xFC, 0xFA, 0xF7, 0xF9, 0xF8, 0xF4, 0x069C, 0x069D};
static struct {
    uint8_t version, phase, stage, part, bright, saved[9];
    int16_t t;                                           /* of the part */
    uint32_t frames;
} S;
static int s_on;
static int trace(void) { static int v = -1; if (v < 0) v = getenv("MM6_SCENE7_TRACE") != NULL; return v; }

static const uint8_t k_mark[5][2] = {{24, 168}, {72, 136}, {120, 72}, {168, 50}, {168, 152}};
static const struct { uint8_t x, y; const char *way; } k_road[4] = {
    {36, 174, "rrrrrrBuuuuuuuArrr"}, {84, 142, "rrrrBuuuuuuuuArBuuuuuuArrr"}, {126, 72, "uuArBuArrEuArrDdFrrr"}, {174, 62, "ddddddddddddddddddddddd"}};
static int road_done(void) { return 2 * (int)strlen(k_road[S.stage].way) <= S.t; }

static int ready(void)
{
    int w, h;
    return s_on && mm6_rm7_sheet("wily_castle1", &w, &h) && w == 256 && h == 224 && mm6_rm7_sheet("wily_castle2", &w, &h) && w == 256 && h == 224 &&
        mm6_rm7_sheet("wily_mark", &w, &h) && w == 64 && h == 64;
}
int mm6_scene7_wanted(void) { return ready(); }
int mm6_scene7_active(void) { return S.phase == PH_RUN || S.phase == PH_FIN; }
static void overlay(void) { mm6_view_overlay_scene9(mm6_scene7_active()); }

static void part(int p) { S.part = (uint8_t)p; S.t = 0; if (trace()) fprintf(stderr, "[scene7] frame %u: part %d\n", (unsigned)S.frames, p); }
static int step(int start)                               /* 1: over */
{
    switch (S.part) {
    case CASTLE:
        ++S.t;
        if (S.bright < FULL) ++S.bright;
        if (S.t == SONG || (start && S.t < SONG)) mm6_music7_start(M7_castle);
        if (S.t == FLASH1 || S.t == FLASH2) (void)mm6_music7_sfx(SE7_thunder);
        if (S.t >= NIGHT || start) { part(ROAD); S.t = -WAITS; }
        break;
    case ROAD:
        ++S.t;
        if (S.bright < FULL) ++S.bright;
        if (S.t >= 1) (void)mm6_music7_sfx(SE7_wilyroot);
        if (start) part(OUT); else if (S.t > 0 && road_done()) part(STAY);
        break;
    case STAY:
        ++S.t;
        if (S.t < HUSH) (void)mm6_music7_sfx(SE7_wilyroot); else if (S.t == HUSH) mm6_music7_sfx_stop(SE7_wilyroot);
        if (S.t >= STAYS || start) part(OUT);
        break;
    default:
        mm6_music7_sfx_stop(SE7_wilyroot);
        if (!S.bright) return 1;
        --S.bright;
    }
    return 0;
}

/* ---- the picture ---- */
static void put(const char *name, int sx, int sy, int w, int h, int x, int y, int black)   /* black: what its black is now */
{
    int W7, H7;
    const uint8_t *f = mm6_rm7_sheet(name, &W7, &H7);
    if (!f || sx + w > W7 || sy + h > H7) return;
    for (int j = 0; j < h; ++j) for (int i = 0; i < w; ++i) {
        const int v = f[(sy + j) * W7 + sx + i];
        if (v == 255) continue;
        const int c = v == 0x2D || v == 0x3D ? 0x00 : (v & 15) >= 13 ? black : v & 0x3F;   /* ($80 and up: as they are when the picture is there) */
        mm6_s9_argb(x + i, y + j, 0xFF000000u | cyc_render_color_value((uint8_t)c));
    }
}
static void road(int k, int letters)                     /* road k's first letters. Each: the picture's cell (in fours), where to; in a loop a second cell, so far below */
{
    static const struct { char c; uint8_t x, y, x2, y2, below; int8_t dx, dy; } k_way[9] = {
        {'r', 0, 16, 0, 16, 16, 4, 0}, {'u', 4, 16, 4, 16, 8, 0, -4}, {'d', 4, 16, 4, 16, 8, 0, 4}, {'A', 0, 24, 0, 20, 16, 4, 0}, {'B', 4, 24, 0, 0, 0, 0, -4},
        {'C', 0, 20, 0, 0, 0, 4, 0}, {'D', 4, 20, 4, 24, 16, 0, 4}, {'E', 0, 28, 0, 0, 0, 0, -4}, {'F', 4, 28, 0, 0, 0, 4, 0}};
    int x = k_road[k].x, y = k_road[k].y, loop = 0;
    for (const char *s = k_road[k].way; *s && letters-- > 0; ++s) {
        int i = 0;
        while (i < 8 && k_way[i].c != *s) ++i;
        loop = *s == 'E' ? 1 : *s == 'F' ? 0 : loop;
        put("wily_mark", k_way[i].x, k_way[i].y, 4, 4, x, y, 0x0F);
        if (loop && k_way[i].below) put("wily_mark", k_way[i].x2, k_way[i].y2, 4, 4, x, y + k_way[i].below, 0x0F);
        x += k_way[i].dx; y += k_way[i].dy;
    }
}
static int sky(void)                                     /* what is black now */
{
    static Rm7Cycle c;
    static int got;
    if (!got) got = mm6_rm7_cycle("wily_castle", &c) ? 1 : 2;
    const int f = S.part != CASTLE ? -1 : S.t >= FLASH2 ? S.t - FLASH2 : S.t - FLASH1;
    return got == 1 && c.frames && f >= 0 && f < c.frames ? c.c[0][f * c.n / c.frames] & 0x3F : 0x0F;
}
int mm6_scene7_lit(uint32_t *white)
{
    if (S.phase != PH_RUN || S.frames < 3 || sky() == 0x0F) return 0;
    *white = 0xFF000000u | cyc_render_color_value((uint8_t)sky());
    return 1;
}
int mm6_scene7_picture(void)
{
    if (!mm6_scene7_active()) return 0;
    mm6_s9_clear();
    if (S.phase == PH_FIN || S.frames < 3) return 1;
    if (S.part == CASTLE) put("wily_castle1", 0, 0, 256, 224, 0, 0, mm6_s9_plain_on() ? 0x0F : sky());   /* (the sides of a wide picture: mm6_scene7_lit) */
    else {
        put("wily_castle2", 0, 0, 256, 224, 0, 0, 0x0F);
        if (!mm6_s9_plain_on()) {
            for (int i = 0; i < S.stage; ++i) road(i, 99);
            road(S.stage, S.part == ROAD ? S.t > 0 ? S.t / 4 * 2 : 0 : 99);
            for (int i = 0; i < 5; ++i) put("wily_mark", 16 * ((i == 4) * 2 + (i == S.stage + 1 && S.frames % 20 < 10)), 0, 16, 16, k_mark[i][0], k_mark[i][1], 0x0F);
        }
    }
    mm6_s9_fade(S.bright * 2);
    return 1;
}

/* ---- the host (mm6_scene10.c has the same) ---- */
int mm6_scene7_begin(int stage)
{
    static int qa_done;
    const char *qa = getenv("MM6_SCENE7");
    if (!ready() || cyc_mod_isolated() || stage < 0 || stage > 3) return 0;
    memset(&S, 0, sizeof S);
    S.phase = PH_PENDING; S.stage = (uint8_t)stage;
    if (qa && *qa && !qa_done) { qa_done = 1; S.stage = (uint8_t)(atoi(qa) & 3); }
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
int mm6_scene7_on_map(void)                              /* 3B:BB4C: take MM6's castle map over */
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
    if (trace()) fprintf(stderr, "[scene7] before Wily %d\n", S.stage + 1);
    back_to(0xBB4F);
    return 1;
}
int mm6_scene7_on_wait(void)                             /* 3E:C5F6, from BB51: one frame */
{
    if (!mm6_scene7_active() || cyc_mod_isolated()) return 0;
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
        if (trace()) fprintf(stderr, "[scene7] done after %u frames\n", (unsigned)S.frames);
        S.phase = PH_OFF;
        overlay();
        W(lo, 0x9D); W(hi, 0xBB);                        /* after the wait: BB9E RTS */
    } else {
        ++S.frames;                                      /* the first two only let MM6's silent track in */
        if (S.frames == 3) {
            const char *skip = getenv("MM6_SCENE7_SKIP");
            for (int n = skip ? atoi(skip) : 0; n > 0; --n) if (step(0)) break;
        }
        if (S.frames > 2 && step((R(0x42) & PAD_START) != 0)) S.phase = PH_FIN;
        W(lo, 0x4E); W(hi, 0xBB);                        /* after the wait: BB4F again */
        cyc_mod_io_write(0x2001, 0);
    }
    r.a = 1;
    cyc_mod_set_regs(&r);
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
    return !len || (in && len == (int)sizeof S && in[0] == VERSION && in[1] <= PH_FIN && in[2] < 4 && in[3] <= OUT && in[4] <= FULL);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    const int was = mm6_scene7_active();
    memset(&S, 0, sizeof S);
    if (len) memcpy(&S, in, sizeof S);
    if (was || mm6_scene7_active()) overlay();
    return 1;
}
void mm6_scene7_enable(int on) { s_on = on; memset(&S, 0, sizeof S); }
void mm6_scene7_register(void)
{
    nes_mod_register_savestate_hook("mm6.scene7", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.scene7", ss_valid);
}

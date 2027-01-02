/* Title screen logo: MEGA MAN "VI" becomes MEGA MAN "NES REMIX".
 *
 * Hooks (observe only):
 *   3E:CEB3  the title menu, every frame (shared with mm6.save.title)
 *   3E:C5F6  the fade in before it (3E:CD06 JSR $CA89), its second step: still black. The strip and the menu go in here, or the VI,
 *            PRESS START and PASS WORD show for the 16 frames of the fade (user, 2026-12-30; issue 124)
 *
 * The (C)CAPCOM 1993 line (row 27) is taken out at the same time (user, 2026-12-30).
 *
 * When the title's nametable shows the stock VI (rows 12-17, columns 13-19, tiles $61-$7F) and the
 * VI's tiles are still loaded in CHR RAM, the VI is cleared and the NES REMIX strip
 * (src/mm6_title_logo.h, from tools/crossover/title/gen_title_logo.py) is drawn into the same tile
 * numbers, on the two rows under MEGA MAN, in the VI's palette (BG palette 2). Once replaced the
 * VI pattern is gone, so later frames do nothing until the title is drawn again. The four letter tiles
 * the NEW GAME / CONTINUE menu borrows (mm6_save.c picks the highest tiles the nametable does not show)
 * are never among $61-$7C: the strip uses those itself.
 *
 * Boot screens (mm6_title_frame, every frame end): START or A skips the copyright screen and the
 * CAPCOM logo. Both run on MM6's main thread (thread 0: status $21, wait counter $25, saved S $29),
 * parked by the frame wait 3E:C5F6 / one-frame yield 3E:C62B, which push A, X, Y over the JSR's
 * return address. While the thread waits ($21 = 1) that return address tells where it is:
 *   $CCE0  copyright wait (3E:CCDE, 120 frames); next comes JSR $D04E (logo), then JSR $F2AA (title)
 *   $D074 / $D088 / $D09A  the logo's waits (3E:D04E)
 * A press there makes the thread resume next frame ($25 = 1) at $D09D, the logo's own tail (fade out,
 * $03A0 = 0, RTS); from the copyright screen a second return address ($CCE3) is slipped under it so that
 * RTS goes on to the title, as if the logo had played. Nothing is kept between frames. Headless runs
 * (QA routes, which press START during the boot screens) skip nothing unless MM6_BOOT_SKIP=1.
 *
 * [VER] The version stands in the bottom left corner of every game's title while its menu is there (user, 2027-01-01). It is painted
 * over the finished picture, at the edge of a wide one, and isn't part of the console's state. The right corner has Mega Man 2's tower,
 * the left one is black in all nine.
 * Headless runs leave it out, so that pictures of two versions compare, unless MM6_TITLE_VERSION is set (to 1, or to another text).
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mm6_words.h"
#include "mm6_lang.h"
#include "cyc_mod.h"
#include "cyc_core.h"
#include "cyc_ring.h"
#include "cyc_render.h"
#include "mod_function_hooks.h"
#include "mm6_title_logo.h"
#include "mm6_title_rock.h"
#include "mm6_net.h"
#include "mm6_crossover.h"
#include "mm6_music.h"
#include "mm6_remix.h"
#include "mm6_save.h"
#include "mm6_options.h"
#include "mm6_upscreen.h"
#include "mm6_psel.h"
#include "mm6_proto.h"
#include "mm6_scene4.h"
#include "mm6_title2.h"
#include "mm6_title13.h"
#include "mm6_scene5.h"
#include "mm6_scene9.h"
#include "mm6_scene10.h"
#include "mm6_title7.h"
#include "mm6_music7.h"
#include "mm6_music10.h"
#include "mm6_music9.h"
#include "mm6_crossover5.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include "mm6_keep.h"
#include <time.h>

#define VI_ROW 12
#define VI_COL 13
static const uint8_t k_vi[6][7] = {
    {0x61, 0x62, 0x62, 0x62, 0x62, 0x62, 0x63},
    {0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A},
    {0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x00},
    {0x00, 0x71, 0x72, 0x73, 0x74, 0x70, 0x00},
    {0x00, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A},
    {0x00, 0x7B, 0x7C, 0x7D, 0x7E, 0x7C, 0x7F},
};
/* CHR of tile $62 (the VI's top edge) as the title loads it */
static const uint8_t k_vi_62[16] = {0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF,
                                    0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00};

static int host_title_frame(void);
static void remix_title_frame(void);
static void logo(void);
static int restart(void);
static void no_copyright(void);
static int foreign(void);
void mm6_save_title_draw(void);   /* mm6_save.c: the menu over PRESS START / PASS WORD */
static int on_title(uint16_t addr)
{
    (void)addr;
    if (mm6_upscreen_title()) return 0;                      /* a newer version: before the intro and the title */
    if (restart()) return 1;
    if (host_title_frame()) return 0;
    logo(); no_copyright();
    if (mm6_rock_on()) for (unsigned i = 0x200; i < 0x300; i += 4)      /* MEGA MAN's (R), a sprite */
        if (cyc_mod_peek((uint16_t)i) == 0x5B && cyc_mod_peek((uint16_t)(i + 1)) == 0x06 && cyc_mod_peek((uint16_t)(i + 3)) == 0xDC) cyc_mod_poke((uint16_t)i, 0xF8);
    remix_title_frame();
    return 0;
}
/* CA89 waits 4 frames a step, at $48 = $50, $40, ... $00: the first flushes MM6's queue (as in mm6_select.c, on_fade_wait) */
static int on_fade_wait(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_peek(0x0048) != 0x40 || foreign() || cyc_mod_isolated()) return 0;
    mm6_save_title_draw();
    logo(); no_copyright();
    return 0;
}
static void no_copyright(void)
{
    static const uint8_t line[12] = {0x0F, 0x05, 0x04, 0x0A, 0x05, 0x09, 0x08, 0x00, 0x01, 0x03, 0x03, 0x02}, blank[12] = {0};
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    if (ci && len >= 0x400 && !memcmp(ci + 27 * 32 + 6, line, sizeof line)) cyc_mod_ciram_upload(27 * 32 + 6, blank, sizeof blank);
}
static void write_now(uint16_t at, uint8_t v) { if (at < 0x2000) cyc_mod_chr_poke(at, v); else cyc_mod_ciram_upload(at & 0x3FF, &v, 1); }
static int rock_logo(const uint8_t *ci)                  /* the ROCKMAN titles (mm6_title_rock.c) */
{
    static const uint8_t k_pal[3] = {3, 1, 2};           /* (its third palette is the first once more, and free; the words go to the strip's: white there too) */
    if (!mm6_rock_on()) return 0;
    mm6_save_title_draw();                               /* first: the menu borrows tiles */
    const Mm6Rock *k = mm6_rock_draw(6, ci, 0, write_now, k_pal, 1, 2);
    if (!k) return 0;
    for (int i = 0; i < 3; ++i) { cyc_mod_poke((uint16_t)(0x036D + i), k->a[i]); cyc_mod_poke((uint16_t)(0x0365 + i), k->b[i]); cyc_mod_poke((uint16_t)(0x0369 + i), k->c[i]); }
    cyc_mod_poke(0x46, 1);
    return 1;
}
static void logo(void)
{
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    if (!ci || len < 0x400) return;
    for (int r = 0; r < 6; ++r)
        if (memcmp(ci + (VI_ROW + r) * 32 + VI_COL, k_vi[r], 7)) return;
    size_t chr_len = 0;
    const uint8_t *chr = cyc_chr_ram(&chr_len);                    /* CHR still the title's (not mid-load) */
    if (!chr || chr_len < 0x1000 || memcmp(chr + 0x62 * 16, k_vi_62, 16)) return;
    if (rock_logo(ci)) return;

    for (int t = 0; t < MM6_LOGO_TILES; ++t)
        for (int i = 0; i < 16; ++i)
            cyc_mod_chr_poke((uint16_t)((MM6_LOGO_FIRST_TILE + t) * 16 + i), k_logo_chr[t][i]);
    static const uint8_t blank[7] = {0};
    for (int r = 0; r < 6; ++r) cyc_mod_ciram_upload((size_t)(VI_ROW + r) * 32 + VI_COL, blank, 7);
    for (int r = 0; r < 2; ++r)
        cyc_mod_ciram_upload((size_t)(MM6_LOGO_ROW + r) * 32 + MM6_LOGO_COL, k_logo_nt[r], MM6_LOGO_COLS);
    /* palette 2 for the strip: attribute row 3 (tile rows 12-15), top quadrants of columns 8-11 and 20-23
     * (12-19 are already palette 2; the bottom quadrants of 20-23 hold the moon, palette 0) */
    const size_t attr = 0x3C0 + 3 * 8;
    const uint8_t a2 = (uint8_t)((ci[attr + 2] & 0xF0) | 0x0A), a5 = (uint8_t)((ci[attr + 5] & 0xF0) | 0x0A);
    cyc_mod_ciram_upload(attr + 2, &a2, 1);
    cyc_mod_ciram_upload(attr + 5, &a5, 1);
}


/* ---- [T] another game's intro and title as the remix's title (user, 2026-12-20) -------------------------------
 * At power-on one game is picked at random among those that can play their title here (MM6 itself always; MM4
 * with its ROM: mm6_title4.c). MM6 keeps running its own boot and title loop underneath; for another game:
 *   - MM6's own intro ("IN THE YEAR 20XX": JSR $CB28 / .byte $01 at 3E:CCE7; $F2AA before it is a bare RTS) is
 *     skipped: while thread 0 waits in the CAPCOM logo (3E:D04E) the logo's return address $CCE3 becomes $CCEA,
 *     so it returns to $CCEB, past that call (the boot skip below does the same);
 *   - from then until the title loop's first frame MM6's screen stays dark (mm6_title_dark: the NMI mask hook);
 *   - each frame of MM6's title loop (3E:CEB3, before its frame wait) plays one frame of the other game's title
 *     (its picture, music and menu look); MM6's own menu logic (mm6_save.c: rows, cursor, choice, the options
 *     and slot screens) stays in charge, and the other title draws its rows and cursor;
 *   - MM6's demo timer ($05DF/$05F6) is held: the other title has its own idle behaviour;
 *   - while the options or slot screen is open the other title waits, with MM6's scroll and mirroring back;
 *   - when the loop is left (a game starts) the other title ends at that frame's end.
 * QA: MM6_TITLE_GAME=N forces game N (headless runs keep MM6's title without it).
 * [INTRO] The remix's own title (game 6) has its own intro too (mm6_remix.c), in place of MM6's: the same skip and dark
 * wait, then it plays over MM6's title from the loop's first frame. MM6_STOCK_INTRO=1 keeps MM6's.
 * The first launch always has it (user, 2026-12-23): until "intro-seen" is in the settings file beside the save, power-on
 * picks game 6; from then on the pick is random. Headless runs only with MM6_FIRST_BOOT=1. */
enum { H_IDLE, H_SKIPPED, H_PENDING, H_RUN };   /* SKIPPED: the logo still plays, then PENDING (dark) */
static struct { uint8_t game, host, remix; } T;           /* savestate record "mm6.title"; remix: MM6's title comes after the remix's intro */
static int s_hooked;                                         /* the loop ran this frame (not state) */

static int can_play(int g)
{
    if (g == 6) return 1;
    if (g == 4) return mm6_crossover_mm4() && mm6_scene4_wanted();
    if (g == 2) return mm6_title2_can_play();
    if (g == 1 || g == 3) return mm6_title13_can_play(g);
    if (g == 5) return mm6_crossover_mm5() && mm6_scene5_wanted();
    if (g == 9) return mm6_scene9_wanted();
    if (g == 10) return mm6_scene10_title_can_play();
    if (g == 7) return mm6_title7_can_play();
    return 0;
}
static int dbg(void);
static int foreign(void);
static void host_end(void);
static int pick_game(unsigned salt)
{
    const char *e = getenv("MM6_TITLE_GAME");
    int g = e && *e ? atoi(e) : 0;
    if (!g && !cyc_mod_headless()) {
        static const int k_games[] = {1, 2, 3, 4, 5, 6, 7, 9, 10};
        int n = 0, ok[9];
        for (unsigned i = 0; i < sizeof k_games / sizeof k_games[0]; ++i) if (can_play(k_games[i])) ok[n++] = k_games[i];
        g = n ? ok[((unsigned)mm6_net_clock() + salt) % (unsigned)n] : 6;
    }
    return can_play(g) ? g : 6;
}
/* [INTRO] headless runs (QA routes) keep MM6's own intro unless MM6_TITLE_GAME=6 asks for the remix's */
static int own_intro(void)
{
    const char *e = getenv("MM6_TITLE_GAME");
    return !getenv("MM6_STOCK_INTRO") && (!cyc_mod_headless() || (e && atoi(e) == 6)) && mm6_remix_can_play();
}
static int first_launch(void)
{
    const char *e = getenv("MM6_TITLE_GAME");
    return !(e && *e) && !getenv("MM6_STOCK_INTRO") && (!cyc_mod_headless() || getenv("MM6_FIRST_BOOT")) && mm6_remix_can_play() && !mm6_save_intro_seen();
}
static int skips(void) { return foreign() || (T.game == 6 && T.remix); }   /* MM6's intro is not played */
void mm6_title_power(void)
{
    mm6_remix_stop();
    mm6_upscreen_due();
    memset(&T, 0, sizeof T);
    const int first = first_launch();
    T.game = first ? 6 : (uint8_t)pick_game(0);
    T.remix = (uint8_t)(first || own_intro());
    if (dbg()) fprintf(stderr, "[title] power: game %d%s\n", T.game, first ? ", the first launch" : "");
    if (T.game != 6) fprintf(stderr, "[title] game %d's title\n", T.game);
}
/* [POST] SAVE AND QUIT: MM6 goes back to its title (3E:CCEB, past its intro); a game is picked again, as at power-on,
 * and another game's title keeps MM6's screen dark until the title loop, as after the skipped intro */
void mm6_title_return(void)
{
    if (T.host == H_RUN) host_end();
    mm6_remix_stop();
    mm6_crossover_choose(-1);                                  /* no stage, as at power-on: the last one's moving colours and gimmicks went on over the title (Nitro Man's traffic) */
    mm6_upscreen_due();
    T.game = (uint8_t)pick_game((unsigned)cyc_ring_frame);
    T.host = foreign() ? H_PENDING : H_IDLE;
    if (dbg()) fprintf(stderr, "[title] frame %u: back to the title, game %d\n", (unsigned)cyc_ring_frame, T.game);
}
static int dbg(void) { static int d = -1; if (d < 0) d = getenv("MM6_TITLE_DEBUG") != NULL; return d; }
static int foreign(void) { return T.game && T.game != 6; }
int mm6_title_dark(void) { return T.host == H_PENDING && !mm6_upscreen_is_open(); }
int mm6_title_running(void) { return T.host == H_RUN; }   /* another game's title has the screen (its PPUMASK) */
int mm6_title_input_blocked(void)
{
    if (mm6_upscreen_holds()) return !mm6_upscreen_is_open();
    if (mm6_remix_blocking()) return 1;
    if (T.host != H_RUN) return 0;
    if (T.game == 4) return mm6_scene4_title_in_intro();
    if (T.game == 2) return mm6_title2_in_intro();
    if (T.game == 1 || T.game == 3) return mm6_title13_in_intro();
    if (T.game == 5) return mm6_scene5_title_in_intro();
    if (T.game == 9) return mm6_scene9_title_in_intro();
    if (T.game == 10) return mm6_scene10_title_in_intro();
    if (T.game == 7) return mm6_title7_in_intro();
    return 0;
}
int mm6_title_sfx(uint8_t id)
{
    if (T.host != H_RUN) return 0;
    if (T.game == 4) mm6_music_mm4_scene(id == 0x32 ? 0x2E : 0x2A);   /* MM4: cursor blip / confirm */
    if (T.game == 2) mm6_title2_sfx(id);
    if (T.game == 1 || T.game == 3) mm6_title13_sfx(id);
    if (T.game == 5) mm6_music_mm5_scene(id == 0x32 ? 0x27 : 0x28);   /* MM5: cursor / choice */
    if (T.game == 9) (void)mm6_music9_sfx(id == 0x32 ? SE9_CURSOR : SE9_SELECT);
    if (T.game == 10) (void)mm6_music10_sfx(id == 0x32 ? SE10_CURSOR : SE10_SELECT);
    if (T.game == 7) (void)mm6_music7_sfx(id == 0x32 ? SE7_select : SE7_start);
    return 1;
}
static void host_pause(void) { if (T.game == 4) mm6_scene4_title_pause(); if (T.game == 2) mm6_title2_pause(); if (T.game == 1 || T.game == 3) mm6_title13_pause(); if (T.game == 5) mm6_scene5_title_pause(); if (T.game == 9) mm6_scene9_title_pause(); if (T.game == 10) mm6_scene10_title_pause(); if (T.game == 7) mm6_title7_pause(); }
static void host_end(void)
{
    mm6_words_clear();
    if (T.game == 4) mm6_scene4_title_end();
    if (T.game == 2) mm6_title2_end();
    if (T.game == 1 || T.game == 3) mm6_title13_end();
    if (T.game == 5) mm6_scene5_title_end();
    if (T.game == 9) mm6_scene9_title_end();
    if (T.game == 10) mm6_scene10_title_end();
    if (T.game == 7) mm6_title7_end();
    T.host = H_IDLE;
    if (dbg()) fprintf(stderr, "[title] frame %u: the title ends\n", (unsigned)cyc_ring_frame);
}
/* 3E:CEB3: 1 when another game's title has this frame */
static int host_title_frame(void)
{
    if (!foreign() || cyc_mod_isolated()) return 0;
    s_hooked = 1;
    if (T.host != H_RUN) {
        mm6_words_clear();                                   /* (MM6's own menu, in Japanese) */
        if ((T.game == 4 && !mm6_scene4_title_begin()) || (T.game == 2 && !mm6_title2_begin()) ||
            ((T.game == 1 || T.game == 3) && !mm6_title13_begin(T.game)) || (T.game == 5 && !mm6_scene5_title_begin()) ||
            (T.game == 9 && !mm6_scene9_title_begin()) || (T.game == 10 && !mm6_scene10_title_begin()) || (T.game == 7 && !mm6_title7_begin())) {
            T.game = 6; T.host = H_IDLE; return 0;
        }
        T.host = H_RUN;
        if (dbg()) fprintf(stderr, "[title] frame %u: game %d's title runs\n", (unsigned)cyc_ring_frame, T.game);
    }
    cyc_mod_poke(0x05DF, 6); cyc_mod_poke(0x05F6, 0x40);      /* MM6's demo timer held */
    if (mm6_options_open() || mm6_psel_is_open()) { host_pause(); mm6_psel_overlay(); return 1; }   /* [PSEL] (MM9's and MM10's pause turns it off) */
    const uint8_t pad = cyc_mod_peek(0x0042), held = cyc_mod_peek(0x0040);
    if (T.game == 4) mm6_scene4_title_frame(pad, held);
    if (T.game == 2) mm6_title2_frame(held);
    if (T.game == 1 || T.game == 3) mm6_title13_frame();
    if (T.game == 5) mm6_scene5_title_frame(held);
    if (T.game == 9) mm6_scene9_title_frame(held);
    if (T.game == 10) mm6_scene10_title_frame(held);
    if (T.game == 7) mm6_title7_frame(held);
    return 1;
}
/* LOCALIZATION or LANGUAGE was changed in the options: the title once more. 3E:CE76, which this loop belongs to, returns to MM6's
 * fade-out (CA3D) and that to CCEB, the title's beginning, in place of CD15 */
static int restart(void)
{
    static int s_seen = -1;
    const int now = mm6_lang() | mm6_lang_rockman() << 4, was = s_seen;
    if (cyc_mod_isolated() || mm6_options_open() || mm6_psel_is_open()) return 0;
    s_seen = now;
    if (was < 0 || was == now || mm6_net_locked()) return 0;     /* (online it is English for both: nothing one computer does alone) */
    CycModRegs r;
    cyc_mod_regs(&r);
    const uint16_t lo = (uint16_t)(0x0100 | (uint8_t)(r.s + 1)), hi = (uint16_t)(0x0100 | (uint8_t)(r.s + 2));
    if ((cyc_mod_peek(lo) | cyc_mod_peek(hi) << 8) != 0xCD14) return 0;
    cyc_mod_poke(lo, 0xEA); cyc_mod_poke(hi, 0xCC);
    cyc_mod_poke((uint16_t)(0x0100 | r.s), 0xCA); cyc_mod_poke((uint16_t)(0x0100 | (uint8_t)(r.s - 1)), 0x3C);
    r.s = (uint8_t)(r.s - 2);
    cyc_mod_set_regs(&r);
    if (T.host == H_RUN) host_end();
    mm6_remix_stop();
    mm6_words_clear();
    T.host = foreign() ? H_PENDING : H_IDLE;
    if (dbg()) fprintf(stderr, "[title] frame %u: again, in another language\n", (unsigned)cyc_ring_frame);
    return 1;
}
/* [INTRO] 3E:CEB3 with MM6's own title: the remix's intro starts with the first frame after the dark wait */
static void remix_title_frame(void)
{
    if (T.game != 6 || !T.remix || cyc_mod_isolated()) return;
    s_hooked = 1;
    if (T.host == H_PENDING) {
        T.host = H_IDLE;
        mm6_remix_begin();
        mm6_save_intro_mark();
        if (dbg()) fprintf(stderr, "[title] frame %u: the remix's intro\n", (unsigned)cyc_ring_frame);
    }
    mm6_remix_frame(cyc_mod_peek(0x0040), mm6_options_open() || mm6_psel_is_open());
}
/* frame end: the loop left (a game starts) ends the other title */
static void host_frame_end(void)
{
    if (T.game == 6 && !s_hooked && !mm6_options_open()) mm6_remix_stop();
    if (T.host == H_RUN && !s_hooked && !mm6_options_open()) host_end();
    if (T.host == H_RUN && T.game == 2) mm6_title2_frame_end();
    if (T.host == H_RUN && (T.game == 1 || T.game == 3)) mm6_title13_frame_end();
    s_hooked = 0;
}
static int ss_get(uint8_t *out, int cap) { if (cap < (int)sizeof T) return -1; memcpy(out, &T, sizeof T); return (int)sizeof T; }
static int ss_valid(const uint8_t *in, int len) { return !len || (in && len == (int)sizeof T && in[1] <= H_RUN); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) memcpy(&T, in, sizeof T); else memset(&T, 0, sizeof T);
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_title_state)
{
    nes_mod_register_savestate_hook("mm6.title", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.title", ss_valid);
}

/* ---- [VER] the version, in the corner ------------------------------------------------------------------------- */
enum { VER_X = 8, VER_Y = 224, VER_MAX = 24, VER_INK = 0x10, VER_GONE = 2 };
static int s_ver_on;
static uint32_t s_ver_at;                                    /* the last frame with the menu */
static const char *version_text(void)
{
    static char text[VER_MAX + 2];
    if (!text[0]) {
        const char *e = getenv("MM6_TITLE_VERSION"), *v = e && *e && strcmp(e, "1") ? e : CYC_BUILD_VERSION;
        snprintf(text, sizeof text, "%s%.*s", *v >= '0' && *v <= '9' ? "V" : "", VER_MAX, v);
        for (char *p = text; *p; ++p) if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 32);
    }
    return text;
}
static void version_show(int on) { if (s_ver_on != on) { s_ver_on = on; mm6_view_overlay_title(on); } }
void mm6_title_menu(void)                                    /* mm6_save.c, each frame the title's own menu has the buttons */
{
    if (cyc_mod_isolated() || (cyc_mod_headless() && !getenv("MM6_TITLE_VERSION"))) return;
    s_ver_at = (uint32_t)cyc_ring_frame;
    version_show(1);
}
static void version_frame_end(void) { if (s_ver_on && (uint32_t)cyc_ring_frame - s_ver_at > VER_GONE) version_show(0); }
int mm6_title_version_paint(uint32_t *out, int width, int height)
{
    if (!s_ver_on || height != 240 || mm6_options_open() || mm6_psel_is_open() || mm6_upscreen_holds()) return 0;
    if (!out) return 1;
    /* with the picture, not before it: Mega Man 4's title is dark for its first second, Mega Man 6's comes out of a white flash */
    const int origin = cyc_render_native_origin(width);
    int lit = 0;
    const int end = VER_X + 8 * (int)strlen(version_text());
    for (int y = VER_Y; y < VER_Y + 8; ++y) for (int x = VER_X; x < end && x < width; ++x) if (out[y * width + x] & 0xE0E0E0u) return 1;
    for (int y = 16; y < VER_Y - 8 && !lit; ++y) for (int x = 0; x < 256 && !lit; ++x) lit = (out[y * width + origin + x] & 0xE0E0E0u) != 0;
    if (!lit) return 1;
    const uint32_t ink = 0xFF000000u | cyc_render_color_value(VER_INK);
    int x = VER_X;
    for (const char *t = version_text(); *t && x + 8 <= width; ++t, x += 8) {
        uint8_t g[8];
        if (mm6_options_glyph(*t, g)) for (int v = 0; v < 8; ++v) for (int u = 0; u < 8; ++u) if (g[v] << u & 0x80) out[(VER_Y + v) * width + x + u] = ink;
    }
    return 1;
}

static int s_on;
/* while thread 0 waits in the CAPCOM logo, another game's title: return past MM6's intro (CCE7) */
static void skip_intro(uint16_t sp)
{
    const uint16_t a = (uint16_t)(0x0100 | ((sp + 6) & 0xFF)), b = (uint16_t)(0x0100 | ((sp + 7) & 0xFF));
    if ((cyc_mod_peek(a) | cyc_mod_peek(b) << 8) != 0xCCE3) return;
    cyc_mod_poke(a, 0xEA);                                        /* RTS -> $CCEB: past JSR $CB28 #$01 (the intro) */
    T.host = H_SKIPPED;
    if (dbg()) fprintf(stderr, "[title] frame %u: MM6's intro skipped\n", (unsigned)cyc_ring_frame);
}
void mm6_title_frame(void)
{
    host_frame_end();
    version_frame_end();
    if (skips() && T.host == H_IDLE && cyc_mod_peek(0x0021) == 1) {
        const uint16_t sp = (uint16_t)(0x0100 | cyc_mod_peek(0x0029));
        const uint16_t ret = (uint16_t)(cyc_mod_peek((uint16_t)(0x0100 | ((sp + 4) & 0xFF))) |
                                        cyc_mod_peek((uint16_t)(0x0100 | ((sp + 5) & 0xFF))) << 8);
        if (ret == 0xD074 || ret == 0xD088 || ret == 0xD09A) skip_intro(sp);
    } else if (T.host == H_SKIPPED && cyc_mod_peek(0x0021) == 1) {   /* the logo over: dark until the title loop */
        const uint16_t sp = (uint16_t)(0x0100 | cyc_mod_peek(0x0029));
        const uint16_t ret = (uint16_t)(cyc_mod_peek((uint16_t)(0x0100 | ((sp + 4) & 0xFF))) |
                                        cyc_mod_peek((uint16_t)(0x0100 | ((sp + 5) & 0xFF))) << 8);
        if (ret != 0xD074 && ret != 0xD088 && ret != 0xD09A) T.host = H_PENDING;
    }
    if (!s_on || cyc_mod_peek(0x0021) != 1 || !(cyc_mod_peek(0x0042) & 0x90)) return;   /* START or A */
    const uint16_t sp = (uint16_t)(0x0100 | cyc_mod_peek(0x0029));
    const uint16_t ret = (uint16_t)(cyc_mod_peek((uint16_t)(0x0100 | ((sp + 4) & 0xFF))) |
                                    cyc_mod_peek((uint16_t)(0x0100 | ((sp + 5) & 0xFF))) << 8);
    const uint16_t tail = 0xD09D - 1;                                  /* RTS lands on the logo's fade out */
    if (ret == 0xCCE0) {                                               /* copyright: Y X A ret -> Y X A tail CCE3 */
        const uint8_t s0 = (uint8_t)(sp - 0x100), s1 = (uint8_t)(s0 - 2);
        for (int i = 1; i <= 3; ++i) cyc_mod_poke((uint16_t)(0x0100 | (uint8_t)(s1 + i)), cyc_mod_peek((uint16_t)(0x0100 | (uint8_t)(s0 + i))));
        cyc_mod_poke((uint16_t)(0x0100 | (uint8_t)(s1 + 4)), (uint8_t)tail);
        cyc_mod_poke((uint16_t)(0x0100 | (uint8_t)(s1 + 5)), (uint8_t)(tail >> 8));
        cyc_mod_poke((uint16_t)(0x0100 | (uint8_t)(s1 + 6)), skips() ? 0xEA : 0xE3);   /* after JSR $D04E (CCE4: $F2AA, an RTS, then MM6's intro at CCE7) */
        if (skips()) T.host = H_PENDING;
        cyc_mod_poke((uint16_t)(0x0100 | (uint8_t)(s1 + 7)), 0xCC);
        cyc_mod_poke(0x0029, s1);
    } else if (ret == 0xD074 || ret == 0xD088 || ret == 0xD09A) {     /* CAPCOM logo */
        cyc_mod_poke((uint16_t)(0x0100 | ((sp + 4) & 0xFF)), (uint8_t)tail);
        cyc_mod_poke((uint16_t)(0x0100 | ((sp + 5) & 0xFF)), (uint8_t)(tail >> 8));
    } else return;
    cyc_mod_poke(0x0025, 1);                                           /* wake next frame */
    cyc_mod_poke(0x0042, 0);                                           /* the press is used up */
}

static const char *const k_hooks[] = {"mm6.title.logo", "mm6.title.fade"};
void mm6_skip_enable(int on);   /* mm6_skip.c: hold A to skip an ending */
void mm6_title_enable(int on)
{
    mm6_skip_enable(on);
    s_on = on && (!cyc_mod_headless() || getenv("MM6_BOOT_SKIP"));
    for (unsigned i = 0; i < sizeof k_hooks / sizeof k_hooks[0]; ++i) nes_mod_set_function_hook_enabled(k_hooks[i], on);
}
void mm6_title_register(void)
{
    if (!nes_mod_register_function_entry_plugin("mm6.title.logo", 0xCEB3, on_title))
        fprintf(stderr, "[title] hook mm6.title.logo not registered\n");
    if (!nes_mod_register_function_entry_plugin("mm6.title.fade", 0xC5F6, on_fade_wait))
        fprintf(stderr, "[title] hook mm6.title.fade not registered\n");
}
/* (in every save state: mm6_keep.h) */
NES_MOD_CONSTRUCTOR(keep_mm6_title)
{
    MM6_KEEP("title.hooked", s_hooked);
}

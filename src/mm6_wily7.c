/* [MM7] Mega Man 7's Wily Castle: the flow (mm6_wily7.h; made after mm6_wily10.c).
 * State: savestate record "mm6.wily7"; beaten / flags / rematches in save version 33. */
#include "mm6_wily7.h"
#include "mm6_megal.h"
#include "mm6_enemies_ai.h"
#include "mm6_boss4w.h"   /* b4w_lock_input */
#include "mm6_coop.h"
#include "mm6_crossover9.h"
#include "mm6_crossover.h"
#include "mm6_save.h"
#include "mm6_scene7.h"
#include "mm6_ending7.h"
#include "mm6_select.h"
#include "mm6_bosses.h"
#include "mm6_weapons.h"
#include "cyc_mod.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#undef R
#undef W
#define R(a) cyc_mod_peek((uint16_t)(a))
#define W_(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define W W_
#define W1 MM6X_WILY7_FIRST
#define W4 (MM6X_WILY7_FIRST + 3)
#define F_CLEAR 0x80
#define REACHED 3                                        /* flags: the stage reached */
#define MAP_51 0x0C                                      /* $51 for MM6's castle-map screen, where mm6_scene7.c plays */
enum { MAP = 3 };                                        /* S.warp: the castle's picture is on, the stage after it */
enum { JINGLE = 240 };                                   /* frames of the fanfare before he leaves (TStageClear $487858: 240 to 480) */

static struct {
    uint8_t version;
    uint8_t beaten, flags, refights;
    uint8_t live;                                        /* a castle stage is loaded and playing */
    uint8_t warp;                                        /* 1 the $F0 = 2 now is a warp, not a death; 2 its load, 3 (MAP) */
    uint8_t stage;                                       /* the stage of `frames` */
    uint8_t won;                                         /* the boss is down: 1 its end is seen out, 2 the fanfare, 3 he leaves */
    uint16_t down;                                       /* frames left of that */
    uint16_t frames;                                     /* since the stage started (deaths do not reset it) */
} S;
#define SS_VERSION 1
static int s_on;
static int cur(void) { return mm6_crossover_current(); }
static int trace(void) { static int t = -1; if (t < 0) t = getenv("MM6_WILY7_TRACE") != NULL; return t; }

uint8_t mm6_wily7_beaten(void) { return S.beaten; }
uint8_t mm6_wily7_flags(void) { return S.flags; }
uint8_t mm6_wily7_refights(void) { return S.refights; }
void mm6_wily7_set_progress(uint8_t beaten, uint8_t flags, uint8_t refights) { S.beaten = beaten & 15; S.flags = (uint8_t)(flags & (F_CLEAR | REACHED)); S.refights = refights; }
void mm6_wily7_set_refights(uint8_t mask) { S.refights = mask; }
int mm6_wily7_cleared(void) { return (S.flags & F_CLEAR) != 0; }
void mm6_wily7_leave(void) { S.live = S.warp = S.stage = S.won = 0; S.down = S.frames = 0; mm6_wily7h_leave(); }
int mm6_wily7_unlocked(void)
{
    return s_on && (mm6_bosses_clears7() == 0xFF || getenv("MM6_WILY7_OPEN")) && mm6_crossover_stage_ready(W1);
}
static int entry_stage(void)
{
    int w = S.flags & REACHED;
    while (w > 0 && !mm6_crossover_stage_ready(W1 + w)) --w;
    return W1 + w;
}
int mm6_wily7_cell_stage(int cell) { return cell == 4 && mm6_wily7_unlocked() ? entry_stage() : -1; }
static void reached(int k)
{
    S.flags = (uint8_t)((S.flags & F_CLEAR) | (k - W1));
    mm6_save_write();
}
uint8_t mm6_wily7_enter(int k)
{
    S.live = S.warp = S.won = 0; S.down = 0;
    if (!mm6_scene7_begin(k - W1)) return 0;
    S.warp = MAP;
    return MAP_51;
}
void mm6_wily7_boss_down(int k, int hold)
{
    if (!s_on || k != cur() || !mm6x_is_wily7(k) || S.won) return;
    S.won = 1; S.down = (uint16_t)(hold < 1 ? 1 : hold);
    fprintf(stderr, "[wily7] stage %d: boss down\n", k);
}
int mm6_wily7_won(int k) { return s_on && k == cur() && S.won; }
void mm6_wily7_warp(int k, int page)
{
    if (!s_on || k != cur() || !mm6x_is_wily7(k) || !S.live) return;
    S.live = 0; S.warp = 1;
    W_(0x0684, page); W_(0x0685, 0); W_(0x0686, 0);
    W_(0xF0, 2);
    if (trace()) fprintf(stderr, "[wily7] stage %d: warp to page %d\n", k, page);
}
void mm6_wily7_beam_out(void)                            /* MM6's teleport out on slot 0 (as mm6_boss4w.c's) */
{
    const int air = R(0x05C8) != 0 || R(0x05B1) != 0 || R(0x94) > 2;
    W_(0x060D, 0); W_(0x0624, 0);
    W_(0x05DF, 0); W_(0x05F6, 0); W_(0x05B1, 0); W_(0x05C8, 0);
    W_(0x0413, 0x92); W_(0x042A, air ? 0x08 : 0x3A);
    mm6_coop_lead();
}

/* ---- from mm6_exit.c's hooks ------------------------------------------------------------------ */
static void go(uint16_t addr)                            /* the hook's RTS goes to addr (as mm6_exit.c) */
{
    CycModRegs r;
    cyc_mod_regs(&r);
    uint8_t s = (uint8_t)(r.s - 2);
    W_(0x0100 + (uint8_t)(s + 1), (uint8_t)(addr - 1));
    W_(0x0100 + (uint8_t)(s + 2), (uint8_t)((addr - 1) >> 8));
    r.s = s;
    cyc_mod_set_regs(&r);
}
int mm6_wily7_result(void)
{
    const int k = cur();
    if (!s_on || k < 0 || R(0x51) != 0 || !mm6x_is_wily7(k)) return 0;
    if (R(0xF0) == 1 && !S.warp && k == W4) { S.live = 1; if (!mm6_wily7h_risen()) S.live = 0; }
    S.live = S.won = 0; S.down = 0;
    mm6_wily7h_result();
    if (S.warp) { S.warp = 2; return 0; }
    if (R(0xF0) != 1) return 0;                          /* a death: MM6 reloads at $0684 */
    if (mm6_megal_clear()) return 0;                     /* [MG] the run's next stage */
    S.beaten |= (uint8_t)(1u << (k - W1));
    int nk = k + 1;
    while (nk <= W4 && !mm6_crossover_stage_ready(nk)) ++nk;
    if (nk > W4) {                                       /* the castle is cleared: from Wily 1 next time */
        S.flags = F_CLEAR; S.refights = 0;
        mm6_save_write();
        fprintf(stderr, "[wily7] castle cleared\n");
        if (mm6_ending7_begin()) { W_(0x51, MAP_51); W_(0xF0, 4); return 0; }   /* then MM7's select page */
        mm6_select_show_game(7);
        W_(0xF0, 0); W_(0x48, 0x50);                     /* CA3D's faded-out level */
        go(0xCD41);
        return 1;
    }
    fprintf(stderr, "[wily7] stage %d clear -> stage %d\n", k, nk);
    mm6_crossover_choose(nk);
    W_(0x0684, 0); W_(0x0685, 0); W_(0x0686, 0);
    S.frames = 0; S.stage = (uint8_t)nk;
    for (int i = 0; i < 64 && mm6_weapons_refill_all(1); ++i) mm6_weapons_refill_all(0);
    reached(nk);
    if (mm6_scene7_begin(nk - W1)) { S.warp = MAP; W_(0x51, MAP_51); W_(0xF0, 4); return 0; }
    W_(0xF0, 2);                                         /* MM6's death exit: CD4C loads at page $0684, no life lost */
    return 0;
}
void mm6_wily7_stage_begin(void)
{
    const int k = cur();
    if (!s_on) return;
    if (S.warp == MAP && R(0x51) == MAP_51) W_(0x51, 0);   /* after the map: stage 0's slot */
    if (k < 0 || !mm6x_is_wily7(k) || R(0x51) != 0) { S.live = 0; return; }
    if (S.stage != k) { S.stage = (uint8_t)k; S.frames = 0; }
    if ((S.flags & REACHED) != k - W1) reached(k);
    S.live = 1; S.won = 0; S.down = 0;
    if (k == W4) { mm6_wily7h_loaded(S.warp == 2); W_(0x0642, 0); }   /* (he died in a boss fight: with the bar on MM6 would draw its boss door at the left edge) */
    S.warp = 0;
    if (trace()) fprintf(stderr, "[wily7] stage %d loads at page %d (beaten %02X flags %02X rematches %02X)\n", k, R(0x0684), S.beaten, S.flags, S.refights);
}
/* the boss is down: its end, the fanfare while he stands still, and he beams away ($F0 = 1) */
static void won(void)
{
    if (S.won == 3) mm6_beam_keep();
    if (S.won > 1) mm6_coop_script();
    if (S.won == 2) b4w_lock_input(1);
    if (S.down && --S.down) return;
    if (S.won == 1) {
        if (R(0x03E5) & 0x80) return;      /* (he died with it) */
        S.won = 2; S.down = JINGLE; SOUND(0x13); W_(0x0642, 0);
    } else if (S.won == 2 && R(0x94) != 7) {             /* (standing first) */
        S.won = 3; b4w_lock_input(0); mm6_wily7_beam_out();
        if (trace()) fprintf(stderr, "[wily7] he leaves\n");
    }
}
void mm6_wily7_frame(void)
{
    if (!s_on || cyc_mod_isolated()) return;
    mm6_wily7h_frame();
    const int k = cur();
    if (k < 0 || !mm6x_is_wily7(k) || R(0x51) != 0 || !S.live || R(0xF0) != 0) return;
    if (S.frames < 0xFFFF) ++S.frames;
    const int s = mm6x_x9_stage(k), page = R(0x046F);
    if (R(0x03A0) == 3 && (R(0x0684) == page || !page) && !R(0x56)) {   /* he comes down: at Rockman 7 FC's x */
        const int x = mm6x9_start_x(s, page);
        if (x && R(0x0486) != x && !mm6_wily7h_landing()) { W_(0x0486, x); W_(0x9F, x); }
    }
    static int clear_at = -1;
    if (clear_at < 0) { const char *e = getenv("MM6_WILY7_CLEAR"); clear_at = e ? atoi(e) : 0; }
    if (clear_at > 0 && S.frames == clear_at) { W_(0xF0, 1); S.live = 0; return; }
    if (S.won) won();
}

/* ---- savestate -------------------------------------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < (int)sizeof S) return -1;
    S.version = SS_VERSION;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && len == (int)sizeof S && in[0] == SS_VERSION); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&S, 0, sizeof S);
    if (len) memcpy(&S, in, sizeof S);
    return 1;
}
void mm6_wily7_enable(int on)
{
    s_on = on;
    mm6_wily7h_enable(on);
    mm6_wily7_leave();                                    /* (the progress is the save's, loaded at the title) */
}
void mm6_wily7_register(void)
{
    mm6_wily7h_register();
    nes_mod_register_savestate_hook("mm6.wily7", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wily7", ss_valid);
}

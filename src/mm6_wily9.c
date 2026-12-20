/* [MM9] Mega Man 9's Wily Castle: the flow (mm6_wily9.h; the pattern is mm6_wily5.c's, whose head comment has MM6's main loop).
 * State: savestate record "mm6.wily9"; beaten / flags / rematches in save version 18. */
#include "mm6_wily9.h"
#include "mm6_wily9h.h"
#include "mm6_crossover.h"
#include "mm6_bosses.h"
#include "mm6_save.h"
#include "mm6_select.h"
#include "mm6_weapons.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W_(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define W1 MM6X_WILY9_FIRST
#define W4 (MM6X_WILY9_FIRST + 3)
#define F_CLEAR 0x80

static struct {
    uint8_t version;
    uint8_t beaten, flags, refights;
    uint8_t live;                                        /* a castle stage is loaded and playing */
    uint8_t warp;                                        /* 1 the $F0 = 2 now is a warp, not a death; 2 its load */
    uint8_t stage;                                       /* the stage of `frames` */
    uint16_t down;                                       /* frames left until the clear (0 none) */
    uint16_t frames;                                     /* since the stage started (deaths do not reset it) */
} S;
#define SS_VERSION 1
static int s_on;
static int cur(void) { return mm6_crossover_current(); }
static int trace(void) { static int t = -1; if (t < 0) t = getenv("MM6_WILY9_TRACE") != NULL; return t; }

uint8_t mm6_wily9_beaten(void) { return S.beaten; }
uint8_t mm6_wily9_flags(void) { return S.flags; }
uint8_t mm6_wily9_refights(void) { return S.refights; }
void mm6_wily9_set_progress(uint8_t beaten, uint8_t flags, uint8_t refights)
{
    S.beaten = beaten & 15; S.flags = (uint8_t)(flags & (F_CLEAR | 3)); S.refights = refights;
}
void mm6_wily9_set_refights(uint8_t mask) { S.refights = mask; }
int mm6_wily9_cleared(void) { return (S.flags & F_CLEAR) != 0; }
void mm6_wily9_leave(void) { S.live = S.warp = S.stage = 0; S.down = S.frames = 0; mm6_wily9h_leave(); }
int mm6_wily9_unlocked(void)
{
    return s_on && (mm6_bosses_beaten9() == 0xFF || getenv("MM6_WILY9_OPEN")) && mm6_crossover_stage_ready(W1);
}
int mm6_wily9_entry_stage(void)
{
    int w = S.flags & 3;
    while (w > 0 && !mm6_crossover_stage_ready(W1 + w)) --w;
    return W1 + w;
}
int mm6_wily9_cell_stage(int cell)
{
    if (cell != 4) return -2;
    return mm6_wily9_unlocked() ? mm6_wily9_entry_stage() : -1;
}
static void reached(int k)
{
    S.flags = (uint8_t)((S.flags & F_CLEAR) | (k - W1));
    mm6_save_write();
}
void mm6_wily9_boss_down(int k, int hold)
{
    if (!s_on || k != cur() || !mm6x_is_wily9(k) || S.down) return;
    S.down = (uint16_t)(hold < 1 ? 1 : hold);
    fprintf(stderr, "[wily9] stage %d: boss down\n", k);
}
void mm6_wily9_warp(int k, int page)
{
    if (!s_on || k != cur() || !mm6x_is_wily9(k) || !S.live) return;
    S.live = 0; S.warp = 1;
    W_(0x0684, page); W_(0x0685, 0); W_(0x0686, 0);
    W_(0xF0, 2);
    if (trace()) fprintf(stderr, "[wily9] stage %d: warp to page %d\n", k, page);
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
int mm6_wily9_result(void)
{
    const int k = cur();
    if (!s_on || k < 0 || R(0x51) != 0 || !mm6x_is_wily9(k)) return 0;
    S.live = 0; S.down = 0;
    mm6_wily9h_result();
    if (S.warp) { S.warp = 2; return 0; }
    if (R(0xF0) != 1) return 0;                          /* a death: MM6 reloads at $0684 */
    S.beaten |= (uint8_t)(1u << (k - W1));
    int nk = k + 1;
    while (nk <= W4 && !mm6_crossover_stage_ready(nk)) ++nk;
    if (nk > W4) {                                       /* the castle is cleared: from Wily 1 next time */
        S.flags = F_CLEAR; S.refights = 0;
        mm6_save_write();
        fprintf(stderr, "[wily9] castle cleared\n");
        mm6_select_show_game(9);
        W_(0xF0, 0); W_(0x48, 0x50);                     /* CA3D's faded-out level */
        go(0xCD41);
        return 1;
    }
    fprintf(stderr, "[wily9] stage %d clear -> stage %d\n", k, nk);
    mm6_crossover_choose(nk);
    W_(0x0684, 0); W_(0x0685, 0); W_(0x0686, 0);
    S.frames = 0; S.stage = (uint8_t)nk;
    for (int i = 0; i < 64 && mm6_weapons_refill_all(1); ++i) mm6_weapons_refill_all(0);
    reached(nk);
    W_(0xF0, 2);                                         /* MM6's death exit: CD4C loads at page $0684, no life lost */
    return 0;
}
void mm6_wily9_stage_begin(void)
{
    const int k = cur();
    if (!s_on) return;
    if (k < 0 || !mm6x_is_wily9(k) || R(0x51) != 0) { S.live = 0; return; }
    if (S.stage != k) { S.stage = (uint8_t)k; S.frames = 0; }
    if ((S.flags & 3) != k - W1) reached(k);
    S.live = 1; S.down = 0;
    if (k == W4) mm6_wily9h_loaded(S.warp == 2);
    S.warp = 0;
    if (k != W1) W_(0x0642, 0);                          /* he died in a boss fight: with the bar on MM6 would draw its boss door at the left edge, but only Wily 1 has one */
    if (trace()) fprintf(stderr, "[wily9] stage %d loads at page %d (beaten %02X flags %02X rematches %02X)\n", k, R(0x0684), S.beaten, S.flags, S.refights);
}
void mm6_wily9_frame(void)
{
    if (!s_on || cyc_mod_isolated()) return;
    mm6_wily9h_frame();
    const int k = cur();
    if (k < 0 || !mm6x_is_wily9(k) || R(0x51) != 0 || !S.live || R(0xF0) != 0) return;
    if (S.frames < 0xFFFF) ++S.frames;
    if (k == W1 + 2 && R(0x0684) == 26 && R(0x046F) == 26 && R(0x03A0) == 3 && R(0x0486) != 0x50) { W_(0x0486, 0x50); W_(0x9F, 0x50); }   /* Wily 3's second restart: beside the shutter, at MM9's x */
    static int clear_at = -1;
    if (clear_at < 0) { const char *e = getenv("MM6_WILY9_CLEAR"); clear_at = e ? atoi(e) : 0; }
    if ((S.down && !--S.down) || (clear_at > 0 && S.frames == clear_at)) { W_(0xF0, 1); S.live = 0; }
}

/* no boss intro screen (3C:80C5, far call from 3F:F1A8; as mm6_hub.c) */
static int on_boss_show(uint16_t addr)
{
    (void)addr;
    return s_on && !cyc_mod_isolated() && mm6x_is_wily9(cur()) && R(0x51) == 0;   /* RTS */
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
void mm6_wily9_enable(int on)
{
    s_on = on;
    mm6_wily9h_enable(on);
    mm6_wily9_leave();                                   /* (the progress is the save's, loaded at the title) */
    nes_mod_set_function_hook_enabled("mm6.wily9.boss-show", on);
}
void mm6_wily9_register(void)
{
    nes_mod_register_function_entry_plugin("mm6.wily9.boss-show", 0x80C5, on_boss_show);
    mm6_wily9h_register();
    nes_mod_register_savestate_hook("mm6.wily9", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wily9", ss_valid);
}

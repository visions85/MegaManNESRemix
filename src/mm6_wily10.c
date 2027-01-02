/* [MM10] Mega Man 10's Wily Castle: the flow (mm6_wily10.h; made after mm6_wily9.c), with its story, castle map and ending (mm6_scene10.c).
 * State: savestate record "mm6.wily10"; beaten / flags / rematches in save version 24. */
#include "mm6_wily10.h"
#include "mm6_megal.h"
#include "mm6_crossover9.h"
#include "mm6_crossover.h"
#include "mm6_char.h"
#include "mm6_save.h"
#include "mm6_scene10.h"
#include "mm6_select.h"
#include "mm6_bosses.h"
#include "mm6_weapons.h"
#include "cyc_mod.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W_(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define W1 MM6X_WILY10_FIRST
#define W4 (MM6X_WILY10_FIRST + 3)
#define W5 (MM6X_WILY10_FIRST + 4)
#define F_CLEAR 0x80
#define F_STORY 0x40                                     /* flags: the story before the castle was shown */
#define F_FOUR 0x10                                      /* ... the scene after four masters */
#define F_CURE 0x20                                      /* ... Proto Man's illness, after Wily 1 */
#define F_SCENES (F_STORY | F_FOUR | F_CURE)
#define MAP_51 0x0C
#define REACHED 7                                        /* flags: the stage reached */

static struct {
    uint8_t version;
    uint8_t beaten, flags, refights;
    uint8_t live;                                        /* a castle stage is loaded and playing */
    uint8_t warp;                                        /* 1 the $F0 = 2 now is a warp, not a death; 2 its load */
    uint8_t stage;                                       /* the stage of `frames` */
    uint16_t down;                                       /* frames left until the clear (0 none) */
    uint16_t frames;                                     /* since the stage started (deaths do not reset it) */
    uint8_t map;                                         /* MM10's castle map comes first (mm6_scene10.c) */
} S;
#define SS_VERSION 2
static int s_on;
static int cur(void) { return mm6_crossover_current(); }
static int trace(void) { static int t = -1; if (t < 0) t = getenv("MM6_WILY10_TRACE") != NULL; return t; }

uint8_t mm6_wily10_beaten(void) { return S.beaten; }
uint8_t mm6_wily10_flags(void) { return S.flags; }
uint8_t mm6_wily10_refights(void) { return S.refights; }
void mm6_wily10_set_progress(uint8_t beaten, uint8_t flags, uint8_t refights)
{
    S.beaten = beaten & 31; S.flags = (uint8_t)(flags & (F_CLEAR | F_SCENES | REACHED)); S.refights = refights;
    if ((S.flags & REACHED) > W5 - W1) S.flags &= F_CLEAR | F_SCENES;
}
void mm6_wily10_set_refights(uint8_t mask) { S.refights = mask; }
int mm6_wily10_cleared(void) { return (S.flags & F_CLEAR) != 0; }
void mm6_wily10_leave(void) { S.live = S.warp = S.stage = S.map = 0; S.down = S.frames = 0; mm6_wily10h_leave(); }
int mm6_wily10_unlocked(void)
{
    return s_on && (mm6_bosses_clears10() == 0xFF || getenv("MM6_WILY10_OPEN")) && mm6_crossover_stage_ready(W1);
}
static int entry_stage(void)
{
    int w = S.flags & REACHED;
    while (w > 0 && !mm6_crossover_stage_ready(W1 + w)) --w;
    return W1 + w;
}
int mm6_wily10_cell_stage(int cell)
{
    return cell == 4 && mm6_wily10_unlocked() ? entry_stage() : -1;
}
static void reached(int k)
{
    S.flags = (uint8_t)((S.flags & (F_CLEAR | F_SCENES)) | (k - W1));
    mm6_save_write();
}
static int before_wily2(void)                            /* Wily 1 is beaten: Proto Man's illness first, once (MM10: nine stages cleared, $8004D04C) */
{
    if (S.flags & (F_CURE | F_CLEAR) || !mm6_scene10_begin(MM6_SCENE10_CURE, mm6_char_who())) return 0;
    S.flags |= F_CURE; mm6_save_write();
    return 1;
}
uint8_t mm6_wily10_before_stage(void)                    /* a Robot Master's stage is chosen: MM10's scene after four of them ($8004CE7C), once */
{
    const char *qa = getenv("MM6_MM10_WON");              /* QA: these masters are beaten (hex) */
    const int m = qa ? (int)strtol(qa, NULL, 16) : mm6_bosses_clears10();
    int n = 0;
    for (int i = 0; i < 8; ++i) n += m >> i & 1;
    if (!s_on || n < 4 || n > 7 || S.flags & (F_FOUR | F_CLEAR) || !mm6_scene10_begin(MM6_SCENE10_FOUR, 0)) return 0;
    S.flags |= F_FOUR; S.map = 1; mm6_save_write();
    return MAP_51;
}
uint8_t mm6_wily10_enter(int k)
{
    S.live = S.warp = 0; S.down = 0;
    const int story = k == W1 && !S.beaten && !(S.flags & (F_CLEAR | F_STORY));
    S.map = (uint8_t)(story ? mm6_scene10_begin(MM6_SCENE10_STORY, mm6_char_who()) : (k == W1 + 1 && before_wily2()) || mm6_scene10_begin(MM6_SCENE10_MAP, k - W1));
    if (S.map && story) { S.flags |= F_STORY; mm6_save_write(); }   /* once */
    return S.map ? MAP_51 : 0;
}
void mm6_wily10_boss_down(int k, int hold)
{
    if (!s_on || k != cur() || !mm6x_is_wily10(k) || S.down) return;
    S.down = (uint16_t)(hold < 1 ? 1 : hold);
    fprintf(stderr, "[wily10] stage %d: boss down\n", k);
}
void mm6_wily10_warp(int k, int page)
{
    if (!s_on || k != cur() || !mm6x_is_wily10(k) || !S.live) return;
    S.live = 0; S.warp = 1;
    W_(0x0684, page); W_(0x0685, 0); W_(0x0686, 0);
    W_(0xF0, 2);
    if (trace()) fprintf(stderr, "[wily10] stage %d: warp to page %d\n", k, page);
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
int mm6_wily10_result(void)
{
    const int k = cur();
    if (!s_on || k < 0 || R(0x51) != 0 || !mm6x_is_wily10(k)) return 0;
    S.live = 0; S.down = 0;
    mm6_wily10h_result();
    if (S.warp) { S.warp = 2; return 0; }
    if (R(0xF0) != 1) return 0;                          /* a death: MM6 reloads at $0684 */
    if (mm6_megal_clear()) return 0;                     /* [MG] the run's next stage */
    S.beaten |= (uint8_t)(1u << (k - W1));
    int nk = k + 1;
    while (nk <= W5 && !mm6_crossover_stage_ready(nk)) ++nk;
    if (nk > W5) {                                       /* the castle is cleared: from Wily 1 next time */
        S.flags = F_CLEAR | F_SCENES; S.refights = 0;
        mm6_save_write();
        fprintf(stderr, "[wily10] castle cleared\n");
        if (mm6_scene10_begin(MM6_SCENE10_ENDING, mm6_char_who())) { W_(0x51, MAP_51); W_(0xF0, 4); return 0; }   /* then MM10's select page */
        mm6_select_show_game(10);
        W_(0xF0, 0); W_(0x48, 0x50);                     /* CA3D's faded-out level */
        go(0xCD41);
        return 1;
    }
    fprintf(stderr, "[wily10] stage %d clear -> stage %d\n", k, nk);
    mm6_crossover_choose(nk);
    W_(0x0684, 0); W_(0x0685, 0); W_(0x0686, 0);
    S.frames = 0; S.stage = (uint8_t)nk;
    for (int i = 0; i < 64 && mm6_weapons_refill_all(1); ++i) mm6_weapons_refill_all(0);
    reached(nk);
    if ((nk == W1 + 1 && before_wily2()) || mm6_scene10_begin(MM6_SCENE10_MAP, nk - W1)) { S.map = 1; W_(0x51, MAP_51); W_(0xF0, 4); return 0; }
    W_(0xF0, 2);                                         /* MM6's death exit: CD4C loads at page $0684, no life lost */
    return 0;
}
void mm6_wily10_stage_begin(void)
{
    const int k = cur();
    if (!s_on) return;
    if (S.map && R(0x51) == MAP_51) W_(0x51, 0);         /* after the map: stage 0's slot */
    S.map = 0;
    if (k < 0 || !mm6x_is_wily10(k) || R(0x51) != 0) { S.live = 0; return; }
    if (S.stage != k) { S.stage = (uint8_t)k; S.frames = 0; }
    if ((S.flags & REACHED) != k - W1) reached(k);
    S.live = 1; S.down = 0;
    if (k == W4) mm6_wily10h_loaded(S.warp == 2);
    S.warp = 0;
    if (k != W1) W_(0x0642, 0);                          /* he died in a boss fight: with the bar on MM6 would draw its boss door at the left edge, but only Wily 1 has one ([MM10] here too) */
    if (trace()) fprintf(stderr, "[wily10] stage %d loads at page %d (beaten %02X flags %02X rematches %02X)\n", k, R(0x0684), S.beaten, S.flags, S.refights);
}
void mm6_wily10_frame(void)
{
    if (!s_on || cyc_mod_isolated()) return;
    mm6_wily10h_frame();
    const int k = cur();
    if (k < 0 || !mm6x_is_wily10(k) || R(0x51) != 0 || !S.live || R(0xF0) != 0) return;
    if (S.frames < 0xFFFF) ++S.frames;
    const int s = mm6x_x9_stage(k), page = R(0x046F), third = mm6x9_third(s);
    if (third && page >= third && R(0x0684) < third) W_(0x0684, third);   /* Wily 1's third restart (MM6 has two) */
    if (R(0x03A0) == 3 && R(0x0684) == page && !R(0x56)) {   /* he comes down: at MM10's x */
        const int x = mm6x9_start_x(s, page);
        if (x && R(0x0486) != x && !mm6_wily10h_landing()) { W_(0x0486, x); W_(0x9F, x); }
    }
    static int clear_at = -1;
    if (clear_at < 0) { const char *e = getenv("MM6_WILY10_CLEAR"); clear_at = e ? atoi(e) : 0; }
    if ((S.down && !--S.down) || (clear_at > 0 && S.frames == clear_at)) { W_(0xF0, 1); S.live = 0; }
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
void mm6_wily10_enable(int on)
{
    s_on = on;
    mm6_wily10h_enable(on);
    mm6_wily10_leave();                                   /* (the progress is the save's, loaded at the title) */
}
void mm6_wily10_register(void)
{
    mm6_wily10h_register();
    nes_mod_register_savestate_hook("mm6.wily10", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wily10", ss_valid);
}

/* [E9] Mega Man 9's Endless Attack: the run (mm6_end9.h).
 *
 * Numbers are MM9's (DOL, DLC 04_00000004: st0d.bin, wsc_ato.bin part 13). The Endless map is one stage of 34 short
 * segments and 8 boss arenas; a teleporter (TRANSFER_AUTO, class $80280360) at each one's end takes Mega Man to the next,
 * which the chooser ($80072674, state $80304B68) picks:
 * - five segments, then a boss arena; a segment not played since the last boss and not the last one;
 * - the boss one not fought in this cycle of eight and not the last one; after the eighth the cycle starts again and from
 *   then on each segment after a boss raises the level by 1 (at most 28), which MM9 adds to the damage he takes ($8009A044);
 * - its random numbers: r = r * $41C64E6D + $3039, (r >> 16) % 34 a segment, (r >> 16) & 7 a boss.
 * The screen count ($8007245C) adds 1 for each room entered that is not one of the last 8 (at most 99999); the run ends at
 * the first death, as MM9's (one life), and its count is the record if it is higher ($800725B0).
 * Here each segment and arena is a crossover stage of its own (89 + 0-33 the segments, 89 + 34-41 the arenas, in the
 * order of MM9's tables $80268C20 and $80268BC0), and a teleporter is MM6's reload of the next one ($F0 = 2: no life lost,
 * as mm6_wily9_warp), his energy kept; he lands at MM9's place (x: here, y: mm6x9_beam_y on page 0).
 * The weapons, Rush and tanks are the save's; tanks used are spent.
 * State: savestate record "mm6.end9"; the record in save version 21.
 * QA: MM6_END9_SEED=n the random numbers' start; MM6_END9_WARP=n take the teleporter n frames into each stage (MM6_END9_STAGES=m: die in the m-th); MM6_END9_BOSS_HP=n an arena's Robot Master's energy; MM6_END9_LEVEL=n the level; MM6_END9_TRACE=1. */
#include "mm6_end9.h"
#include "mm6_net.h"
#include "mm6_keep.h"
#include "mm6_coop.h"
#include "mm6_stats.h"
#include "mm6_endsup.h"
#include "mm6_crossover.h"
#include "mm6_crossover9.h"
#include "mm6_enemies.h"
#include "mm6_hub.h"
#include "mm6_proto.h"
#include "mm6_char.h"
#include "mm6_wily9h.h"
#include "mm6_save.h"
#include "mm6_select.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W_(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#ifndef END10
#define END10 0                                          /* [E10] mm6_end10.c builds this file again with END10 1: MM10's (its header gives the differences) */
#include "mm6_end10.h"
#define FIRST MM6X_END9_FIRST
#define TAG "end9"
#define QA(n) getenv("MM6_END9_" n)
#define END_OF mm6x9_end
#include "mm6_endnes.h"
#define PAGE_OF MM6_ENDLESS_PAGE
#define RM_FIRST MM6X_MM9_FIRST
#endif
enum { SEGS = MM6X_END9_SEGS, ARENAS = MM6X_END9_STAGES - MM6X_END9_SEGS, RECENT = 8, MAX_LEVEL = 28, ROW = 16, NONE = 0xFF };

/* the teleporter in each stage's last room (MM9's place in the room, px; MM6's rooms have a row more at the top) */
#if !END10
static const struct { uint8_t x, y; } k_gate[MM6X_END9_STAGES] = {
    {232,216}, {136,152}, {184,216}, {216,184}, {56,72}, {56,72}, {232,200}, {184,200}, {200,200}, {232,88}, {232,216}, {56,72},
    {216,200}, {56,88}, {200,104}, {216,200}, {216,88}, {216,120}, {136,72}, {120,120}, {232,216}, {232,88}, {216,168}, {40,216},
    {56,88}, {232,120}, {232,88}, {216,88}, {216,184}, {216,56}, {232,72}, {232,216}, {232,120}, {56,136},
    {232,216}, {232,184}, {216,72}, {232,184}, {232,216}, {232,200}, {232,216}, {200,152}};

/* the arenas' Robot Masters: MM9's boss ids 09 0A 05 07 06 04 0B 0C (scripts $80271F58), as our MM9 stages (0 Magma .. 7 Concrete) */
static const uint8_t k_arena_rm[ARENAS] = {2, 7, 5, 6, 3, 0, 4, 1};
#else
static const struct { uint8_t x, y; } k_gate[MM6X_END10_STAGES] = {
    {216,136}, {56,200}, {232,88}, {216,152}, {136,88}, {56,72}, {216,136}, {232,200}, {216,56}, {232,200}, {56,88}, {216,200}, {200,184}, {216,104},
    {216,200}, {232,184}, {232,184}, {216,184}, {136,88}, {40,72}, {216,120}, {216,56}, {232,104}, {216,200}, {56,104}, {232,56}, {232,152}, {216,104},
    {216,136}, {200,88}, {216,88}, {200,88}, {216,200}, {136,200}, {232,88}, {232,136}, {232,136}, {232,200}, {136,152}, {232,200}, {232,200}, {232,168}};
/* MM10's: class 1 index 0 1 2 3 7 6 0B 8 (scripts $803104D8, $80310458) = Blade, Pump, Chill, Commando, Sheep, Strike, Nitro, Solar */
static const uint8_t k_arena_rm[ARENAS] = {0, 1, 2, 3, 4, 5, 6, 7};
#endif
enum { F_NONE, F_WAIT, F_FIGHT, F_WON };                 /* an arena: before the room, he lands, the fight, won */

static struct {
    uint8_t version;
    uint8_t run;                                         /* a run is on */
    uint8_t live;                                        /* its stage is loaded and playing */
    uint8_t warp;                                        /* 1 the $F0 = 2 now is a teleporter; 2 its load */
    uint8_t next;                                        /* the stage the teleporter loads (0-41) */
    uint8_t land, hp;                                    /* he lands at MM9's x; his energy (bit 7: set) */
    uint8_t lives;                                       /* MM6's lives when the run started */
    uint8_t level, bosses, segs, last_seg, last_boss, boss_mask;
    uint8_t seg_mask[5];
    uint32_t rnd;
    uint32_t count, best;
    int32_t last;                                        /* the last run's count, -1 none */
    uint16_t recent[RECENT];                             /* the last rooms (MM9's grid, y * 34 + x; 0xFFFF none) */
    uint8_t room_at;                                     /* the stage and page of the room counted last */
    uint8_t room_stage, room_page;
    uint16_t frames;                                     /* in this stage (QA) */
    uint16_t stages;                                     /* played in this run (QA) */
    uint8_t fight, body;                                 /* an arena's fight (F_x); the Robot Master has been out */
} S;
#define SS_VERSION 1
static int s_on, s_guest = -1;
NES_MOD_CONSTRUCTOR(keep_guest) { MM6_KEEP(TAG ".guest", s_guest); }   /* (what the slot has: "mm6.crossover.slot" puts it back) */
static int trace(void) { static int t = -1; if (t < 0) t = QA("TRACE") != NULL; return t; }
#define TR(...) do { if (trace()) fprintf(stderr, "[" TAG "] " __VA_ARGS__); } while (0)
static int cur(void) { return mm6_crossover_current(); }
static int here(void) { const int k = cur(); return k >= 0 && k >= FIRST && k < FIRST + SEGS + ARENAS ? k - FIRST : -1; }

uint32_t mm6_end9_best(void) { return S.best; }
void mm6_end9_set_best(uint32_t n) { S.best = n > MM6_END9_MAX ? MM6_END9_MAX : n; }
int32_t mm6_end9_last(void) { return S.last; }
void mm6_end9_forget_last(void) { S.last = -1; }          /* another character */
int mm6_end9_level(void)
{
    static int qa = -1;
    if (qa < 0) { const char *q = QA("LEVEL"); qa = q ? atoi(q) : 0; }
    return s_on && S.run && S.live && here() >= 0 ? (qa ? qa : S.level) : 0;
}
int mm6_end9_there(void) { return s_on && mm6_crossover_stage_ready(FIRST); }

/* ---- MM9's chooser ($80072674) ---------------------------------------------------------------- */
static unsigned rnd(void) { S.rnd = S.rnd * 0x41C64E6Du + 0x3039u; return S.rnd >> 16; }
static int ready(int e) { return mm6_crossover_stage_ready(FIRST + e); }
static int choose(void)
{
    if (S.segs < 5) {
        if (S.segs == 0 && S.bosses >= 8 && ++S.level > MAX_LEVEL) S.level = MAX_LEVEL;
        int e, tries = 0;
        do { e = (int)(rnd() % SEGS); } while ((e == S.last_seg || (S.seg_mask[e >> 3] >> (e & 7) & 1) || !ready(e)) && ++tries < 4096);
        S.last_seg = (uint8_t)e; S.seg_mask[e >> 3] |= (uint8_t)(1u << (e & 7)); ++S.segs;
        return e;
    }
    memset(S.seg_mask, 0, sizeof S.seg_mask);
    S.segs = 0;
    if (S.bosses >= 8) { S.boss_mask = 0; S.bosses = 0; }
    int b, tries = 0;
    do { b = (int)(rnd() & 7); } while ((b == S.last_boss || (S.boss_mask >> b & 1) || !ready(SEGS + b)) && ++tries < 4096);
    S.last_boss = (uint8_t)b; S.boss_mask |= (uint8_t)(1u << b); ++S.bosses;
    return SEGS + b;
}
static void begin_run(int first)
{
    const uint32_t best = S.best;
    const int32_t last = S.last;
    memset(&S, 0, sizeof S);
    S.best = best; S.last = last;
    S.last_seg = S.last_boss = NONE;
    memset(S.recent, 0xFF, sizeof S.recent);
    const char *e = QA("SEED");
    S.rnd = e ? (uint32_t)strtoul(e, NULL, 0) : mm6_net_clock() ^ (uint32_t)R(0x92) << 16;
    if (first < 0) first = choose();                     /* MM9's start ($800722E0): a segment */
    else if (first < SEGS) { S.last_seg = (uint8_t)first; S.seg_mask[first >> 3] |= (uint8_t)(1u << (first & 7)); S.segs = 1; }
    S.run = 1; S.next = (uint8_t)first;
    S.lives = R(0x00A9);
    S.room_at = 0;
    TR("run starts in %d (seed %08X)\n", first, S.rnd);
}
int mm6_end9_start(void)
{
    if (!mm6_end9_there()) return -1;
    begin_run(-1);
    mm6_stats_add(STAT_ENDLESS, 1);
    return FIRST + S.next;
}

/* ---- the arenas: the corridor, the Robot Master's room (page 1, a room of its own: mm6_crossover9.c's gates), the
 * teleporter's room. He comes down as in Wily 4's rematches (mm6_wily9h.c): MM6's intro object, his own stage's kinds,
 * sprites and colours; till he is beaten MM9's shutter keeps Mega Man in the room. */
static int arena(int e) { return e >= SEGS; }
int mm6_end9_guest(void)
{
    const int e = here();
    return s_on && S.run && S.live && e >= 0 && arena(e) && S.fight >= F_FIGHT && R(0x51) == 0 && R(0x046F) == 1 ? RM_FIRST + k_arena_rm[e - SEGS] : -1;
}
int mm6_end9_guest_page(void) { const int g = mm6_end9_guest(); return g < 0 ? -1 : mm6_crossover_pages(g) - 1; }
static void guest(void)                                  /* the stage slot's boss bytes and the enemies' banks: his */
{
    const int g = mm6_end9_guest(), e = here();
    if (g == s_guest) return;
    if (g >= 0 || e >= 0) { mm6_crossover_guest_boss(g); mm6_enemies_choose(g >= 0 ? g : FIRST + e); }
    s_guest = g;
}
static int grounded(void) { return R(0x94) <= 2 && R(0x05C8) == 0 && R(0x05B1) == 0; }
static int player_free(void);
static void fight(int e)
{
    const int t8 = R(0x03A8);
    switch (S.fight) {
    case F_NONE:
        if (R(0x046F) == 1) S.fight = F_WAIT;
        break;
    case F_WAIT:
        if (trace() && !(R(0xF3) & 63)) TR("waits: 94 %02X 5C8 %02X 5B1 %02X 3A0 %02X 4B4 %02X\n", R(0x94), R(0x05C8), R(0x05B1), R(0x03A0), R(0x04B4));
        if (!player_free() || !grounded()) break;
        S.fight = F_FIGHT; S.body = 0;
        guest(); mm6_wily9h_intro(); W_(0xDC, 0x0C);
        TR("arena %d: stage %d's Robot Master\n", e - SEGS, k_arena_rm[e - SEGS]);
        break;
    case F_FIGHT:
        if (R(0x0486) > 0xE8 && R(0x046F) == 1) { W_(0x0486, 0xE8); W_(0x9F, 0xE8); }   /* (the shutter) */
        if (t8 && t8 != 0x93) {
            const char *q = QA("BOSS_HP");
            if (!S.body && q) W_(0x03E5 + 8, atoi(q));
            S.body = 1;
        }
        else if (!t8 && S.body && player_free()) {
            W_(0x0642, 0);                               /* his bar */
            S.fight = F_WON;
            TR("arena %d won\n", e - SEGS);
        }
        break;
    default: break;
    }
}

/* ---- the count on screen: MM9 shows it at the top right while a run is on; here in MM6's menu letters (PRG bank $11, as
 * mm6_shop.c), white with a black outline, over the picture (mm6_view.c's compositor; not in the NES's own picture) ---- */
#if !END10
void mm6_view_overlay_end9(int on);
#endif
                    /* mm6_view.c */
static int counting(void) { return s_on && S.run && S.live && here() >= 0 && R(0x03A0) >= 3 && !cyc_mod_isolated(); }
int mm6_end9_paint(uint32_t *out, int width, int origin)
{
#if !END10
    uint32_t n = S.count;
    const int gate = mm6_endnes_paint(out, width, origin), nes = mm6_endnes_count(&n);   /* [EN] MM1-6's: the teleporter, the same count */
    if (!counting() && !nes) return mm6_end10_paint(out, width, origin) || gate;   /* (one hook for all) */
#else
    if (!counting()) return 0;
    const uint32_t n = S.count;
#endif
    if (!out) return 1;
    char t[8]; const int len = snprintf(t, sizeof t, "%ld", (long)n);
    const uint32_t white = cyc_render_color_value(0x30), black = cyc_render_color_value(0x0F);
    const int x0 = width - 16 - 8 * len, y0 = 16;       /* at the picture's right edge, as the meters (mm6_hud_edge): it stands still */
    for (int i = 0; i < len; ++i) {
        const unsigned tile = 0x01 + (unsigned)(t[i] - '0');
        for (int y = 0; y < 8; ++y) {                    /* a black outline all round, so it reads on any wall */
            const unsigned g = mm6_controls_prg(0x11, 0x9000 + 16 * tile + (unsigned)y) | mm6_controls_prg(0x11, 0x9008 + 16 * tile + (unsigned)y);
            for (int x = 0; x < 8; ++x) {
                if (!(g >> (7 - x) & 1)) continue;
                for (int dy = -1; dy <= 1; ++dy)
                    for (int dx = -1; dx <= 1; ++dx) {
                        const int px = x0 + 8 * i + x + dx, py = y0 + y + dy;
                        if (px >= 0 && px < width && py >= 0 && py < 240) out[py * width + px] = black;
                    }
            }
        }
        for (int y = 0; y < 8; ++y) {
            const unsigned g = mm6_controls_prg(0x11, 0x9000 + 16 * tile + (unsigned)y) | mm6_controls_prg(0x11, 0x9008 + 16 * tile + (unsigned)y);
            for (int x = 0; x < 8; ++x)
                if (g >> (7 - x) & 1 && x0 + 8 * i + x < width) out[(y0 + y) * width + x0 + 8 * i + x] = white;
        }
    }
    return 1;
}

/* ---- the rooms --------------------------------------------------------------------------------- */
static int room_of(int e, int page)
{
    const Mm9End *d = END_OF(e);
    if (!d) return -1;
    int x = d->x, y = d->y;
    for (int i = 0; i < page && d->way[i]; ++i) { x += d->way[i] == 'R' ? 1 : d->way[i] == 'L' ? -1 : 0; y += d->way[i] == 'D' ? 1 : d->way[i] == 'U' ? -1 : 0; }
    return y * 34 + x;
}
static int last_page(int e) { const Mm9End *d = END_OF(e); return d ? (int)strlen(d->way) : 0; }
static void enter_room(int e, int page)
{
    if (mm6_endsup_run()) { S.count = mm6_endsup_room(END10 ? 10 : 9, room_of(e, page)); return; }   /* [ES] */
    if (S.room_at && S.room_stage == e && S.room_page == page) return;
    const int first = !S.room_at;
    S.room_at = 1; S.room_stage = (uint8_t)e; S.room_page = (uint8_t)page;
    const int room = room_of(e, page);
    for (int i = 0; i < RECENT; ++i) if (S.recent[i] == room) return;
    memmove(S.recent + 1, S.recent, sizeof S.recent - sizeof S.recent[0]);
    S.recent[0] = (uint16_t)room;
    if (!first && S.count < MM6_END9_MAX) ++S.count;
    TR("room %d,%d (stage %d page %d): %u\n", room % 34, room / 34, e, page, S.count);
}

/* ---- the flow ---------------------------------------------------------------------------------- */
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
static void end_run(const char *why)
{
    if (!S.run) return;
    if (mm6_endsup_run()) { S.run = S.live = S.warp = S.land = 0; mm6_endsup_end(why); return; }   /* [ES] */
    const int record = S.count > S.best;
    if (record) S.best = S.count;
    S.last = (int32_t)S.count;
    W_(0x00A9, S.lives);                                 /* the death took none */
    fprintf(stderr, "[" TAG "] run ends (%s): %u screens%s (best %u)\n", why, S.count, record ? ", a new record" : "", S.best);
    S.run = S.live = S.warp = S.land = 0;
    mm6_save_write();
}
void mm6_end9_leave(void) { if (S.run) end_run("left"); }
/* QA: _TOUR=n[.page]: with _WARP, not a run but every page of every stage from n on, one after another (a death goes on too). Its page, -1 none */
static int s_tour = -2;
NES_MOD_CONSTRUCTOR(keep_tour) { MM6_KEEP(TAG ".tour", s_tour); }   /* (a test online steps back too) */
static int tour(int step)
{
    int at = s_tour;
    if (at == -2) { const char *q = QA("TOUR"); at = q ? atoi(q) * 8 + (strchr(q, '.') ? atoi(strchr(q, '.') + 1) : 0) : -1; }
    if (at >= 0 && step && (at & 7) == (int)strlen(END_OF(at >> 3)->way)) at = ((at >> 3) + 1) % (SEGS + ARENAS) * 8;
    else if (at >= 0 && step) ++at;
    s_tour = at;
    if (at >= 0) S.next = (uint8_t)(at >> 3);
    return at < 0 ? -1 : at & 7;
}
/* [ES] Super Endless */
int mm6_end9_segs(void) { return SEGS; }
int mm6_end9_ready(int e) { return ready(e); }
int mm6_end9_take(const Mm6EndTake *t)
{
    const uint32_t best = S.best;
    const int32_t last = S.last;
    memset(&S, 0, sizeof S);
    S.best = best; S.last = last;
    S.run = 1; S.next = t->e; S.level = t->level; S.count = t->count; S.stages = t->stages;
    if (!t->start) {
        S.warp = 2; S.hp = (uint8_t)(0x80 | t->hp);
        mm6_endnes_new_stage();                          /* (it may come from another game's stage, or one of MM6's own) */
        mm6_crossover_choose(FIRST + t->e);
        W_(0x51, 0); W_(0xF0, 2);
    }
    return FIRST + t->e;
}
int mm6_end9_result(void)
{
    const int e = here();
    if (!s_on || R(0x51) != 0 || e < 0 || !S.run) return 0;
    S.live = 0;
    if (S.warp == 1 && mm6_endsup_run()) {               /* [ES] the next segment may be another game's */
        const int hp = S.hp & 0x7F;
        S.run = S.warp = S.land = 0;
        mm6_endsup_next(hp);
        return 2;
    }
    const int page = tour(1);
    if (S.warp == 1 || page >= 0) {                      /* a teleporter: the next stage, at its start */
        S.warp = 2;
        mm6_crossover_choose(FIRST + S.next);
        W_(0x0684, page > 0 ? page : 0); W_(0x0685, 0); W_(0x0686, 0);
        TR("teleporter: stage %d -> %d page %d\n", e, S.next, page > 0 ? page : 0);
        return 0;
    }
    end_run(R(0xF0) == 1 ? "clear" : "death");          /* one life */
    W_(0x51, 0);
    mm6_select_show_game(PAGE_OF);
    W_(0xF0, 0);
    W_(0x48, 0x50);                                      /* CA3D's faded-out level */
    go(0xCD41);                                          /* MM6's stage select */
    return 1;
}
void mm6_end9_stage_begin(void)
{
    const int e = here();
    if (!s_on) return;
    if (e < 0 || R(0x51) != 0) { if (S.run && !S.warp) end_run("left"); S.live = 0; return; }
    if (!S.run) begin_run(e);                            /* (QA: a stage chosen directly) */
    if (S.warp != 2 && S.next != e) begin_run(e);
    S.live = 1; S.warp = 0; S.land = 1; S.frames = 0; ++S.stages; S.fight = F_NONE; S.body = 0;
    TR("stage %d loads (count %u, level %u, boss %u/8, segment %u/5)\n", e, S.count, S.level, S.bosses, S.segs);
}
static int player_free(void) { const int hp = R(0x03E5); return R(0x03A0) == 0x04 && R(0x04B4) == 0 && hp && !(hp & 0x80); }
static int touch(void)                                   /* this player at the teleporter: 1 */
{
    const int e = here();
    if (R(0x046F) != last_page(e) || !player_free()) return 0;
    const int dx = R(0x0486) - k_gate[e].x, dy = R(0x04CB) + 12 - (k_gate[e].y + ROW);
    return abs(dx) <= 10 && dy >= -24 && dy <= 16;
}
void mm6_end9_frame(void)
{
    if (cyc_mod_isolated()) return;
#if !END10
    mm6_char_frame();
    uint32_t nes;
    mm6_view_overlay_end9(counting() || mm6_end10_paint(NULL, 0, 0) || mm6_endnes_count(&nes));
#endif
    if (!s_on) return;
    guest();
    const int e = here();
    if (e < 0 || !S.run || !S.live || R(0x51) != 0 || R(0xF0) != 0) return;
    if (S.land && R(0x03A0) == 0x03) {                   /* READY cut to its last frame, the beam 9 px above MM9's place (as mm6_wily9h.c: */
        const Mm9End *d = END_OF(e);                  /* a beam from the top would stop in the walls over the arenas' starts) */
        const uint8_t x = (uint8_t)(d->px % 256), y = (uint8_t)(d->py % 224 + ROW - 12 - 9);
        const unsigned c = (unsigned)R(0x0413) << 8 | R(0x042A);
        if (S.hp & 0x80) W_(0x03E5, S.hp & 0x7F);
        if (R(0x046F) != 0) {                            /* (QA: _TOUR; no floor there: on to the next) */
            if (tour(0) >= 0 && ++S.frames > 100) { W_(0x05C8, 0); W_(0x05B1, 0); W_(0x04B4, 0); W_(0x04CB, 0x60); W_(0x03A0, 4); }
            return;
        }
        if (R(0x0486) != x) { W_(0x0486, x); W_(0x9F, x); }
        if (c == 0x8DFD && R(0x05B1) > 1) W_(0x05B1, 1);
        else if (c != 0x8DFD && c != 0x8DE2 && R(0x04CB) <= 0x30 && R(0x04CB) < y) W_(0x04CB, y);
        return;
    }
    if (S.land && R(0x03A0) == 0x04) { if (S.hp & 0x80) W_(0x03E5, S.hp & 0x7F); S.land = S.hp = 0; }
    const int page = R(0x046F);
    enter_room(e, page);
    if (arena(e)) fight(e);
    static int qa = -1;
    if (qa < 0) { const char *q = QA("WARP"); qa = q ? atoi(q) : 0; }
    if (S.frames < 0xFFFF) ++S.frames;
    static int qa_end = -1;
    if (qa_end < 0) { const char *q = QA("STAGES"); qa_end = q ? atoi(q) : 0; }
    if (qa > 0 && S.frames >= qa && qa_end > 0 && S.stages >= qa_end) { S.live = 0; W_(0xF0, 2); return; }   /* QA: a death */
    if (!(qa > 0 && S.frames >= qa)) {
        if (!mm6_coop_touch(touch)) return;
    }
    if (!mm6_endsup_run()) S.next = (uint8_t)choose();   /* ([ES] chooses in mm6_end9_result) */
    S.hp = (uint8_t)(0x80 | mm6_coop_warp());
    S.live = 0; S.warp = 1;
    W_(0xF0, 2);                                         /* MM6's death exit: CD4C loads at page $0684, no life lost */
    TR("stage %d: teleporter at %d,%d -> %d\n", e, R(0x0486), R(0x04CB), S.next);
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
    const uint32_t best = S.best;
    memset(&S, 0, sizeof S);
    if (len) memcpy(&S, in, sizeof S); else { S.best = best; S.last = -1; }
    return 1;
}
void mm6_end9_enable(int on)
{
    s_on = on;
    S.run = S.live = S.warp = S.land = 0;
    S.last = -1;
}
void mm6_end9_register(void)
{
    nes_mod_register_savestate_hook("mm6." TAG, ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6." TAG, ss_valid);
}

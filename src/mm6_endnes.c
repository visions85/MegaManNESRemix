/* [EN] Endless for Mega Man 1-7 (1-6: user, 2026-12-23; [MM7] 2026-12-28): MM9's Endless Attack (mm6_end9.c) with the NES games' own stages.
 *
 * The rules are MM9's: five segments, then a Robot Master; no segment twice between two bosses, nor the last one again; no boss
 * twice in a cycle; each finished cycle adds 1 to the damage he takes (at most 28); a new
 * screen counts 1; one life; the save's weapons and tanks. A cycle has the game's Robot Masters: eight, MM1's six.
 *
 * The NES games have no map for this, so a segment is a run of pages of one of their stages, castles too (mm6_endnes_data.h, made
 * by tools/crossover/qa/endless_cut.py from play-throughs: every start is a place he stood on, every teleporter one he passed).
 * He is put down at its start by MM6's reload at a restart page ($F0 = 2: no life lost) and taken away by the teleporter at its
 * end, or by walking past it. An arena is the Robot Master's own room, from the corridor before it, as in the rematch room
 * (mm6_hub.c); the win takes him on.
 * What the stages do for the save is off while a run is on (mm6_endnes_run).
 *
 * State: savestate record "mm6.endnes"; records in save version 28, [MM7] 34 (each character his own).
 * QA: MM6_ENDN_GAME=g any stage picked starts game g's Endless; MM6_ENDN_SEED=n; MM6_ENDN_SEG=n the first segment (its number; past
 * the segments: the arenas); MM6_ENDN_TOUR=1 from there one after another, a death goes on too; MM6_ENDN_WARP=n take the teleporter n frames into each;
 * MM6_ENDN_STAGES=m die in the m-th; MM6_ENDN_BOSS_HP=n; MM6_ENDN_LEVEL=n; MM6_ENDN_HP=1 nothing hurts him; MM6_ENDN_AT=xxyy where he lands; MM6_ENDN_TRACE=1;
 * MM6_ENDN_GATE=1 he lands at each segment's end, on its teleporter, which does not work (to look at it). */
#include "mm6_endnes.h"
#include "mm6_net.h"
#include "mm6_coop.h"
#include "mm6_stats.h"
#include "mm6_endsup.h"
#include "mm6_crossover.h"
#include "mm6_char.h"
#include "mm6_save.h"
#include "mm6_tall.h"
#include "mm6_world.h"
#include "mm6_select.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W_(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define QA(n) getenv("MM6_ENDN_" n)
#define OWN 0xF0                                         /* a stage of MM6's own: OWN | $51 (the crossover's stages end below it) */
#define IS_OWN(s) ((s) >= OWN)

/* pages first - last of a stage; he lands at (sx, sy) on the first, the teleporter is at (gx, gy) on the last: where he stands */
typedef struct { uint8_t stage, first, last, sx, sy, gx, gy; } Seg;
#include "mm6_endnes_data.h"                             /* k_seg[], k_seg_of[GAMES + 1] */

enum { GAMES = MM6_ENDNES_GAMES, MAX_SEGS = 96, RECENT = 8, MAX_LEVEL = 28, MAX_COUNT = 99999, NONE = 0xFF, FEET = 12 };
/* the arenas: Robot Master i of each game */
static const uint8_t k_boss[GAMES][8] = {{32, 33, 34, 35, 36, 37, NONE, NONE}, {0, 1, 2, 3, 4, 5, 6, 7}, {8, 9, 10, 11, 12, 13, 14, 15},
    {16, 17, 18, 19, 20, 21, 22, 23}, {24, 25, 26, 27, 28, 29, 30, 31}, {OWN, OWN + 1, OWN + 2, OWN + 3, OWN + 4, OWN + 5, OWN + 6, OWN + 7},
    {MM6X_MM7_FIRST, MM6X_MM7_FIRST + 1, MM6X_MM7_FIRST + 2, MM6X_MM7_FIRST + 3, MM6X_MM7_FIRST + 4, MM6X_MM7_FIRST + 5, MM6X_MM7_FIRST + 6, MM6X_MM7_FIRST + 7}};   /* [MM7] */
/* MM6's stages: the page before the boss room (as mm6_hub.c) */
static const uint8_t k_mm6_corr[8] = {23, 20, 22, 22, 22, 22, 22, 22};

static struct {
    uint8_t version;
    uint8_t run;                                         /* a run is on: its game, 1-7 */
    uint8_t live;                                        /* its stage is loaded and playing */
    uint8_t load;                                        /* the next load is ours */
    uint8_t warp;                                        /* the $F0 = 2 now is a teleporter */
    uint8_t at;                                          /* the segment, or segments + arena, playing or loading */
    uint8_t land, hp;                                    /* he is to be put down; his energy (bit 7: set) */
    uint8_t lives;                                       /* MM6's lives when the run started */
    uint8_t level, bosses, segs, last_seg, last_boss, boss_mask;
    uint8_t seg_mask[MAX_SEGS / 8];
    uint8_t body, left;                                  /* QA: his bar has been full; EXIT STAGE left a run */
    uint8_t room_at, shift;
    uint16_t recent[RECENT];                             /* the last screens: at << 8 | page */
    uint16_t room;
    uint16_t frames, stages;                             /* in this stage, of this run (QA) */
    uint32_t rnd, count;
    int32_t last[GAMES];                                 /* the last run's counts, -1 none */
    uint32_t best[MM6_ENDNES_CHARS + 1][GAMES];          /* (the last row: Zero's; not in older states) */
} S;
#define SS_VERSION 2
static int s_on;
static int trace(void) { static int t = -1; if (t < 0) t = QA("TRACE") != NULL; return t; }
#define TR(...) do { if (trace()) fprintf(stderr, "[endnes] " __VA_ARGS__); } while (0)

static int qa_num(const char *e) { return e ? atoi(e) : 0; }
static int segs_of(int g) { return k_seg_of[g] - k_seg_of[g - 1]; }
static const Seg *seg(int e) { return &k_seg[k_seg_of[S.run - 1] + e]; }
static int arenas_of(int g) { return g == 1 ? 6 : 8; }
static int is_arena(int e) { return e >= segs_of(S.run); }
static int stage_of(int e) { return is_arena(e) ? k_boss[S.run - 1][e - segs_of(S.run)] : seg(e)->stage; }
static int at_gate(void) { static int q = -1; if (q < 0) q = QA("GATE") != NULL; return q; }
static int stage_ready(int s) { return IS_OWN(s) ? 1 : mm6_crossover_stage_ready(s); }
/* the stage the run is in is the one loaded */
static int here(void)
{
    if (!s_on || !S.run) return 0;
    const int s = stage_of(S.at);
    return IS_OWN(s) ? mm6_crossover_current() < 0 && R(0x51) == (s & 15) : mm6_crossover_current() == s && R(0x51) == 0;
}

uint32_t mm6_endnes_best(int g) { return S.best[mm6_char_who()][g - 1]; }
int32_t mm6_endnes_last(int g) { return S.last[g - 1]; }
void mm6_endnes_forget_last(void) { for (int g = 0; g < GAMES; ++g) S.last[g] = -1; }
static uint8_t *put(uint8_t *out, uint32_t n) { out[0] = (uint8_t)n; out[1] = (uint8_t)(n >> 8); out[2] = (uint8_t)(n >> 16); return out + 3; }
static uint32_t get(const uint8_t *in)
{
    const uint32_t n = (uint32_t)in[0] | (uint32_t)in[1] << 8 | (uint32_t)in[2] << 16;
    return n > MAX_COUNT ? MAX_COUNT : n;
}
void mm6_endnes_save(uint8_t out[MM6_ENDNES_SAVE]) { for (int c = 0; c < MM6_ENDNES_CHARS; ++c) for (int g = 0; g < 6; ++g) out = put(out, S.best[c][g]); }
void mm6_endnes_load(const uint8_t *in)
{
    memset(S.best, 0, sizeof S.best);
    for (int c = 0; in && c < MM6_ENDNES_CHARS; ++c) for (int g = 0; g < 6; ++g, in += 3) S.best[c][g] = get(in);
}
void mm6_endnes_save7(uint8_t out[MM6_ENDNES_SAVE7]) { for (int c = 0; c < MM6_ENDNES_CHARS; ++c) out = put(out, S.best[c][6]); }   /* [MM7] */
void mm6_endnes_save_zero(uint8_t out[MM6_ENDNES_ZERO]) { for (int g = 0; g < GAMES; ++g) out = put(out, S.best[MM6_ENDNES_CHARS][g]); }   /* [ZERO] */
void mm6_endnes_load_zero(const uint8_t *in) { for (int g = 0; g < GAMES; ++g) S.best[MM6_ENDNES_CHARS][g] = in ? get(in + 3 * g) : 0; }
void mm6_endnes_load7(const uint8_t *in) { for (int c = 0; c < MM6_ENDNES_CHARS; ++c, in += 3) S.best[c][6] = get(in); }
int mm6_endnes_there(int g)
{
    if (!s_on || g < 1 || g > GAMES || segs_of(g) < 7) return 0;
    for (int i = k_seg_of[g - 1]; i < k_seg_of[g]; ++i) if (!stage_ready(k_seg[i].stage)) return 0;
    for (int i = 0; i < arenas_of(g); ++i) if (!stage_ready(k_boss[g - 1][i])) return 0;
    return 1;
}
int mm6_endnes_run(void) { return s_on && S.run; }
int mm6_endnes_game(void) { return s_on ? S.run : 0; }
int mm6_endnes_arena(void) { return s_on && S.run && is_arena(S.at) && here(); }
int mm6_endnes_level(void)
{
    static int qa = -1;
    if (qa < 0) qa = qa_num(QA("LEVEL"));
    return s_on && S.run && S.live ? (qa ? qa : S.level) : 0;
}

/* ---- MM9's chooser (as mm6_end9.c) ------------------------------------------------------------ */
static unsigned rnd(void) { S.rnd = S.rnd * 0x41C64E6Du + 0x3039u; return S.rnd >> 16; }
static void took(int e) { S.last_seg = (uint8_t)e; S.seg_mask[e >> 3] |= (uint8_t)(1u << (e & 7)); ++S.segs; }
static int choose(void)
{
    const int n = segs_of(S.run), nb = arenas_of(S.run);
    if (QA("TOUR")) return (S.at + 1) % (n + nb);
    if (S.segs < 5) {
        if (S.segs == 0 && S.bosses >= nb && ++S.level > MAX_LEVEL) S.level = MAX_LEVEL;
        int e, tries = 0;
        do e = (int)(rnd() % (unsigned)n); while ((e == S.last_seg || (S.seg_mask[e >> 3] >> (e & 7) & 1)) && ++tries < 4096);
        took(e);
        return e;
    }
    memset(S.seg_mask, 0, sizeof S.seg_mask);
    S.segs = 0;
    if (S.bosses >= nb) { S.boss_mask = 0; S.bosses = 0; }
    int b, tries = 0;
    do b = (int)(rnd() % (unsigned)nb); while ((b == S.last_boss || (S.boss_mask >> b & 1)) && ++tries < 4096);
    S.last_boss = (uint8_t)b; S.boss_mask |= (uint8_t)(1u << b); ++S.bosses;
    return n + b;
}
int mm6_endnes_start(int g)
{
    if (!mm6_endnes_there(g)) return -2;
    mm6_stats_add(STAT_ENDLESS, 1);
    S.run = (uint8_t)g; S.live = S.warp = S.land = S.hp = S.left = S.body = S.room_at = 0;
    S.level = S.bosses = S.segs = S.boss_mask = 0;
    S.last_seg = S.last_boss = NONE;
    memset(S.seg_mask, 0, sizeof S.seg_mask);
    memset(S.recent, 0xFF, sizeof S.recent);
    S.count = 0; S.frames = S.stages = 0;
    S.lives = R(0x00A9);
    const char *e = QA("SEED"), *first = QA("SEG");
    S.rnd = e ? (uint32_t)strtoul(e, NULL, 0) : mm6_net_clock() ^ (uint32_t)R(0x92) << 16;
    const int f = first ? atoi(first) : -1;
    if (f >= 0 && f < segs_of(g) + arenas_of(g)) { S.at = (uint8_t)f; if (!is_arena(f)) took(f); }
    else S.at = (uint8_t)choose();
    S.load = 1;
    TR("MM%d: a run starts in %d (seed %08X)\n", g, S.at, (unsigned)S.rnd);
    const int s = stage_of(S.at);
    return IS_OWN(s) ? -1 : s;
}

/* ---- the teleporter on screen ------------------------------------------------------------------ */
static void him(int *page, int *x, int *y)               /* the page he is on and where on it ([MM7] a room higher than the picture: not the window's) */
{
    int X = R(0x046F) << 8 | R(0x0486), Y = (int8_t)R(0x04B4) * 256 + R(0x04CB);
    mm6_tall_at(&X, &Y);
    *page = X >> 8; *x = X & 255; *y = Y;
}
static int gate_x(int *foot)                             /* its x on the 256 px screen, or -1000, and where its floor is */
{
    if (!s_on || !S.run || !S.live || is_arena(S.at) || R(0x03A0) < 3 || R(0x04B4) || cyc_mod_isolated()) return -1000;
    const Seg *g = seg(S.at);
    const int page = R(0x046F), cam = R(0x57) << 8 | R(0x56);
    int x = g->last * 256 + g->gx, y = g->gy + FEET;
    if (mm6_tall_on() && mm6_tall_same(mm6x_x9_stage(mm6_crossover_current()), g->last, R(0x57))) {
        mm6_tall_show(&x, &y); *foot = y; x -= cam;
        return R(0xFB) && x > -16 && x < 272 ? x : -1000;
    }
    *foot = y; x -= cam;
    /* (the page before it may be another room: only while the camera has begun to show the page) */
    return R(0xFB) && (page == g->last || (page == g->last - 1 && (R(0x57) == g->last || R(0x56)))) && x > -16 && x < 272 ? x : -1000;
}
int mm6_endnes_paint(uint32_t *out, int width, int origin)
{
    int foot = 0;
    const int x0 = gate_x(&foot);
    if (x0 == -1000) return 0;
    if (!out) return 1;
    static uint32_t bg[864 * 240];
    static uint8_t solid[864 * 240];
    int at = 0, w = width;
    const int tall = width <= 864 && mm6_world_tall(bg, width, solid, &at), have = tall || cyc_render_background(bg);   /* he, the enemies and the shots stay in front of it */
    if (!tall) w = 256;
    const int t = R(0xF3);
    for (int dy = -44; dy < 4; ++dy)
        for (int dx = -12; dx < 12; ++dx) {
            const int sx = x0 + dx, y = foot + dy, px = origin + sx;
            if (y < 0 || y >= 240 || px < 0 || px >= width || sx < 0 || sx >= 256) continue;
            uint32_t *p = &out[y * width + px];
            if (have && ((*p ^ bg[y * w + (tall ? px : sx)]) & 0xFFFFFF)) continue;
            const int ax = dx < 0 ? -dx - 1 : dx;
            uint32_t c; int a;                            /* the colour, its share of 8 */
            if (dy >= 0) { c = dy == 0 ? 0x20 : ax > 9 ? 0x11 : 0x21; a = 8; }          /* the pad on the floor */
            else {
                if (ax > 9) continue;
                const int band = ((dy + 64 + (t >> 1)) & 15) < 3;                        /* rings rising in a beam of light */
                c = band || ax == 9 ? 0x20 : ax < 3 ? 0x31 : 0x21;
                a = band ? 6 : ax == 9 ? 5 : ax < 3 ? 4 : 3;
                if (dy < -32) a = a * (dy + 45) / 13;                                    /* fading out at the top */
            }
            const uint32_t v = cyc_render_color_value((uint8_t)c);
            uint32_t o = 0xFF000000u;
            for (int k = 0; k < 24; k += 8) o |= (((*p >> k & 255) * (uint32_t)(8 - a) + (v >> k & 255) * (uint32_t)a) >> 3) << k;
            *p = o;
        }
    return 1;
}
int mm6_endnes_count(uint32_t *n)
{
    if (!s_on || !S.run || !S.live || R(0x03A0) < 3 || cyc_mod_isolated()) return 0;
    *n = S.count;
    return 1;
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
    if (mm6_endsup_run()) { S.run = S.live = S.load = S.warp = S.land = 0; mm6_endsup_end(why); return; }   /* [ES] */
    const int g = S.run - 1;
    uint32_t *best = &S.best[mm6_char_who()][g];
    const int record = S.count > *best;
    if (record) *best = S.count;
    S.last[g] = (int32_t)S.count;
    W_(0x00A9, S.lives);                                 /* the death took none */
    fprintf(stderr, "[endnes] MM%d: the run ends (%s): %u screens%s (best %u)\n", g + 1, why, (unsigned)S.count, record ? ", a new record" : "", (unsigned)*best);
    S.run = S.live = S.load = S.warp = S.land = 0;
    mm6_save_write();
}
void mm6_endnes_leave(void) { if (S.run) { end_run("left"); S.left = 1; } }
int mm6_endnes_take_left(void) { const int l = S.left; S.left = 0; return l; }

/* CE58's clears (3E:CE58: a new stage), as the stages follow by $F0 = 2 (mm6_hub.c) */
void mm6_endnes_new_stage(void)
{
    W_(0x0642, 0); W_(0xEF, 0); W_(0x06A0, 0); W_(0x069E, 0);
    W_(0x0684, 0); W_(0x0685, 0); W_(0x0686, 0);
    for (int i = 0x0650; i < 0x0670; ++i) W_(i, 0);
    for (int i = 0x0340; i < 0x0360; ++i) W_(i, 0);
}
static void load_next(void)                              /* S.at, by MM6's death exit: CD4C loads at page $0684, no life lost */
{
    const int s = stage_of(S.at);
    mm6_endnes_new_stage();
    mm6_crossover_choose(IS_OWN(s) ? -1 : s);
    W_(0x51, IS_OWN(s) ? s & 15 : 0);
    W_(0xF0, 2);
    S.load = 1;
}
/* [ES] */
int mm6_endnes_segs(int g) { return segs_of(g); }
int mm6_endnes_arenas(int g) { return arenas_of(g); }
int mm6_endnes_any_best(int g) { for (int c = 0; c <= MM6_ENDNES_CHARS; ++c) if (S.best[c][g - 1]) return 1; return 0; }
int mm6_endnes_take(int g, const Mm6EndTake *t)
{
    S.run = (uint8_t)g; S.at = t->e; S.level = t->level; S.count = t->count; S.stages = t->stages;
    S.live = S.warp = S.land = S.left = S.body = S.room_at = S.shift = 0; S.frames = 0;
    S.bosses = S.segs = 0;
    S.hp = t->start ? 0 : (uint8_t)(0x80 | t->hp);
    S.load = 1;
    if (!t->start) load_next();
    const int s = stage_of(S.at);
    return IS_OWN(s) ? -1 : s;
}
int mm6_endnes_result(void)
{
    if (!s_on || !S.run) return 0;
    const int f = R(0xF0), won = f == 1 && is_arena(S.at) && here();
    S.live = 0;
    if (!S.warp && !won && QA("TOUR") && !(QA("STAGES") && S.stages >= qa_num(QA("STAGES")))) { TR("died in %d ($F0 %02X, hp %02X, boss %02X, here %d, $51 %02X)\n", S.at, f, R(0x03E5), R(0x03E5 + 8), here(), R(0x51)); S.at = (uint8_t)choose(); S.hp = 0x80 | 27; S.warp = 1; }
    if (mm6_endsup_run() && (S.warp || won)) {           /* [ES] the next segment may be another game's */
        const int hp = won && !S.warp ? R(0x03E5) & 0x7F : S.hp & 0x7F;
        S.run = S.warp = S.load = S.land = 0;
        mm6_endsup_next(hp);
        return 1;
    }
    if (S.warp || won) {
        if (!S.warp) { TR("arena %d won\n", S.at - segs_of(S.run)); S.hp = (uint8_t)(0x80 | (R(0x03E5) & 0x7F)); S.at = (uint8_t)choose(); }
        S.warp = 0;
        load_next();
        return 1;
    }
    end_run(f == 1 ? "clear" : "death");                 /* one life */
    mm6_crossover_choose(-1);
    W_(0x51, 0);
    mm6_select_show_game(MM6_ENDLESS_PAGE);
    W_(0xF0, 0);
    W_(0x48, 0x50);                                      /* CA3D's faded-out level */
    go(0xCD41);                                          /* MM6's stage select */
    return 2;
}
void mm6_endnes_stage_begin(void)
{
    if (!s_on || !S.run) return;
    if (!S.load) { end_run("another stage"); return; }
    const int s = stage_of(S.at);
    S.load = 0;
    W_(0x51, IS_OWN(s) ? s & 15 : 0);                      /* (from the select: 0) */
    W_(0x0684, is_arena(S.at) ? IS_OWN(s) ? k_mm6_corr[s & 7] : mm6_crossover_boss_corridor(s) : at_gate() ? seg(S.at)->last : seg(S.at)->first);
    W_(0x0685, 0); W_(0x0686, 0);
    if (IS_OWN(s) && (s & 15) < 8) mm6_crossover_own_sets(s & 7, R(0x0684));
    W_(0x71, 1);                                           /* the camera may go right, as on a room's first page. MM6 sets this at a room's first and last page
                                                            * only (39:8264): a piece that begins between them had the last stage's, or 0 (from the select), and
                                                            * the camera stood still */
    S.live = 1; S.land = 1; S.body = S.shift = 0; S.frames = 0; ++S.stages;
    TR("%s %d: stage %s%d page %d (count %u, level %u, boss %u, segment %u)\n", is_arena(S.at) ? "arena" : "segment", is_arena(S.at) ? S.at - segs_of(S.run) : S.at,
       IS_OWN(s) ? "$" : "", IS_OWN(s) ? s & 15 : s, R(0x0684), (unsigned)S.count, S.level, S.bosses, S.segs);
}

static int player_alive(void) { const int hp = R(0x03E5); return R(0x03A0) == 0x04 && !(hp & 0x80); }
static void enter_room(int page)
{
    const uint16_t room = (uint16_t)(S.at << 8 | page);
    if (mm6_endsup_run()) { S.count = mm6_endsup_room(S.run, room); return; }   /* [ES] */
    if (S.room_at && S.room == room) return;
    const int first = !S.room_at;
    S.room_at = 1; S.room = room;
    for (int i = 0; i < RECENT; ++i) if (S.recent[i] == room) return;
    memmove(S.recent + 1, S.recent, sizeof S.recent - sizeof S.recent[0]);
    S.recent[0] = room;
    if (!first && S.count < MAX_COUNT) ++S.count;
    TR("screen %d.%d: %u\n", S.at, page, (unsigned)S.count);
}
static int touch(void)                                   /* this player at the segment's teleporter: 1 */
{
    const Seg *g = seg(S.at);
    if (R(0x04B4) || !player_alive()) return 0;
    int page, dx, dy;
    him(&page, &dx, &dy); dx -= g->gx; dy -= g->gy;
    const int past = page > g->last && page < 0x40;       /* (jumped over it: taken all the same) */
    return past || (page == g->last && abs(dx) <= 10 && dy >= -28 && dy <= 8);
}
static void go_on(void)                                  /* to the next piece */
{
    if (!mm6_endsup_run()) S.at = (uint8_t)choose();     /* ([ES] chooses in mm6_endnes_result) */
    S.hp = (uint8_t)(0x80 | (QA("TOUR") ? 27 : mm6_coop_warp()));
    S.live = 0; S.warp = 1;
}
void mm6_endnes_frame(void)
{
    if (!s_on || cyc_mod_isolated() || !S.run || !S.live || !here() || R(0xF0) != 0) return;
    int page, x_, y_;
    him(&page, &x_, &y_);
    const int ar = is_arena(S.at);
    const Seg *g = ar ? NULL : seg(S.at);
    if (S.frames < 0xFFFF) ++S.frames;
    if (S.land && !ar && R(0x03A0) == 0x03 && R(0x04B4) && R(0x04B4) < 0x80) {   /* no floor under the beam: MM6's would fall for ever */
        W_(0x04B4, 0); W_(0x04CB, 0x20);                 /* from the top again, a little further along */
        S.shift = (uint8_t)(S.shift + 0x20);
        TR("no floor in %d: x + %02X\n", S.at, S.shift);
    }
    if (S.land && R(0x03A0) == 0x03) {                   /* READY cut to its last frame, the beam just above the place (as mm6_hub.c) */
        const unsigned c = (unsigned)R(0x0413) << 8 | R(0x042A);
        if (S.hp & 0x80) W_(0x03E5, S.hp & 0x7F);
        if (stage_of(S.at) == OWN + 4 && R(0x0684) >= 16 && R(0x0684) <= 18 && R(0x0365) == 0x20) {
            W_(0x0365, 0x27); W_(0x0366, 0x17); W_(0x0367, 0x07); W_(0x46, 1);   /* Yamato Man's brown mesh: the second of two colour sets there ($0686 has room for one) */
        }
        if (c == 0x8DFD && R(0x05B1) > 1) W_(0x05B1, 1);
        if (ar) return;                                  /* (the corridor: MM6's own landing) */
        int lx = at_gate() ? g->gx : g->sx, ly = at_gate() ? g->gy : g->sy;
        const char *at = QA("AT");
        if (at) { const long v = strtol(at, NULL, 16); lx = (int)(v >> 8 & 0xFF); ly = (int)(v & 0xFF); }
        if (S.shift) lx = (lx - 0x18 + S.shift) % 0xD0 + 0x18;
        if (R(0x0486) != lx) { W_(0x0486, lx); W_(0x9F, lx); }
        if (c != 0x8DFD && c != 0x8DE2 && R(0x04CB) <= 0x30 && R(0x04CB) < ly - 9 && !S.shift) W_(0x04CB, ly - 9);
        return;
    }
    if (S.land && R(0x03A0) == 0x04) {
        if (S.hp & 0x80) W_(0x03E5, S.hp & 0x7F);
        S.land = S.hp = 0;
        TR("lands at page %d %02X,%02X (frame %u)\n", page, R(0x0486), R(0x04CB), S.frames);
    }
    if (!player_alive()) return;
    if (R(0x04B4) == 0 && (ar || (page >= g->first && page <= g->last))) enter_room(page);
    static int qa_full = -1;
    if (qa_full < 0) qa_full = QA("HP") != NULL;
    if (qa_full) { W_(0x03E5, 27); W_(0xA2, 0x20); }
    static int qa_hp = -1, qa_warp = -1, qa_end = -1;
    if (qa_warp < 0) { qa_warp = qa_num(QA("WARP")); qa_end = qa_num(QA("STAGES")); qa_hp = qa_num(QA("BOSS_HP")); }
    if (ar && qa_hp && R(0x0642) && R(0x03E5 + 8) < 0x80) {   /* his bar full and still: that energy; the player's stays full */
        W_(0x03E5, 27);
        if (S.body < 40) S.body = R(0x03E5 + 8) >= 0x1B ? S.body + 1 : 0;
        else if (S.body == 40) { W_(0x03E5 + 8, qa_hp); S.body = 41; TR("the boss is down to %d\n", qa_hp); }
    }
    const int qa = qa_warp > 0 && S.frames >= qa_warp;
    if (qa && qa_end > 0 && S.stages >= qa_end) { S.live = 0; W_(0xF0, 2); return; }   /* QA: a death */
    if (!qa) {
        if (ar || at_gate() || !mm6_coop_touch(touch)) return;
    }
    TR("teleporter of %d at page %d %02X,%02X (frame %u)\n", S.at, page, R(0x0486), R(0x04CB), S.frames);
    go_on();
    W_(0xF0, 2);
}
/* The Balloon or the Wire (mm6_tanks.c), which send him back in the stage itself: here they are the piece's end, as its teleporter. The
 * caller sets $F0 = 2. */
void mm6_endnes_go_on(void)
{
    if (!s_on || !S.run || !S.live || is_arena(S.at)) return;
    TR("sent on from %d\n", S.at);
    go_on();
}

/* ---- no boss intro screen before the first stage (3C:80C5, far call from 3F:F1A8) ------------- */
static int on_boss_show(uint16_t addr)
{
    (void)addr;
    return s_on && !cyc_mod_isolated() && S.run != 0;    /* RTS */
}

/* ---- savestate -------------------------------------------------------------------------------- */
static void reset(void) { memset(&S, 0, sizeof S); mm6_endnes_forget_last(); }
static int ss_get(uint8_t *out, int cap)
{
    if (cap < (int)sizeof S) return -1;
    S.version = SS_VERSION;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
enum { OLD_LEN = sizeof S - sizeof S.best[0] };          /* before Zero */
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || (len != (int)sizeof S && len != OLD_LEN) || in[0] != SS_VERSION || in[1] > GAMES) return 0;
    return !in[1] || in[offsetof(__typeof__(S), at)] < segs_of(in[1]) + arenas_of(in[1]);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    uint32_t best[MM6_ENDNES_CHARS + 1][GAMES];
    memcpy(best, S.best, sizeof best);
    reset();
    if (len) memcpy(&S, in, (size_t)len); else memcpy(S.best, best, sizeof best);   /* (a state from before: the records stay) */
    if (len == OLD_LEN) memcpy(S.best[MM6_ENDNES_CHARS], best[MM6_ENDNES_CHARS], sizeof best[0]);
    return 1;
}
void mm6_endnes_enable(int on)
{
    s_on = on;
    S.run = S.live = S.load = S.warp = S.land = S.left = 0;
    mm6_endnes_forget_last();
    nes_mod_set_function_hook_enabled("mm6.endnes.boss-show", on);
}
void mm6_endnes_register(void)
{
    reset();
    nes_mod_register_function_entry_plugin("mm6.endnes.boss-show", 0x80C5, on_boss_show);
    nes_mod_register_savestate_hook("mm6.endnes", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.endnes", ss_valid);
}

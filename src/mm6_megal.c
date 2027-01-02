/* [MG] WILY'S MEGALOPOLIS (user, 2026-12-26: "a mode where you go through every wily's / dr x / cossack stage in one go, but the order is
 * randomized"): the 53 castle stages of MM1-7, MM9 and MM10 as one run, shuffled, never the same game twice in a row.
 *
 * The user's rules: NORMAL, a game over begins the stage again; HARD, a game over ends the run; EXPERT, one life. It opens when every
 * game has been completed (by any character), as the Endless modes do.
 * The rest is this file's: three lives at the start, kept from stage to stage; every stage begins with full weapons; the save's weapons
 * and tanks. A run stays in the save between its stages, one for each difficulty and character. Leaving a stage (mm6_retry.c) goes back to the select page:
 * on NORMAL for nothing, on HARD for a life, on EXPERT it ends the run (its window asks first).
 *
 * The stages are the castles' own: their modules (mm6_wily1.c .. mm6_wily10.c, MM6's code) play them, and ask mm6_megal_clear() when one
 * is won, before they go on to their own next stage. Between two stages a card stands in MM6's castle-map screen (3B:BB4C, as the other
 * castles' maps do; its pictures: mm6_megal_art.c).
 * The player's own castle progress is put aside for the run (mm6_megal_real gives the save file the real one) and put back at its end.
 *
 * Hook: 3E:CE58, back to the select from the card. State: savestate record "mm6.megal"; the runs and records in save version 31
 * ([MM7] version 34: a run's bit 7 of `at`, MM7's stages are in it).
 * QA: MM6_MEGAL_OPEN=1; MM6_MEGAL_SEED=n; MM6_MEGAL_FIRST=a,b,... these stages (0-52, in k_castle's order) first; MM6_MEGAL_CLEAR=N wins each stage
 * after N frames; MM6_MEGAL_AUTO=1 the cards go on by themselves; MM6_MEGAL_LAST=n the run is n stages long; MM6_MEGAL_TRACE=1. */
#include "mm6_megal.h"
#include "mm6_char.h"
#include "mm6_crossover.h"
#include "mm6_endsup.h"
#include "mm6_net.h"
#include "mm6_save.h"
#include "mm6_cheats.h"
#include "mm6_select.h"
#include "mm6_weapons.h"
#include "mm6_wily1.h"
#include "mm6_wily10.h"
#include "mm6_wily2.h"
#include "mm6_wily3.h"
#include "mm6_wily4.h"
#include "mm6_wily5.h"
#include "mm6_wily7.h"
#include "mm6_wily9.h"
#include "mm6_lang.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define QA(n) getenv("MM6_MEGAL_" n)
#define MAP_51 0x0C                                       /* $51 while the card is up: MM6's castle map */
#define OWN 0x100                                         /* one of MM6's own stages: OWN | $51 */
enum { N = MM6_MEGAL_STAGES, CHARS = MM6_MEGAL_CHARS, LIVES = 2, MAX_TIME = 0xFFFFFF };
enum { PH_OFF, PH_PENDING, PH_RUN, PH_FIN };
enum { ASK_NONE, ASK_OVER };                              /* START OVER asks once more */
static const uint16_t k_saved[9] = {0xFB, 0xFC, 0xFA, 0xF7, 0xF9, 0xF8, 0xF4, 0x069C, 0x069D};   /* what the scenes in this screen keep (mm6_scene9.c) */

void mm6_view_overlay_megal(int on);                      /* mm6_view.c */

/* ---- the stages */
static const struct { int16_t first; uint8_t count, game; const char *name; } k_castle[] = {
    {MM6X_WILY1_FIRST, 4, 1, "DR.WILY"}, {MM6X_WILY2_FIRST, 6, 2, "DR.WILY"}, {MM6X_WILY3_FIRST, 6, 3, "DR.WILY"},
    {MM6X_COSSACK4_FIRST, 4, 4, "DR.COSSACK"}, {MM6X_WILY4_FIRST, 4, 4, "DR.WILY"}, {MM6X_DARK5_FIRST, 4, 5, "DARK MAN"}, {MM6X_WILY5X_FIRST, 4, 5, "DR.WILY"},
    {OWN | 8, 4, 6, "MR.X"}, {OWN | 12, 4, 6, "DR.WILY"}, {MM6X_WILY9_FIRST, 4, 9, "DR.WILY"}, {MM6X_WILY10_FIRST, 5, 10, "DR.WILY"},
    {MM6X_WILY7_FIRST, 4, 7, "DR.WILY"}};                 /* (last: the order of a run begun before stays) */
enum { CASTLES = sizeof k_castle / sizeof k_castle[0] };
static int castle_of(int i, int *at)
{
    int c = 0;
    while (c < CASTLES - 1 && i >= k_castle[c].count) i -= k_castle[c++].count;
    if (at) *at = i;
    return c;
}
static int code_of(int i) { int at; const int c = castle_of(i, &at); return k_castle[c].first + at; }
static int game_of(int i) { return k_castle[castle_of(i, NULL)].game; }
static int ready(int i) { const int k = code_of(i); return k & OWN || mm6_crossover_stage_ready(k); }
static const char *name_of(int i)
{
    static char s[20];
    int at;
    const int c = castle_of(i, &at);
    snprintf(s, sizeof s, "%s %d", k_castle[c].name, at + 1);
    return s;
}
/* ---- the state */
typedef struct {
    uint8_t at, lives, overs, best;                       /* stages won; lives left (as $A9); game overs; the most stages won (total: cleared) */
    uint16_t deaths;
    uint8_t with7, pad;                                   /* MM7's stages are in the run (older runs: no) */
    uint32_t seed, time, best_time;                       /* the order (24 bits, 0: no run); seconds; the fastest clear, 0 none */
} Rec;
static int total_of(const Rec *r)                         /* of a run; NULL: of a new one */
{
    static int last = -1;
    int n = 0;
    if (last < 0) last = QA("LAST") ? atoi(QA("LAST")) : 0;
    for (int i = 0; i < N; ++i) n += ready(i) && (!r || r->with7 || game_of(i) != 7);
    return last > 0 && last < n ? last : n;
}
typedef struct { uint8_t w1, w2, hub2, w3, r3, w4[3], w5[3], w9[3], w10[3], mode9; } Castles;
static struct {
    uint8_t version, run, phase, kind;                    /* run: the difficulty + 1 */
    uint8_t load, live, leave, lives;                     /* load: the next stage load is a new stage's; leave: the card goes back to the select; lives: $A9 a frame ago */
    uint8_t own_lives, sp, ticks, out;                    /* the player's lives before the run; MM6's main loop's stack; 1/60 s; the card fades out */
    uint8_t pick, ask, record, fall;                      /* fall: the stage just won + 1 */
    uint8_t saved[9], pad[3];
    uint32_t t, frames;                                   /* of the card; of the stage (deaths go on) */
    Castles own;                                          /* his castles' progress */
    uint8_t pad2[2];
    Rec last;                                             /* the run that just ended, for its card */
    Rec rec[CHARS][MEGAL_MODES];
    uint8_t was;                                          /* the difficulty played last + 1: the page opens on it */
    uint8_t own7[3];                                      /* [MM7] with `own` (older states: 0) */
    Rec zero[MEGAL_MODES];                                /* [ZERO] his (not in older states) */
} S;
enum { OLD_LEN = sizeof S - sizeof S.zero };
static Rec *recs(int who) { return who < CHARS ? S.rec[who] : S.zero; }
#define SS_VERSION 1
static int s_on;
static int trace(void) { static int t = -1; if (t < 0) t = QA("TRACE") != NULL; return t; }
#define TR(...) do { if (trace()) fprintf(stderr, "[megal] " __VA_ARGS__); } while (0)
static Rec *rec(void) { return &recs(mm6_char_who())[S.run ? S.run - 1 : 0]; }
static const char *const k_mode[MEGAL_MODES] = {"NORMAL", "HARD", "EXPERT"};

/* ---- the order: a function of the seed (and of which stages there are) */
static uint32_t next(uint32_t *r) { *r ^= *r << 13; *r ^= *r >> 17; *r ^= *r << 5; return *r; }
static void shuffle(uint32_t seed, int with7, uint8_t order[N])
{
    uint32_t r = seed * 0x9E3779B1u ^ 0x5DEECE66u;
    int left[11] = {0}, n = 0, last = 0;                  /* stages left of each game */
    uint8_t pool[N], used[N] = {0};
    if (!r) r = 1;
    for (int i = 0; i < 8; ++i) next(&r);
    for (int i = 0; i < N; ++i) if (ready(i) && (with7 || game_of(i) != 7)) { pool[n++] = (uint8_t)i; ++left[game_of(i)]; }
    for (int o = 0; o < n; ++o) {
        const int rest = n - o - 1;
        int may[N], m = 0, any[N], a = 0;
        for (int i = 0; i < n; ++i) {
            if (used[i]) continue;
            const int g = game_of(pool[i]);
            any[a++] = i;
            if (g == last) continue;
            int fits = 1;                                 /* what is left can still be told apart: no game with more than half */
            for (int h = 1; h <= 10; ++h) {
                const int c = left[h] - (h == g);
                if (h == g ? c > rest / 2 : c > (rest + 1) / 2) fits = 0;
            }
            if (fits) may[m++] = i;
        }
        const int p = m ? may[next(&r) % (unsigned)m] : any[next(&r) % (unsigned)a];
        used[p] = 1;
        order[o] = pool[p];
        last = game_of(pool[p]);
        --left[last];
    }
    for (int o = n; o < N; ++o) order[o] = 0xFF;
    const char *q = QA("FIRST");                          /* these first, the others as they are */
    for (int o = 0; q && *q && o < n; ++o) {
        char *end;
        const int want = (int)strtol(q, &end, 10);
        for (int i = o; i < n; ++i) if (order[i] == want) { memmove(order + o + 1, order + o, (size_t)(i - o)); order[o] = (uint8_t)want; break; }
        q = *end == ',' ? end + 1 : "";
    }
}
static const uint8_t *order_of(const Rec *r)
{
    static uint8_t order[N];                              /* (kept only so as not to work it out every frame) */
    static uint32_t seed;
    static int n, with7;
    if (seed != r->seed || n != total_of(r) || with7 != r->with7 || !seed) { shuffle(r->seed, r->with7, order); seed = r->seed; n = total_of(r); with7 = r->with7; }
    return order;
}
static int stage_at(const Rec *r) { const int i = r->at < total_of(r) ? order_of(r)[r->at] : 0xFF; return i < N ? i : 0; }

static void new_run(void)
{
    Rec *r = rec();
    const char *q = QA("SEED");
    r->seed = (q ? (uint32_t)strtoul(q, NULL, 0) : (mm6_net_clock() ^ (uint32_t)R(0x92) << 12 ^ (uint32_t)R(0xF3) << 4)) & 0xFFFFFF;
    if (!r->seed) r->seed = 1;
    r->with7 = 1;
    r->at = r->overs = 0;
    r->deaths = 0; r->time = 0;
    r->lives = S.run - 1 == MEGAL_EXPERT ? 0 : LIVES;
    TR("%s: a new run, seed %06X, %d stages\n", k_mode[S.run - 1], (unsigned)r->seed, total_of(r));
    if (trace()) for (int i = 0; i < total_of(r); ++i) { const int s = order_of(r)[i]; fprintf(stderr, "[megal]   %2d. MM%d %s (%d)\n", i + 1, game_of(s), name_of(s), s); }
}

/* ---- the select page */
static const uint8_t k_games[9] = {1, 2, 3, 4, 5, 6, 7, 9, 10};
static int game_there(int g) { for (int i = 0; i < N; ++i) if (game_of(i) == g && ready(i)) return 1; return 0; }
static int games(int *done)
{
    int n = 0;
    *done = 0;
    for (int i = 0; i < 9; ++i) if (game_there(k_games[i])) { ++n; *done += mm6_char_completed(k_games[i]); }
    return n;
}
int mm6_megal_there(void) { int d; return s_on && games(&d) > 1; }
int mm6_megal_open(void)
{
    static int q = -1;
    int d;
    if (q < 0) q = QA("OPEN") != NULL;
    for (int c = 0; c <= CHARS && mm6_megal_there(); ++c)  /* once open, it stays so (a game that came later does not shut it) */
        for (int m = 0; m < MEGAL_MODES; ++m) if (recs(c)[m].best || recs(c)[m].seed) return 1;
    return mm6_megal_there() && (q || games(&d) == d);
}

/* ---- his castles' own progress */
static void put_aside(void)
{
    Castles *c = &S.own;
    c->w1 = mm6_wily1_progress(); c->w2 = mm6_wily2_progress(); c->hub2 = mm6_wily2_hub_done(); c->w3 = mm6_wily3_progress(); c->r3 = mm6_wily3_refights();
    c->w4[0] = mm6_wily4_beaten(); c->w4[1] = mm6_wily4_flags(); c->w4[2] = mm6_wily4_refights();
    c->w5[0] = mm6_wily5_beaten(); c->w5[1] = mm6_wily5_flags(); c->w5[2] = mm6_wily5_refights();
    c->w9[0] = mm6_wily9_beaten(0); c->w9[1] = mm6_wily9_flags(0); c->w9[2] = mm6_wily9_refights_of(0);
    c->w10[0] = mm6_wily10_beaten(); c->w10[1] = mm6_wily10_flags(); c->w10[2] = mm6_wily10_refights();
    S.own7[0] = mm6_wily7_beaten(); S.own7[1] = mm6_wily7_flags(); S.own7[2] = mm6_wily7_refights();
    c->mode9 = (uint8_t)mm6_crossover_mm9_mode();
    mm6_crossover_set_mm9_mode(0);                        /* MM9's castle as it is, not Hero's */
}
static void put_back(void)
{
    const Castles *c = &S.own;
    mm6_wily1_set_progress(c->w1); mm6_wily2_set_progress(c->w2); mm6_wily2_set_hub(c->hub2); mm6_wily3_set_progress(c->w3); mm6_wily3_set_refights(c->r3);
    mm6_wily4_set(c->w4[0], c->w4[1], c->w4[2]);
    mm6_wily5_set_progress(c->w5[0], c->w5[1], c->w5[2]);
    mm6_wily9_set_progress(0, c->w9[0], c->w9[1], c->w9[2]);
    mm6_wily10_set_progress(c->w10[0], c->w10[1], c->w10[2]);
    mm6_wily7_set_progress(S.own7[0], S.own7[1], S.own7[2]);
    mm6_crossover_set_mm9_mode(c->mode9);
}
static void no_refights(void)                             /* a stage of the run begins: its rematches are all to be fought */
{
    mm6_wily2_set_hub(0); mm6_wily3_set_refights(0); mm6_wily4_set_refights(0); mm6_wily5_set_refights(0); mm6_wily9_set_refights(0); mm6_wily10_set_refights(0); mm6_wily7_set_refights(0);
}
void mm6_megal_real(uint8_t *b)                           /* mm6_save.c's file bytes */
{
    const Castles *c = &S.own;
    if (!S.run) return;
    b[19] = c->w2; b[20] = c->hub2; b[27] = c->w3; b[28] = c->r3; b[32] = c->w1;
    memcpy(b + 29, c->w4, 3); memcpy(b + 40, c->w5, 3); memcpy(b + 51, c->w9, 3); memcpy(b + 117, c->w10, 3); memcpy(b + 393, S.own7, 3);
}

/* ---- the flow */
static void go(uint16_t addr)                             /* the hook's RTS goes to addr (as mm6_exit.c) */
{
    CycModRegs r;
    cyc_mod_regs(&r);
    const uint8_t s = (uint8_t)(r.s - 2);
    W(0x0100 + (uint8_t)(s + 1), addr - 1);
    W(0x0100 + (uint8_t)(s + 2), (addr - 1) >> 8);
    r.s = s;
    cyc_mod_set_regs(&r);
}
static void choose_stage(void) { const int k = code_of(stage_at(rec())); mm6_crossover_choose(k & OWN ? -1 : k); }
static void card(int kind)                                /* in MM6's castle-map screen, then CE58 and CDC3 load the stage */
{
    S.kind = (uint8_t)kind; S.phase = PH_PENDING;
    S.live = S.leave = S.load = S.pick = S.ask = S.out = 0;
    S.t = 0;
    if (kind == MEGAL_OVER || kind == MEGAL_DONE) mm6_crossover_choose(-1); else choose_stage();
}
static void card_from_stage(int kind) { card(kind); W(0x51, MAP_51); W(0xF0, 4); }   /* 3E:CDBD */
static void leave_run(void)
{
    put_back();
    W(0xA9, S.own_lives);
    S.run = S.phase = S.live = S.load = S.leave = 0;
    mm6_crossover_choose(-1);
    W(0x51, 0); W(0xF0, 0);
    W(0x48, 0x50);                                        /* CA3D's faded-out level */
    mm6_select_show_game(MM6_MEGAL_PAGE);
    mm6_save_write();
}
static void end_run(int won)                              /* its card comes; the record is the most stages, then the shortest time */
{
    Rec *r = rec();
    S.record = r->at > r->best || (won && (!r->best_time || r->time < r->best_time));
    if (r->at > r->best) r->best = r->at;
    if (won && (!r->best_time || r->time < r->best_time)) r->best_time = r->time ? r->time : 1;
    S.last = *r;
    r->seed = 0; r->at = r->overs = 0; r->deaths = 0; r->time = 0; r->lives = 0;
    fprintf(stderr, "[megal] %s: the run ends, %s: %u of %d stages, %u deaths, %u game overs, %u s%s\n", k_mode[S.run - 1], won ? "every stage won" : "lost",
            S.last.at, total_of(&S.last), S.last.deaths, S.last.overs, (unsigned)S.last.time, S.record ? ", a new record" : "");
    card_from_stage(won ? MEGAL_DONE : MEGAL_OVER);
    mm6_save_write();
}
int mm6_megal_choose(int mode)
{
    if (!mm6_megal_open() || mode < 0 || mode >= MEGAL_MODES) return 0;
    S.run = S.was = (uint8_t)(mode + 1);
    S.own_lives = R(0xA9);
    put_aside();
    Rec *r = rec();
    S.fall = S.record = 0;
    if (r->seed && r->at >= total_of(r)) r->seed = 0;         /* (the run of a build with more stages) */
    const int fresh = !r->seed || (!r->at && !r->time && !r->deaths);
    if (fresh) new_run();
    card(fresh ? MEGAL_NEW : MEGAL_GOON);
    return 1;
}
int mm6_megal_run(void) { return S.run != 0; }
int mm6_megal_column(void) { return S.was - 1; }
int mm6_megal_clear(void)
{
    if (!s_on || !S.run || !S.live) return 0;
    Rec *r = rec();
    const int i = stage_at(r);
    S.live = 0;
    r->lives = R(0xA9);
    TR("%2d. MM%d %s won (lives %u, deaths %u, %u s)\n", r->at + 1, game_of(i), name_of(i), r->lives, r->deaths, (unsigned)r->time);
    S.fall = (uint8_t)(i + 1);
    ++r->at;
    if (r->at >= total_of(r)) { end_run(1); return 1; }
    if (r->at > r->best) r->best = r->at;
    card_from_stage(MEGAL_CLEARED);
    mm6_save_write();
    return 1;
}
void mm6_megal_spared(void) { if (s_on && S.run && S.live) S.lives = (uint8_t)(R(0xA9) + 1); }   /* (_result: one is gone) */
static int strict(void) { return S.run - 1 != MEGAL_NORMAL && !mm6_cheats_lives(); }   /* leaving a stage costs something */
int mm6_megal_result(void)
{
    const int f = R(0xF0);
    if (!s_on || !S.run || !S.live) return 0;
    Rec *r = rec();
    if (f == 1) return R(0x51) >= 8 && mm6_crossover_current() < 0 ? mm6_megal_clear() : 0;   /* MM6's own: nobody else asks */
    if (f == 2) {                                         /* a death, or a castle's teleporter: then no life is gone (38:8E8A) */
        S.live = 0;
        if (R(0xA9) >= S.lives) return 0;
        if (r->deaths < 0xFFFF) ++r->deaths;
        r->lives = S.lives = R(0xA9);
        mm6_save_write();
        return 0;
    }
    if (f != 3) return 0;
    if (r->deaths < 0xFFFF) ++r->deaths;
    S.fall = 0;
    if (S.run - 1 != MEGAL_NORMAL) { end_run(0); return 1; }
    if (r->overs < 0xFF) ++r->overs;
    r->lives = LIVES;
    TR("game over in MM%d %s\n", game_of(stage_at(r)), name_of(stage_at(r)));
    card_from_stage(MEGAL_RETRY);
    mm6_save_write();
    return 1;
}
/* 39:918E JMP D1F3, the end of MM6's last fight, the screen dark: out of it to the end of the play loop, as won */
int mm6_megal_ending(void)
{
    if (!s_on || !S.run || cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    r.s = S.sp;
    cyc_mod_set_regs(&r);
    W(0xF0, 1);
    go(0xCD6E);
    return 1;
}
void mm6_megal_stage_begin(void)
{
    if (!s_on || !S.run) return;
    CycModRegs regs;
    cyc_mod_regs(&regs);
    S.sp = (uint8_t)(regs.s + 2);                         /* (the JSR's) */
    if (S.load) {
        const Rec *r = rec();
        const int i = stage_at(r), k = code_of(i);
        S.load = 0; S.frames = 0; S.fall = 0;
        W(0x51, k & OWN ? k & 15 : 0);
        no_refights();
        for (int w = 1; w <= 9; ++w) if (R(0x0688 + w) != 0x80) W(0x0688 + w, 0x1B);   /* 3B:BA3F fills them on MM6's first nine stages only */
        for (int w = 0; w < 64 && mm6_weapons_refill_all(1); ++w) mm6_weapons_refill_all(0);
        W(0xA9, r->lives);
        TR("%2d. MM%d %s loads (stage %s%d)\n", r->at + 1, game_of(i), name_of(i), k & OWN ? "$" : "", k & 255);
    }
    S.lives = R(0xA9);
    S.live = 1;
}
void mm6_megal_frame(void)
{
    if (!s_on || !S.run || !S.live || cyc_mod_isolated() || R(0xF0)) return;
    if (S.run - 1 == MEGAL_EXPERT && R(0xA9)) W(0xA9, 0); /* one life: extra ones do not count */
    S.lives = R(0xA9);
    ++S.frames;
    if (S.frames == 2) TR("    rematches done: %02X %02X %02X %02X %02X %02X\n", mm6_wily2_hub_done(), mm6_wily3_refights(), mm6_wily4_refights(), mm6_wily5_refights(), mm6_wily9_refights_of(0), mm6_wily10_refights() | mm6_wily7_refights());
    if (++S.ticks >= 60) { S.ticks = 0; if (rec()->time < MAX_TIME) ++rec()->time; }
    static int clear_at = -1;
    if (clear_at < 0) clear_at = QA("CLEAR") ? atoi(QA("CLEAR")) : 0;
    if (clear_at > 0 && S.frames == (uint32_t)clear_at) W(0xF0, 1);
}
int mm6_megal_leave_cost(void)
{
    return !S.run || !strict() ? 0 : S.run - 1 == MEGAL_EXPERT || !R(0xA9) ? 2 : 1;
}
int mm6_megal_exit_stage(void)
{
    Rec *r = rec();
    S.live = 0; S.fall = 0;
    if (strict() && (S.run - 1 == MEGAL_EXPERT || !R(0xA9))) { end_run(0); return 1; }
    r->lives = (uint8_t)(R(0xA9) - strict());
    TR("left MM%d %s (lives %u)\n", game_of(stage_at(r)), name_of(stage_at(r)), r->lives);
    leave_run();
    return 0;
}
/* 3E:CE58 (JSR from CD49), the card done: back to the stage select (CD41) */
static int on_new_stage(uint16_t addr)
{
    (void)addr;
    if (!s_on || !S.run || !S.leave || cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    W(0x0100 + (uint8_t)(r.s + 1), 0x40);
    W(0x0100 + (uint8_t)(r.s + 2), 0xCD);
    leave_run();
    return 1;
}

/* ---- the card */
static int options(const char *out[3])
{
    if (S.ask) { out[0] = "NO"; out[1] = "YES"; return 2; }
    int n = 0;
    switch (S.kind) {
    case MEGAL_NEW: out[n++] = mm6_tr_in("MEGALOPOLIS", "START"); break;
    case MEGAL_RETRY: out[n++] = "RETRY STAGE"; break;
    case MEGAL_OVER: out[n++] = "NEW RUN"; break;
    case MEGAL_DONE: break;
    default: out[n++] = "GO ON";
    }
    out[n++] = "STAGE SELECT";
    if (S.kind == MEGAL_GOON) out[n++] = "START OVER";
    return n;
}
int mm6_megal_roll_at(int t)                              /* quick, then slower and slower */
{
    static const uint8_t at[MEGAL_STEPS] = {0, 3, 6, 9, 12, 15, 18, 22, 26, 31, 37, 44, 53, MEGAL_ROLL - 1};
    int i = 0;
    while (i < MEGAL_STEPS - 1 && t >= at[i + 1]) ++i;
    return i;
}
static int roll_from(void) { return S.kind == MEGAL_CLEARED ? MEGAL_FALL : S.kind == MEGAL_NEW ? 20 : -1; }   /* the tick it starts, -1: the stage is known */
static int card_ready(void) { const int f = roll_from(); return S.t >= (uint32_t)(f < 0 ? 20 : f + MEGAL_ROLL); }
static int step(void)                                     /* one frame; 1 = the card is done */
{
    if (S.out) return ++S.out > 18;
    ++S.t;
    uint8_t press = R(0x42);
    const int from = roll_from(), t = (int)S.t - from;
    if (S.t == 6 && S.fall) W(0xDC, 0x36);                /* the tower: MM6's explosion */
    if (!card_ready()) {
        if (from >= 0 && t >= 0 && (t == 0 || mm6_megal_roll_at(t) != mm6_megal_roll_at(t - 1))) W(0xDC, 0x32);
        if (S.t > 12 && press & 0x90) S.t = (uint32_t)(from < 0 ? 20 : from + MEGAL_ROLL);
        return 0;
    }
    if (from >= 0 && t == MEGAL_ROLL) W(0xDC, 0x33);
    const char *o[3];
    const int n = options(o);
    static int automatic = -1;
    if (automatic < 0) automatic = QA("AUTO") != NULL;
    if (automatic && S.t % 30 == 29) press |= 0x80;
    if (press & 0x0C) { S.pick = (uint8_t)((S.pick + (press & 0x04 ? 1 : n - 1)) % n); W(0xDC, 0x32); }
    if (S.ask && press & 0x40) { S.ask = 0; S.pick = 2; W(0xDC, 0x32); return 0; }
    if (!(press & 0x90)) return 0;
    W(0xDC, 0x33);
    if (S.ask) {
        const int yes = S.pick == 1;
        S.ask = 0; S.pick = 2;
        if (yes) { new_run(); card(MEGAL_NEW); S.phase = PH_RUN; mm6_save_write(); }
        return 0;
    }
    if (S.kind == MEGAL_DONE || S.pick == 1) { S.leave = 1; S.out = 1; return 0; }
    if (S.pick == 2) { S.ask = ASK_OVER; S.pick = 0; return 0; }
    if (S.kind == MEGAL_OVER) { S.fall = 0; new_run(); card(MEGAL_NEW); S.phase = PH_RUN; mm6_save_write(); return 0; }
    S.out = 1; S.load = 1;
    return 0;
}
int mm6_megal_active(void) { return S.phase == PH_RUN || S.phase == PH_FIN; }
static void overlay(void) { mm6_view_overlay_megal(mm6_megal_active()); }
int mm6_megal_on_map(void)                                /* 3B:BB4C (as mm6_scene9.c) */
{
    if (!s_on || !S.run || S.phase != PH_PENDING || cyc_mod_isolated()) return 0;
    for (int i = 0; i < 9; ++i) S.saved[i] = R(k_saved[i]);
    S.phase = PH_RUN;
    W(0xFD, 0);
    cyc_mod_io_write(0x2001, 0);
    for (int i = 0; i < 0x20; ++i) W(0x0360 + i, 0x0F);
    W(0x46, 1);
    W(0xDC, S.kind == MEGAL_OVER ? 0x14 : S.kind == MEGAL_DONE ? 0x13 : 0x12);   /* MM6's game over, its victory, its castle map's (its screen asks for that one itself) */
    overlay();
    TR("card %d: %u of %d won\n", S.kind, S.kind >= MEGAL_OVER ? S.last.at : rec()->at, total_of(S.kind >= MEGAL_OVER ? &S.last : rec()));
    CycModRegs r;
    cyc_mod_regs(&r);
    const uint8_t s = (uint8_t)(r.s - 2);                 /* push $BB4E: "return" to BB4F */
    W(0x0100 + (uint8_t)(s + 1), 0x4E);
    W(0x0100 + (uint8_t)(s + 2), 0xBB);
    r.s = s;
    cyc_mod_set_regs(&r);
    return 1;
}
int mm6_megal_on_wait(void)                               /* 3E:C5F6, from BB51: one frame */
{
    if (!mm6_megal_active() || cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    const uint16_t lo = (uint16_t)(0x0100 + (uint8_t)(r.s + 1)), hi = (uint16_t)(0x0100 + (uint8_t)(r.s + 2));
    if ((R(lo) | R(hi) << 8) != 0xBB53) return 0;
    if (S.phase == PH_FIN) {
        for (int i = 0; i < 9; ++i) W(k_saved[i], S.saved[i]);
        for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
        W(0xFD, 0);
        W(0x48, 0x50);                                    /* the NMI turns rendering off */
        S.phase = PH_OFF;
        overlay();
        W(lo, 0x9D); W(hi, 0xBB);                         /* after the wait: BB9E RTS */
    } else {
        if (step()) S.phase = PH_FIN;
        W(lo, 0x4E); W(hi, 0xBB);                         /* after the wait: BB4F again */
        cyc_mod_io_write(0x2001, 0);
    }
    r.a = 1;
    cyc_mod_set_regs(&r);
    return 1;
}
static void towers(uint8_t down[N], const Rec *r)
{
    for (int i = 0; i < N; ++i) down[i] = ready(i) && (!r->seed || r->with7 || game_of(i) != 7) ? 0 : 2;
    if (!r->seed) return;
    const uint8_t *o = order_of(r);
    for (int i = 0; i < r->at && i < N; ++i) if (o[i] < N) down[o[i]] = 1;
}
int mm6_megal_paint(uint32_t *out, int width, int origin)
{
    if (!mm6_megal_active()) return 0;
    if (!out) return 1;
    const int over = S.kind == MEGAL_OVER || S.kind == MEGAL_DONE;
    const Rec *r = over ? &S.last : rec();
    const int i = over ? 0 : stage_at(r), from = roll_from();
    MegalCard c;
    memset(&c, 0, sizeof c);
    c.kind = S.kind; c.t = (int)S.t;
    c.level = S.phase == PH_FIN ? 4 : S.out ? S.out / 4 : S.t < 16 ? 4 - (int)S.t / 4 : 0;
    if (c.level > 4) c.level = 4;
    c.mode = S.run - 1; c.at = r->at; c.total = total_of(r); c.lives = r->lives; c.best = over ? rec()->best : r->best;
    c.game = game_of(i); c.name = name_of(i);
    c.deaths = r->deaths; c.overs = r->overs; c.time = r->time; c.best_time = rec()->best_time;
    towers(c.down, r);
    c.mark = over ? -1 : i; c.fall = (int)S.fall - 1;
    if (from >= 0 && !card_ready()) {                     /* the lights run over the towers that stand */
        int up[N], n = 0;
        for (int k = 0; k < N; ++k) if (!c.down[k]) up[n++] = k;
        const int t = (int)S.t - from, s = t < 0 ? 0 : mm6_megal_roll_at(t);
        if (t < 0) c.mark = -1;
        else if (s < MEGAL_STEPS - 1 && n) c.mark = up[(unsigned)(r->seed + (unsigned)(r->at * 7 + s * (s + 11)) * 13u) % (unsigned)n];
        if (c.mark >= 0) { c.game = game_of(c.mark); c.name = name_of(c.mark); }
    } else if (S.t >= 20) c.options = options(c.option);
    c.pick = S.pick; c.ask = S.ask; c.record = S.record;
    mm6_megal_art_card(out, width, origin, &c);
    return 1;
}
int mm6_megal_page_paint(uint32_t *out, int width, int origin, int level)
{
    if (!out) return 1;
    MegalPage p;
    memset(&p, 0, sizeof p);
    p.t = (int)(cyc_ring_frame & 0xFFFF);                 /* (the picture only) */
    p.level = 4 - level;
    p.open = mm6_megal_open();
    p.games = games(&p.done);
    p.total = total_of(NULL);
    p.col = R(0x04) < 3 ? R(0x04) : 0;
    for (int m = 0; m < MEGAL_MODES; ++m) {
        const Rec *r = &recs(mm6_char_who())[m];
        p.m[m].run = r->seed && (r->at || r->time || r->deaths);
        p.m[m].at = r->at; p.m[m].of = total_of(r); p.m[m].best = r->best; p.m[m].best_time = r->best_time;
    }
    towers(p.down, &recs(mm6_char_who())[p.col]);
    mm6_megal_art_page(out, width, origin, &p);
    return 1;
}

/* ---- the save: for each character, for each difficulty */
static void put(uint8_t **p, uint32_t v, int n) { while (n--) { *(*p)++ = (uint8_t)v; v >>= 8; } }
static uint32_t get(const uint8_t **p, int n) { uint32_t v = 0; for (int i = 0; i < n; ++i) v |= (uint32_t)*(*p)++ << (8 * i); return v; }
static void put_recs(uint8_t *p, int c)
{
    for (int m = 0; m < MEGAL_MODES; ++m) {
        const Rec *r = &recs(c)[m];
        put(&p, r->at | (r->with7 ? 0x80 : 0), 1); put(&p, r->lives, 1); put(&p, r->seed, 3); put(&p, r->deaths, 2); put(&p, r->overs, 1); put(&p, r->time, 3); put(&p, r->best, 1); put(&p, r->best_time, 3);
    }
}
static void get_recs(const uint8_t *in, int c)
{
    for (int m = 0; m < MEGAL_MODES; ++m) {
        Rec *r = &recs(c)[m];
        r->at = (uint8_t)get(&in, 1); r->with7 = r->at >> 7; r->at &= 0x7F; r->lives = (uint8_t)get(&in, 1); r->seed = get(&in, 3); r->deaths = (uint16_t)get(&in, 2); r->overs = (uint8_t)get(&in, 1);
        r->time = get(&in, 3); r->best = (uint8_t)get(&in, 1); r->best_time = get(&in, 3);
        if (r->at >= N) r->at = 0, r->seed = 0;
        if (r->best > N) r->best = N;
        if (r->lives > 9) r->lives = 9;
    }
}
void mm6_megal_save(uint8_t out[MM6_MEGAL_SAVE]) { for (int c = 0; c < CHARS; ++c) put_recs(out + MM6_MEGAL_ZERO * c, c); }
void mm6_megal_load(const uint8_t *in)
{
    if (S.run) { S.run = S.phase = S.live = S.load = S.leave = 0; overlay(); }
    memset(S.rec, 0, sizeof S.rec);
    memset(S.zero, 0, sizeof S.zero);
    S.was = 0;
    for (int c = 0; in && c < CHARS; ++c) get_recs(in + MM6_MEGAL_ZERO * c, c);
}
void mm6_megal_save_zero(uint8_t out[MM6_MEGAL_ZERO]) { put_recs(out, CHARS); }   /* [ZERO] */
void mm6_megal_load_zero(const uint8_t *in) { if (in) get_recs(in, CHARS); else memset(S.zero, 0, sizeof S.zero); }

/* ---- savestate */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < (int)sizeof S) return -1;
    S.version = SS_VERSION;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    return in && (len == (int)sizeof S || len == OLD_LEN) && in[0] == SS_VERSION && in[1] <= MEGAL_MODES && in[2] <= PH_FIN && in[3] < MEGAL_KINDS && in[offsetof(__typeof__(S), was)] <= MEGAL_MODES;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) memcpy(&S, in, (size_t)len); else S.run = S.phase = S.live = S.load = S.leave = 0;   /* (a state from before: the runs stay) */
    overlay();
    return 1;
}
void mm6_megal_enable(int on)
{
    s_on = on;
    S.run = S.phase = S.live = S.load = S.leave = 0;
    overlay();
    nes_mod_set_function_hook_enabled("mm6.megal.new-stage", on);
}
void mm6_megal_register(void)
{
    memset(&S, 0, sizeof S);
    nes_mod_register_function_entry_plugin("mm6.megal.new-stage", 0xCE58, on_new_stage);
    nes_mod_register_savestate_hook("mm6.megal", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.megal", ss_valid);
}

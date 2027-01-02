/* [ES] Super Endless (user, 2026-12-23): one run through the Endless of every game that is there, MM1-7 (mm6_endnes.c), MM9 (mm6_end9.c)
 * and MM10 (mm6_end10.c).
 *
 * The user's rules: every game as likely as another, never the same one twice in a row; five segments, then a Robot Master; none
 * of them again before all have been met; the damage he takes rises by 1 after every eighth (at most 28), as in the other modes;
 * the save's weapons and tanks; one life. The rest is MM9's: a screen counts when it is not among the last eight.
 *
 * This file only chooses and counts. A segment is played by its own game's module as in that game's Endless; at its end that module lets
 * go of the run (mm6_endsup_next) and the next game's takes it (mm6_*_take).
 *
 * State: savestate record "mm6.endsup"; the records in save version 29.
 * QA: MM6_ENDN_GAME=11 any stage picked starts it; MM6_ENDS_OPEN=1 every Endless is open; MM6_ENDS_SEED=n; MM6_ENDS_FIRST=g.e the first segment (past
 * the segments: the arenas); MM6_ENDS_BOSSES=1 arenas only; MM6_ENDS_TRACE=1. The modules' own (MM6_ENDN_*, MM6_END9_*, MM6_END10_*) work too. */
#include "mm6_endsup.h"
#include "mm6_net.h"
#include "mm6_endnes.h"
#include "mm6_stats.h"
#include "mm6_end9.h"
#include "mm6_end10.h"
#include "mm6_char.h"
#include "mm6_save.h"
#include "cyc_mod.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W_(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define QA(n) getenv("MM6_ENDS_" n)
enum { GAMES = 10, RECENT = 8, SEGS_BACK = 8, MAX_LEVEL = 28, MAX_COUNT = 99999, CYCLE = 8 };

static struct {
    uint8_t version;
    uint8_t run;
    uint8_t game, e;                                     /* playing or loading: segment e of its game (past the segments: an arena) */
    uint8_t lives;                                       /* MM6's lives when the run started */
    uint8_t level, bosses, segs;                         /* bosses since the level rose, segments since the last boss */
    uint8_t last_boss_game, last_boss;
    uint8_t met[GAMES + 1];                              /* the Robot Masters met, by game */
    uint8_t mm6_done;                                    /* bit per character: MM6's ending reached */
    uint16_t back[SEGS_BACK];                            /* the last segments: game << 8 | e, 0 none */
    uint16_t stages;                                     /* of this run (QA) */
    uint32_t recent[RECENT];                             /* the last screens: game << 16 | room, 0 none */
    uint32_t rnd, count;
    int32_t last;
    uint32_t best[MM6_ENDSUP_CHARS + 1];                 /* (the last one: Zero's; not in older states) */
} S;
enum { OLD_LEN = sizeof S - sizeof S.best[0] };
#define SS_VERSION 1
static int trace(void) { static int t = -1; if (t < 0) t = QA("TRACE") != NULL; return t; }
#define TR(...) do { if (trace()) fprintf(stderr, "[endsup] " __VA_ARGS__); } while (0)

/* ---- the games --------------------------------------------------------------------------------- */
int mm6_endsup_there(int g) { return g == 9 ? mm6_end9_there() : g == 10 ? mm6_end10_there() : g >= 1 && g <= 7 && mm6_endnes_there(g); }
static int segs_of(int g) { return g == 9 ? mm6_end9_segs() : g == 10 ? mm6_end10_segs() : mm6_endnes_segs(g); }
static int arenas_of(int g) { return g > 7 ? 8 : mm6_endnes_arenas(g); }
static int ready(int g, int e) { return g == 9 ? mm6_end9_ready(e) : g == 10 ? mm6_end10_ready(e) : 1; }   /* (MM1-7: mm6_endnes_there looks at all) */

static int all_open(void) { static int q = -1; if (q < 0) q = QA("OPEN") != NULL; return q; }
void mm6_endsup_mm6_ending(void) { S.mm6_done |= (uint8_t)(1u << mm6_char_who()); }
int mm6_endsup_mm6_completed(void) { return S.mm6_done != 0; }
int mm6_endsup_game_open(int g) { return mm6_endsup_there(g) && (all_open() || mm6_char_completed(g)); }
static int played(int g) { return g <= 7 ? mm6_endnes_any_best(g) : mm6_char_any_end(g); }
int mm6_endsup_total(void) { int n = 0; for (int g = 1; g <= GAMES; ++g) n += mm6_endsup_there(g); return n; }
int mm6_endsup_played(void) { int n = 0; for (int g = 1; g <= GAMES; ++g) n += mm6_endsup_game_open(g) && played(g); return n; }
static int had(void) { for (int c = 0; c <= MM6_ENDSUP_CHARS; ++c) if (S.best[c]) return 1; return 0; }   /* (a game that came later does not shut it again) */
int mm6_endsup_open(void) { const int n = mm6_endsup_total(); return n > 1 && (all_open() || had() || mm6_endsup_played() == n); }

/* ---- the records ------------------------------------------------------------------------------- */
uint32_t mm6_endsup_best(void) { return S.best[mm6_char_who()]; }
int32_t mm6_endsup_last(void) { return S.last; }
void mm6_endsup_forget_last(void) { S.last = -1; }
void mm6_endsup_save(uint8_t out[MM6_ENDSUP_SAVE])
{
    for (int c = 0; c < MM6_ENDSUP_CHARS; ++c, out += 3) { const uint32_t n = S.best[c]; out[0] = (uint8_t)n; out[1] = (uint8_t)(n >> 8); out[2] = (uint8_t)(n >> 16); }
    *out = S.mm6_done;
}
void mm6_endsup_load(const uint8_t *in)
{
    memset(S.best, 0, sizeof S.best);
    S.mm6_done = 0;
    if (!in) return;
    for (int c = 0; c < MM6_ENDSUP_CHARS; ++c, in += 3) {
        const uint32_t n = (uint32_t)in[0] | (uint32_t)in[1] << 8 | (uint32_t)in[2] << 16;
        S.best[c] = n > MAX_COUNT ? MAX_COUNT : n;
    }
    S.mm6_done = *in & 15;
}
void mm6_endsup_save_zero(uint8_t out[3]) { const uint32_t n = S.best[MM6_ENDSUP_CHARS]; out[0] = (uint8_t)n; out[1] = (uint8_t)(n >> 8); out[2] = (uint8_t)(n >> 16); }   /* [ZERO] */
void mm6_endsup_load_zero(const uint8_t *in)
{
    const uint32_t n = in ? (uint32_t)in[0] | (uint32_t)in[1] << 8 | (uint32_t)in[2] << 16 : 0;
    S.best[MM6_ENDSUP_CHARS] = n > MAX_COUNT ? MAX_COUNT : n;
}

/* ---- the chooser ------------------------------------------------------------------------------- */
static unsigned rnd(void) { S.rnd = S.rnd * 0x41C64E6Du + 0x3039u; return S.rnd >> 16; }   /* MM9's */
/* one of the games in mask, but the one just played only if there is no other */
static int pick_game(unsigned mask)
{
    if (mask & ~(1u << S.game)) mask &= ~(1u << S.game);
    int n = 0, list[GAMES];
    for (int g = 1; g <= GAMES; ++g) if (mask >> g & 1) list[n++] = g;
    return n ? list[rnd() % (unsigned)n] : 0;
}
static unsigned unmet(void)
{
    unsigned m = 0;
    for (int g = 1; g <= GAMES; ++g) if (mm6_endsup_there(g) && S.met[g] != (1u << arenas_of(g)) - 1) m |= 1u << g;
    return m;
}
static void choose(void)
{
    ++S.stages;
    if (S.segs < 5 && !QA("BOSSES")) {
        if (S.segs == 0 && S.bosses >= CYCLE) { S.bosses = 0; if (S.level < MAX_LEVEL) ++S.level; }
        unsigned there = 0;
        for (int g = 1; g <= GAMES; ++g) if (mm6_endsup_there(g)) there |= 1u << g;
        const int g = pick_game(there), n = segs_of(g);
        int e, tries = 0, again;
        do {
            e = (int)(rnd() % (unsigned)n);
            again = !ready(g, e);
            for (int i = 0; i < SEGS_BACK; ++i) again |= S.back[i] == (g << 8 | e);
        } while (again && ++tries < 4096);
        memmove(S.back + 1, S.back, sizeof S.back - sizeof S.back[0]);
        S.back[0] = (uint16_t)(g << 8 | e);
        ++S.segs;
        S.game = (uint8_t)g; S.e = (uint8_t)e;
        return;
    }
    S.segs = 0; ++S.bosses;
    if (!unmet()) memset(S.met, 0, sizeof S.met);        /* all of them met: again from the start */
    const int g = pick_game(unmet()), n = arenas_of(g);
    int b, tries = 0;
    do b = (int)(rnd() % (unsigned)n); while (((S.met[g] >> b & 1) || (g == S.last_boss_game && b == S.last_boss) || !ready(g, segs_of(g) + b)) && ++tries < 4096);
    S.met[g] |= (uint8_t)(1u << b);
    S.last_boss_game = (uint8_t)g; S.last_boss = (uint8_t)b;
    S.game = (uint8_t)g; S.e = (uint8_t)(segs_of(g) + b);
}
/* the module of S.game takes the run: its stage loads (start: the select will load it) */
static int give(int hp, int start)
{
    TR("%u: MM%d %s %d (count %u, level %u, boss %u, segment %u)\n", S.stages, S.game, S.e >= segs_of(S.game) ? "arena" : "segment",
       S.e >= segs_of(S.game) ? S.e - segs_of(S.game) : S.e, (unsigned)S.count, S.level, S.bosses, S.segs);
    const Mm6EndTake t = {S.e, (uint8_t)hp, S.level, (uint8_t)start, (uint16_t)(S.stages - 1), S.count};
    return S.game == 9 ? mm6_end9_take(&t) : S.game == 10 ? mm6_end10_take(&t) : mm6_endnes_take(S.game, &t);
}
int mm6_endsup_start(void)
{
    if (mm6_endsup_total() < 2) return -2;
    mm6_stats_add(STAT_ENDLESS, 1);
    S.run = 1;
    S.game = S.e = S.level = S.bosses = S.segs = S.last_boss_game = S.last_boss = 0;
    memset(S.met, 0, sizeof S.met); memset(S.back, 0, sizeof S.back); memset(S.recent, 0, sizeof S.recent);
    S.count = 0; S.stages = 0;
    S.lives = R(0x00A9);
    const char *q = QA("SEED"), *first = QA("FIRST");
    S.rnd = q ? (uint32_t)strtoul(q, NULL, 0) : mm6_net_clock() ^ (uint32_t)R(0x92) << 16;
    TR("a run starts (seed %08X, %d games)\n", (unsigned)S.rnd, mm6_endsup_total());
    choose();
    if (first && strchr(first, '.')) {
        const int g = atoi(first), e = atoi(strchr(first, '.') + 1);
        if (mm6_endsup_there(g) && e >= 0 && e < segs_of(g) + arenas_of(g)) { S.game = (uint8_t)g; S.e = (uint8_t)e; }
    }
    return give(0, 1);
}
int mm6_endsup_run(void) { return S.run; }
void mm6_endsup_next(int hp) { choose(); give(hp & 0x7F, 0); }
uint32_t mm6_endsup_room(int game, int room)
{
    const uint32_t k = (uint32_t)game << 16 | (uint32_t)(room & 0xFFFF);
    for (int i = 0; i < RECENT; ++i) if (S.recent[i] == k) return S.count;
    if (S.recent[0] && S.count < MAX_COUNT) ++S.count;   /* (the first one of the run does not count) */
    memmove(S.recent + 1, S.recent, sizeof S.recent - sizeof S.recent[0]);
    S.recent[0] = k;
    TR("screen MM%d %04X: %u\n", game, room, (unsigned)S.count);
    return S.count;
}
void mm6_endsup_end(const char *why)
{
    if (!S.run) return;
    uint32_t *best = &S.best[mm6_char_who()];
    const int record = S.count > *best;
    if (record) *best = S.count;
    S.last = (int32_t)S.count;
    S.run = 0;
    W_(0x00A9, S.lives);                                 /* the death took none */
    fprintf(stderr, "[endsup] the run ends in MM%d (%s): %u screens%s (best %u)\n", S.game, why, (unsigned)S.count, record ? ", a new record" : "", (unsigned)*best);
    mm6_save_write();
}

/* ---- savestate --------------------------------------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < (int)sizeof S) return -1;
    S.version = SS_VERSION;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && (len == (int)sizeof S || len == OLD_LEN) && in[0] == SS_VERSION && in[1] <= 1 && in[2] <= GAMES); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) memcpy(&S, in, (size_t)len); else { S.run = 0; S.last = -1; }   /* (a state from before: the records stay) */
    return 1;
}
void mm6_endsup_register(void)
{
    memset(&S, 0, sizeof S);
    S.last = -1;
    nes_mod_register_savestate_hook("mm6.endsup", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.endsup", ss_valid);
}

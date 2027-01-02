/* [ST] Game stats, one set per save slot (mm6_stats.h; notes: tools/crossover/STATS.md).
 *
 * The stats have a file of their own beside the slot's save ("<save>.stats"), not bytes in it: the save is written after a
 * stage only, and a death must count even if the game is closed right after it. It is text, a line per number, zeros left
 * out; lines not known are skipped, so a new stat needs no version. Written after a death, a boss, a stage, a game over
 * and an exit, and every minute.
 *
 * Counted where MM6's own code does the thing (bank $38, all observers):
 *   8615  a shot of MM6's weapons or the buster was made (from 8669: the buster, $9E its charge)
 *   85C3  Beat is called
 *   8F89  a hit was taken off ($04 the damage)
 *   8E67  he dies: spikes (8A8D / 8B03) or the crush check (8836) jumped there this frame, else his energy ran out:
 *         $80 exactly = a stage's own code killed him (a press, Quick Man's beams), else the last hit, by a boss while the
 *         boss bar shows ($0642). (Not 8E62: quicksand's hooks there may still save him.)
 *   8F05  he falls into a pit
 *   80D7 / 828A  a jump / a slide
 * and by looking each frame: $F0 (how a stage ended), enemy slots that turn into MM6's explosions ($17 / $25), tanks and lives.
 * Crossover enemies: en_take_hits (mm6_enemies.c) says when a hit finished one. Only while a stage is played (s_play).
 *
 * Not counted online (the rollback session plays frames again). Loading a save state or rewinding takes nothing back. */
#include "mm6_stats.h"
#include "mm6_char.h"
#include "mm6_crossover.h"
#include "mm6_endnes.h"
#include "mm6_endsup.h"
#include "mm6_hub.h"
#include "mm6_net.h"
#include "mm6_save.h"
#include "mm6_tanks.h"
#include "mm6_weapons.h"
#include "mm6_weapons_ai.h"   /* wpn_foe */
#include "mm6_wget.h"
#include "mm6_wily2.h"
#include "mm6_wily5h.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include "recomp_persistence/atomic_file.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))

enum { NATIVE = 10, WPN_N = 76, WEAPONS = NATIVE + WPN_N };                 /* $0699 0-9, then weapon k at 9 + k */
enum { ST_MM6 = MM6X_STAGES, ST_ENDLESS = ST_MM6 + 16, ST_SUPER = ST_ENDLESS + 7, ST_ENDLESS7 = ST_ENDLESS + 11, STAGE_N = ST_ENDLESS + 12 };
/* crossover stages, $51, Endless by game; 7 is Super Endless, as in the files from before MM7's, which is 11 */

typedef struct {
    uint32_t n[STATS_N], death[DEATHS_N], shots[WEAPONS], held[WEAPONS], stage[STAGE_N];
} Stats;
static Stats s_now, s_shown;
static const Stats *s_view = &s_now;
static int s_on, s_live, s_slot;        /* s_slot: the file, 0 = none until the save is written */
static int s_dirty, s_since;
static uint8_t s_play, s_over;          /* 1 a stage loads, 2 it is played; a game over's screen is up */
static int s_cause; static uint32_t s_cause_at;
static int s_as;
static uint8_t s_type[14], s_known, s_e, s_w, s_m, s_lives;

static int trace(void) { static int v = -1; if (v < 0) v = getenv("MM6_STATS_TRACE") != NULL; return v; }
#define TRACE(...) do { if (trace()) { fprintf(stderr, "[stats] frame %u: ", (unsigned)cyc_ring_frame); fprintf(stderr, __VA_ARGS__); } } while (0)
static int counting(void) { return s_on && s_live && !mm6_net_locked() && !cyc_mod_isolated(); }

int mm6_stats_died(int who) { return s_now.n[STAT_DEATHS_MEGA + who] != 0; }
void mm6_stats_add(int stat, int n)
{
    if (!counting() || n <= 0) return;
    s_now.n[stat] += (uint32_t)n; s_dirty = 1;
    if (stat != STAT_TIME && stat != STAT_JUMPS && stat != STAT_SLIDES) TRACE("count %d +%d = %u\n", stat, n, (unsigned)s_now.n[stat]);
}

/* ---- names ---------------------------------------------------------------- */
static const char *weapon_name(int w)
{
    if (w == 0) return "MEGA BUSTER";
    if (w == NATIVE - 1) return "BEAT (MM6)";
    const char *t = mm6_wget_name(w < NATIVE ? WGET_MM6 + w : w - NATIVE + 1);
    return t ? t : "?";
}
static void stage_name(int s, char *out, size_t cap)
{
    static const char *const k_mm6[16] = {"BLIZZARD MAN", "WIND MAN", "PLANT MAN", "FLAME MAN", "YAMATO MAN", "TOMAHAWK MAN",
                                          "KNIGHT MAN", "CENTAUR MAN", "MR. X 1", "MR. X 2", "MR. X 3", "MR. X 4",
                                          "WILY 1", "WILY 2", "WILY 3", "WILY 4"};
    static const char *const k_spec10[3] = {"ENKER", "PUNK", "BALLADE"};
    if (s == ST_SUPER) { snprintf(out, cap, "SUPER ENDLESS"); return; }
    if (s >= ST_ENDLESS) { snprintf(out, cap, "MM%d ENDLESS", s == ST_ENDLESS7 ? 7 : s - ST_ENDLESS); return; }
    if (s >= ST_MM6) { snprintf(out, cap, "MM6 %s", k_mm6[s - ST_MM6]); return; }
    const int g = mm6x_game_of(s);
    if (mm6x_is_hub(s)) snprintf(out, cap, "REMATCH ROOM");
    else if (mm6x_is_wily2(s)) snprintf(out, cap, "MM2 WILY %d", s - MM6X_WILY2_FIRST + 1);
    else if (mm6x_is_break3(s)) snprintf(out, cap, "MM3 BREAK MAN");
    else if (mm6x_is_wily3(s)) snprintf(out, cap, "MM3 WILY %d", s - MM6X_WILY3_FIRST + 1);
    else if (mm6x_is_cossack4(s)) snprintf(out, cap, "MM4 COSSACK %d", s - MM6X_COSSACK4_FIRST + 1);
    else if (mm6x_is_wily4(s)) snprintf(out, cap, "MM4 WILY %d", s - MM6X_WILY4_FIRST + 1);
    else if (mm6x_is_wily1(s)) snprintf(out, cap, "MM1 WILY %d", s - MM6X_WILY1_FIRST + 1);
    else if (mm6x_is_dark5(s)) snprintf(out, cap, "MM5 DARK MAN %d", s - MM6X_DARK5_FIRST + 1);
    else if (mm6x_is_wily5(s)) snprintf(out, cap, "MM5 WILY %d", s - MM6X_WILY5X_FIRST + 1);
    else if (mm6x_is_wily9(s)) snprintf(out, cap, "MM9 WILY %d", s - MM6X_WILY9_FIRST + 1);
    else if (mm6x_is_spec9(s)) snprintf(out, cap, "MM9 FAKE MAN");
    else if (mm6x_is_wily10(s)) snprintf(out, cap, "MM10 WILY %d", s - MM6X_WILY10_FIRST + 1);
    else if (mm6x_is_wily7(s)) snprintf(out, cap, "MM7 WILY %d", s - MM6X_WILY7_FIRST + 1);
    else if (mm6x_is_spec10(s)) snprintf(out, cap, "MM10 %s", k_spec10[s - MM6X_SPEC10_FIRST]);
    else {                                                                  /* a Robot Master's: "wood", "docneedle" */
        const char *t = mm6_crossover_stage_name(s);
        const int doc = mm6x_is_doc3(s);
        char up[24];
        size_t n = 0;
        for (t += doc ? 3 : 0; *t && n + 1 < sizeof up; ++t) up[n++] = (char)toupper((unsigned char)*t);
        up[n] = 0;
        snprintf(out, cap, "MM%d %s%s%s", g, doc ? "DOC " : "", up, doc ? "" : g == 9 && !strcmp(up, "SPLASH") ? " WOMAN" : " MAN");
    }
}
/* the stage being played, as the table has it */
static int stage_now(void)
{
    const int k = mm6_crossover_current(), run = mm6_endnes_game();
    if (mm6_endsup_run()) return ST_SUPER;
    if (run) return run == 7 ? ST_ENDLESS7 : ST_ENDLESS + run;
    if (R(0x51)) return ST_MM6 + (R(0x51) & 15);
    if (k < 0) return ST_MM6;
    return mm6x_is_end9(k) ? ST_ENDLESS + 9 : mm6x_is_end10(k) ? ST_ENDLESS + 10 : k;
}

void mm6_stats_where(char *out, unsigned long cap) { stage_name(stage_now(), out, cap); }

/* ---- the file --------------------------------------------------------------- */
static const char *const k_stat[STATS_N] = {
    "frames", "stages-cleared", "bosses-beaten", "enemies-destroyed", "game-overs", "continues", "stages-quit", "endless-runs",
    "hits-taken", "damage-taken", "charged-shots", "jumps", "slides", "e-tanks-used", "w-tanks-used", "m-tanks-used",
    "screws-found", "extra-lives", "deaths-as-mega-man", "deaths-as-proto-man", "deaths-as-bass", "deaths-as-zero"};
static const char *const k_death[DEATHS_N] = {"enemy", "boss", "pit", "spikes", "crushed", "force-beam"};

static const char *file_of(int slot)
{
    static char out[1200];
    const char *p = slot ? mm6_save_slot_path(slot) : NULL;
    if (!p) return NULL;
    snprintf(out, sizeof out, "%s.stats", p);
    return out;
}
static void read_file(int slot, Stats *t)
{
    memset(t, 0, sizeof *t);
    const char *p = file_of(slot);
    FILE *f = p ? fopen(p, "r") : NULL;
    if (!f) return;
    char line[160], key[40], c;
    unsigned v, h;
    int i;
    while (fgets(line, sizeof line, f)) {
        if (sscanf(line, "weapon %c%d %u %u", &c, &i, &v, &h) == 4) {
            const int w = c == 'm' ? i : c == 'x' && i > 0 ? NATIVE - 1 + i : -1;
            if (w >= 0 && w < (c == 'm' ? NATIVE : WEAPONS)) { t->shots[w] = v; t->held[w] = h; }
        } else if (sscanf(line, "stage %c%d %u", &c, &i, &v) == 3) {
            const int s = i < 0 ? -1 : c == 'x' && i < MM6X_STAGES ? i : c == 'm' && i < 16 ? ST_MM6 + i : c == 'e' && i < STAGE_N - ST_ENDLESS ? ST_ENDLESS + i : -1;
            if (s >= 0) t->stage[s] = v;
        } else if (!strncmp(line, "death ", 6) && sscanf(line + 6, "%39s %u", key, &v) == 2) {
            for (i = 0; i < DEATHS_N; ++i) if (!strcmp(key, k_death[i])) t->death[i] = v;
        } else if (sscanf(line, "%39s %u", key, &v) == 2) {
            for (i = 0; i < STATS_N; ++i) if (!strcmp(key, k_stat[i])) t->n[i] = v;
        }
    }
    fclose(f);
}
static void write_file(void)
{
    const char *p = file_of(s_slot);
    if (!p || !s_dirty || mm6_net_locked()) return;   /* (an online match is not counted) */
    static char b[(STATS_N + DEATHS_N + WEAPONS + STAGE_N) * 80];
    size_t n = 0;
#define LINE(...) n += (size_t)snprintf(b + n, sizeof b - n, __VA_ARGS__)
    for (int i = 0; i < STATS_N; ++i) if (s_now.n[i]) LINE("%s %u\n", k_stat[i], (unsigned)s_now.n[i]);
    for (int i = 0; i < DEATHS_N; ++i) if (s_now.death[i]) LINE("death %s %u\n", k_death[i], (unsigned)s_now.death[i]);
    for (int w = 0; w < WEAPONS; ++w)                                       /* uses, frames equipped */
        if (s_now.shots[w] || s_now.held[w])
            LINE("weapon %c%d %u %u %s\n", w < NATIVE ? 'm' : 'x', w < NATIVE ? w : w - NATIVE + 1, (unsigned)s_now.shots[w], (unsigned)s_now.held[w], weapon_name(w));
    for (int s = 0; s < STAGE_N; ++s)                                       /* deaths there */
        if (s_now.stage[s]) {
            char t[32];
            stage_name(s, t, sizeof t);
            LINE("stage %c%d %u %s\n", s < ST_MM6 ? 'x' : s < ST_ENDLESS ? 'm' : 'e', s < ST_MM6 ? s : s < ST_ENDLESS ? s - ST_MM6 : s - ST_ENDLESS, (unsigned)s_now.stage[s], t);
        }
#undef LINE
    if (!recomp_atomic_file_store(p, (const uint8_t *)b, n)) fprintf(stderr, "[stats] cannot write %s\n", p);
    s_dirty = 0; s_since = 0;
}

/* ---- the game's flow ---------------------------------------------------------- */
static void start(void) { s_live = 1; s_play = s_over = s_known = 0; s_since = 0; s_as = 0; s_view = &s_now; }
void mm6_stats_new(void) { memset(&s_now, 0, sizeof s_now); s_slot = 0; s_dirty = 0; start(); }
void mm6_stats_load(int slot) { read_file(slot, &s_now); s_slot = slot; s_dirty = 0; start(); }
void mm6_stats_saved(int slot) { if (!s_on || !s_live) return; s_slot = slot; s_dirty = 1; write_file(); }
void mm6_stats_title(void) { if (s_live) { write_file(); s_live = 0; s_play = 0; } }
void mm6_stats_power(void) { mm6_stats_title(); s_over = 0; }               /* (a second start in one run: the game before is over) */
void mm6_stats_stage_begin(void) { s_play = 1; s_over = 0; }
void mm6_stats_post(void)
{
    if (s_over) { mm6_stats_add(STAT_CONTINUES, 1); TRACE("continue\n"); write_file(); }
    s_over = 0;
}
static int s_endless;                    /* the stage played last was one of an Endless run (over by the time $F0 is looked at) */
static int endless(void) { return s_endless; }
static void stage_over(int f)                                               /* $F0: 1 won, 2 again, 3 game over, else MM6's next fortress */
{
    if (f == 3 && !endless()) { mm6_stats_add(STAT_GAME_OVERS, 1); s_over = 1; TRACE("game over\n"); }
    else if (f != 2 && f != 3 && !endless() && !mm6_hub_rematch() && mm6_wily2_refight() < 0 && mm6_wily5h_refight() < 0 &&
             !(R(0x51) == 0 && mm6x_is_hub(mm6_crossover_current()))) { mm6_stats_add(STAT_CLEARS, 1); TRACE("stage %d cleared\n", stage_now()); }
    write_file();
}
/* A crossover enemy a hit finished (en_take_hits): many go without MM6's explosion types, which is
 * how look() sees MM6's own go. The flag keeps one from being counted twice. */
static uint8_t s_killed[16];
void mm6_stats_kill(int slot)
{
    if (!counting() || s_play != 2 || slot < 0 || slot > 13 || s_killed[slot]) return;
    s_killed[slot] = 1;
    mm6_stats_add(STAT_KILLS, 1);
    TRACE("crossover enemy in slot %d destroyed\n", slot);
}
static void look(void)
{
    s_endless = stage_now() >= ST_ENDLESS;
    const int menu = mm6_weapons_menu_open(), v = R(0x0699), k = v > 9 ? mm6_weapons_selected() : 0;
    if (!menu) s_now.held[v <= 9 ? v : k >= 1 && k <= WPN_N ? NATIVE - 1 + k : 0]++;
    for (int i = 0; i < 14; ++i) {
        const uint8_t t = R(0x03A8 + i), was = s_type[i];
        if (s_known && t != was && (t == 0x17 || t == 0x25) && was && was != 0x17 && was != 0x25 && !s_killed[i]) { mm6_stats_add(STAT_KILLS, 1); TRACE("enemy $%02X destroyed\n", was); }
        if (!s_known || t != was || !t) s_killed[i] = 0;
        s_type[i] = t;
    }
    const uint8_t e = R(0x06A1), w = (uint8_t)mm6_tanks_w(), m = (uint8_t)mm6_tanks_m(), l = R(0xA9);
    if (s_known) {
        if (e + 1 == s_e) mm6_stats_add(STAT_E, 1);
        if (w + 1 == s_w) mm6_stats_add(STAT_W, 1);
        if (m + 1 == s_m) mm6_stats_add(STAT_M, 1);
        if (l == s_lives + 1) mm6_stats_add(STAT_1UPS, 1);
    }
    s_e = e; s_w = w; s_m = m; s_lives = l; s_known = 1;
}
void mm6_stats_frame(void)
{
    if (!counting()) return;
    mm6_stats_add(STAT_TIME, 1);
    const int f = R(0xF0);
    if (s_play == 1 && !f) { s_play = 2; s_known = 0; }
    if (s_play == 2) { if (f) { s_play = 0; stage_over(f); } else look(); }
    if (++s_since >= 3600) write_file();
}

/* ---- what happens to him --------------------------------------------------------- */
static void cause(int c) { s_cause = c; s_cause_at = cyc_ring_frame; }
static void died(int c)
{
    if (!counting()) return;
    const int s = stage_now();
    s_now.death[c]++; s_now.stage[s]++;
    s_now.n[STAT_DEATHS_MEGA + mm6_char_who()]++;
    s_dirty = 1;
    TRACE("death: %s, stage %d\n", k_death[c], s);
    write_file();
}
void mm6_stats_beam(void) { cause(DEATH_BEAM); }
static int on_spikes(uint16_t addr) { (void)addr; if (!cyc_mod_isolated()) cause(DEATH_SPIKES); return 0; }
static int on_crush(uint16_t addr) { (void)addr; if (!cyc_mod_isolated()) cause(DEATH_CRUSHED); return 0; }
static int on_pit(uint16_t addr) { (void)addr; if (!cyc_mod_isolated()) died(DEATH_PIT); return 0; }
static int on_dying(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    const int hp = R(0x03E5), ago = (int)(cyc_ring_frame - s_cause_at);
    if (hp == 0x80) died(s_cause == DEATH_BEAM && ago >= 0 && ago < 8 ? DEATH_BEAM : DEATH_CRUSHED);
    else if (hp & 0x80) died(R(0x0642) ? DEATH_BOSS : DEATH_ENEMY);
    else died(ago == 0 ? s_cause : DEATH_CRUSHED);
    return 0;
}
static int on_hurt(uint16_t addr)
{
    (void)addr;
    if (s_play != 2) return 0;
    mm6_stats_add(STAT_HITS, 1);
    mm6_stats_add(STAT_DAMAGE, R(0x04));
    return 0;
}

/* ---- what he does ------------------------------------------------------------------ */
/* (s_play: the weapon-get screens fire each new weapon to show it, and that is not his doing) */
static void shot(int w) { if (!counting() || s_play != 2) return; s_now.shots[w]++; s_dirty = 1; TRACE("%s\n", weapon_name(w)); }
void mm6_stats_use(int k) { if (!wpn_foe() && k >= 0 && k <= WPN_N) shot(k ? NATIVE - 1 + k : 0); }
void mm6_stats_pellet(void) { if (!wpn_foe()) s_as = 1; }
void mm6_stats_same(void) { if (!wpn_foe()) s_as = 2; }
void mm6_stats_fired(int k)
{
    const int as = s_as;
    s_as = 0;
    if (as != 2) mm6_stats_use(as ? 0 : k);
}
static int on_shot(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    const int from = R(0x100 + (uint8_t)(r.s + 1)) | R(0x100 + (uint8_t)(r.s + 2)) << 8, v = R(0x0699);
    if (from == 0x866B) { shot(0); if (s_play == 2 && R(0x9E) >= 0x24) mm6_stats_add(STAT_CHARGED, 1); }
    else shot(v < NATIVE - 1 ? v : 0);                                      /* (with Beat equipped B fires the buster too) */
    return 0;
}
static int on_beat(uint16_t addr) { (void)addr; if (!cyc_mod_isolated()) shot(NATIVE - 1); return 0; }
static int on_jump(uint16_t addr) { (void)addr; if (s_play == 2) mm6_stats_add(STAT_JUMPS, 1); return 0; }
void mm6_stats_jump(void) { on_jump(0); }
static int on_slide(uint16_t addr) { (void)addr; if (s_play == 2) mm6_stats_add(STAT_SLIDES, 1); return 0; }

/* ---- the STATS page ------------------------------------------------------------------ */
static int s_order[STAGE_N], s_count;       /* the view's list, the most first */
static const uint32_t *s_by;
static int by(const void *a, const void *b)
{
    const int x = *(const int *)a, y = *(const int *)b;
    return s_by[x] != s_by[y] ? (s_by[x] < s_by[y] ? 1 : -1) : x - y;
}
static void rank(const uint32_t *v, int n)
{
    s_count = 0;
    for (int i = 0; i < n; ++i) if (v[i]) s_order[s_count++] = i;
    s_by = v;
    qsort(s_order, (size_t)s_count, sizeof s_order[0], by);
}
static uint32_t total(const uint32_t *v, int n) { uint32_t t = 0; for (int i = 0; i < n; ++i) t += v[i]; return t; }
static void clock_text(uint32_t frames, char out[16])
{
    const unsigned s = (unsigned)((double)frames / 60.0988);
    snprintf(out, 16, "%u:%02u:%02u", s / 3600, s / 60 % 60, s % 60);
}
void mm6_stats_open(int slot)
{
    if (!slot) { s_view = &s_now; return; }
    read_file(slot, &s_shown);
    s_view = &s_shown;
}
static const struct { const char *name; int stat; } k_totals[] = {          /* stat < 0: worked out below */
    {"TIME PLAYED", STAT_TIME}, {"STAGES CLEARED", STAT_CLEARS}, {"BOSSES BEATEN", STAT_BOSSES},
    {"ENEMIES DESTROYED", STAT_KILLS}, {"DEATHS", -1}, {"GAME OVERS", STAT_GAME_OVERS}, {"CONTINUES", STAT_CONTINUES},
    {"FAVORITE", -3}, {"SHOTS FIRED", -2}, {"CHARGED SHOTS", STAT_CHARGED}, {"HITS TAKEN", STAT_HITS},
    {"DAMAGE TAKEN", STAT_DAMAGE}, {"JUMPS", STAT_JUMPS}, {"SLIDES", STAT_SLIDES}, {"E-TANKS USED", STAT_E},
    {"W-TANKS USED", STAT_W}, {"M-TANKS USED", STAT_M}, {"SCREWS FOUND", STAT_SCREWS}, {"EXTRA LIVES", STAT_1UPS},
    {"STAGES QUIT", STAT_EXITS}, {"ENDLESS RUNS", STAT_ENDLESS}};
enum { TOTALS_N = sizeof k_totals / sizeof k_totals[0], DEATH_ROWS = DEATHS_N + 1 + 5 };
int mm6_stats_rows(int view)
{
    switch (view) {
    case STATS_TOTALS: return TOTALS_N;
    case STATS_DEATHS: return DEATH_ROWS;
    case STATS_SHOTS: rank(s_view->shots, WEAPONS); return s_count;
    case STATS_WEAPON_TIME: rank(s_view->held, WEAPONS); return s_count;
    default: rank(s_view->stage, STAGE_N); return s_count;
    }
}
void mm6_stats_row(int view, int i, char left[32], char right[16])
{
    left[0] = right[0] = 0;
    if (i < 0 || i >= mm6_stats_rows(view)) return;
    if (view == STATS_TOTALS) {
        const int st = k_totals[i].stat;
        snprintf(left, 32, "%s", k_totals[i].name);
        if (st == STAT_TIME) clock_text(s_view->n[st], right);
        else if (st == -3) {
            rank(s_view->shots, WEAPONS);
            snprintf(right, 16, "%s", s_count ? weapon_name(s_order[0]) : "--");
        } else snprintf(right, 16, "%u", (unsigned)(st == -1 ? total(s_view->death, DEATHS_N) : st == -2 ? total(s_view->shots, WEAPONS) : s_view->n[st]));
    } else if (view == STATS_DEATHS) {
        static const char *const k_text[DEATH_ROWS] = {"ENEMIES", "BOSSES", "PITS", "SPIKES", "CRUSHED", "FORCE BEAMS", "TOTAL", "",
                                                       "MEGA MAN", "PROTO MAN", "BASS", "ZERO"};
        const uint32_t all = total(s_view->death, DEATHS_N);
        snprintf(left, 32, "%s", k_text[i]);
        if (i < DEATHS_N) snprintf(right, 16, "%u %3u%%", (unsigned)s_view->death[i], all ? (unsigned)((s_view->death[i] * 100ull + all / 2) / all) : 0u);
        else if (i == DEATHS_N) snprintf(right, 16, "%u     ", (unsigned)all);
        else if (i > DEATHS_N + 1) snprintf(right, 16, "%u     ", (unsigned)s_view->n[STAT_DEATHS_MEGA + i - DEATHS_N - 2]);
    } else {
        const int x = s_order[i];
        char name[32];
        if (view == STATS_STAGES) stage_name(x, name, sizeof name); else snprintf(name, sizeof name, "%s", weapon_name(x));
        snprintf(left, 32, "%2d %.27s", i + 1, name);
        if (view == STATS_WEAPON_TIME) clock_text(s_by[x], right); else snprintf(right, 16, "%u", (unsigned)s_by[x]);
    }
}

/* ---- savestate: where the game's flow is (the numbers are not the machine's) ------------------ */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < 3) return -1;
    out[0] = (uint8_t)s_live; out[1] = s_play; out[2] = s_over;
    return 3;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && len == 3 && in[0] <= 1 && in[1] <= 2 && in[2] <= 1); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) { s_live = in[0]; s_play = in[1]; s_over = in[2]; }
    s_known = 0; s_as = 0; s_cause_at = 0;                                  /* what was seen last is another moment's */
    return 1;
}

static const struct { const char *id; uint16_t at; int (*fn)(uint16_t); } k_hooks[] = {
    {"mm6.stats.shot", 0x8615, on_shot}, {"mm6.stats.beat", 0x85C3, on_beat}, {"mm6.stats.hurt", 0x8F89, on_hurt},
    {"mm6.stats.dying", 0x8E67, on_dying}, {"mm6.stats.pit", 0x8F05, on_pit}, {"mm6.stats.spikes-floor", 0x8A8D, on_spikes},
    {"mm6.stats.spikes-side", 0x8B03, on_spikes}, {"mm6.stats.crush", 0x8836, on_crush}, {"mm6.stats.jump", 0x80D7, on_jump},
    {"mm6.stats.slide", 0x828A, on_slide}};
enum { HOOKS = sizeof k_hooks / sizeof k_hooks[0] };
void mm6_stats_enable(int on)
{
    s_on = on;
    for (int i = 0; i < HOOKS; ++i)
        if (!nes_mod_set_function_hook_enabled(k_hooks[i].id, on) && on) fprintf(stderr, "[stats] hook %s not there\n", k_hooks[i].id);
}
void mm6_stats_register(void)
{
    for (int i = 0; i < HOOKS; ++i) nes_mod_register_function_entry_plugin(k_hooks[i].id, k_hooks[i].at, k_hooks[i].fn);
    nes_mod_register_savestate_hook("mm6.stats", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.stats", ss_valid);
}

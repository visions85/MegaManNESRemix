#pragma once
/* [ST] Game stats: what was played with this save slot (mm6_stats.c). Shown on OPTIONS' STATS page (mm6_options.c). */
#include <stdint.h>

enum {
    STAT_TIME,              /* frames from GAME START / CONTINUE to the title */
    STAT_CLEARS, STAT_BOSSES, STAT_KILLS, STAT_GAME_OVERS, STAT_CONTINUES, STAT_EXITS, STAT_ENDLESS,
    STAT_HITS, STAT_DAMAGE, STAT_CHARGED, STAT_JUMPS, STAT_SLIDES, STAT_E, STAT_W, STAT_M, STAT_SCREWS, STAT_1UPS,
    STAT_DEATHS_MEGA, STAT_DEATHS_PROTO, STAT_DEATHS_BASS, STAT_DEATHS_ZERO,
    STATS_N
};
enum { DEATH_ENEMY, DEATH_BOSS, DEATH_PIT, DEATH_SPIKES, DEATH_CRUSHED, DEATH_BEAM, DEATHS_N };

void mm6_stats_add(int stat, int n);
void mm6_stats_jump(void);                     /* a jump that is not 38:80D7's */
/* weapons, k = 0 the buster, 1-76 the crossover's (mm6_weapons.h). fired: mm6_weapons.c, when a fire() returned 1.
 * A fire() that returns 0 all the same (no pose, no sound) says _use; one whose shot is only the plain buster beside
 * the weapon says _pellet, and one whose press goes on with a use already counted says _same, before it returns 1.
 * Nothing counts in a foe call (the Copy Robot's). */
void mm6_stats_fired(int k);
void mm6_stats_use(int k);
void mm6_stats_pellet(void);
void mm6_stats_same(void);
void mm6_stats_kill(int slot);   /* a hit finished a crossover enemy */
void mm6_stats_beam(void);                /* Quick Man's force beam kills him now (his hp is set to $80) */

void mm6_stats_new(void);                 /* GAME START: from zero (the slot's file stays until its save is written) */
void mm6_stats_load(int slot);            /* CONTINUE */
int mm6_stats_died(int who);              /* this character (MM6_CHAR_*) has died with this save */
void mm6_stats_saved(int slot);           /* the slot's save was written: the stats too */
void mm6_stats_power(void);
void mm6_stats_title(void);               /* the title is up */
void mm6_stats_stage_begin(void);         /* 3E:CDC3 */
void mm6_stats_post(void);                /* the screen after a game over: CONTINUE or RETRY STAGE chosen */
void mm6_stats_frame(void);
/* the stage chosen last, by its name (a bug report: mm6_host.c) */
void mm6_stats_where(char *out, unsigned long cap);
void mm6_stats_enable(int on);
void mm6_stats_register(void);

/* the STATS page: whose stats (slot 1-3 from its file, 0 the ones being played), then its lists */
enum { STATS_TOTALS, STATS_DEATHS, STATS_SHOTS, STATS_WEAPON_TIME, STATS_STAGES, STATS_VIEWS };
void mm6_stats_open(int slot);
int mm6_stats_rows(int view);
void mm6_stats_row(int view, int i, char left[32], char right[16]);

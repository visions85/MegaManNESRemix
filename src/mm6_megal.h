/* [MG] WILY'S MEGALOPOLIS (user, 2026-12-26): every castle stage of every game in one run, in a random order (mm6_megal.c); its pictures
 * are mm6_megal_art.c's. Notes: tools/crossover/MEGALOPOLIS.md. */
#pragma once
#include <stdint.h>

#define MM6_MEGAL_PAGE 13       /* its select page */
#define MM6_MEGAL_STAGES 53      /* [MM7] its castle's four came last: runs begun before are of the first 49 */
#define MM6_MEGAL_CHARS 3       /* mm6_char.h's */
#define MM6_MEGAL_ZERO 45       /* one character's 3 difficulties */
#define MM6_MEGAL_SAVE 135      /* save version 31: a run and its records, 3 characters x 3 difficulties x 15 bytes */
enum { MEGAL_NORMAL, MEGAL_HARD, MEGAL_EXPERT, MEGAL_MODES };
enum { MEGAL_NEW, MEGAL_GOON, MEGAL_CLEARED, MEGAL_RETRY, MEGAL_OVER, MEGAL_DONE, MEGAL_KINDS };   /* what the card between the stages says */

/* ---- the select page */
int mm6_megal_there(void);
int mm6_megal_open(void);                  /* every game that is there completed, by any character */
int mm6_megal_choose(int mode);            /* a difficulty was picked: 1 = the card comes first ($51 = $0C) */
int mm6_megal_page_paint(uint32_t *out, int width, int origin, int level);   /* the whole page, `level` of 4 */

/* ---- the run, from the modules whose stages it plays */
int mm6_megal_run(void);
int mm6_megal_column(void);                     /* the select page opens on the difficulty played last; -1: none */
int mm6_megal_clear(void);                 /* 3E:CD84, a castle's stage is won: 1 = the run goes on from here ($F0, $51 set) */
int mm6_megal_result(void);                /* 3E:CD84, before every other result: deaths, game overs, MM6's own stages; 1 = likewise */
void mm6_megal_spared(void);               /* INFINITE LIVES, before 38:8E8A's DEC: this death costs none (mm6_cheats.c) */
int mm6_megal_ending(void);                /* 3E:D1F3, MM6's ending would start: 1 = the hook returns 1 */
void mm6_megal_stage_begin(void);          /* 3E:CDC3, before the others' */
void mm6_megal_frame(void);
int mm6_megal_exit_stage(void);            /* EXIT STAGE: 1 = the run is over, its card comes; 0 = back to the select page */
int mm6_megal_leave_cost(void);          /* mm6_retry.c: what leaving the stage costs: 0 nothing, 1 a life, 2 the run */

/* ---- the card, in MM6's castle-map screen (mm6_scene2.c) */
int mm6_megal_on_map(void);
int mm6_megal_on_wait(void);
int mm6_megal_active(void);
int mm6_megal_paint(uint32_t *out, int width, int origin);   /* mm6_view.c; NULL: on screen? */

/* ---- the save */
void mm6_megal_save(uint8_t out[MM6_MEGAL_SAVE]);
void mm6_megal_load(const uint8_t *in);    /* NULL: a new game */
void mm6_megal_save_zero(uint8_t out[MM6_MEGAL_ZERO]);   /* [ZERO] save version 38; loaded after the others */
void mm6_megal_load_zero(const uint8_t *in);
/* the castles' progress as it was before the run, into the save's file bytes (a run must not touch it) */
void mm6_megal_real(uint8_t *file);

void mm6_megal_enable(int on);
void mm6_megal_register(void);

/* ---- the pictures (mm6_megal_art.c): each a function of what is given here alone */
typedef struct {
    int kind, t, level;                    /* t: ticks since the card came; level: 4 dark .. 0 */
    int mode, at, total, lives, best;
    int game; const char *name;            /* the stage ahead */
    int deaths, overs; uint32_t time, best_time;
    uint8_t down[MM6_MEGAL_STAGES];        /* its tower: 0 standing, 1 fallen, 2 no such stage */
    int mark, fall;                        /* the tower under the lights, the one just won (-1 none) */
    const char *option[3]; int options, pick, ask;
    int record;
} MegalCard;
void mm6_megal_art_card(uint32_t *out, int width, int origin, const MegalCard *c);
typedef struct {
    int t, level, open, done, games, col;
    int total;                             /* of a new run */
    uint8_t down[MM6_MEGAL_STAGES];
    struct { int run, at, of, best; uint32_t best_time; } m[MEGAL_MODES];
} MegalPage;
void mm6_megal_art_page(uint32_t *out, int width, int origin, const MegalPage *p);
enum { MEGAL_ROLL = 66, MEGAL_FALL = 44 }; /* the card's ticks: the lights run over the city; the tower comes down before them */
int mm6_megal_roll_at(int t);              /* the lights' step at tick t of the roll (each a sound), the last one stays */
enum { MEGAL_STEPS = 14 };

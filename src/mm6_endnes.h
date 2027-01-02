/* [EN] Endless for Mega Man 1-7 (mm6_endnes.c): the games' own stages, cut into segments. */
#ifndef MM6_ENDNES_H
#define MM6_ENDNES_H
#include <stdint.h>

enum { MM6_ENDNES_GAMES = 7, MM6_ENDNES_CHARS = 3, MM6_ENDNES_SAVE = 3 * 6 * MM6_ENDNES_CHARS, MM6_ENDNES_SAVE7 = 3 * MM6_ENDNES_CHARS,
       MM6_ENDNES_ZERO = 3 * MM6_ENDNES_GAMES };   /* (the characters of those blocks; Zero's are a block of their own, save version 38) */
#define MM6_ENDLESS_PAGE 12     /* the select page of all the Endless modes */

/* The record (the character playing) and the last run's count (-1 none since the title), game 1-7. */
uint32_t mm6_endnes_best(int game);
int32_t mm6_endnes_last(int game);
void mm6_endnes_save(uint8_t out[MM6_ENDNES_SAVE]);      /* every character's records of MM1-6 (save version 28) */
void mm6_endnes_load(const uint8_t *in);                 /* NULL: none (of any game) */
void mm6_endnes_save7(uint8_t out[MM6_ENDNES_SAVE7]);    /* [MM7] of MM7 (save version 34); loaded after the others */
void mm6_endnes_load7(const uint8_t *in);
void mm6_endnes_save_zero(uint8_t out[MM6_ENDNES_ZERO]);
void mm6_endnes_load_zero(const uint8_t *in);            /* NULL: none */
void mm6_endnes_forget_last(void);                       /* another character */
/* The select cell: a run of `game` starts; the crossover stage of its first segment (-1: one of MM6's own; -2: not there).
 * $51 is 0 for all: mm6_endnes_stage_begin puts a stage of MM6's there. */
int mm6_endnes_there(int game);
int mm6_endnes_start(int game);
/* A run is on: no stage it passes through counts (castle progress, bosses beaten, weapons, the fortress reached). */
int mm6_endnes_run(void);
int mm6_endnes_game(void);                               /* ...whose, 1-7; 0 none */
int mm6_endnes_arena(void);                              /* ...and now against a Robot Master: he is not "beaten" yet */
int mm6_endnes_level(void);                              /* added to the damage he takes, as MM9's */
int mm6_endnes_paint(uint32_t *out, int width, int origin);   /* the teleporter; NULL: is it to be drawn? */
int mm6_endnes_count(uint32_t *n);                       /* 1: the screen count is on screen */
/* [ES] Super Endless (mm6_endsup.c): a segment of its run, played by this module (or mm6_end9.c, mm6_end10.c) */
typedef struct { uint8_t e, hp, level, start; uint16_t stages; uint32_t count; } Mm6EndTake;   /* start: the select loads it (else its load is started here) */
int mm6_endnes_take(int game, const Mm6EndTake *t);      /* its crossover stage, -1 one of MM6's own */
int mm6_endnes_segs(int game);
int mm6_endnes_arenas(int game);
int mm6_endnes_any_best(int game);                       /* some character has a record */
void mm6_endnes_new_stage(void);                         /* CE58's clears, for a stage that follows by $F0 = 2 */
/* from mm6_exit.c */
int mm6_endnes_result(void);                             /* 0 not ours, 1 the next stage loads ($F0 = 2), 2 the run is over: RTS taken */
void mm6_endnes_stage_begin(void);
void mm6_endnes_leave(void);
int mm6_endnes_take_left(void);                          /* EXIT STAGE left a run (once) */
/* from mm6_crossover.c */
void mm6_endnes_frame(void);
void mm6_endnes_go_on(void);                            /* the piece is done without its teleporter (the Balloon, the Wire) */
void mm6_endnes_enable(int on);
void mm6_endnes_register(void);
#endif

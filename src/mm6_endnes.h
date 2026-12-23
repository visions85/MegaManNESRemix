/* [EN] Endless for Mega Man 1-6 (mm6_endnes.c): the games' own stages, cut into segments. */
#ifndef MM6_ENDNES_H
#define MM6_ENDNES_H
#include <stdint.h>

enum { MM6_ENDNES_GAMES = 6, MM6_ENDNES_CHARS = 3, MM6_ENDNES_SAVE = 3 * MM6_ENDNES_GAMES * MM6_ENDNES_CHARS };
#define MM6_ENDLESS_PAGE 12     /* the select page of all the Endless modes */

/* The record (the character playing) and the last run's count (-1 none since the title), game 1-6. */
uint32_t mm6_endnes_best(int game);
int32_t mm6_endnes_last(int game);
void mm6_endnes_save(uint8_t out[MM6_ENDNES_SAVE]);      /* every character's records (save version 28) */
void mm6_endnes_load(const uint8_t *in);                 /* NULL: none */
void mm6_endnes_forget_last(void);                       /* another character */
/* The select cell: a run of `game` starts; the crossover stage of its first segment (-1: one of MM6's own; -2: not there).
 * $51 is 0 for all: mm6_endnes_stage_begin puts a stage of MM6's there. */
int mm6_endnes_there(int game);
int mm6_endnes_start(int game);
/* A run is on: no stage it passes through counts (castle progress, bosses beaten, weapons, the fortress reached). */
int mm6_endnes_run(void);
int mm6_endnes_arena(void);                              /* ...and now against a Robot Master: he is not "beaten" yet */
int mm6_endnes_level(void);                              /* added to the damage he takes, as MM9's */
int mm6_endnes_paint(uint32_t *out, int width, int origin);   /* the teleporter; NULL: is it to be drawn? */
int mm6_endnes_count(uint32_t *n);                       /* 1: the screen count is on screen */
/* from mm6_exit.c */
int mm6_endnes_result(void);                             /* 0 not ours, 1 the next stage loads ($F0 = 2), 2 the run is over: RTS taken */
void mm6_endnes_stage_begin(void);
void mm6_endnes_leave(void);
int mm6_endnes_take_left(void);                          /* EXIT STAGE left a run (once) */
/* from mm6_crossover.c */
void mm6_endnes_frame(void);
void mm6_endnes_enable(int on);
void mm6_endnes_register(void);
#endif

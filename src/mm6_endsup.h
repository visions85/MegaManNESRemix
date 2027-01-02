/* [ES] Super Endless: one run through every game's Endless (mm6_endsup.c); and what opens each Endless. */
#ifndef MM6_ENDSUP_H
#define MM6_ENDSUP_H
#include <stdint.h>

enum { MM6_ENDSUP_CHARS = 3, MM6_ENDSUP_SAVE = 3 * MM6_ENDSUP_CHARS + 1, MM6_ENDSUP = 11 };   /* 11: its "game" on the ENDLESS page (7 till MM7 came) */

/* What opens them (user, 2026-12-23): a game's Endless, that game completed; Super Endless, a best count in each that is there. */
int mm6_endsup_there(int game);                          /* 1-6, 9, 10: its Endless can be played (files) */
int mm6_endsup_game_open(int game);
int mm6_endsup_total(void);                              /* the games there */
int mm6_endsup_played(void);                             /* ...with a best count */
int mm6_endsup_open(void);
void mm6_endsup_mm6_ending(void);                        /* mm6_exit.c: MM6's ending begins (nothing else in the save tells) */
int mm6_endsup_mm6_completed(void);

/* The record (the character playing) and the last run's count (-1 none since the title). */
uint32_t mm6_endsup_best(void);
int32_t mm6_endsup_last(void);
void mm6_endsup_forget_last(void);
void mm6_endsup_save(uint8_t out[MM6_ENDSUP_SAVE]);      /* save version 29: every character's record, who completed MM6 */
void mm6_endsup_load(const uint8_t *in);                 /* NULL: none */
void mm6_endsup_save_zero(uint8_t out[3]);              /* [ZERO] save version 38 */
void mm6_endsup_load_zero(const uint8_t *in);

/* The select cell: a run starts; the crossover stage of its first segment (-1: one of MM6's own; -2: not there). */
int mm6_endsup_start(void);
/* For the games' Endless modules (mm6_endnes.c, mm6_end9.c, mm6_end10.c), which play the segments: */
int mm6_endsup_run(void);                                /* the run is a Super Endless: */
void mm6_endsup_next(int hp);                            /* from the result hook ($F0): the next segment is chosen and loads */
uint32_t mm6_endsup_room(int game, int room);            /* he is in that screen: the count */
void mm6_endsup_end(const char *why);                    /* the run is over: the record, his lives, the save */
void mm6_endsup_register(void);
#endif

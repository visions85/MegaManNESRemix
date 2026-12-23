/* [MM10] shared by mm6_scene10.c (host, files, castle map) and mm6_ending10.c (story, ending, staff roll) */
#ifndef MM6_SCENE10_INT_H
#define MM6_SCENE10_INT_H
#include <stdint.h>
#include "mm6_enemies9x.h"
#include "mm6_scene9_int.h"

#define S10(set) (MM6_EN9X_SET10 | (unsigned)(set))
int mm6_s10_script(int file, int list, int script, int tick, int *over);    /* a colour script's frame at that tick */
void mm6_s10_colors(int file, int list, int script, int tick, int row);     /* ... and its colours, from palette row `row` */
int mm6_s10_length(unsigned set, int motion);                               /* frames until a motion that stops is over */
const uint8_t *mm6_s10_message(int i, int *len);                            /* from its first letter; len: to the end of the file */
void mm6_s10_song(int id);
void mm6_s10_sfx(int id);

/* ---- the story and the ending: scenes played by lists of steps, then two parts that follow from their clocks */
enum { P10_FOUR, P10_CURE, P10_BASE, P10_CITY, P10_LAB, P10_MEGA, P10_PROTO, P10_TREBLE, P10_BASS, P10_DAYS, P10_ROLL, P10_COUNT };   /* MM10's scenes 4, 8, 5, 6, 7, 10, 11, 9, 12, 13 and its staff roll */
enum { A10_MEGA, A10_ROLL, A10_AUTO, A10_LIGHT, A10_WILY, A10_PROTO, A10_PILL, A10_BASS, A10_TREBLE, A10_COUNT };
enum { AM_STAND, AM_WALK, AM_FALL, AM_BEAM_IN, AM_LANDS, AM_BEAM_UP, AM_BEAM_OUT, AM_THROWN };
typedef struct { uint8_t on, motion, flip, mode; uint16_t mt; int32_t x, y, tx, ty, vx, vy; } Act10;    /* 1/256 px; mode: STAND = free */
typedef struct {
    uint8_t part, pc, pic, hide, fade, msg, msg_st, msg_wait, quit, bed;    /* bed: the song under the last picture is over */
    uint16_t n, msg_at, msg_shown;
    uint32_t clock;
    Act10 a[A10_COUNT];
} End10;
void mm6_e10_start(End10 *e, int part);
int mm6_e10_step(End10 *e, uint8_t held, uint8_t pressed);                  /* 1 = this part is over */
void mm6_e10_draw(const End10 *e);
int mm6_e10_valid(const End10 *e);

/* ---- [T10] MM10's opening story and title as the remix's title (mm6_story10.c, mm6_title10.c) */
enum { Y10_MEGA, Y10_ROLL, Y10_RUSH, Y10_LIGHT, Y10_BEAT, Y10_WILY, Y10_PROTO, Y10_COUNT };
enum { Y10_TEXT = 9 };                                                      /* a slot's list: the text's file, else dm00.bin's list */
typedef struct { uint8_t on, list, script; uint16_t k; } Slot10;            /* a colour script; k: its ticks so far */
typedef struct {
    uint8_t st, sub, bright, next, left, page, pic, ok, prev;               /* next: the next text page; page: the one on screen + 1, 0 none */
    uint8_t txt, pe, pf;                                                    /* the text's colour frame; the picture's list and frame ($FF its own colours) */
    uint8_t cue, wait, gone, song, boom, fly, whistle, puff;
    int8_t px, py;
    uint16_t timer, tb, puff_t, rnd;
    uint16_t blast[4], blast_t[4];                                          /* the explosions: wait, tick + 1 */
    Slot10 slot[3];
    Act10 a[Y10_COUNT];
} Sty10;
void mm6_y10_start(Sty10 *y);
int mm6_y10_step(Sty10 *y, uint8_t held);                                   /* 1 = over (the title next) */
void mm6_y10_draw(const Sty10 *y);
int mm6_y10_valid(const Sty10 *y);
typedef struct { uint8_t st, bright, in_intro, quiet; uint16_t n, t, face, logo; int16_t a, b, s; } Ttl10;
void mm6_t10_start(Ttl10 *t);
int mm6_t10_step(Ttl10 *t);                                                 /* 1 = the title timed out: the story again */
void mm6_t10_draw(const Ttl10 *t);
int mm6_t10_valid(const Ttl10 *t);
#endif

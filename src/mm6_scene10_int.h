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
enum { P10_FOUR, P10_CURE, P10_BASE, P10_CITY, P10_LAB, P10_MEGA, P10_PROTO, P10_DAYS, P10_ROLL, P10_COUNT };   /* MM10's scenes 4, 8, 5, 6, 7, 10, 11, 13 and its staff roll */
enum { A10_MEGA, A10_ROLL, A10_AUTO, A10_LIGHT, A10_WILY, A10_PROTO, A10_PILL, A10_COUNT };
enum { AM_STAND, AM_WALK, AM_FALL, AM_BEAM_IN, AM_LANDS, AM_BEAM_UP, AM_BEAM_OUT };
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
#endif

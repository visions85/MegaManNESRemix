/* [MM9] shared by mm6_scene9.c (host, drawing, castle map) and mm6_ending9.c (begging scene, text pages, staff roll). */
#ifndef MM6_SCENE9_INT_H
#define MM6_SCENE9_INT_H
#include <stdint.h>
enum { F9_MAP, F9_ROOM, F9_ROLL, F9_PAGES, F9_TEXT, F9_FONT, F9_FILES };
enum { P9_LINES = 224, P9_TOP = 8 };

/* ---- drawing: one 256x224 picture a frame, in MM9's colours, from the state alone */
extern uint16_t mm6_s9_pal[16][16];                                  /* the background's palettes */
void mm6_s9_clear(void);                                             /* black */
void mm6_s9_backdrop(unsigned color);
void mm6_s9_palette(int file, int font);                             /* a font's own colours, into the rows it names */
void mm6_s9_colors(int file, int entry, int frame, int row);         /* a colour frame */
void mm6_s9_screen(int file, int scr, int font, int cx, int cy, int dx, int dy, const uint16_t *lines, int speed_t);
        /* a screen at cell cx, cy, moved by dx, dy pixels; `lines`: {end line, speed/256 px a frame} pairs, it wraps then */
void mm6_s9_sprite(unsigned set, int motion, int tick, int x, int y, int flip, unsigned colors);   /* colors: another set's first four (0: its own) */
void mm6_s9_glyph(int code, int x, int y);                           /* MM9's message letters */
void mm6_s9_dot(int x, int y);                                       /* white */
void mm6_s9_rect(int x0, int y0, int x1, int y1);                    /* black */
void mm6_s9_fade(int level);                                         /* 0 black .. 32 full, over the whole picture */
const uint8_t *mm6_s9_message(int i, int *len);
int mm6_s9_fade_in(int t);                                           /* MM9's palette fades: the frame 0-3 at tick t */
int mm6_s9_fade_out(int t);

/* ---- sound */
void mm6_s9_song(int id);                                            /* -1 stops */
void mm6_s9_sfx(int id);

/* ---- the ending */
typedef struct { uint8_t on, st, motion, flip, vis; uint16_t mt, n; int32_t x, y, vy; } Act9;      /* 1/256 px */
typedef struct { uint8_t on, out, st, who; uint16_t mt; int32_t x, y, ty, vy; } Beam9;
typedef struct { uint8_t on, motion, flip, t; int32_t x, y, vy; } Bit9;
enum { A9_ALARM, A9_BUTTON, A9_BOWS, A9_LIGHT, A9_COP1, A9_COP2, A9_WILY, A9_PROTO, A9_RUSH, A9_MEGA, A9_COUNT };
enum { B9_BEAMS = 3, B9_PUFFS = 8, B9_DEBRIS = 16 };
typedef struct {
    uint8_t part, pc, cue, ff, pics, msg, msg_wait, dark;            /* part: 0 the room, 1 the text pages, 2 the staff roll, 3 its end */
    uint8_t fade, sounds, siren;
    uint16_t n, msg_at, msg_shown, lights, debris_t;
    uint32_t clock;
    int32_t scroll;
    Act9 a[A9_COUNT];
    Beam9 beam[B9_BEAMS];
    Bit9 puff[B9_PUFFS], debris[B9_DEBRIS];
} End9;
void mm6_e9_start(End9 *e, int part);
int mm6_e9_step(End9 *e, uint8_t held, uint8_t pressed);             /* 1 = over */
void mm6_e9_draw(const End9 *e);
int mm6_e9_valid(const End9 *e);
#endif

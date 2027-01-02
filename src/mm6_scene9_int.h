/* [MM9] shared by mm6_scene9.c (host, drawing, castle map) and mm6_ending9.c (begging scene, text pages, staff roll). */
#ifndef MM6_SCENE9_INT_H
#define MM6_SCENE9_INT_H
#include <stdint.h>
enum { F9_MAP, F9_ROOM, F9_ROLL, F9_PAGES, F9_TEXT, F9_FONT, F9_TITLE, F9_MENU, F9_STORY, F9_STXT, F9_SAVE, F9_FILES,   /* [T9] the title's and the story's; [POST] the save screen's */
       F10_MAP = F9_FILES, F10_LAB, F10_SPACE, F10_DAYS, F10_ROLL, F10_FONT, F10_FOUR, F10_CURE,
       F10_STORY, F10_STXT, F10_TITLE, F10_MENU, F10_PLAYER, F9_TITLE_JP, F10_TITLE_JP, F10_SLOTS };   /* [MM10] its files, given by mm6_scene10.c; [T10] the opening's and the title's; [PSEL] mm6_psel.c's; [ROCK] the Japanese titles */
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
int mm6_s9_sprite_dots(unsigned set, int motion, int tick, void (*dot)(int x, int y, uint32_t argb));   /* [INTRO] */
void mm6_s9_glyph(int code, int x, int y);                           /* MM9's message letters */
void mm6_s9_tile(int file, int font, int tile, int x, int y, int row);   /* [T9] one 8x8 cell of a font, palette row `row` */
void mm6_s9_nes_tile(const uint8_t *chr, int x, int y, const uint16_t *colors);   /* [T9] a 2bpp NES tile, colours 1-3 */
uint16_t mm6_s9_tile_color(int file, int fnt, int tile, int row);        /* the colour a one-coloured tile is drawn in */
void mm6_t9_menu_text(int file, const char *s, int x, int y);            /* A-Z in the menu font of MM9 (F9_MENU) or MM10 (F10_MENU): mm6_title9.c */
void mm6_s9_black(int x0, int y0, int x1, int y1);
void mm6_s9_fill(int x0, int y0, int x1, int y1, uint16_t color);
void mm6_s9_clip(int y0, int y1);                                    /* [T9] mm6_s9_screen draws only these lines */                   /* [T9] black, clipped */
void mm6_s9_dot(int x, int y);                                       /* white */
void mm6_s9_rect(int x0, int y0, int x1, int y1);                    /* black */
int mm6_s9_has_ja(int slot);                                            /* this file is there in Japanese, and wanted */
int mm6_s9_ja(void);                                                    /* [JA] the story and the ending in Capcom's own Japanese (the player's files) */
void mm6_s9_put_ja(int slot, uint8_t *file);
int mm6_s9_has_es(int slot);                                            /* [ES] this file is there in Spanish, and wanted */
const uint8_t *mm6_s9_own(const char *game, int i, int *len);           /* [ES] message i in our own words ("MM9", "MM10"); NULL: it has none */
int mm6_s9_own_page(const char *key, int x, int y);                     /* [ES] a page of a story in our own words, its first line at y; 0: it has none */
int mm6_s9_letter(const uint8_t *p, int left, int x, int y);            /* a letter of a message; how many bytes it took */
const uint8_t *mm6_s9_renamed(const uint8_t *p, int *len);              /* a message with Rockman's names, when they are wanted */
void mm6_s9_argb(int x, int y, uint32_t argb);                         /* [T7] one px */
uint32_t mm6_s9_at(int x, int y);                                       /* [ZERO] the px there, on the picture */
int mm6_s9_plain_on(void);                                            /* [T7] now without figures (mm6_scene9_plain) */
int mm6_s9_has(int slot);                                            /* [T7] the file is there */
void mm6_s9_fade(int level);                                         /* 0 black .. 32 full, over the whole picture */
const uint8_t *mm6_s9_message(int i, int *len);
int mm6_s9_fade_in(int t);                                           /* MM9's palette fades: the frame 0-3 at tick t */
int mm6_s9_fade_out(int t);

void mm6_s9_put_file(int slot, const uint8_t *file);                  /* [MM10] F10_*: checked by its owner, who keeps it */
extern const uint8_t *mm6_s9_sprite_colors;                          /* [MM10] 16 colours for mm6_s9_sprite in place of the set's (NULL: its own) */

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

/* ---- [T9] the remix's title: MM9's title screen (mm6_title9.c) */
typedef struct {
    uint8_t st, flash, rows, row, in_intro, bright;
    uint16_t n, t;
    int16_t a, b;                                                    /* the two bands' offsets ($270 / $272, 1/16 px) */
} Ttl9;
void mm6_t9_start(Ttl9 *t);
int mm6_t9_step(Ttl9 *t);                                            /* 1 = the title timed out (MM9: the story again) */
void mm6_t9_draw(const Ttl9 *t);
int mm6_t9_valid(const Ttl9 *t);

/* ---- [T9] MM9's opening story before it (mm6_story9.c) */
typedef struct { uint8_t on, which, sc, pos, ticks, state; } Ply9;  /* a colour script player */
typedef struct { uint8_t on, kind, sub, vis, c16, c17; uint16_t mt, born; } Obj9;
typedef struct {
    uint8_t st, bright, pages, next, page, pic, font, tv, ok, city, tvc, txt, prev;   /* next: the next text page; city, tvc: $FF none */
    int16_t timer, timer_b;
    uint16_t vofs, shown, n;                                         /* shown: the city's scroll on screen */
    Ply9 slot;
    Obj9 obj[4];
} Sty9;
void mm6_y9_start(Sty9 *y);
int mm6_y9_step(Sty9 *y, uint8_t held);                              /* 1 = over (the title next) */
void mm6_y9_draw(const Sty9 *y);
int mm6_y9_valid(const Sty9 *y);
#endif

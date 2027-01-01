/* [WGET] The weapon-get screen in a random game's look (mm6_wget.c). Research: tools/crossover/wget/WGET_MM*.md.
 *
 * Each time a weapon is won one game is picked (MM2-MM7, MM9, MM10 with their files; MM1 has no such screen), or it is the one
 * chosen in OPTIONS: MM6's own screen, or that game's screen drawn from its ROM by a "look" (mm6_wget2/3/4/5/7/9/10.c) over MM6's, with that game's
 * weapon-get song. Any weapon of any game shows on any look (its full name, its colours). After the look's own
 * sequence, MM6's demo (Mega Man firing the weapon, 3B:BE14..BEA6) plays over the look's backdrop (user: a demo on
 * every look). The look's own sequence is never cut short (user: no skip). */
#ifndef MM6_WGET_H
#define MM6_WGET_H
#include <stdint.h>

/* the weapon won: the crossover's numbers 1-57 (mm6_weapons_data.h), MM6's own eight are WGET_MM6 + 1..8
 * ($0699: Yamato, Wind, Blizzard, Flame, Plant, Knight, Tomahawk, Centaur) */
enum { WGET_MM6 = 100 };
typedef struct {
    int weapon, extra;                  /* extra: a second thing won with the same boss (0 none): MM3's Rush Jet /
                                           Marine, MM2's items, MM5's Super Arrow, MM4's Wire / Balloon, MM6's
                                           adaptors and Beat parts */
    int game;                           /* the weapon's game: 1-7, 9, 10 */
    const char *name, *extra_name;      /* full names, A-Z, digits, space, '-' and '.' */
    const char *ja, *extra_ja;          /* .. in Japanese; NULL in the other languages */
    uint8_t light, dark;                /* Mega Man's two body colours with the weapon (sprite palette 0, 2 and 3) */
    uint8_t extra_light, extra_dark;
    unsigned char own_light, own_dark;  /* his two colours, when proto is set */
    int who;                            /* MM6_CHAR_*: whose big picture MM10's look shows */
    int proto;                          /* Proto Man or Bass is playing (his colours on the big picture until the flash) */
} MM6Wget;

/* the backdrop the demo plays over, as the look leaves it */
typedef struct {
    uint8_t chr[0x1000];                /* its BG pattern table */
    uint8_t nt[0x400];                  /* one screen: 960 tiles + 64 attributes */
    uint8_t pal[16];                    /* BG colours */
    int dx, dy;                         /* where MM6's demo sprites go, from where MM6 draws them */
} MM6WgetBackdrop;

/* each look: begin (0 = can't: MM6's own screen instead), one frame (it presents OAM, palette, scroll, PPUCTRL / mask
 * into MM6's shadows as the post-stage looks do, and its CHR / nametable into the PPU), 1 once its own sequence is
 * over (the demo then starts), the backdrop for the demo, end (state cleared). Savestates: each look's own record. */
int mm6_wget2_begin(const MM6Wget *w); int mm6_wget2_frame(void); void mm6_wget2_backdrop(MM6WgetBackdrop *b); void mm6_wget2_end(void);
int mm6_wget3_begin(const MM6Wget *w); int mm6_wget3_frame(void); void mm6_wget3_backdrop(MM6WgetBackdrop *b); void mm6_wget3_end(void);
int mm6_wget4_begin(const MM6Wget *w); int mm6_wget4_frame(void); void mm6_wget4_backdrop(MM6WgetBackdrop *b); void mm6_wget4_end(void);
int mm6_wget5_begin(const MM6Wget *w); int mm6_wget5_frame(void); void mm6_wget5_backdrop(MM6WgetBackdrop *b); void mm6_wget5_end(void);
int mm6_wget9_begin(const MM6Wget *w); int mm6_wget9_frame(void); void mm6_wget9_backdrop(MM6WgetBackdrop *b); void mm6_wget9_end(void);

int mm6_wget7_begin(const MM6Wget *w); int mm6_wget7_frame(void); void mm6_wget7_backdrop(MM6WgetBackdrop *b); void mm6_wget7_end(void);
int mm6_wget7_ready(void);
int mm6_wget7_figure(int *x); int mm6_wget7_lead(int x, int origin); void mm6_wget7_show(int on); int mm6_wget7_paint(uint32_t *out, int width, int origin);   /* mm6_wget_bass.c: its big Mega Man, painted */

int mm6_wget10_begin(const MM6Wget *w); int mm6_wget10_frame(void); void mm6_wget10_backdrop(MM6WgetBackdrop *b); void mm6_wget10_end(void);
void mm6_wget10_load(void); int mm6_wget10_ready(void); void mm6_wget10_colours(int t, uint8_t pal[16]);
void mm6_wget10_show(int on); int mm6_wget10_paint(uint32_t *out, int width, int origin);   /* likewise */
int mm6_wget10_sides(uint32_t *out, int width, int origin, const uint32_t *bg, uint8_t *opaque);   /* mm6_sides.c: beside its grid and strips; 0 not now */
void mm6_wget9_line(uint8_t (*dot)[256], const char *s, int line, int t0, int t, int opaque);   /* a line in MM9's and MM10's letters, in colour 3 */

int mm6_wget9_pose(int *feet);          /* [BASS] MM9's: MM10's picture of Bass for this frame, -1 while the beam shows */
/* [BASS] mm6_wget_bass.c: Bass in Mega Man's place */
void mm6_wget_bass_step(int game);      /* after the look's frame; 0: no look, or the demo */
int mm6_wget_bass_paint(uint32_t *out, int width, int origin);   /* NULL: is he on the screen? */
int mm6_wget_held(void);                     /* 1: the demo (MM6's own too) is over but for its last picture, he is no object any more */
int mm6_wget_hidden(void);                   /* 1: the demo over a look has not faded him in yet */
int mm6_wget_demo_shift(int *dx, int *dy);   /* 1: the demo runs over a look, its sprites moved by this */

/* the host side */
int mm6_wget_arm(int weapon, int extra);   /* mm6_bosses.c, 3F:F6FB: a weapon is won; returns the look (6 = MM6's own) */
int mm6_wget_game(void);                /* the look picked for the screen now (0 none): mm6_music.c's song */
int mm6_wget_choice(int game);          /* OPTIONS: whose screen, 0 a random one; -1 asks */
int mm6_wget_mute(void);                /* MM6's own sound effects are not heard (its hidden screen underneath) */
void mm6_wget_frame_end(void);          /* mm6_host.c, every frame's end */
void mm6_wget_done(void);               /* mm6_save.c, 3F:F2B4: the screen is over */
const char *mm6_wget_name(int weapon);  /* full name */
const MM6Wget *mm6_wget_current(void);  /* the weapon on the screen now (for the looks; kept across savestates) */
void mm6_wget_register(void);
void mm6_wget_enable(int on);
#endif

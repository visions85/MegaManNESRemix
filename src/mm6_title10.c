/* [T10] MM10's title screen as the remix's title (mm6_title.c picks a game at power-on; mm6_scene10.c hosts it). The
 * story before it: mm6_story10.c. Research: tools/crossover/title/TITLE_MM10.md.
 *
 * MM10 (mode 5, $80036C9C): title_en.bin's 64x28 screen 0; lines 0-71 the logo, 72-223 Mega Man and Proto Man. Song 225
 * at once; the logo comes in from the right 12 pixels a frame, the "10" (a sprite there) from the left; the logo's
 * colours flash (row 1); the faces fade in (row 0); then the prompt. When the song is over it waits 180 frames more,
 * fades out in 16, and the story comes again.
 *
 * The remix's changes: the "10" is cleared (the TM stays) and MM6's NES REMIX strip (mm6_title_logo.h) comes in in its
 * place, under MEGAMAN, in the 10's colours (row 1: it flashes with the logo); the (c) lines are cleared; the prompt's
 * place takes the remix's menu (mm6_save.c owns it) in MM10's menu font with the arrow of its menus (set $BA). */
#include "mm6_scene10_int.h"
#include "mm6_music10.h"
#include "mm6_title_logo.h"
#include "mm6_title_rock.h"
#include "mm6_lang.h"
#include <string.h>

void mm6_save_title_menu(int *rows, int *row);           /* mm6_save.c: 0 rows = no menu yet */
const char *mm6_save_title_label(int i);                 /* its rows' words, "" past the last */

enum { T_WAIT, T_LOGO, T_FLASH, T_HOLD, T_FACES, T_READY, T_MENU, T_OUT };
enum { STEP = 12, WIDE = 0x200, QUIET = 180, NO_SONG = 1000 };
enum { STRIP_X = 12, STRIP_Y = 74, MENU_X = 32, MENU_Y = 118, SET_ARROW = 0xBA };

void mm6_t10_start(Ttl10 *t)
{
    memset(t, 0, sizeof *t);
    t->a = t->b = 0x100;
    t->bright = 32; t->in_intro = 1;
    mm6_s10_song(M10_TITLE);
}
static void to(Ttl10 *t, int st) { t->st = (uint8_t)st; t->n = 0; }
static int script_over(int list, int script, int tick) { int over; (void)mm6_s10_script(F10_TITLE, list, script, tick, &over); return over; }
int mm6_t10_step(Ttl10 *t)
{
    ++t->t;
    if (t->st > T_LOGO && t->logo < 0x1000) ++t->logo;
    switch (t->st) {
    case T_WAIT: if (++t->n >= 2) to(t, T_LOGO); break;
    case T_LOGO:
        if (t->a) { t->a = (int16_t)(t->a + STEP); if (t->a > WIDE) t->a = 0; }
        t->s = (int16_t)(t->s + STEP > 0x100 ? 0x100 : t->s + STEP);
        if (!t->a && t->s == 0x100) to(t, T_FLASH);
        break;
    case T_FLASH: if (script_over(0, 0, t->logo)) to(t, T_HOLD); break;
    case T_HOLD: if (++t->n >= 4) { to(t, T_FACES); t->b = 0; } break;
    case T_FACES: if (script_over(1, 0, ++t->face)) to(t, T_READY); break;
    case T_READY: if (++t->n >= 20) { to(t, T_MENU); t->in_intro = 0; } break;
    case T_MENU:
        if (mm6_music10_ready() ? !mm6_music10_song_over() : ++t->n < NO_SONG) break;
        if (++t->quiet >= QUIET) { to(t, T_OUT); t->in_intro = 1; }
        break;
    default:
        if (t->bright) { t->bright = (uint8_t)(t->bright - 2); break; }
        mm6_s10_song(-1);
        return 1;
    }
    return 0;
}

static void menu(const Ttl10 *t)
{
    int rows = 0, row = 0;
    mm6_save_title_menu(&rows, &row);
    mm6_s9_palette(F10_MENU, 0);
    for (int i = 0; i < rows; ++i) mm6_t9_menu_text(F10_MENU, mm6_save_title_label(i), MENU_X, MENU_Y + i * 16);
    if (rows) mm6_s9_sprite(S10(SET_ARROW), 0, t->t, MENU_X - 12, MENU_Y + row * 16, 0, 0);
}
void mm6_t10_draw(const Ttl10 *t)
{
    enum { FILL = 7, EDGE = 5, SHADOW = 1 };                         /* the 10's colours */
    mm6_s9_clear();
    if (mm6_s9_plain_on()) return;                                   /* [WIDE] black beside it: the logo came again there, mirrored */
    const int rock = mm6_rock_on() && mm6_s9_has(F10_TITLE_JP), file = rock ? F10_TITLE_JP : F10_TITLE;
    mm6_s9_palette(file, 0);
    mm6_s9_colors(file, 0, 5, 1);
    if (t->st >= T_FLASH) mm6_s10_colors(file, 0, 0, t->logo - 1, 1);
    const uint16_t c[4] = {0, mm6_s9_pal[1][FILL], mm6_s9_pal[1][EDGE], mm6_s9_pal[1][SHADOW]};
    if (t->st < T_FLASH) mm6_s9_colors(file, 0, 0, 1);
    mm6_s9_pal[1][5] = mm6_s9_pal[1][6] = mm6_s9_pal[1][7] = 0;      /* the "10" */
    mm6_s10_colors(file, 1, 0, t->face - 1, 0);
    const uint16_t lines[] = {72, (uint16_t)t->a, 224, (uint16_t)t->b, 0xFFFF, 0};
    const uint16_t white = mm6_s9_pal[1][8];
    if (rock) {
        const int up = mm6_rock_up(10);
        if (mm6_lang() != MM6_LANG_JAPANESE) mm6_s9_pal[1][8] = 0;   /* the subtitle (and the (R)) */
        mm6_s9_clip(0, 72 - up);
        mm6_s9_screen(file, 0, 0, 0, 0, 0, -up, lines, 256);
        mm6_s9_clip(72, P9_LINES);
        mm6_s9_screen(file, 0, 0, 0, 0, 0, 0, lines, 256);
        mm6_s9_clip(0, P9_LINES);
    } else {
        mm6_s9_screen(file, 0, 0, 0, 0, 0, 0, lines, 256);
        if (t->st >= T_FLASH) {                                          /* what is left of the "10": its shadow, in the wedge's colour (hidden before) */
            static const uint8_t k_cut[][3] = {{8, 35, 172}, {35, 41, 184}, {41, 42, 198}, {42, 43, 192}, {43, 44, 188}, {44, 45, 182},   /* the wedge's tip stays */
                                               {45, 52, 180}, {52, 60, 168}, {60, 72, 160}};
            for (unsigned i = 0; i < sizeof k_cut / sizeof k_cut[0]; ++i) mm6_s9_black(k_cut[i][2], k_cut[i][0], 256, k_cut[i][1]);
        }
    }
    mm6_s9_black(0, 192, 256, 208);                                  /* the (c) lines */
    if (rock) mm6_rock_finish(10, t->a ? 512 - t->a : 0, t->s - 0x100, c, mm6_s9_pal[1][1], white);
    else for (int r = 0; r < 2; ++r)
        for (int k = 0; k < MM6_LOGO_COLS; ++k)
            mm6_s9_nes_tile(k_logo_chr[k_logo_nt[r][k] - MM6_LOGO_FIRST_TILE], STRIP_X + t->s - 0x100 + k * 8, STRIP_Y + r * 8, c);
    if (t->st == T_MENU) menu(t);
    mm6_s9_fade(t->bright);
}
int mm6_t10_valid(const Ttl10 *t)
{
    return t->st <= T_OUT && t->bright <= 32 && t->a >= 0 && t->a <= WIDE && (t->b == 0 || t->b == 0x100) && t->s >= 0 && t->s <= 0x100 && t->logo <= 0x1000 && t->face <= 0x1000;
}

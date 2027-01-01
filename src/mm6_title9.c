/* [T9] MM9's title screen as the remix's title (mm6_title.c picks a game at power-on; mm6_scene9.c hosts it and paints it
 * over MM6's title loop). Research: tools/crossover/title/TITLE_MM9.md section 3.
 *
 * MM9 (mode 5, 8003F64C; setup 8003F988): title_usa.bin's 64x28 screen; two bands of lines with their own horizontal
 * offsets (lines 0-71 the logo, 72-190 Mega Man) start a screen apart and slide in from opposite sides while the
 * picture brightens; a wait; the logo's colour flash (row 1: frames 0 1 2 3 4 for 6 6 7 8 10 ticks, then 0); a wait;
 * then song $18 and the + prompt, for 1366 frames before the story comes again.
 *
 * The remix's changes: the "9" is cleared and MM6's NES REMIX strip (mm6_title_logo.h) is drawn under MEGAMAN in the
 * 9's colours (row 1: fill 8, edge 5, shadow 4: it flashes with the logo); the © lines are cleared; the prompt's
 * place takes the remix's menu (mm6_save.c owns it) in MM9's menu font (gm_menu_en.bin) with MM9's menu arrow (sprite
 * set $38 motion 14); menu sounds SE9_CURSOR / SE9_SELECT (mm6_title.c). State: Ttl9 in mm6_scene9.c's record. */
#include "mm6_scene9_int.h"
#include "mm6_title_logo.h"
#include "mm6_title_rock.h"
#include "mm6_lang.h"
#include "mm6_music9.h"
#include <stdlib.h>
#include <string.h>

void mm6_save_title_menu(int *rows, int *row);           /* mm6_save.c: 0 rows = no menu yet */
const char *mm6_save_title_label(int i);                 /* its rows' words, "" past the last */

enum { T_IN, T_SLIDE, T_WAIT, T_FLASH, T_HOLD, T_MENU, T_OUT };
enum { SLIDE = 0xAA, BAND = 0x1000, MENU_N = 1366, SONG_TITLE = 0x18 };
enum { STRIP_X = 36, STRIP_Y = 72, MENU_X = 40, MENU_Y = 120, SET_MENU = 0x38 };
static const uint8_t k_flash[5] = {6, 6, 7, 8, 10};

void mm6_t9_start(Ttl9 *t)
{
    memset(t, 0, sizeof *t);
    t->a = BAND; t->b = -BAND;
    t->in_intro = 1;
}
static void to(Ttl9 *t, int st) { t->st = (uint8_t)st; t->n = 0; }
int mm6_t9_step(Ttl9 *t)
{
    ++t->t;
    switch (t->st) {
    case T_IN: if (++t->bright >= 32) to(t, T_SLIDE); break;
    case T_SLIDE:
        if (t->a > 0) t->a = (int16_t)(t->a - SLIDE);
        t->b = (int16_t)(t->b + SLIDE);
        if (t->b >= 0) { t->a = t->b = 0; to(t, T_WAIT); }
        break;
    case T_WAIT: if (++t->n >= 8) to(t, T_FLASH); break;
    case T_FLASH:
        if (++t->n >= k_flash[t->flash]) { t->n = 0; if (++t->flash == 5) { t->flash = 0; to(t, T_HOLD); } }
        break;
    case T_HOLD: if (++t->n >= 32) { to(t, T_MENU); t->in_intro = 0; mm6_s9_song(SONG_TITLE); } break;
    case T_MENU: if (++t->n >= MENU_N) { to(t, T_OUT); t->in_intro = 1; } break;
    case T_OUT:
        if (t->bright) --t->bright;
        if (++t->n >= 32) { mm6_s9_song(-1); return 1; }
        break;
    default: break;
    }
    return 0;
}

/* MM9's and MM10's menu font has no J and no X: ours, in its shape (1 bit a pixel) */
void mm6_t9_menu_text(int file, const char *s, int x, int y)
{
    static const uint8_t k_tile[26] = {0x10, 0x1D, 0x19, 0x17, 0x0D, 0, 0x0F, 0x1F, 0x18, 0, 0x1A, 0x15, 0x11, 0x0C, 0x16, 0x1C, 0, 0x14, 0x12, 0x13, 0x1E, 0, 0x0E, 0, 0, 0};
    static const uint8_t k_j[16] = {0x00, 0x06, 0x06, 0x06, 0x06, 0xC6, 0xC6, 0x7C}, k_x[16] = {0x00, 0xC6, 0xEE, 0x7C, 0x38, 0x7C, 0xEE, 0xC6};
    const uint16_t ink = mm6_s9_tile_color(file, 0, k_tile['O' - 'A'], 1), c[4] = {0, ink, ink, ink};
    if (mm6_lang_spanish() || mm6_tr(s)[0] & 0x80) {         /* other letters, with the dots above Japanese ones */
        uint8_t t[16] = {0}, m[16] = {0};
        for (s = mm6_tr(s); mm6_lang_dots(&s, t + 8, m + 8); x += 8) { mm6_s9_nes_tile(t, x, y, c); mm6_s9_nes_tile(m, x, y - 8, c); }
        return;
    }
    for (; *s; ++s, x += 8) {
        if (*s == 'J' || *s == 'X') mm6_s9_nes_tile(*s == 'J' ? k_j : k_x, x, y, c);
        else if (*s >= 'A' && *s <= 'Z') mm6_s9_tile(file, 0, k_tile[*s - 'A'], x, y, 1);
    }
}
static int cursor_motion(void) { const char *e = getenv("MM6_T9_CURSOR"); return e ? atoi(e) : 14; }   /* QA: try another */
void mm6_t9_draw(const Ttl9 *t)
{
    mm6_s9_clear();
    if (mm6_s9_plain_on()) return;                                   /* [WIDE] black beside it: the logo came again there, mirrored */
    const int rock = mm6_rock_on() && mm6_s9_has(F9_TITLE_JP), file = rock ? F9_TITLE_JP : F9_TITLE;
    mm6_s9_palette(file, 0);
    mm6_s9_colors(file, 0, t->st == T_FLASH ? t->flash : 0, 1);
    const int a = t->a / 16, b = t->b / 16;
    const uint16_t lines[] = {72, (uint16_t)a, 191, (uint16_t)b, 224, 0, 0xFFFF, 0};
    if (rock) {
        const int up = mm6_rock_up(9);
        mm6_s9_pal[1][11] = mm6_s9_pal[1][12] = mm6_lang() == MM6_LANG_JAPANESE ? 0xFFFE : mm6_s9_pal[1][4];   /* the subtitle on the wedge, and beside it */
        mm6_s9_pal[1][13] = mm6_lang() == MM6_LANG_JAPANESE ? 0xFFFE : 0;
        mm6_s9_clip(0, 72 - up);
        mm6_s9_screen(file, 0, 0, 0, 0, 0, -up, lines, 256);
        mm6_s9_clip(72, P9_LINES);
        mm6_s9_screen(file, 0, 0, 0, 0, 0, 0, lines, 256);
        mm6_s9_clip(0, P9_LINES);
    } else {
        mm6_s9_screen(file, 0, 0, 0, 0, 0, 0, lines, 256);
        mm6_s9_black(201 - a, 8, 256 - a, 72);                           /* the 9 (it moves with the logo; the ® stays) */
        mm6_s9_black(197 - a, 46, 201 - a, 72);
    }
    mm6_s9_black(0, 192, 256, 208);                                  /* the © lines */
    const uint16_t c[4] = {0, mm6_s9_pal[1][8], mm6_s9_pal[1][5], mm6_s9_pal[1][4]};
    if (rock) mm6_rock_finish(9, -a, -a, c, mm6_s9_pal[1][4], 0xFFFE);
    else for (int r = 0; r < 2; ++r)
        for (int k = 0; k < MM6_LOGO_COLS; ++k)
            mm6_s9_nes_tile(k_logo_chr[k_logo_nt[r][k] - MM6_LOGO_FIRST_TILE], STRIP_X - a + k * 8, STRIP_Y + r * 8, c);
    if (t->st == T_MENU) {
        int rows = 0, row = 0;
        mm6_save_title_menu(&rows, &row);
        mm6_s9_palette(F9_MENU, 0);
        for (int i = 0; i < rows; ++i) mm6_t9_menu_text(F9_MENU, mm6_save_title_label(i), MENU_X, MENU_Y + i * 16);
        if (rows) mm6_s9_sprite(SET_MENU, cursor_motion(), t->t, MENU_X - 12, MENU_Y + row * 16, 0, 0);
    }
    mm6_s9_fade(t->bright);
}
int mm6_t9_valid(const Ttl9 *t) { return t->st <= T_OUT && t->flash < 5 && t->bright <= 32 && t->a >= 0 && t->a <= BAND && t->b <= 0 && t->b >= -BAND; }

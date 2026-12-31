/* [WIDE] The pause menu in widescreen (user, 2026-12-22): its boxes as wide as the picture, with as many of the strip's columns
 * as fit: 4 at 16:9, 5 at 21:9, 8 at 32:9 (stock: 2). Only the presented picture: the game's own menu, its two columns
 * and its cursor stay as they are underneath, so saves, states, routes and 4:3 do not know about it.
 *
 * The 256 pixel picture is pulled apart where nothing is drawn (each box's own place), then the weapon box is filled again.
 * The two columns the game shows are copied from its picture (its highlight, the energy bars filling, BEAT's letters); the
 * others are drawn from mm6_weapons.c's strip, in the colours of a cell that is not chosen. Colours are the PPU's own, so
 * the menu's fades hold; what is drawn is kept for the fade out, when the strip is gone. */
#include "mm6_menu_wide.h"
#include "mm6_adapt.h"
#include "mm6_menu_theme.h"
#include "mm6_wheel.h"
#include "mm6_coop.h"
#include "mm6_weapons.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include <string.h>

enum { H = 240, EDGE = 16, CELL_W = 88, PITCH = 96, MIN_W = 2 * EDGE + 3 * PITCH, MAX_W = 864, FADE = 40,
       ROW0 = 9 * 8, ROWS_END = 20 * 8 };
static Mm6MenuStrip s_menu;
static int s_first;                                          /* the strip column at the left */
static uint32_t s_open_at;
static int s_opened;

static int on_screen(void)
{
    if (mm6_coop_independent()) return 0;                    /* (split views: MM6's own menu) */
    if (mm6_weapons_menu_scene()) return s_opened = 0;       /* (it slides out as the game's own) */
    const int open = mm6_weapons_menu_strip(&s_menu);
    if (open) {
        if (!s_opened) s_first = s_menu.from;
        s_open_at = (uint32_t)cyc_ring_frame; s_opened = 1;
    } else if (!s_opened || (uint32_t)cyc_ring_frame - s_open_at > FADE) return s_opened = 0;
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    return ci && len >= 0x400 && ci[3 * 32 + 4] == 0x2D && ci[3 * 32 + 5] == 0x01 && ci[3 * 32 + 6] == 0x31 &&   /* "NOR" (its O is the 0) */
           ci[4 * 32 + 4] == 0x40 && ci[4 * 32 + 5] == 0x41 && ci[4 * 32 + 6] == 0x42;
}
/* a row of tiles in the cells' plain colours */
static void tiles(uint32_t *out, int width, int x, int y, const Mm6Letter *t, int n)
{
    const uint16_t table = cyc_render_line_bg_table(y);
    for (int i = 0; i < n; ++i) if (t[i] > 255) mm6_words_dots(out, width, H, x + 8 * i, y, t[i], cyc_render_color(1)); else if (t[i]) cyc_render_tile(out, width, H, x + 8 * i, y, (uint16_t)(table + t[i] * 16), 0, 0, NULL, NULL);
}
int mm6_menu_wide_paint(uint32_t *out, int width, int origin)
{
    static uint32_t src[H][256];
    /* where each band of the picture is pulled apart: lines up to `to`, half of the room at a, half at b */
    static const struct { short to, a, b; } k_band[] = {{64, 152, 152}, {176, 104, 104}, {224, 90, 160}, {H, 8, 248}};
    if (mm6_coop_enabled() || !on_screen()) return 0;
    if (!out) return 1;
    if (width < MIN_W || width > MAX_W || origin < 0 || origin + 256 > width) return 1;
    for (int y = 0; y < H; ++y) memcpy(src[y], out + y * width + origin, sizeof src[y]);
    const int more = width - 256;
    const uint32_t border = mm6_menu_theme_border();
    for (int y = 0, k = 0; y < H; ++y) {
        if (y == k_band[k].to) ++k;
        const int split = !k && mm6_adapt_menu_paint(NULL, 0, 0) ? 162 : 0;   /* [S.ADAPT] (a fourth figure in the top box) */
        const int a = split ? split : k_band[k].a, b = split ? split : k_band[k].b, half = a == b ? more : more / 2;
        uint32_t *o = out + y * width;
        for (int x = 0; x < width; ++x)
            o[x] = src[y][x < a ? x : x < a + half ? a : x < b + half ? x - half : x < b + more ? b : x - more];
        for (int x = 0; x < 8; ++x) o[x] = border;   /* the border (the PPU leaves these black) */
    }
    /* the columns: both of the game's among them, moving no further than they have to */
    const Mm6MenuStrip *m = &s_menu;
    int n = (width - 2 * EDGE) / PITCH;
    if (n > MM6_MENU_COLS) n = MM6_MENU_COLS;
    if (s_first > m->view) s_first = m->view;
    if (s_first < m->view + 2 - n) s_first = m->view + 2 - n;
    if (s_first > m->to - n) s_first = m->to - n;
    if (s_first < m->from) s_first = m->from;
    const uint32_t black = cyc_render_color(0);
    for (int y = ROW0; y < ROWS_END; ++y) for (int x = EDGE; x < width - EDGE; ++x) out[y * width + x] = black;
    const int pitch = (width - 2 * EDGE) / n, left = EDGE + (width - 2 * EDGE - pitch * n) / 2 + (pitch - CELL_W) / 2;
    for (int i = 0; i < n && s_first + i < m->to; ++i) {
        const int c = s_first + i, x = left + i * pitch, own = c - m->view;
        Mm6Letter label[8];
        mm6_weapons_menu_label(m, c, i > 0, label);
        tiles(out, width, x + 24, ROW0, label, 8);
        if (own == 0 || own == 1) {
            for (int y = ROW0 + 8; y < ROWS_END; ++y) memcpy(out + y * width + x, src[y] + (own ? 144 : 32), CELL_W * sizeof *out);
            for (int r = 0; r < 5; ++r) mm6_wheel_mark(out, width, x, ROW0 + 8 + 16 * r, m->entry[c][r]);
            continue;
        }
        for (int r = 0; r < 5; ++r) {
            const Mm6MenuCell *cell = &m->cell[c][r];
            const int y = ROW0 + 8 + 16 * r;
            tiles(out, width, x + 24, y + 8, cell->line, 8);
            tiles(out, width, x + 24, y, cell->name, 8);
            for (int q = 0; q < 256; ++q) if (cell->icon[q]) out[(y + (q >> 4)) * width + x + (q & 15)] = cyc_render_color(cell->icon[q]);
            mm6_wheel_mark(out, width, x, y, m->entry[c][r]);
        }
    }
    return 1;
}
/* the weapon wheel's marks (mm6_wheel.c) on the menu as the game has it, two columns */
int mm6_menu_marks_paint(uint32_t *out, int width, int origin)
{
    if (!mm6_wheel_marks() || !on_screen()) return 0;
    if (!out) return 1;
    for (int i = 0; i < 2; ++i) for (int r = 0; r < 5 && s_menu.view + i < MM6_MENU_COLS; ++r)
        mm6_wheel_mark(out, width, origin + (i ? 144 : 32), ROW0 + 8 + 16 * r, s_menu.entry[s_menu.view + i][r]);
    return 1;
}

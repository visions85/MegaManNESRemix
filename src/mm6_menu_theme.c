/* [THEME] The pause menu's colour, set as red, green and blue in OPTIONS (user, 2026-12-22). Only the presented picture: the NES
 * has 64 colours, so MM6's palette stays as it is and the pixels it paints purple ($13, the border) and pink ($23, the
 * boxes' lines) are painted again: the border in his colour, the lines in a lighter one. Which pixels: the ones whose
 * palette entry is meant to have those colours ($0360, before the fade), as long as no sprite covers them. The fades follow
 * MM6's, by how bright the entry is now. */
#include "mm6_menu_theme.h"
#include "mm6_coop.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "cyc_render.h"

enum { H = 240, PAL_TARGET = 0x0360, BORDER = 0x13, LINE = 0x23, BORDER_ENTRY = 15, HINT_Y = 28 * 8 };
Mm6MenuTheme mm6_menu_theme = {0, {151, 16, 255}};                       /* MM6's own purple to start from */

static int target(int e) { return cyc_mod_peek((uint16_t)(PAL_TARGET + e)) & 0x3F; }
static int peak(uint32_t c)
{
    const int r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255, m = r > g ? r : g;
    return m > b ? m : b;
}
/* white 0: the colour; else so many 256ths of the way to white */
static uint32_t shade(int white, int now, int full)
{
    uint32_t c = 0xFF;
    if (now > full) now = full;
    for (int i = 0; i < 3; ++i) {
        const int v = mm6_menu_theme.rgb[i] + (255 - mm6_menu_theme.rgb[i]) * white / 256;
        c = c << 8 | (uint32_t)(full ? v * now / full : 0);
    }
    return c;
}
static int bright(void)
{
    const uint8_t *c = mm6_menu_theme.rgb;
    return c[0] * 30 + c[1] * 59 + c[2] * 11 > 150 * 100;
}
static uint32_t entry(int e, uint32_t now, int white)
{
    return shade(white, peak(now), peak(cyc_render_color_value((uint8_t)target(e))));
}
int mm6_menu_theme_showing(void)
{
    if (!mm6_menu_theme.on || mm6_coop_independent() || target(BORDER_ENTRY) != BORDER) return 0;
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    return ci && len >= 0x400 && ci[3 * 32 + 4] == 0x2D && ci[3 * 32 + 5] == 0x01 && ci[3 * 32 + 6] == 0x31 &&   /* "NOR" over its box */
           ci[4 * 32 + 4] == 0x40 && ci[4 * 32 + 5] == 0x41 && ci[4 * 32 + 6] == 0x42;
}
uint32_t mm6_menu_theme_border(void)
{
    const uint32_t c = cyc_render_color(BORDER_ENTRY);
    return mm6_menu_theme_showing() ? entry(BORDER_ENTRY, c, 0) : c;
}
void mm6_menu_theme_paint(uint32_t *out, int width, int origin)
{
    uint32_t was[16], is[16];
    uint8_t what[16];
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    if (!ci || len < 0x400 || origin < 0 || origin + 256 > width) return;
    for (int e = 0; e < 16; ++e) {
        const int t = target(e);
        was[e] = cyc_render_color(e);
        what[e] = (uint8_t)(!(e & 3) ? 0 : t == BORDER ? 1 : t == LINE ? 2 : 0);
        is[e] = what[e] ? entry(e, was[e], what[e] == 2 ? 120 : 0) : was[e];
    }
    const uint32_t ink = bright() ? 0xFF000000u : 0;                      /* "SELECT: OPTIONS" on a light border */
    for (int y = 0; y < H; ++y) {
        const uint16_t table = cyc_render_line_bg_table(y);
        for (int col = 0; col < 32; ++col) {
            const int t = ci[(y >> 3) * 32 + col], at = ci[0x3C0 + (y >> 5) * 8 + (col >> 2)];
            const int pal = at >> ((y >> 3 & 2) * 2 + (col & 2)) & 3;
            const uint8_t lo = cyc_render_chr((uint16_t)(table + t * 16 + (y & 7))), hi = cyc_render_chr((uint16_t)(table + t * 16 + 8 + (y & 7)));
            uint32_t *o = out + y * width + origin + col * 8;
            for (int x = 0; x < 8; ++x) {
                const int v = (lo >> (7 - x) & 1) | (hi >> (7 - x) & 1) << 1, e = pal * 4 + v;
                if (ink && y >= HINT_Y && y < HINT_Y + 8 && v && o[x] == was[pal * 4 + 1]) { o[x] = ink; continue; }   /* (mm6_words.c: Japanese, over the border's own tile) */
                if (!v || o[x] != was[e]) continue;
                if (what[e]) o[x] = is[e];
                else if (ink && y >= HINT_Y && y < HINT_Y + 8) o[x] = ink;
            }
        }
    }
}
uint32_t mm6_menu_theme_line(void) { return mm6_menu_theme.on ? shade(120, 1, 1) : cyc_render_color_value(LINE); }
void mm6_menu_theme_preview(uint32_t *out, int width, int x0, int y0)
{
    enum { PW = 128, PH = 56 };
    const uint32_t line = mm6_menu_theme_line();
    const uint32_t border = mm6_menu_theme.on ? shade(0, 1, 1) : cyc_render_color_value(BORDER);
    if (x0 < 0 || x0 + PW > width || y0 < 0 || y0 + PH > H) return;
    for (int y = 0; y < PH; ++y)
        for (int x = 0; x < PW; ++x) {
            int d = x < y ? x : y;
            if (PW - 1 - x < d) d = PW - 1 - x;
            if (PH - 1 - y < d) d = PH - 1 - y;
            out[(y0 + y) * width + x0 + x] = d < 10 ? border : d == 11 || d == 13 ? line : d == 12 ? 0xFFFFFFFFu : 0xFF000000u;
        }
}

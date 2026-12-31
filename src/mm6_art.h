/* What the pages drawn here share (mm6_megal_art.c, mm6_endless_art.c): dots, boxes and MM6's letters in NES colours, over the whole
 * width of the picture. Set O, OW, OX and LV first. */
#pragma once
#include "mm6_lang.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include <stdint.h>
#include <string.h>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"

static uint32_t *O;                                       /* the picture being painted */
static int OW, OX, LV;                                    /* its width, MM6's left edge in it, the fade: 4 black .. 0 */

static uint8_t faded(uint8_t c)
{
    if ((c & 0x0F) >= 0x0D) c = 0x0F;
    return c == 0x0F || c < LV * 0x10 ? 0x0F : (uint8_t)(c - LV * 0x10);
}
static uint32_t nes(uint8_t c) { return cyc_render_color_value(faded(c)) | 0xFF000000u; }
static void put(int x, int y, uint32_t c) { x += OX; if (x >= 0 && x < OW && y >= 0 && y < 240) O[y * OW + x] = c; }
static void dot(int x, int y, uint8_t c) { put(x, y, nes(c)); }
static void rect(int x0, int y0, int x1, int y1, uint8_t c)
{
    const uint32_t v = nes(c);
    x0 += OX; x1 += OX;
    if (x0 < 0) x0 = 0;
    if (x1 > OW) x1 = OW;
    if (y0 < 0) y0 = 0;
    if (y1 > 240) y1 = 240;
    for (int y = y0; y < y1; ++y) for (int x = x0; x < x1; ++x) O[y * OW + x] = v;
}
static unsigned mix(unsigned v) { v = (v ^ 61) ^ v >> 16; v *= 9; v ^= v >> 4; v *= 0x27D4EB2Du; return v ^ v >> 15; }

/* ---- letters: MM6's text tiles (file $21010) */
static const uint8_t *glyph(char c)
{
    static const char k_mark[] = ".- ?!  ':,";            /* from $25 */
    size_t n = 0;
    const uint8_t *prg = cyc_mod_prg_data(&n);
    int t = 0;
    if (c >= '0' && c <= '9') t = 0x01 + c - '0';
    else if (c >= 'A' && c <= 'Z') t = 0x0B + c - 'A';
    else if (c > ' ') { const char *m = strchr(k_mark, c); t = m ? 0x25 + (int)(m - k_mark) : 0; }
    return t && prg && n > 0x21000u + 0x400u ? prg + 0x21000u + (unsigned)t * 16u : NULL;
}
/* s as mm6_tr gives it (mm6_lang.c); a Japanese letter's voicing mark lies in the lines above it */
static void letters(const char *s, int x, int y, int size, const uint8_t ramp[8], int outline)
{
    for (int pass = outline ? 0 : 1; pass < 2; ++pass) {
        const char *next = s;
        for (int i = 0;; ++i) {
            uint8_t kana[8], mark[8];
            const int c = mm6_lang_dots(&next, kana, mark);
            if (!c) break;
            const uint8_t *g = c < 128 ? glyph((char)c) : NULL;
            for (int v = -2; v < 8; ++v) {
                const int bits = (c > 127 ? v >= 0 ? kana[v] : 0 : g && v >= 0 ? g[v] | g[8 + v] : 0) | (v < 1 ? mark[v + 7] : 0);
                for (int u = 0; u < 8; ++u) {
                    if (!(bits << u & 0x80)) continue;
                    const int px = x + (8 * i + u) * size, py = y + v * size;
                    if (pass) rect(px, py, px + size, py + size, ramp[v < 0 ? 0 : v]);
                    else rect(px - 1, py - 1, px + size + 1, py + size + (size > 1 ? 2 : 1), 0x0F);
                }
            }
        }
    }
}
static int wide(const char *s) { return 8 * mm6_lang_cells(mm6_tr(s), 0); }
static void text(const char *s, int x, int y, uint8_t c) { const uint8_t r[8] = {c, c, c, c, c, c, c, c}; letters(mm6_tr(s), x, y, 1, r, 0); }
static void centred(const char *s, int x, int y, uint8_t c) { text(s, x - wide(s) / 2, y, c); }
static void box(int x0, int y0, int x1, int y1, uint8_t light, uint8_t dark)
{
    rect(x0, y0, x1, y1, 0x0F);
    rect(x0 + 1, y0 + 1, x1 - 1, y1 - 1, light);
    rect(x0 + 2, y0 + 2, x1 - 1, y1 - 1, dark);
    rect(x0 + 3, y0 + 3, x1 - 3, y1 - 3, 0x0F);
}
static void cursor(int x, int y, int t)                   /* pointing right */
{
    static const uint8_t k[7] = {0x40, 0x60, 0x70, 0x78, 0x70, 0x60, 0x40};
    x += t >> 4 & 1;
    for (int r = 0; r < 7; ++r) for (int u = 0; u < 8; ++u) if (k[r] >> (7 - u) & 1) dot(x + u, y + r, 0x28);
}
#pragma GCC diagnostic pop

/* [SL] [MM7] MM7's page: Rockman 7 FC's own stage select (its image/select.bmp; rm7fc.exe's TSelCursor $4D4550-$4D5608). The picture is
 * 256 x 224, its first line our first: its blocks of 16 px lie on ours, the two rows it lacks at the bottom are its wall again. Outside the
 * portraits it has four colours, one palette. The portraits and the W in the centre have more than NES tiles can: mm6_select.c's fit of them.
 * PRESS START makes room for MEGA MAN 7, in its letters (text.bmp). The cursor: 10 frames pale, 10 none, 10 red, where the frame is thickest.
 * Choosing (its sound start, 60 frames): then its boss screen comes over it, mm6_intro7.c. */
#include "mm6_sellook.h"
#include "mm6_lang.h"
#include "mm6_music7.h"
#include "mm6_rm7fc.h"
#include "mm6_select.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { PIC_W = 256, PIC_H = 224, T_CURSOR = 0xD0, T_ARROW = 0xCE, STILL = 60 };
static uint8_t code(uint8_t c) { return c == 255 ? 255 : c & 63; }

/* a letter of text.bmp over dot: 1 white, 2 light blue, 3 blue, 0 black, as our palette 0 has them */
static int glyph_at(char c)
{
    return c >= 'A' && c <= 'O' ? 65 + c - 'A' : c >= 'P' && c <= 'Z' ? 80 + c - 'P' : c >= '0' && c <= '9' ? 128 + c - '0' : c == '\'' ? 92 : c == '!' ? 196 : -1;
}
static uint8_t dot_of(uint8_t c) { return c == 48 ? 1 : c == 33 ? 2 : c == 17 ? 3 : 0; }
static void kana(uint8_t (*dot)[256], int x, int y, const char *s)   /* the Japanese letters of s (mm6_lang.c), the dots above; black to their left and below, as text.bmp's,
                                                                       * but only in their own cells: there are 256 tiles for all of it */
{
    for (int white = 0; white < 2; ++white) {
        const char *c = s;
        for (int at = x; *c; at += 8) {
            uint8_t b[16];
            if (!(*c & 0x80)) { ++c; continue; }              /* (its cell stays) */
            (void)mm6_lang_dots(&c, b + 8, b);
            for (int k = 0; k < 128; ++k) {
                if (!(b[k / 8] << k % 8 & 0x80)) continue;
                for (int i = white ? 3 : 0; i < (white ? 4 : 3); ++i) {
                    const int px = at + k % 8 - (i == 0 || i == 2), py = y - 8 + k / 8 + (i == 1 || i == 2);
                    if (px >= at && py < y + 8 && px >= 0 && px < 256 && py >= 0) dot[py][px] = (uint8_t)white;
                }
            }
        }
    }
}
void mm6_sellook7_text(uint8_t (*dot)[256], int x, int y, const char *s)
{
    int w, h;
    const uint8_t *f = mm6_rm7_sheet("text", &w, &h);
    if (!f || w != 128) return;
    while (*s == ' ') { ++s; x += 8; }
    s = mm6_tr(s);
    kana(dot, x, y, s);
    for (; *s; x += 8) {
        if (*s & 0x80) { uint8_t b[16]; (void)mm6_lang_dots(&s, b + 8, b); continue; }   /* (kana) */
        const int g = glyph_at(*s++);
        for (int r = 0; r < 8 && g >= 0; ++r)
            for (int c = 0; c < 8; ++c) {
                const int at = (g / 16 * 8 + r) * w + g % 16 * 8 + c;
                if (at < w * h && f[at] != 255 && x + c >= 0 && x + c < 256 && y + r < 240) dot[y + r][x + c] = dot_of(code(f[at]));
            }
    }
}
/* in Japanese the names are too, as on the NES games' pages: the English ones are part of the picture */
static void names_ja(uint8_t (*dot)[256])
{
    static const char *const k_name[9] = {"SPRING", "FREEZE", "SLASH", "CLOUD", NULL, "JUNK", "TURBO", "BURST", "SHADE"};
    const char *const man = mm6_tr("MAN");
    for (int c = 0; c < 9; ++c) {
        if (!k_name[c]) continue;
        const int x = 48 + 80 * (c % 3), y = 72 + 64 * (c / 3);
        mm6_sellook7_text(dot, x - 24, y, mm6_robot(k_name[c]));
        mm6_sellook7_text(dot, x + 24 - 8 * mm6_lang_cells(man, 0), y + 8, "MAN");
    }
}
/* The picture without its title, the portraits and the W black; 0: it is not there */
int mm6_sellook7_wall(uint8_t (*dot)[256])
{
    int w, h;
    const uint8_t *f = mm6_rm7_sheet("select", &w, &h);
    if (!f || w != PIC_W || h != PIC_H) return 0;
    const int ja = mm6_lang() == MM6_LANG_JAPANESE;
    for (int y = 0; y < 240; ++y)
        for (int x = 0; x < 256; ++x) {
            const int face = x % 80 >= 32 && x % 80 < 64 && y % 64 >= 32 && x < 240 && y < PIC_H, title = y >= 16 && y < 24 && x >= 80 && x < 184;
            /* (the wall: two blocks in turn, the first two of the picture) */
            const int from = title || y >= PIC_H || (ja && y >= 72 && y < 216 && (y & 63) >= 8 && (y & 63) < 24) ? (y & 15) * w + ((x / 16 + y / 16) & 1) * 16 + (x & 15) : y * w + x;
            dot[y][x] = face ? 0 : dot_of(code(f[from]));
        }
    if (ja) names_ja(dot);
    return 1;
}
static int add_tile(uint8_t *chr, int *n, const uint8_t t[16])
{
    for (int i = 0; i < *n; ++i) if (!memcmp(chr + 16 * i, t, 16)) return i;
    if (*n >= 256) { if (getenv("MM6_SELLOOK_DEBUG")) fprintf(stderr, "[sellook7] no room for a tile\n"); return 0; }
    memcpy(chr + 16 * *n, t, 16);
    return (*n)++;
}
static int build(SelPic *p, const SelState *s)
{
    static uint8_t dot[240][256];
    int n = 1, w, h;
    if (!mm6_sellook7_wall(dot)) return 0;
    mm6_sellook7_text(dot, 128 - 4 * mm6_lang_cells(mm6_tr("MEGA MAN 7"), 0), 16, "MEGA MAN 7");
    uint8_t attr[64] = {0};
    for (int r = 0; r < 30; ++r)
        for (int c = 0; c < 32; ++c) {
            uint8_t t[16] = {0};
            const int fr = (r & 7) - 4, fc = c % 10 - 4, cell = r / 8 * 3 + c / 10;
            if (fr >= 0 && fc >= 0 && fc < 4 && c < 30 && r < 28) {
                if (!(s->beaten >> cell & 1)) {
                    const int pal = mm6_select_fit7(cell, fr * 4 + fc, t);
                    if (pal > 0) attr[r / 4 * 8 + c / 4] |= (uint8_t)(pal << ((r & 2) * 2 + (c & 2)));   /* (four tiles say the same) */
                }
            } else
                for (int y = 0; y < 8; ++y)
                    for (int x = 0; x < 8; ++x) {
                        const int v = dot[r * 8 + y][c * 8 + x];
                        t[y] |= (uint8_t)((v & 1) << (7 - x)); t[8 + y] |= (uint8_t)((v >> 1) << (7 - x));
                    }
            p->nt[r * 32 + c] = (uint8_t)add_tile(p->chr, &n, t);
        }
    memcpy(p->nt + 0x3C0, attr, sizeof attr);
    if (getenv("MM6_SELLOOK_DEBUG")) fprintf(stderr, "[sellook7] %d tiles\n", n);
    p->ctrl = 0x08;                                        /* the wall at $0000, the sprites at $1000 */
    if (!mm6_select_fit7_colours(p->pal)) return 0;
    for (int i = 0; ; ++i) {
        uint8_t tile, pal, x, y;
        int cell;
        const uint8_t *pat = mm6_select_fit7_sprite(i, &cell, &tile, &pal, &x, &y);
        if (!pat) break;
        memcpy(p->chr + 0x1000 + tile * 16, pat, 16);
    }
    /* the cursor: a dash is 12 x 4 from (5, 2) of its picture's 48 x 48: two tiles, pale (colours 2 and 3 of palette 2) and red (2, 3 of 1) */
    const uint8_t *f = mm6_rm7_sheet("sel_cursor", &w, &h);
    if (!f || w != 144 || h != 48) return 0;
    for (int k = 0; k < 2; ++k)
        for (int half = 0; half < 2; ++half)
            for (int y = 0; y < 8; ++y)
                for (int x = 0; x < 8; ++x) {
                    const uint8_t c = code(f[y * w + 96 * k + 4 + 8 * half + x]);
                    const int v = c == 255 ? 0 : c == 0x37 ? (k ? 2 : 3) : (k ? 3 : 2);
                    p->chr[0x1000 + (T_CURSOR + 2 * k + half) * 16 + y] |= (uint8_t)((v & 1) << (7 - x));
                    p->chr[0x1008 + (T_CURSOR + 2 * k + half) * 16 + y] |= (uint8_t)((v >> 1) << (7 - x));
                }
    p->arrow_tile = T_ARROW; p->arrow_attr = 2; p->arrow_fg = 2; p->arrow_shadow = 1;
    p->black = 0; p->blank = 0;
    p->icon_x = 112; p->icon_y = 96;
    return 1;
}
static int put(uint8_t *oam, int n, int y, int t, int a, int x)
{
    if (n >= 62) return n;
    oam[4 * n] = (uint8_t)(y - 1); oam[4 * n + 1] = (uint8_t)t; oam[4 * n + 2] = (uint8_t)a; oam[4 * n + 3] = (uint8_t)x;
    return n + 1;
}
static int cursor(int n, uint8_t *oam, int cell, uint32_t t)
{
    const int look = (int)(t / 10 % 3), x0 = 24 + cell % 3 * 80, y0 = 24 + cell / 3 * 64;
    if (cell < 0 || look == 1) return n;
    for (int k = 0; k < 8; ++k)
        n = put(oam, n, y0 + (k & 4 ? 40 : 0), T_CURSOR + look + (k & 1), look ? 1 : 2, x0 + 4 + (k & 2 ? 26 : 0) + (k & 1) * 8);
    return n;
}
static int faces(int n, uint8_t *oam, const SelState *s)
{
    for (int i = 0; ; ++i) {
        uint8_t tile, pal, x, y;
        int cell;
        if (!mm6_select_fit7_sprite(i, &cell, &tile, &pal, &x, &y)) return n;
        if (!(s->beaten >> cell & 1)) n = put(oam, n, y, tile, pal, x);
    }
}
static int sprites(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, uint8_t *pal)
{
    (void)p; (void)pal;
    return faces(cursor(0, oam, cell, t), oam, s);
}
static int choose(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, int *n, uint8_t *pal)
{
    (void)p; (void)pal; (void)cell;
    if (!t && mm6_music7_song() == M7_select) mm6_music7_stop();
    *n = faces(0, oam, s);                                   /* (the cursor is gone) */
    return t < STILL;
}
const SelLook mm6_sellook7 = {build, sprites, choose, SE7_select + 1, SE7_start + 1, 0};

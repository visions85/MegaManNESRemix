/* [MM7] The screen before a boss stage, as Rockman 7 FC has it: its stage select goes on (rm7fc.exe TSelCursor $4D4C7A, $4D5608).
 * 60 frames after the choice (mm6_sellook7.c; t 0 here, after MM6's fade): the portraits are black, its song "start"; a band
 * (sel_start1.bmp, 256 x 64) comes in from the right, 8 px a frame; then the boss from the left, 4 px a frame, up to x 160, with a
 * pose in its own time; at 84 the wall is gone, two fields of stars run by above and below the band ($4D42D8: 30 each, 9 to 26 px
 * long, 3 to 9 px a frame, in three colours); at 150 his name (bosstext.bmp), at 166 two lines about him; at 480 the fade out.
 * All of it is in the wall's four colours; the boss over the band has two sprite palettes, a blue $11 of his is the band's. */
#include "mm6_intro7.h"
#include "mm6_lang.h"
#include "mm6_rm7fc.h"
#include "mm6_sellook.h"
#include <string.h>

enum { T_STARS = 84, T_NAME = 150, T_TEXT = 166, T_END = 480, BAND_Y = 80, BAND_H = 64, LINES = 224, STEPS = 15, STARS = 30 };
static const struct {
    const char *sheet; uint8_t cell, w, h; int8_t dy;       /* his row in bosstext.bmp: his cell on the select; his cells in the sheet */
    uint8_t n, frame[STEPS], ticks[STEPS];                  /* the last one stays */
    uint8_t col[2][3], as[2];                               /* his two palettes (0 not used; a colour of both: fewer sprites); a colour drawn as another */
    const char *line[2];
} k_boss[] = {
    {"burstman", 7, 48, 48, -3, 5, {0, 1, 2, 3, 4}, {150, 6, 6, 3, 0}, {{0x0F, 0x27, 0x30}, {0}}, {0}, {"BOMB BOMBER", "    BOMBEST"}},
    {"springman", 0, 48, 48, -7, 15, {11, 4, 5, 4, 5, 4, 5, 4, 5, 6, 11, 2, 12, 13, 14}, {150, 3, 3, 3, 3, 3, 3, 2, 2, 30, 5, 5, 5, 5, 0},
     {{0x0F, 0x15, 0x30}, {0x34, 0x37, 0}}, {0}, {"BOYOYON", "   PARADISE"}},
    {"freezeman", 1, 48, 48, -7, 10, {7, 8, 7, 9, 10, 11, 12, 13, 14, 10}, {150, 10, 10, 4, 4, 4, 4, 4, 4, 0},
     {{0x0F, 0x21, 0x30}, {0x26, 0, 0}}, {0}, {"", "  DON'T SLIP!"}},
    {"slashman", 2, 64, 48, -7, 12, {4, 3, 2, 9, 8, 7, 6, 5, 6, 2, 3, 4}, {150, 5, 5, 5, 5, 5, 5, 5, 5, 30, 7, 0},
     {{0x0F, 0x1A, 0x30}, {0x26, 0x05, 0x37}}, {0}, {"JURASSIC", "     JUNGLE"}},
    {"cloudman", 3, 48, 48, 0, 4, {6, 7, 8, 9}, {150, 5, 5, 0}, {{0x0F, 0x27, 0x30}, {0x22, 0x37, 0x30}}, {0}, {"WATCH YOUR", "      STEP"}},
    {"junkman", 5, 64, 64, -3, 3, {1, 2, 3}, {150, 5, 0}, {{0x0F, 0x00, 0x30}, {0x37, 0, 0}}, {0}, {"FORGOTTEN", "     FACTORY"}},
    {"turboman", 6, 48, 48, -7, 10, {16, 18, 12, 0, 2, 3, 4, 5, 6, 7}, {150, 2, 2, 2, 15, 2, 2, 10, 2, 0},
     {{0x0F, 0x27, 0x30}, {0}}, {0x26, 0x27}, {"CHAMP OF", "  THE ROADS"}},
    {"shademan", 8, 48, 48, -7, 12, {0, 1, 2, 3, 4, 5, 4, 6, 7, 4, 1, 0}, {120, 10, 30, 5, 5, 15, 5, 10, 10, 60, 10, 0},
     {{0x0F, 0x13, 0x30}, {0x16, 0x37, 0}}, {0}, {"MYSTERY!", " THE HORROR"}},
};
enum { BOSSES = sizeof k_boss / sizeof *k_boss };

int mm6_intro7_end(void) { return T_END; }
/* Kept once it is so (the sheets stay loaded): the wide picture asks for every dot at its sides, and three sheets looked up by name each time
 * took 89 ms a frame, on the select page too after one of its stages (F9 report 20270101-160018-3d505f). */
int mm6_intro7_ready(int stage)
{
    static uint8_t is[BOSSES];
    int w, h;
    if (stage < 0 || stage >= BOSSES) return 0;
    if (is[stage]) return 1;
    return is[stage] = mm6_rm7_sheet("sel_start1", &w, &h) && w == 256 && h == BAND_H && mm6_rm7_sheet("bosstext", &w, &h) && w == 80 &&
           h >= 16 * (k_boss[stage].cell + 1) && mm6_rm7_sheet(k_boss[stage].sheet, &w, &h) && w >= k_boss[stage].w && h >= k_boss[stage].h;
}
static uint8_t dot_of(uint8_t c) { c &= 63; return c == 48 ? 1 : c == 33 ? 2 : c == 17 ? 3 : 0; }
/* All of it draws the 256 px from `left` on: 0 is the screen; the others are beside it, in the wide picture. */
static void stars(int t, int left, uint8_t (*dot)[256])
{
    uint32_t r = 0x2A7F31u;                                 /* (made up: the original's are other ones each time) */
    for (int k = 0; k < 2; ++k)
        for (int i = 0; i < STARS; ++i) {
            int x = i * 16 & 255, w, by;
            r = r * 1664525u + 1013904223u; w = 9 + (int)(r >> 16) % 18;
            r = r * 1664525u + 1013904223u; by = 3 + (int)(r >> 16) % 7;
            for (int n = 0; n <= t; ++n) { x -= by; if (x <= -w) x = 256; }
            const int y = k ? i * 8 % 100 + 150 : i * 5 % 70;
            for (int m = left ? -2 : 0; m <= (left ? 2 : 0); ++m)   /* (it comes back 256 + w further right: so do its likes beside) */
                for (int at = x + m * (256 + w) - left, c = at < 0 ? 0 : at; c < at + w && c < 256; ++c)
                    for (int j = y; j < y + 2 && j < LINES; ++j) dot[j][c] = i < 9 ? 3 : i < 18 ? 2 : 1;
        }
}
static int picture(int stage, int t, int left, uint8_t (*dot)[256])
{
    int w, h;
    if (t >= T_STARS) {
        memset(dot, 0, 240 * 256);
        stars(t - T_STARS, left, dot);
    } else {
        if (!mm6_sellook7_wall(dot)) return 0;
        if (!left) mm6_sellook7_text(dot, 128 - 4 * mm6_lang_cells(mm6_tr("MEGA MAN 7"), 0), 16, "MEGA MAN 7");
        else for (int y = 0; y < 240; ++y) for (int x = 0; x < 256; ++x) dot[y][x] = dot[y & 15][((x >> 4) + (y >> 4) & 1) * 16 + (x & 15)];
    }
    const uint8_t *f = mm6_rm7_sheet("sel_start1", &w, &h);
    if (!f) return 0;
    const int band = 256 - 8 * (t + 1) - left;              /* (on the screen it stays at 0) */
    for (int y = 0; y < BAND_H; ++y)
        for (int x = band < 0 ? 0 : band; x < 256; ++x) dot[BAND_Y + y][x] = dot_of(f[y * 256 + (t < 32 ? x - band & 255 : x)]);
    if (left) return 1;
    f = mm6_rm7_sheet("bosstext", &w, &h);
    if (!f) return 0;
    if (t >= T_NAME)
        for (int y = 0; y < 16; ++y) for (int x = 0; x < 80; ++x) {
            const uint8_t c = f[(k_boss[stage].cell * 16 + y) * w + x];
            if (c != 255) dot[90 + y][32 + x] = dot_of(c);
        }
    for (int i = 0; i < 2 && t >= T_TEXT; ++i) mm6_sellook7_text(dot, 32, 116 + 10 * i, k_boss[stage].line[i]);
    return 1;
}
int mm6_intro7_picture(int stage, int t, uint8_t (*dot)[256]) { return picture(stage, t, 0, dot); }
/* his picture at t: its corner on the screen, and whether it is turned round (the sheets look right; Turbo Man comes in backwards, $4D5118) */
typedef struct { const uint8_t *f; int x, y, w, h, stride, turn; } Boss7;
static int boss_at(int stage, int t, Boss7 *b)
{
    int w, h, step = 0, left = t;
    const uint8_t *f = mm6_rm7_sheet(k_boss[stage].sheet, &w, &h);
    b->w = k_boss[stage].w; b->h = k_boss[stage].h; b->stride = w;
    if (!f || t < 32) return 0;
    while (step + 1 < k_boss[stage].n && left >= k_boss[stage].ticks[step]) left -= k_boss[stage].ticks[step++];
    const int pic = k_boss[stage].frame[step], across = w / b->w;
    if ((pic / across + 1) * b->h > h) return 0;
    b->x = 4 * (t - 31) < 160 + b->w ? 4 * (t - 31) - b->w : 160; b->y = BAND_Y + BAND_H - b->h - 8 + k_boss[stage].dy;
    b->turn = stage != 6 || t >= 145;
    b->f = f + pic / across * b->h * w + pic % across * b->w;
    return 1;
}
/* its colour there; -1 nothing. Then which of a palette it is, 1-3; 0 none, as the band's blue (colour 0 is a grey only as Junk Man's second) */
static int boss_colour(int stage, const Boss7 *b, int x, int y)
{
    uint8_t c = b->f[y * b->stride + (b->turn ? b->w - 1 - x : x)];
    if (c == 255) return -1;
    c &= 63;
    return (c & 15) == 13 ? 0x0F : c == 0x20 ? 0x30 : c == k_boss[stage].as[0] && c ? k_boss[stage].as[1] : c;
}
static int in_palette(int stage, int c, int p)
{
    for (int i = 0; i < 3; ++i) if (k_boss[stage].col[p][i] == c && (c || (!p && i == 1))) return i + 1;
    return 0;
}
/* 1-3 of his first palette, 5-7 of his second */
static int boss_dot(int stage, const Boss7 *b, int x, int y)
{
    const int c = boss_colour(stage, b, x, y), i = in_palette(stage, c, 0), j = i ? 0 : in_palette(stage, c, 1);
    return i ? i : j ? 4 + j : 0;
}
void mm6_intro7_colours(int stage, uint8_t pal[8])
{
    for (int i = 0; i < 8; ++i) pal[i] = i & 3 ? k_boss[stage].col[i >> 2][(i & 3) - 1] : 0x0F;
}
/* Eight lines of him as sprites: the second palette's first, with what they can show of the colours both have, then the first's; each palette's
 * from the left or from the right (two bits of `from`), from the first column that is on the screen on. -> how many; more than 8 would flicker. */
typedef struct { int8_t x; uint8_t p, bits[16]; } Piece7;
static int row7(int stage, const Boss7 *b, int ty, int from, Piece7 out[16])
{
    uint8_t done[64] = {0};                                 /* a column's lines */
    const int first = b->x < 0 ? -b->x : 0;
    int n = 0;
    for (int p = 1; p >= 0; --p)
        for (int i = 0; i < b->w - first && n < 16; ++i) {
            const int x = from >> p & 1 ? b->w - 1 - i : first + i;
            int any = 0;
            for (int y = 0; y < 8; ++y) { const int v = boss_dot(stage, b, x, ty + y); any |= v && v >> 2 == p && !(done[x] >> y & 1); }
            if (!any) continue;
            Piece7 *q = &out[n++];
            memset(q, 0, sizeof *q); q->x = (int8_t)(from >> p & 1 && x - 7 > first ? x - 7 : from >> p & 1 ? first : x); q->p = (uint8_t)p;
            for (int k = 0; k < 8; ++k)
                for (int y = 0, at = q->x + k; at < b->w && y < 8; ++y) {
                    const int v = done[at] >> y & 1 ? 0 : in_palette(stage, boss_colour(stage, b, at, ty + y), p);
                    if (!v) continue;
                    done[at] |= (uint8_t)(1 << y);
                    q->bits[y] |= (uint8_t)((v & 1) << (7 - k)); q->bits[8 + y] |= (uint8_t)((v >> 1) << (7 - k));
                }
            i += 7;
        }
    return n;
}
int mm6_intro7_boss(int stage, int t, int first, uint8_t (*oam)[4], uint8_t (*pattern)[16], int most)
{
    int n = 0;
    Boss7 b;
    if (!boss_at(stage, t, &b)) return 0;
    for (int ty = 0; ty < b.h; ty += 8) {
        Piece7 q[16];
        int best = 0, least = 99;
        for (int from = 0; from < 4; ++from) { const int m = row7(stage, &b, ty, from, q); if (m < least) { least = m; best = from; } }
        const int m = row7(stage, &b, ty, best, q);
        for (int i = 0; i < m && n < most; ++i) {
            oam[n][0] = (uint8_t)(b.y + ty - 1); oam[n][1] = (uint8_t)(first + n); oam[n][2] = q[i].p; oam[n][3] = (uint8_t)(b.x + q[i].x);
            memcpy(pattern[n++], q[i].bits, 16);
        }
    }
    return n;
}
int mm6_intro7_pose(int stage, int tick, void (*dot)(int x, int y, uint8_t color))
{
    int w, h, step = 0;
    if (stage < 0 || stage >= BOSSES) return 0;
    const uint8_t *f = mm6_rm7_sheet(k_boss[stage].sheet, &w, &h);
    if (!f) return 0;
    if (tick > 0) for (step = 1; step + 1 < k_boss[stage].n && tick >= k_boss[stage].ticks[step]; ++step) tick -= k_boss[stage].ticks[step];   /* (the first: his walk in) */
    Boss7 b = {.w = k_boss[stage].w, .h = k_boss[stage].h, .stride = w, .turn = 1};
    const int pic = k_boss[stage].frame[step], across = w / b.w;
    if (!across || (pic / across + 1) * b.h > h) return 0;
    b.f = f + pic / across * b.h * w + pic % across * b.w;
    for (int y = 0; y < b.h; ++y) for (int x = 0; x < b.w; ++x) {
        const int c = boss_colour(stage, &b, x, y);
        if (c >= 0) dot(x, y, (uint8_t)c);
    }
    return 1;
}
int mm6_intro7_beside(int stage, int t, int x, int y)
{
    static uint8_t side[5][240][256];                       /* from -512, -256, 256, 512 and 0 on */
    static int of[5] = {-1, -1, -1, -1, -1};
    const int k = x < 0 ? (x >= -256 ? 1 : 0) : x < 8 ? 4 : x < 512 ? 2 : 3, left = k < 2 ? 256 * k - 512 : k < 4 ? 256 * (k - 1) : 0;
    if (x < -512 || x >= 768 || (x >= 8 && x < 256) || y < 0 || y >= 240) return 0;
    if (of[k] != t) {
        if (!picture(stage, t, left, side[k])) return 0;
        of[k] = t;
        Boss7 b;
        const int on = (k == 1 || k == 4) && boss_at(stage, t - 1, &b);   /* he comes in from there, as far as the band is; sprites show a frame later */
        for (int j = 0; on && j < b.h; ++j)
            for (int i = 0; i < b.w; ++i) {
                const int v = boss_dot(stage, &b, i, j), at = b.x + i;
                if (v && at < (k == 4 ? 8 : 0) && at >= left && at >= 256 - 8 * (t + 1)) side[k][b.y + j][at - left] = (uint8_t)(16 + v);
            }
    }
    return side[k][y][x - left];
}

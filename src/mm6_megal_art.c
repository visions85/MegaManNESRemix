/* [MG] The pictures of WILY'S MEGALOPOLIS (mm6_megal.c): a city of 49 towers under one great skull, a tower for each castle stage, in its
 * game's colours. A stage that was won is a burning stump. All of it is drawn here, in NES colours, from what it is given alone; the
 * letters are MM6's own (the player's cartridge). It paints the whole width: outside MM6's 256 pixels the city goes on, dark. */
#include "mm6_megal.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

enum { N = MM6_MEGAL_STAGES, STREET = 150 };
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
static void letters(const char *s, int x, int y, int size, const uint8_t ramp[8], int outline)
{
    for (int pass = outline ? 0 : 1; pass < 2; ++pass)
        for (int i = 0; s[i]; ++i) {
            const uint8_t *g = glyph(s[i]);
            for (int b = 0; g && b < 64; ++b) {
                const int u = b & 7, v = b >> 3;
                if (!((g[v] | g[8 + v]) >> (7 - u) & 1)) continue;
                const int px = x + (8 * i + u) * size, py = y + v * size;
                if (pass) rect(px, py, px + size, py + size, ramp[v]);
                else rect(px - 1, py - 1, px + size + 1, py + size + (size > 1 ? 2 : 1), 0x0F);
            }
        }
}
static void text(const char *s, int x, int y, uint8_t c) { const uint8_t r[8] = {c, c, c, c, c, c, c, c}; letters(s, x, y, 1, r, 0); }
static void centred(const char *s, int x, int y, uint8_t c) { text(s, x - 4 * (int)strlen(s), y, c); }
static void title(int dawn)
{
    static const uint8_t fire[8] = {0x38, 0x38, 0x28, 0x28, 0x27, 0x17, 0x16, 0x16}, gold[8] = {0x30, 0x30, 0x38, 0x38, 0x28, 0x28, 0x27, 0x27}, ice[8] = {0x30, 0x30, 0x31, 0x31, 0x21, 0x21, 0x11, 0x11};
    letters("WILY'S", 128 - 24, 8, 1, ice, 1);
    letters("MEGALOPOLIS", 128 - 88, 19, 2, dawn ? gold : fire, 1);
}
static void clock_text(uint32_t s, char out[16]) { snprintf(out, 16, "%u:%02u:%02u", (unsigned)(s / 3600), (unsigned)(s / 60 % 60), (unsigned)(s % 60)); }

/* ---- the sky */
static void sky(int t, int dawn)
{
    static const uint8_t day[9] = {0x01, 0x02, 0x12, 0x13, 0x14, 0x25, 0x26, 0x27, 0x37};
    for (int y = 0; y < STREET; ++y) {
        if (!dawn) { rect(-OX, y, OW - OX, y + 1, 0x0F); continue; }
        const int at = y * 8 * 4 / STREET, band = at / 4, d = at % 4;                /* bands, dithered into each other */
        const uint32_t a = nes(day[band]), b = nes(day[band + 1]);
        static const uint8_t bayer[4] = {0, 2, 3, 1};
        for (int x = 0; x < OW; ++x) O[y * OW + x] = bayer[(x & 1) | (y & 1) << 1] < d ? b : a;
    }
    rect(-OX, STREET, OW - OX, 240, 0x0F);
    if (dawn) {                                                                       /* the sun behind what was the skull */
        for (int v = -26; v <= 26; ++v) for (int u = -26; u <= 26; ++u) if (u * u + v * v <= 26 * 26) dot(128 + u, 112 + v, u * u + v * v > 22 * 22 ? 0x38 : 0x30);
        return;
    }
    for (unsigned i = 0; i < 170; ++i) {
        const unsigned h = mix(i + 1);
        const int x = (int)(h % 900) - 322, y = (int)(h >> 12) % 128;
        if (((unsigned)t / 8 + i) % 29) dot(x, y, i % 7 == 0 ? 0x30 : i % 3 ? 0x00 : 0x11);
    }
    for (int y = 118; y < STREET; ++y)                                                /* the city's own light on the haze */
        for (int x = -OX; x < OW - OX; ++x) if (((x * 7 + y * 13) & 15) < (y - 116) / 4 && ((x + y) & 1)) dot(x, y, y > 138 ? 0x02 : 0x01);
}
static void lights(int t)                                                             /* searchlights, every other dot */
{
    static const struct { int x; double at, swing, speed; uint8_t c; } k[4] = {{34, -0.25, 0.42, 0.0105, 0x01}, {222, 0.25, 0.42, 0.0088, 0x01}, {-96, 0.2, 0.4, 0.0093, 0x01}, {352, -0.2, 0.4, 0.0101, 0x01}};
    for (int i = 0; i < 4; ++i) {
        const double a = k[i].at + sin(t * k[i].speed * 2 + i * 2) * k[i].swing;
        for (int d = 0; d < 170; ++d) {
            const int y = STREET - 24 - d;
            const double m = k[i].x + a * d;
            const int w = 2 + d / 14;
            if (y < 0) break;
            for (int x = (int)m - w; x <= (int)m + w; ++x) if ((x + y) & 1) dot(x, y, k[i].c);
        }
    }
}

/* ---- the skull: over the city, its eyes following nothing */
static int in(double u, double v, double rx, double ry) { return u * u / (rx * rx) + v * v / (ry * ry) <= 1; }
static void skull(int t, int cx, int cy, int dead)
{
    const int pulse = dead ? 0 : (int)(sin(t * 0.06) * 1.6 + 1.6);                    /* 0-3 */
    static const uint8_t glow[4] = {0x06, 0x16, 0x26, 0x36};
    for (int v = -42; v <= 48; ++v)
        for (int u = -50; u <= 50; ++u) {
            const int a = u < 0 ? -u : u;
            uint8_t c = 0x00;
            const int crown = in(u, v, 46, 40) && v < 14, cheek = v >= 6 && v < 24 && a < 40 - (v - 6) / 2, jaw = v >= 20 && v < 46 && a < 27 - (v > 38 ? (v - 38) : 0);
            const int horn = v < -14 && v > -42 && a > 28 + (-14 - v) / 3 && a < 40 + (-14 - v) / 4 - (v < -34 ? (-34 - v) : 0);
            if (!crown && !cheek && !jaw && !horn) continue;
            if (!in(u + 3, v + 3, 44, 37) && crown) c = 0x10;                         /* lit from the lower left, where the city is */
            if (u > 20 + (v & 3) && ((u + v) & 1)) c = 0x0F;
            if (horn) c = a > 36 + (-14 - v) / 4 - 2 ? 0x10 : 0x00;
            if (in(a - 19, v - 1, 13, 11)) c = in(a - 19, v - 1, 11, 9) ? 0x0F : 0x2D;
            if (c == 0x0F && in(a - 19, v - 1, 11, 9) && !dead) {                     /* the eyes */
                const int q = (a - 18) * (a - 18) + (v - 2) * (v - 2);
                if (q <= 4) c = 0x38; else if (q <= 14) c = glow[pulse]; else if (q <= 34 && ((u + v) & 1)) c = 0x06;
            }
            if (v >= 11 && v < 21 && a <= (v - 9) / 2) c = 0x0F;                      /* the nose */
            if (v >= 28 && v < 42 && a < 24 && (a % 8 == 7 || v == 34)) c = 0x0F;     /* the teeth */
            if (v >= 24 && v < 28 && a < 25) c = ((u + v) & 1) ? 0x0F : 0x00;
            if (v < -16 && v > -33 && a < 14) {                                       /* W, as he signs everything */
                const int r = v + 32, k = a < 8 ? (r > 14 - a - 1 && r < 14 - a + 4) || (a < 2 && r > 6 && r < 14) : 0;
                const int leg = a >= 7 && a < 11 && r < 15;
                if (k || leg) c = dead ? 0x06 : pulse > 1 ? 0x26 : 0x16;
            }
            dot(cx + u, cy + v, c == 0x2D ? 0x10 : c);
        }
}

/* ---- the towers: 9 pixels wide, two streets of them */
typedef struct { uint8_t stages, dark, mid, light; const char *roof[8]; } Castle;
static const Castle k_castle[] = {                        /* in mm6_megal.c's order */
    {4, 0x01, 0x11, 0x21, {"....#....", "....#....", "...###...", "...#.#...", "#.#####.#", "###.#.###", "#########"}},
    {6, 0x0C, 0x1C, 0x2C, {"..#####..", ".#######.", ".#o.#.o#.", ".###.###.", "..#####..", "..#.#.#..", "#########"}},
    {6, 0x05, 0x15, 0x25, {"....#....", "....#....", "...###...", "...###...", "..#####..", "..#.#.#..", ".#######."}},
    {4, 0x08, 0x18, 0x28, {"....o....", "....#....", "...###...", "..#####..", ".#######.", "..#####..", "...###...", ".#######."}},
    {4, 0x08, 0x18, 0x28, {"#.......#", "#.#####.#", "#########", ".#o.#.o#.", ".###.###.", "..#.#.#..", ".#######."}},
    {4, 0x04, 0x14, 0x24, {"o.......o", "##.....##", "##.....##", "##..#..##", "##.###.##", "#########"}},
    {4, 0x04, 0x14, 0x24, {"#...#...#", "#...#...#", "#..###..#", "##.#.#.##", ".###.###.", "..#...#..", "#########"}},
    {4, 0x06, 0x16, 0x26, {"##.....##", ".##...##.", "..##.##..", "...###...", "..##.##..", ".##...##.", "##.....##", "#########"}},
    {4, 0x06, 0x16, 0x26, {"..#####..", "#########", "#.#o.o#.#", "..##.##..", "...###...", "...#.#...", "#########"}},
    {4, 0x0A, 0x1A, 0x2A, {"#.......#", "##..o..##", ".##.#.##.", "..#####..", "...###...", "....#....", "..#####.."}},
    {5, 0x03, 0x13, 0x23, {"....o....", "..#####..", ".#.....#.", ".#..#..#.", ".#.....#.", "..#####..", "....#....", ".#######."}}};
static const Castle *castle_of(int i) { int c = 0; while (i >= k_castle[c].stages) i -= k_castle[c++].stages; return &k_castle[c]; }
static int roof_rows(const Castle *c) { int n = 0; while (n < 8 && c->roof[n]) ++n; return n; }
static int tower_x(int i) { return 3 + i * 5; }           /* its left edge */
static int tower_back(int i) { return i & 1; }
static int tower_h(int i) { const unsigned h = mix((unsigned)i * 77u + 5u); return tower_back(i) ? 36 + (int)(h % 20) : 18 + (int)(h % 18); }
static void puff(int x, int y, int r, uint8_t rim, uint8_t core)
{
    for (int v = -r; v <= r; ++v) for (int u = -r; u <= r; ++u) {
        const int q = u * u + v * v;
        if (q <= r * r + r / 2) dot(x + u, y + v, q > (r - 2) * (r - 2) ? rim : core);
    }
}
static void stump(int i, int t, int dawn)
{
    const int x = tower_x(i), h = 8 + (int)(mix((unsigned)i + 900u) % 9) + 14 * tower_back(i);
    for (int u = 0; u < 9; ++u) {
        const int top = STREET - h + (int)(mix((unsigned)(i * 16 + u)) % 7);
        for (int y = top; y < STREET; ++y) dot(x + u, y, u == 0 ? 0x10 : u == 8 || (mix((unsigned)(i * 999 + y * 9 + u)) & 7) == 0 ? 0x0F : 0x00);
        if (!dawn && (mix((unsigned)(i * 31 + u + t / 7 * 5)) & 7) < 3) { dot(x + u, top, 0x27); dot(x + u, top + 1, 0x16); }   /* embers */
    }
}
static void smoke(int i, int t)
{
    const int x = tower_x(i) + 4, y = STREET - 10 - 14 * tower_back(i);
    for (int k = 0; k < 4; ++k) {
        const int age = (t + k * 24 + i * 37) % 96;
        const int px = x + age / 9 + (int)lround(sin((age + i * 9) * 0.09) * 2), py = y - age / 2 - 4, r = age < 60 ? 2 + age / 24 : 4 - (age - 60) / 14;
        for (int v = -r; v <= r; ++v) for (int u = -r; u <= r; ++u) if (u * u + v * v <= r * r && (age < 40 || ((px + u + py + v) & 1))) dot(px + u, py + v, age < 14 ? 0x06 : 0x00);
    }
}
static void tower(int i, int t, int drop, int mark)      /* drop: sunk by so much */
{
    const Castle *c = castle_of(i);
    const int x = tower_x(i) + (drop > 0 ? (t & 2) - 1 : 0), rows = roof_rows(c), top = STREET - tower_h(i) + drop, back = tower_back(i);
    const int on = mark && (t >> 2 & 1);
    const uint8_t body = on ? c->mid : back ? 0x0F : c->dark, edge = on ? 0x30 : back ? c->dark : c->mid, roof = on ? 0x30 : back ? c->mid : c->light;
    if (mark) rect(x - 1, top - rows - 1, x + 10, STREET, 0x0F);
    for (int y = top; y < STREET; ++y)
        for (int u = 0; u < 9; ++u) {
            uint8_t k = u == 0 || u == 8 ? edge : body;
            if (u == 0 && !back && !on) k = c->light;
            if ((u & 1) == 0 && u > 0 && u < 8 && (y - top) % 5 > 1 && y < STREET - 4) {   /* windows, two dots high */
                const unsigned h = mix((unsigned)(i * 4099 + (y - top) / 5 * 17 + u));
                if (h % 5 < 2 && (h >> 8) % 97 != (unsigned)(t / 16) % 97) k = on ? 0x38 : (h >> 5 & 3) == 0 ? 0x30 : (h >> 5 & 3) == 1 ? c->light : 0x28;
            }
            dot(x + u, y, k);
        }
    for (int r = 0; r < rows; ++r)
        for (int u = 0; u < 9; ++u) {
            const char k = c->roof[r][u];
            const int y = top - rows + r;
            if (y >= STREET || k == '.') continue;
            dot(x + u, y, k == 'o' ? (t >> 4 & 1 ? 0x30 : 0x16) : roof);
        }
}
static void outskirts(void)                               /* past MM6's screen on both sides */
{
    for (int side = 0; side < 2; ++side)
        for (int i = 0; i < 40; ++i) {
            const unsigned h = mix((unsigned)(i + side * 100 + 3000));
            const int x = side ? 256 + i * 9 : -9 - i * 9, w = 9, y = STREET - 14 - (int)(h % 46);
            if (x > OW - OX || x < -OX - 9) break;
            rect(x, y, x + w, STREET, 0x0F);
            for (int v = y; v < STREET; ++v) dot(side ? x : x + w - 1, v, 0x01);
            rect(x, y, x + w, y + 1, 0x01);
            if (h & 0x100) rect(x + 4, y - 6, x + 5, y, 0x01);
            for (int k = 0; k < 12; ++k) { const unsigned q = mix(h + (unsigned)k); const int v = y + 3 + (int)(q >> 9) % 44; if (q % 3 == 0 && v < STREET - 2) dot(x + 2 + (int)(q >> 4) % 5, v, 0x11); }
        }
}
static void city(int t, const uint8_t down[N], int mark, int fall, int fall_t, int dawn)
{
    outskirts();
    for (int back = 1; back >= 0; --back) {
        for (int i = 0; i < N; ++i) {
            if (tower_back(i) != back || down[i] == 2) continue;
            if (i == fall && fall_t < MEGAL_FALL) {       /* the one just won comes down */
                const int f = fall_t < 8 ? 0 : (fall_t - 8) * (fall_t - 8) / 12;
                stump(i, t, dawn);
                if (f < tower_h(i)) tower(i, t, f + 1, 0);
            } else if (down[i]) stump(i, t, dawn);
            else tower(i, t, 0, i == mark);
        }
        rect(-OX, STREET - (back ? 1 : 0), OW - OX, STREET + 1, back ? 0x01 : 0x11);
    }
    int smokes = 0;
    for (int i = 0; i < N && !dawn; ++i) if (down[i] == 1 && i != fall && i % 3 == 0 && smokes < 9) { smoke(i, t); ++smokes; }
    if (fall >= 0 && fall_t < MEGAL_FALL + 10)
        for (int k = 0; k < 9; ++k) {
            const int b = fall_t - 4 - k * 5;
            if (b < 0 || b > 15) continue;
            const unsigned h = mix((unsigned)(k * 13 + fall));
            puff(tower_x(fall) + 4 + (int)(h % 25) - 12, STREET - 4 - (int)(h >> 8) % (tower_h(fall) - tower_h(fall) * k / 12), 2 + (b < 8 ? b : 15 - b) * 3 / 4, b & 2 ? 0x30 : 0x16, b & 2 ? 0x38 : 0x27);
        }
    if (mark >= 0) {                                      /* an arrow over it */
        const int x = tower_x(mark) + 4, y = STREET - tower_h(mark) - roof_rows(castle_of(mark)) - 5 - (t >> 3 & 1) * 2;
        for (int r = 0; r < 6; ++r) for (int u = -r - 1; u <= r + 1; ++u) dot(x + u, y - r, 0x0F);
        for (int r = 0; r < 5; ++r) for (int u = -r; u <= r; ++u) dot(x + u, y - r, r == 4 ? 0x30 : 0x28);
    }
}

/* ---- the boxes */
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
static const char *const k_mode[MEGAL_MODES] = {"NORMAL", "HARD", "EXPERT"};
static const uint8_t k_mode_color[MEGAL_MODES] = {0x2A, 0x27, 0x26};
static uint8_t game_light(int g) { static const uint8_t k[11] = {0x30, 0x21, 0x2C, 0x25, 0x28, 0x24, 0x26, 0x30, 0x30, 0x2A, 0x23}; return g >= 0 && g < 11 ? k[g] : 0x30; }

void mm6_megal_art_card(uint32_t *out, int width, int origin, const MegalCard *c)
{
    O = out; OW = width; OX = origin; LV = c->level;
    const int dawn = c->kind == MEGAL_DONE, t = c->t;
    char s[40], when[16];
    sky(t, dawn);
    if (!dawn) { lights(t); skull(t, 128, 80, 0); }
    city(t, c->down, c->mark, c->fall, t, dawn);
    title(dawn);
    box(12, 156, 244, 234, dawn ? 0x38 : 0x21, dawn ? 0x27 : 0x11);
    clock_text(c->time, when);
    if (dawn || c->kind == MEGAL_OVER) {
        centred(dawn ? "THE MEGALOPOLIS HAS FALLEN!" : "THE RUN IS OVER", 128, 163, dawn ? 0x38 : 0x26);
        text(k_mode[c->mode], 22, 178, k_mode_color[c->mode]);
        snprintf(s, sizeof s, "%d OF %d", c->at, c->total);
        text(s, 22, 190, 0x30);
        text(when, 22, 202, 0x10);
        if (c->mode == MEGAL_EXPERT) s[0] = 0;
        else if (c->overs) snprintf(s, sizeof s, "DEATHS %d  GAME OVERS %d", c->deaths, c->overs);
        else snprintf(s, sizeof s, "DEATHS %d", c->deaths);
        text(s, 22, 220, 0x10);
        if (c->record && (t >> 4 & 1)) text("NEW RECORD!", 136, 178, 0x28);
        else if (!c->record) {
            if (dawn) { clock_text(c->best_time, when); snprintf(s, sizeof s, "BEST %s", when); } else if (c->best) snprintf(s, sizeof s, "BEST %d", c->best); else s[0] = 0;
            text(s, 136, 178, 0x10);
        }
    } else {
        snprintf(s, sizeof s, "STAGE %d OF %d", c->at + 1, c->total);
        text(s, 22, 163, 0x30);
        text(k_mode[c->mode], 234 - 8 * (int)strlen(k_mode[c->mode]), 163, k_mode_color[c->mode]);
        if (c->mark >= 0) {
            snprintf(s, sizeof s, "MEGA MAN %d", c->game);
            text(s, 22, 180, game_light(c->game));
            text(c->name, 22, 192, 0x30);
        }
        if (c->kind == MEGAL_RETRY) text("GAME OVER", 22, 206, 0x26);
        if (c->mode == MEGAL_EXPERT) snprintf(s, sizeof s, "ONE LIFE   %s", when);
        else snprintf(s, sizeof s, "LIVES %d  DEATHS %d  %s", c->lives, c->deaths, when);
        text(s, 22, 220, 0x10);
    }
    if (c->ask) text("START OVER?", 136, 180, 0x26);
    for (int i = 0; i < c->options; ++i) {
        const int y = (c->ask || c->options < 3 ? 192 : 180) + 12 * i;
        text(c->option[i], 136, y, i == c->pick ? 0x30 : 0x00);
        if (i == c->pick) cursor(125, y, t);
    }
}

void mm6_megal_art_page(uint32_t *out, int width, int origin, const MegalPage *p)
{
    static const char *const rule[MEGAL_MODES] = {"A GAME OVER: THE STAGE AGAIN", "A GAME OVER ENDS THE RUN", "ONE LIFE FOR ALL OF IT"};
    O = out; OW = width; OX = origin; LV = p->level;
    char s[40];
    sky(p->t, 0);
    lights(p->t);
    skull(p->t, 128, 80, !p->open);
    city(p->t, p->down, -1, -1, 0, 0);
    title(0);
    for (int side = 0; side < 2; ++side)                  /* the page turns */
        for (int r = 0; r < 7; ++r) {
            const int w = r < 4 ? r + 1 : 7 - r, x = side ? 226 + (p->t >> 4 & 1) : 29 - (p->t >> 4 & 1);
            for (int u = 0; u < w; ++u) { dot(side ? x + u + 1 : x - u + 1, 25 + r, 0x0F); dot(side ? x + u : x - u, 24 + r, 0x30); }
        }
    if (!p->open) {
        box(12, 160, 244, 226, 0x10, 0x00);
        centred("THE GATES ARE SHUT", 128, 170, 0x10);
        centred("COMPLETE EVERY GAME", 128, 188, 0x30);
        snprintf(s, sizeof s, "%d OF %d", p->done, p->games);
        centred(s, 128, 204, 0x28);
        return;
    }
    for (int m = 0; m < MEGAL_MODES; ++m) {
        const int x = 8 + 80 * m, here = m == p->col;
        box(x, 156, x + 80, 214, here ? (p->t >> 3 & 1 ? 0x30 : k_mode_color[m]) : 0x10, here ? k_mode_color[m] : 0x00);
        centred(k_mode[m], x + 40, 164, here ? k_mode_color[m] : 0x10);
        if (p->m[m].run) snprintf(s, sizeof s, "%d OF %d", p->m[m].at, p->total); else snprintf(s, sizeof s, "NEW RUN");
        centred(s, x + 40, 178, here ? 0x30 : 0x10);
        if (p->m[m].best_time) {
            centred("CLEAR", x + 40, 190, 0x28);
            clock_text(p->m[m].best_time, s);
            centred(s, x + 40, 200, 0x28);
        } else if (p->m[m].best) { snprintf(s, sizeof s, "BEST %d", p->m[m].best); centred(s, x + 40, 194, 0x10); }
    }
    centred(rule[p->col], 128, 221, 0x30);
}

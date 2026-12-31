/* [EN] The ENDLESS page's picture (mm6_select.c): a loop without an end that runs through every game, a stretch of it in each one's
 * colour, and the games in two columns under it, each with the face of one of its bosses (user, 2026-12-28); inside the loop the chosen
 * game's bosses take turns. The faces are the boss selects' own, from the player's games. A game that is still shut is grey. All of it is drawn here, in NES colours; it paints the whole width. */
#include "mm6_endless_art.h"
#include "mm6_art.h"
#include <math.h>
#include <stdio.h>

typedef struct { uint8_t dark, mid, light; } Look;
static const Look k_look[11] = {{0x00, 0x10, 0x30}, {0x01, 0x11, 0x21}, {0x0C, 0x1C, 0x2C}, {0x05, 0x15, 0x25}, {0x08, 0x18, 0x28},
    {0x04, 0x14, 0x24}, {0x06, 0x16, 0x26}, {0x07, 0x17, 0x27}, {0x00, 0x10, 0x20}, {0x0A, 0x1A, 0x2A}, {0x03, 0x13, 0x23}};
static const Look k_shut = {0x0F, 0x00, 0x10};

/* ---- space, flying past */
static void stars(int t)
{
    rect(-OX, 0, OW - OX, 240, 0x0F);
    for (unsigned i = 0; i < 190; ++i) {
        const unsigned h = mix(i * 7 + 11), age = ((unsigned)t * (1 + (h >> 28 & 1)) + (h >> 8)) % 360;
        const double a = (h & 1023) * 6.2831853 / 1024, d = 10 + age * age / 360.0 * 0.9;
        const int x = 128 + (int)(cos(a) * d * 1.25), y = 56 + (int)(sin(a) * d);
        const uint8_t c = age < 90 ? 0x01 : age < 200 ? (i % 3 ? 0x00 : 0x11) : i % 4 ? 0x10 : 0x21;
        dot(x, y, c);
        if (age > 230) dot(x + (cos(a) > 0 ? -1 : 1), y, 0x00);
    }
}

/* ---- the loop: x = A cos u / (1 + sin^2 u), y = B sin u cos u / (1 + sin^2 u); it crosses itself at u = pi/2 and 3 pi/2 */
enum { CX = 128, CY = 58, LONG = 110, HIGH = 74, STEPS = 1440, THICK = 5 };
static void at(int s, double *x, double *y)
{
    const double u = s * 6.283185307 / STEPS, q = 1 + sin(u) * sin(u);
    *x = CX + LONG * cos(u) / q; *y = CY + HIGH * sin(u) * cos(u) / q;
}
static void strand(const EndlessPage *p, int from, int to, int games)
{
    for (int pass = 0; pass < 2; ++pass)                  /* its black edge first, so that it lies over what is there */
        for (int s = from; s < to; ++s) {
            double x, y, x2, y2;
            at(s, &x, &y); at(s + 1, &x2, &y2);
            const double l = hypot(x2 - x, y2 - y), nx = l > 0 ? -(y2 - y) / l : 0, ny = l > 0 ? (x2 - x) / l : 0;
            if (!pass) { for (int w = -2 * THICK - 4; w <= 2 * THICK + 4; ++w) dot((int)lround(x + nx * w / 2), (int)lround(y + ny * w / 2), 0x0F); continue; }
            const int run = ((s - p->t * 2) % STEPS + STEPS) % STEPS, i = run * games / STEPS, in = run * games % STEPS * 100 / STEPS;
            const EndlessRow *r = &p->row[i];
            const int all = p->row[p->at].game == 0 && p->row[p->at].open, lit = r->open && (i == p->at || all);
            const Look *k = r->open ? &k_look[r->game] : &k_shut;
            const int beat = lit && (p->t >> 3 & 1), dash = in % 25 < 5;                       /* the dashes run with it */
            for (int w = -2 * THICK; w <= 2 * THICK; ++w) {
                const double up = ny > 0 ? w : -w;       /* lit from above */
                uint8_t c = up < -THICK ? k->light : up < THICK ? k->mid : k->dark;
                if (lit) c = up < -THICK ? 0x30 : up < THICK ? (beat ? 0x30 : k->light) : k->mid;
                if (dash && up > -THICK && up < THICK) c = lit ? k->mid : k->dark;
                if (in < 2) c = 0x0F;
                dot((int)lround(x + nx * w / 2), (int)lround(y + ny * w / 2), c);
            }
        }
}
static void loop(const EndlessPage *p)
{
    int games = p->n;
    if (games > 1 && !p->row[games - 1].game) --games;
    if (games < 1) return;
    strand(p, STEPS / 4 + 60, STEPS * 5 / 4 - 60, games);
    strand(p, STEPS * 5 / 4 - 70, STEPS * 5 / 4 + 70, games);
    for (int k = 0; k < 9; ++k) {                         /* a spark that never arrives */
        double x, y;
        at(p->t * 7 - k * 9 + STEPS * 8, &x, &y);
        const int r = k == 0 ? 2 : k < 4 ? 1 : 0;
        for (int v = -r; v <= r; ++v) for (int u = -r; u <= r; ++u) if (u * u + v * v <= r * r + 1) dot((int)lround(x) + u, (int)lround(y) + v, k < 3 ? 0x30 : k < 6 ? 0x31 : 0x21);
    }
}

/* ---- the games */
/* a part of a portrait: w x h from (sx, sy); shut: in greys */
static void face(const uint8_t *f, int x, int y, int sx, int sy, int w, int h, int shut)
{
    for (int v = 0; v < h; ++v)
        for (int u = 0; u < w; ++u) {
            uint8_t c = f ? f[(sy + v) * 32 + sx + u] : 0x0F;
            if (shut && (c & 15) < 14) c = c >= 0x30 || c == 0x20 ? 0x10 : c >= 0x10 ? 0x00 : 0x0F;
            dot(x + u, y + v, c);
        }
}
static void frame(int x0, int y0, int x1, int y1, uint8_t c) { rect(x0, y0, x1, y0 + 1, c); rect(x0, y1 - 1, x1, y1, c); rect(x0, y0, x0 + 1, y1, c); rect(x1 - 1, y0, x1, y1, c); }
enum { ROW = 21, FACE_W = 28, FACE_H = 18 };
static void game_row(const EndlessRow *r, int x, int y, int here, int t)
{
    const Look *k = &k_look[r->game];
    char s[48];
    rect(x, y, x + 121, y + 20, here ? r->open ? k->dark : 0x00 : 0x0F);
    face(r->face, x + 1, y + 1, 2, r->game == 1 ? 4 : r->game == 10 ? 10 : 8, FACE_W, FACE_H, !r->open);
    if (here) frame(x, y, x + 121, y + 20, t >> 3 & 1 ? 0x30 : r->open ? k->light : 0x10);
    snprintf(s, sizeof s, "MEGA MAN %d", r->game);
    text(s, x + 32, y + 2, !r->open ? (here ? 0x30 : 0x00) : here ? 0x30 : k->light);
    if (r->open) snprintf(s, sizeof s, mm6_tr("BEST %u"), (unsigned)r->best); else snprintf(s, sizeof s, "LOCKED");
    text(s, x + 32, y + 11, !r->open ? (here ? 0x10 : 0x00) : here ? 0x38 : 0x10);
}
/* the two inside the loop: opened from the middle when they change */
static void waiting(const EndlessPage *p)
{
    const int shut = !p->row[p->at].open, h = p->fresh < 8 ? 2 + p->fresh * 4 : 32;
    for (int side = 0; side < 2; ++side)
        if (p->big[side]) face(p->big[side], side ? 174 : 50, CY - h / 2, 0, 16 - h / 2, 32, h, shut);
}
static void super_row(const EndlessRow *r, int y, int here, int t)
{
    static const uint8_t gold[8] = {0x30, 0x38, 0x38, 0x28, 0x28, 0x27, 0x27, 0x17}, grey[8] = {0x10, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00};
    char s[48];
    rect(8, y, 248, y + 21, 0x0F);
    frame(8, y, 248, y + 21, here ? (t >> 3 & 1 ? 0x30 : r->open ? 0x28 : 0x10) : r->open ? 0x17 : 0x00);
    if (here) frame(9, y + 1, 247, y + 20, r->open ? 0x27 : 0x00);
    letters(mm6_tr("SUPER ENDLESS"), 18, y + 7, 1, r->open ? gold : grey, 0);
    if (r->open) snprintf(s, sizeof s, mm6_tr("BEST %u"), (unsigned)r->best); else snprintf(s, sizeof s, "LOCKED");
    text(s, 238 - wide(s), y + 7, r->open ? here ? 0x30 : 0x10 : 0x00);
}
void mm6_endless_art_page(uint32_t *out, int width, int origin, const EndlessPage *p)
{
    static const uint8_t ice[8] = {0x30, 0x30, 0x31, 0x31, 0x21, 0x21, 0x11, 0x11};
    char s[120];
    O = out; OW = width; OX = origin; LV = p->level;
    stars(p->t);
    waiting(p);
    loop(p);
    letters(mm6_tr("ENDLESS"), 128 - wide("ENDLESS"), 7, 2, ice, 1);
    for (int side = 0; side < 2; ++side)                  /* the page turns */
        for (int r = 0; r < 7; ++r) {
            const int w = r < 4 ? r + 1 : 7 - r, x = side ? 200 + (p->t >> 4 & 1) : 55 - (p->t >> 4 & 1);
            for (int u = 0; u < w; ++u) dot(side ? x + u : x - u, 12 + r, 0x30);
        }
    for (int i = 0; i < p->n; ++i) {
        const EndlessRow *r = &p->row[i];
        if (!r->game) super_row(r, 197, i == p->at, p->t);
        else game_row(r, i < p->left ? 5 : 130, 91 + ROW * (i < p->left ? i : i - p->left), i == p->at, p->t);
    }
    const EndlessRow *r = &p->row[p->at];
    if (p->n < 1) return;
    if (r->open && r->last >= 0) snprintf(s, sizeof s, mm6_tr("LAST RUN %d"), (int)r->last);
    else if (r->open) snprintf(s, sizeof s, "%s", mm6_tr(r->game ? "ONE LIFE. HOW FAR?" : "EVERY GAME, ONE LIFE"));
    else if (r->game) snprintf(s, sizeof s, mm6_tr("COMPLETE MEGA MAN %d FIRST"), r->game);
    else snprintf(s, sizeof s, mm6_tr("PLAY EVERY GAME'S: %d OF %d"), r->done, r->of);
    centred(s, 128, 222, r->open ? 0x30 : 0x10);
}

/* [BASS] The weapon-get screens' big Mega Man, replaced by Bass while he plays. His pictures are read from the player's
 * MM10 files at run time: the character select's portrait (set $57) where the game shows a big figure (MM2, MM3, MM4,
 * MM6), his small sprites where it shows a small one (MM5, MM9). The firing demo draws him as in a stage (mm6_view.c).
 *
 * Each frame, after the look wrote its sprites, step() finds the figure among them, takes its sprites away and notes
 * where it stood; the compositor paints him there (one frame later, as the sprites would show). MM6's own big Mega Man
 * is background once he moves: painted over. Nothing here is game state: found again each frame. */
#include "mm6_wget.h"
#include "mm6_bass.h"
#include "mm6_zero.h"
#include "cyc_mod.h"
#include "cyc_render.h"
void mm6_view_overlay_wget(int on);          /* mm6_view.c */
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

enum { NONE, PORTRAIT, SMALL, HAIR };
typedef struct {
    uint8_t kind, cover, flash, pose, right, white;
    int16_t x, y;                          /* the portrait's top left; the small one's middle and feet */
    int16_t x0, x1, y0, y1;                /* it is cut to these */
    int16_t cx0, cx1, cy0, cy1;            /* cover: MM6's background figure */
    uint8_t pal[8];
    uint8_t zero;
} Show;
static Show s_next, s_show;
static int s_mid = 128, s_seen;            /* MM6's own: his middle; 2 standing, 1 he is background */

typedef struct { int n, x0, x1, y0, y1; } Box;
static Box find(int first, int last, int x0, int x1, int y0, int y1)
{
    Box b = {0, 255, 0, 255, 0};
    for (int i = first; i < last; ++i) {
        const int y = R(0x200 + 4 * i), x = R(0x203 + 4 * i);
        if (y >= 0xEF || x < x0 || x > x1 || y < y0 || y > y1) continue;
        ++b.n;
        if (x < b.x0) b.x0 = x;
        if (x > b.x1) b.x1 = x;
        if (y < b.y0) b.y0 = y;
        if (y > b.y1) b.y1 = y;
    }
    return b;
}
static void hide(int first, int last, const Box *b)
{
    for (int i = first; i < last; ++i) {
        const int y = R(0x200 + 4 * i), x = R(0x203 + 4 * i);
        if (y < 0xEF && x >= b->x0 && x <= b->x1 && y >= b->y0 && y <= b->y1) W(0x200 + 4 * i, 0xF8);
    }
}
static void cut(int x0, int x1, int y0, int y1) { s_next.x0 = (int16_t)x0; s_next.x1 = (int16_t)x1; s_next.y0 = (int16_t)y0; s_next.y1 = (int16_t)y1; }
enum { ZH = 102, ZM = 55 };                              /* [ZERO] his portrait's height; his middle in it */
enum { FIG7 = 28 };                                      /* Bass's picture in the place of MM7's */
static void at(int kind, int x, int y) { s_next.kind = (uint8_t)kind; s_next.x = (int16_t)x; s_next.y = (int16_t)y; }

void mm6_wget_bass_step(int game)          /* 0: no big figure now */
{
    s_show = s_next;
    memset(&s_next, 0, sizeof s_next);
    const int zero = mm6_zero_selected();                            /* [ZERO] PLAYER SELECT's portrait of him, and his small pictures */
    mm6_wget7_show(game == 7 && !mm6_bass_selected() && !zero);
    mm6_wget10_show(game == 10);                                     /* (it has a picture of him of its own) */
    if (!game) { s_mid = 128; s_seen = 0; if (s_show.kind) mm6_view_overlay_wget(1); else mm6_view_overlay_wget(0); return; }
    const int hair = mm6_hair_on() && game == 5;                     /* [HAIR] the only other small figure (MM9's look draws him itself) */
    if (game == 7 || game == 10) mm6_view_overlay_wget(1);
    if (!mm6_bass_selected() && !hair && !zero) return;
    s_next.zero = (uint8_t)zero;
    mm6_view_overlay_wget(1);
    const MM6Wget *w = mm6_wget_current();
    const uint8_t l = R(0x372), d = R(0x373);
    for (int i = 0; i < 8; ++i) s_next.pal[i] = R(0x370 + i);
    s_next.flash = (uint8_t)(l == w->light && d == w->dark && !(l == w->own_light && d == w->own_dark));
    Box b;
    switch (game) {
    case 2:
        b = find(0, 64, 0, 95, 40, 130);
        if (b.n < 20) return;
        hide(0, 64, &b);
        if (zero) at(PORTRAIT, 20, 130 - ZH); else at(PORTRAIT, 15, 38);
        cut(38, 92, 36, 130);
        return;
    case 3:
        b = find(0, 64, 0, 255, 56, 184);
        if (b.n < 20 || b.x1 - b.x0 < 32) return;                    /* (the beam stays) */
        hide(0, 64, &b);
        if (zero) at(PORTRAIT, (b.x0 + b.x1 + 8) / 2 - ZM + 8, 184 - ZH);   else at(PORTRAIT, (b.x0 + b.x1 + 8) / 2 - 38, 57);
        cut(0, 256, 56, 184);
        return;
    case 4:
        b = find(0, 64, 0, 255, 60, 150);
        if (b.n < 20) return;
        hide(0, 64, &b);
        if (zero) at(PORTRAIT, (b.x0 + b.x1 + 8) / 2 - ZM - 14, 144 - ZH); else at(PORTRAIT, (b.x0 + b.x1 + 8) / 2 - 62, 58);
        cut(0, 256, 40, 144);
        return;
    case 5: {
        b = find(0, 48, 104, 152, 84, 130);
        if (b.n < 5 || b.x1 - b.x0 < 8) return;
        int fx = 0;
        for (int i = 0; i < 48; ++i) if (R(0x200 + 4 * i) < 0xEF && (R(0x202 + 4 * i) & 0x40)) ++fx;
        s_next.right = fx >= b.n / 2;
        hide(0, 48, &b);
        at(hair ? HAIR : SMALL, 128, b.y1 + 9); cut(0, 256, 0, 240);
        return;
    }
    case 7: {                                                        /* MM7's is painted, not sprites */
        int x;
        if (!mm6_wget7_figure(&x)) return;
        at(PORTRAIT, x + FIG7, zero ? 200 - ZH : 62); cut(-1000, 256, 40, 200);   /* (not cut at x 0: a wide picture goes on there) */
        return;
    }
    case 9: {
        int y;
        const int p = mm6_wget9_pose(&y);
        if (p < 0) return;
        b = find(0, 64, 0, 255, 0, 238);
        hide(0, 64, &b);
        s_next.right = 1; s_next.pose = (uint8_t)p;
        at(SMALL, 128, y); cut(0, 256, 0, 240);
        return;
    }
    case 6: {                                                        /* standing: sprites; then background, glow and face sprites */
        if (R(0x3A0) == 4) { s_mid = 128; s_seen = 0; return; }      /* the demo */
        b = find(0, 64, 64, 255, 70, 162);
        if (b.n >= 20) { s_mid = (b.x0 + b.x1 + 8) / 2; s_seen = 2; }
        else if (b.n >= 3 && b.x1 - b.x0 <= 24 && b.y0 >= 80 && b.y1 <= 120) { s_mid = b.x0 + 7; s_seen = 1; }
        else if (!s_seen) return;                                    /* (MM6 did not write its sprites this frame: as before) */
        s_next.cover = s_seen == 1;
        if (s_seen == 1) { s_next.flash = 1; s_next.pal[2] = w->light; s_next.pal[3] = w->dark; }   /* (since the white flash) */
        hide(0, 64, &b);
        s_next.cx0 = (int16_t)(s_mid - 36); s_next.cx1 = (int16_t)(s_mid + 36); s_next.cy0 = 72; s_next.cy1 = 174;
        if (zero) at(PORTRAIT, s_mid - ZM, 176 - ZH); else at(PORTRAIT, s_mid - 56, 66);
        cut(0, 256, 64, 176);
        return;
    }
    default: return;
    }
}

static uint32_t shade(uint32_t c, uint32_t by)                       /* a weapon's colour at c's brightness */
{
    const unsigned r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255, m = r > g ? r > b ? r : b : g > b ? g : b;
    const unsigned k = 96 + m * 160 / 255;
    return 0xFF000000u | (by >> 16 & 255) * k / 256 << 16 | (by >> 8 & 255) * k / 256 << 8 | (by & 255) * k / 256;
}
static uint32_t tint(uint32_t c, int face)
{
    if (!s_show.flash) return c;
    const int r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255;
    const int hi = r > g ? r > b ? r : b : g > b ? g : b, lo = r < g ? r < b ? r : b : g < b ? g : b;
    if (hi < 24) return c;
    if (s_show.zero) return r > 110 && g < r / 2 && b < r / 2 ? shade(c, cyc_render_color_value(s_show.pal[3])) : b > 110 && r < b / 2 ? shade(c, cyc_render_color_value(s_show.pal[2])) : c;   /* his red, the gem's blue */
    if (hi - lo < 28) return hi > 160 ? c : shade(c * 1u | 0xFF000000u, cyc_render_color_value(s_show.pal[3]));   /* grey armour (not the white) */
    if (!face && r > 120 && r > b + 80 && g > 50 && r - g > 20) return shade(c, cyc_render_color_value(s_show.pal[2]));   /* orange */
    return c;
}
int mm6_wget_bass_paint(uint32_t *out, int width, int origin)
{
    if (!s_show.kind) return mm6_wget7_paint(out, width, origin) || mm6_wget10_paint(out, width, origin);
    if (!out) return 1;
    unsigned bright = 0;                                             /* the screen's fade: his palette's lightest colour */
    for (int i = 1; i < 8; ++i) {
        const uint32_t c = cyc_render_color_value(s_show.pal[i]);
        const unsigned m = (c >> 16 & 255) > (c >> 8 & 255) ? c >> 16 & 255 : c >> 8 & 255;
        if (i != 4 && m > bright) bright = m;
    }
    bright = bright >= 192 ? 256 : bright * 256 / 192;
#define DOT(px, py, c) do { const int X_ = (px), Y_ = (py); \
    if (X_ >= s_show.x0 && X_ < s_show.x1 && Y_ >= s_show.y0 && Y_ < s_show.y1 && (X_ >= 0 || s_show.x0 < 0) && X_ < 256 && Y_ >= 0 && Y_ < 240 && \
        origin + X_ >= 0 && origin + X_ < width) { const uint32_t c_ = (c); \
        out[Y_ * width + origin + X_] = 0xFF000000u | (c_ >> 16 & 255) * bright / 256 << 16 | (c_ >> 8 & 255) * bright / 256 << 8 | (c_ & 255) * bright / 256; } } while (0)
    if (s_show.cover) for (int y = s_show.cy0; y < s_show.cy1; ++y) {
        const int left = origin + s_show.cx0 - 1;
        if (left < 0 || left >= width) continue;
        const uint32_t bg = out[y * width + left];
        for (int x = s_show.cx0; x < s_show.cx1; ++x) if (origin + x >= 0 && origin + x < width && x >= 0 && x < 256) out[y * width + origin + x] = bg;
    }
    if (s_show.kind == PORTRAIT) {
        int pw, ph;
        const uint32_t *p = s_show.zero ? mm6_zero_portrait(&pw, &ph) : mm6_bass_portrait(&pw, &ph);
        if (!p) return 1;
        const int left = s_show.x + (s_show.x0 < 0 ? mm6_wget7_lead(s_show.x - FIG7, origin) : 0);
        for (int y = 0; y < ph; ++y) for (int x = 0; x < pw; ++x) {
            const uint32_t c = p[y * pw + x];
            if (c) DOT(left + x, s_show.y + y, tint(c, x >= 36 && x < 60 && y >= 40 && y < 58));
        }
        return 1;
    }
    if (s_show.zero) {
        Mm6ZeroPic z;
        mm6_zero_picture(mm6_zero_stand_pose(), &z);
        for (int i = 0; i < z.w * z.h; ++i) {
            const int c = z.px[i], dx = z.x + i % z.w;
            if (c) DOT(s_show.x + (s_show.right ? -dx - 1 : dx), s_show.y + 1 + z.y + i / z.w, s_show.flash && (c == 2 || c == 5) ? cyc_render_color_value(s_show.pal[c == 2 ? 3 : 2]) : mm6_zero_color(c, NULL));
        }
        return 1;
    }
    const int hair = s_show.kind == HAIR;
    const uint8_t *p = hair ? mm6_hair_picture(s_show.pose) : mm6_bass_picture(s_show.pose);
    if (!p) return 1;
    for (int y = 0; y < MM6_BASS_W; ++y) for (int x = 0; x < MM6_BASS_W; ++x) {
        const int c = p[y * MM6_BASS_W + x], dx = x - MM6_BASS_OX;
        if (!c) continue;
        DOT(s_show.x + (s_show.right ? -dx - 1 : dx), s_show.y + y - MM6_BASS_OY,
            hair ? cyc_render_color_value(c == MM6_HAIR_BLUE ? 0x11 : c == 6 ? 0x30 : c == 7 ? s_show.pal[7] : s_show.pal[c < 4 ? c : 1]) :
            s_show.flash && (c == 2 || c == 3) ? cyc_render_color_value(s_show.pal[c]) : mm6_bass_color(c));
    }
    return 1;
}

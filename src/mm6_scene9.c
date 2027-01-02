/* [MM9] Mega Man 9's castle map, and the host of its ending (mm6_scene9.h).
 *
 * Data: the player's own MM9 (WiiWare, USA) files: demo03.bin (the map), demo04.bin, dm04_txt_en.bin, demo05.bin,
 * m_demo01_en.bin and font_pal.bin (the ending) and the sprite sets (mm6_enemies9x.c). Nothing of them is in here.
 *
 * MM9's map (800841C0): fade in; before Wily 1 the saucer flies in, Wily waves, it leaves while the view goes down to
 * the castle; else the castle stands there for 342 frames. Then the castle turns dark, lightning, the path, fade out.
 *
 * Host: mm6_scene2.c's hooks at 3B:BB4C and 3E:C5F6 (its head comment has the mechanism). The picture is MM9's, 256x224 in
 * its own colours, painted over the presented picture by mm6_view.c as the MM9 portraits are; MM6's screen below is off.
 * It follows from the state alone. State: savestate record "mm6.scene9". */
#include "mm6_title_part.h"
#include "mm6_lang.h"
#include "mm6_versions.h"
#include "mm6_scene9.h"
#include "mm6_net.h"
#include "mm6_scene9_int.h"
#include "mm6_scene10.h"                                              /* [MM10] its scenes use this host's hooks, picture and drawing */
#include "mm6_crossover.h"
#include "mm6_enemies9x.h"
#include "mm6_music9.h"
#include "mm6_psel.h"
#include "mm6_save.h"
#include "mm6_select.h"
#include "mm6_shop.h"
#include "cyc_mod.h"
#include "mod_savestate.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
void mm6_view_overlay_scene9(int on);                                /* mm6_view.c */

enum { PH_OFF, PH_PENDING, PH_RUN, PH_FIN, PH_SELECT };
enum { SS_VERSION = 3 };
typedef struct {                                                     /* the castle map */
    uint8_t step, saucer;                                            /* saucer: its phase, 0 not there */
    uint16_t n, view, ticks;                                         /* view: 0-$1000, the way down */
    uint8_t cue, song;
    int32_t t;
} Map9;
static struct {
    uint8_t version, phase, scene, arg, saved[9];
    uint32_t frames;
    Map9 m;
    End9 e;
    Ttl9 t;                                                          /* [T9] */
    uint8_t story;                                                   /* [T9] 1: MM9's opening story before the title */
    Sty9 y;
    uint8_t p_over, p_row, p_bright, p_dim;                          /* [POST] MM9's save screen */
    uint16_t p_t;
} S;
static const uint16_t k_saved[9] = {0xFB, 0xFC, 0xFA, 0xF7, 0xF9, 0xF8, 0xF4, 0x069C, 0x069D};
static int s_on, s_drawn;
static int trace(void) { static int v = -1; if (v < 0) v = getenv("MM6_SCENE9_TRACE") != NULL; return v; }

/* ---- the files ------------------------------------------------------------------------------------ */
static const struct { const char *name; uint32_t size, fnv; } k_file[F9_FILES] = {
    {"demo03.bin", 17132, 0x4105862A}, {"demo04.bin", 21508, 0xC8942FC9}, {"demo05.bin", 112896, 0x64270229},
    {"dm04_txt_en.bin", 4568, 0xABACE862}, {"m_demo01_en.bin", 3888, 0x79302602}, {"font_pal.bin", 1000, 0x9B7FC5E0},
    {"title_usa.bin", 12508, 0xAF0A78A5}, {"gm_menu_en.bin", 4228, 0xC8CA7915},
    {"demo00.bin", 80984, 0xBDA80424}, {"dm00_txt_en.bin", 14568, 0xD9E79F08}, {"sav_en.bin", 8412, 0x2701FC4B}};
/* the parts' order: screens, fonts, colour frames (the demo files'; the title and menu files have the menus' order) */
static const uint8_t k_lay[F10_SLOTS][3] = {{0, 1, 4}, {0, 1, 4}, {0, 1, 4}, {0, 1, 4}, {0, 1, 4}, {0, 1, 4}, {1, 0, 3}, {1, 0, 3}, {1, 0, 3}, {1, 0, 3}, {0, 1, 4},
    {1, 0, 3}, {1, 0, 3}, {1, 0, 3}, {1, 0, 3}, {1, 0, 3}, {0, 1, 4}, {1, 0, 3}, {1, 0, 3},   /* [MM10] */
    {1, 0, 3}, {1, 0, 3}, {1, 0, 3}, {1, 0, 3}, {1, 0, 2},   /* [T10] [PSEL] */
    {1, 0, 3}, {1, 0, 3}};   /* [ROCK] */
static const uint8_t *s_file[F10_SLOTS];
void mm6_s9_put_file(int slot, const uint8_t *file) { if (slot >= F9_FILES && slot < F10_SLOTS) s_file[slot] = file; }   /* [MM10] */
/* [JA] the same screens and messages in Japanese: files the game has beside the English ones. Nothing is said when they are not there */
static const struct { int slot; uint32_t size, fnv; } k_ja[] = {{F9_PAGES, 3852, 0x919E5F7E}, {F9_TEXT, 3254, 0x7C5EFDBE}, {F9_STXT, 15544, 0xE3208F92}};
static uint8_t *s_ja[F10_SLOTS];
void mm6_s9_put_ja(int slot, uint8_t *file) { if (file && slot >= 0 && slot < F10_SLOTS) { free(s_ja[slot]); s_ja[slot] = file; } }
int mm6_s9_ja(void) { return mm6_lang() == MM6_LANG_JAPANESE; }
/* [ES] and in Spanish: Mega Man 9 has Capcom's own (Spain's) beside them, Mega Man 10 none */
static const struct { int slot; uint32_t size, fnv; } k_es[] = {{F9_PAGES, 4568, 0x03B6FE0E}, {F9_TEXT, 4050, 0xFBE2CA05}, {F9_STXT, 15680, 0x11802018}};
static uint8_t *s_es[F9_FILES];
int mm6_s9_has_es(int slot) { return slot < F9_FILES && s_es[slot] && mm6_lang_spanish(); }
static const uint8_t *file_of(int slot) { return s_ja[slot] && mm6_s9_ja() ? s_ja[slot] : mm6_s9_has_es(slot) ? s_es[slot] : s_file[slot]; }
int mm6_s9_has_ja(int slot) { return s_ja[slot] && mm6_s9_ja(); }
static uint8_t *s_sel;                                               /* [SL] st_sel00.bin */
static uint32_t s_sel_len;
static int s_loaded;
static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static unsigned be16(const uint8_t *p) { return (unsigned)(p[0] << 8 | p[1]); }

int mm6_scene9_load(void)
{
    uint8_t *d[F9_FILES] = {0};
    int ok = 1;
    for (int i = 0; i < F9_FILES; ++i) {                             /* exactly the files known: no other checks of them are needed */
        d[i] = mm6_wii_file(9, k_file[i].size, k_file[i].fnv, NULL);
        if (!d[i]) { fprintf(stderr, "[scene9] Mega Man 9's %s was not found, or is changed: no castle map, no ending\n", k_file[i].name); ok = 0; break; }
    }
    for (int i = 0; i < F9_FILES; ++i) {
        if (!ok) { free(d[i]); continue; }
        mm6_net_file(k_file[i].fnv);
        free((void *)s_file[i]);
        s_file[i] = d[i];
    }
    {                                                                /* [SL] st_sel00.bin, MM9's stage select (mm6_sellook9.c): on its own */
        enum { SEL_SIZE = 6172 };
        uint8_t *b = mm6_wii_file(9, SEL_SIZE, 0x73370089u, NULL);
        if (b) { mm6_net_file(0x73370089u); free(s_sel); s_sel = b; s_sel_len = SEL_SIZE; }
        else fprintf(stderr, "[scene9] Mega Man 9's st_sel00.bin was not found, or is changed: its select page keeps MM6's frame\n");
    }
    for (size_t i = 0; i < sizeof k_ja / sizeof *k_ja; ++i) mm6_s9_put_ja(k_ja[i].slot, mm6_wii_file(9, k_ja[i].size, k_ja[i].fnv, NULL));
    for (size_t i = 0; i < sizeof k_es / sizeof *k_es; ++i) {
        uint8_t *b = mm6_wii_file(9, k_es[i].size, k_es[i].fnv, NULL);
        if (b) { free(s_es[k_es[i].slot]); s_es[k_es[i].slot] = b; }
    }
    {                                                                /* [ROCK] only for the titles in Japanese or with Rockman's names: nothing is said when it is not there */
        uint8_t *b = mm6_wii_file(9, 13468, 0x1327DF10u, NULL);
        if (b) { free((void *)s_file[F9_TITLE_JP]); s_file[F9_TITLE_JP] = b; }
    }
    s_loaded |= ok;
    return ok;
}
const uint8_t *mm6_scene9_select_file(uint32_t *len) { if (len) *len = s_sel_len; return s_sel; }
static const uint8_t *part(int file, int i) { const uint8_t *f = file_of(file); return f + (be32(f + 4 + 4 * i) >> 1); }
static const uint8_t *listed(const uint8_t *p, int i) { return i >= 0 && i < (int)(be32(p) / 4) ? p + be32(p + 4 * i) : NULL; }
/* [ES] Our own words where the files have none in this kind of Spanish (mm6_lang.c). A message: "MM10 SAY 3", a long one goes on under "MM10 SAY 3+";
 * as the files' own, two of its lines a page with an empty one between them. A page of a story: "MM10 PAGE 3", a line every 16 pixels */
static uint8_t code_of(int c) { const int g = c == 0xBF ? 0x57 : c == 0xA1 ? 0x99 : mm6_lang_pal(c); return g < 0 ? 0 : (uint8_t)(g < 0x25 ? g : g + 0x1A); }
const uint8_t *mm6_s9_own(const char *game, int i, int *len)
{
    static uint8_t out[1024];
    char key[40];
    int n = 0, line = 0, c, mark;
    snprintf(key, sizeof key, "%s SAY %d", game, i);
    if (!mm6_lang_spanish()) return NULL;
    for (size_t k = strlen(key); k + 1 < sizeof key; key[k] = '+', key[++k] = 0) {
        const char *s = mm6_lang_line(key);
        if (!s) break;
        for (int first = line > 0; n < (int)sizeof out - 4 && (first || (c = mm6_lang_next(&s, &mark)) != 0); first = 0) {
            if (!first && c != '\n') out[n++] = code_of(c);
            else if (line++ & 1) out[n++] = 0xFD;
            else { out[n++] = 0xFC; out[n++] = 0xFC; }
        }
    }
    if (!n) return NULL;
    out[n++] = 0xFE;
    *len = n;
    return out;
}
static void ink_letter(const uint8_t g[8], int x, int y, uint32_t ink);
int mm6_s9_own_page(const char *key, int x, int y)                   /* x < 0: its lines in the middle. 0: it has none */
{
    const char *s = mm6_lang_spanish() ? mm6_lang_line(key) : NULL;
    if (!s) return 0;
    for (; *s; y += 16) {
        int n = 0, c, mark, at;
        for (const char *p = s; (c = mm6_lang_next(&p, &mark)) != 0 && c != '\n';) ++n;
        at = x < 0 ? 128 - 4 * n : x;
        while ((c = mm6_lang_next(&s, &mark)) != 0 && c != '\n') {
            uint8_t g[8];
            if (c > ' ' && mm6_lang_glyph(c < 128 ? c + 0xFEE0 : c, g)) ink_letter(g, at, y, 0);
            at += 8;
        }
    }
    return 1;
}
const uint8_t *mm6_s9_message(int i, int *len)
{
    const uint8_t *const own = mm6_s9_has_es(F9_TEXT) ? mm6_s9_own("MM9", i, len) : NULL;
    if (own) return own;
    const uint8_t *d = file_of(F9_TEXT);
    unsigned a = be16(d + 4 + 2 * i), b = be16(d + 6 + 2 * i);
    *len = (int)(b - a);
    return mm6_s9_renamed(d + 0x74 + a, len);
}

/* ---- the picture ----------------------------------------------------------------------------------- */
static uint32_t s_pix[P9_LINES * 256];
#define PIX(y, x) s_pix[(y) * 256 + (x)]
uint16_t mm6_s9_pal[16][16];
static uint32_t rgb(unsigned v) { return 0xFF000000u | (v >> 11) * 255 / 31 << 16 | (v >> 6 & 31) * 255 / 31 << 8 | (v >> 1 & 31) * 255 / 31; }

void mm6_s9_backdrop(unsigned color) { uint32_t c = rgb(color); for (int i = 0; i < P9_LINES * 256; ++i) s_pix[i] = c; }
void mm6_s9_clear(void) { memset(mm6_s9_pal, 0, sizeof mm6_s9_pal); mm6_s9_backdrop(0); }
static const uint8_t *font(int file, int i) { return part(file, k_lay[file][1]) + 20 * i; }
void mm6_s9_palette(int file, int fnt)
{
    const uint8_t *q = font(file, fnt), *p = q + 12 + be32(q + 12);
    int n = (int)be16(q + 16) / 2, row = (int)be16(q + 18) & 15;
    for (int i = 0; i < n && row * 16 + i < 256; ++i) mm6_s9_pal[row + i / 16][i % 16] = (uint16_t)be16(p + 2 * i);
}
void mm6_s9_colors(int file, int entry, int frame, int row)
{
    const uint8_t *e = listed(part(file, k_lay[file][2]), entry);
    if (!e || frame < 0 || frame >= e[0]) return;
    int w = e[2] - e[1] + 1;
    for (int i = 0; i < w; ++i) mm6_s9_pal[(row * 16 + e[1] + i) >> 4 & 15][(e[1] + i) & 15] = (uint16_t)be16(e + 4 + 2 * (frame * w + i));
}
static int s_clip0, s_clip1 = P9_LINES;                             /* [T9] the lines mm6_s9_screen draws (not state) */
void mm6_s9_clip(int y0, int y1) { s_clip0 = y0 < 0 ? 0 : y0; s_clip1 = y1 > P9_LINES ? P9_LINES : y1; }
/* [ROCK] a page of a story in English with Rockman's names: its letters are tiles of its own file. *lack: the cell of a K, which Mega Man 9's
 * last page has no tile for (-1: none) */
static const uint8_t *with_names(int file, const uint8_t *s, int *lack)
{
    static const char k_letters[] = "MEGANPROTCKBLUSDIH.";
    static const struct { int file, es; uint16_t tile[19]; } k[] = {
        {F9_STXT, 0, {0x8204, 0x8384, 0x8484, 0x83C4, 0x8684, 0x8344, 0x8304, 0x82C4, 0x8544, 0x8704, 0x8784, 0x86C4, 0x80C4, 0x8744, 0x8284, 0x8404, 0x8084, 0x8584, 0x8004}},
        {F9_STXT, 1, {0x83C4, 0x8304, 0x87C4, 0x8604, 0x8344, 0x8504, 0x8084, 0x8284, 0x8384, 0x8444, 0xFFFF, 0x88C4, 0x8184, 0x8404, 0x82C4, 0x8044, 0x8144, 0x8484, 0x80C4}},
        {F9_PAGES, 1, {0x0040, 0x0080, 0x00C0, 0x0100, 0x0140, 0x0540, 0x0380, 0x0200, 0x03C0, 0x01C0, 0xFFFF, 0x04C0, 0x0480, 0x0280, 0x0240, 0x0300, 0x02C0, 0x0180, 0x0580}},
        {F9_PAGES, 0, {0x0100, 0x0000, 0x0040, 0x0080, 0x0140, 0x02C0, 0x05C0, 0x0200, 0x0340, 0x0240, 0xFFFF, 0x0580, 0x0440, 0x0300, 0x01C0, 0x0380, 0x0280, 0x0180, 0x03C0}},
        {F10_STXT, 0, {0x8144, 0x8184, 0x81C4, 0x8204, 0x8244, 0x8CC4, 0x8484, 0x84C4, 0x86C4, 0x8B84, 0x87C4, 0x8C04, 0x8504, 0x8744, 0x8B44, 0x8404, 0x8584, 0x8604, 0x8444}}};
    static const char *const k_name[][2] = {{"MEGA MAN|", "ROCKMAN"}, {"MEGA MAN", "ROCKMAN"}, {"PROTO MAN", "BLUES"}, {"DR. LIGHT", "DR. RIGHT"}};
    static uint8_t out[8 + 2 * 64 * 64];
    size_t f = 0;
    *lack = -1;
    while (f < sizeof k / sizeof *k && (k[f].file != file || k[f].es != mm6_s9_has_es(file))) ++f;
    const int w = (int)be16(s + 4), h = (int)be16(s + 6);
    if (f == sizeof k / sizeof *k || !mm6_lang_rockman() || mm6_s9_has_ja(file) || w < 1 || h < 1 || w * h > 64 * 64) return s;
    memcpy(out, s, (size_t)(8 + 2 * w * h));
    for (int r = 0; r < h; ++r) {
        const uint8_t *const in = s + 8 + 2 * r * w;
        uint8_t *const to = out + 8 + 2 * r * w;
        char was[65];
        int n = 0;
        for (int i = 0; i < w; ++i) {
            const uint16_t c = (uint16_t)be16(in + 2 * i);
            const char *l = NULL;
            for (int j = 0; j < 19 && !l; ++j) if (k[f].tile[j] == c) l = k_letters + j;
            static const struct { uint16_t tile; char c[2]; } k_twice[] = {{0x8644, "O"}, {0x8AC4, "R"}, {0x8B04, "."}, {0x8684, "L"},   /* (these are there twice; */
                {0x88C4, "E"}, {0x8904, "G"}, {0x8944, "A"}, {0x8984, "M"}, {0x89C4, "A"}, {0x8A04, "N"}, {0x8A44, "|"}};              /* his name once a pixel aside, its last line in a cell of its own) */
            for (size_t j = 0; file == F10_STXT && !l && j < sizeof k_twice / sizeof *k_twice; ++j) if (k_twice[j].tile == c) l = k_twice[j].c;
            was[i] = l ? *l : c == be16(in) ? ' ' : '?';                     /* (a line starts with a blank) */
        }
        was[w] = 0;
        for (int i = 0; i < w && n < w;) {
            size_t q = 0;
            while (q < sizeof k_name / sizeof *k_name && strncmp(was + i, k_name[q][0], strlen(k_name[q][0]))) ++q;
            if (q == sizeof k_name / sizeof *k_name) { memcpy(to + 2 * n++, in + 2 * i++, 2); continue; }
            for (const char *p = k_name[q][1]; *p && n < w; ++p, ++n) {
                const char *l = strchr(k_letters, *p);
                uint16_t c = l ? k[f].tile[l - k_letters] : (uint16_t)be16(in);
                if (c == 0xFFFF) { *lack = r * w + n; c = (uint16_t)be16(in); }
                to[2 * n] = (uint8_t)(c >> 8); to[2 * n + 1] = (uint8_t)c;
            }
            i += (int)strlen(k_name[q][0]);
        }
        for (; n < w; ++n) memcpy(to + 2 * n, in, 2);
    }
    return out;
}
void mm6_s9_screen(int file, int scr, int fnt, int cx, int cy, int dx, int dy, const uint16_t *lines, int speed_t)
{
    const uint8_t *s = listed(part(file, k_lay[file][0]), scr), *q = font(file, fnt), *tiles = q + be32(q);
    if (!s) return;
    int lack;
    s = with_names(file, s, &lack);
    int w = (int)be16(s + 4), h = (int)be16(s + 6), count = (int)be16(q + 4) / 4, base = (int)be16(q + 6) & 0x3FF, li = 0;
    const int wrap = w * 8 > 256 ? w * 8 - 1 : 255;                  /* a wide screen wraps at its own width */
    for (int y = s_clip0; y < s_clip1; ++y) {
        int v = y - cy * 8 - dy, sx = 0;
        if (lines) { while (y >= lines[2 * li] && lines[2 * li] != 0xFFFF) ++li; if (lines[2 * li] != 0xFFFF) sx = lines[2 * li + 1] * speed_t >> 8; }
        if (v < 0 || v >= h * 8) continue;
        for (int x = 0; x < 256; ++x) {
            int u = x - cx * 8 - dx;
            if (lines) u = (u + sx) & wrap;
            if (u < 0 || u >= w * 8) continue;
            unsigned c = be16(s + 8 + 2 * (v / 8 * w + u / 8));
            int t = (int)(c >> 6) - base, px = c & 0x10 ? 7 - (u & 7) : u & 7, py = c & 0x20 ? 7 - (v & 7) : v & 7;
            if (t < 0 || t >= count) continue;
            int k = tiles[t * 32 + py * 4 + px / 2] >> (px & 1 ? 4 : 0) & 15;
            if (k) PIX(y, x) = rgb(mm6_s9_pal[c & 15][k]);
        }
    }
    if (lack >= 0) {                                                 /* the K, in the colour of the letter before it */
        const int x = cx * 8 + dx + lack % w * 8, y = cy * 8 + dy + lack / w * 8;
        uint32_t ink = 0;
        for (int b = 0; b < 64; ++b) if (y + b / 8 >= 0 && y + b / 8 < P9_LINES && x - 8 >= 0 && x < 256) { const uint32_t p = PIX(y + b / 8, x - 8 + b % 8); if ((p & 0xFFFFFF) > (ink & 0xFFFFFF)) ink = p; }
        const uint8_t *const p = s_file[F9_FONT] ? s_file[F9_FONT] + 0x20 + 8 * 21 : NULL;
        for (int b = 0; p && ink && b < 64; ++b) if (p[b >> 3] >> (b & 7) & 1 && x + b % 8 < 256 && y + b / 8 >= 0 && y + b / 8 < P9_LINES) PIX(y + b / 8, x + b % 8) = ink;
    }
}
static const uint8_t *set_tiles(unsigned set, uint32_t *bytes, const uint8_t **pal, int font)
{
    uint32_t n;
    const uint8_t *f = mm6_en9x_part(1, set, &n);
    *pal = NULL;
    if (!f || n < 20) return NULL;
    if (be32(f) > 20) {                                              /* [T9] several font headers (set $60): the frame's own */
        const uint8_t *h = f + 20 * font;
        if ((uint32_t)(h - f) + 20 > n) return NULL;
        uint32_t t = (uint32_t)(h - f) + be32(h), b = be16(h + 4) * 8u, p = (uint32_t)(h - f) + 12 + be32(h + 12);
        if (t >= n) return NULL;
        if (p + 32 <= n) *pal = f + p;
        *bytes = t + b <= n ? b : n - t;
        return f + t;
    }
    uint32_t h = be32(f) == 12 ? 12 : 20, b = be16(f + 4) * 8u;
    if (h == 20 && h + b + 32 <= n) *pal = f + h + b;
    *bytes = h + b <= n ? b : n - h;
    return f + h;
}
const uint8_t *mm6_s9_sprite_colors;                                 /* [MM10] */
static int s_no_sprites;                                             /* [WIDE] mm6_scene9_plain (not state) */
void mm6_s9_sprite(unsigned set, int motion, int tick, int x, int y, int flip, unsigned colors)
{
    if (s_no_sprites) return;
    Mm6Spr9 sp[512];                                                 /* ([MM10] its staff roll's band has more than 128) */
    uint32_t bytes, other;
    const int frame = mm6_shop_motion_frame(set, motion, tick);
    const uint8_t *pal, *like = NULL, *tiles = set_tiles(set, &bytes, &pal, mm6_shop_frame_font(set, frame));
    int n = tiles ? mm6_shop_frame_sprites(set, frame, sp, 512) : 0;
    if (colors) (void)set_tiles(colors, &other, &like, 0);
    for (int i = n - 1; i >= 0; --i) {                               /* the first is in front */
        uint32_t src = (uint32_t)sp[i].tile * 32;
        if (src + 32 > bytes) continue;
        int fx = sp[i].flip & 0x40 ? 1 : 0, ox = sp[i].x;
        if (flip) { fx ^= 1; ox = -ox - 8; }
        for (int b = 0; b < 64; ++b) {
            int u = b & 7, v = b >> 3, k = tiles[src + (unsigned)(v * 4 + u / 2)] >> (u & 1 ? 4 : 0) & 15;
            int X = x + ox + (fx ? 7 - u : u), Y = y + sp[i].y + (sp[i].flip & 0x80 ? 7 - v : v);
            if (!k || X < 0 || X > 255 || Y < 0 || Y >= P9_LINES) continue;
            const uint8_t *p = mm6_s9_sprite_colors ? mm6_s9_sprite_colors : like && (!pal || k < 4) ? like : pal;
            PIX(Y, X) = p ? rgb(be16(p + 2 * k)) : 0xFFFFFFFFu;
        }
    }
}
/* [INTRO] a sprite set's motion pixel by pixel from its origin, for another picture (mm6_remix.c) */
int mm6_s9_sprite_dots(unsigned set, int motion, int tick, void (*dot)(int x, int y, uint32_t argb))
{
    Mm6Spr9 sp[128];
    uint32_t bytes;
    const int frame = mm6_shop_motion_frame(set, motion, tick);
    const uint8_t *pal, *tiles = set_tiles(set, &bytes, &pal, mm6_shop_frame_font(set, frame));
    const int n = tiles ? mm6_shop_frame_sprites(set, frame, sp, 128) : 0;
    for (int i = n - 1; i >= 0; --i) {
        const uint32_t src = (uint32_t)sp[i].tile * 32;
        if (src + 32 > bytes) continue;
        for (int b = 0; b < 64; ++b) {
            const int u = b & 7, v = b >> 3, k = tiles[src + (unsigned)(v * 4 + u / 2)] >> (u & 1 ? 4 : 0) & 15;
            if (k) dot(sp[i].x + (sp[i].flip & 0x40 ? 7 - u : u), sp[i].y + (sp[i].flip & 0x80 ? 7 - v : v), pal ? rgb(be16(pal + 2 * k)) : 0xFFFFFFFFu);
        }
    }
    return n;
}
void mm6_s9_glyph(int code, int x, int y)
{
    int g = code < 0x25 ? code : code == 0xA2 ? 0x68 : code >= 0x3F && code <= 0x5A ? code - 0x1A : 0;
    const uint8_t *f = s_file[F9_FONT] ? s_file[F9_FONT] : s_file[F10_FONT], *p = f + 0x20 + 8 * g;   /* ([MM10] the same file) */
    if (!f) return;
    for (int b = 0; g && b < 64; ++b)
        if (p[b >> 3] >> (b & 7) & 1 && x + (b & 7) < 256 && y + (b >> 3) < P9_LINES) PIX(y + (b >> 3), x + (b & 7)) = 0xFFFFFFFFu;
}
static void ink_letter(const uint8_t g[8], int x, int y, uint32_t ink)     /* ink 0: the colour a story's page has now */
{
    if (!ink) ink = rgb(mm6_s9_pal[4][1]);
    for (int b = 0; b < 64; ++b) if (g[b >> 3] << (b & 7) & 0x80 && x + (b & 7) >= 0 && x + (b & 7) < 256 && y + (b >> 3) >= 0 && y + (b >> 3) < P9_LINES) PIX(y + (b >> 3), x + (b & 7)) = ink;
}
int mm6_s9_letter(const uint8_t *p, int left, int x, int y)
{
    if (left > 0 && *p > 0x5A && *p != 0xB2 && mm6_lang_spanish()) {      /* [ES] the letters with accents; the two signs that open a sentence as all our texts have them */
        uint8_t g[8];
        if (*p == 0xB3 || *p == 0x71 ? mm6_lang_glyph(*p == 0xB3 ? 0xA1 : 0xBF, g) : mm6_lang_pal_glyph(*p - 0x1A, g)) ink_letter(g, x, y, 0xFFFFFFFFu);
        return 1;
    }
    if (!mm6_s9_ja() || left < 1) { mm6_s9_glyph(*p, x, y); return 1; }
    const int more = *p == 0xF0 || *p == 0xF1;
    uint8_t g[8];
    if (more && left < 2) return 1;                      /* (its second half is not typed yet) */
    const int code = more ? (*p == 0xF0 ? 0xF0 : 0x1E0) + p[1] : *p;
    if (code != 0xB2 && mm6_lang_code(code, g)) for (int b = 0; b < 64; ++b)
        if (g[b >> 3] << (b & 7) & 0x80 && x + (b & 7) < 256 && y + (b >> 3) < P9_LINES) PIX(y + (b >> 3), x + (b & 7)) = 0xFFFFFFFFu;
    return 1 + more;
}
const uint8_t *mm6_s9_renamed(const uint8_t *p, int *len)
{
    static const char *const k[][2] = {{"MEGA MAN", "ROCKMAN"}, {"PROTO MAN", "BLUES"}, {"BASS", "FORTE"}, {"TREBLE", "GOSPEL"}, {"DR. LIGHT", "DR. RIGHT"}};
    static uint8_t out[1024];
    int n = 0;
    if (!mm6_lang_rockman() || mm6_s9_ja() || *len > (int)sizeof out) return p;
    for (int i = 0; i < *len && n < (int)sizeof out;) {
        size_t w = 0;
        int j = 0;
        for (; w < sizeof k / sizeof *k; ++w) {
            for (j = 0; k[w][0][j] && i + j < *len; ++j) {
                const int c = p[i + j];
                const char is = c >= 11 && c <= 36 ? (char)('A' + c - 11) : c >= 37 && c <= 62 ? (char)('A' + c - 37) : c == 0 || c == 0xB2 ? ' ' : c == 0x4C ? '.' : 0;
                if (is != k[w][0][j]) break;
            }
            if (!k[w][0][j]) break;
        }
        if (w == sizeof k / sizeof *k) { out[n++] = p[i++]; continue; }
        for (const char *s = k[w][1]; *s && n < (int)sizeof out; ++s) out[n++] = *s == ' ' ? 0 : *s == '.' ? 0x4C : (uint8_t)(11 + *s - 'A');
        i += j;
    }
    *len = n;
    return out;
}
/* [WGET] glyph g of font_pal.bin (8 bytes, bit 0 left; 0-9 = 1-10, A = 11 .. Z = 36, '-' = 49, '.' = 50), NULL without it */
const uint8_t *mm6_scene9_font_glyph(int g) { return s_loaded && g > 0 && 0x20 + 8 * (g + 1) <= 1000 ? s_file[F9_FONT] + 0x20 + 8 * g : NULL; }
void mm6_s9_tile(int file, int fnt, int tile, int x, int y, int row)
{
    const uint8_t *q = font(file, fnt), *tiles = q + be32(q);
    if (tile < 0 || tile >= (int)be16(q + 4) / 4) return;
    for (int b = 0; b < 64; ++b) {
        int u = b & 7, v = b >> 3, k = tiles[tile * 32 + v * 4 + u / 2] >> (u & 1 ? 4 : 0) & 15;
        if (k && x + u >= 0 && x + u < 256 && y + v >= 0 && y + v < P9_LINES) PIX(y + v, x + u) = rgb(mm6_s9_pal[row & 15][k]);
    }
}
uint16_t mm6_s9_tile_color(int file, int fnt, int tile, int row)
{
    const uint8_t *q = font(file, fnt), *tiles = q + be32(q);
    if (tile < 0 || tile >= (int)be16(q + 4) / 4) return 0;
    for (int b = 0; b < 64; ++b) {
        const int k = tiles[tile * 32 + b / 2] >> (b & 1 ? 4 : 0) & 15;
        if (k) return mm6_s9_pal[row & 15][k];
    }
    return 0;
}
void mm6_s9_nes_tile(const uint8_t *chr, int x, int y, const uint16_t *colors)
{
    for (int b = 0; b < 64; ++b) {
        int u = b & 7, v = b >> 3, k = (chr[v] >> (7 - u) & 1) | (chr[8 + v] >> (7 - u) & 1) << 1;
        if (k && x + u >= 0 && x + u < 256 && y + v >= 0 && y + v < P9_LINES) PIX(y + v, x + u) = rgb(colors[k]);
    }
}
void mm6_s9_fill(int x0, int y0, int x1, int y1, uint16_t color)
{
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < P9_LINES; ++y) for (int x = x0 < 0 ? 0 : x0; x < x1 && x < 256; ++x) PIX(y, x) = rgb(color);
}
void mm6_s9_black(int x0, int y0, int x1, int y1)
{
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > 256) x1 = 256;
    if (y1 > P9_LINES) y1 = P9_LINES;
    for (int y = y0; y < y1; ++y) for (int x = x0; x < x1; ++x) PIX(y, x) = 0xFF000000u;
}
void mm6_s9_argb(int x, int y, uint32_t argb) { if (x >= 0 && x < 256 && y >= 0 && y < P9_LINES) PIX(y, x) = argb; }   /* [T7] */
int mm6_s9_plain_on(void) { return s_no_sprites; }
int mm6_s9_has(int slot) { return s_file[slot] != NULL; }
uint32_t mm6_s9_at(int x, int y) { return x >= 0 && x < 256 && y >= 0 && y < P9_LINES ? PIX(y, x) : 0; }   /* [ZERO] */
void mm6_s9_dot(int x, int y) { if (x >= 0 && x < 256 && y >= 0 && y < P9_LINES) PIX(y, x) = 0xFFFFFFFFu; }
void mm6_s9_rect(int x0, int y0, int x1, int y1) { for (int y = y0; y < y1; ++y) for (int x = x0; x < x1; ++x) PIX(y, x) = 0xFF000000u; }
void mm6_s9_fade(int level)
{
    if (level >= 32) return;
    for (int i = 0; i < P9_LINES * 256; ++i) {
        uint32_t c = s_pix[i];
        s_pix[i] = 0xFF000000u | (c >> 16 & 255) * (unsigned)level / 32 << 16 | (c >> 8 & 255) * (unsigned)level / 32 << 8 | (c & 255) * (unsigned)level / 32;
    }
}
int mm6_s9_fade_in(int t) { return t < 0 ? 3 : t < 24 ? 3 - t / 8 : 0; }
int mm6_s9_fade_out(int t) { return t < 0 ? 0 : t < 24 ? t / 8 : 3; }

/* ---- sound ----------------------------------------------------------------------------------------- */
void mm6_s9_song(int id) { if (id < 0) mm6_music9_stop(); else if (mm6_music9_ready()) mm6_music9_start(id); }
void mm6_s9_sfx(int id) { (void)mm6_music9_sfx(id); }

/* ---- the castle map --------------------------------------------------------------------------------- */
enum { SET_PATH = 0x57, SET_WILY = 0x4E };
enum { M_IN, M_VIEW, M_STORM, M_PATH, M_OUT };
enum { FADE_N = 16, STORM_N = 56, PATH_N = 180, DOWN = 0xE0 };
static const int k_saucer[7] = {0, 0x1AF, 0x444, 0x333, 0x104, 0x333, 0x200};   /* what each phase adds a frame */

static void map_to(Map9 *m, int step) { m->step = (uint8_t)step; m->n = 0; }
static void map_saucer(Map9 *m)                                      /* 800DB3CC; cue 1: the view goes, 2: it is gone */
{
    if (!m->saucer) return;
    ++m->ticks;
    if (m->saucer == 7) { m->t += 0x400; if (m->t >= 0x10000) { m->saucer = 0; m->cue = 2; } return; }
    m->t += k_saucer[m->saucer];
    if (m->t < (m->saucer == 6 ? 0x48000 : 0x10000)) return;
    m->t = 0;
    if (++m->saucer == 6) { m->cue = 1; m->ticks = 0; }
}
static int map_step(Map9 *m)
{
    ++m->n;
    switch (m->step) {
    case M_IN:
        if (m->n < FADE_N) break;
        map_to(m, M_VIEW);
        if (S.arg == 0) { m->saucer = 1; mm6_s9_sfx(SE9_SAUCER); } else mm6_s9_song(M9_WILYMAP);
        break;
    case M_VIEW:
        map_saucer(m);
        if (S.arg == 0) {
            if (m->cue) m->view = (uint16_t)(m->view + 9 > 0x1000 ? 0x1000 : m->view + 9);
            if (m->cue && !m->song && !mm6_music9_sfx_on(SE9_SAUCER)) { m->song = 1; mm6_s9_song(M9_WILYMAP); }
            if (m->cue == 2 && m->view == 0x1000) map_to(m, M_STORM);
        } else if ((m->view = (uint16_t)(m->view + 12)) >= 0x1000) map_to(m, M_STORM);
        break;
    case M_STORM: if (m->n >= STORM_N) map_to(m, M_PATH); break;
    case M_PATH:
        if (m->n >= 64 && (m->n - 64) % 4 == 0 && !mm6_shop_motion_over(SET_PATH, S.arg * 3 + 1, m->n - 64)) mm6_s9_sfx(SE9_PATH);
        if (m->n >= PATH_N) map_to(m, M_OUT);
        break;
    default: if (m->n >= FADE_N + 2) return 1; break;
    }
    return 0;
}
static void map_draw(const Map9 *m)
{
    const int dark = m->step >= M_STORM, y = S.arg == 0 && m->step <= M_VIEW ? m->view * DOWN >> 12 : DOWN;
    mm6_s9_clear();
    if (m->step == M_STORM && (m->n & 8)) mm6_s9_backdrop(0xFFFE);
    mm6_s9_palette(F9_MAP, 0);
    mm6_s9_colors(F9_MAP, 0, dark, 0);
    mm6_s9_screen(F9_MAP, 0, 0, 0, 0, 0, -y, NULL, 0);
    if (m->step >= M_PATH) {
        int t = m->step == M_PATH ? m->n : PATH_N + m->n, mo = S.arg * 3, grow = 0;
        while (grow < 120 && !mm6_shop_motion_over(SET_PATH, mo + 1, grow)) ++grow;
        if (t >= 64 + grow) { t -= 64 + grow; mo += 2; } else if (t >= 64) { t -= 64; ++mo; }
        mm6_s9_sprite(SET_PATH, mo, t, 0x80, 0x78, 0, 0);
    }
    if (m->saucer && m->saucer < 7) {
        const int p = m->saucer;
        int mo = p <= 2 ? 0xF : p < 6 ? 0x14 : m->t < 0x10000 ? 0xF : m->t < 0x20000 ? 0x15 : m->t < 0x28000 ? 0x16 : m->t < 0x30000 ? 0x17 :
                 m->t < 0x38000 ? 0x18 : m->t < 0x40000 ? 0x19 : m->t < 0x44000 ? 0x1A : 0x1B;
        int x = p == 1 ? 0x80 - ((0x10000 - m->t) * 0x98 >> 16) : p == 6 ? 0x80 + (int)lround(sin((m->t >> 8 & 255) * 3.14159265358979 / 128) * 0x50) : 0x80;
        if (p >= 3 && p <= 5) mm6_s9_sprite(SET_WILY, p == 4 ? 5 : 2, m->ticks, 0x80, 0x7E, 0, 0);          /* Wily, waving */
        mm6_s9_sprite(SET_WILY, mo, m->ticks, x, 0x78, 0, 0);
        if (p >= 3 && p <= 5) {                                      /* the lid: up 40 lines, and back */
            int up = p == 3 ? m->t * 0x28 >> 16 : p == 4 ? 0x28 : (0x10000 - m->t) * 0x28 >> 16;
            mm6_s9_sprite(SET_WILY, 0x13, 0, 0x80, 0x78 - up, 0, 0);
        }
    }
    if (m->step == M_IN) mm6_s9_fade(m->n * 2);
    if (m->step == M_OUT) mm6_s9_fade(m->n >= FADE_N ? 0 : 32 - m->n * 2);
}

/* ---- the host --------------------------------------------------------------------------------------- */
static int ready(void) { return s_on && s_loaded; }
int mm6_scene9_wanted(void) { return ready(); }
int mm6_scene9_active(void) { return S.phase == PH_RUN || S.phase == PH_FIN; }
static void overlay(void) { mm6_view_overlay_scene9(mm6_scene9_active() || mm6_scene10_active()); }

int mm6_scene9_begin(int scene, int arg)
{
    if (!ready() || cyc_mod_isolated() || scene < MM6_SCENE9_MAP || scene > MM6_SCENE9_ENDING) return 0;
    memset(&S, 0, sizeof S);
    S.phase = PH_PENDING; S.scene = (uint8_t)scene; S.arg = (uint8_t)(arg & 3);
    static int qa_done;
    const char *qa = getenv("MM6_SCENE9");
    if (qa && *qa && !qa_done) {
        qa_done = 1;
        if (!strncmp(qa, "map:", 4)) { S.scene = MM6_SCENE9_MAP; S.arg = (uint8_t)(atoi(qa + 4) & 3); }
        else { S.scene = MM6_SCENE9_ENDING; S.e.part = !strcmp(qa, "pages") ? 1 : !strcmp(qa, "roll") ? 2 : !strcmp(qa, "last") ? 3 : 0; }
    }
    return 1;
}
int mm6_scene9_on_map(void)                                          /* 3B:BB4C: take MM6's castle map over */
{
    if (mm6_scene10_on_map()) return 1;                              /* [MM10] */
    if (S.phase != PH_PENDING || cyc_mod_isolated()) return 0;
    S.version = SS_VERSION;
    for (int i = 0; i < 9; ++i) S.saved[i] = R(k_saved[i]);
    S.phase = PH_RUN;
    W(0xFD, 0);
    cyc_mod_io_write(0x2001, 0);
    for (int i = 0; i < 0x20; ++i) W(0x0360 + i, 0x0F);
    W(0x46, 1);
    W(0xDC, 0x1A);                                                   /* MM6: its silent track */
    if (S.scene == MM6_SCENE9_ENDING) mm6_e9_start(&S.e, S.e.part);
    s_drawn = 0;
    overlay();
    if (trace()) fprintf(stderr, "[scene9] scene %d arg %d starts\n", S.scene, S.arg);
    CycModRegs r;
    cyc_mod_regs(&r);
    uint8_t s = (uint8_t)(r.s - 2);                                  /* push $BB4E: "return" to BB4F */
    W(0x0100 + (uint8_t)(s + 1), 0x4E);
    W(0x0100 + (uint8_t)(s + 2), 0xBB);
    r.s = s;
    cyc_mod_set_regs(&r);
    return 1;
}
int mm6_scene9_on_wait(void)                                         /* 3E:C5F6, from BB51: one frame */
{
    if (mm6_scene10_on_wait()) return 1;                             /* [MM10] */
    if (!mm6_scene9_active() || cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    uint16_t lo = (uint16_t)(0x0100 + (uint8_t)(r.s + 1)), hi = (uint16_t)(0x0100 + (uint8_t)(r.s + 2));
    if ((R(lo) | R(hi) << 8) != 0xBB53) return 0;
    if (S.phase == PH_FIN) {
        for (int i = 0; i < 9; ++i) W(k_saved[i], S.saved[i]);
        for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
        W(0xFD, 0);
        W(0x48, 0x50);                                               /* the NMI turns rendering off */
        mm6_music9_stop();
        S.phase = S.scene == MM6_SCENE9_ENDING ? PH_SELECT : PH_OFF;
        overlay();
        if (trace()) fprintf(stderr, "[scene9] scene %d done after %u frames\n", S.scene, (unsigned)S.frames);
        W(lo, 0x9D); W(hi, 0xBB);                                    /* after the wait: BB9E RTS */
    } else {
        ++S.frames;                                                  /* the first two only let MM6's silent track in */
        if (S.frames > 2 && (S.scene == MM6_SCENE9_MAP ? map_step(&S.m) : mm6_e9_step(&S.e, R(0x40), R(0x42)))) S.phase = PH_FIN;
        s_drawn = 0;
        W(lo, 0x4E); W(hi, 0xBB);                                    /* after the wait: BB4F again */
        cyc_mod_io_write(0x2001, 0);
    }
    r.a = 1;
    cyc_mod_set_regs(&r);
    return 1;
}
int mm6_scene9_on_select(void)                                       /* 3E:CDC0 after the ending: MM6's stage select (CD41), MM9's page */
{
    if (mm6_scene10_on_select()) return 1;                           /* [MM10] */
    if (S.phase != PH_SELECT || cyc_mod_isolated()) return 0;
    memset(&S, 0, sizeof S);
    W(0x51, 0);
    mm6_select_show_game(9);
    mm6_save_write();
    CycModRegs r;
    cyc_mod_regs(&r);
    uint8_t s = (uint8_t)(r.s - 2);
    W(0x0100 + (uint8_t)(s + 1), 0x40);
    W(0x0100 + (uint8_t)(s + 2), 0xCD);
    r.s = s;
    cyc_mod_set_regs(&r);
    return 1;
}
/* [T9] the remix's title (mm6_title.c, mm6_title9.c): MM9's title painted over MM6's title loop, one frame per loop
 * frame; MM6's menu logic (mm6_save.c) stays in charge, the picture shows its rows and cursor */
static int title_on(void) { return S.phase == PH_RUN && S.scene == MM6_SCENE9_TITLE; }
int mm6_scene9_title_begin(void)
{
    if (!ready() || cyc_mod_isolated()) return 0;
    memset(&S, 0, sizeof S);
    S.version = SS_VERSION;
    for (int i = 0; i < 9; ++i) S.saved[i] = R(k_saved[i]);
    S.phase = PH_RUN; S.scene = MM6_SCENE9_TITLE;
    S.story = mm6_title_part() != MM6_TITLE_ONLY;                    /* MM9 boots into its story; START skips it */
    if (S.story) mm6_y9_start(&S.y); else mm6_t9_start(&S.t);
    W(0xDC, 0x1A);                                                   /* MM6: its silent track (not the title's) */
    s_drawn = 0;
    overlay();
    if (trace()) fprintf(stderr, "[scene9] title starts\n");
    return 1;
}
int mm6_scene9_title_in_intro(void) { return title_on() && (S.story || S.t.in_intro); }
void mm6_scene9_title_frame(uint8_t held)
{
    if (!title_on() || cyc_mod_isolated()) return;
    overlay();                                                       /* (back from MM6's options screen) */
    if (S.frames++ == 0 && S.story) { s_drawn = 0; return; }       /* MM6's title asks for its silent track this frame: it would stop $1D */
    if (S.story) { if (mm6_y9_step(&S.y, held)) { S.story = 0; mm6_t9_start(&S.t); if (mm6_title_part() == MM6_INTRO_ONLY) mm6_title_over(); } }
    else if (mm6_t9_step(&S.t)) { S.story = 1; mm6_y9_start(&S.y); S.y.prev = held; if (mm6_title_part() == MM6_TITLE_ONLY) mm6_title_over(); }   /* idle: the story again */
    s_drawn = 0;
}
void mm6_scene9_title_pause(void)                                    /* MM6's own screen for a while */
{
    if (!title_on()) return;
    for (int i = 0; i < 9; ++i) W(k_saved[i], S.saved[i]);
    mm6_view_overlay_scene9(0);
}
void mm6_scene9_title_end(void)
{
    if (!title_on()) return;
    for (int i = 0; i < 9; ++i) W(k_saved[i], S.saved[i]);
    W(0x48, 0x50);                                                   /* the NMI turns rendering off */
    if (trace()) fprintf(stderr, "[scene9] title ends after %u frames\n", (unsigned)S.frames);
    memset(&S, 0, sizeof S);
    overlay();
}
/* [POST] MM9's save screen (sav_en.bin; TITLE_MM9.md section 6) as the remix's SAVE / RETRY STAGE screen: screen 0's
 * left half (the blue field and the menu window; the slot browser on the right half stays off screen), the labels
 * from its own label screens (13 GAME OVER, 14 STAGE SELECT, 16 SAVE; RETRY spelt with letters of 18, "RETURN TO
 * TITLE SCREEN? / YES NO"), MM9's menu arrow (as the title's). MM6's menu (mm6_save.c) stays in charge underneath:
 * mm6_post.c passes its row (-1 before the menu is up) and its fade ($48) each frame. */
enum { PO_X = 96, PO_HEAD_Y = 72, PO_Y = 104, PO_SET_ARROW = 0x38 };
static void post_cell(int scr, int c, int r, int x, int y)          /* one cell of a label screen */
{
    const uint8_t *s = listed(part(F9_SAVE, k_lay[F9_SAVE][0]), scr), *q = font(F9_SAVE, 0);
    if (!s || c >= (int)be16(s + 4) || r >= (int)be16(s + 6)) return;
    unsigned v = be16(s + 8 + 2 * (r * (int)be16(s + 4) + c));
    mm6_s9_tile(F9_SAVE, 0, (int)(v >> 6) - (int)(be16(q + 6) & 0x3FF), x, y, (int)(v & 15));
}
/* a line of the menu in another language (mm6_lang.c), in the ink of the file's own letters; 0: it has none */
static int post_say(const char *english, int x, int y)
{
    const char *s = mm6_tr(english);
    const uint8_t *c = listed(part(F9_SAVE, k_lay[F9_SAVE][0]), 15), *q = font(F9_SAVE, 0);
    if (!mm6_told(english) || !c || !q) return 0;
    const unsigned v = be16(c + 8);
    const uint16_t ink = mm6_s9_tile_color(F9_SAVE, 0, (int)(v >> 6) - (int)(be16(q + 6) & 0x3FF), (int)(v & 15)), k[4] = {0, ink, ink, ink};
    uint8_t t[16] = {0}, m[16] = {0};
    for (; mm6_lang_dots(&s, t + 8, m + 8); x += 8) { mm6_s9_nes_tile(t, x, y, k); mm6_s9_nes_tile(m, x, y - 8, k); }
    return 1;
}
static void post_draw(void)
{
    mm6_s9_clear();
    mm6_s9_palette(F9_SAVE, 0);
    mm6_s9_screen(F9_SAVE, 0, 0, 0, 0, 0, 0, NULL, 0);
    if (S.p_over && !post_say("GAME OVER", 128 - 4 * mm6_lang_cells(mm6_tr("GAME OVER"), 0), PO_HEAD_Y)) for (int c = 0; c < 9; ++c) post_cell(13, c, 0, 128 - 36 + c * 8, PO_HEAD_Y);
    if (S.p_row < 4 && post_say("CONTINUE", PO_X, PO_Y)) {
        post_say("RETRY STAGE", PO_X, PO_Y + 16); post_say("SAVE AND QUIT", PO_X, PO_Y + 32);
    } else if (S.p_row < 4) {                                       /* 4: the game over of SAVE AND QUIT, no menu */
        for (int c = 0; c < 8; ++c) post_cell(15, c, 0, PO_X + c * 8, PO_Y);            /* CONTINUE */
        static const uint8_t k_retry[5][2] = {{0, 2}, {1, 2}, {2, 2}, {0, 2}, {8, 5}};   /* R E T R Y: "RETURN", "YES" */
        for (int c = 0; c < 5; ++c) post_cell(18, k_retry[c][0], k_retry[c][1], PO_X + c * 8, PO_Y + 16);
        for (int c = 0; c < 5; ++c) post_cell(14, c, 0, PO_X + 48 + c * 8, PO_Y + 16);   /* STAGE */
        for (int c = 0; c < 5; ++c) post_cell(17, c, 0, PO_X + c * 8, PO_Y + 32);        /* TITLE (SAVE AND QUIT: no D or Q) */
    }
    if (S.p_row < 3) mm6_s9_sprite(PO_SET_ARROW, 14, S.p_t, PO_X - 12, PO_Y + S.p_row * 16, 0, 0);
    const int dim = 32 - S.p_dim / 2;
    mm6_s9_fade(S.p_bright < dim ? S.p_bright : dim < 0 ? 0 : dim);
}
static int post_on(void) { return S.phase == PH_RUN && S.scene == MM6_SCENE9_POST; }
int mm6_scene9_post_begin(int over)
{
    if (!ready() || cyc_mod_isolated()) return 0;
    memset(&S, 0, sizeof S);
    S.version = SS_VERSION;
    S.phase = PH_RUN; S.scene = MM6_SCENE9_POST;
    S.p_over = over ? 1 : 0;
    s_drawn = 0;
    overlay();
    return 1;
}
void mm6_scene9_post_frame(int row, int dim)
{
    if (!post_on() || cyc_mod_isolated()) return;
    overlay();
    S.frames++; S.p_t++;
    if (S.p_bright < 32) S.p_bright = (uint8_t)(S.p_bright + 2);    /* in over 16 frames */
    S.p_row = (uint8_t)(row == -2 ? 4 : row < 0 || row > 2 ? 3 : row);   /* 3: MM6's menu is not up yet; 4 (-2): no menu */
    S.p_dim = (uint8_t)(dim > 0x40 ? 0x40 : dim < 0 ? 0 : dim);
    s_drawn = 0;
}
void mm6_scene9_post_end(void)
{
    if (!post_on()) return;
    memset(&S, 0, sizeof S);
    overlay();
}
int mm6_scene9_skip_ending(int now)
{
    if (mm6_scene10_skip_ending(now)) return 1;                      /* [MM10] */
    if (S.phase != PH_RUN || S.scene != MM6_SCENE9_ENDING) return 0;
    if (now) S.phase = PH_FIN;
    return 1;
}
/* the scene's own picture, drawn from its state alone (mm6_scene9_paint) */
static void scene_draw(void)
{
    if (S.phase == PH_FIN || (S.frames < 3 && S.scene != MM6_SCENE9_TITLE)) mm6_s9_clear();
    else if (S.scene == MM6_SCENE9_TITLE) { if (S.story) mm6_y9_draw(&S.y); else mm6_t9_draw(&S.t); }
    else if (S.scene == MM6_SCENE9_POST) post_draw();
    else if (S.scene == MM6_SCENE9_MAP) map_draw(&S.m);
    else mm6_e9_draw(&S.e);
}
/* [WIDE] MM9's and MM10's stories, titles and endings without their figures, 256 x 240 (what goes on beside them); 0: none on screen */
int mm6_scene9_plain(uint32_t *to)
{
    const int ten = mm6_scene10_active();
    if (mm6_psel_is_open() || (!ten && (!mm6_scene9_active() || !s_loaded || post_on()))) return 0;
    s_no_sprites = 1;
    if (ten) (void)mm6_scene10_picture(); else scene_draw();
    s_no_sprites = 0;
    s_drawn = 0;
    for (int i = 0; i < 256 * 240; ++i) to[i] = 0xFF000000u;
    memcpy(to + P9_TOP * 256, s_pix, sizeof s_pix);
    return 1;
}
int mm6_scene9_paint(uint32_t *out, int width, int origin)
{
    const int player = mm6_psel_is_open(), ten = mm6_scene10_active();   /* [PSEL] [MM10] */
    if (!player && !ten && (!mm6_scene9_active() || !s_loaded)) return 0;
    if (!out) return 1;
    if (player) { (void)mm6_psel_draw(); s_drawn = 0; }
    else if (ten) { (void)mm6_scene10_picture(); s_drawn = 0; }
    else if (!s_drawn) {
        scene_draw();
        s_drawn = 1;
    }
    for (int i = 0; i < width * 240; ++i) out[i] = 0xFF000000u;
    for (int y = 0; y < P9_LINES; ++y)
        for (int x = 0; x < 256; ++x) if (origin + x >= 0 && origin + x < width) out[(y + P9_TOP) * width + origin + x] = PIX(y, x);
    return 1;
}

/* ---- savestate -------------------------------------------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    if (S.phase == PH_OFF) return 0;
    if (cap < (int)sizeof S) return -1;
    S.version = SS_VERSION;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len != (int)sizeof S || in[0] != SS_VERSION || in[1] > PH_SELECT || in[2] > MM6_SCENE9_POST || in[3] > 3) return 0;
    End9 e;
    Map9 m;
    Ttl9 t;
    memcpy(&t, in + ((uint8_t *)&S.t - (uint8_t *)&S), sizeof t);
    if (!mm6_t9_valid(&t)) return 0;
    Sty9 y;
    memcpy(&y, in + ((uint8_t *)&S.y - (uint8_t *)&S), sizeof y);
    if (in[(uint8_t *)&S.story - (uint8_t *)&S] > 1 || !mm6_y9_valid(&y)) return 0;
    if (in[(uint8_t *)&S.p_over - (uint8_t *)&S] > 1 || in[(uint8_t *)&S.p_row - (uint8_t *)&S] > 4 ||
        in[(uint8_t *)&S.p_bright - (uint8_t *)&S] > 32 || in[(uint8_t *)&S.p_dim - (uint8_t *)&S] > 0x40) return 0;
    memcpy(&m, in + ((uint8_t *)&S.m - (uint8_t *)&S), sizeof m);
    memcpy(&e, in + ((uint8_t *)&S.e - (uint8_t *)&S), sizeof e);
    return m.step <= M_OUT && m.saucer <= 7 && m.view <= 0x1010 && m.t >= 0 && m.t <= 0x48000 && mm6_e9_valid(&e);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&S, 0, sizeof S);
    if (len && s_loaded) memcpy(&S, in, sizeof S);
    s_drawn = 0;
    overlay();
    return 1;
}
void mm6_scene9_enable(int on)
{
    s_on = on;
    memset(&S, 0, sizeof S);
    mm6_scene10_enable(on);                                          /* [MM10] */
    overlay();
}
void mm6_scene9_register(void)
{
    mm6_scene10_register();                                          /* [MM10] */
    nes_mod_register_savestate_hook("mm6.scene9", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.scene9", ss_valid);
    mm6_psel_register();                                             /* [PSEL] last: the overlay stays on for it */
}

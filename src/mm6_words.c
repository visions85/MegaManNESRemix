/* mm6_words.c - the letters of other languages on the console's own screens (user, 2026-12-31: "fully japanese with japanese text throughout").
 *
 * The stage select, the shop, the titles .. have their letters among the 256 tiles of a screen, and no room for some eighty kana more.
 * So the nametable has a blank where one stands, and the letter is painted over the finished picture, as wide pictures are: in the
 * colour the cell's palette has at that moment (it fades with the screen), where the line's scrolling puts it. A cell is painted only
 * while its blank is in the nametable. What the game writes there itself takes the letter away (the $2007 hook); the remix's own
 * screens tell (mm6_words_put, _wipe). English never comes here, Rockman (EN) only where a game types MEGA MAN's names.
 *
 * Spanish needs it for its accents, and for all letters of a line that the game types in English (mm6_words_watch) or draws from a picture's
 * tiles (_page, _say): these are Mega Man 9's then, so that one line has one kind of letters.
 *
 * State: savestate record "mm6.words", empty without such letters. */
#include "mm6_options.h"
#include "cyc_ring.h"
#include "mm6_words.h"
#include "mm6_lang.h"
#include "mm6_proto.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_core.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include "mod_function_hooks.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { CELLS = 0x800, NOTE = 8, VERSION = 4, LAYERS = 3, LINES = 12, WIDTH = 32 };
typedef struct { uint16_t letter; uint8_t mark, tile, color, like; } Cell;      /* color 0: as the tile `like`'s dots */
typedef struct {                                         /* a line the game types (mm6_words_watch) */
    uint32_t seen, coming;                               /* its cells: typed; on their way to the picture memory */
    Mm6Letter ja[WIDTH];
    uint16_t at;
    uint8_t n, m, shown, blank, like, tile[WIDTH];
    uint8_t color, to[WIDTH], more;                           /* what comes instead: blanks, or English with Rockman's names (more: longer than it was) */
    int8_t from;
} Line;
static Line s_line[LINES];
static int s_lines;
static Cell s_cell[LAYERS][CELLS];                       /* now, kept, put aside */
static int s_count[LAYERS];

enum { SAID = 8 };
static struct { int16_t x, y; uint8_t n, ink, box; Mm6Letter l[WIDTH]; } s_said[SAID];
static int s_says;
static uint32_t s_said_at;                               /* the frame they were said in */
static void ppu_write(unsigned reg, uint16_t addr, uint8_t value, unsigned increment);
static void active(void)
{
    static int was, shown;
    const int on = s_count[0] > 0 || s_lines > 0, show = on || s_says;
    if (on != was) cyc_mod_set_ppu_write_hook(on ? ppu_write : NULL);
    if (show != shown) mm6_view_overlay_words(show);
    was = on; shown = show;
}
static void end_line(int i) { s_line[i] = s_line[--s_lines]; }
static void drop(int at) { Cell *c = &s_cell[0][at & (CELLS - 1)]; if (c->letter) { memset(c, 0, sizeof *c); --s_count[0]; } }
static int table_of(int page)                            /* the half of the picture memory nametable `page` (0-3) shows; the same in both: 0 */
{
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    for (int i = 0; i < 0x400 && len >= CELLS; ++i)
        if (ci[i] != ci[0x400 + i]) return cyc_render_nametable((uint16_t)(0x2000 + page * 0x400 + i)) == ci[i] ? 0 : 0x400;
    return 0;
}
int mm6_words_cell(uint16_t addr)
{
    static uint32_t s_when = ~0u;
    static int s_down;                                   /* the nametables lie below each other ($2800 is the second half) */
    if (s_when != (uint32_t)cyc_ring_frame) { s_when = (uint32_t)cyc_ring_frame; const int b = table_of(1), c = table_of(2); if (b != c) s_down = c != 0; }
    return (addr & 0x3FF) | (s_down ? addr >> 1 & 0x400 : addr & 0x400);
}
static void ppu_write(unsigned reg, uint16_t addr, uint8_t value, unsigned increment)
{
    (void)value; (void)increment;
    if (reg != 7 || (addr & 0x3FFF) < 0x2000 || (addr & 0x3FFF) >= 0x3F00) return;
    const int cell = s_lines ? mm6_words_cell(addr) : 0;
    for (int i = 0; i < s_lines; ++i) {
        Line *l = &s_line[i];
        const int k = cell - l->at;
        if (value == l->blank && k >= l->n && k < l->from + l->shown && (cell & ~0x1F) == (l->at & ~0x1F)
            && s_cell[0][(l->at + l->from) & (CELLS - 1)].letter) return;   /* (blanks behind a short word: the Japanese is longer. A screen that is cleared loses the first letter first) */
        if (k < 0 || k >= l->n) continue;
        if (l->coming >> k & 1) { l->coming &= ~(1u << k); return; }
        if (value != l->blank && value != l->tile[k]) end_line(i--);
    }
    drop(addr & 0x7FF); drop((addr & 0x3FF) | (addr >> 1 & 0x400));     /* (either mirroring) */
    if (!s_count[0]) active();
}
void mm6_words_wipe(int at, int n)
{
    if (!s_count[0] && !s_lines) return;
    for (int i = 0; i < s_lines; ++i) if (s_line[i].at < at + n && at < s_line[i].at + s_line[i].n) end_line(i--);
    for (int i = 0; i < n && s_count[0]; ++i) drop(at + i);
    active();
}
void mm6_words_clear(void)
{
    if (s_count[0]) memset(s_cell[0], 0, sizeof s_cell[0]);
    s_count[0] = 0; s_lines = 0;
    active();
}
void mm6_words_keep(void) { memcpy(s_cell[1], s_cell[0], sizeof s_cell[0]); s_count[1] = s_count[0]; }
void mm6_words_swap(void)
{
    static Cell t[CELLS];
    const int n = s_count[0];
    if (!n && !s_count[1]) return;
    memcpy(t, s_cell[0], sizeof t); memcpy(s_cell[0], s_cell[1], sizeof t); memcpy(s_cell[1], t, sizeof t);
    s_count[0] = s_count[1]; s_count[1] = n;
    active();
}
void mm6_words_aside(void)
{
    memcpy(s_cell[2], s_cell[0], sizeof s_cell[0]); s_count[2] = s_count[0];
    mm6_words_clear();
}
void mm6_words_back(void)
{
    mm6_words_clear();
    memcpy(s_cell[0], s_cell[2], sizeof s_cell[0]); s_count[0] = s_count[2];
    memset(s_cell[2], 0, sizeof s_cell[2]); s_count[2] = 0;
    active();
}
void mm6_words_letter(int at, int letter, int mark, uint8_t tile, int color)
{
    drop(at);
    if (letter > ' ') { s_cell[0][at & (CELLS - 1)] = (Cell){(uint16_t)letter, (uint8_t)mark, tile, (uint8_t)color, 0}; ++s_count[0]; }
    active();
}
int mm6_words_put(int at, const char *s, int n, uint8_t blank, int color, uint8_t (*font)(char), uint8_t *tiles)
{
    int i = 0, c, mark;
    for (; i < n && (c = mm6_lang_next(&s, &mark)) != 0; ++i) {
        tiles[i] = c < 128 && c != ' ' ? font((char)c) : blank;
        mm6_words_letter(at + i, c, mark, blank, color);
    }
    return i;
}

static void letter_like(int at, Mm6Letter l, uint8_t tile, uint8_t like)
{
    mm6_words_letter(at, (int)(l & 0xFFFF), (int)(l >> 16), tile, 0);
    s_cell[0][at & (CELLS - 1)].like = like;
}
void mm6_words_line(int at, const char *s, int n, uint8_t blank, uint8_t (*font)(char), void (*write)(uint16_t addr, uint8_t tile))
{
    for (int i = 0, c, mark; i < n; ++i) {
        c = mm6_lang_next(&s, &mark);
        if (c < 128) c = mm6_lang_wide(c, c <= ' ' || font((char)c) != blank);
        write((uint16_t)(0x2000 + at + i), c && c < 128 && c != ' ' ? font((char)c) : blank);
        if (c > 127) letter_like(at + i, (Mm6Letter)(c | mark << 16), blank, font('E')); else drop(at + i);
    }
    active();
}

int mm6_words_page(const char *key, int at, int apart, int n, int middle, uint8_t blank, uint8_t like)
{
    if (mm6_lang() == MM6_LANG_ENGLISH) return 0;        /* (a key has a game's name in it: ROCKMAN changes that one too) */
    const char *s = mm6_tr(key);
    if (!strcmp(s, key)) return 0;
    for (int k = 0; k < CELLS; ++k) drop(k);             /* (the page before it) */
    while (*s) {
        char line[96];
        size_t len = 0;
        while (s[len] && s[len] != '\n') ++len;
        snprintf(line, sizeof line, "%.*s", (int)len, s);
        s += len + (s[len] != 0);
        const char *q = line;
        int c, mark, col = middle ? (n - mm6_lang_cells(line, 0)) / 2 : 0;
        if (col < 0) col = 0;
        for (; col < n && (c = mm6_lang_next(&q, &mark)) != 0; ++col) if (c != ' ') letter_like(at + col, (Mm6Letter)(c | mark << 16), blank, like);
        at += apart;
    }
    active();
    return 1;
}

/* ---- lines the game types ------------------------------------------------------------------------------------- */
void mm6_words_watch(int at, const uint8_t *tiles, int n, uint8_t blank, const char *ja, int from)
{
    Line l = {.at = (uint16_t)(at & (CELLS - 1)), .n = (uint8_t)(n > WIDTH ? WIDTH : n), .from = (int8_t)from, .blank = blank};
    if (mm6_lang() == MM6_LANG_ENGLISH || !ja) return;
    int c, mark, any = !*ja || mm6_lang_spanish();                           /* (an empty one: the English goes) */
    while (l.m < WIDTH && (c = mm6_lang_next(&ja, &mark)) != 0) { any |= c > 127; l.ja[l.m++] = (Mm6Letter)(c | mark << 16); }
    if (!any) return;
    memcpy(l.tile, tiles, l.n);
    memset(l.to, blank, sizeof l.to);
    for (int i = 0; i < l.n && !l.like; ++i) if (l.tile[i] != blank) l.like = l.tile[i];
    for (int i = 0; i < s_lines; ++i) if (s_line[i].at == l.at) end_line(i--);
    if (s_lines < LINES) s_line[s_lines++] = l;
    active();
}
static void watch_names(int at, const uint8_t *tiles, int n, uint8_t blank, uint8_t (*font)(char), const char *names)
{
    Line l = {.at = (uint16_t)(at & (CELLS - 1)), .n = (uint8_t)n, .blank = blank};
    int m = 0;
    memcpy(l.tile, tiles, (size_t)n);
    memset(l.to, blank, sizeof l.to);
    for (; names[m] && m < WIDTH; ++m) if (names[m] != ' ') l.to[m] = font(names[m]);
    l.more = (uint8_t)(m > n ? m : 0);
    for (int i = 0; i < s_lines; ++i) if (s_line[i].at == l.at) end_line(i--);
    if (s_lines < LINES) s_line[s_lines++] = l;
    active();
}
/* What the game types becomes `names`, in its own letters, whatever the language. A longer one goes on to the right; where the game types blanks there
 * too they must be in `english`, or they take its end away again */
void mm6_words_watch_names(int at, const char *english, uint8_t blank, uint8_t (*font)(char), const char *names)
{
    uint8_t t[WIDTH];
    int n = 0;
    for (; english[n] && n < WIDTH; ++n) t[n] = english[n] == ' ' ? blank : font(english[n]);
    watch_names(at, t, n, blank, font, names);
}
void mm6_words_watch_text(int at, const char *english, uint8_t blank, uint8_t (*font)(char), const char *ja, int from)
{
    uint8_t t[WIDTH];
    int n = 0;
    for (; english[n] && n < WIDTH; ++n) t[n] = english[n] == ' ' ? blank : font(english[n]);
    if (mm6_lang() == MM6_LANG_ENGLISH || (mm6_lang_spanish() && !strcmp(ja ? ja : mm6_tr(english), mm6_names(english)))) {
        const char *names = ja && !mm6_lang_spanish() ? english : mm6_names(english);
        if (strcmp(names, english)) watch_names(at, t, n, blank, font, names);
        return;
    }
    mm6_words_watch(at, t, n, blank, ja ? ja : mm6_tr(english), from);
    if (s_lines && s_line[s_lines - 1].at == (at & (CELLS - 1))) s_line[s_lines - 1].like = font('E');   /* (its strokes tell the letters' colour from their shadow's) */
}
/* the line that was given last: its letters' colour, where the screen changes its tiles on the way down (at the frame's end the font is not there) */
void mm6_words_watch_color(int color) { if (s_lines) s_line[s_lines - 1].color = (uint8_t)color; }
/* cell k of the line is there: how much of ja that makes */
static void typed(Line *l, int k)
{
    int all = l->n;
    while (all > 1 && l->tile[all - 1] == l->blank) --all;
    l->seen |= 1u << k;
    if (k + 1 >= all && l->more) cyc_mod_ciram_upload((size_t)((l->at + l->n) & (CELLS - 1)), l->to + l->n, (size_t)(l->more - l->n));
    const int m = k + 1 >= all ? l->m : (k + 1) * l->m / all;
    for (; l->shown < m; ++l->shown) if (l->ja[l->shown] != ' ') {
        const int at = l->at + l->from + l->shown;
        letter_like(at, l->ja[l->shown], l->blank, l->like);
        s_cell[0][at & (CELLS - 1)].color = l->color;
    }
}
void mm6_words_say(int x, int y, const char *s, int n, int ink, int box)
{
    int c, mark;
    if ((uint32_t)cyc_ring_frame != s_said_at) s_says = 0;
    s_said_at = (uint32_t)cyc_ring_frame;
    if (s_says == SAID || n <= 0) return;
    __typeof__(&s_said[0]) q = &s_said[s_says++];
    q->x = (int16_t)x; q->y = (int16_t)y; q->n = 0; q->ink = (uint8_t)ink; q->box = (uint8_t)box;
    while (q->n < n && q->n < WIDTH && (c = mm6_lang_next(&s, &mark)) != 0) q->l[q->n++] = (Mm6Letter)(c | mark << 16);
    active();
}
static int ascii_glyph(char c, uint8_t g[8]) { return mm6_lang_ascii(c, g) || (c == '!' ? mm6_lang_glyph(0xFF01, g) : mm6_options_glyph(c, g)); }   /* (the menus' letters have no '!') */
static void paint_said(uint32_t *out, int width, int origin)
{
    for (int i = 0; i < s_says; ++i) for (int k = 0; k < s_said[i].n; ++k) {
        const int x = origin + s_said[i].x + 8 * k, y = s_said[i].y, c = (int)(s_said[i].l[k] & 0xFFFF);
        const uint32_t ink = 0xFF000000u | cyc_render_color_value(s_said[i].ink), black = 0xFF000000u | cyc_render_color_value(0x0F);
        uint8_t g[8] = {0}, m[8] = {0};
        if (c < 128) (void)ascii_glyph((char)c, g); else { mm6_lang_glyph(c, g); mm6_lang_mark((int)(s_said[i].l[k] >> 16), 1, m); }
        for (int v = s_said[i].box ? -3 : -2; v < 8; ++v) for (int u = 0; u < 8; ++u) {
            if (x + u < 0 || x + u >= width || y + v < 0 || y + v >= 240) continue;
            const int lit = ((v >= 0 ? g[v] : 0) | (v < 1 ? m[v + 7 > 7 ? 7 : v + 7] : 0)) << u & 0x80;
            if (lit) out[(y + v) * width + x + u] = ink; else if (s_said[i].box) out[(y + v) * width + x + u] = black;
        }
    }
}
void mm6_words_frame(void)
{
    if (s_says && (uint32_t)cyc_ring_frame - s_said_at > 2) { s_says = 0; active(); }
    size_t len = 0;
    const uint8_t *ci = s_lines ? cyc_ppu_ciram(&len) : NULL;
    if (!ci || len < CELLS || cyc_mod_isolated()) return;
    for (int i = 0; i < s_lines; ++i) {
        Line *l = &s_line[i];
        for (int k = 0; k < l->n; ++k) {
            const uint8_t t = ci[(l->at + k) & (CELLS - 1)];
            if (t != l->tile[k] || t == l->blank) continue;
            if (l->to[k] != t) cyc_mod_ciram_upload((size_t)((l->at + k) & (CELLS - 1)), &l->to[k], 1);
            typed(l, k);
        }
    }
    active();
}
/* 3E:C6D7: MM6's NMI is about to send its nametable buffer $0780 ([count, bit 7: down] [high] [low] tiles ..): the English never comes to the screen */
void mm6_words_buffer(void)
{
    const int used = s_lines ? cyc_mod_peek(0x47) : 0;
    if (!used || cyc_mod_isolated()) return;
    for (int x = 0; x + 3 < used && x < 0x80;) {
        const int head = cyc_mod_peek((uint16_t)(0x780 + x)), n = head & 0x7F;
        const int at = mm6_words_cell((uint16_t)(cyc_mod_peek((uint16_t)(0x781 + x)) << 8 | cyc_mod_peek((uint16_t)(0x782 + x))));
        for (int q = 0; q < n && !(head & 0x80); ++q)
            for (int i = 0; i < s_lines; ++i) {
                Line *l = &s_line[i];
                const int k = at + q - l->at;
                const uint16_t from = (uint16_t)(0x783 + x + q);
                if (k < 0 || k >= l->n || cyc_mod_peek(from) != l->tile[k]) continue;
                cyc_mod_poke(from, l->to[k]);
                l->coming |= 1u << k;
                typed(l, k);
            }
        x += 3 + n;
    }
}

int mm6_words_ink(const uint8_t *letter, const uint8_t *blank)
{
    int n[4] = {0}, best = 3;
    const int behind = (blank[0] >> 7) | (blank[8] >> 7) << 1;
    for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) ++n[(letter[y] >> x & 1) | (letter[8 + y] >> x & 1) << 1];
    int paper = 0;                                       /* a colour that fills the tile's whole top line or right column: the letter stands on it (Mega Man's title) */
    for (int c = 1; c < 4; ++c) {
        int top = 1, side = 1;
        for (int i = 0; i < 8; ++i) {
            if (((letter[0] >> i & 1) | (letter[8] >> i & 1) << 1) != c) top = 0;
            if (((letter[i] & 1) | (letter[8 + i] & 1) << 1) != c) side = 0;
        }
        if (top || side) paper = c;
    }
    if (paper && n[paper] + n[behind] < 64) n[paper] = 0;
    for (int c = 1; c < 4; ++c) if (c != behind && n[c] > (best == behind ? -1 : n[best])) best = c;
    return best;
}
int mm6_words_ink_at(unsigned table, uint8_t letter, uint8_t blank)
{
    uint8_t t[2][16];
    for (unsigned i = 0; i < 16; ++i) { t[0][i] = cyc_render_chr((uint16_t)(table + letter * 16u + i)); t[1][i] = cyc_render_chr((uint16_t)(table + blank * 16u + i)); }
    return mm6_words_ink(t[0], t[1]);
}

void mm6_words_names(uint8_t *nt, int first, int rows, const uint8_t letter[256], uint8_t blank, uint16_t *word, uint8_t *mark)
{
    const int kana = mm6_lang() == MM6_LANG_JAPANESE;
    if (mm6_lang() == MM6_LANG_ENGLISH) return;
    for (int r = first; r < rows; ++r) for (int c = 0; c < 32; ++c) {
        char name[36];
        int n = 0;
        while (c + n < 32 && letter[nt[r * 32 + c + n]]) { name[n] = (char)letter[nt[r * 32 + c + n]]; ++n; }
        name[n] = 0;
        if (n < 2) { c += n; continue; }
        const char *ja = mm6_robot(name);                             /* "CUT", "CUTMAN", then other words: "MAN", "WILY" */
        if (!(ja[0] & 0x80) && n > 4 && !strcmp(name + n - 3, "MAN")) { char whole[40]; snprintf(whole, sizeof whole, "%.*s MAN", n - 3, name); ja = mm6_tr(whole); }
        if (!(ja[0] & 0x80)) ja = mm6_tr_in("SELECT", name);           /* (Spanish: STAGE SELECT is ELIGE NIVEL) */
        const int own = kana ? ja[0] & 0x80 : strcmp(ja, mm6_names(name)) != 0;
        const int len = mm6_lang_cells(ja, 0), man = !strcmp(name, "MAN") || !strcmp(name, "WOMAN");
        if (own && len <= n) {
            const int from = man ? n - len : n > 4 && !strcmp(name + n - 3, "MAN") ? (n - len + 1) / 2 : 0;
            for (int i = 0; i < n; ++i) { nt[r * 32 + c + i] = blank; word[r * 32 + c + i] = 0; }
            for (int i = 0, m; i < len; ++i) { word[r * 32 + c + from + i] = (uint16_t)mm6_lang_next(&ja, &m); mark[r * 32 + c + from + i] = (uint8_t)m; }
        }
        c += n;
    }
}

int mm6_words_read(const char *s, Mm6Letter *to, int n, uint8_t (*font)(char))
{
    int i = 0, c, mark;
    for (; i < n && (c = mm6_lang_next(&s, &mark)) != 0; ++i) {
        if (c < 128) c = mm6_lang_wide(c, font((char)c) != 0);
        else if (c < 256) c += 0xF000;                                 /* (an accent: below 256 they are tiles; mm6_lang_glyph knows it) */
        to[i] = c < 128 ? font((char)c) : (Mm6Letter)(c | mark << 16);
    }
    return i;
}
void mm6_words_write(int at, const Mm6Letter *l, int n, uint8_t blank, int color)
{
    uint8_t t[32];
    for (int i = 0; i < n && i < 32; ++i) {
        t[i] = l[i] < 256 ? (uint8_t)l[i] : blank;
        mm6_words_letter(at + i, l[i] < 256 ? 0 : (int)(l[i] & 0xFFFF), (int)(l[i] >> 16), blank, color);
    }
    cyc_mod_ciram_upload((size_t)at, t, (size_t)(n < 32 ? n : 32));
}
void mm6_words_dots(uint32_t *out, int width, int height, int x, int y, Mm6Letter l, uint32_t ink)
{
    uint8_t g[8], m[8];
    if ((l & 0xFFFF) < 128 || !mm6_lang_glyph((int)(l & 0xFFFF), g)) return;
    mm6_lang_mark((int)(l >> 16), 1, m);
    for (int v = -2; v < 8; ++v)
        for (int u = 0; u < 8; ++u)
            if ((((v >= 0 ? g[v] : 0) | (v < 1 ? m[v + 7] : 0)) << u & 0x80) && x + u >= 0 && x + u < width && y + v >= 0 && y + v < height) out[(y + v) * width + x + u] = ink;
}

/* ---- the picture --------------------------------------------------------------------------------------------- */
static int color_of(const Cell *c, unsigned half)       /* half: where this line's background tiles are */
{
    static struct { uint32_t key; int color; } s_known[8];
    static uint64_t s_of;
    if (c->color) return c->color;
    if (s_of != cyc_render_generation()) { s_of = cyc_render_generation(); memset(s_known, 0, sizeof s_known); }
    const uint32_t key = 1u << 31 | half << 4 | (uint32_t)c->like << 20 | c->tile;
    int i = 0;
    while (i < 7 && s_known[i].key && s_known[i].key != key) ++i;
    if (s_known[i].key != key) { s_known[i].key = key; s_known[i].color = mm6_words_ink_at(half, c->like, c->tile); }
    return s_known[i].color;
}
static void letter_line(uint32_t *row, int width, int origin, int x, const Cell *c, int line, uint32_t ink)
{
    uint8_t g[8] = {0}, m[8] = {0};
    if (line >= 0) { if (c->letter < 128) (void)ascii_glyph((char)c->letter, g); else mm6_lang_glyph(c->letter, g); }
    if (line < 1 && c->mark) mm6_lang_mark(c->mark, 1, m);
    const uint8_t bits = (uint8_t)((line >= 0 ? g[line] : 0) | (line < 1 ? m[line + 7] : 0));
    for (int i = 0; i < 8; ++i, ++x) if ((bits << i & 0x80) && x >= 0 && x < 256 && x + origin >= 0 && x + origin < width) row[x + origin] = ink;
}
int mm6_words_paint(uint32_t *out, int width, int origin)
{
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    if ((!s_count[0] && !s_says) || !ci || len < CELLS) return 0;
    if (!out) return 1;
    paint_said(out, width, origin);
    if (!s_count[0]) return 1;
    const int table[4] = {table_of(0), table_of(1), table_of(2), table_of(3)};
    for (int y = 0; y < 240; ++y) {
        const int v = cyc_render_line_scroll_y(y) % 480, sx = cyc_render_line_scroll_x(y) & 511, r = v % 240 / 8, line = v % 8;
        if (!(cyc_render_line_mask(y) & 8)) continue;
        for (int k = 0; k < (line > 5 && r < 29 ? 2 : 1); ++k)        /* (the next row's marks reach two lines up) */
            for (int p = 0; p < 3; ++p) {                             /* the nametables side by side, and the first again */
                const int t = table[v / 240 * 2 + (p & 1)];
                for (int col = 0; col < 32; ++col) {
                    const int at = t + (r + k) * 32 + col;
                    const Cell *c = &s_cell[0][at];
                    if (!c->letter || ci[at] != c->tile) continue;
                    const int attr = ci[t + 0x3C0 + (r + k) / 4 * 8 + col / 4] >> (((r + k) & 2) * 2 + (col & 2)) & 3;
                    letter_line(out + y * width, width, origin, p * 256 + col * 8 - sx, c, k ? line - 8 : line, cyc_render_color(attr * 4 + color_of(c, cyc_render_line_bg_table(y))) | 0xFF000000u);
                }
            }
    }
    return 1;
}

/* ---- savestate ------------------------------------------------------------------------------------------------ */
static int ss_get(uint8_t *out, int cap)
{
    int n = 0;
    const int cells = s_count[0] + s_count[1] + s_count[2];
    if (!cells && !s_lines) return 0;
    if (2 + s_lines * (int)sizeof(Line) + cells * NOTE > cap) return 0;         /* (they come back with the next screen) */
    out[n++] = VERSION; out[n++] = (uint8_t)s_lines;
    memcpy(out + n, s_line, (size_t)s_lines * sizeof(Line)); n += s_lines * (int)sizeof(Line);
    for (int l = 0; l < LAYERS; ++l) for (int i = 0; i < CELLS; ++i) {
        const Cell *c = &s_cell[l][i];
        if (!c->letter) continue;
        const uint8_t note[NOTE] = {(uint8_t)i, (uint8_t)(i >> 8 | l << 6), (uint8_t)c->letter, (uint8_t)(c->letter >> 8), c->mark, c->tile, c->color, c->like};
        memcpy(out + n, note, NOTE); n += NOTE;
    }
    return n;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len < 2 || in[0] != VERSION || in[1] > LINES) return 0;
    const int cells = len - 2 - in[1] * (int)sizeof(Line);
    if (cells < 0 || cells % NOTE || cells > LAYERS * CELLS * NOTE) return 0;
    for (int i = 0; i < in[1]; ++i) {
        Line l;
        memcpy(&l, in + 2 + (size_t)i * sizeof l, sizeof l);
        if (l.at >= CELLS || l.n > WIDTH || l.m > WIDTH || l.shown > l.m) return 0;
    }
    for (int n = len - cells; n < len; n += NOTE) if (in[n + 1] >> 6 >= LAYERS) return 0;
    return 1;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(s_cell, 0, sizeof s_cell); memset(s_count, 0, sizeof s_count);
    s_lines = len ? in[1] : 0;
    if (s_lines) memcpy(s_line, in + 2, (size_t)s_lines * sizeof(Line));
    for (int n = 2 + s_lines * (int)sizeof(Line); n < len; n += NOTE) {
        const int l = in[n + 1] >> 6;
        Cell *c = &s_cell[l][(in[n] | in[n + 1] << 8) & (CELLS - 1)];
        *c = (Cell){(uint16_t)(in[n + 2] | in[n + 3] << 8), in[n + 4], in[n + 5], in[n + 6] & 3, in[n + 7]};
        if (c->letter) ++s_count[l];
    }
    active();
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_words_state)
{
    nes_mod_register_savestate_hook("mm6.words", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.words", ss_valid);
}

/* A newer version of the game: says so before the title, in the game's own font, and puts it in place (user, 2027-01-01: "can we have the
 * auto-update feature happen on the game's start and not through the launcher?", "in the game's font and all that").
 *
 * mm6_update.c has asked since the program started. The first frame of MM6's title loop after power-on (3E:CEB3, mm6_title.c) opens this
 * screen out of the dark, before the intro and whichever game's title comes; when the answer is not there yet, the title waits for it for
 * up to WAIT frames. SAVE AND QUIT comes by here too, for an answer that came later. Each version is offered once a run.
 *
 *   OFFER   the two versions; UPDATE NOW, NOT NOW, SKIP THIS VERSION, WHAT'S NEW (the release's page). Where the game cannot replace itself
 *           (somebody's own build, a folder that cannot be written) DOWNLOAD PAGE stands in place of the first and the last
 *   BUSY    what mm6_selfupdate.c is doing, the download as an energy bar; B stops it
 *   FAILED  why, and TRY AGAIN, DOWNLOAD PAGE, PLAY THIS VERSION
 *   NOW     the first start of the new version says so; it goes away by itself
 * When the new version is in place the window closes as by its close box, so everything is saved, and the new version starts (at_exit in
 * mm6_selfupdate.c), straight into the game (mm6_selfupdate_again).
 *
 * Nothing is downloaded before the player says so, and the buttons that skip the CAPCOM logo say nothing here: a press counts when all were
 * up for a moment, and START chooses nothing.
 *
 * The picture is as the jukebox's (mm6_jukebox.c): the font in the title's BG tiles, in three colours; the title's tiles, names and palettes
 * are kept and put back. Never online, never in a headless run.
 * State: savestate record "mm6.update" (empty while it is closed). One that is loaded when there is nothing to say closes at once.
 * QA: MM6_UPSCREEN=offer|page|busy|failed|now shows that page with made-up words, in a headless run too (back: the offer, but only from
 * the second title on, as after SAVE AND QUIT); MM6_UPDATE_TEST (mm6_update.c). */
#include "mm6_words.h"
#include "mm6_upscreen.h"
#include "mm6_lang.h"
#include "mm6_net.h"
#include "mm6_options.h"
#include "mm6_selfupdate.h"
#include "mm6_update.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "mod_savestate.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

enum { PAD_DOWN = 0x04, PAD_UP = 0x08, PAD_SELECT = 0x20, PAD_B = 0x40, PAD_A = 0x80 };
enum { SFX_UNIT = 0x31, SFX_CURSOR = 0x32, SFX_OK = 0x33, CURSOR_Y = 0x04CD, PAL_BUF = 0x0360, PAL_DIRTY = 0x46 };
enum { CHR_BYTES = 0x1000, NT_BYTES = 0x400, PAL_BYTES = 16, ROWS = 30 };
enum { M_OFFER, M_BUSY, M_FAILED, M_NOW, MODES };
enum { C_UPDATE, C_LATER, C_SKIP, C_NEWS, C_PAGE, C_AGAIN, C_THIS, C_PLAY, CHOICES };
enum { WAIT = 90, DEAF = 20, UNITS = 28, UNIT_FRAMES = 3, LAST = 30, NOW_FRAMES = 300, MAX_ROWS = 4 };

static struct {
    uint8_t version, open, mode, row;
    uint8_t deaf;                                       /* frames all buttons must still be up */
    uint8_t units, unit_t, last;                        /* the energy bar; frames since it was full at the end */
    uint8_t no_browser;
    uint16_t t;
    uint8_t pal[PAL_BYTES], nt[NT_BYTES], chr[CHR_BYTES];   /* the title's */
} S;
enum { SS_VERSION = 1 };
static uint8_t s_due, s_wait, s_hold;                   /* (not state: of this run) */
static char s_offered[24];                              /* NOT NOW: no more of this one */

/* ---- what there is to say ------------------------------------------------------------------------------------ */
static const char *fake(void) { const char *s = getenv("MM6_UPSCREEN"); return s && *s ? s : NULL; }
static int fake_is(const char *s) { const char *f = fake(); return f && !strcmp(f, s); }
static const char *offer(void) { return fake() ? "1.23.4" : mm6_update_offer(); }
static int can(void) { return fake() ? !fake_is("page") : mm6_update_can(); }
static int now(char *text, size_t cap, float *fraction)
{
    if (!fake()) return mm6_selfupdate_now(text, cap, fraction);
    *fraction = S.t / 400.0f;
    snprintf(text, cap, "%s", fake_is("failed") ? "The new version could not be put in place. This one stays." : "");
    return fake_is("busy") ? MM6_UP_BUSY : fake_is("failed") ? MM6_UP_FAILED : fake_is("now") ? MM6_UP_DONE : MM6_UP_IDLE;
}
static int choices(uint8_t out[MAX_ROWS])
{
    static const uint8_t k[4][MAX_ROWS] = {{C_UPDATE, C_LATER, C_SKIP, C_NEWS}, {C_PAGE, C_LATER, C_SKIP}, {C_AGAIN, C_PAGE, C_THIS}, {C_PLAY, C_NEWS}};
    static const uint8_t n[4] = {4, 3, 3, 2};
    if (S.mode == M_BUSY) return 0;
    const int which = S.mode == M_FAILED ? 2 : S.mode == M_NOW ? 3 : can() ? 0 : 1;
    memcpy(out, k[which], MAX_ROWS);
    return n[which];
}

/* ---- the picture ----------------------------------------------------------------------------------------------- */
enum { DIM = 1, WHITE = 2, BRIGHT = 3 };                /* colours: the font is loaded in all three */
#define CHARS ">ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-:.,'/?"
enum { N_CHARS = sizeof CHARS - 1, BAR_TILE = 1 + 3 * N_CHARS };
enum { HEAD = 3, TEXT = 8, MENU = 15, BAR = 14, HELP = 26, LEFT = 2, WIDTH = 28, CURSOR = 6 };
_Static_assert(BAR_TILE + 3 <= 256, "the tiles fit one pattern table");
static uint8_t tile(char c, int color)
{
    const char *p = c && c != ' ' ? strchr(CHARS, c) : NULL;
    return p ? (uint8_t)(1 + (color - 1) * N_CHARS + (p - CHARS)) : 0;
}
static void poke_tile(int t, const uint8_t lo[8], const uint8_t hi[8])
{
    for (int y = 0; y < 8; ++y) { cyc_mod_chr_poke((uint16_t)(t * 16 + y), lo[y]); cyc_mod_chr_poke((uint16_t)(t * 16 + 8 + y), hi[y]); }
}
static void load_tiles(void)
{
    static const uint8_t none[8] = {0};
    poke_tile(0, none, none);
    for (int i = 0; i < N_CHARS; ++i) {
        uint8_t g[8] = {0};
        (void)mm6_options_glyph(CHARS[i], g);
        for (int c = DIM; c <= BRIGHT; ++c) poke_tile(tile(CHARS[i], c), c & 1 ? g : none, c & 2 ? g : none);
    }
    for (int k = 0; k <= 2; ++k) {                      /* two units of energy, k of them there: a light line in a bright one, or the dark one */
        uint8_t lo[8], hi[8];
        for (int y = 0; y < 8; ++y) {
            lo[y] = (uint8_t)((k > 0 ? 0xA0 : 0xE0) | (k > 1 ? 0x0A : 0x0E));
            hi[y] = (uint8_t)((k > 0 ? 0xE0 : 0) | (k > 1 ? 0x0E : 0));
        }
        poke_tile(BAR_TILE + k, lo, hi);
    }
}
static uint8_t s_nt[NT_BYTES];
static struct { uint16_t letter; uint8_t mark, color; } s_ja[ROWS * 32];   /* letters without tiles: Japanese ones, accents */
static void put(int row, int col, int color, const char *s)                 /* (as it is: the caller has translated it) */
{
    int l, mark;
    for (; col < 32 && (l = mm6_lang_next(&s, &mark)) != 0; ++col) if (col >= 0) {
        const int at = row * 32 + col;
        if (l < 128) l = mm6_lang_wide(l, l == ' ' || tile((char)l, color) != 0);
        if (l < 128) { s_nt[at] = tile((char)l, color); continue; }
        s_ja[at].letter = (uint16_t)l; s_ja[at].mark = (uint8_t)mark; s_ja[at].color = (uint8_t)color;
    }
}
static void put_mid(int row, int color, const char *s) { put(row, (32 - mm6_lang_cells(s, 0)) / 2, color, s); }
/* in the middle, in lines of whole words, every other row (the dots over kana need the room); returns the row after it */
static int put_text(int row, int color, const char *s)
{
    char line[160] = "";
    while (*s) {
        const size_t n = strcspn(s, " ");
        char more[160];
        snprintf(more, sizeof more, "%s%s%.*s", line, *line ? " " : "", (int)n, s);
        if (*line && mm6_lang_cells(more, 0) > WIDTH) { put_mid(row, color, line); row += 2; snprintf(line, sizeof line, "%.*s", (int)n, s); }
        else memcpy(line, more, sizeof line);
        s += n;
        s += strspn(s, " ");
    }
    if (*line) { put_mid(row, color, line); row += 2; }
    return row;
}
static void put_version(int row, int color, const char *english, const char *version)
{
    char text[120];
    const char *s = mm6_tr(english), *at = strstr(s, "%s");
    if (!at) return;
    snprintf(text, sizeof text, "%.*s%s%s", (int)(at - s), s, version, at + 2);
    put_text(row, color, text);
}
/* the updater's words, in the font's capitals */
static const char *words(const char *s)
{
    static char up[260];
    size_t n = 0;
    for (; *s && n + 1 < sizeof up; ++s) up[n++] = (char)toupper((unsigned char)*s);
    while (n && up[n - 1] == '.' && n > 1 && up[n - 2] == '.') n -= 2;      /* ("...") */
    up[n] = 0;
    return mm6_tr(up);
}
static void draw(void)
{
    static const char *const k_choice[CHOICES] = {"UPDATE NOW", "NOT NOW", "SKIP THIS VERSION", "WHAT'S NEW", "DOWNLOAD PAGE", "TRY AGAIN", "PLAY THIS VERSION", "PLAY"};
    char text[260] = "";
    float fraction = -1;
    memset(s_nt, 0, sizeof s_nt); memset(s_ja, 0, sizeof s_ja);
    const int state = now(text, sizeof text, &fraction);
    const char *version = offer();
    put_mid(HEAD, WHITE, mm6_tr(S.mode == M_BUSY ? "UPDATE" : S.mode == M_FAILED ? "NO UPDATE" : "NEW VERSION"));
    if (S.mode == M_OFFER && version) {
        put_version(TEXT, WHITE, "VERSION %s IS OUT.", version);
        put_version(TEXT + 2, DIM, "YOU HAVE %s.", mm6_update_own());
        if (can() && !S.no_browser) put_mid(HELP, DIM, mm6_tr("YOUR SAVES STAY AS THEY ARE."));
    } else if (S.mode == M_BUSY) {
        if (state == MM6_UP_BUSY && fraction >= 0) {
            put_mid(TEXT + 2, WHITE, mm6_tr("DOWNLOADING"));
            snprintf(text, sizeof text, "%.1f / %.1f MB", fraction * mm6_update_size() / (1 << 20), mm6_update_size() / (1 << 20));
            put_mid(BAR + 4, DIM, text);
        } else put_text(TEXT + 2, WHITE, words(text));
        for (int i = 0; i < UNITS / 2; ++i) s_nt[BAR * 32 + 9 + i] = (uint8_t)(BAR_TILE + (S.units >= 2 * i + 2 ? 2 : S.units == 2 * i + 1));
        if (mm6_selfupdate_can_stop()) put_mid(HELP, DIM, mm6_tr("B:STOP"));
    } else if (S.mode == M_FAILED) {
        put_text(TEXT - 1, WHITE, words(text));
    } else if (S.mode == M_NOW) {
        put_version(TEXT, WHITE, "THIS IS NOW VERSION %s.", mm6_update_own());
    }
    if (S.no_browser) put_text(HELP - 2, DIM, mm6_tr("NO BROWSER OPENED. LOOK ON GITHUB FOR MEGAMANNESREMIX."));
    uint8_t c[MAX_ROWS];
    const int n = choices(c);
    for (int i = 0; i < n; ++i) {
        put(MENU + 2 * i, CURSOR + 2, i == S.row ? BRIGHT : WHITE, mm6_tr(k_choice[c[i]]));
        if (i == S.row) put(MENU + 2 * i, CURSOR, BRIGHT, ">");
    }
    for (int i = 0; i < 64; ++i) s_nt[0x3C0 + i] = (uint8_t)(i / 8 == HEAD / 4 ? 0x50 : i / 8 == BAR / 4 && S.mode == M_BUSY ? 0xA0 : 0);   /* (rows 2-3; 14-15) */
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    for (int i = 0; i < NT_BYTES; i += 32) if (!ci || len < NT_BYTES || memcmp(ci + i, s_nt + i, 32)) cyc_mod_ciram_upload((size_t)i, s_nt + i, 32);
    if (mm6_lang() != MM6_LANG_ENGLISH) for (int i = 0; i < ROWS * 32; ++i) mm6_words_letter(i, s_ja[i].letter, s_ja[i].mark, 0, s_ja[i].color);
}
static void set_palette(void)
{
    static const uint8_t pal[PAL_BYTES] = {0x0F, 0x10, 0x30, 0x28,    /* grey, white, yellow */
                                           0x0F, 0x10, 0x21, 0x28,    /* the heading */
                                           0x0F, 0x01, 0x30, 0x28,    /* the energy: empty, its light, full */
                                           0x0F, 0x10, 0x30, 0x28};
    for (int i = 0; i < PAL_BYTES; ++i) W(PAL_BUF + i, pal[i]);
    W(PAL_DIRTY, 1);
}

/* ---- open / close ---------------------------------------------------------------------------------------------- */
int mm6_upscreen_is_open(void) { return S.open; }
int mm6_upscreen_holds(void) { return S.open || s_hold; }
void mm6_upscreen_due(void)
{
    S.open = 0; s_hold = 0; s_wait = 0;
    s_due = !cyc_mod_isolated() && (!cyc_mod_headless() || fake() || mm6_update_test());
    static int s_times;
    if (fake_is("back") && !s_times++) s_due = 0;
    if (s_due && !fake()) mm6_update_begin();           /* (a window's start has done it, unless the launcher's box was off then) */
}
static void mode(int m) { S.mode = (uint8_t)m; S.row = 0; S.t = 0; S.deaf = DEAF; S.units = S.unit_t = S.last = S.no_browser = 0; }
static void open_screen(int m)
{
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!chr || len < CHR_BYTES) return;
    memcpy(S.chr, chr, CHR_BYTES);
    const uint8_t *ci = cyc_ppu_ciram(&len);
    if (!ci || len < NT_BYTES) return;
    memcpy(S.nt, ci, NT_BYTES);
    mm6_words_aside();
    for (int i = 0; i < PAL_BYTES; ++i) S.pal[i] = R(PAL_BUF + i);
    S.version = SS_VERSION; S.open = 1;
    mode(m);
    load_tiles();
    set_palette();
    draw();
}
static void close_screen(void)
{
    for (int i = 0; i < CHR_BYTES; ++i) cyc_mod_chr_poke((uint16_t)i, S.chr[i]);
    cyc_mod_ciram_upload(0, S.nt, NT_BYTES);
    mm6_words_back();
    for (int i = 0; i < PAL_BYTES; ++i) W(PAL_BUF + i, S.pal[i]);
    W(PAL_DIRTY, 1);
    S.open = 0;
}
int mm6_upscreen_title(void)
{
    static int s_told;                                  /* the new version has said that it is the new one */
    if (cyc_mod_isolated()) return 0;
    if (S.open) return 1;
    s_hold = 0;
    if (!s_due) return 0;
    if (mm6_net_locked()) { s_due = 0; return 0; }
    if (!fake() && mm6_update_asking() && s_wait < WAIT) { ++s_wait; s_hold = 1; return 1; }
    s_due = 0;                                          /* (an answer that comes later: the next time the title begins) */
    char text[260];
    float fraction;
    const int state = now(text, sizeof text, &fraction);
    const char *version = offer();
    if (state == MM6_UP_BUSY || state == MM6_UP_CLOSE) open_screen(M_BUSY);         /* (a state was loaded over the screen: it goes on) */
    else if (state == MM6_UP_FAILED) open_screen(M_FAILED);
    else if (version && strcmp(version, s_offered) && !fake_is("now")) open_screen(M_OFFER);
    else if (state == MM6_UP_DONE && !s_told) { s_told = 1; open_screen(M_NOW); }
    return S.open;
}

/* ---- each frame ------------------------------------------------------------------------------------------------- */
static void choose(int what)
{
    W(0xDC, SFX_OK);
    switch (what) {
    case C_UPDATE: case C_AGAIN:
        mode(M_BUSY);
        if (!fake()) mm6_update_install();
        return;
    case C_SKIP:
        if (!fake()) mm6_update_skip(offer());
        break;
    case C_NEWS: case C_PAGE:
        S.no_browser = fake() || !mm6_update_page();
        S.t = 0;
        return;
    default: break;
    }
    if (S.mode != M_NOW && offer()) snprintf(s_offered, sizeof s_offered, "%s", offer());
    close_screen();
}
static void busy(int state, float fraction, uint8_t pressed)
{
    if (pressed & PAD_B && mm6_selfupdate_can_stop()) { W(0xDC, SFX_OK); mm6_selfupdate_stop(); }
    if (state == MM6_UP_FAILED) { mode(M_FAILED); return; }
    if (state == MM6_UP_IDLE) { mode(M_OFFER); return; }        /* stopped; on Android also when its installer was closed */
    const int want = fraction >= 0 && state == MM6_UP_BUSY ? (int)(fraction * UNITS) : state == MM6_UP_CLOSE ? UNITS : S.units;
    if (S.units < want && ++S.unit_t >= UNIT_FRAMES) { S.unit_t = 0; ++S.units; W(0xDC, SFX_UNIT); }
    if (state == MM6_UP_CLOSE && S.units >= UNITS && S.last < LAST && ++S.last == LAST) mm6_update_restart();
}
void mm6_upscreen_title_frame(uint8_t pressed)
{
    if (!S.open || cyc_mod_isolated()) return;
    W(0x05F6, 0x40); W(0x05DF, 6);                       /* MM6's demo timer held, its cursor and sprites away (as mm6_options.c) */
    W(CURSOR_Y, 0xF8);
    for (int i = 0; i < 64; ++i) W(0x0200 + 4 * i, 0xF8);
    char text[260];
    float fraction;
    const int state = now(text, sizeof text, &fraction);
    if (S.t < 0xFFFF) ++S.t;
    if (S.deaf) { S.deaf = R(0x40) | pressed ? DEAF : (uint8_t)(S.deaf - 1); pressed = 0; }
    if (S.mode == M_BUSY) busy(state, fraction, pressed);
    else if ((S.mode == M_OFFER && !offer()) || (S.mode == M_FAILED && state != MM6_UP_FAILED) || (S.mode == M_NOW && state != MM6_UP_DONE)) close_screen();   /* a loaded state */
    else {
        uint8_t c[MAX_ROWS];
        const int n = choices(c);
        if (S.row >= n) S.row = 0;
        if (pressed & (PAD_UP | PAD_DOWN | PAD_SELECT)) {
            S.row = (uint8_t)((S.row + (pressed & PAD_UP ? n - 1 : 1)) % n);
            S.t = 0;
            W(0xDC, SFX_CURSOR);
        } else if (pressed & PAD_A) choose(c[S.row]);
        else if (pressed & PAD_B) choose(C_LATER);
        else if (S.mode == M_NOW && S.t >= NOW_FRAMES) close_screen();
    }
    if (S.open) draw();
}

/* ---- savestate ---------------------------------------------------------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    if (!S.open) return 0;
    if (cap < (int)sizeof S) return -1;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len)
{
    return !len || (in && len == (int)sizeof S && in[0] == SS_VERSION && in[1] == 1 && in[2] < MODES && in[3] < MAX_ROWS && in[5] <= UNITS);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) memcpy(&S, in, sizeof S); else S.open = 0;
    s_hold = 0;
    return 1;
}
void mm6_upscreen_register(void)
{
    nes_mod_register_savestate_hook("mm6.update", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.update", ss_valid);
}

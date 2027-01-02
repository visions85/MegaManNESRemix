/* [JB] The jukebox (user, 2026-12-26: "a jukebox mode to the main menu. It should allow shuffling and custom play queue").
 *
 * The title menu's JUKEBOX row (mm6_save.c) opens it over the title, whichever game's title that is: a list of every song of
 * the nine games, a player, and a queue of the player's own. Notes: tools/crossover/JUKEBOX.md.
 *
 * Pages (Left / Right): QUEUE, ALL, one per game. A plays the song under the cursor and then the rest of that page (again: pause);
 * START puts it into the queue or takes it out; on the QUEUE page START picks it up to move it (B takes it out). SELECT goes to
 * the player's buttons: previous, play, next, add the page to the queue / clear the queue, shuffle, repeat. B leaves.
 *
 * What plays next: `order`, made from the page a song was started on; with shuffle a Fisher-Yates shuffle of it with the chosen
 * song first. Short tunes that end (GAME START, STAGE CLEAR: under 12 s) play when they are chosen or in the queue, and are
 * passed over when a whole page plays. A song that loops plays at least twice and up to a minute (eight times at most), then fades; with
 * REPEAT ONE it goes on for ever.
 *
 * The sound is mm6_music.c's (mm6_music_juke_*): a player of its own, so the title's music waits where it is. The picture is
 * MM6's menu font in BG tiles, as mm6_options.c: the title's tiles, names and palettes are kept and put back.
 * State: savestate record "mm6.jukebox" (empty while it is closed). The queue, shuffle and repeat are also in the settings
 * file beside the save. */
#include "mm6_words.h"
#include "mm6_jukebox.h"
#include "mm6_lang.h"
#include "mm6_music.h"
#include "mm6_net.h"
#include "mm6_options.h"
#include "mm6_save.h"
#include "cyc_core.h"
#include "cyc_input.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include "logical_input.h"
#include "mod_savestate.h"
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

typedef struct { uint8_t game, id; uint16_t intro, loop; const char *name; } Song;
static const Song k_song[] = {
#include "mm6_jukebox_songs.h"
};
enum { SONGS = sizeof k_song / sizeof k_song[0], NONE = 0xFFFF };
typedef uint16_t SongNo;                                /* (a byte till MM7's came) */

enum { PAD_RIGHT = 0x01, PAD_LEFT = 0x02, PAD_DOWN = 0x04, PAD_UP = 0x08, PAD_START = 0x10, PAD_SELECT = 0x20, PAD_B = 0x40, PAD_A = 0x80 };
enum { SFX_CURSOR = 0x32, SFX_OK = 0x33, CURSOR_Y = 0x04CD, PAL_BUF = 0x0360, PAL_DIRTY = 0x46 };
enum { CHR_BYTES = 0x1000, NT_BYTES = 0x400, PAL_BYTES = 16 };
enum { T_QUEUE, T_ALL, T_GAMES, TABS = T_GAMES + 9 };
static const uint8_t k_game[9] = {1, 2, 3, 4, 5, 6, 7, 9, 10};
enum { F_LIST, F_CARRY, F_BUTTONS };                    /* where the pad goes: the list, a queued song in the hand, the buttons */
enum { B_PREV, B_PLAY, B_NEXT, B_ALL, B_SHUFFLE, B_REPEAT, BUTTONS };
enum { REP_OFF, REP_ALL, REP_ONE, REPS };
enum { MSG_NONE, MSG_ADDED, MSG_TAKEN, MSG_CLEARED, MSG_SURE, MSG_ALL_IN, MSGS };
enum { FADE = 240, TAIL = 40, JINGLE = 12 * 60, LONG = 60 * 60, MSG_FRAMES = 90, STORE_FRAMES = 60, RESTART = 180 };
enum { LIST_ROW = 8, LIST_ROWS = 11 };

static struct {
    uint8_t version, open, tab, focus, button;
    uint8_t shuffle, repeat;
    uint8_t paused, src;                                /* the page the song was started on */
    SongNo now;                                         /* the song on (NONE) */
    uint16_t n, at;                                     /* order's length, and where in it `now` is */
    uint16_t queued;                                    /* the queue's length */
    uint8_t msg, msg_t, dirty;                          /* the help line's message; frames until the settings are written */
    uint8_t hold, pad;                                  /* Up / Down held; the shoulder buttons before */
    uint16_t cur[TABS];
    uint16_t fade;                                      /* frames left of the fade-out */
    uint32_t t, seed;                                   /* frames since the song began */
    SongNo queue[SONGS], order[SONGS];
    uint8_t pal[PAL_BYTES], nt[NT_BYTES], chr[CHR_BYTES];   /* the title's */
} S;
enum { SS_VERSION = 2 };
static int s_loaded;                                    /* the settings were read into S (they stay while it is closed) */

/* ---- the lists ------------------------------------------------------------------------------------------- */
static int ready(int song) { return mm6_music_juke_ready(k_song[song].game); }
static int in_queue(int song) { for (int i = 0; i < S.queued; ++i) if (S.queue[i] == song) return i + 1; return 0; }
static int tab_live(int tab) { return tab < T_GAMES || mm6_music_juke_ready(k_game[tab - T_GAMES]); }
/* the page's songs into out (SONGS of them): their number */
static int page(int tab, SongNo *out)
{
    int n = 0;
    if (tab == T_QUEUE) { memcpy(out, S.queue, S.queued * sizeof *out); return S.queued; }
    for (int i = 0; i < SONGS; ++i) if (ready(i) && (tab == T_ALL || k_song[i].game == k_game[tab - T_GAMES])) out[n++] = (SongNo)i;
    return n;
}
static int jingle(int song) { return !k_song[song].loop && k_song[song].intro < JINGLE; }
/* frames it plays before the fade (or its end) */
static unsigned play_length(const Song *s)
{
    unsigned loops = 2;
    if (!s->loop) return s->intro + TAIL;
    while (loops < 8 && s->intro + loops * s->loop < LONG) ++loops;
    return s->intro + loops * s->loop;
}

/* ---- playing --------------------------------------------------------------------------------------------- */
static unsigned rnd(unsigned n) { S.seed ^= S.seed << 13; S.seed ^= S.seed >> 17; S.seed ^= S.seed << 5; return S.seed % n; }
static void shuffle_from(int first)                     /* order[first..] */
{
    for (int i = S.n - 1; i > first; --i) {
        const int j = first + (int)rnd((unsigned)(i - first + 1));
        const SongNo v = S.order[i];
        S.order[i] = S.order[j]; S.order[j] = v;
    }
}
/* the order anew from its page, `now` in its place (shuffled: first) */
static void make_order(void)
{
    SongNo all[SONGS];
    const int n = page(S.src, all);
    S.n = 0; S.at = 0;
    for (int i = 0; i < n; ++i) {
        if (!ready(all[i]) || (S.src != T_QUEUE && jingle(all[i]) && all[i] != S.now)) continue;
        if (all[i] == S.now) S.at = S.n;
        S.order[S.n++] = all[i];
    }
    if (S.now != NONE && S.n < SONGS && (!S.n || S.order[S.at] != S.now)) {   /* it was taken out of the queue: the rest follows it */
        memmove(S.order + 1, S.order, S.n * sizeof *S.order);
        S.order[0] = S.now; ++S.n;
    }
    if (!S.shuffle || S.n < 2) return;
    if (S.now == NONE) { shuffle_from(0); return; }
    S.order[S.at] = S.order[0]; S.order[0] = S.now; S.at = 0;
    shuffle_from(1);
}
static void play(int song)
{
    SongNo list[SONGS];
    const int n = page(S.tab, list);
    if (S.focus != F_CARRY && S.now != NONE && S.cur[S.tab] < n && list[S.cur[S.tab]] == S.now)   /* the cursor was on the song before: it goes along */
        for (int i = 0; i < n; ++i) if (list[i] == song) { S.cur[S.tab] = (uint16_t)i; break; }
    S.now = (SongNo)song; S.t = 0; S.fade = 0; S.paused = 0;
    mm6_music_juke_play(k_song[song].game, k_song[song].id);
}
static void stop(void) { S.now = NONE; S.t = 0; S.fade = 0; S.paused = 0; S.n = S.at = 0; mm6_music_juke_stop(); }
static void start_page(int tab, int song)
{
    S.src = (uint8_t)tab;
    play(song);
    make_order();
}
static void pause(int on) { S.paused = (uint8_t)on; mm6_music_juke_pause(on); }
/* the next song (step 1) or the one before (-1); by hand it goes round at the ends */
static void skip(int step, int by_hand)
{
    if (!S.n) { stop(); return; }
    int at = S.at + step;
    if (at < 0) at = S.n - 1;
    else if (at >= S.n) {
        if (!by_hand && S.repeat == REP_OFF) { stop(); return; }
        const SongNo last = S.now;                      /* another round, from the page as it is now */
        S.now = NONE; make_order(); S.now = last;
        if (!S.n) { stop(); return; }
        if (S.shuffle && S.n > 1 && S.order[0] == last) { S.order[0] = S.order[S.n - 1]; S.order[S.n - 1] = last; }
        at = 0;
    }
    S.at = (uint16_t)at;
    play(S.order[at]);
}
static void go_back(void)
{
    if (S.t > RESTART || S.n < 2) play(S.now); else skip(-1, 1);
}
void mm6_jukebox_settings_begin(void) { if (!S.open) { S.queued = S.shuffle = 0; S.repeat = REP_ALL; } s_loaded = 1; }
static void scan(void);
void mm6_jukebox_frame_end(void)
{
    if (cyc_mod_isolated()) return;
    if (getenv("MM6_JUKE_SCAN") && cyc_ring_frame == 600) scan();
    if (!S.open) return;
    if (S.dirty && !--S.dirty) mm6_save_settings_store();
    if (S.now == NONE || S.paused) return;
    const Song *s = &k_song[S.now];
    ++S.t;
    if (s->loop) {
        if (S.fade) { if (--S.fade) return; }
        else {
            if (S.repeat != REP_ONE && S.t >= play_length(s)) { S.fade = FADE; mm6_music_juke_fade(FADE); }
            return;
        }
    } else if (S.t < play_length(s)) return;
    if (S.repeat == REP_ONE) play(S.now); else skip(1, 0);
}

/* ---- the queue --------------------------------------------------------------------------------------------- */
static void changed(void) { S.dirty = STORE_FRAMES; }
static void say(int msg) { S.msg = (uint8_t)msg; S.msg_t = MSG_FRAMES; }
/* the play order follows the queue while the queue plays: a new song last (shuffled: anywhere ahead) */
static void add(int song)
{
    if (S.queued >= SONGS || in_queue(song)) return;
    S.queue[S.queued++] = (SongNo)song;
    changed();
    if (S.now == NONE || S.src != T_QUEUE || !ready(song) || S.n >= SONGS) return;
    int i = S.shuffle ? S.at + 1 + (int)rnd((unsigned)(S.n - S.at)) : S.n;
    memmove(S.order + i + 1, S.order + i, (size_t)(S.n - i) * sizeof *S.order);
    S.order[i] = (SongNo)song;
    ++S.n;
}
static void take_out(int i)                             /* the queue's i-th; if it plays, it plays to its end */
{
    const int song = S.queue[i];
    memmove(S.queue + i, S.queue + i + 1, (size_t)(S.queued - i - 1) * sizeof *S.queue);
    --S.queued;
    if (S.cur[T_QUEUE] >= S.queued && S.cur[T_QUEUE]) --S.cur[T_QUEUE];
    changed();
    if (S.now == NONE || S.src != T_QUEUE || song == S.now) return;
    for (int k = 0; k < S.n; ++k) {
        if (S.order[k] != song) continue;
        memmove(S.order + k, S.order + k + 1, (size_t)(S.n - k - 1) * sizeof *S.order);
        --S.n;
        if (k < S.at) --S.at;
        break;
    }
}
static void reorder(void) { changed(); if (S.now != NONE && S.src == T_QUEUE && !S.shuffle && in_queue(S.now)) make_order(); }

/* ---- the picture ---------------------------------------------------------------------------------------------- */
enum { DIM = 1, WHITE = 2, BRIGHT = 3 };                /* colours: the font is loaded in all three */
/* pictures among the characters */
#define NOTE "\1"
#define DOT "\2"
#define PLAY "\3"
#define PAUSE "\4"
#define PREV "\5"
#define NEXT "\6"
#define UP "\7"
#define DOWN "\x08"
#define CHARS NOTE DOT PLAY PAUSE PREV NEXT UP DOWN ">ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-:.'/?"
static const uint8_t k_icon[8][8] = {
    {0x0C, 0x0E, 0x0B, 0x09, 0x08, 0x38, 0x78, 0x30}, {0x00, 0x00, 0x18, 0x3C, 0x3C, 0x18, 0x00, 0x00},
    {0x60, 0x70, 0x78, 0x7C, 0x78, 0x70, 0x60, 0x00}, {0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x00},
    {0x62, 0x66, 0x6E, 0x7E, 0x6E, 0x66, 0x62, 0x00}, {0x46, 0x66, 0x76, 0x7E, 0x76, 0x66, 0x46, 0x00},
    {0x00, 0x00, 0x10, 0x38, 0x7C, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x7C, 0x38, 0x10, 0x00, 0x00, 0x00},
};
enum { N_CHARS = sizeof CHARS - 1, BAR_TILE = 1 + 3 * N_CHARS };
_Static_assert(BAR_TILE + 9 <= 256, "the tiles fit one pattern table");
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
        if (i < 8) memcpy(g, k_icon[i], 8); else (void)mm6_options_glyph(CHARS[i], g);
        for (int c = DIM; c <= BRIGHT; ++c) poke_tile(tile(CHARS[i], c), c & 1 ? g : none, c & 2 ? g : none);
    }
    for (int k = 0; k <= 8; ++k) {                      /* the time bar: k pixels of a cell done (colour 3), the rest colour 1 */
        uint8_t lo[8] = {0}, hi[8] = {0};
        for (int y = 2; y < 6; ++y) { lo[y] = 0xFF; hi[y] = (uint8_t)(0xFF00 >> k); }
        poke_tile(BAR_TILE + k, lo, hi);
    }
}
/* What is drawn on: 30 rows of w tiles. The console's 32 columns go into the nametable. [WIDE] A widescreen picture has a sheet of
 * its own (mm6_jukebox_wide_paint): `lists` columns of the page's songs side by side, then `sides` panes beside them. */
enum { ROWS = 30, WIDE_COLS = 108, SIDE_W = 23, PLAYER_ROW = LIST_ROW + LIST_ROWS + 1 };
enum { P_QUEUE, P_NEXT };                               /* the panes: the queue, what plays next */
typedef struct {
    uint8_t *t;
    Mm6Letter *ja;                                      /* letters without tiles: Japanese ones, accents (0 none: the tile), their colours << 24 */
    int w, x;                                           /* columns; the first list's */
    int lists, list_w, mark, name, arrow;               /* a list's width, and its parts' columns */
    int both;                                           /* the lists of several games show game and time */
    int sides, side_w;
    uint8_t what[2];
} Sheet;
/* the list's songs: a row each, in Japanese every other one (the dots over the letters need the room) */
static int pitch(void) { return mm6_lang() == MM6_LANG_JAPANESE ? 2 : 1; }
static int songs_shown(void) { return (LIST_ROWS + pitch() - 1) / pitch(); }
static int width_of(const char *s) { return mm6_lang_cells(mm6_tr(s), 0); }
static void put(Sheet *c, int row, int col, int color, const char *s)
{
    int l, mark;
    for (s = mm6_tr(s); col < c->w && (l = mm6_lang_next(&s, &mark)) != 0; ++col) if (col >= 0) {
        if (l < 128) l = mm6_lang_wide(l, tile((char)l, color) != 0);
        c->t[row * c->w + col] = l < 128 ? tile((char)l, color) : 0;
        c->ja[row * c->w + col] = l < 128 ? 0 : (Mm6Letter)l | (Mm6Letter)mark << 16 | (Mm6Letter)color << 24;
    }
}
static void put_right(Sheet *c, int row, int end, int color, const char *s) { put(c, row, end - width_of(s), color, s); }
static void put_mid(Sheet *c, int row, int color, const char *s) { put(c, row, (c->w - width_of(s)) / 2, color, s); }
static int row_palette(int row) { return row / 2 == 1 ? 1 : row / 2 == PLAYER_ROW / 2 ? 2 : 0; }   /* (a pair of rows each: the attributes) */
static void clock_text(char *out, size_t cap, unsigned frames) { const unsigned s = frames * 10 / 601; snprintf(out, cap, "%u:%02u", s / 60, s % 60); }
/* ON_IT: the same text with what is on the button, where it is no Start */
#ifdef __SWITCH__
#define START_TEXT(start, on_it) (mm6_lang() == MM6_LANG_ENGLISH ? on_it : start)
#else
#define START_TEXT(start, on_it) start
#endif
static const char *help(void)
{
    static const char *const k_msg[MSGS] = {"", "ADDED TO THE QUEUE", "TAKEN OUT OF THE QUEUE", "THE QUEUE IS EMPTY NOW", "SURE? A: CLEAR THE QUEUE", "ALL OF THEM ARE QUEUED"};
    if (S.msg_t) return k_msg[S.msg];
    switch (S.focus) {
    case F_CARRY: return "UP/DOWN:MOVE A:DROP B:REMOVE";
    case F_BUTTONS: return "A:CHOOSE B:BACK";
    default:
        if (S.tab == T_QUEUE) return S.queued ? START_TEXT("A:PLAY START:MOVE SELECT:MENU", "A:PLAY PLUS:MOVE MINUS:MENU") : "LEFT/RIGHT:PAGE B:EXIT";
        return START_TEXT("A:PLAY START:QUEUE SELECT:MENU", "A:PLAY PLUS:QUEUE MINUS:MENU");
    }
}
static void draw_list(Sheet *c)
{
    SongNo list[SONGS];
    char text[64];
    const int n = page(S.tab, list), cur = S.cur[S.tab], rows = songs_shown(), shown = rows * c->lists, step = c->list_w + 2;
    const int last = c->x + (c->lists - 1) * step;
    snprintf(text, sizeof text, mm6_tr(n == 1 ? "%d SONG" : "%d SONGS"), n);
    put_right(c, LIST_ROW - 2, last + c->list_w + (c->lists == 1 && !c->sides), DIM, text);
    if (S.tab < T_GAMES) snprintf(text, sizeof text, "%s", S.tab == T_QUEUE ? "YOUR QUEUE" : "ALL GAMES");
    else snprintf(text, sizeof text, "MEGA MAN %d", k_game[S.tab - T_GAMES]);
    put(c, LIST_ROW - 2, c->x + 1, WHITE, text);
    if (!n) {
        put(c, LIST_ROW + 3, c->x + 5, DIM, "THE QUEUE IS EMPTY.");
        put(c, LIST_ROW + 5, c->x + (c->sides ? 0 : 2), DIM, START_TEXT("FIND A SONG AND PRESS START.", "FIND A SONG AND PRESS PLUS."));
        return;
    }
    int top = cur - shown / 2;
    if (top > n - shown) top = n - shown;
    if (top < 0) top = 0;
    for (int i = 0; i < shown && top + i < n; ++i) {
        const int song = list[top + i], row = LIST_ROW + i % rows * pitch(), here = top + i == cur, x = c->x + i / rows * step;
        const int color = !ready(song) ? DIM : here && S.focus != F_BUTTONS ? BRIGHT : WHITE;
        if (song == S.now) put(c, row, x + c->mark, BRIGHT, S.paused ? PAUSE : NOTE);
        else if (S.tab != T_QUEUE && in_queue(song)) put(c, row, x + c->mark, DIM, DOT);
        if (here) put(c, row, x + (S.focus == F_CARRY), S.focus == F_BUTTONS ? DIM : BRIGHT, ">");
        put(c, row, x + c->name, color, k_song[song].name);
        clock_text(text, sizeof text, k_song[song].intro + k_song[song].loop);
        if (S.tab >= T_GAMES || c->both) put_right(c, row, x + c->list_w, DIM, text);
        snprintf(text, sizeof text, "MM%d", k_song[song].game);
        if (S.tab < T_GAMES) put_right(c, row, x + c->list_w - 5 * c->both, DIM, text);
    }
    if (top) put(c, LIST_ROW, last + c->arrow, DIM, UP);
    if (top + shown < n) put(c, LIST_ROW + LIST_ROWS - 1, last + c->arrow, DIM, DOWN);
}
static void draw_player(Sheet *c)
{
    enum { ROW = PLAYER_ROW };
    static const char *const k_repeat[REPS] = {"REPEAT OFF", "REPEAT ALL", "REPEAT ONE"};
    char text[24];
    unsigned done = 0, total = 0;
    const int edge = c->x + 1, cells = c->w - 2 * edge - 10, mid = (c->w - 32) / 2;
    if (S.now == NONE) put(c, ROW, edge, WHITE, "NOTHING IS PLAYING");
    else {
        const Song *s = &k_song[S.now];
        snprintf(text, sizeof text, width_of(s->name) > 16 && c->w == 32 ? "MM%d" : "MEGA MAN %d", s->game);
        put(c, ROW, edge, WHITE, s->name);
        put_right(c, ROW, c->w - edge, BRIGHT, text);
        done = S.t; total = play_length(s) + (s->loop ? FADE : 0);
        if (s->loop && S.fade) done = total - S.fade;
        else if (s->loop && S.repeat == REP_ONE) { total = s->intro + s->loop; if (done >= s->intro) done = s->intro + (done - s->intro) % s->loop; }
        if (done > total) done = total;
        clock_text(text, sizeof text, done); put(c, ROW + 1, edge, WHITE, text);
        clock_text(text, sizeof text, total); put_right(c, ROW + 1, c->w - edge, WHITE, text);
    }
    const unsigned px = total ? done * (unsigned)(cells * 8) / total : 0;
    for (unsigned i = 0; i < (unsigned)cells; ++i) c->t[(ROW + 1) * c->w + edge + 5 + (int)i] = (uint8_t)(BAR_TILE + (px >= i * 8 + 8 ? 8 : px > i * 8 ? px - i * 8 : 0));
    static const struct { uint8_t row, col; } k_at[BUTTONS] = {{ROW + 3, 3}, {ROW + 3, 6}, {ROW + 3, 9}, {ROW + 3, 13}, {ROW + 5, 3}, {ROW + 5, 18}};
    for (int b = 0; b < BUTTONS; ++b) {
        const char *s = b == B_PREV ? PREV : b == B_PLAY ? S.now != NONE && !S.paused ? PAUSE : PLAY : b == B_NEXT ? NEXT : b == B_ALL ? S.tab == T_QUEUE ? "CLEAR THE QUEUE" : "QUEUE THEM ALL"
                      : b == B_SHUFFLE ? S.shuffle ? "SHUFFLE ON" : "SHUFFLE OFF" : k_repeat[S.repeat];
        const int here = S.focus == F_BUTTONS && S.button == b;
        put(c, k_at[b].row, mid + k_at[b].col, here ? BRIGHT : WHITE, s);
        if (here) put(c, k_at[b].row, mid + k_at[b].col - 1, BRIGHT, ">");
    }
}
/* [WIDE] the songs after the one that plays, into out (SONGS of them): their number. With shuffle the next round is not known yet. */
static int coming(SongNo *out)
{
    int n = 0;
    if (S.now == NONE || S.repeat == REP_ONE) return 0;
    for (int i = S.at + 1; i < S.n; ++i) out[n++] = S.order[i];
    for (int i = 0; S.repeat == REP_ALL && !S.shuffle && i <= S.at && i < S.n; ++i)   /* (as make_order) */
        if (S.src == T_QUEUE ? in_queue(S.order[i]) : !jingle(S.order[i])) out[n++] = S.order[i];
    return n;
}
static void draw_side(Sheet *c, int x, int what)
{
    SongNo list[SONGS];
    char text[24];
    const int n = what == P_QUEUE ? page(T_QUEUE, list) : coming(list);
    put(c, LIST_ROW - 2, x, WHITE, what == P_QUEUE ? "YOUR QUEUE" : "COMING UP");
    if (what == P_QUEUE && n) { snprintf(text, sizeof text, "%d", n); put_right(c, LIST_ROW - 2, x + c->side_w, DIM, text); }
    if (!n) {
        const char *s = what == P_QUEUE ? "NOTHING YET." : S.now == NONE ? "NOTHING IS ON." : S.repeat == REP_ONE ? "THIS SONG AGAIN." : "THE END.";
        put(c, LIST_ROW, x, DIM, s);
        if (what == P_QUEUE) put(c, LIST_ROW + pitch(), x, DIM, START_TEXT("START: ADD A SONG", "PLUS: ADD A SONG"));
        return;
    }
    const int rows = songs_shown();
    int top = 0;                                        /* the queue: the song that plays from it, else its end, where songs come in */
    if (what == P_QUEUE && n > rows) {
        const int at = S.now != NONE && S.src == T_QUEUE && !S.msg_t ? in_queue(S.now) : 0;
        top = at ? at - 1 - rows / 2 : n - rows;
        if (top > n - rows) top = n - rows;
        if (top < 0) top = 0;
    }
    for (int i = 0; i < rows && top + i < n; ++i) {
        const int row = LIST_ROW + i * pitch();
        const int song = list[top + i], len = width_of(k_song[song].name);
        put(c, row, x, song == S.now && what == P_QUEUE ? BRIGHT : DIM, k_song[song].name);
        snprintf(text, sizeof text, "MM%d", k_song[song].game);
        if (len + 1 + (int)strlen(text) <= c->side_w) put_right(c, row, x + c->side_w, DIM, text);
    }
    if (top) put(c, LIST_ROW, x + c->side_w, DIM, UP);
    if (top + rows < n) put(c, LIST_ROW + LIST_ROWS - 1, x + c->side_w, DIM, DOWN);
}
static void draw_sheet(Sheet *c)
{
    static const char *const k_tab[2][TABS] = {{"QUEUE", "ALL", "1", "2", "3", "4", "5", "6", "7", "9", "10"}, {"QUEUE", "ALL", "MM1", "MM2", "MM3", "MM4", "MM5", "MM6", "MM7", "MM9", "MM10"}};
    const char *const *name = k_tab[c->w > 32];
    int col = 0;
    memset(c->t, 0, (size_t)(ROWS * c->w)); memset(c->ja, 0, (size_t)(ROWS * c->w) * sizeof *c->ja);
    put_mid(c, 2, WHITE, "JUKEBOX");
    for (int t = 0; t < TABS; ++t) if (tab_live(t)) col += width_of(name[t]) + 1;
    col = c->w > 32 ? (c->w - col + 1) / 2 : 3 - mm6_lang_spanish();   /* (TODO is a cell more) */
    for (int t = 0; t < TABS; ++t) {
        if (!tab_live(t)) continue;
        put(c, 4, col, t == S.tab ? BRIGHT : DIM, name[t]);
        col += width_of(name[t]) + 1;
    }
    draw_list(c);
    for (int i = 0; i < c->sides; ++i) draw_side(c, c->x + c->lists * (c->list_w + 2) + i * (c->side_w + 1), c->what[i]);
    draw_player(c);
    put_mid(c, 27, S.msg_t ? BRIGHT : DIM, help());
}
static void draw(void)
{
    uint8_t nt[NT_BYTES] = {0};
    Mm6Letter ja[ROWS * 32];
    Sheet c = {.t = nt, .ja = ja, .w = 32, .x = 1, .lists = 1, .list_w = 28, .mark = 2, .name = 4, .arrow = 29};
    draw_sheet(&c);
    for (int i = 0; i < 64; ++i) nt[0x3C0 + i] = (uint8_t)(row_palette(i / 8 * 4) * 5 | row_palette(i / 8 * 4 + 2) * 5 << 4);
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    for (int i = 0; i < NT_BYTES; i += 32) if (!ci || len < NT_BYTES || memcmp(ci + i, nt + i, 32)) cyc_mod_ciram_upload((size_t)i, nt + i, 32);
    if (mm6_lang() != MM6_LANG_ENGLISH) for (int i = 0; i < ROWS * 32; ++i) mm6_words_letter(i, (int)(ja[i] & 0xFFFF), (int)(ja[i] >> 16 & 0xFF), 0, (int)(ja[i] >> 24));
}
/* [WIDE] The jukebox over a widescreen picture's whole width (user, 2026-12-27): the page's songs, and beside them the queue or
 * what plays next, as much as fits. The presented picture only, as mm6_menu_wide.c: the console's own 32 columns stay
 * underneath, so states and 4:3 do not know about it, and the pad does the same in both. out NULL: is it on the screen? */
int mm6_jukebox_wide_paint(uint32_t *out, int width, int origin)
{
    static uint8_t tiles[ROWS * WIDE_COLS];
    static Mm6Letter ja[ROWS * WIDE_COLS];
    static const struct { uint8_t cols, lists, sides, roomy, any; } k_fit[] = {   /* any: on the QUEUE page too (one pane: what is next) */
        {106, 2, 2, 0, 0}, {100, 2, 1, 1, 1}, {82, 2, 1, 0, 1}, {65, 1, 1, 1, 1}, {48, 1, 1, 0, 1}};
    (void)origin;
    if (!S.open || cyc_mod_isolated()) return 0;
    if (!out) return 1;
    Sheet c = {.t = tiles, .ja = ja, .w = width / 8 > WIDE_COLS ? WIDE_COLS : width / 8, .side_w = SIDE_W};
    int k = 0;
    while (k < 5 && (c.w < k_fit[k].cols || (S.tab == T_QUEUE && !k_fit[k].any))) ++k;
    if (k == 5) return 1;                               /* (no room: the console's picture stays) */
    const int roomy = k_fit[k].roomy;
    c.lists = k_fit[k].lists; c.sides = k_fit[k].sides; c.both = roomy;
    c.list_w = roomy ? 33 : 27; c.mark = roomy ? 2 : 1; c.name = roomy ? 4 : 3; c.arrow = c.list_w;
    if (c.w < 53) c.side_w = c.w - 30;                  /* (the longest names lose their game's number) */
    c.x = (c.w - c.lists * (c.list_w + 2) - c.sides * (c.side_w + 1)) / 2;
    c.what[0] = S.tab == T_QUEUE ? P_NEXT : P_QUEUE; c.what[1] = P_NEXT;
    draw_sheet(&c);
    const uint32_t back = cyc_render_color(0), rule = cyc_render_color(9);   /* (9: the bar's dark blue) */
    for (int i = 0; i < width * ROWS * 8; ++i) out[i] = back;
    const int left = (width - c.w * 8) / 2;
    for (int row = 0; row < ROWS; ++row)
        for (int col = 0; col < c.w; ++col) {
            const uint8_t t = tiles[row * c.w + col];
            if (t) cyc_render_tile(out, width, ROWS * 8, left + col * 8, row * 8, (uint16_t)(cyc_render_line_bg_table(row * 8) + t * 16), row_palette(row), 0, NULL, NULL);
        }
    for (int i = 0; i < ROWS * c.w; ++i)
        if (ja[i]) mm6_words_dots(out, width, ROWS * 8, left + i % c.w * 8, i / c.w * 8, ja[i] & 0xFFFFFF, 0xFF000000u | cyc_render_color((uint16_t)(row_palette(i / c.w) * 4 + (int)(ja[i] >> 24))));
    for (int i = 0; i < c.sides; ++i) {                 /* a line before each pane */
        const int x = left + (c.x + c.lists * (c.list_w + 2) + i * (c.side_w + 1)) * 8 - (i ? 2 : 5);
        for (int y = (LIST_ROW - 2) * 8; y < (LIST_ROW + LIST_ROWS) * 8; ++y) if (x >= 0 && x < width) out[y * width + x] = rule;
    }
    return 1;
}
static void set_palette(void)
{
    static const uint8_t pal[PAL_BYTES] = {0x0F, 0x10, 0x30, 0x28,    /* grey, white, yellow */
                                           0x0F, 0x10, 0x21, 0x28,    /* the heading */
                                           0x0F, 0x01, 0x30, 0x21,    /* the song on: the bar's rest, words, the bar */
                                           0x0F, 0x10, 0x30, 0x28};
    for (int i = 0; i < PAL_BYTES; ++i) W(PAL_BUF + i, pal[i]);
    W(PAL_DIRTY, 1);
}

/* ---- open / close ------------------------------------------------------------------------------------------- */
int mm6_jukebox_is_open(void) { return S.open; }
void mm6_jukebox_show(void)
{
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (S.open || mm6_net_locked() || cyc_mod_isolated() || !chr || len < CHR_BYTES) return;
    memcpy(S.chr, chr, CHR_BYTES);
    const uint8_t *ci = cyc_ppu_ciram(&len);
    if (!ci || len < NT_BYTES) return;
    memcpy(S.nt, ci, NT_BYTES);
    mm6_words_aside();
    for (int i = 0; i < PAL_BYTES; ++i) S.pal[i] = R(PAL_BUF + i);
    if (!s_loaded) mm6_jukebox_settings_begin();
    S.version = SS_VERSION; S.open = 1; S.now = NONE; S.paused = 0; S.n = S.at = 0; S.focus = F_LIST; S.button = B_PLAY;
    S.t = 0; S.fade = 0; S.msg_t = S.dirty = S.hold = 0; S.pad = 0xFF; S.src = T_ALL;
    S.tab = S.queued ? T_QUEUE : T_ALL;
    memset(S.cur, 0, sizeof S.cur);
    S.seed = (cyc_ring_frame + 1) * 2654435761u ^ (cyc_mod_headless() ? 0 : mm6_net_clock());
    if (!S.seed) S.seed = 1;
    mm6_music_juke_open();
    load_tiles();
    set_palette();
    draw();
}
static void close_screen(void)
{
    mm6_music_juke_close();
    for (int i = 0; i < CHR_BYTES; ++i) cyc_mod_chr_poke((uint16_t)i, S.chr[i]);
    cyc_mod_ciram_upload(0, S.nt, NT_BYTES);
    mm6_words_back();
    for (int i = 0; i < PAL_BYTES; ++i) W(PAL_BUF + i, S.pal[i]);
    W(PAL_DIRTY, 1);
    if (S.dirty) mm6_save_settings_store();
    S.dirty = 0; S.now = NONE;
    S.open = 0;
}

/* ---- input ------------------------------------------------------------------------------------------------------ */
static void sound(uint8_t id) { if (S.now == NONE || S.paused) W(0x00DC, id); }   /* (nothing over the music) */
static void turn(int step)
{
    do S.tab = (uint8_t)((S.tab + step + TABS) % TABS); while (!tab_live(S.tab));
    sound(SFX_CURSOR);
}
static void choose(const SongNo *list, int n)
{
    const int song = n ? list[S.cur[S.tab]] : NONE;
    if (song == NONE || !ready(song)) return;
    if (song == S.now) pause(!S.paused); else start_page(S.tab, song);
}
static void press_button(const SongNo *list, int n)
{
    switch (S.button) {
    case B_PREV: if (S.now != NONE) go_back(); break;
    case B_NEXT: if (S.now != NONE) skip(1, 1); break;
    case B_PLAY:
        if (S.now != NONE) pause(!S.paused);
        else if (n && S.shuffle) { S.now = NONE; S.src = S.tab; make_order(); if (S.n) play(S.order[0]); }   /* any of them */
        else choose(list, n);
        break;
    case B_ALL:
        if (S.tab == T_QUEUE) {
            if (!S.queued) break;
            if (S.msg_t && S.msg == MSG_SURE) { while (S.queued) take_out(S.queued - 1); say(MSG_CLEARED); }
            else say(MSG_SURE);
        } else {
            for (int i = 0; i < n; ++i) if (!jingle(list[i])) add(list[i]);
            say(MSG_ALL_IN);
        }
        break;
    case B_SHUFFLE: S.shuffle ^= 1; changed(); if (S.now != NONE) make_order(); break;
    default: S.repeat = (uint8_t)((S.repeat + 1) % REPS); changed(); break;
    }
}
static void list_input(uint8_t pressed, int step, const SongNo *list, int n)
{
    uint16_t *cur = &S.cur[S.tab];
    if (S.focus == F_CARRY) {
        if (pressed & PAD_B) { take_out(*cur); say(MSG_TAKEN); S.focus = F_LIST; }
        else if (pressed & (PAD_A | PAD_START | PAD_SELECT)) { S.focus = F_LIST; sound(SFX_OK); }
        else if (step && *cur + step >= 0 && *cur + step < n) {
            const SongNo v = S.queue[*cur];
            S.queue[*cur] = S.queue[*cur + step]; S.queue[*cur + step] = v;
            *cur = (uint16_t)(*cur + step);
            sound(SFX_CURSOR);
            reorder();
        }
        return;
    }
    if (pressed & PAD_B) { W(0x00DC, SFX_OK); close_screen(); return; }
    if (pressed & PAD_SELECT) { S.focus = F_BUTTONS; S.msg_t = 0; sound(SFX_CURSOR); return; }
    if (pressed & (PAD_LEFT | PAD_RIGHT)) { S.msg_t = 0; turn(pressed & PAD_LEFT ? -1 : 1); return; }
    if (!n) return;
    if (step) {
        /* a new press goes round at the ends, a held one stops there */
        int to = *cur + step;
        if (to < 0 || to >= n) { if (!(pressed & (PAD_UP | PAD_DOWN))) return; to = to < 0 ? n - 1 : 0; }
        *cur = (uint16_t)to;
        sound(SFX_CURSOR);
    } else if (pressed & PAD_A) choose(list, n);
    else if (pressed & PAD_START) {
        const int song = list[*cur], at = in_queue(song);
        if (S.tab == T_QUEUE) { S.focus = F_CARRY; S.msg_t = 0; }
        else if (at) { take_out(at - 1); say(MSG_TAKEN); }
        else { add(song); say(MSG_ADDED); }
        sound(SFX_OK);
    }
}
static void buttons_input(uint8_t pressed, const SongNo *list, int n)
{
    if (pressed & (PAD_B | PAD_SELECT)) { S.focus = F_LIST; S.msg_t = 0; sound(SFX_CURSOR); }
    else if (pressed & (PAD_A | PAD_START)) { sound(SFX_OK); press_button(list, n); }
    else if (pressed & (PAD_LEFT | PAD_RIGHT)) { S.button = (uint8_t)((S.button + (pressed & PAD_LEFT ? BUTTONS - 1 : 1)) % BUTTONS); S.msg_t = 0; sound(SFX_CURSOR); }
    else if (pressed & (PAD_UP | PAD_DOWN)) {
        S.button = (uint8_t)(S.button < B_ALL ? B_SHUFFLE : S.button == B_ALL ? B_REPEAT : S.button == B_SHUFFLE ? B_PLAY : B_ALL);
        S.msg_t = 0; sound(SFX_CURSOR);
    }
}
void mm6_jukebox_title_frame(uint8_t pressed)
{
    if (!S.open || cyc_mod_isolated()) return;
    W(0x05F6, 0x40); W(0x05DF, 6);                       /* MM6's demo timer held, its cursor and sprites away (as mm6_options.c) */
    W(CURSOR_Y, 0xF8);
    for (int i = 0; i < 64; ++i) W(0x0200 + 4 * i, 0xF8);
    if (S.msg_t) --S.msg_t;
    SongNo list[SONGS];
    const int n = page(S.tab, list);
    const uint8_t held = (uint8_t)((R(0x40) | pressed) & (PAD_UP | PAD_DOWN));
    int step = pressed & PAD_UP ? -1 : pressed & PAD_DOWN ? 1 : 0;
    if (!held || held == (PAD_UP | PAD_DOWN)) S.hold = 0;
    else {
        if (S.hold < 255) ++S.hold;
        if (!step && S.hold > 18 && (S.hold > 90 ? 1 : S.hold % 4 == 0)) step = held & PAD_UP ? -1 : 1;
        if (S.hold == 255) S.hold = 253;
    }
    const uint8_t pad = (uint8_t)(nes_input_game_buttons(1) & (CYC_GAME_L | CYC_GAME_R)), fresh = (uint8_t)(pad & ~S.pad);
    S.pad = pad;
    if (S.now != NONE && fresh & CYC_GAME_R) skip(1, 1);
    else if (S.now != NONE && fresh & CYC_GAME_L) go_back();
    else if (S.focus == F_BUTTONS) buttons_input(pressed, list, n);
    else list_input(pressed, step, list, n);
    if (S.open) draw();
}

/* ---- the settings file: "jukebox-mode SHUFFLE REPEAT", "jukebox 2:05 9:14 ..." (game:song, eight a line) ------------ */
void mm6_jukebox_settings_line(const char *line)
{
    int a, b, len;
    if (S.open) return;
    if (sscanf(line, "jukebox-mode %d %d", &a, &b) == 2) { S.shuffle = a != 0; S.repeat = (uint8_t)(b >= 0 && b < REPS ? b : REP_ALL); return; }
    if (strncmp(line, "jukebox ", 8)) return;
    unsigned id;
    for (line += 8; sscanf(line, "%d:%x%n", &a, &id, &len) == 2; line += len)
        for (int i = 0; i < SONGS; ++i) if (k_song[i].game == a && k_song[i].id == id && !in_queue(i)) { S.queue[S.queued++] = (SongNo)i; break; }
}
void mm6_jukebox_settings_write(FILE *f)
{
    if (!s_loaded) return;
    if (S.shuffle || S.repeat != REP_ALL) fprintf(f, "jukebox-mode %d %d\n", S.shuffle, S.repeat);
    for (int i = 0; i < S.queued; ++i) fprintf(f, "%s%d:%02X%s", i % 8 ? " " : "jukebox ", k_song[S.queue[i]].game, k_song[S.queue[i]].id, i % 8 == 7 || i + 1 == S.queued ? "\n" : "");
}

/* QA: MM6_JUKE_SCAN=game: its songs' lengths (tools/crossover/jukebox/lengths.py) */
static void scan(void)
{
    const int game = atoi(getenv("MM6_JUKE_SCAN"));
    for (int i = 0; i < SONGS; ++i) {
        unsigned intro = 0, loop = 0;
        int same = -1;
        if (k_song[i].game != game) continue;
        const int ok = mm6_music_juke_scan(game, k_song[i].id, 36000, &intro, &loop, &same);
        fprintf(stderr, "[juke-scan] %d %02X %d %u %u %d %s\n", game, k_song[i].id, ok, intro, loop, same, k_song[i].name);
    }
}

/* ---- savestate ------------------------------------------------------------------------------------------------------ */
static int ss_get(uint8_t *out, int cap)
{
    if (!S.open) return 0;
    if (cap < (int)sizeof S) return -1;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len != (int)sizeof S || in[0] != SS_VERSION) return 0;
    static union { uint8_t b[sizeof S]; __typeof__(S) s; } u;
    memcpy(u.b, in, sizeof u.b);
    int ok = u.s.open == 1 && u.s.tab < TABS && u.s.focus <= F_BUTTONS && u.s.button < BUTTONS && u.s.shuffle <= 1 && u.s.repeat < REPS && u.s.src < TABS &&
             (u.s.now == NONE || u.s.now < SONGS) && u.s.n <= SONGS && u.s.at <= u.s.n && u.s.queued <= SONGS && u.s.msg < MSGS;
    for (int i = 0; ok && i < u.s.queued; ++i) ok = u.s.queue[i] < SONGS;
    for (int i = 0; ok && i < u.s.n; ++i) ok = u.s.order[i] < SONGS;
    for (int i = 0; ok && i < TABS; ++i) ok = u.s.cur[i] < SONGS;
    return ok;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) memcpy(&S, in, sizeof S);
    else S.open = 0;                                    /* (the queue of now stays) */
    return 1;
}
void mm6_jukebox_register(void)
{
    nes_mod_register_savestate_hook("mm6.jukebox", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.jukebox", ss_valid);
}

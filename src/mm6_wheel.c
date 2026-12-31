/* The weapon wheel (issue 29, user 2026-12-28 "build it like the mock-up").
 *
 * The right stick, pushed one of eight ways, opens the wheel around him and the action stands still (user, 2026-12-28; before,
 * the game went on): the eight icons in grey, the one the stick points at in its weapon's colours and framed, its name over it.
 * Let go, he has that weapon and the game goes on. The stick's click is the Mega Buster, the left stick's a favorite tool and,
 * again, the weapon he had before. On the keyboard 1-8, 0 and 9.
 *
 * Standing still: mm6_host.c holds MM6's stage loop at its top (3E:CD52), as the pause menu holds it from within: no object, no
 * scrolling, the sprites sent again as they are; the music goes on.
 *
 * Favorites are chosen in the pause menu: the stick pushed (or the left one clicked, for the tool) with the cursor on a
 * weapon. One that is on the wheel already changes places. A blue arrow beside the icon shows its place, a blue ring the
 * tool. Places nobody chose are filled by the weapons he wins, in the menu's order, and then stay.
 *
 * Everything here is the player's own, not the game's: the favorites are in the settings file, a line for each save slot
 * ("favorites 1 x5 m3 - ..", x = a crossover weapon's number, m = MM6's own menu cell; the ninth is the tool), the wheel is
 * drawn over the finished picture. The stick's state and the weapon to go back to are in the savestates (mm6_host.c). Online the engine
 * sends none of these buttons, so nothing here moves.
 *
 * Tools may stand on the wheel too, if he puts them there. */
#include "mm6_wheel.h"
#include "mm6_lang.h"
#include "mm6_words.h"
#include "mm6_coop.h"
#include "mm6_net.h"
#include "mm6_proto.h"          /* mm6_controls_prg */
#include "mm6_save.h"
#include "mm6_weapons.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
enum { SFX = 0xDC, SFX_OK = 0x33, SFX_NO = 0x38,
       SETTLE = 3,              /* frames a direction must stand before it counts: a push to a corner passes its neighbour */
       AWAY = 15,               /* (as a direction) dealt with: nothing before the stick is let go */
       NOTHING = 0 };

typedef struct { uint8_t place[MM6_WHEEL_PLACES], tool; } Favorites;          /* mm6_weapons.c's menu entries, 0 none */
static Favorites s_fav[MM6_SAVE_SLOTS + 1];
static int s_unsaved;
static uint8_t s_shown[2];               /* the place each one's wheel points at, 0: no wheel (from the state mm6_host.c keeps) */
static int s_show = 1;                   /* 0: open, but the game is not held yet (mm6_host.c) */
static uint8_t s_has[2][MM6_WHEEL_PLACES];                /* mm6_weapons_entry_has: 0 not his (now), 1 empty, 2 */
typedef struct { int16_t x, y; } Place;
static Place s_made[2], s_at[2];       /* where the sprites are being made with them (from the camera), and where the picture has them */

static Favorites *mine(void) { const int n = mm6_save_slot(); return &s_fav[n >= 1 && n <= MM6_SAVE_SLOTS ? n : 1]; }
static int any_place(const Favorites *f) { for (int i = 0; i < MM6_WHEEL_PLACES; ++i) if (f->place[i]) return 1; return 0; }
void mm6_wheel_power(void) { memset(s_shown, 0, sizeof s_shown); memset(s_has, 0, sizeof s_has); }

/* ---- the buttons ---- */
static int anything(int seat) { for (int i = 0; i < MM6_WHEEL_PLACES; ++i) if (s_has[seat & 1][i]) return 1; return 0; }
static int direction(unsigned bits) { for (int k = 0; k < MM6_WHEEL_PLACES; ++k) if (bits >> k & 1) return k + 1; return 0; }
/* *wheel: the wish (bits 0-3), frames (4-5), the clicks' last bits (6-7); *held: the direction (0-3), the place the wheel shows
 * (4-7, 0: it is closed). A direction counts after SETTLE frames; until the first one has, the place just follows the stick. */
void mm6_wheel_play(int seat, uint8_t *wheel, uint8_t *held, unsigned bits, int ready)
{
    const unsigned now = bits >> MM6_WHEEL_PLACES & 3;
    unsigned wish = *wheel & 15u, frames = *wheel >> 4 & 3, keys = *wheel >> 6, dir = *held & 15u, pick = *held >> 4;
    const int d = pick || anything(seat) ? direction(bits) : 0;              /* no weapon yet: no wheel, no pause */
    if (!ready) {
        keys &= now;                                                         /* (a click waits for a jump's one frame) */
        if (pick || dir == AWAY) dir = d ? AWAY : 0; else dir = 0;           /* open, and something came: not again before he lets go */
        pick = frames = 0;
    } else {
        const unsigned fresh = now & ~keys;
        keys = now;
        if (fresh) { wish = fresh & 1 ? MM6_WHEEL_TOOL : MM6_WHEEL_BUSTER; dir = d ? AWAY : 0; pick = frames = 0; }
        else if (!d) { if (pick) wish = pick; dir = pick = frames = 0; }     /* let go: that one */
        else if (dir == AWAY) ;
        else if (!pick || (pick == dir && frames < SETTLE && d != (int)dir)) { pick = dir = (unsigned)d; frames = 1; }
        else if (d != (int)dir) { dir = (unsigned)d; frames = dir == pick ? SETTLE : 1; }
        else if (frames < SETTLE && ++frames == SETTLE) pick = dir;
    }
    *wheel = (uint8_t)(wish | frames << 4 | keys << 6);
    *held = (uint8_t)(dir | pick << 4);
    s_shown[seat & 1] = (uint8_t)pick;
}

/* ---- the favorites ---- */
static int on_wheel(const Favorites *f, int e) { for (int i = 0; i < MM6_WHEEL_PLACES; ++i) if (f->place[i] == e) return i + 1; return 0; }
void mm6_wheel_menu(int seat, uint8_t *wheel, uint8_t *held, unsigned bits)
{
    Favorites *f = mine();
    const unsigned now = bits >> MM6_WHEEL_PLACES & 3, fresh = now & ~(unsigned)(*wheel >> 6);
    const int d = direction(bits), was = *held & 15;
    int frames = *wheel >> 4 & 3, place = 0;
    if (d != was) { if (!d && was != AWAY && frames < SETTLE) place = was; frames = 0; }
    if (d && was != AWAY && frames < SETTLE && ++frames == SETTLE) place = d;
    const int click = fresh & 1;
    *wheel = (uint8_t)(frames << 4 | now << 6);
    *held = (uint8_t)(d && (place || was == AWAY) ? AWAY : d);               /* (dealt with: he lets go first, in play too) */
    s_shown[seat & 1] = 0;
    if ((!click && !place) || mm6_net_locked()) return;
    const int e = mm6_weapons_menu_cursor();
    if (!e || (click ? !mm6_weapons_entry_tool(e) : e == mm6_weapons_entry_buster())) { W(SFX, SFX_NO); return; }
    if (click) f->tool = (uint8_t)e;
    else {
        const int other = on_wheel(f, e);
        if (other) f->place[other - 1] = f->place[place - 1];
        f->place[place - 1] = (uint8_t)e;
    }
    W(SFX, SFX_OK);
    s_unsaved = 1;
    mm6_save_settings_store();
}
void mm6_wheel_frame(int seat)
{
    Favorites *f = mine();
    for (int i = 0; i < MM6_WHEEL_PLACES; ++i) s_has[seat & 1][i] = (uint8_t)mm6_weapons_entry_has(f->place[i], NULL);
    if (mm6_net_locked() || (R(0xF3) & 31)) return;
    for (int tools = 0; tools < 2; ++tools) {
        uint8_t list[80];
        const int n = mm6_weapons_entries(tools, list, sizeof list);
        for (int i = 0, at = 0; i < n; ++i) {
            if (!mm6_weapons_entry_has(list[i], NULL)) continue;
            if (tools) { if (!f->tool) { f->tool = list[i]; s_unsaved = 1; } break; }
            if (on_wheel(f, list[i])) continue;
            while (at < MM6_WHEEL_PLACES && f->place[at]) ++at;
            if (at == MM6_WHEEL_PLACES) break;
            f->place[at] = list[i]; s_unsaved = 1;
        }
    }
}
int mm6_wheel_value(int seat, int wish, int current, uint8_t *back)
{
    const Favorites *f = mine();
    int v = -1, tool = -1;
    (void)seat;
    if (wish == MM6_WHEEL_BUSTER) return 0;
    if (wish >= 1 && wish <= MM6_WHEEL_PLACES) return mm6_weapons_entry_has(f->place[wish - 1], &v) ? v : -1;
    if (wish != MM6_WHEEL_TOOL || !mm6_weapons_entry_has(f->tool, &tool)) return -1;
    current = mm6_weapons_value_now(current);
    if (current != tool) {
        const int e = mm6_weapons_value_entry(current);
        if (!mm6_weapons_entry_tool(e)) *back = (uint8_t)(current + 1);        /* (from another tool: the weapon before that one) */
        return tool;
    }
    const int e = *back ? mm6_weapons_value_entry(*back - 1) : 0;
    return e && mm6_weapons_entry_has(e, &v) ? v : 0;
}

/* ---- the settings file ---- */
static void write_entry(FILE *f, int e)
{
    const int b = mm6_weapons_entry_buster();
    if (!e) fputs(" -", f); else if (e >= b) fprintf(f, " m%d", e - b); else fprintf(f, " x%d", e);
}
void mm6_wheel_settings_write(FILE *f)
{
    for (int n = 1; n <= MM6_SAVE_SLOTS; ++n) {
        if (!any_place(&s_fav[n]) && !s_fav[n].tool) continue;
        fprintf(f, "favorites %d", n);
        for (int i = 0; i < MM6_WHEEL_PLACES; ++i) write_entry(f, s_fav[n].place[i]);
        write_entry(f, s_fav[n].tool);
        fputc('\n', f);
    }
    s_unsaved = 0;
}
int mm6_wheel_settings_line(const char *line)
{
    int n = 0, at = 0;
    if (sscanf(line, "favorites %d%n", &n, &at) != 1) return 0;
    if (n < 1 || n > MM6_SAVE_SLOTS) return 1;
    Favorites f = {0};
    for (int i = 0; i <= MM6_WHEEL_PLACES; ++i) {
        char kind = 0; int k = 0, used = 0, e = 0;
        if (sscanf(line + at, " %c%n", &kind, &used) != 1) break;
        at += used;
        if (kind != '-') {
            if (sscanf(line + at, "%d%n", &k, &used) != 1) break;
            at += used;
            e = kind == 'm' && k >= 1 && k <= 9 ? mm6_weapons_entry_buster() + k : kind == 'x' && k >= 1 && k < mm6_weapons_entry_buster() ? k : 0;
        }
        if (i < MM6_WHEEL_PLACES) f.place[i] = (uint8_t)(on_wheel(&f, e) ? 0 : e); else f.tool = (uint8_t)(mm6_weapons_entry_tool(e) ? e : 0);
    }
    s_fav[n] = f;
    return 1;
}
void mm6_wheel_new_game(void)
{
    const char *qa = getenv("MM6_WHEEL");                                    /* QA: this slot's, as in the settings file */
    char line[96];
    memset(mine(), 0, sizeof(Favorites)); s_unsaved = 1;
    if (qa && snprintf(line, sizeof line, "favorites %d %s", mm6_save_slot(), qa) < (int)sizeof line) (void)mm6_wheel_settings_line(line);
}
int mm6_wheel_unsaved(void) { return s_unsaved; }

/* ---- the picture ---- */
enum { REACH = 34, CORNER = 25, ICON = 16, ROOM = REACH + ICON / 2 + 4 };
#define GREY 0xFF5C5C5Cu
static void dot(uint32_t *out, int width, int x, int y, uint32_t c) { if (x >= 0 && x < width && y >= 0 && y < 240) out[y * width + x] = c; }
static void frame(uint32_t *out, int width, int x, int y, int r, uint32_t c)
{
    for (int i = -r; i < ICON + r; ++i) { dot(out, width, x + i, y - r, c); dot(out, width, x + i, y + ICON + r - 1, c); dot(out, width, x - r, y + i, c); dot(out, width, x + ICON + r - 1, y + i, c); }
}
static void icon(uint32_t *out, int width, int x, int y, int e, int has, int chosen)
{
    uint8_t px[256] = {0}, hue[4] = {0x0F, 0x20, 0x10, 0x00};             /* the menu's greys */
    if (e && chosen) mm6_weapons_entry_colors(e, hue);                    /* (user: the chosen one in colour) */
    if (e) mm6_weapons_entry_icon(e, px);
    for (int j = -1; j <= ICON; ++j) for (int i = -1; i <= ICON; ++i) dot(out, width, x + i, y + j, 0xFF000000u);
    for (int i = 0; i < 256; ++i) {
        if (!px[i]) continue;
        uint32_t c = cyc_render_color_value(hue[px[i] & 3]);
        if (has < 2) c = 0xFF000000u | (c >> 2 & 0x3F3F3F);                /* he cannot use it now */
        dot(out, width, x + (i & 15), y + (i >> 4), c);
    }
    frame(out, width, x, y, 2, chosen ? cyc_render_color_value(0x20) : GREY);
    if (chosen) frame(out, width, x, y, 3, cyc_render_color_value(0x21));
}
static void words(uint32_t *out, int width, int cx, int y, const char *t)
{
    const int n = mm6_lang_cells(t, 0);
    int x = cx - 4 * n;
    if (x > width - 8 * n - 4) x = width - 8 * n - 4;
    if (x < 4) x = 4;
    for (int j = -2; j <= 8; ++j) for (int i = -3; i <= 8 * n + 1; ++i) dot(out, width, x + i, y + j, 0xFF000000u);
    for (int k = 0; k < n; ++k) {
        int mark;
        const int c = mm6_lang_next(&t, &mark), tile = c >= '0' && c <= '9' ? 1 + c - '0' : c >= 'A' && c <= 'Z' ? 0x20 + c - 'A' : c == '.' ? 0x46 : -1;
        mm6_words_dots(out, width, 240, x + 8 * k, y, (Mm6Letter)(c | mark << 16), cyc_render_color_value(0x20) | 0xFF000000u);
        for (int j = 0; j < 8 && tile >= 0; ++j) {
            const unsigned g = mm6_controls_prg(0x11, 0x9000u + 16u * (unsigned)tile + (unsigned)j);
            for (int i = 0; i < 8; ++i) if (g >> (7 - i) & 1) dot(out, width, x + 8 * k + i, y + j, cyc_render_color_value(0x20));
        }
    }
}
/* the sprites are made (3E:E1DD), then sent (3E:C02E); by the time the picture is drawn the game is a step further */
void mm6_wheel_made(int camera)
{
    for (int p = 0; p < 2; ++p) {
        s_made[p].x = (int16_t)((mm6_coop_read(p, 0x046F) << 8 | mm6_coop_read(p, 0x0486)) - camera);
        s_made[p].y = (int16_t)mm6_coop_read(p, 0x04CB);
    }
}
void mm6_wheel_show(int on) { s_show = on; }
void mm6_wheel_latch(void) { memcpy(s_at, s_made, sizeof s_at); }
int mm6_wheel_paint(uint32_t *out, int width, int origin, int seat)
{
    static const int8_t at[MM6_WHEEL_PLACES][2] = {{0, -REACH}, {CORNER, -CORNER}, {REACH, 0}, {CORNER, CORNER}, {0, REACH}, {-CORNER, CORNER}, {-REACH, 0}, {-CORNER, -CORNER}};
    const Favorites *f = mine();
    int any = 0;
    for (int p = 0; p < 2; ++p) {
        const int chosen = s_shown[p];
        if (!chosen || !s_show || (seat >= 0 && seat != p) || !any_place(f)) continue;
        any = 1;
        if (!out) continue;
        int cx = origin + s_at[p].x, cy = s_at[p].y;
        if (cx > width - ROOM) cx = width - ROOM;
        if (cx < ROOM) cx = ROOM;
        const int above = cy >= ROOM + 16 + 4;                               /* room for the name over the wheel */
        if (cy < ROOM + 4) cy = ROOM + 4;
        if (cy > 236 - ROOM) cy = 236 - ROOM;
        for (int i = 0; i < 2 * MM6_WHEEL_PLACES; ++i) {                     /* the chosen one last, over its neighbours */
            const int k = i & 7, it = k + 1 == chosen;
            if (it == (i >= MM6_WHEEL_PLACES)) icon(out, width, cx + at[k][0] - ICON / 2, cy + at[k][1] - ICON / 2, f->place[k], s_has[p][k], it);
        }
        const int e = f->place[chosen - 1];
        if (e) words(out, width, cx, above ? cy - REACH - ICON / 2 - 16 : cy + REACH + ICON / 2 + 7, mm6_weapons_entry_name(e));
    }
    return any;
}
/* 7x7 marks: an arrow up and one to the corner, turned for the other places; the tool's ring */
static const uint8_t k_mark[3][7] = {{0x00, 0x08, 0x1C, 0x3E, 0x7F, 0x00, 0x00}, {0x3F, 0x1F, 0x0F, 0x07, 0x03, 0x01, 0x00}, {0x1C, 0x22, 0x41, 0x41, 0x41, 0x22, 0x1C}};
int mm6_wheel_marks(void) { const Favorites *f = mine(); return any_place(f) || f->tool; }
void mm6_wheel_mark(uint32_t *out, int width, int x, int y, int e)
{
    const Favorites *f = mine();
    const int place = e ? on_wheel(f, e) : 0, white = cyc_render_palette(1) & 0x3F;
    if (!e || (!place && f->tool != e) || white == 0x0F) return;             /* (black: the menu is not there yet) */
    const uint32_t c = cyc_render_color_value((uint8_t)((white & 0x30) | 1));   /* light blue, darker with the menu's fade */
    for (int j = 0; j < 7; ++j) for (int i = 0; i < 7; ++i) {
        int a = i, b = j;                                                    /* (turned back: a, b in the mark as drawn) */
        if (place) for (int q = (place - 1) / 2; q; --q) { const int t = a; a = b; b = 6 - t; }
        if (k_mark[place ? (place - 1) & 1 : 2][b] >> (6 - a) & 1) dot(out, width, x - 9 + i, y + 4 + j, c);
    }
}

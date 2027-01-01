/* [T9] MM9's opening story (mode 3, fn_800389DC) before the remix's MM9 title (mm6_title9.c), hosted by mm6_scene9.c.
 * Research: tools/crossover/title/MM9_STORY.md (a state-by-state transcription; its numbers come from a run of that
 * transcription, 10651 frames idle). This file is the same state machine, state for state, stepped once a frame;
 * the picture is painted from the state alone.
 *
 * demo00.bin: ten screens (nine pictures, the TV's static and Wily on the TV) with seven fonts; dm00_txt_en.bin: 28
 * pages of text as pictures, faded by one colour (row 4 colour 1) with its colour scripts. The city (32x56) pans down
 * 240 lines in lines 0-159 only. Sprite set $60: the video's play mark, the ringing phone, four explosions.
 * Songs $1D, $1F, $20; sounds $13 (explosion), $16 (telephone), $19 (TV). START (MM9's +) skips from frame 33: a fade
 * from the current brightness, then the title.
 *
 * Open (MM9_STORY.md 8): the backdrop is taken as black; the song stops read as fades from their shape. */
#include "mm6_scene9_int.h"
#include "mm6_music9.h"
#include <stdio.h>
#include <string.h>

enum { SET_STORY = 0x60, HOLD = 240, PAD_START = 0x10 };
enum { W_TXT, W_CITY, W_TV };
typedef struct { uint8_t f, t; } Pair;                               /* (frame, ticks); ticks $FF stop, $FE loop to f */
static const Pair k_txt[4][5] = {{{3, 8}, {2, 8}, {1, 8}, {0, 8}, {0, 0xFF}}, {{0, 8}, {1, 8}, {2, 8}, {3, 8}, {0, 0xFF}},
                                 {{3, 1}, {0, 1}, {0, 0xFF}}, {{0, 1}, {3, 1}, {0, 0xFF}}};   /* IN, OUT, POP, (unused) */
static const Pair k_city[8] = {{0, 20}, {1, 20}, {3, 20}, {5, 20}, {7, 20}, {9, 20}, {11, 20}, {0, 0xFF}};
static const Pair k_tv[5] = {{0, 8}, {1, 8}, {0, 5}, {1, 5}, {0, 0xFE}};   /* set 1 "script 1" (see the note, 4.1) */

/* ---- the colour script player (800C9EEC start, 800C9F8C tick) ------------------------------------------- */
static const Pair *script(const Ply9 *p) { return p->which == W_TXT ? k_txt[p->sc & 3] : p->which == W_CITY ? k_city : k_tv; }
static int sb(int x) { x &= 255; return x >= 128 ? x - 256 : x; }
static int last_state(int tk, int nxt) { return tk == 2 ? 2 : tk == 1 ? (nxt == -1 ? 3 : 4) : 1; }
static void p_start(Ply9 *p, int which, int sc)
{
    p->on = 1; p->which = (uint8_t)which; p->sc = (uint8_t)sc; p->pos = 0;
    const Pair *s = script(p);
    p->ticks = (uint8_t)(s[0].t + 1);
    int nxt = sb(s[1].t);
    p->state = (uint8_t)(nxt >= 0 ? 0 : last_state(sb(p->ticks), nxt));
}
static void p_tick(Ply9 *p)
{
    const Pair *s = script(p);
    int tk = sb(--p->ticks);
    if (tk) {
        if (p->state < 1) return;
        if (tk == 2) { p->state = 2; return; }
        if (tk == 1) p->state = sb(s[p->pos + 1].t) == -1 ? 3 : 4;
        return;
    }
    int t = sb(s[++p->pos].t);
    if (t == -1) { --p->pos; p->ticks = 1; p->state = 3; return; }
    if (t == -2) { p->pos = s[p->pos].f; p->state = 0; }
    p->ticks = s[p->pos].t;
    int nxt = sb(s[p->pos + 1].t);
    if (nxt < 0) p->state = (uint8_t)last_state(sb(p->ticks), nxt);
}

/* ---- the states ----------------------------------------------------------------------------------------- */
static int tick0(Sty9 *y) { if (!y->slot.on) return 3; p_tick(&y->slot); return y->slot.state; }
static void stop0(Sty9 *y) { y->slot.on = 0; }
static void start_txt(Sty9 *y, int sc) { p_start(&y->slot, W_TXT, sc); }
static void page(Sty9 *y) { y->page = y->next; }
static void setpic(Sty9 *y, int pic, int font) { y->pic = (uint8_t)pic; y->font = (uint8_t)font; y->tv = 0; y->city = 0xFF; }
static void spawn(Sty9 *y, int kind)
{
    for (int i = 0; i < 4; ++i) if (!y->obj[i].on) { memset(&y->obj[i], 0, sizeof y->obj[i]); y->obj[i].on = 1; y->obj[i].kind = (uint8_t)kind; y->obj[i].vis = 1; y->obj[i].born = y->n; return; }
}

void mm6_y9_start(Sty9 *y) { memset(y, 0, sizeof *y); y->city = y->tvc = 0xFF; y->txt = 3; y->prev = 0xFF; }

static int in_group(int st, const uint8_t *g, int n) { for (int i = 0; i < n; ++i) if (g[i] == st) return 1; return 0; }
static const uint8_t k_in[] = {2, 0xF, 0x14, 0x1E, 0x23, 0x28, 0x2D}, k_hold[] = {3, 8, 0xB, 0x10},
                     k_hold_pop[] = {0x15, 0x1A, 0x1F, 0x24, 0x29, 0x2E}, k_next[] = {4, 9, 0xC, 0x11, 0x16, 0x1B, 0x20, 0x25, 0x2A, 0x2F},
                     k_out[] = {5, 0xD, 0x12, 0x1C, 0x21, 0x26, 0x2B};
#define G(a) in_group(st, a, (int)sizeof a)
/* [JA] how many pages follow a scene's first: the Japanese text has fewer, 24 in the same ten scenes, the Spanish 30 */
static int more(int english, int japanese, int spanish) { return mm6_s9_has_ja(F9_STXT) ? japanese : mm6_s9_has_es(F9_STXT) ? spanish : english; }
/* one call of fn_800389DC; 1 = mode 5 (the title) */
static int run(Sty9 *y)
{
    for (;;) {
        const int st = y->st;
        if (st == 0) { y->next = 1; y->bright = 0; y->st = 1; continue; }
        if (st == 1) {
            mm6_s9_song(0x1D); setpic(y, 0, 0); page(y); ++y->next; y->pages = 1; start_txt(y, 0); y->timer = 60; y->st = 2; continue;
        }
        if (G(k_in)) {                                               /* fade in, a wait */
            if (y->bright < 0x20) { ++y->bright; return 0; }
            if (st == 2) y->ok = 1;
            if (y->timer) { --y->timer; return 0; }
            if (st == 0xF) { mm6_s9_song(0x1F); start_txt(y, 0); }
            if (st == 0x14) ++y->next;
            --y->pages; y->st = (uint8_t)(st + 1); y->timer = HOLD; continue;
        }
        if (G(k_hold) || G(k_hold_pop)) {                            /* a page held (then faded out, or not) */
            if (tick0(y) != 3) return 0;
            if (y->timer) { if (!--y->timer) stop0(y); return 0; }
            if (G(k_hold)) start_txt(y, 1);
            else if (st == 0x24) stop0(y);
            y->timer = 60; y->st = (uint8_t)(st + 1); continue;
        }
        if (G(k_next)) {                                             /* the next page, or the scene's end */
            if (tick0(y) != 3) return 0;
            stop0(y);
            if (y->pages) {
                if (y->timer) { --y->timer; return 0; }
                page(y); ++y->next;
                if (st == 4 || st == 9 || st == 0xC || st == 0x11) start_txt(y, 0);
                --y->pages; y->st = (uint8_t)(st - 1); y->timer = HOLD; return 0;
            }
            if (st == 9) { p_start(&y->slot, W_CITY, 0); y->timer = 0x78; mm6_music9_fade_frames(128); y->st = 0xA; continue; }
            if (st == 0x16) { y->st = 0x17; continue; }
            if (st == 0x2A) mm6_music9_fade_frames(256);
            if (st == 0x2F) { y->timer = 60; y->timer_b = 0x5A; mm6_music9_fade_frames(128); y->st = 0x30; continue; }
            y->timer = 60; y->st = (uint8_t)(st + 1); continue;
        }
        if (G(k_out)) {                                              /* fade out, a wait */
            if (y->bright) { --y->bright; return 0; }
            if (y->timer) { --y->timer; return 0; }
            if (st == 0x2B) mm6_s9_song(-1);
            y->st = (uint8_t)(st + 1); continue;
        }
        switch (st) {
        case 6:                                                      /* the city: 32x56, its page at map row 51 */
            setpic(y, 1, 1); y->vofs = 0; page(y); y->pages = (uint8_t)more(4, 2, 4); start_txt(y, 0); y->timer = 60; y->timer_b = 60; y->st = 7; continue;
        case 7:
            if (y->bright < 0x20) { ++y->bright; return 0; }
            if (y->timer) { --y->timer; return 0; }
            if (y->vofs < 0xF0) { y->shown = y->vofs++; return 0; }
            y->shown = 240;
            if (y->timer_b) { --y->timer_b; return 0; }
            ++y->next; --y->pages; y->st = 8; y->timer = HOLD; continue;
        case 0xA:
            if (tick0(y) != 3) return 0;
            if (y->timer) { --y->timer; return 0; }
            stop0(y); page(y); ++y->next; start_txt(y, 0); y->pages = 1; y->timer = HOLD;
            mm6_s9_song(-1);
            for (int k = 2; k <= 5; ++k) spawn(y, k);
            y->st = 0xB; continue;
        case 0xE: setpic(y, 2, 2); y->shown = 0; page(y); ++y->next; y->pages = 1; y->timer = 60; y->st = 0xF; continue;
        case 0x13: setpic(y, 3, 3); page(y); y->pages = 2; start_txt(y, 2); y->timer = 60; y->st = 0x14; continue;
        case 0x17: y->tv = 4; p_start(&y->slot, W_TV, 1); y->timer = 0x96; mm6_s9_sfx(0x19); y->st = 0x18; continue;
        case 0x18:
            if (y->timer) { --y->timer; (void)tick0(y); return 0; }
            stop0(y); y->tv = 5; y->tvc = 0xFF; y->timer = 60; y->st = 0x19; continue;
        case 0x19:
            if (y->timer) { --y->timer; return 0; }
            page(y); ++y->next; y->pages = (uint8_t)more(2, 3, 3); y->timer = HOLD; y->st = 0x1A; continue;
        case 0x1D: setpic(y, 6, 4); page(y); ++y->next; y->pages = (uint8_t)more(4, 3, 4); start_txt(y, 2); y->timer = 60; spawn(y, 0); y->st = 0x1E; continue;
        case 0x22: setpic(y, 7, 3); page(y); ++y->next; y->pages = (uint8_t)more(3, 3, 4); start_txt(y, 2); y->timer = 60; y->st = 0x23; continue;
        case 0x27: setpic(y, 8, 5); page(y); ++y->next; y->pages = (uint8_t)more(4, 3, 4); start_txt(y, 2); y->timer = 60; spawn(y, 1); y->st = 0x28; continue;
        case 0x2C: setpic(y, 9, 6); page(y); ++y->next; y->pages = (uint8_t)more(4, 3, 4); start_txt(y, 2); y->timer = 60; mm6_s9_song(0x20); y->st = 0x2D; continue;
        case 0x30:
            if (y->timer_b) { --y->timer_b; return 0; }
            if (y->bright) { --y->bright; return 0; }
            if (y->timer) { --y->timer; return 0; }
            mm6_s9_song(-1); memset(y->obj, 0, sizeof y->obj); return 1;
        case 0x32:                                                   /* the skip */
            if (y->bright) { --y->bright; return 0; }
            memset(y->obj, 0, sizeof y->obj); mm6_s9_song(-1); stop0(y); return 1;
        default: return 1;
        }
    }
}
#undef G

/* the story's objects (class 12): 0 the play mark, 1 the phone, 2-5 the explosions */
static void objects(Sty9 *y)
{
    static const uint8_t k_delay[4] = {0, 0x38, 0x1C, 0x54};
    for (int i = 0; i < 4; ++i) {
        Obj9 *o = &y->obj[i];
        if (!o->on) continue;
        const int k = o->kind, end = k == 0 ? 0x22 : k == 1 ? 0x2C : 0x0E;
        if (!o->sub) {
            if (k == 0) { o->c16 = 8; o->c17 = 0; }
            else if (k == 1) { mm6_s9_sfx(0x16); o->c16 = 0; }
            else { o->vis = 0; o->c16 = 0; o->c17 = k_delay[k - 2]; }
            o->sub = 1;
        }
        if (k == 0) {
            if (!o->c16) { o->c16 = 8; o->c17 = !o->c17; o->vis = o->c17; } else --o->c16;
        } else if (k == 1) {
            if (!o->c16) { mm6_s9_sfx(0x16); o->c16 = 0x3C; } else --o->c16;
        } else {
            if (o->mt && o->mt - 1 >= 28) o->vis = 0;
            if (o->c17) --o->c17;
            else if (!o->c16) { o->c16 = 0x70; o->vis = 1; o->mt = 1; mm6_s9_sfx(0x13); }
            else --o->c16;
        }
        if (y->st >= end && y->st < 0x32) { o->on = 0; continue; }
        if (o->mt) ++o->mt;                                          /* (mt: the motion's tick + 1; 0 none yet) */
    }
}

int mm6_y9_step(Sty9 *y, uint8_t held)
{
    const uint8_t pressed = (uint8_t)(held & ~y->prev);
    y->prev = held;
    if (y->ok && (pressed & PAD_START)) y->st = 0x32;               /* MM9's +: allowed once the first fade-in is done */
    int over = run(y);
    if (!over) objects(y);
    if (y->slot.on) {
        const int f = script(&y->slot)[y->slot.pos].f;
        if (y->slot.which == W_TXT) y->txt = (uint8_t)f; else if (y->slot.which == W_CITY) y->city = (uint8_t)f; else y->tvc = (uint8_t)f;
    }
    ++y->n;
    return over;
}

void mm6_y9_draw(const Sty9 *y)
{
    mm6_s9_clear();
    if (y->st < 1) return;
    mm6_s9_palette(F9_STORY, y->font);
    if (y->city != 0xFF) mm6_s9_colors(F9_STORY, 0, y->city, 0);
    if (y->pic == 1) {                                               /* the city: lines 0-159 scroll, the rest is the text band */
        mm6_s9_clip(0, 160);
        mm6_s9_screen(F9_STORY, 1, 1, 0, 0, 0, -(int)y->shown, NULL, 0);
        mm6_s9_clip(0, P9_LINES);
    } else mm6_s9_screen(F9_STORY, y->pic, y->font, 0, 0, 0, 0, NULL, 0);
    if (y->tv) {                                                     /* the TV's screen: cells (9, 9), 14x9 */
        mm6_s9_rect(72, 72, 184, 144);
        if (y->tv == 4 && y->tvc != 0xFF) mm6_s9_colors(F9_STORY, 1, y->tvc, 1);
        mm6_s9_screen(F9_STORY, y->tv, 3, 9, 9, 0, 0, NULL, 0);
    }
    if (y->page) {
        mm6_s9_palette(F9_STXT, 0);
        mm6_s9_colors(F9_STXT, 0, y->txt, 4);
        char key[24];                                                /* [ES] (a page in our own words: Latin America's, where Spain says it in another way) */
        snprintf(key, sizeof key, "MM9 PAGE %d", y->page);
        if (!mm6_s9_has_es(F9_STXT) || !mm6_s9_own_page(key, 32, 168)) mm6_s9_screen(F9_STXT, y->page, 0, 0, 21, 0, 0, NULL, 0);
    }
    for (int i = 0; i < 4; ++i) {
        const Obj9 *o = &y->obj[i];
        if (!o->on || !o->vis) continue;
        if (o->kind == 0) mm6_s9_sprite(SET_STORY, 0, 0, 128, 112, 0, 0);
        else if (o->kind == 1) mm6_s9_sprite(SET_STORY, 1, (int)(uint16_t)(y->n - 1 - o->born), 128, 112, 0, 0);
        else if (o->mt && o->mt - 1 <= 28) mm6_s9_sprite(SET_STORY, o->kind, o->mt - 2 < 0 ? 0 : o->mt - 2, 136, 160, 0, 0);
    }
    mm6_s9_fade(y->bright);
}
int mm6_y9_valid(const Sty9 *y)
{
    return (y->st <= 0x30 || y->st == 0x32) && y->bright <= 0x20 && y->next <= 31 && y->page <= 30 && y->pic <= 9 && y->font <= 6 &&
           (y->tv == 0 || y->tv == 4 || y->tv == 5) && y->vofs <= 240 && y->slot.which <= W_TV && y->slot.sc < 4 && y->slot.pos < 8 &&
           (y->city == 0xFF || y->city < 12) && (y->tvc == 0xFF || y->tvc < 2) && y->txt < 4;
}

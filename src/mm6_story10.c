/* [T10] MM10's opening story (mode 3, $8003129C) before the remix's MM10 title (mm6_title10.c), hosted by mm6_scene10.c.
 * Research: tools/crossover/title/TITLE_MM10.md. MM10's state machine, state for state, stepped once a frame; the
 * picture is painted from the state alone.
 *
 * dm00.bin: nine pictures with eight fonts; dm00_txt_en.bin: 39 pages of text as pictures (0 and 1 fill the screen, the
 * others stand in its lowest band), faded by one colour (row 4 colour 1). The people are sprite sets $88-$91, moved by
 * MM10's own numbers. Songs 242-245; START skips it from the end of the first page's fade: a quick fade, then the title. */
#include "mm6_scene10_int.h"
#include "mm6_music10.h"
#include "mm6_shop.h"
#include <stdio.h>
#include <string.h>

enum { PAD_START = 0x10, FULL = 32, LINE = 0x8F, FX = 0, BLAST = 0x93 };
enum { SONG_LAB = 242, SONG_CITY, SONG_PROTO, SONG_WILY };
enum { SE_PAGE = 0x28, SE_CUT = 0x2C, SE_FLY = 0x24, SE_LAND = 0x18, SE_WHISTLE = 0x36 };
enum { IN, OUT, POP, POP_OUT };                                      /* dm00_txt_en.bin's colour scripts */
enum { N_, R_ };                                                     /* a sprite faces left, or right (flipped) */
static const uint8_t k_set[Y10_COUNT] = {0x89, 0x8C, 0x8E, 0x88, 0x8F, 0x91, 0x8A};
static const uint8_t k_pages[11] = {0, 2, 4, 3, 8, 1, 3, 1, 11, 4, 1};   /* text pages per state */
static const uint16_t k_time[40] = {   /* $802E8848: how long each page stays */
    300, 90, 300, 90, 150, 150, 90, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 150,
    90, 300, 300, 300, 300, 90, 90, 300, 150, 150, 90, 150, 300, 150, 90, 150, 90, 150, 300, 0};

/* [JA] the Japanese text says it in fewer pages: 30. Their places in the scenes come from what they say, their times from the English page's that says it */
static const uint8_t k_pages_ja[11] = {0, 2, 4, 2, 7, 1, 2, 1, 6, 3, 1};
static const uint16_t k_time_ja[40] = {300, 90, 300, 90, 150, 150, 90, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 150, 300, 150, 300, 90, 240, 150, 300};
static int ja(void) { return mm6_s9_has_ja(F10_STXT); }
static uint16_t time_of(int page) { return (ja() ? k_time_ja : k_time)[page]; }
static int at_page(const Sty10 *y, int english, int japanese) { return y->next == (ja() ? japanese : english); }

/* ---- the colour scripts: slot 0 the text or the city, 1 and 2 the picture's */
static void slot(Sty10 *y, int i, int list, int script)
{
    y->slot[i].on = 1; y->slot[i].list = (uint8_t)list; y->slot[i].script = (uint8_t)script; y->slot[i].k = 0;
}
static void text(Sty10 *y, int script) { slot(y, 0, Y10_TEXT, script); }
static int slot_file(int list) { return list == Y10_TEXT ? F10_STXT : F10_STORY; }
static int tick(Sty10 *y, int i)                                     /* 1 = the script is over (or none is on) */
{
    Slot10 *s = &y->slot[i];
    int over;
    if (!s->on) return 1;
    if (s->k < 0x7FFF) ++s->k;
    (void)mm6_s10_script(slot_file(s->list), s->list == Y10_TEXT ? 0 : s->list, s->script, s->k, &over);
    return over;
}
static void colors(Sty10 *y)                                         /* what they showed stays when they are gone */
{
    for (int i = 0; i < 3; ++i) {
        const Slot10 *s = &y->slot[i];
        if (!s->on) continue;
        const int f = mm6_s10_script(slot_file(s->list), s->list == Y10_TEXT ? 0 : s->list, s->script, s->k - 1, NULL);
        if (s->list == Y10_TEXT) y->txt = (uint8_t)f; else { y->pe = s->list; y->pf = (uint8_t)f; }
    }
}

/* ---- what the states share */
static void picture(Sty10 *y, int pic) { y->pic = (uint8_t)pic; y->page = 0; y->pf = 0xFF; }   /* its text band comes with it: empty */
static int fade_in(Sty10 *y) { if (y->bright >= FULL) return 1; ++y->bright; return 0; }
static int fade_out(Sty10 *y) { if (!y->bright) return 1; --y->bright; return 0; }
static int waited(Sty10 *y) { if (!y->timer) return 1; --y->timer; return 0; }
static int held_page(Sty10 *y) { if (!y->timer) return 1; if (!--y->timer) y->slot[0].on = 0; return 0; }
static void first_page(Sty10 *y, int script, int timer)              /* a state's first page */
{
    y->page = (uint8_t)(y->next + 1);
    text(y, script);
    y->left = (uint8_t)((ja() ? k_pages_ja : k_pages)[y->st] - 1);
    ++y->next;
    y->timer = (uint16_t)(timer ? timer : time_of(y->next));          /* (MM10 reads the next page's time here) */
}
static void next_page(Sty10 *y)                                      /* $80030F58 */
{
    y->page = (uint8_t)(y->next + 1);
    text(y, y->st == 1 || y->st == 4 ? IN : POP);
    y->timer = time_of(y->next++);
    --y->left; --y->sub;
}
static void go(Sty10 *y, int st) { y->st = (uint8_t)st; y->sub = 0; }
static void pose(Act10 *a, int m, int flip) { if (a->motion != m || a->mode != AM_STAND) a->mt = 0; a->motion = (uint8_t)m; a->flip = (uint8_t)flip; }
static void put(Sty10 *y, int who, int x, int yy, int flip)
{
    Act10 *a = &y->a[who];
    memset(a, 0, sizeof *a);
    a->on = 1; a->x = x * 256; a->y = yy * 256; a->flip = (uint8_t)flip;
}
static void walk(Sty10 *y, int who, int m, int to, int v)
{
    Act10 *a = &y->a[who];
    a->tx = to * 256; a->vx = a->tx > a->x ? v : -v;
    pose(a, m, a->vx > 0);
    a->mode = AM_WALK;
}
static int stands(const Sty10 *y, int who) { return y->a[who].mode == AM_STAND; }
static void leave(Sty10 *y) { memset(y->a, 0, sizeof y->a); y->puff = 0; }
static int more(Sty10 *y)                                            /* $80031190: 1 = no page is left */
{
    if (!tick(y, 0)) return 0;
    if (!held_page(y)) return 0;
    y->slot[0].on = 0;
    if (!y->left) return 1;
    if (at_page(y, 0x23, 27)) { pose(&y->a[Y10_PROTO], 6, N_); mm6_s10_song(SONG_PROTO); }
    next_page(y);
    return 0;
}

/* ---- the states ($802E8898); 1 = over */
static int run(Sty10 *y)
{
    Act10 *const a = y->a;
    for (;;) switch (y->st) {
    case 0:
        if (y->sub == 0) { y->bright = 0; y->next = 0; y->timer = 60; y->sub = 1; }
        if (!waited(y)) return 0;
        go(y, 1);
        continue;
    case 1:                                                          /* two pages on black */
        switch (y->sub) {
        case 0: y->bright = FULL; picture(y, 8); first_page(y, IN, 0); y->sub = 1; continue;
        case 1:
            if (!tick(y, 0)) return 0;
            y->ok = 1;
            if (!held_page(y)) return 0;
            text(y, OUT); y->timer = 60; y->sub = 2; continue;
        case 2:
            if (!tick(y, 0) || !held_page(y)) return 0;
            y->slot[0].on = 0;
            if (y->left) { if (y->next == 1) mm6_s10_sfx(SE_PAGE); next_page(y); return 0; }
            y->timer = 0; y->sub = 3; continue;
        default:
            if (!fade_out(y)) return 0;
            ++y->next; go(y, 2); continue;                           /* page 2 is empty */
        }
    case 2:                                                          /* Light's lab: Roll and Rush come in */
        switch (y->sub) {
        case 0:
            put(y, Y10_MEGA, 0xC8, LINE, N_); pose(&a[Y10_MEGA], 8, N_);
            put(y, Y10_ROLL, -0x18, LINE, R_); put(y, Y10_RUSH, -0x10, LINE, R_);
            put(y, Y10_LIGHT, 0xAA, LINE, N_); put(y, Y10_BEAT, 0xB1, 0x67, N_);
            y->cue = 0x80; y->wait = 0;
            mm6_s10_song(SONG_LAB); picture(y, 0); y->timer = 60; y->sub = 1; continue;
        case 1:
            if (!fade_in(y)) return 0;
            walk(y, Y10_ROLL, 2, 0x74, 0x80); walk(y, Y10_RUSH, 2, 0x50, 0xC0);
            y->sub = 2; continue;
        case 2:
            if (stands(y, Y10_RUSH) && a[Y10_RUSH].motion != 1) pose(&a[Y10_RUSH], 1, R_);
            if (stands(y, Y10_ROLL)) { pose(&a[Y10_ROLL], 1, R_); if (stands(y, Y10_RUSH)) y->sub = 3; }
            return 0;
        case 3: first_page(y, POP, 0); y->sub = 4; continue;
        case 4:
            if (!tick(y, 0)) return 0;
            if (y->cue && a[Y10_LIGHT].motion == 3 && !--y->cue) pose(&a[Y10_LIGHT], 0, N_);
            if (!held_page(y)) return 0;
            text(y, POP_OUT); y->timer = 60; y->sub = 5; continue;
        case 5:
            if (!tick(y, 0)) return 0;
            if (y->next == 5) pose(&a[Y10_LIGHT], 0, N_);
            y->sub = 6; continue;
        case 6:
            if (!held_page(y)) return 0;
            y->slot[0].on = 0;
            if (y->left) {
                if (y->next == 6 && y->gone < 2) {                   /* the lab is gone at once */
                    if (!y->gone) { y->gone = 1; leave(y); mm6_s10_song(-1); y->wait = 16; picture(y, 8); }
                    else if (!--y->wait) { y->gone = 2; mm6_s10_sfx(SE_CUT); y->timer = 16; }
                    return 0;
                }
                if (y->next == 4) pose(&a[Y10_LIGHT], 3, N_);
                next_page(y); --y->sub;
                return 0;
            }
            y->sub = 7; continue;
        case 7:
            if (!fade_out(y)) return 0;
            y->timer = 30; y->sub = 8; continue;
        default:
            if (!waited(y)) return 0;
            leave(y); go(y, 3); continue;
        }
    case 3:                                                          /* round Roll's bed */
        switch (y->sub) {
        case 0:
            y->bright = FULL; picture(y, 1); slot(y, 1, 2, 0);
            y->next = 7; first_page(y, POP, 0); y->tb = 0x78; y->sub = 1; return 0;
        case 1:
            if (!tick(y, 0)) return 0;
            if (y->tb) { --y->tb; return 0; }
            y->sub = 2; continue;
        case 2:
            (void)tick(y, 0);
            if (!y->song) { y->song = 1; mm6_s10_song(SONG_LAB); }
            if (!tick(y, 1) || !held_page(y)) return 0;
            y->page = 0; y->slot[1].on = 0; y->pf = 0xFF;            /* the picture again, in full */
            y->timer = 0x28; y->sub = 3; continue;
        case 3:
            if (!tick(y, 0) || !waited(y)) return 0;
            text(y, POP_OUT); y->timer = 60; y->sub = 4; continue;
        case 4:
            if (!more(y)) return 0;
            mm6_music10_fade_frames(60); y->timer = 0; y->sub = 5; continue;
        case 5:
            if (!fade_out(y)) return 0;
            y->slot[1].on = 0; y->timer = 60; y->sub = 6; continue;
        default:
            if (!waited(y)) return 0;
            go(y, 4); continue;
        }
    case 4: {                                                        /* the city, and what becomes of it */
        int r = 0;
        switch (y->sub) {
        case 0: mm6_s10_song(SONG_CITY); picture(y, 2); slot(y, 0, 0, 0); y->timer = 60; y->sub = 1; continue;
        case 1:
            if (!fade_in(y) || !tick(y, 0) || !held_page(y)) break;
            first_page(y, IN, 0); y->sub = 2; break;
        case 2:
            if (!tick(y, 0)) break;
            if (at_page(y, 0x12, 16) && y->boom < 2) {
                if (y->tb) { --y->tb; if (y->timer) --y->timer; break; }
                mm6_music10_fade_frames(60);
                y->boom = 2;
                static const uint8_t k_delay[4] = {0, 0x50, 0xA0, 0xF0};
                for (int i = 0; i < 4; ++i) { y->blast[i] = k_delay[i]; y->blast_t[i] = 0; }
            }
            y->sub = 3; /* fall through */
        case 3:
            if (!held_page(y)) break;
            text(y, OUT); y->timer = 60; y->sub = 4; break;
        case 4:
            if (!tick(y, 0) || !held_page(y)) break;
            y->slot[0].on = 0;
            if (y->left) {
                if (at_page(y, 0xB, 10)) slot(y, 1, 0, 1);
                else if (at_page(y, 0x11, 15)) { slot(y, 2, 0, 2); y->tb = 0x28; mm6_music10_fade_frames(60); y->sub = 5; break; }
                next_page(y); --y->sub;
                break;
            }
            y->sub = 6; break;
        case 5: if (tick(y, 2)) { next_page(y); y->sub = 2; } break;
        default:
            if (!fade_out(y)) break;
            for (int i = 0; i < 3; ++i) y->slot[i].on = 0;
            y->boom = 0;
            go(y, 5); r = 1;
        }
        if (y->st == 4) (void)tick(y, 1);
        if (!r) return 0;
        continue;
    }
    case 5:                                                          /* before Light's lab: Wily falls from the sky */
        switch (y->sub) {
        case 0:
            if (mm6_music10_sfx_on(SE10_EXPLOSION)) return 0;
            y->sub = 1; return 0;
        case 1:
            picture(y, 3); first_page(y, POP, 60);
            y->fly = 1;
            put(y, Y10_WILY, 0xF0, -0x14, R_); put(y, Y10_MEGA, -8, LINE, R_);
            y->sub = 2; continue;
        case 2:
            if (!fade_in(y) || !tick(y, 0)) return 0;
            y->timer = time_of(y->next); y->sub = 3; return 0;
        case 3:
            if (!held_page(y)) return 0;
            walk(y, Y10_MEGA, 1, 0x60, 0x160); y->sub = 4; return 0;
        case 4:
            if (!stands(y, Y10_MEGA)) return 0;
            pose(&a[Y10_MEGA], 5, R_); y->timer = 60; y->sub = 5; return 0;
        case 5:
            if (!waited(y)) return 0;
            pose(&a[Y10_WILY], 8, R_); a[Y10_WILY].mode = AM_FALL; a[Y10_WILY].vx = -0x100; a[Y10_WILY].vy = 724;
            y->puff = 1; y->puff_t = 0;
            walk(y, Y10_MEGA, 1, 0x9C, 0x160);
            y->sub = 6; return 0;
        case 6:
            if (stands(y, Y10_MEGA) && a[Y10_MEGA].motion == 1) pose(&a[Y10_MEGA], 5, R_);
            if (!stands(y, Y10_WILY) || !stands(y, Y10_MEGA)) return 0;
            pose(&a[Y10_MEGA], 6, R_); y->puff = 0; y->fly = 0;
            mm6_music10_sfx_stop(SE_FLY); mm6_s10_sfx(SE_LAND);
            y->timer = 0x5A + 30; y->sub = 7; return 0;
        case 7: if (!waited(y)) return 0; y->sub = 8; continue;
        default:
            if (!fade_out(y)) return 0;
            y->slot[0].on = 0; leave(y); go(y, 6); continue;
        }
    case 6: case 8: case 10:                                         /* Wily, Mega Man and Light; the two brothers ($800313F0) */
        switch (y->sub) {
        case 0:
            picture(y, y->st == 10 ? 7 : 4);
            if (y->st == 6) mm6_s10_song(SONG_WILY);
            y->timer = 60; y->sub = 1; continue;
        case 1:
            if (!fade_in(y) || !waited(y)) return 0;
            first_page(y, POP, 200); y->sub = 2; return 0;
        case 2:
            if (!tick(y, 0) || !held_page(y)) return 0;
            text(y, POP_OUT); y->timer = 60; y->sub = 3; continue;
        case 3: if (!more(y)) return 0; y->sub = 4; continue;
        case 4:
            if (!fade_out(y)) return 0;
            y->timer = 0;
            if (y->st == 10) { y->timer = 60; if (mm6_music10_song() == SONG_PROTO) mm6_music10_fade_frames(60); }
            y->sub = 5; continue;
        default:
            if (!waited(y)) return 0;
            if (y->st == 10) { mm6_s10_song(-1); go(y, 11); return 0; }
            if (y->st == 8) mm6_music10_fade_frames(60);
            go(y, y->st + 1); continue;
        }
    case 7:                                                          /* the machine */
        switch (y->sub) {
        case 0: y->bright = 0; picture(y, 5); slot(y, 1, 3, 0); y->tb = 0x5A; y->sub = 1; continue;
        case 1: (void)tick(y, 1); if (!fade_in(y)) return 0; y->sub = 2; return 0;
        case 2:
            (void)tick(y, 1);
            if (y->tb) { --y->tb; return 0; }
            first_page(y, POP, time_of(y->next)); y->sub = 3; return 0;
        case 3: (void)tick(y, 1); if (!tick(y, 0) || !waited(y)) return 0; y->sub = 4; continue;
        default:
            (void)tick(y, 1);
            if (!fade_out(y)) return 0;
            y->slot[0].on = y->slot[1].on = 0; go(y, 8); continue;
        }
    case 9:                                                          /* the city's edge: Proto Man whistles, and comes */
        switch (y->sub) {
        case 0: picture(y, 6); put(y, Y10_MEGA, -8, LINE, R_); y->timer = 60; y->sub = 1; continue;
        case 1: if (!fade_in(y) || !waited(y)) return 0; walk(y, Y10_MEGA, 1, 0xC8, 0x160); y->whistle = 0; y->sub = 2; continue;
        case 2:
            if (!y->whistle && a[Y10_MEGA].x > 0x4000) { y->whistle = 1; mm6_s10_sfx(SE_WHISTLE); }
            if (!stands(y, Y10_MEGA)) return 0;
            pose(&a[Y10_MEGA], 0, R_); y->timer = 12; y->sub = 3; return 0;
        case 3: if (!waited(y)) return 0; pose(&a[Y10_MEGA], 5, R_); y->sub = 4; continue;
        case 4:
            if (mm6_music10_sfx_on(SE_WHISTLE)) return 0;
            put(y, Y10_PROTO, 0x40, -0xA, R_); a[Y10_PROTO].ty = LINE * 256; a[Y10_PROTO].mode = AM_BEAM_IN;
            y->sub = 5; return 0;
        case 5:
            if (!stands(y, Y10_PROTO)) return 0;
            pose(&a[Y10_PROTO], 5, N_); pose(&a[Y10_MEGA], 0, N_); y->timer = 40; y->sub = 6; return 0;
        case 6: if (!waited(y)) return 0; first_page(y, POP, time_of(y->next)); y->sub = 7; return 0;
        case 7: if (!tick(y, 0) || !held_page(y)) return 0; text(y, POP_OUT); y->timer = 60; y->sub = 8; continue;
        case 8: if (!more(y)) return 0; y->sub = 9; continue;
        default: if (!fade_out(y)) return 0; leave(y); go(y, 10); continue;
        }
    default:                                                         /* 11: over, or START */
        y->bright = (uint8_t)(y->bright > 8 ? y->bright - 8 : 0);
        if (y->bright) return 0;
        if (!y->sub) { y->sub = 1; return 0; }
        leave(y); y->boom = 0;
        mm6_s10_song(-1); mm6_music10_sfx_stop(SE_FLY); mm6_music10_sfx_stop(SE_WHISTLE);
        return 1;
    }
}

/* ---- people and effects, after the state */
static void actor(Sty10 *y, int who)
{
    Act10 *p = &y->a[who];
    if (!p->on) return;
    if (p->mt < 0x7FFF) ++p->mt;
    switch (p->mode) {
    case AM_WALK:
        p->x += p->vx;
        if ((p->x > p->tx ? p->x - p->tx : p->tx - p->x) < 0x800) p->mode = AM_STAND;
        break;
    case AM_FALL:                                                    /* Wily, thrown ($8011FE1C) */
        p->y += p->vy; p->x += p->vx; p->vy -= 8;
        if (p->vy <= 0 || p->y > 0x6E00) p->mode = AM_STAND;
        break;
    case AM_BEAM_IN: if ((p->y += 0x600) >= p->ty) { p->y = p->ty; p->mode = AM_LANDS; p->mt = 0; mm6_s10_sfx(SE10_APPEAR); } break;
    case AM_LANDS: if (mm6_shop_motion_over(S10(FX), 7, p->mt)) p->mode = AM_STAND; break;
    default: break;
    }
}
static void effects(Sty10 *y)
{
    if (y->fly && !mm6_music10_sfx_on(SE_FLY)) mm6_s10_sfx(SE_FLY);
    if (y->boom == 2 && mm6_music10_song() != SONG_CITY) for (int i = 0; i < 4; ++i) {   /* four explosions, again and again ($801201E4) */
        if (y->blast_t[i]) { if (mm6_shop_motion_over(S10(BLAST), i, y->blast_t[i]++)) { y->blast_t[i] = 0; y->blast[i] = 0x50; } }
        else if (y->blast[i]) --y->blast[i];
        else { y->blast_t[i] = 1; mm6_s10_sfx(SE10_EXPLOSION); }
    }
    if (y->puff) {                                                   /* the smoke round Wily */
        const int m = y->puff == 1 ? 0 : 10;
        if (mm6_shop_motion_over(S10(FX), m, ++y->puff_t)) {
            y->rnd = (uint16_t)(y->rnd * 25173u + 13849u);
            y->puff = 2; y->puff_t = 0;
            y->px = (int8_t)(8 - 8 * (int)((y->rnd >> 8) % 3)); y->py = (int8_t)(8 - 8 * (int)((y->rnd >> 12) % 3));
        }
    }
}

void mm6_y10_start(Sty10 *y) { memset(y, 0, sizeof *y); y->txt = 3; y->pf = 0xFF; y->prev = 0xFF; y->pic = 8; }
int mm6_y10_step(Sty10 *y, uint8_t held)
{
    const uint8_t pressed = (uint8_t)(held & ~y->prev);
    y->prev = held;
    if (y->ok && y->st != 11 && (pressed & PAD_START)) { go(y, 11); y->fly = 0; mm6_music10_sfx_stop(SE_FLY); }
    if (run(y)) return 1;
    for (int i = 0; i < Y10_COUNT; ++i) actor(y, i);
    effects(y);
    colors(y);
    return 0;
}

static void draw(const Sty10 *y, int who)
{
    const Act10 *p = &y->a[who];
    if (!p->on) return;
    if (p->mode >= AM_BEAM_IN) mm6_s9_sprite(S10(FX), p->mode == AM_LANDS ? 7 : 6, p->mt, p->x >> 8, p->y >> 8, 0, S10(k_set[who]));
    else mm6_s9_sprite(S10(k_set[who]), p->motion, p->mt, p->x >> 8, p->y >> 8, p->flip, 0);
}
void mm6_y10_draw(const Sty10 *y)
{
    mm6_s9_clear();
    if (!y->st || !y->bright) return;
    mm6_s9_palette(F10_STORY, y->pic == 8 ? 0 : y->pic);
    if (y->pf != 0xFF) mm6_s9_colors(F10_STORY, y->pe, y->pf, 0);
    mm6_s9_screen(F10_STORY, y->pic, y->pic == 8 ? 0 : y->pic, 0, 0, 0, 0, NULL, 0);
    if (y->page) {
        mm6_s9_palette(F10_STXT, 0);
        mm6_s9_colors(F10_STXT, 0, y->txt, 4);
        char key[24];                                                /* [ES] our own pages: Mega Man 10 has none in Spanish */
        snprintf(key, sizeof key, "MM10 PAGE %d", y->page - 1);
        const int own = y->page == 1 ? mm6_s9_own_page(key, 104, 176) : mm6_s9_own_page(key, y->page > 10 && y->page < 19 ? -1 : 32, 168);
        if (own && y->page == 1) mm6_s9_clip(0, 176);                /* (the list of the games: only its last line, AND..., is ours) */
        if (!own || y->page == 1) mm6_s9_screen(F10_STXT, y->page - 1, 0, 0, y->page > 2 ? 21 : 0, 0, 0, NULL, 0);
        mm6_s9_clip(0, P9_LINES);
    }
    if (y->boom == 2) for (int i = 3; i >= 0; --i) if (y->blast_t[i]) mm6_s9_sprite(S10(BLAST), i, y->blast_t[i] - 1, 128, 112, 0, 0);
    draw(y, Y10_RUSH); draw(y, Y10_WILY);                            /* these two stand behind the others */
    draw(y, Y10_BEAT); draw(y, Y10_LIGHT); draw(y, Y10_ROLL); draw(y, Y10_PROTO); draw(y, Y10_MEGA);
    if (y->puff) mm6_s9_sprite(S10(FX), y->puff == 1 ? 0 : 10, y->puff_t, (y->a[Y10_WILY].x >> 8) + y->px, (y->a[Y10_WILY].y >> 8) + y->py, 0, 0);
    mm6_s9_fade(y->bright);
}
int mm6_y10_valid(const Sty10 *y)
{
    int ok = y->st <= 11 && y->sub <= 9 && y->bright <= FULL && y->next <= 39 && y->page <= 39 && y->left <= 11 && y->pic <= 8 && y->txt < 4 &&
             y->pe < 4 && (y->pf == 0xFF || y->pf < 7) && y->puff <= 2 && y->boom <= 2 && y->gone <= 2 && y->puff_t < 0x1000;
    for (int i = 0; i < 3; ++i) {
        const Slot10 *s = &y->slot[i];
        ok &= s->on <= 1 && s->k <= 0x7FFF && (s->list == Y10_TEXT ? s->script < 4 : s->list == 0 ? s->script < 3 : (s->list == 2 || s->list == 3) && !s->script);
    }
    for (int i = 0; i < Y10_COUNT; ++i) ok &= y->a[i].mode <= AM_LANDS && y->a[i].motion < 16 && y->a[i].x > -0x100000 && y->a[i].x < 0x100000 && y->a[i].y > -0x100000 && y->a[i].y < 0x100000;
    return ok;
}

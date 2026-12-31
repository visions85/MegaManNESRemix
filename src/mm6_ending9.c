/* [MM9] Mega Man 9's ending (mm6_scene9.h): Wily begs, the trap, the castle falls (demo04.bin, 8008796C); two pages of text
 * (dm04_txt_en.bin); the staff roll with its pictures and the cast (demo05.bin, 80092F20); the last screen.
 *
 * The room is played by a list of steps (k_scene, MM9's director) that gives out cues; the actors wait for theirs and say
 * when they are done (`ff`). The staff roll follows from its clock alone. Messages wait for A, B or START as in MM9; B held
 * writes faster (in MM9 any button; A held skips the ending here, mm6_skip.c). */
#include "mm6_bass.h"
#include "mm6_scene9_int.h"
#include "mm6_music9.h"
#include "mm6_shop.h"
#include "mm6_tanks.h"
#include <string.h>

enum { SET_FX = 0, SET_WILY = 0x4E, SET_MEGA = 0x59, SET_BITS, SET_LIGHT, SET_PROTO, SET_LETTERS, SET_COP, SET_RUSH };
enum { SPEED = 0x160, FLOOR = 0x9F00, SCROLLED = 0x10000 };
enum { BTN_A = 0x80, BTN_B = 0x40, BTN_START = 0x10 };

/* ---- MM9's director ----------------------------------------------------------------------------------- */
enum { O_CUE, O_DONE, O_WAIT, O_MSG, O_FADE_IN, O_FADE_OUT, O_DARK, O_LIGHT, O_SCROLL, O_SONG, O_SFX, O_SFX_OVER, O_END };
enum { CUE_PROTO = 0x30 };                                           /* (Proto Man comes in the middle of cue $16) */
static const uint8_t k_scene[][2] = {
    {O_SONG, M9_WILYBEGS}, {O_FADE_IN, 16}, {O_CUE, 2}, {O_DONE, 0}, {O_WAIT, 30}, {O_CUE, 3}, {O_MSG, 0x15}, {O_WAIT, 60},
    {O_CUE, 4}, {O_DONE, 0}, {O_WAIT, 60}, {O_CUE, 5}, {O_MSG, 0x16}, {O_CUE, 6}, {O_DARK, 33}, {O_WAIT, 60},
    {O_CUE, 7}, {O_MSG, 0x17}, {O_CUE, 8}, {O_MSG, 0x18}, {O_CUE, 9}, {O_MSG, 0x19}, {O_CUE, 10}, {O_MSG, 0x1A}, {O_CUE, 11}, {O_MSG, 0x1B},
    {O_CUE, 12}, {O_MSG, 0x1C}, {O_CUE, 13}, {O_MSG, 0x1D}, {O_CUE, 14}, {O_MSG, 0x1E}, {O_CUE, 15}, {O_MSG, 0x1F}, {O_WAIT, 60},
    {O_CUE, 0x10}, {O_LIGHT, 31}, {O_WAIT, 90}, {O_CUE, 0x11}, {O_MSG, 0x20}, {O_CUE, 0x12}, {O_MSG, 0x21}, {O_CUE, 0x13}, {O_MSG, 0x22}, {O_WAIT, 30},
    {O_CUE, 0x14}, {O_SCROLL, 0}, {O_CUE, 0x15}, {O_MSG, 0x23}, {O_CUE, 0x16}, {O_SONG, 0xFF}, {O_SFX, SE9_WHISTLE}, {O_SFX_OVER, SE9_WHISTLE},
    {O_SONG, M9_WILYBEGS}, {O_CUE, CUE_PROTO}, {O_DONE, 0}, {O_WAIT, 30}, {O_MSG, 0x24}, {O_CUE, 0x17}, {O_MSG, 0x25}, {O_CUE, 0x18}, {O_MSG, 0x26},
    {O_CUE, 0x19}, {O_DONE, 0}, {O_WAIT, 60}, {O_CUE, 0x1A}, {O_DONE, 0}, {O_WAIT, 60}, {O_CUE, 0x1B}, {O_DONE, 0}, {O_WAIT, 60},
    {O_CUE, 0x1C}, {O_MSG, 0x27}, {O_WAIT, 30}, {O_SONG, 0xFF}, {O_CUE, 0x1D}, {O_DONE, 0}, {O_CUE, 0x1E}, {O_DONE, 0}, {O_WAIT, 90},
    {O_CUE, 0x1F}, {O_DONE, 0}, {O_WAIT, 30}, {O_CUE, 0x20}, {O_MSG, 0x28}, {O_WAIT, 30}, {O_CUE, 0x21}, {O_DONE, 0}, {O_WAIT, 180},
    {O_CUE, 0x22}, {O_MSG, 0x29}, {O_WAIT, 30}, {O_CUE, 0x23}, {O_DONE, 0}, {O_WAIT, 60}, {O_FADE_OUT, 18}, {O_CUE, 0x24}, {O_END, 0}};
enum { STEPS = sizeof k_scene / sizeof k_scene[0] };

/* ---- actors ------------------------------------------------------------------------------------------- */
static void motion(Act9 *a, int m) { if (a->motion != m) { a->motion = (uint8_t)m; a->mt = 0; } }
static void spawn(Act9 *a, int m, int x, int y, int flip, int vis)
{
    memset(a, 0, sizeof *a);
    a->on = 1; a->motion = (uint8_t)m; a->x = x * 256; a->y = y * 256; a->flip = (uint8_t)flip; a->vis = (uint8_t)vis;
}
static void next(Act9 *a) { ++a->st; a->n = 0; }
static int walk(Act9 *a, int dx, int to)                             /* 1 = there */
{
    a->x += dx;
    if (dx > 0 ? a->x < to * 256 : a->x > to * 256) return 0;
    a->x = to * 256;
    return 1;
}
static int over(unsigned set, const Act9 *a) { return mm6_shop_motion_over(set, a->motion, a->mt); }
static void beam(End9 *e, int who, int out)                          /* 80041028 */
{
    Act9 *a = &e->a[who];
    for (int i = 0; i < B9_BEAMS; ++i) {
        Beam9 *b = &e->beam[i];
        if (b->on) continue;
        memset(b, 0, sizeof *b);
        b->on = 1; b->out = (uint8_t)out; b->who = (uint8_t)who; b->x = a->x; b->ty = a->y; b->y = out ? a->y : 0; b->vy = out ? -0x200 : 0x200;
        a->vis = 0;
        if (out) mm6_s9_sfx(SE9_BEAM_OUT);
        return;
    }
}
static void beams(End9 *e)                                           /* in: falls, lands, the actor stands there; out: the reverse */
{
    for (int i = 0; i < B9_BEAMS; ++i) {
        Beam9 *b = &e->beam[i];
        if (!b->on) continue;
        ++b->mt;
        const int rise = b->out ? b->st == 1 : b->st == 0;
        if (rise) {
            b->y += b->vy;
            b->vy += b->out ? -0x80 : 0x80;
            if (b->vy > 0x600) b->vy = 0x600;
            if (b->vy < -0x600) b->vy = -0x600;
            if (b->out && b->y < -0x2000) { b->on = 0; e->ff = 1; }
            if (!b->out && b->y >= b->ty) { b->y = b->ty; b->st = 1; b->mt = 0; mm6_s9_sfx(SE9_BEAM_IN); }
        } else if (mm6_shop_motion_over(SET_FX, b->out ? 8 : 7, b->mt)) {
            b->mt = 0;
            if (b->out) b->st = 1;
            else { b->on = 0; e->a[b->who].vis = 1; e->ff = 1; }
        }
    }
}

static void mega(End9 *e, Act9 *a)
{
    switch (a->st) {
    case 0: motion(a, 1); a->flip = 1; if (walk(a, SPEED, 0x60)) { motion(a, 0); e->ff |= 1; next(a); } break;
    case 1: if (e->cue == 0x14) { motion(a, 1); next(a); } break;    /* walks on the spot: the room moves */
    case 2: if (e->cue == 0x15) { motion(a, 0); next(a); } break;
    case 3: if (e->cue == 0x16) { motion(a, 1); next(a); } break;
    case 4: if (walk(a, SPEED, 0x88)) { motion(a, 0); a->flip = 0; next(a); } break;
    case 5: if (e->cue == 0x1A) { motion(a, 1); a->flip = 1; next(a); } break;
    case 6: if (walk(a, SPEED, 0xAC)) { motion(a, 0); e->ff = 1; next(a); } break;
    case 7: if (e->cue == 0x1B) { motion(a, 2); next(a); } break;
    case 8: if (++a->n >= 0x78) { e->ff = 1; motion(a, 7); next(a); } break;
    case 9: if (e->cue == 0x1F) { motion(a, 8); next(a); } break;
    case 10: if (over(SET_MEGA, a)) { e->ff = 1; next(a); } break;
    case 11: if (e->cue == 0x21) { motion(a, 9); next(a); } break;
    case 12: if (over(SET_MEGA, a)) { e->ff = 1; next(a); } break;
    case 13: if (e->cue == 0x23 && ++a->n >= 4) { beam(e, A9_MEGA, 1); next(a); } break;
    default: break;
    }
}
static void wily(End9 *e, Act9 *a)
{
    switch (a->st) {
    case 0: motion(a, 0x1C); a->flip = 1; if (walk(a, SPEED, 0xA0)) { motion(a, 1); a->flip = 0; e->ff |= 2; next(a); } break;
    case 1: if (e->cue == 0x14) { motion(a, 3); a->flip = 1; next(a); } break;
    case 2: if (++a->n >= 0x74) { motion(a, 2); next(a); } break;
    case 3: if (e->cue == 0x15) { motion(a, 2); next(a); } break;
    case 4: if (e->cue == 0x1D) { a->flip = 0; motion(a, 2); a->vy = -0x400; next(a); } break;
    case 5:
        a->y += a->vy;
        if ((a->vy += 0x40) > 0x700) a->vy = 0x700;
        if (a->y >= 0xA000) { a->y = 0xA000; e->ff = 1; motion(a, 3); next(a); }
        break;
    case 6: if (walk(a, -SPEED, -0x20)) a->on = 0; break;
    default: break;
    }
}
static void rush(End9 *e, Act9 *a)
{
    if (a->st == 0) { beam(e, A9_RUSH, 0); next(a); }
    else if (a->st == 1 && e->cue == 6) { motion(a, 3); next(a); }
    else if (a->st == 2 && e->cue == 0x10) { beam(e, A9_RUSH, 1); next(a); }
}
static void puffs(End9 *e, const Act9 *a)
{
    for (int k = 0; k < 2; ++k)
        for (int i = 0; i < B9_PUFFS; ++i)
            if (!e->puff[i].on) { e->puff[i] = (Bit9){1, 5, 0, 30, a->x + (k ? 0x800 : -0x800), a->y - (k ? 0x1800 : 0x1000), -0xC0}; break; }
}
static void light(End9 *e, Act9 *a)                                  /* Wily's Dr. Light robot */
{
    if (a->st == 0 && e->cue == 0x1A) { motion(a, 1); next(a); }
    else if (a->st == 1 && e->cue == 0x1B) { motion(a, 2); a->x += 0x800; e->sounds = 4; next(a); }
    else if (a->st == 2 && ++a->n >= 0x78) { motion(a, 4); next(a); }
    else if (a->st >= 3) {
        if (a->st == 3 && a->n == 0x3C) { motion(a, 3); ++a->st; }
        if (a->n++ % 0x10 == 0) puffs(e, a);
        if (a->n >= 0x100) a->n = 0xF0 + (a->n & 15);
    }
    if (e->sounds && a->st >= 2 && !mm6_music9_sfx_on(SE9_SHOCK)) { --e->sounds; mm6_s9_sfx(SE9_SHOCK); }
}
static void proto(End9 *e, Act9 *a)
{
    switch (a->st) {
    case 0: beam(e, A9_PROTO, 0); next(a); break;
    case 1: if (e->cue == 0x19) { beam(e, A9_PROTO, 1); next(a); } break;
    case 2: if (e->cue == 0x22) { a->x = 0x9C00; beam(e, A9_PROTO, 0); next(a); } break;
    case 3: if (e->cue == 0x23 && a->vis) { beam(e, A9_PROTO, 1); next(a); } break;
    default: break;
    }
}
static void cop(End9 *e, Act9 *a, int second)
{
    if (a->st == 0 && ++a->n >= (second ? 0x82 : 0x1E)) { motion(a, 1); next(a); }
    else if (a->st == 1 && e->cue == 0x1E) { motion(a, 3); a->flip = 0; next(a); }
    else if (a->st == 2 && walk(a, -SPEED, -0x20)) { a->on = 0; if (second) e->ff = 1; }
}
static void button(End9 *e, Act9 *a)                                 /* Wily jumps on it */
{
    if (a->st == 0 && e->cue == 0x1D && ++a->n >= 0x19) { motion(a, 5); mm6_s9_sfx(SE9_SWITCH); next(a); }
}
/* what falls: {frame, kind, x}; the list starts again after $1C2 */
static const struct { uint16_t t; uint8_t kind, x; } k_fall[] = {
    {0x1, 0, 0x20}, {0xA, 0, 0x08}, {0x1E, 1, 0x46}, {0x2C, 2, 0x60}, {0x32, 0, 0xE6}, {0x3B, 1, 0x6E}, {0x50, 1, 0x00}, {0x64, 2, 0x80}, {0x6E, 1, 0x8C},
    {0x78, 0, 0x6B}, {0x8C, 2, 0x4D}, {0x96, 2, 0x3C}, {0xB4, 1, 0x96}, {0xDC, 0, 0xF0}, {0xEC, 0, 0x08}, {0x10E, 1, 0x10}, {0x10E, 1, 0x64}, {0x122, 0, 0xE0},
    {0x12F, 2, 0x63}, {0x154, 0, 0xC8}, {0x160, 2, 0x1D}, {0x177, 0, 0x37}, {0x190, 1, 0xB0}};
static void alarm(End9 *e, Act9 *a)
{
    if (e->cue < 0x1E || e->cue >= CUE_PROTO) return;
    if (!e->siren) { if (mm6_music9_sfx_on(SE9_SWITCH)) return; e->siren = 1; }
    if (!mm6_music9_sfx_on(SE9_COLLAPSE)) mm6_s9_sfx(SE9_COLLAPSE);
    if (!mm6_music9_sfx_on(SE9_ALARM)) mm6_s9_sfx(SE9_ALARM);
    a->n = (uint16_t)((a->n + 1) % 0x18);
    a->vis = !(a->n & 0x10);
    ++e->debris_t;
    for (unsigned i = 0; i < sizeof k_fall / sizeof k_fall[0]; ++i) {
        if (k_fall[i].t != e->debris_t) continue;
        for (int k = 0; k < B9_DEBRIS; ++k)
            if (!e->debris[k].on) { e->debris[k] = (Bit9){1, (uint8_t)(1 + k_fall[i].kind), (uint8_t)(mm6_tanks_random() & 1), 0, k_fall[i].x * 256, -0x2000, 0}; break; }
    }
    if (e->debris_t >= 0x1C2) e->debris_t = 0;
}
static const uint8_t k_set[A9_COUNT] = {SET_BITS, SET_BITS, SET_WILY, SET_LIGHT, SET_COP, SET_COP, SET_WILY, SET_PROTO, SET_RUSH, SET_MEGA};

static void actors(End9 *e)
{
    for (int i = 0; i < A9_COUNT; ++i) {
        Act9 *a = &e->a[i];
        if (!a->on) continue;
        ++a->mt;
        if (a->mt == 0xFFFF) a->mt = 0x8000;
        switch (i) {
        case A9_ALARM: alarm(e, a); break;
        case A9_BUTTON: button(e, a); break;
        case A9_BOWS: if (e->cue >= 0x10) a->on = 0; else a->motion = (uint8_t)(e->cue - 1); break;      /* one more Wily at each cue */
        case A9_LIGHT: light(e, a); break;
        case A9_COP1: case A9_COP2: cop(e, a, i == A9_COP2); break;
        case A9_WILY: wily(e, a); break;
        case A9_PROTO: proto(e, a); break;
        case A9_RUSH: rush(e, a); break;
        default: mega(e, a); break;
        }
    }
    beams(e);
    for (int i = 0; i < B9_PUFFS; ++i) if (e->puff[i].on) { e->puff[i].y += e->puff[i].vy; if (!--e->puff[i].t) e->puff[i].on = 0; }
    for (int i = 0; i < B9_DEBRIS; ++i) {
        Bit9 *d = &e->debris[i];
        if (!d->on) continue;
        d->y += d->vy;
        if ((d->vy += 0x40) > 0x700) d->vy = 0x700;
        if (d->y >= 0xA000) d->on = 0;
    }
}
static void cue(End9 *e, int c)
{
    e->cue = (uint8_t)c; e->ff = 0;
    if (c == 2) { spawn(&e->a[A9_MEGA], 1, -0x48, 0x9F, 1, 1); spawn(&e->a[A9_WILY], 0x1C, -0x10, 0x9F, 1, 1); }
    if (c == 4) spawn(&e->a[A9_RUSH], 0, 0x78, 0x9F, 1, 0);
    if (c == 7) spawn(&e->a[A9_BOWS], 6, 0x80, 0x68, 0, 1);
    if (c >= 7 && c <= 0xF) e->pics = (uint8_t)(c - 6);
    if (c == 0x10) e->pics = 0;
    if (c == 0x14) {
        spawn(&e->a[A9_BUTTON], 4, 0x136, 0x8D, 0, 1); spawn(&e->a[A9_LIGHT], 0, 0x1BC, 0x90, 0, 1);
        spawn(&e->a[A9_COP1], 2, 0x114, 0x9F, 1, 1); spawn(&e->a[A9_COP2], 2, 0x1F0, 0x9F, 0, 1); spawn(&e->a[A9_ALARM], 0, 0x184, 0x28, 0, 0);
    }
    if (c == CUE_PROTO) spawn(&e->a[A9_PROTO], 0, 0x68, 0x9F, 1, 0);
    if (c == 0x24) { memset(e->a, 0, sizeof e->a); memset(e->beam, 0, sizeof e->beam); memset(e->debris, 0, sizeof e->debris); memset(e->puff, 0, sizeof e->puff); }
}

/* ---- messages: pages of two lines; $FC a new line (every second one blank), $FD the next page, $FE / $FF the end -------- */
static int letters(const uint8_t *p, int len, int at, int *end)      /* from `at` to the end of its page; *end: what stopped it */
{
    int n = 0;
    for (; at < len && p[at] < 0xFD; ++at) ++n;
    *end = at < len ? p[at] : 0xFE;
    return n;
}
static int message(End9 *e, int id, uint8_t held, uint8_t pressed)   /* 1 = read */
{
    int len, end;
    const uint8_t *p = mm6_s9_message(id, &len);
    if (e->msg != id) { e->msg = (uint8_t)id; e->msg_at = e->msg_shown = 0; e->msg_wait = 0; }
    int n = letters(p, len, e->msg_at, &end);
    if (e->msg_shown < n) {
        if (++e->msg_wait < ((held & BTN_B) ? 2 : 5)) return 0;
        e->msg_wait = 0;
        while (++e->msg_shown < n && p[e->msg_at + e->msg_shown - 1] == 0xFC) {}
        return 0;
    }
    ++e->msg_wait;
    if (!(pressed & (BTN_A | BTN_B | BTN_START))) return 0;
    e->msg_wait = 0;
    if (end == 0xFD) { e->msg_at = (uint16_t)(e->msg_at + n + 1); e->msg_shown = 0; return 0; }
    e->msg = 0;
    return 1;
}
static void message_draw(const End9 *e)
{
    enum { X = 32, Y = 23 * 8 };
    int len, end, x = X, y = Y;
    if (!e->msg) return;
    const uint8_t *p = mm6_s9_message(e->msg, &len);
    int n = letters(p, len, e->msg_at, &end);
    for (int i = 0; i < e->msg_shown && i < n; ++i) {
        int c = p[e->msg_at + i];
        if (c == 0xFC) { x = X; y += 8; } else { i += mm6_s9_letter(p + e->msg_at + i, (e->msg_shown < n ? e->msg_shown : n) - i, x, y) - 1; x += 8; }
    }
    if (e->msg_shown >= n && !(e->msg_wait & 8)) {                   /* a small arrow: read on */
        for (int r = 0; r < 4; ++r) for (int k = r; k < 8 - r; ++k) mm6_s9_dot(X + 0x5C + k, Y + 0x1A + r);
    }
}

/* ---- the room ------------------------------------------------------------------------------------------- */
static int room_step(End9 *e, uint8_t held, uint8_t pressed)
{
    ++e->lights;
    if (e->lights == 0xFFFC) e->lights = 0;                          /* (a whole number of rounds) */
    for (int guard = 0; guard < 8; ++guard) {
        const int op = k_scene[e->pc][0], arg = k_scene[e->pc][1];
        int done = 1;
        switch (op) {
        case O_CUE: cue(e, arg); break;
        case O_DONE: done = e->cue == 2 ? e->ff == 3 : e->ff; break;
        case O_WAIT: done = ++e->n >= arg; break;
        case O_MSG: done = message(e, arg, held, pressed); pressed = 0; break;
        case O_FADE_IN: done = ++e->n >= arg; e->fade = (uint8_t)(e->n * 2); break;
        case O_FADE_OUT: done = ++e->n >= arg; e->fade = (uint8_t)(e->n >= 16 ? 0 : 32 - 2 * e->n); break;
        case O_DARK: e->dark = 1; done = ++e->n >= arg; break;
        case O_LIGHT: e->dark = 2; done = ++e->n >= arg; if (done) { e->dark = 0; e->lights = 0; } break;
        case O_SCROLL:
            e->scroll += SPEED;
            for (int i = 0; i < A9_COUNT; ++i) if (e->a[i].on && (i <= A9_COP2 || (i == A9_WILY && e->a[i].st >= 3))) e->a[i].x -= SPEED;
            done = e->scroll >= SCROLLED;
            break;
        case O_SONG: mm6_s9_song(arg == 0xFF ? -1 : arg); break;
        case O_SFX: mm6_s9_sfx(arg); break;
        case O_SFX_OVER: done = !mm6_music9_sfx_on(arg) || ++e->n > 600; break;
        default: return 1;
        }
        if (!done) break;
        e->n = 0; ++e->pc;
    }
    actors(e);
    return 0;
}
static int timed(int t, const uint8_t (*k)[2], int n) { for (int i = 0; i < n - 1; ++i) { if (t < k[i][1]) return k[i][0]; t -= k[i][1]; } return k[n - 1][0]; }
static void room_draw(const End9 *e)
{
    static const uint8_t lamps_out[4][2] = {{3, 8}, {4, 8}, {5, 8}, {6, 1}}, lamps_in[5][2] = {{6, 1}, {3, 8}, {4, 12}, {5, 15}, {0, 1}};
    static const uint8_t wall_out[4][2] = {{0, 8}, {1, 8}, {2, 8}, {3, 1}}, wall_in[4][2] = {{3, 8}, {2, 8}, {1, 8}, {0, 1}};
    static const uint8_t cell[9][2] = {{1, 1}, {11, 1}, {21, 1}, {1, 6}, {11, 6}, {21, 6}, {1, 12}, {11, 12}, {21, 12}};
    /* while the room gets dark or light again (dark 1, 2) the step's own count runs; later steps find it dark */
    const int changing = k_scene[e->pc][0] == O_DARK || k_scene[e->pc][0] == O_LIGHT, t = changing ? e->n : 999;
    const int blank = e->pc > 0 && k_scene[e->pc - 1][0] == O_CUE && k_scene[e->pc][0] == O_LIGHT && e->n == 0;
    mm6_s9_clear();
    mm6_s9_palette(F9_ROOM, 0);
    mm6_s9_colors(F9_ROOM, 0, e->dark == 1 ? timed(t, lamps_out, 4) : e->dark == 2 && !blank ? timed(t, lamps_in, 5) : e->lights / 0x14 % 3, 1);
    mm6_s9_colors(F9_ROOM, 1, e->dark == 1 ? timed(t, wall_out, 4) : e->dark == 2 ? timed(t, wall_in, 4) : 0, 2);
    mm6_s9_screen(F9_ROOM, 0, 0, 0, 0, -(int)((e->scroll > SCROLLED ? SCROLLED : e->scroll) >> 8), 0, 0, 0);
    for (int i = 0; i < e->pics; ++i) {
        mm6_s9_rect(cell[i][0] * 8, cell[i][1] * 8, cell[i][0] * 8 + 80, cell[i][1] * 8 + 48);
        mm6_s9_screen(F9_ROOM, 1 + i, 0, cell[i][0], cell[i][1], 0, 0, 0, 0);
    }
    for (int i = 0; i < A9_COUNT; ++i) {
        const Act9 *a = &e->a[i];
        if (a->on && a->vis) mm6_s9_sprite(k_set[i], a->motion, a->mt, a->x >> 8, a->y >> 8, a->flip, 0);
    }
    for (int i = 0; i < B9_BEAMS; ++i) {
        const Beam9 *b = &e->beam[i];
        if (b->on) mm6_s9_sprite(SET_FX, b->out ? (b->st ? 6 : 8) : (b->st ? 7 : 6), b->mt, b->x >> 8, b->y >> 8, 0, k_set[b->who]);
    }
    for (int i = 0; i < B9_PUFFS; ++i) if (e->puff[i].on) mm6_s9_sprite(SET_LIGHT, 5, 30 - e->puff[i].t, e->puff[i].x >> 8, e->puff[i].y >> 8, 0, 0);
    for (int i = 0; i < B9_DEBRIS; ++i) if (e->debris[i].on) mm6_s9_sprite(SET_BITS, e->debris[i].motion, 0, e->debris[i].x >> 8, e->debris[i].y >> 8, e->debris[i].flip, 0);
    mm6_s9_rect(0, 22 * 8, 256, P9_LINES);
    message_draw(e);
    mm6_s9_fade(e->fade);
}

/* ---- two pages of text ------------------------------------------------------------------------------------ */
enum { PAGE_SHOWN = 24 + 0x3FC, PAGE_N = PAGE_SHOWN + 24 + 8 };
static int pages_step(End9 *e)
{
    if (e->clock == 0) mm6_s9_song(M9_EPILOGUE);
    if (e->clock == PAGE_N + 24 + 0x37C) mm6_music9_fade();
    return ++e->clock >= 2 * PAGE_N;
}
static void pages_draw(const End9 *e)
{
    int page = (int)e->clock / PAGE_N, t = (int)e->clock % PAGE_N;
    mm6_s9_clear();
    if (page > 1) return;
    mm6_s9_palette(F9_PAGES, 0);
    mm6_s9_colors(F9_PAGES, 0, t < PAGE_SHOWN ? mm6_s9_fade_in(t) : mm6_s9_fade_out(t - PAGE_SHOWN), 0);
    mm6_s9_screen(F9_PAGES, page, 0, 0, 0, 0, 0, 0, 0);
}

/* ---- the staff roll: its clock runs a frame at a time to $2E00 ------------------------------------------------- */
enum { ROLL_END = 0x2E00, PIC_FIRST = 0x542, PIC_EVERY = 0x596, PIC_OUT = 0x154, STARS_AGAIN = PIC_OUT + 0x40, STARS_OUT = 0x3C2, FIRST_OUT = 0x502,
       TEXT_FIRST = 0x40, TEXT_EVERY = 0x134, TEXT_OUT = 0xF4, TEXTS = 38, PICS = 8, CAST_FIRST = 0x140 };
static const uint16_t k_stars[] = {10, 980, 24, 1012, 29, 887, 36, 544, 42, 1023, 45, 903, 48, 346, 50, 859, 58, 627, 72, 732, 77, 129, 84, 687, 90, 612, 93, 356,
    96, 654, 98, 470, 0xFFFF};
static const uint16_t k_stars_end[] = {2, 614, 5, 482, 10, 481, 13, 984, 16, 634, 24, 805, 26, 109, 29, 517, 36, 656, 42, 475, 45, 666, 48, 1003, 50, 331, 58, 288,
    72, 189, 77, 878, 85, 537, 96, 154, 98, 24, 128, 392, 136, 1013, 141, 649, 148, 753, 154, 616, 157, 289, 162, 903, 165, 427, 170, 530, 173, 816, 178, 925,
    184, 742, 186, 929, 189, 505, 196, 939, 202, 346, 205, 859, 208, 627, 210, 732, 0xFFFF};
/* the cast, 16 groups: sprite set, first motion (the next when it stands, the one after when it goes), place from $80, $70 */
static const uint8_t k_group[16] = {6, 1, 5, 1, 5, 1, 4, 1, 6, 1, 6, 1, 4, 1, 5, 1};
static const struct { uint8_t set, motion; int8_t x, y; } k_cast[] = {
    {0x14, 6, 64, -62}, {0x7, 4, 0, -8}, {0x15, 9, 56, -8}, {0x3E, 7, 0, -77}, {0x22, 2, -59, -56}, {0x5, 1, -55, -8}, {0x44, 8, 0, -8},
    {0x62, 4, 32, -8}, {0x63, 6, 82, -8}, {0x9, 3, -24, -24}, {0x33, 9, 8, -64}, {0x34, 1, 8, -64}, {0x37, 12, 0, -8}, {0x23, 3, 0, -8},
    {0xB, 5, -40, -73}, {0x42, 5, 32, -64}, {0x31, 5, 64, -8}, {0x26, 25, -68, -8}, {0x4A, 11, 0, -8}, {0xF, 8, 0, -8}, {0xA, 3, 0, -72},
    {0x11, 4, 64, -40}, {0x2A, 1, -67, -44}, {0x3A, 11, 0, -20}, {0x12, 3, 0, -8}, {0x2, 11, -59, -8}, {0x1, 18, -59, -8}, {0x6, 1, 24, -72},
    {0xC, 3, 56, -8}, {0x2F, 4, -40, -69}, {0x3D, 6, 0, -8}, {0xE, 2, -29, -35}, {0x16, 1, 32, -28}, {0xD, 2, -72, -64}, {0x2, 8, 0, -8},
    {0xD, 2, 68, -72}, {0x2B, 2, 0, -88}, {0x3F, 15, 0, -8}, {0x13, 5, -79, -8}, {0x21, 5, 80, -8}, {0x61, 7, 40, -88}, {0x46, 20, 0, -8},
    {0x40, 7, 0, -8}, {0x1E, 4, 42, -80}, {0x4, 3, 0, -58}, {0x28, 10, 60, -8}, {0x25, 1, -45, -88}, {0x10, 4, -57, -8}, {0x3B, 9, 0, -8}};

static int roll_step(End9 *e)
{
    if (e->clock == 0) mm6_s9_song(M9_STAFFROLL);
    return ++e->clock >= ROLL_END;
}
static void cast(int period, int t)                                  /* t: since its stars came */
{
    enum { WAIT = 72, MOVE = 148, EACH = 3 * MOVE + 2 };
    if ((t -= WAIT) < 0 || t >= 2 * EACH || period >= 8) return;
    const int g = period * 2 + t / EACH;
    int first = 0, x;
    t %= EACH;
    if (t >= 3 * MOVE) return;
    const int leg = t / MOVE, s = t % MOVE;
    x = leg == 0 ? 0x180 - 0x100 * (s + 1) / MOVE : leg == 1 ? 0x80 : 0x80 - 0x100 * (s + 1) / MOVE;
    for (int i = 0; i < g; ++i) first += k_group[i];
    for (int i = first + k_group[g] - 1; i >= first; --i)
        mm6_s9_sprite(k_cast[i].set, k_cast[i].motion + leg, s, x + k_cast[i].x, 0x70 + k_cast[i].y, 0, 0);
}
static void roll_draw(const End9 *e)
{
    const int c = (int)e->clock;
    int stars = -1, out = FIRST_OUT, came = 0, period = 0, pic = -1, pic_t = 0;
    mm6_s9_clear();
    if (c < PIC_FIRST) stars = c;
    else {
        int n = (c - PIC_FIRST) / PIC_EVERY, t = (c - PIC_FIRST) % PIC_EVERY;
        if (n >= PICS) { n = PICS - 1; t += PIC_EVERY; }
        if (t < STARS_AGAIN) { pic = n; pic_t = t; } else { stars = t - STARS_AGAIN; out = STARS_OUT; period = n + 1; came = 1; }
    }
    if (pic >= 0) {
        mm6_s9_colors(F9_ROLL, 2 + pic, pic_t < PIC_OUT ? mm6_s9_fade_in(pic_t) : mm6_s9_fade_out(pic_t - PIC_OUT), 0);
        mm6_s9_screen(F9_ROLL, pic == 0 && mm6_shop_costume() ? 0x33 : pic, pic, 0, 0, 0, 0, 0, 0);   /* Roll in her costume */
    } else {
        mm6_s9_palette(F9_ROLL, 8);
        mm6_s9_colors(F9_ROLL, 1, stars >= out ? mm6_s9_fade_out(stars - out) : came ? mm6_s9_fade_in(stars) : 0, 0);
        mm6_s9_screen(F9_ROLL, 8, 8, 0, 0, 0, 0, k_stars, c);
        if (stars < out) cast(period, came ? stars : stars - CAST_FIRST);
    }
    if (c >= TEXT_FIRST) {
        const int k = (c - TEXT_FIRST) / TEXT_EVERY, t = (c - TEXT_FIRST) % TEXT_EVERY;
        if (k < TEXTS && t < TEXT_OUT + 24) {
            const int scr = k < 18 ? 9 + k : k == 18 ? 0x1D : k == 19 ? 0x1F : 0x20 + k - 20;
            mm6_s9_colors(F9_ROLL, 0, t < TEXT_OUT ? mm6_s9_fade_in(t) : mm6_s9_fade_out(t - TEXT_OUT), 4);
            mm6_s9_screen(F9_ROLL, scr, 9, 0, 14, 0, 0, 0, 0);
        }
    }
    mm6_s9_fade(c * 2);
}

/* ---- the last screen: Mega Man shoots the maker's name ----------------------------------------------------------- */
enum { L_IN = 24 + 60, L_LAND = L_IN + 48, L_SHOOT = L_LAND + 90, L_EACH = 12, L_DONE = L_SHOOT + 16 * L_EACH + 16, L_BEAM = L_DONE + 240, L_OUT = L_BEAM + 480, L_END = L_OUT + 16 + 60 };
static int last_step(End9 *e)
{
    const int c = (int)++e->clock;
    if (c == L_LAND - 8) mm6_s9_sfx(SE9_BEAM_IN);
    if (c >= L_SHOOT && c < L_SHOOT + 16 * L_EACH && (c - L_SHOOT) % L_EACH == 0) mm6_s9_sfx(SE9_SHOT);
    if (c == L_BEAM) mm6_s9_sfx(SE9_BEAM_OUT);
    return c >= L_END;
}
static void last_draw(const End9 *e)
{
    static const uint8_t place[16] = {0x38, 0x40, 0x48, 0x50, 0x58, 0x60, 0x68, 0x70, 0x80, 0x88, 0x98, 0xA0, 0xA8, 0xB0, 0xB8, 0xC0};
    enum { X = 0xE0, Y = 0x78 };
    const unsigned MEGA = mm6_hair_set() ? mm6_hair_set() : 0x140u;      /* [HAIR] as MM9 */
    const int c = (int)e->clock;
    mm6_s9_clear();
    mm6_s9_palette(F9_ROLL, 8);
    mm6_s9_colors(F9_ROLL, 1, mm6_s9_fade_in(c), 0);
    mm6_s9_screen(F9_ROLL, 0x32, 8, 0, 0, 0, 0, k_stars_end, c);
    if (c >= L_IN && c < L_LAND - 8) {
        int y = 0, v = 0x200;
        for (int i = L_IN; i < c; ++i) { y += v; if ((v += 0x80) > 0x600) v = 0x600; }
        if (y > Y * 256) y = Y * 256;
        mm6_s9_sprite(SET_FX, 6, c - L_IN, X, y >> 8, 0, SET_MEGA);
    } else if (c >= L_LAND - 8 && c < L_LAND) mm6_s9_sprite(SET_FX, 7, c - L_LAND + 8, X, Y, 0, SET_MEGA);
    else if (c >= L_LAND && c < L_BEAM) mm6_s9_sprite(MEGA, c >= L_SHOOT && c < L_DONE ? 0xA : 0, c - L_LAND, X, Y, 0, SET_MEGA);
    else if (c >= L_BEAM) {
        int t = c - L_BEAM, n = 0, y = Y * 256, v = -0x200;
        while (n < t && !mm6_shop_motion_over(SET_FX, 8, n)) ++n;
        for (int i = n; i < t && y > -0x2000; ++i) { y += v; if ((v -= 0x80) < -0x600) v = -0x600; }
        if (y > -0x2000) mm6_s9_sprite(SET_FX, t > n ? 6 : 8, t > n ? t - n : t, X, y >> 8, 0, SET_MEGA);
    }
    for (int i = 0; i < 16; ++i) {
        int t = c - L_SHOOT - i * L_EACH, x = 0xCC - 4 * t;
        if (t >= 0) mm6_s9_sprite(SET_LETTERS, i, 0, x < place[i] ? place[i] : x, 0x6C, 0, 0);
    }
    if (c > L_OUT) mm6_s9_fade(c - L_OUT >= 16 ? 0 : 32 - 2 * (c - L_OUT));
}

/* ---- */
void mm6_e9_start(End9 *e, int p) { memset(e, 0, sizeof *e); e->part = (uint8_t)p; if (p == 3) mm6_s9_song(M9_STAFFROLL); }
int mm6_e9_step(End9 *e, uint8_t held, uint8_t pressed)
{
    int done = e->part == 0 ? room_step(e, held, pressed) : e->part == 1 ? pages_step(e) : e->part == 2 ? roll_step(e) : last_step(e);
    if (!done) return 0;
    if (e->part == 3) return 1;
    const int p = e->part + 1;
    if (e->part == 0) { mm6_music9_sfx_stop(SE9_COLLAPSE); mm6_music9_sfx_stop(SE9_ALARM); }
    memset(e, 0, sizeof *e);
    e->part = (uint8_t)p;
    return 0;
}
void mm6_e9_draw(const End9 *e) { if (e->part == 0) room_draw(e); else if (e->part == 1) pages_draw(e); else if (e->part == 2) roll_draw(e); else last_draw(e); }
int mm6_e9_valid(const End9 *e)
{
    int ok = e->part <= 3 && e->pc < STEPS && e->pics <= 9 && (!e->msg || (e->msg >= 0x15 && e->msg <= 0x29)) && e->msg_at < 1000 && e->msg_shown < 1000 && e->clock < 0x10000 &&
             e->scroll >= 0 && e->scroll < SCROLLED + SPEED;
    for (int i = 0; i < B9_BEAMS; ++i) ok &= e->beam[i].who < A9_COUNT;
    return ok;
}

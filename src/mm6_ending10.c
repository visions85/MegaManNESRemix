/* [MM10] Mega Man 10's story before the castle, its ending and its staff roll (mm6_scene10.h; tools/crossover/mm10/CASTLE_map.md).
 *
 * Scenes with actors are lists of steps ($80044DFC after four masters, $80046E18 Proto Man is ill, $800452B4 the base, $80045AE0 the city, $800460F0 the lab, $80047C5C Mega Man's
 * ending, $80048144 Proto Man's; Bass: $800474A4 he is ill, $80048640 his ending); "a few days later" ($80048B3C) and the staff roll ($8005346C) follow from their clocks.
 * Messages wait for A, B or START's skip as in MM10; START ends a scene (the whole story, or this part of the ending). */
#include "mm6_bass.h"
#include "mm6_scene10_int.h"
#include "mm6_music10.h"
#include "mm6_shop.h"
#include <math.h>
#include <string.h>

enum { BTN_A = 0x80, BTN_B = 0x40, BTN_START = 0x10 };
enum { SET_FX = 0, SET_WILY = 0x91, SET_TITLE = 0xA3, SET_BAND = 0xB3 };
static const uint8_t k_set[A10_COUNT] = {0x89, 0x8C, 0x8D, 0x88, SET_WILY, 0x8A, 0x9B, 0x8B, 0x90};      /* $80310DC4 */

enum { PIC_NONE, PIC_BASE, PIC_LOGO, PIC_CITY, PIC_NEWS, PIC_CLOSE, PIC_SPACE, PIC_TV, PIC_TV2, PIC_CASTLE, PIC_COUNT };
enum { O_PIC, O_IN, O_OUT, O_WAIT, O_PUT, O_WALK, O_FALL, O_BEAM_IN, O_BEAM_OUT, O_FREE, O_PAST, O_POSE, O_OVER, O_GONE, O_HIDE,
       O_SAY, O_TYPED, O_MORE, O_READ, O_SONG, O_FADE_SONG, O_SFX, O_THROW, O_FRAME, O_NUDGE, O_END };
#define R_ 0x80                                                      /* he looks right */
typedef struct { uint8_t op, who, motion; int16_t a, b; } Step10;
#define TALK(who, face, id) {O_POSE, who, 3 | (face), 0, 0}, {O_SAY, 0, 0, id, 0}, {O_TYPED, 0, 0, 0, 0}, {O_POSE, who, face, 0, 0}
#define SAY(id) {O_SAY, 0, 0, id, 0}, {O_READ, 0, 0, 0, 0}
#define READ {O_READ, 0, 0, 0, 0}
#define WAIT(n) {O_WAIT, 0, 0, n, 0}

static const Step10 k_base[] = {
    {O_PIC, 0, PIC_BASE, 0, 0}, {O_IN, 0, 0, 0, 0}, WAIT(20), {O_BEAM_IN, A10_MEGA, 0, 0x80, 0xA0}, {O_FREE, A10_MEGA, 0, 0, 0}, WAIT(32),
    {O_POSE, A10_MEGA, 7, 0, 0}, {O_SFX, 0, 0, 0x25, 0}, {O_OVER, A10_MEGA, 0, 0, 0}, WAIT(10),
    {O_POSE, A10_MEGA, 7, 0, 0}, {O_SFX, 0, 0, 0x25, 0}, {O_OVER, A10_MEGA, 0, 0, 0}, {O_POSE, A10_MEGA, 0, 0, 0}, WAIT(10), SAY(8),
    {O_POSE, A10_MEGA, 2, 0, 0}, {O_OVER, A10_MEGA, 0, 0, 0}, {O_SONG, 0, 0, 246, 0}, WAIT(10),
    {O_PUT, A10_LIGHT, R_, -8, 0xA0}, {O_WALK, A10_LIGHT, 1, 0x74, 0x160}, {O_FREE, A10_LIGHT, 0, 0, 0}, {O_POSE, A10_LIGHT, 2 | R_, 0, 0}, SAY(9),
    {O_PUT, A10_AUTO, 0, 0x104, 0xA0}, {O_WALK, A10_AUTO, 1, 0xB0, 0x200}, {O_FREE, A10_AUTO, 0, 0, 0},
    TALK(A10_AUTO, 0, 10), {O_MORE, 0, 0, 0, 0}, {O_POSE, A10_AUTO, 3, 0, 0}, {O_TYPED, 0, 0, 0, 0}, {O_POSE, A10_AUTO, 0, 0, 0}, READ,
    {O_PIC, 0, PIC_LOGO, 0, 0}, {O_FADE_SONG, 0, 0, 60, 0}, {O_SFX, 0, 0, 0x2B, 0}, WAIT(60), {O_OUT, 0, 0, 0, 0}, {O_END, 0, 0, 0, 0}};
static const Step10 k_city[] = {
    {O_PIC, 0, PIC_CITY, 0, 0}, {O_IN, 0, 0, 0, 0}, WAIT(28), {O_SONG, 0, 0, 247, 0}, {O_PIC, 0, PIC_NEWS, 0, 0}, WAIT(60), SAY(11),
    {O_PIC, 0, PIC_CITY, 0, 0}, SAY(12), WAIT(60), {O_OUT, 0, 0, 0, 0}, {O_END, 0, 0, 0, 0}};
static const Step10 k_lab[] = {
    {O_PIC, 0, PIC_BASE, 0, 0}, {O_PUT, A10_MEGA, 3, 0x80, 0xA0}, {O_PUT, A10_LIGHT, R_, 0x58, 0xA0}, {O_PUT, A10_AUTO, 2, 0xB0, 0xA0}, {O_IN, 0, 0, 0, 0},
    SAY(13), TALK(A10_LIGHT, R_, 14), READ, {O_PUT, A10_ROLL, R_, -8, 0xA0}, {O_WALK, A10_ROLL, 2, 0x72, 0x80}, {O_FADE_SONG, 0, 0, 60, 0}, {O_PAST, A10_ROLL, 0, 0x40, 0},
    TALK(A10_LIGHT, R_, 15), {O_FREE, A10_ROLL, 0, 0, 0}, WAIT(20), {O_POSE, A10_ROLL, 3 | R_, 0, 0}, READ, WAIT(20), {O_OUT, 0, 0, 0, 0}, WAIT(8),
    {O_HIDE, 0, 1, 0, 0}, {O_PIC, 0, PIC_CLOSE, 0, 0}, {O_SONG, 0, 0, 248, 0}, {O_SAY, 0, 0, 16, 0}, {O_IN, 0, 0, 0, 0}, READ, {O_OUT, 0, 0, 0, 0},
    {O_HIDE, 0, 0, 0, 0}, {O_POSE, A10_AUTO, 0, 0, 0}, {O_PUT, A10_PILL, 0, 0x72, 0x9B}, {O_PIC, 0, PIC_BASE, 0, 0}, {O_IN, 0, 0, 0, 0},
    TALK(A10_LIGHT, R_, 17), READ, SAY(18), SAY(19), SAY(20), SAY(21), {O_FADE_SONG, 0, 0, 60, 0}, {O_GONE, A10_PILL, 0, 0, 0}, {O_POSE, A10_MEGA, 0x10, 0, 0}, WAIT(40),
    {O_POSE, A10_MEGA, 4, 0, 0}, {O_SFX, 0, 0, SE10_RECOVERY, 0}, {O_OVER, A10_MEGA, 0, 0, 0}, WAIT(30), {O_SONG, 0, 0, 244, 0}, {O_POSE, A10_MEGA, 0, 0, 0},
    TALK(A10_LIGHT, R_, 22), READ, TALK(A10_AUTO, 0, 23), READ, SAY(24),
    {O_BEAM_OUT, A10_MEGA, 0, 0, 0}, {O_FREE, A10_MEGA, 0, 0, 0}, {O_FADE_SONG, 0, 0, 60, 0}, {O_OUT, 0, 0, 0, 0}, {O_END, 0, 0, 0, 0}};
static const Step10 k_four[] = {                                        /* (the songs' and sounds' numbers are the sound archive's) */
    {O_SONG, 0, 0, 244, 0}, {O_PIC, 0, PIC_TV, 0, 0}, {O_IN, 0, 0, 0, 0}, SAY(0), SAY(1), SAY(2), SAY(3), SAY(4), {O_OUT, 0, 0, 0, 0},
    {O_PIC, 0, PIC_TV2, 0, 0}, {O_IN, 0, 0, 0, 0}, SAY(5), SAY(6), SAY(7), {O_FADE_SONG, 0, 0, 60, 0}, {O_OUT, 0, 0, 0, 0}, {O_END, 0, 0, 0, 0}};
static const Step10 k_cure[] = {
    {O_PIC, 0, PIC_CASTLE, 0, 0}, {O_PUT, A10_MEGA, R_, -8, 142}, {O_PUT, A10_PROTO, R_, -52, 142}, {O_WALK, A10_MEGA, 1, 208, 0x160}, {O_WALK, A10_PROTO, 1, 128, 0x160},
    {O_IN, 0, 0, 0, 0}, {O_FREE, A10_PROTO, 0, 0, 0}, {O_POSE, A10_PROTO, 2 | R_, 0, 0}, {O_SONG, 0, 0, 246, 0}, {O_FREE, A10_MEGA, 0, 0, 0}, {O_POSE, A10_MEGA, 0, 0, 0},
    SAY(25), SAY(26), {O_WALK, A10_MEGA, 1, 132, 0x160}, {O_FREE, A10_MEGA, 0, 0, 0}, {O_POSE, A10_MEGA, 0, 0, 0}, SAY(27), {O_PUT, A10_PILL, 0, 132, 135}, SAY(28),
    {O_FADE_SONG, 0, 0, 60, 0}, {O_GONE, A10_PILL, 0, 0, 0}, {O_POSE, A10_PROTO, 7 | R_, 0, 0}, WAIT(40),
    {O_POSE, A10_PROTO, 4 | R_, 0, 0}, {O_SFX, 0, 0, SE10_RECOVERY, 0}, {O_OVER, A10_PROTO, 0, 0, 0}, WAIT(16), {O_SONG, 0, 0, 244, 0}, WAIT(14),
    {O_WALK, A10_MEGA, 1, 280, 0x160}, WAIT(12), {O_WALK, A10_PROTO, 1, 280, 0x160}, {O_FREE, A10_MEGA, 0, 0, 0}, {O_FADE_SONG, 0, 0, 60, 0},
    {O_OUT, 0, 0, 0, 0}, {O_END, 0, 0, 0, 0}};
static const Step10 k_treble[] = {                                      /* [BASS] $800474A4: Bass is ill, and Treble brings the medicine */
    {O_PIC, 0, PIC_CASTLE, 0, 0}, {O_PUT, A10_BASS, R_, -8, 142}, {O_WALK, A10_BASS, 1, 110, 0x160}, {O_IN, 0, 0, 0, 0}, {O_FREE, A10_BASS, 0, 0, 0},
    {O_POSE, A10_BASS, 0 | R_, 0, 0}, WAIT(24), {O_POSE, A10_BASS, 2 | R_, 0, 0}, {O_NUDGE, A10_BASS, 0, 6, 0}, {O_FRAME, A10_BASS, 0, 3, 0}, {O_SONG, 0, 0, 246, 0},
    {O_NUDGE, A10_BASS, 0, 4, 0}, {O_POSE, A10_BASS, 3 | R_, 0, 0}, SAY(29), WAIT(20),
    {O_BEAM_IN, A10_TREBLE, 0, 160, 142}, {O_FREE, A10_TREBLE, 0, 0, 0}, WAIT(20), SAY(30), WAIT(20), {O_POSE, A10_TREBLE, 2, 0, 0}, {O_FRAME, A10_TREBLE, 0, 3, 0},
    {O_FADE_SONG, 0, 0, 60, 0}, {O_PUT, A10_PILL, 0, 160, 142}, {O_THROW, A10_PILL, 0, 110, 78}, {O_FREE, A10_PILL, 0, 0, 0}, {O_GONE, A10_PILL, 0, 0, 0},
    {O_POSE, A10_BASS, 6 | R_, 0, 0}, WAIT(40), {O_POSE, A10_BASS, 4 | R_, 0, 0}, {O_SFX, 0, 0, SE10_RECOVERY, 0}, WAIT(20),
    {O_BEAM_OUT, A10_TREBLE, 0, 0, 0}, WAIT(30), {O_FREE, A10_TREBLE, 0, 0, 0}, {O_SONG, 0, 0, 244, 0}, {O_POSE, A10_BASS, 0 | R_, 0, 0}, SAY(31),
    {O_WALK, A10_BASS, 1, 160, 0x160}, {O_FREE, A10_BASS, 0, 0, 0}, {O_WALK, A10_BASS, 5, 280, 0x280}, {O_FREE, A10_BASS, 0, 0, 0}, {O_FADE_SONG, 0, 0, 60, 0},
    {O_OUT, 0, 0, 0, 0}, {O_END, 0, 0, 0, 0}};
#define BEGS(who, first, wait, more) \
    WAIT(40), {O_PIC, 0, PIC_SPACE, 0, 0}, {O_PUT, A10_WILY, 2, 0xAC, -0x14}, {O_FALL, A10_WILY, 0, 0xA0, 0}, {O_PUT, who, R_, 0x60, 0xA0}, {O_IN, 0, 0, 0, 0}, \
    {O_FREE, A10_WILY, 0, 0, 0}, {O_POSE, A10_WILY, 3, 0, 0}, SAY(first), {O_POSE, A10_WILY, 20, 0, 0}, WAIT(90), {O_WALK, who, 1, 0x98, 0x160}, {O_FREE, who, 0, 0, 0}, \
    {O_POSE, who, R_, 0, 0}, WAIT(wait), {O_POSE, A10_WILY, 4, 0, 0}, WAIT(more), SAY(first + 1), SAY(first + 2), SAY(first + 3), {O_OUT, 0, 0, 0, 0}, {O_END, 0, 0, 0, 0}
static const Step10 k_mega[] = {BEGS(A10_MEGA, 32, 60, 0)}, k_proto[] = {BEGS(A10_PROTO, 36, 40, 40)}, k_bass[] = {BEGS(A10_BASS, 40, 40, 40)};
static const struct { const Step10 *s; int n; } k_scene[P10_DAYS] = {
    {k_four, sizeof k_four / sizeof k_four[0]}, {k_cure, sizeof k_cure / sizeof k_cure[0]},
    {k_base, sizeof k_base / sizeof k_base[0]}, {k_city, sizeof k_city / sizeof k_city[0]}, {k_lab, sizeof k_lab / sizeof k_lab[0]},
    {k_mega, sizeof k_mega / sizeof k_mega[0]}, {k_proto, sizeof k_proto / sizeof k_proto[0]},
    {k_treble, sizeof k_treble / sizeof k_treble[0]}, {k_bass, sizeof k_bass / sizeof k_bass[0]}};

/* ---- messages: $FC a new line, $FD the next page, $FE / $FF the end ------------------------------------------- */
enum { MSG_NONE, MSG_OPENS, MSG_TYPES, MSG_WAITS, MSG_CLOSES };
static int letters(int id, int at, int *end)                         /* from `at` to the end of its page; *end: what stopped it */
{
    int len, n = 0;
    const uint8_t *p = mm6_s10_message(id, &len);
    for (; at < len && p[at] < 0xFD; ++at) ++n;
    *end = at < len ? p[at] : 0xFE;
    return n;
}
static void say(End10 *e, int id) { e->msg = (uint8_t)id; e->msg_st = MSG_OPENS; e->msg_wait = 0; e->msg_at = e->msg_shown = 0; }
static void message(End10 *e, uint8_t held, uint8_t pressed)
{
    int end;
    if (!e->msg_st) return;
    const int n = letters(e->msg, e->msg_at, &end), hit = pressed & (BTN_A | BTN_B);
    (void)held;
    ++e->msg_wait;
    switch (e->msg_st) {
    case MSG_OPENS: if (e->msg_wait >= 8) { e->msg_st = MSG_TYPES; e->msg_wait = 0; } break;
    case MSG_TYPES:                                                  /* a letter in 4 frames; after a press three a frame ($80: fast) */
        if (hit) e->msg_wait = 0x80;
        if (e->msg_wait & 0x80) { e->msg_wait = 0x80; e->msg_shown = (uint16_t)(e->msg_shown + 3); }
        else if (e->msg_wait >= 4) { e->msg_wait = 0; ++e->msg_shown; }
        if (e->msg_shown >= n) { e->msg_shown = (uint16_t)n; e->msg_st = MSG_WAITS; e->msg_wait = 0; }
        break;
    case MSG_WAITS: e->msg_wait &= 31; if (hit) { e->msg_st = MSG_CLOSES; e->msg_wait = 0; } break;
    default:
        if (e->msg_wait < 16) break;
        if (end == 0xFD) { e->msg_at = (uint16_t)(e->msg_at + n + 1); e->msg_shown = 0; e->msg_st = MSG_TYPES; e->msg_wait = 0; }
        else e->msg_st = MSG_NONE;
        break;
    }
}
static void message_draw(const End10 *e)
{
    enum { X = 32, Y = 184 };
    int len, end, x = X, y = Y;
    if (!e->msg_st) return;
    const uint8_t *p = mm6_s10_message(e->msg, &len);
    const int n = letters(e->msg, e->msg_at, &end);
    for (int i = 0; i < e->msg_shown && i < n; ++i) {
        const int c = p[e->msg_at + i];
        if (c == 0xFC) { x = X; y += 8; } else { if (c == 0xBC) mm6_s9_glyph(0x40, x, y); else i += mm6_s9_letter(p + e->msg_at + i, (e->msg_shown < n ? e->msg_shown : n) - i, x, y) - 1; x += 8; }
    }
    if (e->msg_st == MSG_WAITS && !(e->msg_wait & 16))               /* a small arrow: read on */
        for (int r = 0; r < 4; ++r) for (int k = r; k < 8 - r; ++k) mm6_s9_dot(X + 0x5C + k, Y + 0x1A + r);
}

/* ---- actors ----------------------------------------------------------------------------------------------- */
static void pose(Act10 *a, int m) { a->motion = m & 0x7F; a->flip = m >> 7; a->mt = 0; }
static void actor(int who, Act10 *a)
{
    if (a->mt < 0x7FFF) ++a->mt;
    switch (a->mode) {
    case AM_WALK:
        a->x += a->vx;
        if ((a->x > a->tx ? a->x - a->tx : a->tx - a->x) < 0x800) a->mode = AM_STAND;      /* MM10 stops him within 8 pixels */
        break;
    case AM_FALL:
        a->y += a->vy;
        if ((a->vy += 0x20) > 0x280) a->vy = 0x280;
        if (a->y >= a->ty) { a->y = a->ty; a->mode = AM_STAND; }
        break;
    case AM_BEAM_IN:                                                 /* $8011FAE4 */
        if ((a->y += 0x600) >= a->ty) { a->y = a->ty; a->mode = AM_LANDS; a->mt = 0; mm6_s10_sfx(SE10_APPEAR); }
        break;
    case AM_LANDS: if (mm6_shop_motion_over(S10(SET_FX), 7, a->mt)) { a->mode = AM_STAND; pose(a, 0); } break;
    case AM_BEAM_UP: if (mm6_shop_motion_over(S10(SET_FX), 8, a->mt)) a->mode = AM_BEAM_OUT; break;   /* $8011FC98 */
    case AM_BEAM_OUT: if ((a->y -= 0x600) <= -0xA00) { a->on = 0; a->mode = AM_STAND; } break;
    case AM_THROWN:                                                  /* $80120580 */
        a->x += a->vx; a->y += a->vy;
        if ((a->vy += 0x40) > 0x600) a->vy = 0x600;
        if (a->y >= a->ty) { a->y = a->ty; a->mode = AM_STAND; }
        break;
    default: break;
    }
    if (who == A10_WILY && a->motion == 4 && a->mt % 30 == 0) mm6_s10_sfx(0x26);          /* he sweats ($80310DC4's kind $15) */
}
static void actor_draw(int who, const Act10 *a)
{
    /* [HAIR] his set has each motion again without the helmet, same steps: 0-7 at 8-15, $10 at $11 */
    const int motion = who == A10_MEGA && mm6_hair_on() ? a->motion < 8 ? a->motion + 8 : a->motion == 0x10 ? 0x11 : a->motion : a->motion;
    const int x = a->x >> 8, y = a->y >> 8;
    if (!a->on) return;
    if (a->mode >= AM_BEAM_IN && a->mode <= AM_BEAM_OUT) {
        mm6_s9_sprite(S10(SET_FX), a->mode == AM_LANDS ? 7 : a->mode == AM_BEAM_UP ? 8 : 6, a->mt, x, y, 0, S10(k_set[who]));
        return;
    }
    if (who == A10_WILY && a->motion == 4 && a->mt >= 30) {
        static const int8_t k_x[3] = {-2, -4, -6};
        const int t = a->mt - 30;
        mm6_s9_sprite(S10(SET_WILY), 0x12, t % 30, x + k_x[t / 30 % 3], y - 8 - t % 30 / 2, 0, 0);
    }
    mm6_s9_sprite(S10(k_set[who]), motion, a->mt, x, y, a->flip, 0);
}

/* ---- the scenes with actors ---------------------------------------------------------------------------------- */
static int scene_step(End10 *e, uint8_t held, uint8_t pressed)
{
    if ((pressed & BTN_START) && !e->quit) e->quit = 1;
    if (e->quit) {                                                   /* MM10: two steps of the brightness a frame */
        if (e->fade > 2) { e->fade = (uint8_t)(e->fade - 2); return 0; }
        e->fade = 0;
        return 1;
    }
    ++e->clock;
    message(e, held, pressed);
    for (int guard = 0; guard < 12; ++guard) {
        const Step10 *s = &k_scene[e->part].s[e->pc];
        Act10 *a = &e->a[s->who];
        int done = 1;
        switch (s->op) {
        case O_PIC: e->pic = s->motion; break;
        case O_IN: done = ++e->n >= 32; e->fade = (uint8_t)e->n; break;
        case O_OUT: done = ++e->n >= 32; e->fade = (uint8_t)(32 - e->n); break;
        case O_WAIT: done = e->n++ >= s->a; break;
        case O_PUT: memset(a, 0, sizeof *a); a->on = 1; a->x = s->a * 256; a->y = s->b * 256; pose(a, s->motion); break;
        case O_WALK: a->tx = s->a * 256; a->vx = a->tx > a->x ? s->b : -s->b; pose(a, s->motion | (a->vx > 0 ? R_ : 0)); a->mode = AM_WALK; break;
        case O_FALL: a->ty = s->a * 256; a->vy = 0; a->mode = AM_FALL; break;
        case O_BEAM_IN: memset(a, 0, sizeof *a); a->on = 1; a->x = s->a * 256; a->ty = s->b * 256; a->y = -0xA00; a->mode = AM_BEAM_IN; break;
        case O_BEAM_OUT: a->mode = AM_BEAM_UP; a->mt = 0; mm6_s10_sfx(SE10_EXIT); break;
        case O_FREE: done = a->mode == AM_STAND; break;
        case O_PAST: done = a->x > s->a * 256; break;
        case O_POSE: pose(a, s->motion); break;
        case O_OVER: done = mm6_shop_motion_over(S10(k_set[s->who]), a->motion, a->mt) || ++e->n > 300; break;
        case O_GONE: a->on = 0; break;
        case O_HIDE: e->hide = s->motion; break;
        case O_SAY: say(e, s->a); break;
        case O_TYPED: done = e->msg_st == MSG_WAITS || !e->msg_st; break;
        case O_MORE: done = e->msg_st != MSG_WAITS && e->msg_st != MSG_CLOSES; break;
        case O_READ: done = !e->msg_st; break;
        case O_SONG: mm6_s10_song(s->a); break;
        case O_FADE_SONG: mm6_music10_fade_frames(s->a); break;
        case O_SFX: mm6_s10_sfx(s->a); break;
        case O_THROW: {                                              /* $8011F688: up to height b, down again at x = a */
            const double up = sqrt(2.0 * 0x40 * (a->y - s->b * 256));
            a->ty = a->y; a->vy = -(int)up; a->vx = (int)((s->a * 256 - a->x) / (2 * up / 0x40)); a->mode = AM_THROWN;
            break;
        }
        case O_FRAME: done = mm6_shop_motion_frame(S10(k_set[s->who]), a->motion, a->mt) == s->a || ++e->n > 300; break;
        case O_NUDGE: a->x += s->a * 256; break;
        default: return 1;
        }
        if (!done) break;
        e->n = 0; ++e->pc;
    }
    for (int i = 0; i < A10_COUNT; ++i) if (e->a[i].on) actor(i, &e->a[i]);
    return 0;
}
static void small(int scr, int cx, int cy) { mm6_s9_screen(F10_LAB, scr, 1, cx, cy, 0, 0, NULL, 0); }
static void scene_draw(const End10 *e)
{
    const int t = (int)e->clock;
    mm6_s9_clear();
    switch (e->pic) {
    case PIC_BASE: case PIC_LOGO:
        mm6_s9_palette(F10_LAB, 0);
        mm6_s10_colors(F10_LAB, 2, 0, t, 0);
        mm6_s9_screen(F10_LAB, 0, 0, 0, 0, 0, 0, NULL, 0);
        if (e->pic == PIC_LOGO) { mm6_s10_colors(F10_LAB, 0, 0, t, 1); mm6_s9_screen(F10_LAB, 1, 0, 4, 2, 0, 0, NULL, 0); }
        break;
    case PIC_CITY: case PIC_NEWS: {                                  /* the three screens in the city: Wily's sign, or the news */
        const int news = e->pic == PIC_NEWS;
        mm6_s9_palette(F10_LAB, 1);
        mm6_s10_colors(F10_LAB, 3, 0, t, 2);
        mm6_s10_colors(F10_LAB, news ? 4 : 1, 0, t, news ? 0 : 1);
        mm6_s9_screen(F10_LAB, 2, 1, 0, 0, 0, 0, NULL, 0);
        small(3 + news, 3, 2); small(5 + news, 27, 10); small(7 + news, 24, 5);
        break;
    }
    case PIC_CLOSE: mm6_s9_palette(F10_LAB, 2); mm6_s9_screen(F10_LAB, 9, 2, 0, 0, 0, 0, NULL, 0); break;
    case PIC_SPACE: mm6_s9_palette(F10_SPACE, 0); mm6_s9_screen(F10_SPACE, 0, 0, 0, 0, 0, 0, NULL, 0); break;
    case PIC_TV: case PIC_TV2: {
        const int k = e->pic - PIC_TV;                               /* [HAIR] screens 2, 3: both without the helmet, same tiles */
        mm6_s9_palette(F10_FOUR, k); mm6_s9_screen(F10_FOUR, k + (mm6_hair_on() ? 2 : 0), k, 0, 0, 0, 0, NULL, 0);
        break;
    }
    case PIC_CASTLE: mm6_s9_palette(F10_CURE, 0); mm6_s10_colors(F10_CURE, 0, 0, t, 0); mm6_s9_screen(F10_CURE, 0, 0, 0, 0, 0, 0, NULL, 0); break;
    default: break;
    }
    static const uint8_t k_order[A10_COUNT] = {A10_AUTO, A10_LIGHT, A10_ROLL, A10_WILY, A10_PROTO, A10_MEGA, A10_TREBLE, A10_BASS, A10_PILL};   /* the last in front */
    if (!e->hide) for (int i = 0; i < A10_COUNT; ++i) actor_draw(k_order[i], &e->a[k_order[i]]);
    message_draw(e);
    mm6_s9_fade(e->fade);
}

/* ---- a few days later: three texts, then a last picture ----------------------------------------------------------- */
enum { D_T1 = 60, D_HOLD = 102, D_GAP = 62, D_SFX = D_T1 + D_HOLD + D_GAP, D_T2 = D_SFX + 30 + 256, D_T3 = D_T2 + D_HOLD + D_GAP, D_SONG = D_T3 + D_HOLD + 12,
       D_BED = D_SONG + 264, D_BED_OUT = D_BED + 32 + 200, D_END = 32 + 60, D_LONGEST = 3600 };
static int days_step(End10 *e, uint8_t pressed)
{
    const int c = (int)++e->clock;
    if ((pressed & BTN_START) && !e->quit) { e->quit = 1; e->n = 0; mm6_music10_fade_frames(16); }
    if (e->quit) return ++e->n >= 16;
    if (c == D_SFX) mm6_s10_sfx(0x35);
    if (c == D_SFX + 30 + 128) mm6_music10_sfx_stop(0x35);
    if (c == D_SONG) mm6_s10_song(M10_ENDING);
    if (c >= D_BED_OUT && !e->bed && (mm6_music10_song() < 0 || c > D_LONGEST)) { e->bed = 1; e->n = 0; }
    return e->bed && ++e->n >= D_END;
}
static void days_draw(const End10 *e)
{
    const int c = (int)e->clock, t = c >= D_T3 ? D_T3 : c >= D_T2 ? D_T2 : D_T1, k = t == D_T3 ? 2 : t == D_T2;
    mm6_s9_clear();
    if (c >= D_BED) {
        mm6_s9_palette(F10_SPACE, 1);
        mm6_s9_screen(F10_SPACE, 1, 1, 0, 0, 0, 0, NULL, 0);
        mm6_s9_fade(e->bed ? (e->n < 32 ? 32 - e->n : 0) : c - D_BED);
    } else if (c >= t && c < t + D_HOLD) {
        mm6_s9_palette(F10_DAYS, 0);
        mm6_s10_colors(F10_DAYS, 0, 2, c - t, 4);
        static const char *const k_own[3] = {"MM10 DAYS 1", "MM10 DAYS 2", "MM10 DAYS 3"};
        if (!mm6_s9_own_page(k_own[k], k == 1 ? 64 : -1, k == 1 ? 80 : 104)) mm6_s9_screen(F10_DAYS, k, 0, 0, 0, 0, 0, NULL, 0);
    }
    if (e->quit) mm6_s9_fade(e->n < 16 ? 32 - 2 * e->n : 0);
}

/* ---- the staff roll ($8005346C): the title, the eight masters, 51 pages, the earth ------------------------------- */
enum { L_STARS = 121, L_TITLE = L_STARS + 32 + 562, OBJ_SHOWN = 21, GAP = 85, BAND = 33, TEXT_AFTER = 20, HOLD = 242, PAGES = 51, PAGE_HOLD = 0xA8, PAGE_GAP = 0x27,
       PAGE = 24 + PAGE_HOLD + 24 + PAGE_GAP, EARTH_WAIT = 121 };
typedef struct { int title_out, band, master[9], pages, last, earth, out, end; } Roll;
static const uint8_t k_cast[8] = {0x4C, 0x4D, 0x4F, 0x4E, 0x50, 0x51, 0x52, 0x53}, k_number[8] = {12, 13, 15, 14, 16, 17, 18, 19};

static const uint8_t *object_colors(unsigned set, int frame)         /* a set's own colour frames: 0 as it is .. 3 white */
{
    uint32_t n;
    const uint8_t *d = mm6_en9x_part(0, set, &n);
    if (!d || n < 16) return NULL;
    const uint32_t at = ((uint32_t)d[8] << 24 | (uint32_t)d[9] << 16 | (uint32_t)d[10] << 8 | d[11]) + 4 + 32u * (unsigned)frame;
    return at + 32 <= n ? d + at : NULL;
}
enum { FLASH_IN = 17, FLASH_OUT = 16 };                              /* white -> its colours: 8 frames a step; and back */
static int flash(int t, int out) { return t < 0 ? 0 : t >= out ? (t - out < 8 ? 1 : 2) : t < 8 ? 2 : t < 16 ? 1 : 0; }
static void shown(unsigned set, int motion, int tick, int y, int frame)
{
    mm6_s9_sprite_colors = object_colors(set, frame);
    mm6_s9_sprite(set, motion, tick, 0x80, y, 0, 0);
    mm6_s9_sprite_colors = NULL;
}
static int pose_length(int k) { return mm6_s10_length(S10(k_cast[k]), 3); }
static Roll roll(void)
{
    Roll r;
    r.title_out = L_TITLE + OBJ_SHOWN + FLASH_IN + 8 + 240;
    r.band = r.title_out + FLASH_OUT + GAP;
    r.master[0] = r.band + BAND;
    for (int k = 0; k < 8; ++k) r.master[k + 1] = r.master[k] + FLASH_IN + 8 + pose_length(k) + HOLD + FLASH_OUT + 87;
    r.pages = r.master[8] + BAND;
    r.last = r.pages + PAGES * PAGE;
    r.earth = r.last + EARTH_WAIT;
    int n = 0, over = 0;
    while (n < 2000 && !over) (void)mm6_s10_script(F10_ROLL, 0, 1, n++, &over);
    r.out = r.earth + n + 240;
    r.end = r.out + 32;
    return r;
}
static unsigned mix(unsigned a, unsigned b) { a = a * 2654435761u + b * 40503u + 12345u; a ^= a >> 15; a *= 2246822519u; a ^= a >> 13; return a; }
static void stars_draw(int c, int stop)                              /* one more every 2 frames, faster and faster; the last ones slow down */
{
    for (int k = (c - L_STARS) / 2; k >= 0 && k > (c - L_STARS) / 2 - 52; --k) {
        const int born = L_STARS + 2 * k, age = c - born;
        const unsigned r = mix((unsigned)k, 1);
        if (born >= stop || age > 40 + (int)(r >> 8 & 63) * 60 / 64) continue;
        double v = 1.0, d = r >> 16 & 31;
        for (int i = 0; i < age; ++i) { v *= born + i >= stop ? 252 / 256. : (258 + (int)(mix((unsigned)k, (unsigned)i + 2) & 15)) / 256.; d += v; }
        const double way = (r & 255) * 3.14159265358979 / 128;
        mm6_s9_sprite(S10(SET_TITLE), age < 20 ? 0 : 1, 0, 0x80 + (int)(cos(way) * d), 0x70 + (int)(sin(way) * d), 0, 0);
    }
}
static int roll_step(End10 *e, uint8_t pressed)
{
    const Roll r = roll();
    if (e->clock == 0) mm6_s10_song(M10_STAFFROLL);
    if ((pressed & BTN_START) && !e->quit) { e->quit = 1; e->n = 0; mm6_music10_fade_frames(32); }
    if (e->quit && ++e->n >= 32) return 1;
    return (int)++e->clock >= r.end;
}
static void roll_draw(const End10 *e)
{
    const Roll r = roll();
    const int c = (int)e->clock;
    mm6_s9_clear();
    if (c >= L_STARS) stars_draw(c, r.last);
    if (c >= L_TITLE && c < r.title_out + FLASH_OUT) {
        const int t = c - L_TITLE - OBJ_SHOWN;
        shown(S10(SET_TITLE), 3, 0, 0x70, t < 0 ? 3 : flash(t, r.title_out - L_TITLE - OBJ_SHOWN));
    }
    if (c >= r.band && c < r.pages) {
        const int open = c - r.band, shut = c - r.master[8];
        if (shut >= 0) { if (!mm6_shop_motion_over(S10(SET_BAND), 2, shut)) mm6_s9_sprite(S10(SET_BAND), 2, shut, 0x80, 0x82, 0, 0); }
        else if (!mm6_shop_motion_over(S10(SET_BAND), 1, open)) mm6_s9_sprite(S10(SET_BAND), 1, open, 0x80, 0x82, 0, 0);
        else mm6_s9_sprite(S10(SET_BAND), 0, 0, 0x80, 0x82, 0, 0);
        for (int k = 0; k < 8; ++k) {
            const int t = c - r.master[k], len = r.master[k + 1] - r.master[k] - 87, out = len - FLASH_OUT, posed = t - FLASH_IN - 8;
            if (t < 0 || t >= len) continue;
            shown(S10(k_cast[k]), posed >= 0 ? 3 : 0, posed >= 0 ? posed : t, 0x82, flash(t, out));
            if (posed < pose_length(k) + TEXT_AFTER) continue;
            shown(S10(SET_TITLE), k_number[k], 0, 0x82, flash(16 + t, 16 + out));
            shown(S10(SET_TITLE), 4 + k, 0, 0x82, flash(16 + t, 16 + out));
        }
    }
    if (c >= r.pages && c < r.last) {
        const int t = (c - r.pages) % PAGE, out = t - 24 - PAGE_HOLD;
        if (out < 24) {
            mm6_s9_palette(F10_ROLL, 0);
            mm6_s10_colors(F10_ROLL, 1, out >= 0, out >= 0 ? out : t, 1);
            mm6_s9_screen(F10_ROLL, 2 + (c - r.pages) / PAGE, 0, 0, 0, 0, 0, NULL, 0);
        }
    }
    if (c >= r.earth) {
        mm6_s9_palette(F10_ROLL, 0);
        mm6_s10_colors(F10_ROLL, 0, 1, c - r.earth, 0);
        mm6_s9_screen(F10_ROLL, 1, 0, 0, 0, 0, 0, NULL, 0);
    }
    if (c >= r.out) mm6_s9_fade(c - r.out < 32 ? 32 - (c - r.out) : 0);
    if (e->quit) mm6_s9_fade(e->n < 32 ? 32 - e->n : 0);
}

/* ---- */
void mm6_e10_start(End10 *e, int part) { memset(e, 0, sizeof *e); e->part = (uint8_t)part; if (part >= P10_DAYS) mm6_s10_song(-1); }
int mm6_e10_step(End10 *e, uint8_t held, uint8_t pressed) { return e->part < P10_DAYS ? scene_step(e, held, pressed) : e->part == P10_DAYS ? days_step(e, pressed) : roll_step(e, pressed); }
void mm6_e10_draw(const End10 *e) { if (e->part < P10_DAYS) scene_draw(e); else if (e->part == P10_DAYS) days_draw(e); else roll_draw(e); }
int mm6_e10_valid(const End10 *e)
{
    int ok = e->part < P10_COUNT && (e->part >= P10_DAYS || e->pc < k_scene[e->part].n) && e->pic < PIC_COUNT && e->fade <= 32 && e->msg <= 47 && e->msg_st <= MSG_CLOSES &&
             e->msg_at < 1000 && e->msg_shown < 1000 && e->clock < 0x20000;
    for (int i = 0; i < A10_COUNT; ++i) ok &= e->a[i].mode <= AM_THROWN && e->a[i].motion < 0x80;
    return ok;
}

/* [MM9] The other seven Robot Masters; included by mm6_enemies9x.c (the pictures' table first, with MM9X_MASTER_TABLE, then
 * the fights). Numbers are MM9's (DOL, enemy class 1, records $802623B0 on); conventions as for Concrete Man there:
 * the body is in slot 8 (phase = move << 4 | step), what it makes is the same kind in other slots, phase $80 up.
 * "t" counts a step's frames from 1. Heights in rooms: MM9's + 16 (our pages have a row more at the top). */
#ifdef MM9X_MASTER_TABLE
/* The pictures' colours: row2 / row3 = the set's colours the two room rows get (the energy bar is drawn in row 3). to[] says where each of the
 * 16 goes: row << 4 | place (row 1 is MM6's own black / white / skin), or F_x: a colour more than one row has, whose row
 * is chosen for each picture so that it takes the fewest sprites. */
enum { F_BLACK = 0x80, F_WHITE, F_OTHER };
typedef struct { uint8_t pic, dur; } MasterPic;
static const struct {
    uint8_t stage; uint16_t type; int8_t up, probe;                   /* up: rows of the canvas above the origin */
    uint8_t row2[3], row3[3], to[16];
    uint8_t white[4], other[4];                              /* the place of F_WHITE / F_OTHER in each row, 0 none */
    uint32_t unused;                                         /* pictures nothing shows */
    uint8_t nintro; MasterPic intro[24];                     /* the fall, then the pose (its last picture stays) */
} k_master[] = {
#define BK F_BLACK
#define WH F_WHITE
#define OT F_OTHER
    {0, T_MAGMA, 72, 14, {9, 10, 11}, {13, 14, 11}, {0, BK, BK, BK, BK, BK, BK, BK, BK, BK, 0x22, 0x23, 0, BK, WH, WH},
     {0, 2, 0, 2}, {0}, 1u << 0 | 1u << 19, 13,
     {{2, 1}, {16, 10}, {17, 8}, {10, 4}, {18, 4}, {10, 4}, {18, 4}, {17, 8}, {10, 4}, {18, 4}, {10, 4}, {18, 4}, {10, 3}}},
    {1, T_HORNET, 72, 14, {9, 10, 11}, {9, 6, 15}, {0, BK, WH, WH, 0, BK, WH, 0x13, 0, BK, 0x22, 0x23, 0, BK, WH, 0x33},
     {0, 2, 0, 2}, {0}, 0xF00000, 11,
     {{6, 1}, {1, 4}, {14, 20}, {15, 6}, {16, 20}, {17, 10}, {16, 10}, {17, 10}, {16, 10}, {17, 10}, {16, 1}}},
    {2, T_GALAXY, 72, 11, {9, 11, 15}, {9, 2, 3}, {0, BK, 0x32, 0x33, 0, BK, WH, 0x13, 0, BK, WH, 0x22, 0, BK, WH, 0x23},
     {0, 2, 0, 0}, {0}, 0, 10,
     {{1, 1}, {0, 9}, {1, 9}, {0, 9}, {1, 9}, {0, 30}, {9, 20}, {12, 5}, {13, 5}, {9, 1}}},
    {3, T_TORNADO, 72, 11, {9, 10, 11}, {9, 6, 10}, {0, BK, WH, WH, 0, BK, WH, 0x13, 0, BK, OT, 0x23, 0, BK, WH, 0x13},
     {0, 2, 0, 2}, {0, 0, 2, 3}, 0x30000, 15,
     {{2, 1}, {1, 8}, {11, 14}, {10, 30}, {0, 2}, {1, 8}, {8, 5}, {9, 5}, {8, 5}, {9, 5}, {8, 5}, {9, 5}, {8, 5}, {9, 5}, {0, 1}}},
    {4, T_JEWEL, 72, 14, {9, 10, 11}, {9, 14, 15}, {0, BK, BK, BK, 0, BK, WH, 0x13, 0, BK, WH, 0x23, 0, BK, WH, 0x33},
     {0, 2, 2, 2}, {0}, 0x1FE00000, 8,
     {{7, 1}, {1, 6}, {2, 16}, {3, 2}, {4, 2}, {5, 3}, {6, 4}, {2, 1}}},
    {5, T_SPLASH, 40, 22, {9, 10, 11}, {9, 12, 7}, {0, BK, 0x23, 0x23, 0, BK, WH, 0x33, 0, BK, WH, 0x23, 0x32, BK, 0x13, 0x13},
     {0, 2, 2, 0}, {0}, 0x30000, 10,
     {{12, 1}, {12, 6}, {4, 4}, {5, 4}, {6, 4}, {7, 3}, {10, 8}, {8, 4}, {9, 4}, {10, 1}}},
    {6, T_PLUG, 72, 13, {9, 10, 11}, {9, 6, 7}, {0, BK, WH, WH, 0, BK, WH, 0x33, 0, BK, 0x22, 0x23, 0, BK, WH, 0x13},
     {0, 2, 0, 2}, {0}, 0, 17,
     {{2, 1}, {0, 3}, {9, 6}, {10, 20}, {11, 4}, {12, 4}, {13, 4}, {12, 4}, {11, 4}, {12, 4}, {13, 4}, {12, 4}, {11, 4}, {12, 4}, {13, 4}, {12, 4}, {0, 1}}},
    /* the special stage's */
    {12, T_FAKE, 72, 14, {9, 10, 11}, {9, 6, 15}, {0, BK, WH, WH, 0, BK, WH, 0x13, 0, BK, 0x22, 0x23, 0, BK, WH, 0x33},
     {0, 2, 0, 2}, {0}, 0, 21,
     {{1, 1}, {2, 2}, {3, 2}, {4, 2}, {2, 2}, {3, 2}, {4, 2}, {0, 20}, {2, 2}, {3, 2}, {4, 2}, {2, 2}, {3, 2}, {4, 2}, {2, 2}, {3, 2}, {4, 2},
      {0, 30}, {20, 6}, {14, 14}, {15, 1}}},
    /* [MM10] Blade Man (set $13: black, white, magenta, orange; 11 is not drawn) */
    {MM6X_X9_MM10, T_BLADE10, 72, 12, {1, 13, 14}, {1, 15, 13}, {0, BK, BK, BK, BK, BK, BK, BK, BK, BK, BK, WH, BK, WH, 0x23, 0x32},
     {0, 2, 2, 3}, {0}, 0, 10,                                  /* (the fall, the landing's crouch, motion 1: $8009D9B8; a quarter of MM10's ticks, as MM6 steps this once in 4 frames while the bar fills) */
     {{2, 1}, {1, 2}, {0, 3}, {1, 2}, {0, 3}, {1, 2}, {0, 5}, {3, 7}, {4, 1}, {5, 1}}},
#define B10_MASTERS
#include "mm6_b10_all.h"
#undef B10_MASTERS
#define E7_MASTERS
#include "mm6_e7.h"                                      /* [MM7] */
#undef E7_MASTERS
    /* two mini-bosses drawn the same way (no intro: placed like enemies) */
    {0, T_DRAGON, 72, 0, {9, 14, 15}, {9, 10, 11}, {0, BK, WH, WH, 0, BK, WH, 0x13, 0, BK, 0x32, 0x33, 0, WH, 0x22, 0x23},
     {0, 2, 0, 0}, {0}, 0, 0, {{0, 0}}},
    {4, T_STONE, 72, 0, {11, 9, 10}, {8, 6, 7}, {0, BK, WH, WH, 0, BK, WH, 0x33, BK, 0x22, 0x23, 0x21, BK, BK, BK, BK},
     {0, 2, 0, 2}, {0}, 0x400, 0, {{0, 0}}},
    /* Wily 1's totems and balls (mm6_castleboss9x.h); the pictures that are only drawn into the background are left out */
    {8, T_PUSHER, 72, 0, {12, 15, 10}, {8, 11, 9}, {0, BK, BK, BK, 0, BK, WH, 0x13, BK, 0x33, WH, 0x32, BK, BK, WH, 0x22},
     {0, 2, 3, 0}, {0}, 0xF18FF, 0, {{0, 0}}},
    /* Wily 2's shark (as above): torpedoes, small sharks, its shots */
    {9, T_SHARK, 72, 0, {9, 10, 11}, {9, 7, 14}, {0, 0, 0, 0, 0, BK, WH, 0x32, 0, BK, WH, 0x23, BK, WH, 0x33, 0x33},
     {0, 2, 2, 0}, {0}, 0xFFC00000u, 0, {{0, 0}}},
    /* Wily 3's Twin Devil (as above): its balls and the eye's red. (Black is the empty room's) */
    {10, T_TWIN, 72, 0, {9, 10, 11}, {13, 14, 15}, {0, 0, 0x21, 0x22, 0, 0, WH, WH, 0x21, 0x21, 0x22, 0x23, 0x32, 0x31, 0x32, 0x33},
     {0, 2, 0, 0}, {0}, 0, 0, {{0, 0}}},
    /* Wily 4's last fight: wily_canvas's numbers (black, white, skin, the rows' six) */
    {11, T_WILY, 72, 0, {14, 10, 15}, {9, 10, 11}, {0, 0x11, 0x12, 0x13, 0x21, 0x22, 0x23, 0x31, 0x32, 0x33}, {0, 2, 0, 0}, {0}, 0, 0, {{0, 0}}},
#undef BK
#undef WH
#undef OT
};
enum { NMASTER = sizeof k_master / sizeof k_master[0] };
static int master_of(int type) { for (int i = 0; i < NMASTER; ++i) if (k_master[i].type == type) return i; return -1; }
/* The dragon's pictures, put together from sets $34 (skull and spine) and $33: 0-3 the skull alone (mouth shut, open, hurt,
 * shut and sad; the origin is its middle, 75 px before and 3 above MM9's), 4-13 the flames ($33's 5-14). */
enum { DRAGON_PICS = 14 };
static int dragon_canvas(unsigned i, uint8_t c[EB_H][EB_W])
{
    static const uint8_t k_face[4] = {1, 4, 2, 3};
    static const uint8_t k34[16] = {0, 9, 13, 13, 9, 13, 7, 14, 9, 9, 9, 9, 9, 13, 14, 15}, k33[16] = {0, 9, 13, 13, 0, 9, 13, 7, 0, 9, 10, 11, 9, 13, 14, 15};
    static uint8_t face[EB_H][EB_W];
    if (i >= 4) {
        if (!layout_canvas(0x33, i + 1, c)) return 0;
        for (int y = 0; y < EB_H; ++y) for (int x = 0; x < EB_W; ++x) c[y][x] = k33[c[y][x]];
        return 1;
    }
    int ok;
    s_left = EB_X + 75; s_up += 3;
    ok = layout_canvas(0x34, i == 1 ? 3 : 2, c);
    s_left = EB_X - 5; s_up -= 8;
    ok = ok && layout_canvas(0x33, k_face[i], face);
    s_left = EB_X; s_up += 5;
    for (int y = 0; y < EB_H; ++y)
        for (int x = 0; x < EB_W; ++x) c[y][x] = face[y][x] ? k33[face[y][x]] : x - EB_X < 27 ? k34[c[y][x]] : 0;
    return ok;
}
/* The last fight's sprites, from three sets: 0-11 the egg (upright, turning, lying, turning; whole, cracked, cracked twice),
 * 12-15 the flame, 16-24 the large ball growing, 25-26 the small ones, 27 Wily falling, 28-30 running. */
enum { WILY_PICS = 31 };
static int wily_canvas(unsigned i, uint8_t c[EB_H][EB_W])
{
    static const uint8_t egg[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 5, 9, 0, 0, 4, 6}, fire[16] = {0, 0, 0, 0, 0, 0, 7, 8, 0, 7, 8, 9},   /* (its black is the room's) */
        large[16] = {0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 6, 5, 4}, small[16] = {0, 0, 0, 0, 0, 0, 7, 7, 0, 7, 8, 9, 0, 7, 8, 9}, man[16] = {0, 1, 2, 2, 0, 1, 2, 3, 1, 1, 2, 3};
    const uint8_t *to = i < 12 ? egg : i < 16 ? fire : i < 25 ? large : i < 27 ? small : man;
    const unsigned frame = i < 12 ? (i % 4 == 3 ? 32 + i / 4 : 17 + 5 * (i / 4) + i % 4) : i < 16 ? 13 + i - 12 : i < 27 ? 3 + i - 16 : i == 27 ? 0 : 25 + i - 28;
    if (!layout_canvas(i < 16 ? 0x48 : i < 27 ? 0x49 : 0x4E, frame, c)) return 0;
    for (int y = 0; y < EB_H; ++y) for (int x = 0; x < EB_W; ++x) c[y][x] = to[c[y][x]];
    return 1;
}
#undef MM9X_MASTER_TABLE
#else

/* ---- common ---------------------------------------------------------------- */
enum { MS_LAST = 4, MS_RUN, MS_A, MS_B, MS_C, MS_D, MS_E, MS_F, MS_G, MS_H, MS_I, MS_J };   /* in en_stage_ram() */
#define MTRACE(...) do { if (en_trace()) fprintf(stderr, "[master] " __VA_ARGS__); } while (0)
static int master_alive(int type) { return en_slot_kind(8) == type && R(O_BANK + 8) == 0x39; }
static int page_x(const Obj *o) { return px(o->x) & ~255; }
static int count_parts(int type, int from)                /* what he made and is still there, phases from `from` */
{
    int n = 0;
    for (int s = 9; s <= LAST_SLOT; ++s) n += en_slot_kind(s) == type && R(O_PHASE + s) >= from;
    return n;
}
static int outside(const Obj *o, int m)                       /* m px or more outside the picture */
{
    int x = px(o->x) - CAM_X, y = px(o->y);
    return x < -m || x >= 256 + m || y < -m || y >= 240 + m;
}
/* a move is taken at most `most` times running; what: the one asked for, other: the one instead */
static int in_turn(int what, int other, int most)
{
    uint8_t *m = sram();
    if (m[MS_LAST] != what) m[MS_RUN] = 0;
    else if (m[MS_RUN] >= most) { what = other; m[MS_RUN] = 0; }
    m[MS_LAST] = (uint8_t)what; ++m[MS_RUN];
    return what;
}
static void go(Obj *o, int move) { o->phase = move << 4; o->timer = 0; o->aux = 0; o->vx = o->vy = 0; MTRACE("move %d\n", move); }
static void step(Obj *o) { ++o->phase; o->timer = 0; }
static int keep_in(Obj *o, int reach)                         /* 16 px walls at both sides; 1: he is at one */
{
    int x0 = page_x(o), x = px(o->x) - x0, lo = 16 + reach, hi = 240 - reach;
    if (o->phase < 0x80 && CAM_X >> 8 != x0 >> 8) x0 = CAM_X & ~255, x = px(o->x) - x0;
    if (x < lo) { o->x = (x0 + lo) * 256; return 1; }
    if (x > hi) { o->x = (x0 + hi) * 256; return 1; }
    return 0;
}
static int floor_below(const Obj *o, int x, int y) { while (y < 240 && !wall(o, x, y)) ++y; return y; }

/* ---- Magma Man (1:$800137DC, $80013E58): hops a step or leaps two in his bowl, three fireballs at the top of it. Wind or
 * water puts his fire out for 300 frames: small, faster, weaker shots. m: A out, B / C frames left, D take-off height */
enum { MG_INIT, MG_HOP, MG_LEAP, MG_LIGHT };
static int mg_pose(int t)                                     /* the entrance's and the lighting's picture */
{
    int at = 1;
    for (int i = 1; i < 13; ++i) { if (t < at + k_master[0].intro[i].dur) return k_master[0].intro[i].pic; at += k_master[0].intro[i].dur; }
    return 10;
}
static void mg_pic(Obj *o, int lit, int out) { en_hold(o, sram()[MS_A] ? out : lit + (R(0xF3) >> 2 & 1)); }
static void mg_shot(Obj *o)
{
    if (!master_alive(T_MAGMA) || outside(o, 16)) { o->fate = 2; return; }
    int i = o->phase & 3, out = o->phase >> 2 & 1;
    if (!o->vx) {
        o->vx = out ? i ? 0x3A7 : 0x4C0 : i ? 0x2E2 : 0x3C0;
        o->vy = !i ? 0 : (out ? 0x301 : 0x25F) * (i == 1 ? -1 : 1);
        if (!o->right) o->vx = -o->vx;
    }
    static const uint8_t pic[6] = {26, 27, 28, 20, 21, 22};
    if (out) shot_box(o, 2, 8, 8); else shot_box(o, 4, 14, 10);
    en_hold(o, pic[o->timer / 3] + (out ? 3 : 0));
    o->timer = (o->timer + 1) % 18;
    en_move_free(o);
}
static void mg_choose(Obj *o)
{
    uint8_t *m = sram();
    if (m[MS_A] && !m[MS_B] && !m[MS_C]) { go(o, MG_LIGHT); m[MS_LAST] = 0; return; }
    int r = (rnd(o) & 1) ? MG_HOP : MG_LEAP;
    go(o, in_turn(r, MG_HOP + MG_LEAP - r, 3));
}
static void ai_magma(Obj *o)
{
    if (o->phase >= 0x80) { mg_shot(o); return; }
    uint8_t *m = sram();
    int hp = R(O_HP + 8);
    box(o, 1, 4, 18, 30);
    if (en_boss_hits(o) == 2) return;
    if (m[MS_A] && (m[MS_B] || m[MS_C])) { if (!m[MS_C]--) --m[MS_B]; }
    if (hp - o->hp >= 4 && !m[MS_A]) { m[MS_A] = 1; m[MS_B] = 1; m[MS_C] = 44; MTRACE("fire out\n"); }   /* (the chart's weapons) */
    int leap = o->phase >> 4 == MG_LEAP, t = ++o->timer;
    switch (o->phase >> 4 == MG_LEAP ? MG_HOP << 4 | (o->phase & 15) : o->phase) {
    case MG_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        settle(o); en_face_player(o); mg_choose(o);
        break;
    case MG_HOP << 4:
        en_face_player(o); mg_pic(o, 6, 1);
        if (t >= (leap ? 17 : 9)) step(o);
        break;
    case MG_HOP << 4 | 1: {
        mg_pic(o, 10, 3);
        if (t < 9) break;
        int zone = ((px(o->x) & 255) - 16) / 32, dir = o->right ? 1 : -1, to = zone + dir * (leap ? 2 : 1), n = 1;
        zone = zone < 0 ? 0 : zone > 6 ? 6 : zone; to = to < 0 ? 0 : to > 6 ? 6 : to;
        m[MS_D] = (uint8_t)feet(o); m[MS_E] = (uint8_t)(32 + 32 * to);
        o->vy = leap ? -0x5E8 : -0x494;
        int fall = floor_below(o, page_x(o) + m[MS_E], 40) - feet(o);   /* the frames until he is down there */
        for (int y = 0, v = o->vy; y < fall * 256 || v < 0; ++n) { y += v + 0x1C; v += 0x38; }
        o->vx = (m[MS_E] - (px(o->x) & 255)) * 256 / (n - 1);
        o->aux = 0; step(o);
        break; }
    case MG_HOP << 4 | 2: {
        int x1 = (page_x(o) + m[MS_E]) * 256;
        o->x += o->vx;
        if ((o->vx > 0 && o->x > x1) || (o->vx < 0 && o->x < x1)) o->x = x1;
        o->y += o->vy + 0x1C; o->vy += 0x38;
        if (!o->aux && (leap ? m[MS_D] - feet(o) >= 32 : o->vy >= 0)) {
            o->aux = 1; sound9(0x4D);
            for (int i = 0; i < 3; ++i) child(o, px(o->x) + (o->right ? 26 : -26), feet(o) - 23, o->right, 0x80 | i | m[MS_A] << 2);
        }
        if (o->aux && o->aux < 42) { if (o->aux < 9) mg_pic(o, 14, 5); else mg_pic(o, 12, 4); ++o->aux; } else mg_pic(o, 8, 2);
        if (o->vy > 0 && floor_at(o, px(o->x))) { o->x = x1; settle(o); o->vx = o->vy = 0; step(o); }
        break; }
    case MG_HOP << 4 | 3:
        mg_pic(o, 10, 3);
        if (t >= 9) mg_choose(o);
        break;
    default:                                                 /* MG_LIGHT */
        if (t == 1) en_face_player(o);
        en_hold(o, t <= 61 ? mg_pose(t) : 10 + (t >> 2 & 1));
        if (t >= 78) { m[MS_A] = 0; mg_choose(o); }
    }
}

/* ---- Hornet Man (1:$8001F56C, $8001F8F8): walks from wall to wall over the step; at a wall he rises on his jet and lets
 * three hornets out, which start at Mega Man, three darts each, when he comes down. m: A floor line, B they may go */
enum { HOM_INIT, HOM_WALK, HOM_RISE };
static void ho_hornet(Obj *o)
{
    if (!master_alive(T_HORNET)) { o->fate = 5; return; }
    int i = o->phase & 3;
    if (!(o->phase & 0x0C) && !o->aux) { o->hp = 2; o->aux = 1; o->vx = o->right ? 0x300 : -0x300; sound9(0x4E); }
    box(o, 1, 4, 8, 14);
    if (en_take_hits(o) == 2) return;
    en_hold(o, 18 + (R(0xF3) >> 1 & 1));
    switch (o->phase >> 2 & 3) {
    case 0:                                                  /* out beside him, and wait there */
        o->x += o->vx;
        if (abs(px(o->x) - px(en_get_x(8))) >= 32) o->vx = 0;
        if (!sram()[MS_B]) break;
        o->phase += 4; o->aux = 0; o->timer = 0;
        /* fallthrough */
    case 1: {
        static const int8_t above[3] = {4, -11, -26};
        if (!o->timer) { en_face_player(o); aim_at(o, px(o->x), px(o->y), player_x(), player_feet() + above[i], 0x300); ++o->aux; sound9(0x4E); }
        o->x += o->vx; o->y += o->vy;
        if (outside(o, 16)) { o->fate = 2; break; }
        if (o->aux > 3) { o->timer = 1; break; }             /* (the last one goes on) */
        if (++o->timer >= 31) { o->phase += 4; o->timer = 0; }
        break; }
    default:
        if (++o->timer >= 31) { o->phase -= 4; o->timer = 0; }
    }
}
static void ho_walk(Obj *o) { go(o, HOM_WALK); o->vx = o->right ? 0x1C0 : -0x1C0; }
static void ai_hornet(Obj *o)
{
    if (o->phase >= 0x80) { ho_hornet(o); return; }
    uint8_t *m = sram();
    box(o, 1, 4, 15, 31);
    if (en_boss_hits(o) == 2) return;
    int t = ++o->timer, dir = o->right ? 1 : -1;
    static const uint8_t walk[4] = {3, 4, 5, 4};
    switch (o->phase) {
    case HOM_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        settle(o); o->right = 0; go(o, HOM_RISE);
        break;
    case HOM_WALK << 4: case HOM_WALK << 4 | 1: {              /* 1: in the air */
        int x;
        en_hold(o, o->phase & 1 ? 2 : walk[(t / 7) & 3]);
        if (t >= 252) o->timer = 0;
        o->x += o->vx;
        if (o->phase & 1) {
            o->y += o->vy + 0x20; o->vy += 0x40;
            if (o->vy > 0 && (floor_at(o, px(o->x)) || floor_at(o, px(o->x) + dir * 8))) { o->phase &= ~1; o->vy = 0; o->timer = 0; }
        }
        x = px(o->x) + dir * 16;
        if (keep_in(o, 16)) {
            int n = count_parts(T_HORNET, 0x80), up = !n || (n < 4 && (rnd(o) & 1));
            o->right = !o->right;
            if (n && n < 4) up = in_turn(up, !up, 3);
            settle(o);
            if (up) go(o, HOM_RISE); else ho_walk(o);
            break;
        }
        if (!(o->phase & 1) && (con_solid(o, x, feet(o) - 1) || !wall(o, px(o->x) + dir * 8, feet(o) + 1))) { o->vy = -0x300; o->phase |= 1; }
        break; }
    case HOM_RISE << 4:
        en_hold(o, t <= 10 ? 0 : 1);
        if (t < 24) break;
        m[MS_A] = (uint8_t)feet(o); m[MS_B] = 0; o->vy = -0x100; step(o);
        break;
    case HOM_RISE << 4 | 1: {
        int flame = R(0xF3) / 3 & 1;
        o->y += o->vy;
        int up = m[MS_A] * 256 - (o->y - cy_of(o) * 256);    /* 1/256 px above the floor */
        if (up > 76 * 256 + 128) { if ((o->vy += 0x40) > 0) o->vy = 0; } else if ((o->vy -= 0x20) < -0x300) o->vy = -0x300;
        if (up >= 32 * 256 && !o->aux) { o->aux = 1; child(o, px(o->x) + dir * 10, feet(o) - 17, o->right, 0x80); }
        if (up >= 66 * 256 && o->aux == 1) { o->aux = 2; child(o, px(o->x) + dir, feet(o) - 13, o->right, 0x81); }
        if (up >= 96 * 256 || (o->aux == 2 && !o->vy)) { o->vy = 0; child(o, px(o->x) - dir, feet(o) - 13, o->right, 0x82); o->aux = 3; step(o); }
        en_hold(o, 6 + 2 * o->aux + flame);
        break; }
    case HOM_RISE << 4 | 2:
        en_hold(o, 12 + (R(0xF3) / 3 & 1));
        if (t >= 31) { m[MS_B] = 1; step(o); }
        break;
    case HOM_RISE << 4 | 3:
        en_hold(o, 6 + (R(0xF3) / 3 & 1));
        o->y += 0x180;
        if (feet(o) >= m[MS_A]) { set_feet(o, m[MS_A]); step(o); }
        break;
    default:
        en_hold(o, 0);
        if (t >= 11) ho_walk(o);
    }
}

/* ---- Galaxy Man (1:$8001AB20, $8001ADD4, $8001B4B8): a charge as a saucer, or a hop above Mega Man with a Black Hole Bomb.
 * The open hole pulls, and he travels through it. m: A floor line, B the hole's x, GA_SLOT the bomb's slot */
enum { GA_SLOT = 0 };                                         /* (from 8 on the bytes are the stage's warps') */
enum { GA_INIT, GA_CHARGE, GA_HOP, GA_HOLE, GA_BACK };
enum { GB_FALL = 0x80, GB_OPEN = 0x90 };
static void ga_bomb(Obj *o)
{
    if (!master_alive(T_GALAXY) || outside(o, 8)) { o->fate = 2; return; }
    int d = player_x() - px(o->x), t = ++o->timer;
    if (o->phase == GB_FALL) {
        shot_box(o, 4, 12, 12);
        en_hold(o, 14 + t / 3 % 4);
        if (t >= 240) o->timer = 0;
        o->vx = step_to(o->vx, d < 0 ? -0x18 : 0x18, d < 0 ? -0x200 : 0x200);
        o->x += o->vx; o->y += 0xC0;
        if (px(o->y) > 176) { o->phase = GB_OPEN; o->timer = 0; sound9(0x50); }
        return;
    }
    shot_box(o, 4, 24, 24);
    en_hold(o, 18 + t / 4 % 12);
    MM6_EACH_PLAYER if (d = player_x() - px(o->x), abs(d) > 14 && pl_alive()) en_push_player(o->stage, d > 0 ? -0x140 : 0x140);
    if (t >= 241) o->fate = 2;
}
static int ga_saucer(void) { return 2 + (R(0xF3) / 5 & 1); }
static void ga_stand(Obj *o) { go(o, GA_INIT); o->phase = GA_INIT << 4 | 1; }
static void ga_hover(Obj *o)                                  /* vy: its phase */
{
    if (!o->vx) o->vx = o->right ? 0x300 : -0x300;
    o->x += o->vx;
    int d = (px(o->x) & 255) - 128;
    if ((d > 96 && o->vx > 0) || (d < -96 && o->vx < 0)) { o->vx = -o->vx; o->right = o->vx > 0; }
    o->y = (int32_t)(sram()[MS_A] - 140 + cy_of(o)) * 256 - sin256(o->vy << 8) * 16;
    o->vy = (o->vy + 2) & 255;
    box(o, 1, 4, 18, 20); en_hold(o, ga_saucer());
}
static int ga_drop(Obj *o)                                    /* straight down; 1: on the floor */
{
    en_hold(o, 1);
    o->y += o->vy; o->vy += 0x20;
    if (!floor_at(o, px(o->x))) return 0;
    ga_stand(o);
    return 1;
}
static void ai_galaxy(Obj *o)
{
    if (o->phase >= 0x80) { ga_bomb(o); return; }
    uint8_t *m = sram();
    box(o, 1, 4, 20, 24);
    int t = ++o->timer, dir = o->right ? 1 : -1;
    int gone = (o->phase == GA_HOLE << 4 && t >= 21 && t < 70) || (o->phase == GA_HOLE << 4 && t >= 165);
    if (gone) harmless(o);
    if (en_boss_hits(o) == 2) return;
    switch (o->phase) {
    case GA_INIT << 4:
        for (int i = MS_LAST; i <= MS_B; ++i) m[i] = 0;
        settle(o); m[MS_A] = (uint8_t)feet(o);
        /* fallthrough */
    case GA_INIT << 4 | 1:
        en_hold(o, 0);
        if (o->phase == (GA_INIT << 4 | 1) && t < 21) break;
        { int r = (rnd(o) & 1) ? GA_CHARGE : GA_HOP; go(o, in_turn(r, GA_CHARGE + GA_HOP - r, 3)); }
        break;

    case GA_CHARGE << 4:
        if (t == 1) en_face_player(o);
        en_hold(o, 1);
        if (t >= 17) { o->vx = o->right ? 0x400 : -0x400; step(o); }
        break;
    case GA_CHARGE << 4 | 1:
        box(o, 1, 4, 18, 20); en_hold(o, ga_saucer());
        o->x += o->vx; o->y += o->vy; o->vy += (-0x400 - 0x80 * (t - 1)) / 256;
        if (keep_in(o, 16)) { o->vx = o->vy = 0; step(o); }
        break;
    case GA_CHARGE << 4 | 2: case GA_HOP << 4 | 4: case GA_BACK << 4 | 2:
        ga_drop(o);
        break;

    case GA_HOP << 4:
        en_face_player(o); en_hold(o, 1);
        if (t < 7) break;
        o->vy = -0x85C; o->vx = (player_x() - px(o->x)) * 65536 / 8560; step(o);
        break;
    case GA_HOP << 4 | 1:
        box(o, 1, 4, 18, 20); en_hold(o, ga_saucer());
        o->x += o->vx; keep_in(o, 16);
        o->y += o->vy + 0x20; o->vy += 0x40;
        if (o->vy <= 0) break;
        o->vx = o->vy = 0; en_face_player(o); step(o); o->timer = 1;
        { int s = child(o, px(o->x) + (o->right ? 3 : -3), feet(o) - 19, 0, GB_FALL); m[GA_SLOT] = (uint8_t)(s < 0 ? 0 : s); sound9(0x4F); }
        /* fallthrough */
    case GA_HOP << 4 | 2: case GA_HOP << 4 | 3: {
        if (o->phase == (GA_HOP << 4 | 2)) { en_hold(o, t < 4 ? 7 : t < 20 ? 8 : t < 26 ? 1 : ga_saucer()); if (t >= 27) { step(o); o->vy = 0; } }
        else ga_hover(o);
        int s = m[GA_SLOT];
        if (s < FIRST_SLOT || en_slot_kind(s) != T_GALAXY || R(O_PHASE + s) < 0x80) { o->vx = o->vy = 0; o->phase = GA_HOP << 4 | 4; }
        else if (R(O_PHASE + s) == GB_OPEN) { m[MS_B] = R(O_X + s); go(o, GA_HOLE); }
        break; }

    case GA_HOLE << 4:                                       /* in above, out of it on the floor, and the other way round */
        o->hidden = (t >= 39 && t < 70) || (t >= 183 && t < 214);
        en_hold(o, t < 9 ? 3 : t < 21 ? 4 : t < 30 ? 5 : t < 70 ? 6 : t < 79 ? 11 : t < 88 ? 10 : t < 91 ? 9 : t < 152 ? 0 : t < 165 ? 9 : t < 174 ? 10 : 11);
        if (t == 70) { o->x = (page_x(o) + m[MS_B]) * 256; keep_in(o, 16); set_feet(o, m[MS_A]); en_face_player(o); }
        if (t < 214) break;
        set_feet(o, m[MS_A] - 140); en_face_player(o); go(o, GA_BACK); en_hold(o, 6);
        break;
    case GA_BACK << 4:
        en_hold(o, t < 10 ? 6 : t < 19 ? 5 : 3);
        if (t >= 28) { o->vx = o->vy = 0; step(o); }
        break;
    default:                                                 /* GA_BACK | 1 */
        ga_hover(o);
        if (t >= 81) { o->vx = o->vy = 0; step(o); }
    }
    (void)dir;
}

/* ---- Tornado Man (1:$80016A18, $80016BEC, $80016F98): four tornadoes from the floor where Mega Man is, with his gravity
 * at 30 % under a ceiling of spikes; or up to one of three heights, then down on him.
 * m: A in the air, B last height, C floor line, D columns used, E which columns */
enum { TOM_INIT, TOM_UP, TOM_DOWN, TOM_STORM };
static void to_tornado(Obj *o)
{
    if (!master_alive(T_TORNADO)) { o->fate = 2; return; }
    shot_box(o, 4, 14, 19);
    en_hold(o, 12 + (R(0xF3) >> 2 & 3));
    if (o->timer < 22) { ++o->timer; return; }
    o->y += o->vy; o->vy = step_to(o->vy, -0x18, -0x580);
    if (px(o->y) < -24) o->fate = 2;
}
static void to_choose(Obj *o)
{
    uint8_t *m = sram();
    int r = ((rnd(o) ^ rnd(o) >> 4) & 15) < 6;
    r = in_turn(r, !r, 2);
    go(o, r ? m[MS_A] ? TOM_DOWN : TOM_UP : TOM_STORM);
}
static void ai_tornado(Obj *o)
{
    if (o->phase >= 0x80) { to_tornado(o); return; }
    uint8_t *m = sram();
    box(o, 1, 4, 16, 23);
    if (en_boss_hits(o) == 2) return;
    int t = ++o->timer;
    switch (o->phase) {
    case TOM_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        settle(o); m[MS_C] = (uint8_t)feet(o); m[MS_B] = 0xFF; to_choose(o);
        break;

    case TOM_UP << 4:
        en_hold(o, 1);
        if (t < 10) break;
        { int h = rnd(o) % 3; if (h == m[MS_B]) h = (h + 1) % 3; m[MS_B] = (uint8_t)h; o->vy = 0; step(o); }
        /* fallthrough */
    case TOM_UP << 4 | 1:
        en_hold(o, 4 + (R(0xF3) >> 2 & 1));
        o->y += o->vy; o->vy = step_to(o->vy, -0x40, -0x500);
        if (feet(o) <= m[MS_C] - 48 - 32 * m[MS_B]) { set_feet(o, m[MS_C] - 48 - 32 * m[MS_B]); m[MS_A] = 1; to_choose(o); }
        break;

    case TOM_DOWN << 4:
        en_face_player(o); en_hold(o, 4 + (R(0xF3) >> 2 & 1));
        if (t < 18) break;
        o->vx = (player_x() - px(o->x)) * 256 / (m[MS_B] ? 30 : 28); o->vy = 0; step(o);
        /* fallthrough */
    case TOM_DOWN << 4 | 1: {
        int g = 0x20 + 0x10 * m[MS_B];
        en_hold(o, 4 + (R(0xF3) >> 2 & 1));
        o->x += o->vx; keep_in(o, 14);
        o->y += o->vy + g / 2; o->vy += g;
        if (floor_at(o, px(o->x))) { m[MS_A] = 0; o->vx = o->vy = 0; step(o); }
        break; }
    case TOM_DOWN << 4 | 2:
        en_hold(o, t <= 9 ? 1 : 0);
        if (t > 9) en_face_player(o);
        if (t >= 26) to_choose(o);
        break;

    default: {                                               /* TOM_STORM */
        int air = m[MS_A], s = t - (air ? 17 : 19);
        if (t == 1) en_face_player(o);
        if (s >= 45) en_hold(o, air ? 4 + (R(0xF3) >> 2 & 1) : 0);
        else if (t <= 7) en_hold(o, air ? 3 : 1);
        else en_hold(o, air ? 6 + ((t - 8) / 4 & 1) : 8 + ((t - 8) / 5 & 1));
        if (s < 0) break;
        int x = player_x() & 255;
        if (!s) { m[MS_D] = 0; m[MS_E] = ((x + 8) >> 4) & 1; }
        if (s % 11 == 0 && s <= 33) {                        /* the column nearest to him that has had none */
            int best = -1, first = m[MS_E] ? 16 : 32;
            for (int i = 0; i < (m[MS_E] ? 8 : 7); ++i)
                if (!(m[MS_D] >> i & 1) && (best < 0 || abs(first + 32 * i - x) < abs(first + 32 * best - x))) best = i;
            m[MS_D] |= (uint8_t)(1 << best);
            child(o, page_x(o) + first + 32 * best, 234, 0, 0x80); sound9(0x52);   /* ($F8 hides: 10 px below MM9's picture is out of ours) */
        }
        if (s < 105) {                                       /* his fall: $13 a frame, not $40 (his vertical speed: $05C8 / $05B1) */
            if (!R(0xAD) && !mm6_controls_hurt() && R(0x94) > 2 && R(0x94) != 5 && R(0x05B1) && pl_alive()) {   /* ($2D as $30 or $20: mm6_wpn9.c says why) */
                int v = (int)(int8_t)R(0x05C8) * 256 + R(0x05B1) - (s % 16 % 5 == 4 ? 0x20 : 0x30);
                W(0x05C8, v >> 8); W(0x05B1, v);
            }
            break;
        }
        to_choose(o); }
    }
}

/* ---- Jewel Man (1:$8001E7B8, $8001E9E0, $8001EBD4): walks from wall to wall in a ring of four gems, jumps when Mega Man
 * does, and throws the gems from the third wall on. A shot bounces off a gem and knocks it loose.
 * m: A walls to go, B halves of the frames until a new ring, C pattern, D gems thrown, E the ring's age, F his throw began */
enum { JEM_INIT, JEM_WALK, JEM_JUMP, JEM_THROW };
enum { JG_WAIT = 0x80, JG_ORBIT, JG_LEAVE, JG_FLY, JG_HIGH };   /* aux: its angle; hp: its height when thrown */
static void je_gem(Obj *o)
{
    if (!master_alive(T_JEWEL) || outside(o, 16)) { o->fate = 2; return; }
    uint8_t *m = sram();
    int hit = R(O_INBOX + o->slot), floor = m[MS_G];
    W(O_INBOX + o->slot, 0);
    box(o, 6, 4, 8, 8);
    if (o->phase < JG_FLY) o->aux = (o->aux + 4) & 255;
    if (o->phase == JG_WAIT) {
        harmless(o); o->hidden = 1; en_hold(o, 11);
        if (o->timer) { --o->timer; return; }
        o->phase = JG_ORBIT; o->hidden = 0;
    }
    if (o->phase == JG_ORBIT || o->phase == JG_LEAVE) {
        int age = o->timer < 255 ? ++o->timer : 160 + 0 * (o->timer = 160), a = o->aux;
        int r = (age < 10 ? age * 0x266 : 0x1800) + sin256((a * 4 & 255) << 8) * 2;
        o->x = en_get_x(8) + sin256(a << 8) * (r >> 4) / 16;
        o->y = en_get_y(8) - cy_of(o) * 256 - 16 * 256 + sin256((a + 64 & 255) << 8) * (r >> 4) / 16;
        en_hold(o, age < 22 ? (age / 5 & 3) == 0 ? 15 : 11 + (age / 5 & 3) : (R(0xF3) + a) % 129 < 15 ? 12 + (R(0xF3) + a) % 129 / 5 : 11);
        if (hit) { o->phase = JG_FLY; o->vx = player_x() > px(o->x) ? 0x400 : -0x400; o->vy = 0; return; }
        if (o->phase == JG_ORBIT && m[MS_F] && a == 128) {   /* above him: its turn */
            static const uint8_t k_high[2][4] = {{8, 52, 8, 32}, {24, 32, 24, 32}};
            int n = m[MS_D]++ & 3;
            o->hp = k_high[m[MS_C] & 1][n];
            o->vx = R(O_FLAGS + 8) & 0x40 ? 0x400 : -0x400;
            o->phase = o->hp == 52 ? JG_HIGH : JG_LEAVE;
        } else if (o->phase == JG_LEAVE && (px(o->y) >= floor - o->hp || a == 0)) { o->y = (floor - o->hp) * 256; o->phase = JG_FLY; }
        return;
    }
    en_hold(o, 11);
    if (o->phase == JG_HIGH) {
        o->x += o->vx * 3 / 4; o->y -= 0x100;
        if (px(o->y) <= floor - 52) o->phase = JG_FLY;
        return;
    }
    o->x += o->vx;
}
static void je_ring(Obj *o, int first)
{
    static const uint8_t angle[4] = {160, 224, 32, 96};
    for (int i = 0; i < 4; ++i) {
        int s = child(o, px(o->x), px(o->y), 0, JG_WAIT);
        if (s >= 0) { W(O_AUX + s, first ? 64 * i : angle[i]); W(O_TIMER + s, first ? 0 : 48 - 16 * i); }
    }
    sram()[MS_E] = 0; sram()[MS_B] = 150; sound9(0x51);
}
static int je_wall(Obj *o) { return keep_in(o, 16); }
static void ai_jewel(Obj *o)
{
    if (o->phase >= 0x80) { je_gem(o); return; }
    uint8_t *m = sram();
    box(o, 1, 4, 15, 31);
    if (en_boss_hits(o) == 2) return;
    int t = ++o->timer, n = count_parts(T_JEWEL, 0x80);
    if (m[MS_E] < 255) ++m[MS_E];
    if (o->phase >> 4 != JEM_INIT && o->phase >> 4 != JEM_THROW && !n && (R(0xF3) & 1)) { if (m[MS_B]) --m[MS_B]; if (!m[MS_B]) je_ring(o, 0); }
    switch (o->phase) {
    case JEM_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        settle(o); m[MS_G] = (uint8_t)feet(o); o->right = 0; m[MS_A] = 2; je_ring(o, 1); go(o, JEM_WALK);
        break;
    case JEM_WALK << 4: {
        static const uint8_t walk[4] = {8, 9, 10, 9};
        en_hold(o, walk[t / 7 & 3]);
        if (t >= 252) o->timer = 0;
        o->x += o->right ? 0x180 : -0x180;
        if (je_wall(o)) {
            int waiting = 0;
            o->right = !o->right;
            for (int s = 9; s <= LAST_SLOT; ++s) waiting |= en_slot_kind(s) == T_JEWEL && R(O_PHASE + s) == JG_WAIT;
            if (m[MS_A]) --m[MS_A];
            else if (n && !waiting && m[MS_E] > 10) {
                int c = rnd(o) & 1;
                go(o, JEM_THROW); m[MS_C] = (uint8_t)in_turn(c, !c, 3); m[MS_D] = 0; m[MS_H] = (uint8_t)n;
            }
        } else if (!R(0xAD) && R(0x94) > 2 && pl_alive()) { o->vx = o->right ? 0x144 : -0x144; o->vy = -0x650; step(o); }
        break; }
    case JEM_WALK << 4 | 1:                                   /* his jump */
        en_hold(o, 7);
        o->y += o->vy + 0x20; o->vy += 0x40; o->x += o->vx;
        keep_in(o, 16);
        if (o->vy > 0 && floor_at(o, px(o->x))) { o->phase = JEM_WALK << 4; o->timer = 0; o->vx = o->vy = 0; }
        break;
    default: {
        int len = 6 + 27 * m[MS_H], u = t <= 6 ? 0 : (t - 7) % 27;
        if (t > 33) m[MS_F] = 1;
        en_hold(o, t > len ? 0 : t <= 6 ? 1 : u < 16 ? 2 : u < 18 ? 3 : u < 20 ? 4 : u < 23 ? 5 : 6);
        if (t >= 250) o->timer = 249;
        if (t > 33 && !n) { m[MS_F] = 0; m[MS_A] = 2; m[MS_B] = 64; go(o, JEM_WALK); }
        break; }
    }
}

/* ---- Splash Woman (1:$80015060, $800156B8): a fixed round: up singing, with three fish at every turn; six tridents from
 * the top; a dive. m: A the height she bobs round, B the bob's phase, C speed right now for the brake, D throws */
enum { SPW_INIT, SPW_SING, SPW_TOP, SPW_THROW, SPW_DIVE };
enum { SPW_FISH = 0x80, SPW_TRIDENT = 0x90 };
static void sp_made(Obj *o)
{
    int t;
    if (!master_alive(T_SPLASH)) { o->fate = o->phase < SPW_TRIDENT ? 5 : 2; return; }
    if (o->phase == SPW_TRIDENT) {
        shot_box(o, 6, 11, 12); en_hold(o, 2 + (R(0xF3) >> 3 & 1));
        if (!o->vy) o->vy = 0x100;
        o->y += o->vy; o->vy += 0x80;
        if (px(o->y) > 252) o->fate = 2;
        return;
    }
    if (o->timer) {                                          /* the lowest first */
        if (--o->timer) { harmless(o); o->hidden = 1; en_hold(o, 0); return; }
        o->hp = 1; o->vx = o->right ? 0x400 : -0x400; o->vy = 0;
    }
    box(o, 1, 3, 26, 13);
    if (en_take_hits(o) == 2) return;
    t = o->vy = (o->vy + 1) & 255;
    en_hold(o, t / 6 & 1);
    o->vx = step_to(o->vx, o->right ? 0x14 : -0x14, o->right ? 0x480 : -0x480);
    o->x += o->vx; o->y = (int32_t)o->aux * 256 + sin256(t << 10 & 0xFFFF) * 2;
    if (o->right ? px(o->x) - CAM_X > 288 : px(o->x) - CAM_X < -32) o->fate = 2;
}
static void sp_bob(Obj *o, int rate)
{
    uint8_t *m = sram();
    o->y = m[MS_A] * 256 + sin256(m[MS_B] << 8) * 7; m[MS_B] = (uint8_t)(m[MS_B] + rate);
}
static void sp_sing(Obj *o) { go(o, SPW_SING); sram()[MS_A] = (uint8_t)px(o->y); sram()[MS_B] = 0; }
static void ai_splash(Obj *o)
{
    if (o->phase >= 0x80) { sp_made(o); return; }
    uint8_t *m = sram();
    box(o, 1, 4, 14, 29);
    if (en_boss_hits(o) == 2) return;
    const int top = 26 + 16, cx = page_x(o) + 128;
    int t = ++o->timer, dir = o->right ? 1 : -1;
    static const uint8_t hover[4] = {12, 13, 14, 15};
    switch (o->phase) {
    case SPW_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) if (i != IK_ON && i != IK_SKIN) m[i] = 0;
        sp_sing(o); en_hold(o, 12);
        break;
    case SPW_SING << 4:
        if (t == 1) { o->right = px(o->x) < cx; o->vx = 0; m[MS_C] = o->right; }
        en_hold(o, t < 5 ? 6 : t < 9 ? 5 : t < 15 ? 4 : hover[(t - 15) / 11 & 3]);
        o->x += o->vx; o->vx = step_to(o->vx, m[MS_C] ? 0x28 : -0x28, m[MS_C] ? 0x380 : -0x380);
        sp_bob(o, 2);
        if (t >= 24) { o->vy = -0xA0; step(o); sound9(0x54); }
        break;
    case SPW_SING << 4 | 1: {                                 /* m[C]: her acceleration is to the right */
        int v = o->vx;
        en_hold(o, 18 + (t / 14 & 1));
        if (t >= 252) o->timer = 0;
        o->x += v; o->vx = step_to(v, m[MS_C] ? 0x28 : -0x28, m[MS_C] ? 0x380 : -0x380);
        o->y += o->vy;
        if ((px(o->x) - cx) * dir > 39) m[MS_C] = dir < 0;
        if (o->vx * dir <= 0 && v) {                         /* turns: three fish from behind the picture's edge */
            for (int i = 0; i < 3; ++i) {
                int y = px(o->y) + 16 * (i + 1), s = child(o, cx - 146 * dir, y, o->right, SPW_FISH);
                if (s >= 0) { W(O_TIMER + s, 25 - 12 * i); W(O_AUX + s, y); }
            }
            o->right = !o->right; MTRACE("turns at x %d y %d\n", px(o->x) & 255, px(o->y));
        }
        if (px(o->y) >= top) break;
        o->y = top * 256; m[MS_A] = top; m[MS_B] = 0; m[MS_C] = (uint8_t)(int8_t)(o->vx / 30); o->vy = 0; o->phase = SPW_TOP << 4; o->timer = 0;
        break; }
    case SPW_TOP << 4:
        en_hold(o, t < 30 ? hover[t / 11 & 3] : t < 36 ? 4 : t < 41 ? 5 : t < 47 ? 11 : 20 + (t / 10 & 1));
        o->x += o->vx;
        if (o->vx) { int v = o->vx - (int8_t)m[MS_C]; o->vx = v * o->vx <= 0 || !m[MS_C] ? 0 : v; }
        if (keep_in(o, 22)) o->vx = 0;
        sp_bob(o, -4);
        if (t >= 77) { o->phase = SPW_THROW << 4; o->timer = 0; o->vx = 0; }
        break;
    case SPW_THROW << 4:
        if (t == 1) o->right = player_x() > px(o->x);
        if (t < 176) {
            int d = player_x() - px(o->x), v;
            o->x += o->vx; v = o->vx + (o->right ? 0x20 : -0x20);
            if (abs(v) > 0x200) { v = v < 0 ? -0x200 : 0x200; if (d * (o->right ? 1 : -1) < -8) o->right = !o->right; }
            o->vx = v;
            if (keep_in(o, 22)) { o->vx = 0; o->right = player_x() > px(o->x); }
            sp_bob(o, -4);
            if (t % 25 == 0 && t <= 150) { child(o, px(o->x) + (o->right ? 7 : -7), px(o->y) + 12, 0, SPW_TRIDENT); sound9(0x53); }
            en_hold(o, t >= 25 && t % 25 < 10 && t < 160 ? 22 : 20 + (t / 10 & 1));
            break;
        }
        o->vx = 0; en_hold(o, 25);
        if (t >= 188) { o->phase = SPW_DIVE << 4; o->timer = 0; o->vy = 0x3C0; }
        break;
    case SPW_DIVE << 4:
        en_hold(o, 23 + (t / 6 & 1));
        o->y += o->vy; o->vy = step_to(o->vy, 0x80, 0x600);
        if (!wall(o, px(o->x), px(o->y) + 16) && px(o->y) < 208) break;
        o->y = (((px(o->y) + 16) & ~15) - 16) * 256;
        o->vy = -0x200; o->vx = -0x100 * dir; step(o);
        break;
    default:                                                 /* the bounce off the floor */
        en_hold(o, 20 + (t / 10 & 1));
        o->x += o->vx; o->y += o->vy; o->vy += 0x20; o->vx = step_to(o->vx, o->vx < 0 ? 0x10 : -0x10, 0);
        keep_in(o, 22);
        if (o->vy > 0) sp_sing(o);
    }
}

/* ---- Plug Man (1:$8001853C, $8001898C, $80019074): three hops, a high jump to one of five places with a shot at its top, or
 * shots from the ground. A shot runs along floor, wall and ceiling and drops when it is above Mega Man. m: A last place + 1 */
enum { PM_INIT, PM_HOPS, PM_HIGH, PM_SHOOT };
enum { PS_DROP = 0x80, PS_FLOOR, PS_UP, PS_DOWN, PS_CEIL, PS_FALL };   /* right: the way it was shot */
static void pm_ball(Obj *o)
{
    if (!master_alive(T_PLUG) || outside(o, 10)) { o->fate = 2; return; }
    const int v = 0x380, F = o->right ? 1 : -1;
    shot_box(o, 5, 10, 10); en_hold(o, 14 + (R(0xF3) >> 1 & 3));
    int x, y;
    switch (o->phase) {
    case PS_DROP: case PS_DOWN:
        o->y += v; x = px(o->x); y = px(o->y);
        if (o->phase == PS_DROP && con_solid(o, x + 6 * F, y)) o->x -= F * 256;
        if (y > 8 && (wall(o, x - 6, y + 6) || wall(o, x + 6, y + 6))) { o->y = (((y + 6) & ~15) - 6) * 256; o->phase = PS_FLOOR; }
        break;
    case PS_FLOOR:
        o->x += F * v; x = px(o->x); y = px(o->y);
        if (con_solid(o, x + 6 * F, y)) { int e = x + 6 * F; o->x = (F > 0 ? (e & ~15) - 6 : (e & ~15) + 16 + 5) * 256; o->phase = PS_UP; }
        else if (!wall(o, x - 6, y + 7) && !wall(o, x + 6, y + 7)) { int e = x - 6 * F; o->x = (F > 0 ? (e & ~15) + 6 : (e & ~15) + 15 - 6) * 256; o->phase = PS_DOWN; }
        break;
    case PS_UP:
        o->y -= v; x = px(o->x); y = px(o->y);
        if (y < 6 || wall(o, x, y - 6)) { if (y >= 6) o->y = (((y - 6) & ~15) + 16 + 6) * 256; o->phase = PS_CEIL; }
        else if (!con_solid(o, x + 7 * F, y + 6)) { o->y = (((y + 6) & ~15) + 16 - 6) * 256; o->x += F * 8 * 256; o->phase = PS_FLOOR; }
        break;
    case PS_CEIL:
        o->x -= F * v; x = px(o->x); y = px(o->y);
        if ((F > 0 ? x < player_x() : x > player_x()) || con_solid(o, x - 6 * F, y)) o->phase = PS_FALL;
        break;
    default: o->y += v;
    }
}
static void pm_choose(Obj *o)
{
    static const uint8_t k_to[4][2] = {{0, 8}, {6, 12}, {8, 12}, {16, 16}};   /* below the first: hops, the second: high, else shoot */
    uint8_t *m = sram();
    int d = abs(player_x() - px(o->x)), row = d < 72 ? 0 : d < 112 ? 1 : d < 175 ? 2 : 3, r = (rnd(o) ^ rnd(o) >> 4) & 15, c, n = 0;
    for (;; r = (r + 5) & 15) {
        c = r < k_to[row][0] ? PM_HOPS : r < k_to[row][1] ? PM_HIGH : PM_SHOOT;
        if (c != m[MS_LAST] || m[MS_RUN] < 2 || ++n == 16) break;   /* (far away only the hops: MM9 would hang) */
    }
    go(o, in_turn(c, c, 2));
}
static void pm_shoot(Obj *o, int dx, int up) { child(o, px(o->x) + (o->right ? dx : -dx), feet(o) - up, o->right, PS_DROP); sound9(0x55); }
static int pm_floor(Obj *o) { return floor_at(o, px(o->x)) || floor_at(o, px(o->x) - 10) || floor_at(o, px(o->x) + 10); }
static void ai_plug(Obj *o)
{
    if (o->phase >= 0x80) { pm_ball(o); return; }
    uint8_t *m = sram();
    box(o, 1, 4, 14, 28);
    if (en_boss_hits(o) == 2) return;
    int t = ++o->timer;
    switch (o->phase) {
    case PM_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        settle(o); pm_choose(o);
        break;

    case PM_HOPS << 4:
        en_face_player(o); en_hold(o, 1);
        if (t < 13) break;
        o->vy = -0x400; o->vx = o->right ? 0xC0 : -0xC0; o->aux = 3; step(o);
        break;
    case PM_HOPS << 4 | 1:
        en_hold(o, 2);
        o->x += o->vx; keep_in(o, 10);
        o->y += o->vy + 0x20; o->vy += 0x40;
        if ((o->vy <= 0 && !wall(o, px(o->x) + 10, feet(o) - 1) && !wall(o, px(o->x) - 10, feet(o) - 1)) || !pm_floor(o)) break;
        if (--o->aux) { en_face_player(o); o->vy = -0x400; o->vx = o->right ? 0xC0 : -0xC0; } else { o->vx = o->vy = 0; step(o); }
        break;
    case PM_HOPS << 4 | 2:
        en_hold(o, 0);
        if (t >= 9) pm_choose(o);
        break;

    case PM_HIGH << 4: {
        static const uint8_t k_at[5] = {40, 88, 128, 168, 216};
        en_face_player(o); en_hold(o, 1);
        if (t < 25) break;
        int p = player_x() & 255, c = p < 48 ? 0 : p < 104 ? 1 : p < 152 ? 2 : p < 200 ? 3 : 4, n = 0, x;
        if (c + 1 == m[MS_A] && c > 0 && c < 4) c += o->right ? 1 : -1;
        m[MS_A] = (uint8_t)(c + 1); m[MS_B] = k_at[c]; x = page_x(o) + k_at[c];
        o->vy = -0x650;
        int fall = floor_below(o, x, 64) - feet(o);
        for (int y = 0, v = o->vy; y < fall * 256 || v < 0; ++n) { y += v + 0x20; v += 0x40; }
        o->vx = (x * 256 - o->x) / n; o->aux = 0; step(o);
        break; }
    case PM_HIGH << 4 | 1: {
        static const uint8_t arm[4] = {3, 4, 5, 4};
        int x1 = (page_x(o) + m[MS_B]) * 256;
        o->x += o->vx;
        if ((o->vx > 0 && o->x > x1) || (o->vx < 0 && o->x < x1)) o->x = x1;
        o->y += o->vy + 0x20; o->vy += 0x40;
        if (!o->aux && o->vy > 0 && count_parts(T_PLUG, 0x80) < 2) { o->aux = 1; pm_shoot(o, 29, 22); }
        if (o->aux && o->aux < 12) { en_hold(o, arm[o->aux / 4 & 3]); ++o->aux; } else en_hold(o, 2);
        if (o->vy > 0 && floor_at(o, px(o->x))) { o->x = x1; settle(o); o->vx = o->vy = 0; step(o); }
        break; }
    case PM_HIGH << 4 | 2:
        en_hold(o, 0);
        if (t >= 37) pm_choose(o);
        break;

    default: {                                               /* PM_SHOOT; aux: shots to come */
        static const uint8_t arm[4] = {6, 7, 8, 7};
        if (o->phase == PM_SHOOT << 4) {
            if (t == 1) { en_face_player(o); o->aux = 2 - count_parts(T_PLUG, 0x80); if (o->aux <= 0) { pm_choose(o); break; } }
            en_hold(o, t <= 8 ? 1 : arm[(t - 9) / 4 & 3]);
            if (t < 41) break;
            pm_shoot(o, 30, 17); o->timer = 0;
            if (!--o->aux) step(o);
            break;
        }
        en_hold(o, 0);
        if (t >= 66) pm_choose(o);
        break; }
    }
}

/* ---- Fake Man (the special stage, 1:$80022F84, $80023230): walks after Mega Man; a shot fired at him starts his round: back
 * with a hop and two low shots, across the room with two at Mega Man from the air, straight up with two level ones, then he
 * reloads. m: A frames until he may turn again, B floor line, C shots of this jump, D where the long jump ends */
enum { FK_INIT, FK_WALK, FK_ROUND };
enum { FK_SHOT = 0x80 };
static void fk_bullet(Obj *o)
{
    if (!master_alive(T_FAKE) || outside(o, 8)) { o->fate = 2; return; }
    shot_box(o, 4, 6, 6); en_hold(o, FAKE_SHOT);
    if (!o->vx && !o->vy) o->vx = o->right ? 0x400 : -0x400;
    en_move_free(o);
}
static void fk_shoot(Obj *o, int down)                       /* level, or down at Mega Man: 17 to 76 degrees */
{
    int d = o->right ? 1 : -1, x = px(o->x) + (down ? 14 : 18) * d, y = feet(o) - (down ? 6 : 14), s = child(o, x, y, o->right, FK_SHOT);
    if (s >= 0 && down) {
        Obj b = {0};
        int dx = (player_x() - x) * d, dy = player_feet() - 11 - y;
        if (dx < 1) dx = 1;
        if (dy * 100 < dx * 31) { dx = 100; dy = 31; } else if (dy > dx * 4) { dx = 10; dy = 40; }
        aim_at(&b, 0, 0, dx * d, dy, 0x400);
        en_set_speed(s, b.vx, b.vy);
    }
    ++sram()[MS_C]; sound9(0x5B);
}
static int fk_air(Obj *o)                                     /* 1: down again */
{
    uint8_t *m = sram();
    o->x += o->vx; o->y += o->vy + 0x20; o->vy += 0x40;
    keep_in(o, 16);
    return o->vy > 0 && feet(o) >= m[MS_B];
}
static void fk_land(Obj *o) { set_feet(o, sram()[MS_B]); o->vx = o->vy = 0; step(o); }
static void fk_up(Obj *o, int vx) { o->vx = vx; o->vy = -0x6EC; sram()[MS_C] = 0; step(o); }
static void ai_fake(Obj *o)
{
    if (o->phase >= 0x80) { fk_bullet(o); return; }
    uint8_t *m = sram();
    box(o, 1, 4, 15, 31);
    if (en_boss_hits(o) == 2) return;
    int t = ++o->timer, dir = o->right ? 1 : -1, shown = t >> 1;
    static const uint8_t walk[4] = {11, 12, 13, 12};
    switch (o->phase) {
    case FK_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        settle(o); m[MS_B] = (uint8_t)feet(o); en_face_player(o); en_hold(o, 0); go(o, FK_WALK);
        break;
    case FK_WALK << 4: {
        int d = (player_x() - px(o->x)) * dir;
        en_hold(o, walk[t / 7 & 3]);
        if (t >= 252) o->timer = 0;
        o->x += dir * 0x1C0;
        if (m[MS_A]) --m[MS_A];
        else if (d < -32) { o->right = !o->right; m[MS_A] = 30; }
        if (keep_in(o, 16)) { o->right = px(o->x) - page_x(o) < 128; m[MS_A] = 30; }
        if ((R(0x42) & 0x40) && pl_alive()) go(o, FK_ROUND);
        break; }
    case FK_ROUND << 4:                                       /* back */
        en_face_player(o); en_hold(o, 1);
        fk_up(o, o->right ? -0x200 : 0x200);
        break;
    case FK_ROUND << 4 | 1: {
        int down = fk_air(o);
        if (!m[MS_C] && o->vy > 0 && feet(o) > m[MS_B] - 46) fk_shoot(o, 0);
        en_hold(o, m[MS_C] ? 5 + shown % 3 : 1);
        if (down) { fk_shoot(o, 0); fk_land(o); }
        break; }
    case FK_ROUND << 4 | 2: case FK_ROUND << 4 | 6:
        en_hold(o, t <= 20 ? 0 : 20);
        if (t < 30) break;
        if ((o->phase & 15) == 2) {                           /* 96 px past the middle, on the side he looks to */
            int to;
            en_face_player(o);
            to = page_x(o) + 128 + (o->right ? 96 : -96);
            m[MS_D] = o->right;
            fk_up(o, (to - px(o->x)) * 256 / 55);
        } else { en_face_player(o); fk_up(o, 0); fk_shoot(o, 0); }
        break;
    case FK_ROUND << 4 | 3: {
        int down = fk_air(o), high = feet(o) < m[MS_B] - 42;
        if (o->vy >= 0 && o->vy < 0x40) en_face_player(o);    /* (turns at the top) */
        if (!m[MS_C] ? high : m[MS_C] == 1 && o->vy > 0 && !high) fk_shoot(o, 1);
        en_hold(o, m[MS_C] ? 8 + shown % 3 : 1);
        if (down) { fk_land(o); o->phase = FK_ROUND << 4 | 6; }
        break; }
    case FK_ROUND << 4 | 7: {
        int down = fk_air(o);
        if (m[MS_C] == 1 && feet(o) < m[MS_B] - 22) fk_shoot(o, 0);
        en_hold(o, 5 + shown % 3);
        if (down) { fk_land(o); sound9(0x5C); }
        break; }
    case FK_ROUND << 4 | 8: {                                 /* reloads */
        static const uint8_t pic[8] = {16, 17, 18, 19, 17, 18, 19, 17}, until[8] = {14, 22, 24, 26, 28, 30, 32, 34};
        int i = 0;
        while (i < 7 && t > until[i]) ++i;
        en_hold(o, pic[i]);
        if (t >= 34) step(o);
        break; }
    default:
        en_hold(o, 0);
        if (t >= 10) { en_face_player(o); go(o, FK_WALK); }
    }
}

/* ---- The dragon (Magma Man's mini-boss, 1:$800120F0): flies through the room on a wave, three fireballs a pass, which run at
 * Mega Man once they are down. MM9 draws it with 11 sprites of up to 176 x 57; here the skull and its body of flames in four
 * pieces (the bones behind the flames and the legs are left out). Only the skull can be hurt. The way on is shut while it
 * lives (mm6_en9x_tick). vx: frames of this pass; vy: the wave's phase; hidden state in aux: 1 the wave goes the other way */
enum { DRG_INIT, DRG_WAIT, DRG_FIRST, DRG_PASS, DRG_DEAD, DRG_PIECE = 0x80, DRG_BALL = 0x90, DRG_FIRE, DRG_OUT, DRG_RUN = 0xA0 };
static int dragon_slot(void)
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == T_DRAGON && R(O_PHASE + s) < 0x80) return s;
    return -1;
}
static void dr_flame(Obj *o, int size)                       /* 0 8 px, 1 16 px, 2 32 px */
{
    box(o, 6, 3, size == 2 ? 18 : size ? 12 : 8, size == 2 ? 18 : size ? 11 : 8);
    W(O_INBOX + o->slot, 0);
    en_hold(o, (size == 2 ? 6 : size ? 8 : 10) + (R(0xF3) >> 3 & 1));
}
static void dr_part(Obj *o)
{
    static const uint8_t k_dx[4] = {35, 67, 99, 145};
    static const int8_t k_dy[4] = {-9, -9, 3, -7};
    int h = dragon_slot(), t = ++o->timer;
    if (o->phase < DRG_BALL) {                                /* a piece of its body */
        int i = o->phase & 3;
        if (h < 0) { o->fate = 5; return; }
        int dying = R(O_PHASE + h) == DRG_DEAD, right = R(O_FLAGS + h) & 0x40;
        if (dying && R(O_TIMER + h) >= 17 * (i + 1)) { SFX9(SE9_EXPLOSION, 0x27); o->fate = 5; return; }
        o->x = en_get_x(h) + (right ? -k_dx[i] : k_dx[i]) * 256;
        o->y = en_get_y(h) + (k_dy[i] - (int)((R(0xF3) / 9 + i) & 1)) * 256;
        o->hidden = R(O_PHASE + h) < DRG_FIRST || px(o->x) - CAM_X < -8 || px(o->x) - CAM_X > 264;
        if (i == 3) dr_flame(o, 1);
        else { box(o, 6, 3, 34, 20); W(O_INBOX + o->slot, 0); en_hold(o, (i == 1 ? 6 : 4) + ((R(0xF3) >> 3) + i & 1)); }
        if (o->hidden || dying) o->cls = 0;
        return;
    }
    if (h < 0 || R(O_PHASE + h) == DRG_DEAD) { o->fate = 2; return; }
    switch (o->phase) {
    case DRG_BALL:
        o->x += o->right ? 0x2D4 : -0x2D4; o->y += 0x2D4;
        dr_flame(o, t < 18 ? 0 : t < 34 ? 1 : 2);
        if (t > 200) o->timer = 200;
        if (outside(o, 32)) { o->fate = 2; break; }
        if (!hard(o, px(o->x), px(o->y) + 6)) break;
        o->y = (((px(o->y) + 6) & ~15) - 6) * 256; o->phase = DRG_FIRE; o->timer = 0;
        child(o, px(o->x), px(o->y), o->right, DRG_RUN);
        break;
    case DRG_FIRE:
        dr_flame(o, 2);
        if (t >= 61) { o->phase = DRG_OUT; o->timer = 0; }
        break;
    case DRG_OUT:
        harmless(o); en_hold(o, t <= 6 ? 12 : 13);
        if (t >= 12) o->fate = 2;
        break;
    default:
        dr_flame(o, 2); en_hold(o, 4 + (R(0xF3) >> 3 & 1));
        if (!o->vx) { en_face_player(o); if (t > 21) o->vx = o->right ? 0x400 : -0x400; }
        o->x += o->vx;
        if (t > 200) o->timer = 200;
        if (outside(o, 16)) o->fate = 2;
    }
}
static void ai_dragon(Obj *o)
{
    if (o->phase >= 0x80) { dr_part(o); return; }
    const int L = CAM_X & ~255, y0 = 136 - 3;
    if (o->phase == DRG_DEAD) {
        harmless(o); o->y += 0x40; en_hold(o, 2);
        if (++o->timer >= 70) { SFX9(SE9_EXPLOSION, 0x27); o->fate = 3; const int x = px(o->x) - L; en_screw(L + (x < 32 ? 32 : x > 224 ? 224 : x), px(o->y)); }
        return;
    }
    if (o->phase <= DRG_WAIT) {                               /* MM9: black, then its colours come up */
        harmless(o); en_hold(o, 0);
        if (o->phase == DRG_INIT) { o->phase = DRG_WAIT; o->timer = 0; o->right = 0; o->x = (L + 256 + 53 - 75) * 256; o->y = (y0 - 48) * 256; }
        ++o->timer;
        o->hidden = o->timer < 62 || (o->timer < 110 && (o->timer & 3) >= 1 + (o->timer - 62) / 16);
        if (o->timer < 123) return;
        for (int i = 0; i < 4; ++i) child(o, px(o->x), px(o->y), 0, DRG_PIECE | i);
        o->phase = DRG_FIRST; o->timer = o->aux = 0; o->vx = 0; o->vy = -0x3C00; o->hp = 15;
    }
    box(o, 1, 4, o->timer ? 30 : 41, o->timer ? 35 : 27);
    int hp = o->hp;
    if (en_take_hits(o) == 2) { o->fate = 0; o->hp = 1; o->phase = DRG_DEAD; o->timer = 0; harmless(o); return; }
    if (o->hp != hp) o->aux = (o->aux & 1) | 8 << 1;
    int n = ++o->vx, first = o->phase == DRG_FIRST, d = o->right ? 1 : -1, b;
    b = (first ? (L + 309) * 256 : o->right ? (L - 96) * 256 : (L + 352) * 256) + d * 0x16C * n;   /* MM9's origin */
    o->x = b + d * 75 * 256;
    o->y = y0 * 256 + sin256((uint16_t)o->vy) * 48;
    o->vy = (int16_t)(o->vy + (o->aux & 1 ? -0x200 : 0x200));
    b = (b >> 8) - L;
    int gone = o->right ? b > 256 : b < 0;
    if (o->timer) --o->timer;
    if (!gone && (first ? n >= 31 && (n - 31) % 61 == 0 && n <= 153 : n % 61 == 1 && n <= 123)) {
        o->timer = 20; child(o, px(o->x) + 5 * d, px(o->y) + 11, o->right, DRG_BALL); sound9(0x44);
    }
    if (o->aux >> 1) { o->aux -= 2; en_hold(o, o->timer ? 1 : 2); } else en_hold(o, o->timer ? 1 : gone ? 3 : 0);
    o->hidden = px(o->x) - L < -24 || px(o->x) - L > 280;
    if (o->right ? b < 256 + 128 : b > -128) return;
    o->right = !o->right; o->vx = 0; o->vy = 0; o->phase = DRG_PASS; o->aux = in_turn(rnd(o) & 1, !(rnd(o) & 1), 3);
}

/* ---- The stone head (Jewel Man's mini-boss, 1:$80019A58, $8001A188): shakes nine rocks out of the ceiling, drops, rolls at
 * Mega Man, climbs the wall and moves on inside the ceiling; pebbles show where. The far shutter opens once it is gone.
 * aux: rocks to come / the first frame of the climb; vx also the place it goes to */
enum { ST_INIT, ST_SHAKE, ST_RAIN, ST_DROP, ST_REST, ST_ROLL, ST_CLIMB, ST_TURN, ST_MOVE, ST_STAY, ST_ROCK = 0x80, ST_GRIT = 0x90 };
enum { STC_A = 5, STC_B };                                    /* stage RAM: the columns the rain had (0 is the shutters') */
static int st_turn(const Obj *o) { static const uint8_t l[4] = {3, 4, 5, 6}, r[4] = {3, 6, 5, 4}; return (o->right ? r : l)[R(0xF3) >> 3 & 3]; }
static void ai_stone(Obj *o)
{
    const int L = CAM_X & ~255, up = 32;
    int t = ++o->timer;
    if (o->phase >= 0x80) {
        int rock = o->phase == ST_ROCK;
        if (rock) shot_box(o, 4, 28, 28); else harmless(o);
        en_hold(o, rock ? 0 : 7 + (t - 1) / 7 % 3);
        o->y += o->vy; o->vy = step_to(o->vy, 0x20, 0x600);
        if (rock ? px(o->y) > 244 || en_count(o->stage, T_STONE) == 0 : t >= 21) o->fate = 2;
        if (rock) {
            int live = 0;
            for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) live |= en_slot_kind(s) == T_STONE && R(O_PHASE + s) < 0x80;
            if (!live) o->fate = 2;
        }
        return;
    }
    uint8_t *m = sram();
    if (o->phase == ST_INIT) { o->hp = 15; o->y = up * 256; o->x = (L + 32 * (rnd(o) % 7 + 1)) * 256; o->phase = ST_SHAKE; o->timer = t = 0; }
    box(o, 1, 4, 32, 32);
    if (en_take_hits(o) == 2) { W(SHAKE_Y, 0); no_input(1); o->fate = 3; const int x = px(o->x) - L; en_screw(L + (x < 40 ? 40 : x > 216 ? 216 : x), px(o->y) < 72 ? 72 : px(o->y)); return; }
    switch (o->phase) {
    case ST_SHAKE:
        o->hidden = 1; en_hold(o, 0);
        if (t == 1) SFX9(SE9_QUAKE, 0x3B);
        W(SHAKE_Y, t < 81 && (t & 2) ? 2 : 0);
        if (t >= 81) { o->phase = ST_RAIN; o->timer = 0; o->aux = 0; }
        break;
    case ST_RAIN:
        o->hidden = 1; en_hold(o, 0);
        if (t % 17 != 1) break;
        if (o->aux == 9) { o->phase = ST_DROP; o->timer = 0; o->vy = 0; break; }
        { int c, x = player_x() - L;
          if (o->aux % 3 == 0) { c = (x + 16) / 32; c = c < 1 ? 1 : c > 7 ? 7 : c; m[STC_A] = (uint8_t)c; m[STC_B] = 0; }
          else { c = (rnd(o) ^ rnd(o) >> 4) % 7 + 1; while (c == m[STC_A] || c == m[STC_B]) c = c % 7 + 1; m[STC_B] = (uint8_t)c; }
          ++o->aux; child(o, L + 32 * c, up, 0, ST_ROCK); }
        break;
    case ST_DROP:
        en_hold(o, t <= 6 ? 1 : 2);
        if (t <= 7) break;
        o->y += o->vy; o->vy += 0x40;
        if (t < 20 || !wall(o, px(o->x), px(o->y) + 14)) break;
        o->y = (((px(o->y) + 14) & ~15) - 14) * 256; o->vy = 0; o->phase = ST_REST; o->timer = 0; SFX9(SE9_QUAKE, 0x3B);
        break;
    case ST_REST:
        en_hold(o, 2);
        W(SHAKE_Y, t < 24 && (t & 2) ? 2 : 0);
        if (t <= 24 && pl_alive()) { if (t == 1) o->aux = floor_stun(); if (o->aux) no_input(t == 24); }
        if (t < 61) break;
        o->right = player_x() >= px(o->x); o->phase = ST_ROLL; o->timer = 0;
        break;
    case ST_ROLL:
        en_hold(o, st_turn(o));
        o->x += o->right ? 0x400 : -0x400;
        if (keep_in(o, 16)) { o->phase = ST_CLIMB; o->timer = 0; }
        break;
    case ST_CLIMB:
        en_hold(o, st_turn(o));
        o->y -= 0x400;
        if (px(o->y) <= up) { o->y = up * 256; o->phase = ST_TURN; o->timer = 0; }
        break;
    case ST_TURN:
        en_hold(o, t < 8 ? 3 : t < 14 ? 1 : 0);
        if (t < 14) break;
        o->aux = rnd(o) % 7 + 1; o->vx = toward(L + 32 * o->aux - px(o->x), 0x200); o->phase = ST_MOVE; o->timer = 0;
        break;
    case ST_MOVE: {
        int to = (L + 32 * o->aux) * 256, d = to - o->x, there = abs(d) <= 0x200;
        o->hidden = 1; en_hold(o, 0);
        if (there) o->x = to; else o->x += o->vx;
        if (there || t % 17 == 1) child(o, px(o->x), up + 16, 0, ST_GRIT);
        if (there) { o->phase = ST_STAY; o->timer = 0; }
        break; }
    default:
        o->hidden = 1; en_hold(o, 0);
        if (t >= 61) { o->phase = ST_SHAKE; o->timer = 0; }
    }
}
#endif

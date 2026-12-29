/* [MM7] Mega Man 7's weapons, 69 + the stage slot, by Rockman 7 FC (rm7fc.exe; the addresses are its): 69 Danger Wrap (Burst Man).
 * Pictures: Rockman 7 FC's image/, 8 x 8 px of a sheet a tile (k_wpn7_tile, tools/crossover/weapons/rm7_weapons.py). His x there + 16 is ours,
 * his y + 19 (our $04CB is his middle). Numbers and what is not as there: tools/crossover/mm7/WEAPONS.md.
 *
 * 69 Danger Wrap ($492BE3, $4C5DBC-$4C64AB; 2 units of 28; damage 2 where the buster's is 1):
 *  - B: a bubble, one at a time and not while a blast shows. 9 frames at his arm, then with a bomb in it it flies 1 px a frame (with Left or
 *    Right held 2, with Up 1/4) and rises faster and faster, up to 2.5 px. On a wall or an enemy, armour or not, it blows up.
 *  - Down + B on the ground: a mine, up to three. It drops, lies there and blows up when an enemy touches it, or after 132 frames.
 *  - The touch does 2, the blast (64 x 64, 16 frames; it hurts in 42 x 42) 2 to all in it, once. On a wall, or when its time is up, the
 *    game makes two blasts on one spot: 2 and 2.
 *  In the other games' stages the blast breaks what bombs break. */
#define WPN7_TILE_LIST
#include "mm6_weapons_ai.h"
#include "mm6_cells.h"
#include "cyc_ring.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_music7.h"
#include "mm6_rm7fc.h"
#include "mm6_weapons.h"
#include <stdio.h>
#include <stdlib.h>

/* ---- the tiles ---- */
const uint8_t *mm6_rm7_weapon_chr(void)
{
    static const char *const k_sheet[] = WPN7_SHEETS;
    static uint8_t chr[WPN7_TILES * 16];
    static int done;                                       /* 1 made, -1 a picture is missing */
    if (!mm6_rm7_ready()) return NULL;
    for (int i = 0; i < WPN7_TILES && !done; ++i) {
        const Wpn7Tile *t = &k_wpn7_tile[i];
        int w, h;
        const uint8_t *p = mm6_rm7_sheet(k_sheet[t->sheet], &w, &h);
        if (!p) { done = -1; break; }
        for (int y = t->y0; y <= t->y1; ++y)
            for (int x = t->x0; x <= t->x1; ++x) {
                const int px = t->x + x, py = t->y + y;
                if (px < 0 || py < 0 || px >= w || py >= h) continue;
                const uint8_t c = p[py * w + px];
                /* black, the light colour of a pair, the dark one (or the skin's) */
                const int v = c == 255 || c == t->out ? 0 : (c & 15) >= 13 ? 1 :
                              c == 0x20 || c == 0x28 || c == 0x2C || c == 0x30 || c == 0x32 || c == 0x3B ? 2 : 3;
                if (v & 1) chr[i * 16 + y] |= (uint8_t)(0x80 >> x);
                if (v & 2) chr[i * 16 + 8 + y] |= (uint8_t)(0x80 >> x);
            }
    }
    if (!done) done = 1;
    return done > 0 ? chr : NULL;
}

/* ---- shared (as mm6_wpn10c.c) ---- */
enum { O_INBOX = 0x056C, O_CLASS = 0x0583, O_PHASE = 0x060D, O_TIMER = 0x0624, HIS_STATE = 0x94 };
static int strike(int t, uint8_t shot)                     /* 0: shielded (a deflecting object gets the hit too) */
{
    if (t >= 8 && (R(O_CLASS + t) >> 4) == 6) { W(O_INBOX + t, shot); mm6_coop_hit(t); return 0; }
    return wpn_hit(t, shot);
}
/* ($0698: the weapon-get demo: no walls there, and the ground is where he stands) */
static int solid(int x, int y)
{
    if (R(0x0698)) return y >= R(0x04CB) + 12;
    return y >= 0 && y < 240 && wpn_solid(x, y);
}

/* ---- 69 Danger Wrap ---- */
enum { K_WRAP = MM6_WEAPONS_MM7_FIRST, POWER = 2, COST = 2 };
enum { GROW, FLY, MINE, BLAST };                           /* phase */
enum { ANIM_FULL = 3, ANIM_MINE = 5, ANIM_BLAST = 8, ANIM_PLAIN = 24, BLAST_FRAMES = 16 };
enum { W_TICK = W_MISC };                                  /* + slot - 1: the flight's speed in 1/16 px, the mine's in 1/4 */

/* the newest blast's frame as it is drawn this time, -1 none: the tile set is its (an older one is not shown then). The slots run from 1 up:
 * those before `cur` (8: all) have had their turn, their timer is one ahead of the picture. */
static int newest(int cur, int *slot)
{
    int best = -1;
    for (int s = 1; s <= 7; ++s) {
        if (!wpn_has(K_WRAP, s) || R(O_PHASE + s) != BLAST) continue;
        const int f = R(O_TIMER + s) - (s < cur);
        if (f >= 0 && f < BLAST_FRAMES && (best < 0 || f < best)) { best = f; if (slot) *slot = s; }
    }
    return best;
}
static int wrap_tiles(void) { return 1 + newest(8, NULL); }
/* what the tiles there have room for: 2 bubble and mine, 1 the mine, 0 nothing but the blast; 3 no blast: all */
static int room(int cur) { const int f = newest(cur, NULL); return f < 0 ? 3 : WPN7_WRAP_ROOM[f] - '0'; }

static int wrap_fire(int k)
{
    if (!(wpn_buttons_new() & 0x40) || wpn_energy(k) < COST - 1 || !wpn_can_shoot()) return 0;
    const int right = wpn_player_right(), pad = wpn_buttons_held(), st = wpn_foe() ? 0 : R(HIS_STATE), ground = st <= 2;
    int x, y, s;
    wpn_player_pos(&x, &y);
    x += right ? 20 : -21;
    y -= ground ? 1 : st == 4 ? 6 : 8;
    if (ground && (pad & 0x04)) {
        if (wpn_find(k, 0, MINE) > 0) {
            int n = 0;
            for (int i = 1; i <= 7; ++i) n += wpn_has(k, i) && R(O_PHASE + i) == MINE;
            if (n >= 3) return 0;
        }
        s = wpn_spawn(k, 0, x, y, 0, 0, wpn_hitbox(8, 8), 1, 7);
        if (s < 0) return 0;
        W(O_PHASE + s, MINE);
    } else {
        if (wpn_find(k, 0, GROW) > 0 || wpn_find(k, 0, FLY) > 0 || wpn_find(k, 0, BLAST) > 0) return 0;
        s = wpn_spawn(k, 0, x, y, 0, 0, wpn_hitbox(14, 14), 1, 7);
        if (s < 0) return 0;
        const int v = pad & 0x03 ? 0x200 : pad & 0x08 ? 0x40 : 0x100;
        wpn_set_speed(s, right ? v : -v, 0);
        SFX7(dwrap, 0x23);
    }
    W(W_TICK + s - 1, 0);
    wpn_use(k, COST);
    return 1;
}
/* it blows up here: `twice`: two blasts (its time was up, or a wall) */
static void blast(Shot *o, int twice)
{
    o->phase = BLAST; o->timer = 0; o->vx = o->vy = 0;
    o->aux = twice ? 2 : 1;                                /* how many are still to hit */
    o->hitbox = wpn_hitbox(42, 42);
    SFX7(blast, 0x27);
}
static int touched(Shot *o, int hw, int hh, int dy)        /* an enemy in its box: hit, and it blows up */
{
    const int t = wpn_target_box(wpx(o->x), wpx(o->y) + dy, hw, hh, 0x15, 0);
    if (t < 0) return 0;
    (void)strike(t, 0xE0 | POWER);
    blast(o, 0);
    return 1;
}
static void wrap_shot(Shot *o)
{
    o->nohit = 1; o->shot = 0; o->right = 0;               /* (the pictures are never turned) */
    if (!wpn_foe() && wpn_sel_k() != K_WRAP) { o->fate = 2; return; }
    const uint16_t tick = (uint16_t)(W_TICK + o->slot - 1);
    int x = wpx(o->x), y = wpx(o->y);
    switch (o->phase) {
    case GROW: {
        int px, py;
        wpn_player_pos(&px, &py);
        const int st = wpn_foe() ? 0 : R(HIS_STATE);
        x = px + (o->vx > 0 ? 20 : -21); y = py - (st <= 2 ? 1 : st == 4 ? 6 : 8);
        o->x = (int32_t)x << 8; o->y = (int32_t)y << 8;
        o->anim = o->timer / 3;
        if (++o->timer >= 9) { o->phase = FLY; o->timer = 0; }
        break;
    }
    case FLY:
        o->x += o->vx;
        o->y -= R(tick) * 16;
        if (R(tick) < 40) W(tick, R(tick) + 1);
        x = wpx(o->x); y = wpx(o->y);
        o->anim = ANIM_FULL + (o->timer / 10 & 1);
        o->timer = (o->timer + 1) % 20;
        if (room(o->slot) < 3) o->anim = ANIM_PLAIN;
        break;
    case MINE: {
        if (!solid(x - 3, y + 4) && !solid(x + 3, y + 4)) {
            W(tick, R(tick) < 20 ? R(tick) + 1 : 20);
            for (int d = R(tick) >> 2, i = 0; i < d; ++i) {
                if (solid(x - 3, y + 4) || solid(x + 3, y + 4)) { W(tick, 0); break; }
                o->y += 0x100; ++y;
            }
        } else W(tick, 0);
        const int t = o->timer;
        o->anim = ANIM_MINE + (t < 60 ? 0 : (t - 60) / 4 % 3);
        if (room(o->slot) < 3) o->anim = ANIM_MINE;
        if (++o->timer > 132) blast(o, 1);
        break;
    }
    default: break;
    }
    if (o->phase != BLAST) {
        if (!wpn_on_screen_x(x, 8) || y < -12 || y >= 250) { o->fate = 2; return; }   /* (gone, without a blast) */
        if (o->phase == MINE ? touched(o, 3, 4, 0) : touched(o, 7, 7, -1)) return;
        if (o->phase != MINE && (solid(x - 7, y - 8) || solid(x + 6, y - 8) || solid(x - 7, y + 6) || solid(x + 6, y + 6))) { blast(o, 1); return; }
        o->hidden = !wpn_on_screen_x(x, 0) || (o->phase == MINE ? room(o->slot) < 1 : room(o->slot) < 2);
        return;
    }
    const int f = o->timer++;
    int newest_slot = o->slot;
    if (f >= BLAST_FRAMES) { o->fate = 2; return; }
    o->anim = ANIM_BLAST + f;
    (void)newest(o->slot, &newest_slot);
    if (newest_slot != o->slot) o->hidden = 1;
    if (!wpn_foe()) mm6_crossover_crash_blast(x - 21, y - 21, x + 21, y + 21);
    if (!o->aux) return;
    int n = 0;
    for (int t = wpn_target_box(x, y, 21, 21, 0x15, 0); t >= 0; t = wpn_target_box(x, y, 21, 21, t - 1, 0)) { (void)strike(t, 0xE0 | POWER); ++n; }
    if (n) --o->aux;
}
static const WpnDef k_wrap = {wrap_fire, wrap_shot, 1, 0, 0, wrap_tiles, 0};
const WpnDef *mm6_wpn7_wrap(void) { return &k_wrap; }

/* ==== 70-76, shared ==== */
int mm6_rush_tile(int x, int y);                            /* mm6_wpn3_coil.c: 8 water */
#define PRESSED (wpn_buttons_new() & 0x40)
#define HELD (wpn_buttons_held() & 0x40)
#define TICK(o) ((uint16_t)(W_MISC + (o)->slot - 1))        /* a byte more for each shot */
/* a shot is not heard over a hit (there: not while "athit" sounds) */
#define SHOT_SOUND(name, mm6) do { if (!mm6_music7_sfx_on(SE7_athit)) SFX7(name, mm6); } while (0)
enum { O_TYPE7 = 0x03A0, O_FLAGS7 = 0x03B7, O_AUX7 = 0x03E5 };   /* (an enemy's energy, a shot's aux) */
typedef struct { int8_t l, t, r, b; } Box7;                 /* in a picture, px from its top left corner */
static int stance(void) { const int st = wpn_foe() ? 0 : R(HIS_STATE); return st <= 2 ? 0 : st == 4 ? 2 : 1; }   /* on the ground, in the air, on a ladder */
/* his place, y where a shot leaves him (there iy + 3, - 4, - 2 for a picture 32 px high); 1: he faces right */
static int arm(int *x, int *y)
{
    static const uint8_t k_up[3] = {0, 7, 5};
    wpn_player_pos(x, y);
    *y -= k_up[stance()];
    return wpn_player_right();
}
/* The lowest free slot: what a shot makes in its turn then has a later one, and its own turn in the same frame. What he fires has its first turn in
 * the next frame (the shots' turn is before his): its timer is NEW until then, and it is not drawn. left: the picture is turned */
enum { NEW = 0xFF };
static int put(int k, int x, int y, int left, int w, int h)
{
    for (int i = 1; i <= 7; ++i) {
        const int s = wpn_spawn(k, 0, x, y, left, 0, wpn_hitbox(w, h), i, i);
        if (s < 0) continue;
        W(O_TIMER + s, NEW); W(O_FLAGS7 + s, R(O_FLAGS7 + s) | 1);
        return s;
    }
    return -1;
}
static int lost(Shot *o, int k)                            /* another weapon chosen: it goes */
{
    o->nohit = 1; o->shot = 0;
    if (wpn_foe() || wpn_sel_k() == k) return 0;
    o->fate = 2;
    return 1;
}
static int away(int x, int y, int mx, int my) { return !wpn_on_screen_x(x, mx) || y < -my || y >= 240 + my; }
static int shot_x(int s) { return R(0x0486 + s) | R(0x046F + s) << 8; }          /* for the draw() functions */
static int shot_y(int s) { return R(0x04CB + s) + 256 * (int8_t)R(0x04B4 + s); }
/* Shots are in front of him there, so draw() draws them, before MM6's sprites (their objects are hidden): the picture, as the shot's turn left it in vx.
 * Where a weapon and he together have more than the console's eight sprites on a line he would be the one to go: those are drawn after him (late).
 * What he still holds goes where he is now: he has moved after the shot's turn */
enum { S_PIC = 0x06C8 };                                    /* + slot - 1 */
static void trace(int k);
static void shows(Shot *o, int pic) { o->vx = pic; o->hidden = 1; }
/* those that are drawn late change their order every frame, so that it is not always the same one that goes: the i-th slot this time */
static int turn_slot(int k, int i) { const int s = wpn_find(k, 0, -1); return s > 0 && R(W_MISC + s - 1) & 1 ? 8 - i : i; }
static int fresh(int s) { return R(O_TIMER + s) == NEW; }
static int turned(int s) { return (R(O_FLAGS7 + s) & 0x40) != 0; }

/* A boss in his safety frames ($0640), an enemy of MM5's that still shakes: a hit now would be lost. (There a shot flies through a boss
 * who blinks, and nobody else has such frames.) */
static int is_boss(int t) { return t >= 8 && R(0x0642) && (t == 8 || R(O_TYPE7 + t) == R(O_TYPE7 + 8)); }
static int spared(int t)
{
    if (t < 8) return 0;
    return (R(0x0640) && is_boss(t)) || (mm6_enemies_mm5_type(t) >= 0 && (R(O_FLAGS7 + t) & 0x0C));
}
/* the next one, from slot `from` down, in box b of a picture of w x h px round (x, y), left: it is turned; -1 none */
static int in_box(int x, int y, const Box7 *b, int w, int h, int left, int from)
{
    const int dx = (b->l + b->r - w) / 2, hw = (b->r - b->l) / 2, hh = (b->b - b->t) / 2;
    int t = from;
    while ((t = wpn_target_box(x + (left ? -dx : dx), y + (b->t + b->b - h) / 2, hw, hh, t, 0)) >= 0 && spared(t)) --t;
    return t;
}
/* QA: MM6_WPN7_TRACE=1: every hit, and each frame the energy, the charge and the shots (slot:phase.timer aux @x,y) */
static int traced(void) { static int on = -1; if (on < 0) on = getenv("MM6_WPN7_TRACE") != NULL; return on; }
static void trace(int k)
{
    if (!traced()) return;
    fprintf(stderr, "[wpn7] %u %s%d energy %d charge %d wait %d state %d:", (unsigned)cyc_ring_frame, wpn_foe() ? "foe " : "", k, wpn_energy(k), R(W_CHARGE), R(W_TIMER), R(HIS_STATE));
    for (int s = 1; s <= 7; ++s)
        if (wpn_has(k, s)) fprintf(stderr, " %d:%d.%d a%d @%d,%d", s, R(O_PHASE + s), R(O_TIMER + s), R(O_AUX7 + s), shot_x(s), shot_y(s));
    fprintf(stderr, "\n");
}
/* power n to t: it met a shield, hurt it, killed it. (What another part of the weapon did to it in this frame is added.) */
enum { BOUNCED, HURT, KILLED };
static int bite(int t, int n)
{
    const int boss = is_boss(t), hp = t < 8 ? 0 : (int8_t)R(O_AUX7 + t);
    if (t >= 8 && !boss && R(O_INBOX + t) >> 4 == 0xE) n += R(O_INBOX + t) & 15;
    if (n > 15) n = 15;
    if (traced()) fprintf(stderr, "[wpn7] %u hit slot %d type %02X class %02X hp %d power %d%s\n", (unsigned)cyc_ring_frame, t, R(O_TYPE7 + t), R(O_CLASS + t), hp, n, boss ? " boss" : "");
    if (!strike(t, (uint8_t)(0xE0 | n))) return BOUNCED;
    return t >= 8 && !boss && hp < n + (mm6_crossover_current() >= 0) ? KILLED : HURT;   /* (MM6's own die below 0) */
}
/* The colours of a charge (459BF8): his outline red for 8 frames, brighter for 8, then pink; charged, his colours change places. 0: as they are */
static void charge_colours(int k, int level)
{
    if (wpn_foe() || R(0x0698)) return;
    const uint8_t *p = k_wpn[k - 1].pal;
    uint8_t c[3] = {p[0], p[1], p[2]};
    if (level >= 1 && level <= 3) c[0] = (uint8_t)(level * 16 - 11);
    if (level == 4) { c[0] = p[2]; c[1] = p[0]; c[2] = p[1]; }
    if (level == 5) { c[1] = p[2]; c[2] = p[1]; }
    if (R(0x0371) == c[0] && R(0x0372) == c[1] && R(0x0373) == c[2]) return;
    for (int i = 0; i < 3; ++i) W(0x0371 + i, c[i]);
    W(0x46, 1);
}
enum { CHARGE_1 = 30, CHARGE_2 = 90, CHARGE_USED = 0xFF };  /* W_CHARGE: frames held */
/* one more frame of a charge: its sound and colours. A full one stays at 90-95 */
static void charge_on(int k)
{
    static const uint8_t k_full[3] = {0, 4, 5};
    int c = R(W_CHARGE) + 1;
    if (c >= CHARGE_2 + 6) c = CHARGE_2;
    W(W_CHARGE, c);
    if (c == CHARGE_1) SFX7(wcharge, 0x29);
    if (c >= CHARGE_2) SFX7(wchargeloop, 0x29);
    if (c >= CHARGE_1) charge_colours(k, c >= CHARGE_2 ? k_full[(c - CHARGE_2) / 2] : !(c & 2) ? 0 : c < 38 ? 1 : c < 46 ? 2 : 3);
}
static void charge_off(int k)
{
    if (R(W_CHARGE) >= CHARGE_1 && R(W_CHARGE) != CHARGE_USED) {
        mm6_music7_sfx_stop(SE7_wcharge); mm6_music7_sfx_stop(SE7_wchargeloop);
        charge_colours(k, 0);
    }
    W(W_CHARGE, 0);
}
/* a turn has 30 steps of 12 degrees: 256 * cosine, sine */
static int cos30(int a)
{
    static const int16_t k_cos[16] = {256, 250, 234, 207, 171, 128, 79, 27, -27, -79, -128, -171, -207, -234, -250, -256};
    a = (a % 30 + 30) % 30;
    return k_cos[a <= 15 ? a : 30 - a];
}
static int sin30(int a)
{
    static const int16_t k_sin[16] = {0, 53, 104, 150, 190, 222, 243, 255, 255, 243, 222, 190, 150, 104, 53, 0};
    a = (a % 30 + 30) % 30;
    return a <= 15 ? k_sin[a] : -k_sin[30 - a];
}
static unsigned dice(int i) { return R(0xE1) + 3u * R(0xE3) + 5u * R(0xF3) + 37u * (unsigned)i; }   /* (the game's own, only read) */

/* ---- 70 Wild Coil (TWildCoil1 4C9920-4C9D48, TWildCoil2 4C9E00-4CA390; he 492E8C-4930C2) ----
 * phase: the step of its picture list: 0 falls, 1-3 landed, it stands still, 4-6 springs up, 7 / 8 off a ceiling; BURST: gone, a ring.
 * aux: 0 the plain one, else the charged one's jump. vy: 1/4 px. TICK: a frame count (the charged one's colours). W_TIMER his pose, W_CHARGE
 * the charge (USED: the charged pair is on its way). coil_draw() draws them all: the charged ones do not fit into one tile set. */
enum { K_COIL = MM6_WEAPONS_MM7_FIRST + 1, COIL_BURST = 10 };
enum { COIL_LOW = 4, COIL_HIGH = 7, COIL_RING = 10, COIL_DISC = 13, COIL_LOW3 = 15 };   /* pictures (rm7_weapons.py) */
enum { COIL_SET_RING = 1, COIL_SET_PAIR = 3, COIL_SET_ONE = 15 };                      /* tile sets */
static int coils(void)
{
    int n = 0;
    for (int s = 1; s <= 7; ++s) n += wpn_has(K_COIL, s) && R(O_PHASE + s) < COIL_BURST;
    return n;
}
static void coil_pair(int k, int jump)
{
    static const int8_t k_dx[3][2][2] = {{{15, -18}, {18, -15}}, {{17, -16}, {16, -17}}, {{16, -15}, {15, -16}}}, k_dy[3] = {0, -7, -6};
    const int st = stance(), right = wpn_player_right();
    int x, y;
    wpn_player_pos(&x, &y);
    for (int i = 0; i < 2; ++i) {
        const int s = put(k, x + k_dx[st][right][i], y + k_dy[st], 0, 9, 13);
        if (s < 0) break;
        wpn_set_speed(s, i ? -0x200 : 0x200, 0);
        W(O_AUX7 + s, jump); W(W_MISC + s - 1, 0);
    }
    wpn_use(k, jump ? 2 : 1);
    SHOT_SOUND(wildcoil, 0x23);
}
static int coil_fire(int k)
{
    const int c = R(W_CHARGE), pad = wpn_buttons_held();
    if (R(W_TIMER)) {                                      /* 18 frames of pose; the coils come in the 12th */
        W(W_TIMER, R(W_TIMER) - 1);
        if (R(W_TIMER) == 6) { coil_pair(k, c != CHARGE_USED ? 0 : pad & 8 ? 30 : pad & 4 ? 8 : 24); W(W_CHARGE, 0); }
        return 0;
    }
    if (PRESSED && coils() <= 2 && wpn_energy(k) >= 0 && wpn_can_shoot()) { charge_off(k); W(W_TIMER, 18); return 1; }
    if (c && !HELD) {
        charge_off(k);
        if (c < CHARGE_2 || wpn_energy(k) < 1 || !wpn_can_shoot()) return 0;
        W(W_CHARGE, CHARGE_USED); W(W_TIMER, 18);
        return 1;
    }
    if (HELD && wpn_energy(k) >= 1) charge_on(k);
    return 0;
}
static void coil_shot(Shot *o)
{
    static const uint8_t k_ticks[9] = {0, 2, 2, 2, 2, 2, 0, 2, 2};
    static const Box7 k_box = {3, 16, 12, 29};
    if (lost(o, K_COIL)) return;
    o->right = 0; o->hidden = 1;
    W(TICK(o), (R(TICK(o)) + 1) % 20);
    o->timer = (o->timer + 1) & 0xFF;
    if (o->phase == COIL_BURST) { if (o->timer >= 12) o->fate = 2; return; }
    if (o->timer >= k_ticks[o->phase]) { if (k_ticks[o->phase]) o->phase = (o->phase + 1) % 9; o->timer = 0; }
    int x = wpx(o->x), y = wpx(o->y);                      /* 8, 24 in its picture of 16 x 32 */
    if (o->phase == 0 || (o->phase >= 4 && o->phase <= 6)) {
        o->x += o->vx; x = wpx(o->x);
        const int side = o->vx > 0 ? 5 : -5;
        if (solid(x + side, y - 9) || solid(x + side, y + 4)) { SFX7(explosion, 0x27); o->phase = COIL_BURST; o->timer = 0; return; }
        o->y += o->vy * 64; y = wpx(o->y);
        if (o->vy < 28) ++o->vy;
    }
    if (o->phase == 0 || o->phase == 6) {
        const int floor = solid(x - 3, y + 5) || solid(x + 3, y + 5), head = solid(x - 3, y - 10) || solid(x + 3, y - 10);
        if (floor || head) {
            o->phase = o->phase ? 1 : 4; o->timer = 0;
            for (int i = 0; i < 16; ++i) {                 /* onto the floor, or under the ceiling */
                const int at = floor ? y + 4 : y - 10;
                if (!solid(x - 3, at) && !solid(x + 3, at)) break;
                y += floor ? -1 : 1;
            }
            o->y = y * 256;
            if (floor) o->vy = o->aux ? -o->aux : -16; else { o->phase = 7; o->vy = -o->vy; }
            if (o->aux) SFX7(coil2, 0x27); else SFX7(coil1, 0x27);
        }
    }
    if (!wpn_on_screen_x(x, 8) || y >= 264 || y < -200) { o->fate = 2; return; }
    const int t = in_box(x, y - 8, &k_box, 16, 32, 0, 0x15);
    if (t < 0) return;
    if (bite(t, o->aux ? 3 : 2) != BOUNCED) { o->fate = 2; return; }
    SFX7(atreflect, 0x27); o->phase = COIL_BURST; o->timer = 0;
}
/* What the coils show now: the tile set, and each slot's picture (-1: none). A set has room for the plain ones, or for two of the charged ones'
 * four pictures in one of their colours; when more is out they take turns, frame by frame. */
static int coil_view(int8_t pic[8])
{
    static const uint8_t k_cell[9] = {0, 2, 1, 0, 1, 2, 3, 2, 1};
    enum { PLAIN = 0xFF, TAKEN = 0xFE };
    uint8_t look[7], one[8], two[8];                       /* the charged ones' looks (colour * 4 + cell); the turns */
    int n = 0, plain = 0, burst = -1, tick = 0, turns = 0;
    for (int s = 1; s <= 7; ++s) {
        pic[s] = -1;
        if (!wpn_has(K_COIL, s) || fresh(s)) continue;
        tick = R(W_MISC + s - 1);
        if (R(O_PHASE + s) == COIL_BURST) { if (burst < 0 || R(O_TIMER + s) < burst) burst = R(O_TIMER + s); continue; }
        if (!R(O_AUX7 + s)) { plain = 1; continue; }
        const int l = tick / 10 * 4 + k_cell[R(O_PHASE + s) % 9];
        int i = 0;
        while (i < n && look[i] != l) ++i;
        if (i == n) look[n++] = (uint8_t)l;
    }
    if (plain || !n) { one[0] = two[0] = PLAIN; turns = 1; }
    for (int i = 0; i < n; ++i) {
        if (look[i] == TAKEN) continue;
        one[turns] = two[turns] = look[i];
        for (int j = i + 1; j < n; ++j)
            if (look[j] != TAKEN && look[j] >> 2 == look[i] >> 2) { two[turns] = look[j]; look[j] = TAKEN; break; }
        ++turns;
    }
    const int turn = tick % turns, bright = one[turn] != PLAIN, colour = one[turn] >> 2;
    int a = one[turn] & 3, b = two[turn] & 3;
    if (a > b) { const int c = a; a = b; b = c; }
    for (int s = 1; s <= 7; ++s) {
        if (!wpn_has(K_COIL, s) || fresh(s)) continue;
        const int ph = R(O_PHASE + s), f = R(O_TIMER + s) / 4, c = k_cell[ph % 9];
        if (ph == COIL_BURST) {                            /* (no room for it beside two of the charged ones) */
            if (bright ? a == b : !f == (burst < 4)) pic[s] = (int8_t)(bright || !f ? COIL_RING + f : COIL_DISC + f - 1);
        } else if (!R(O_AUX7 + s)) {
            if (!bright) pic[s] = (int8_t)c;
        } else if (bright && R(W_MISC + s - 1) / 10 == colour && (c == a || c == b))
            pic[s] = (int8_t)(a == b && c == 3 ? COIL_LOW3 : c == a ? COIL_LOW + c : COIL_HIGH + c - 1);
    }
    if (!bright) return burst < 0 ? 0 : burst < 4 ? COIL_SET_RING : COIL_SET_RING + 1;
    return a == b ? COIL_SET_ONE + 4 * colour + a : COIL_SET_PAIR + 6 * colour + (a == 0 ? b - 1 : a + b);
}
static int coil_tiles(void) { int8_t pic[8]; return coil_view(pic); }
static void coil_draw(void)
{
    int8_t pic[8];
    (void)coil_view(pic);
    trace(K_COIL);
    for (int i = 1; i <= 7; ++i) {
        const int s = turn_slot(K_COIL, i);
        if (!wpn_has(K_COIL, s) || pic[s] < 0) continue;
        const int ring = R(O_PHASE + s) == COIL_BURST ? 8 : 0;   /* (TSingleThiun's picture starts at the coil's corner) */
        wpn_draw_frame(K_COIL, 0, pic[s], shot_x(s) + ring, shot_y(s) - ring, 0);
    }
}
static const WpnDef k_coil = {coil_fire, coil_shot, 1, 0, 0, coil_tiles, 0, coil_draw};
const WpnDef *mm6_wpn7_coil(void) { return &k_coil; }

/* ---- 71 Freeze Cracker (TRFCracker 4C6558-4C6849, TRFMini 4C685C; he 493760) ----
 * phase: FORM 9 frames at his arm, FLYING 4 px a frame, SPLIT a splinter (through walls). aux: 1 up, 2 down. right: turned, it goes left.
 * One and a half (there 15, the buster's hit 10), both: each enemy gets 1 and 2 by turns, a bit each in W_MISC + 5 and 6. */
enum { K_CRACKER = MM6_WEAPONS_MM7_FIRST + 2, W_HALF = W_MISC + 5 };
enum { FORM, FLYING, SPLIT };
static int cracker_fire(int k)
{
    if (!PRESSED || wpn_energy(k) < 0 || !wpn_can_shoot() || wpn_count(k, -1)) return 0;
    int x, y;
    const int right = arm(&x, &y), pad = wpn_buttons_held(), s = put(k, x + (right ? 24 : -23), y, !right, 12, 12);
    if (s < 0) return 0;
    W(O_AUX7 + s, pad & 8 ? 1 : pad & 4 ? 2 : 0);
    wpn_use(k, 1);
    SHOT_SOUND(wfcracker, 0x23);
    return 1;
}
static int cracker_bite(int t, int whole)                  /* (MM7's bosses tell the two apart: mm6_weak.c) */
{
    if (t < 8 || is_boss(t)) return bite(t, whole ? 2 : 1);
    const uint16_t half = (uint16_t)(W_HALF + (t >= 16));
    const uint8_t bit = (uint8_t)(1 << (t & 7));
    const int r = bite(t, R(half) & bit ? 2 : 1);
    if (r != BOUNCED) W(half, r == KILLED ? R(half) & ~bit : R(half) ^ bit);
    return r;
}
static void cracker_shot(Shot *o)
{
    static const Box7 k_whole = {10, 9, 22, 21}, k_bit = {12, 12, 20, 20};
    static const int16_t k_way[6][2] = {{887, 512}, {0, 1024}, {-887, 512}, {-887, -512}, {0, -1024}, {887, -512}};   /* 30, 90 ... 330 degrees */
    if (lost(o, K_CRACKER)) return;
    if (o->phase == FORM) {
        o->timer = (o->timer + 1) & 0xFF;
        if (o->timer >= 9) {
            o->phase = FLYING;
            o->vx = (o->aux ? 724 : 1024) * (o->right ? -1 : 1); o->vy = o->aux == 1 ? -724 : o->aux ? 724 : 0;
        } else {
            int x, y;
            (void)arm(&x, &y);
            o->x = (x + (o->right ? -23 : 24)) * 256; o->y = y * 256;
        }
    }
    o->hidden = 1;
    if (o->phase != FORM) { o->x += o->vx; o->y += o->vy; }
    if (o->phase == SPLIT) o->timer = 0;                   /* (no longer NEW) */
    const int x = wpx(o->x), y = wpx(o->y), whole = o->phase != SPLIT;
    if (away(x, y, 16, 16)) { o->fate = 2; return; }
    const int t = in_box(x, y, whole ? &k_whole : &k_bit, 32, 32, 0, 0x15);
    if (t >= 0) {
        if (cracker_bite(t, whole) == BOUNCED) SFX7(atreflect, 0x27);
        o->fate = 2;
        return;
    }
    if (!whole || !(solid(x - 6, y - 7) || solid(x + 6, y + 5) || solid(x - 6, y + 5) || solid(x + 6, y - 7))) return;
    SFX7(atreflect, 0x27);                                 /* on something solid: six splinters */
    for (int i = 1; i < 6; ++i) {
        const int s = put(K_CRACKER, x, y, 0, 8, 8);
        if (s < 0) break;
        W(O_PHASE + s, SPLIT);
        wpn_set_speed(s, k_way[i][0], k_way[i][1]);
    }
    o->phase = SPLIT; o->right = 0;
    o->vx = k_way[0][0]; o->vy = k_way[0][1];
}
static void cracker_draw(void)
{
    trace(K_CRACKER);
    for (int s = 1; s <= 7; ++s) {
        if (!wpn_has(K_CRACKER, s) || fresh(s)) continue;
        const int ph = R(O_PHASE + s);
        int x = shot_x(s), y = shot_y(s);
        if (ph == FORM) { (void)arm(&x, &y); x += turned(s) ? -23 : 24; }
        wpn_draw_frame(K_CRACKER, 0, ph == FORM ? R(O_TIMER + s) / 3 : ph == FLYING ? 3 : 4, x, y, turned(s));
    }
}
static const WpnDef k_cracker = {cracker_fire, cracker_shot, 1, 0, 0, 0, 0, cracker_draw};
const WpnDef *mm6_wpn7_cracker(void) { return &k_cracker; }

/* ---- 72 Slash Claw (TSlashClaw 4CA3FC-4CA76D; he 4940F8) ----
 * Five pictures of 4 frames (the last 3) before him, wherever he goes. phase: the picture; aux: it has hit in this one. */
enum { K_CLAW = MM6_WEAPONS_MM7_FIRST + 3 };
static void claw_place(int *x, int *y)
{
    static const uint8_t k_up[3] = {3, 9, 7};
    wpn_player_pos(x, y);
    *x += wpn_player_right() ? 12 : -12; *y -= k_up[stance()];
}
static int claw_fire(int k)
{
    if (!PRESSED || wpn_energy(k) < 0 || !wpn_can_shoot() || wpn_count(k, -1)) return 0;
    int x, y;
    claw_place(&x, &y);
    if (put(k, x, y, !wpn_player_right(), 32, 16) < 0) return 0;
    wpn_use(k, 1);
    SFX7(wclaw, 0x23);
    return 1;
}
static void claw_shot(Shot *o)
{
    static const Box7 k_box[5] = {{-4, 12, 19, 26}, {0, 13, 35, 28}, {6, 8, 42, 29}, {27, 7, 50, 29}, {36, 7, 51, 25}};
    int x, y;
    if (lost(o, K_CLAW)) return;
    o->timer = (o->timer + 1) & 0xFF;
    if (o->timer >= 4) { ++o->phase; o->timer = 0; o->aux = 0; }
    if (o->phase > 4 || (o->phase == 4 && o->timer >= 3)) { o->fate = 2; return; }
    claw_place(&x, &y);
    o->x = x * 256; o->y = y * 256; o->right = !wpn_player_right();
    o->hidden = 1;
    if (o->aux) return;
    const int t = in_box(x, y, &k_box[o->phase], 48, 32, o->right, 0x15);
    if (t < 0) return;
    if (bite(t, 2) == BOUNCED) SFX7(atreflect, 0x27);
    o->aux = 1;
}
static int claw_tiles(void) { const int s = wpn_find(K_CLAW, 0, -1); return s > 0 ? R(O_PHASE + s) : 0; }
static void claw_draw(void)
{
    const int s = wpn_find(K_CLAW, 0, -1);
    int x, y;
    trace(K_CLAW);
    if (s < 0 || fresh(s)) return;
    claw_place(&x, &y);
    wpn_draw_frame(K_CLAW, 0, R(O_PHASE + s), x, y, !wpn_player_right());
}
static const WpnDef k_claw = {claw_fire, claw_shot, 1, 0, claw_draw, claw_tiles, 0};
const WpnDef *mm6_wpn7_claw(void) { return &k_claw; }

/* ---- 73 Thunder Bolt (TThunderStrike 4C69A0-4C6E87, TMiniStrike 4C6D4C-4C701F; he 493858) ----
 * phase: CAST 8 frames at his hand, BOLT 4 px a frame through everything, HALF: where it hit, two go straight up and down; RING: a half met a
 * shield. aux of a half: it has hit. TICK: frames, for the two colours. */
enum { K_BOLT = MM6_WEAPONS_MM7_FIRST + 4 };
enum { CAST, BOLT, HALF, RING };
enum { BOLT_WHITE = 8, BOLT_RING = 16, BOLT_SET_HALF = 4 };
static int bolt_fire(int k)
{
    if (!PRESSED || wpn_energy(k) < 0 || !wpn_can_shoot() || wpn_count(k, -1)) return 0;
    int x, y;
    const int right = arm(&x, &y), s = put(k, x + (right ? 9 : -9), y, !right, 18, 18);
    if (s < 0) return 0;
    W(W_MISC + s - 1, 23);
    wpn_use(k, 1);
    SHOT_SOUND(wtstrike, 0x23);
    return 1;
}
static void bolt_shot(Shot *o)
{
    static const Box7 k_box = {22, 6, 40, 24};
    if (lost(o, K_BOLT)) return;
    const int tick = (R(TICK(o)) + 1) % 24;
    W(TICK(o), tick);
    o->timer = (o->timer + 1) & 0xFF;
    int pic;
    if (o->phase == RING) { shows(o, BOLT_RING + o->timer / 4); if (o->timer >= 12) o->fate = 2; return; }
    if (o->phase == CAST && o->timer >= 8) { o->phase = BOLT; o->timer = 0; }
    if (o->phase == CAST) {
        int x, y;
        (void)arm(&x, &y);
        o->x = (x + (o->right ? -9 : 9)) * 256; o->y = y * 256;
        pic = o->timer / 2;
    } else if (o->phase == BOLT) {
        o->x += o->right ? -0x400 : 0x400;
        o->timer %= 8; pic = 6 + o->timer / 4;
    } else {
        o->y += o->vy;
        o->timer %= 4; pic = 4 + o->timer / 2;
    }
    shows(o, pic + ((o->phase == HALF ? tick % 8 >= 4 : tick % 6 >= 3) ? BOLT_WHITE : 0));
    const int x = wpx(o->x), y = wpx(o->y);
    if (away(x, y, 24, 16)) { o->fate = 2; return; }
    const int t = o->aux ? -1 : in_box(x, y, &k_box, 48, 32, o->right, 0x15);
    if (t < 0) return;
    if (bite(t, o->phase == HALF ? 1 : 3) == BOUNCED) {
        SFX7(atreflect, 0x27);
        o->phase = RING; o->timer = 0; shows(o, BOLT_RING); o->right = 0; o->x -= 8 * 256;
        return;
    }
    if (o->phase == HALF) { o->aux = 1; return; }
    SFX7(wthunder, 0x27);
    const int s = put(K_BOLT, x, y, o->right, 18, 18);
    if (s > 0) { wpn_set_speed(s, 0, 0x400); W(O_PHASE + s, HALF); W(W_MISC + s - 1, 23); }
    o->phase = HALF; o->timer = 0; o->vy = -0x400; shows(o, BOLT_SET_HALF);
    W(TICK(o), 0);
}
static int bolt_tiles(void)
{
    int s;
    if ((s = wpn_find(K_BOLT, 0, CAST)) > 0) return R(O_TIMER + s) / 2 & 3;
    if ((s = wpn_find(K_BOLT, 0, BOLT)) > 0) return 6 + R(O_TIMER + s) / 4;
    if ((s = wpn_find(K_BOLT, 0, HALF)) > 0) return BOLT_SET_HALF + R(O_TIMER + s) / 2;
    return BOLT_SET_HALF;
}
static void bolt_draw(void)
{
    trace(K_BOLT);
    for (int s = 1; s <= 7; ++s) {
        if (!wpn_has(K_BOLT, s) || fresh(s)) continue;
        int x = shot_x(s), y = shot_y(s);
        if (R(O_PHASE + s) == CAST) { (void)arm(&x, &y); x += turned(s) ? -9 : 9; }
        wpn_draw_frame(K_BOLT, 0, R(S_PIC + s - 1), x, y, turned(s));
    }
}
static const WpnDef k_bolt = {bolt_fire, bolt_shot, 1, 0, 0, bolt_tiles, 0, bolt_draw};
const WpnDef *mm6_wpn7_bolt(void) { return &k_bolt; }

/* ---- 74 Junk Shield (TJunkShield 4C7020-4C7709, TJunkEffect 4C770C; he 493940, 4939A4) ----
 * Three pieces round him, 24 px off, 12 degrees a frame; each may hit six times. phase: GATHER 40 frames (the scrap flies in, but it hits already),
 * ROUND, OUT (B again: straight on, 3 px a frame), SCRAPS (used up). aux: hits left; TICK: the angle, 12 degrees each; vx, vy: the picture of its big
 * part and of the one behind it (SCRAPS: vx is chance). W_CHARGE: which parts there are this time, a tile set has not room for all. junk_draw() draws it. */
enum { K_JUNK = MM6_WEAPONS_MM7_FIRST + 5 };
enum { GATHER, ROUND, OUT, SCRAPS };
enum { JUNK_HITS = 6, JUNK_FAR = 24, JUNK_STAR = 11 };
static int junk_fire(int k)
{
    static const uint8_t k_big[4][3] = {{0, 2, 3}, {1, 2, 3}, {0, 4, 4}, {2, 3, 2}}, k_back[4][5] = {{8, 9, 10, 8, 9}, {9, 10, 8, 9, 10}, {5, 8, 9, 10, 5}, {6, 7, 8, 9, 10}};
    if (!PRESSED) return 0;
    int n = 0, out = 0;
    for (int s = 1; s <= 7; ++s) {
        if (!wpn_has(k, s) || R(O_PHASE + s) == SCRAPS) continue;
        ++n;
        if (R(O_PHASE + s) == ROUND) { W(O_PHASE + s, OUT); out = 1; }
    }
    if (out) SFX7(wthunder, 0x23);
    if (n || wpn_energy(k) < 2 || !wpn_can_shoot()) return 0;
    const int set = dice(0) >> 2 & 3;
    int x, y;
    wpn_player_pos(&x, &y);
    for (int i = 1; i <= 3; ++i) {
        const int s = put(k, x + JUNK_FAR * cos30(10 * i) / 256, y + 1 + JUNK_FAR * sin30(10 * i) / 256, 0, 19, 19);
        if (s < 0) break;
        wpn_set_speed(s, k_big[set][dice(i) % 3], k_back[set][dice(i + 3) % 5]);
        W(O_TIMER + s, 41); W(O_AUX7 + s, JUNK_HITS); W(W_MISC + s - 1, 10 * i);
        ++n;
    }
    if (!n) return 0;
    W(W_CHARGE, set);
    wpn_use(k, 3);
    return 1;
}
static void junk_scraps(Shot *o)
{
    wpn_explosion_at(K_JUNK, wpx(o->x), wpx(o->y));
    o->phase = SCRAPS; o->timer = 0; o->vx = (int16_t)(dice(o->slot) * 257u);
}
static void junk_shot(Shot *o)
{
    static const Box7 k_box = {-2, -2, 17, 17};
    if (lost(o, K_JUNK)) return;
    o->right = 0; o->hidden = 1;
    if (o->phase == SCRAPS) { if (++o->timer >= 60) o->fate = 2; return; }
    if (o->phase == GATHER && --o->timer <= 0) o->phase = ROUND;
    if (o->phase == OUT) {
        o->x += 3 * cos30(R(TICK(o))); o->y += 3 * sin30(R(TICK(o)));
        if (o->aux <= 0 || away(wpx(o->x), wpx(o->y), 24, 24)) { o->fate = 2; return; }
    } else {
        int x, y;
        if (o->aux <= 0) { junk_scraps(o); return; }
        const int a = (R(TICK(o)) + 1) % 30;
        W(TICK(o), a);
        wpn_player_pos(&x, &y);
        o->x = x * 256 + JUNK_FAR * cos30(a); o->y = (y + 1) * 256 + JUNK_FAR * sin30(a);
    }
    const int x = wpx(o->x), y = wpx(o->y);
    for (int t = in_box(x, y, &k_box, 16, 16, 0, 0x15); t >= 0 && o->aux > 0; t = in_box(x, y, &k_box, 16, 16, 0, t - 1)) {
        if (bite(t, 1) == BOUNCED) { SFX7(atreflect, 0x27); junk_scraps(o); return; }
        --o->aux;
    }
}
static void junk_part(int pic, int x, int y, int far256, int a) { wpn_draw_frame(K_JUNK, 0, pic, x + far256 * cos30(a) / 65536, y + far256 * sin30(a) / 65536, 0); }
static void junk_draw(void)
{
    trace(K_JUNK);
    int px, py;
    wpn_player_pos(&px, &py);
    ++py;
    for (int n = 1; n <= 7; ++n) {
        const int s = turn_slot(K_JUNK, n);
        if (!wpn_has(K_JUNK, s)) continue;
        const int ph = R(O_PHASE + s), t = R(O_TIMER + s), a = R(W_MISC + s - 1), big = R(S_PIC + s - 1), back = R(0x06D6 + s - 1), x = shot_x(s), y = shot_y(s);
        if (ph == SCRAPS) {                                /* two bits, thrown up, that fall: y + v/4 a frame, v from -5 or less */
            for (int i = 0; i < 2; ++i) {
                const unsigned c = (big | (unsigned)R(0x06CF + s - 1) << 8) >> (5 * i);
                const int v = -5 - (int)(c >> 3) % 5;
                wpn_draw_frame(K_JUNK, 0, 8 + (int)(c >> 1) % 3, x - 16 + (int)(c & 31), y - 16 + (int)(c >> 2 & 31) + (v * t + t * (t - 1) / 2) / 4, 0);
            }
            continue;
        }
        const int far256 = JUNK_FAR * 256 + (ph == GATHER ? t * 666 : 0);   /* (2.6 px for each frame that is left) */
        if (ph == GATHER) junk_part(JUNK_STAR, px, py, JUNK_FAR * 256, a);
        if (ph == OUT) { wpn_draw_frame(K_JUNK, 0, big, x, y, 0); junk_part(back, x, y, -JUNK_FAR * 256, a); }
        else { junk_part(big, px, py, far256, a); junk_part(back, px, py, far256, a - 5); }
    }
}
static int junk_tiles(void) { return R(W_CHARGE) & 3; }
static const WpnDef k_junk = {junk_fire, junk_shot, 1, 0, 0, junk_tiles, 0, junk_draw};
const WpnDef *mm6_wpn7_junk(void) { return &k_junk; }

/* ---- 75 Scorch Wheel (the game's Burning Wheel: TBurningWheel 4C7938-4C7FA3, TBurningEffect 4C8078; he 493A1C, 493AE8) ----
 * phase: SIT on him, 90 frames or until B is let go (30 at least); ROLL 3.5 px a frame along the ground; SPARKS (it broke on a wall or a shield),
 * FLAME (behind it), BUBBLES (water puts it out). aux: its picture, TICK: that one's frames. right: turned, it goes left. */
enum { K_WHEEL = MM6_WEAPONS_MM7_FIRST + 6 };
enum { SIT, ROLL, SPARKS, FLAME, BUBBLES };
enum { PIC_SPARK = 12, PIC_FLAME = 16, PIC_BUBBLE = 21 };
static int wheel_fire(int k)
{
    int s = wpn_find(k, 0, SIT);
    if (s > 0) {
        if (!HELD && R(O_TIMER + s) >= 30 && R(O_TIMER + s) < 89) W(O_TIMER + s, 89);
        return 0;
    }
    if (!PRESSED || wpn_energy(k) < 1 || !wpn_can_shoot() || wpn_find(k, 0, ROLL) > 0) return 0;
    int x, y;
    wpn_player_pos(&x, &y);
    s = put(k, x, y - 3, !wpn_player_right(), 28, 28);
    if (s < 0) return 0;
    W(W_MISC + s - 1, 0xFF);
    wpn_use(k, 2);
    SHOT_SOUND(bwheel, 0x23);
    return 1;
}
static void wheel_ends(Shot *o, int phase) { o->phase = phase; o->timer = 0; o->right = 0; o->hidden = 1; o->vx = (int16_t)(dice(o->slot) * 257u); }
static void wheel_shot(Shot *o)
{
    static const Box7 k_box = {2, 2, 29, 29};
    if (lost(o, K_WHEEL)) return;
    o->timer = (o->timer + 1) & 0xFF;
    if (o->phase == FLAME) { shows(o, PIC_FLAME + o->timer / 3); if (o->timer >= 15) o->fate = 2; return; }
    if (o->phase >= SPARKS) { o->hidden = 1; if (o->timer >= (o->phase == SPARKS ? 60 : 120)) o->fate = 2; return; }   /* (wheel_draw) */
    int x, y, tick = (R(TICK(o)) + (o->phase == ROLL ? 2 : 1)) & 0xFF;
    if (tick >= (o->aux < 6 ? 3 : 6)) { tick = 0; o->aux = o->aux >= 11 ? 6 : o->aux + 1; }
    W(TICK(o), tick);
    shows(o, o->aux);
    if (o->phase == SIT) {
        wpn_player_pos(&x, &y);
        y -= 3;
        o->x = x * 256; o->y = y * 256; o->right = !wpn_player_right();
        if (o->timer >= 90) { o->phase = ROLL; o->vy = 0; }
    } else {
        o->x += o->right ? -0x380 : 0x380;
        x = wpx(o->x); y = wpx(o->y);
        if (solid(x, y - 8) || solid(x, y + 8)) { wheel_ends(o, SPARKS); return; }
        o->y += o->vy * 64;
        if (o->vy < 28) ++o->vy;
        y = wpx(o->y);
        if (solid(x, y + 12)) {
            for (int i = 0; i < 12 && solid(x, y + 11); ++i) --y;
            o->y = y * 256; o->vy = 0;
            if ((x & 15) < 3) {
                const int s = put(K_WHEEL, x, y + 8, o->right, 8, 8);
                if (s > 0) W(O_PHASE + s, FLAME);
            }
        }
    }
    if (!R(0x0698) && mm6_rush_tile(x, y) == 8) { wheel_ends(o, BUBBLES); return; }
    if (away(x, y, 16, 16)) { o->fate = 2; return; }
    if (!wpn_foe() && !R(0x0698)) mm6_cells_melt(x - 13, y - 13, x + 13, y + 13);
    for (int t = in_box(x, y, &k_box, 32, 32, o->right, 0x15); t >= 0; t = in_box(x, y, &k_box, 32, 32, o->right, t - 1)) {
        const int r = bite(t, 4);
        if (r == KILLED) continue;                         /* it goes on through what it kills */
        if (r == BOUNCED) { SFX7(atreflect, 0x27); wheel_ends(o, SPARKS); } else o->fate = 2;
        return;
    }
}
static void wheel_draw(void)
{
    trace(K_WHEEL);
    for (int s = 1; s <= 7; ++s) {
        if (!wpn_has(K_WHEEL, s) || fresh(s)) continue;
        if (R(O_PHASE + s) < SPARKS || R(O_PHASE + s) == FLAME) {
            int wx = shot_x(s), wy = shot_y(s), left = turned(s);
            if (R(O_PHASE + s) == SIT) { wpn_player_pos(&wx, &wy); wy -= 3; left = !wpn_player_right(); }
            wpn_draw_frame(K_WHEEL, 0, R(S_PIC + s - 1), wx, wy, left);
            continue;
        }
        const int t = R(O_TIMER + s), x = shot_x(s), y = shot_y(s), sparks = R(O_PHASE + s) == SPARKS;
        const unsigned c = R(S_PIC + s - 1) | (unsigned)R(0x06CF + s - 1) << 8;
        if (sparks && t % 6 >= 3) continue;
        for (int i = 0; i < (sparks ? 4 : 3); ++i) {
            const unsigned d = c >> (2 * i);
            if (sparks) {                                  /* two go left, two right, and fall: v/4 a frame, v up to 20 */
                const int fall = t <= 21 ? t * (t - 1) / 8 : 52 + 5 * (t - 21);
                wpn_draw_frame(K_WHEEL, 0, PIC_SPARK + i, x - 16 + (int)(d & 15) + (i < 2 ? -t : t), y - 16 + (int)(d >> 3 & 15) + fall, 0);
            } else {                                       /* TAwa: up 1.5 px a frame, 1.5 px to and fro, while there is water */
                const int bx = x - 20 + (int)(d & 31) + (t % 10 < 5 ? t % 10 : 10 - t % 10) * 3 / 10, by = y + 4 + (int)(d >> 3 & 7) - t * 3 / 2;
                if (mm6_rush_tile(bx, by) == 8) wpn_draw_frame(K_WHEEL, 0, PIC_BUBBLE, bx, by, 0);
            }
        }
    }
}
static const WpnDef k_wheel = {wheel_fire, wheel_shot, 1, 0, wheel_draw, 0, 0};
const WpnDef *mm6_wpn7_wheel(void) { return &k_wheel; }

/* ---- 76 Noise Crush (the game's Crush Noise: TCrashNoise1 4C8F5C-4C9585, TCrashNoise2 4C9588-4C9909; he 493B2C, 493C10, 49311C) ----
 * phase: its picture's step; it grows in place, then goes 3 px a frame. The small one comes back from walls, seven times: it turns (steps 7, 8, then on
 * from 2). When it meets him he takes it in, and the next one is the big one, 4 where the small one is 2, and free.
 * aux: how often it has turned, or BIG. vx: which way (right: turned, it goes left); vy: x where it turned last. TICK: TURNS, QUICK (it grows a step a
 * frame) and a frame count. W_CHARGE: 30 on: he has taken one in. noise_draw() draws them: the big one leaves little room for the small one. */
enum { K_NOISE = MM6_WEAPONS_MM7_FIRST + 7 };
enum { BIG = 0x80, TURNS = 0x80, QUICK = 0x40 };
enum { PIC_BESIDE = 6, PIC_BIG = 8, PIC_BESIDE2 = 15 };    /* the small one's pictures 4 and 5 beside a big one that grows; the big one's; beside a grown one */
static int noises(void)
{
    int n = 0;
    for (int s = 1; s <= 7; ++s) n += wpn_has(K_NOISE, s);
    return n;
}
static int noise_fire(int k)
{
    int fired = 0;
    if (PRESSED && noises() < 2) {
        const int big = R(W_CHARGE) >= CHARGE_1;
        if ((big || (!R(W_CHARGE) && wpn_energy(k) >= 0)) && wpn_can_shoot()) {
            int x, y;
            const int right = arm(&x, &y), d = big ? 39 : 29, s = put(k, x + (right ? d : -d), y, !right, big ? 32 : 24, big ? 24 : 12);
            if (s > 0) {
                W(W_MISC + s - 1, 0); W(O_AUX7 + s, big ? BIG : 0);
                wpn_set_speed(s, right ? 0x300 : -0x300, -128);
                if (big) SHOT_SOUND(wcn2, 0x23);
                else { wpn_use(k, 1); SHOT_SOUND(wcn1, 0x23); }
                fired = 1;
            }
        }
        charge_off(k);
    }
    if (R(W_CHARGE) >= CHARGE_1) charge_on(k);
    return fired;
}
static void noise_shot(Shot *o)
{
    static const Box7 k_small[6] = {{3, 5, 6, 10}, {3, 3, 13, 12}, {3, 1, 21, 14}, {3, 2, 25, 13}, {3, 1, 31, 14}, {3, 2, 31, 13}};
    static const Box7 k_big[7] = {{1, 10, 7, 20}, {1, 8, 9, 22}, {1, 8, 15, 22}, {1, 6, 23, 24}, {1, 4, 31, 26}, {1, 6, 35, 24}, {0, 4, 37, 26}};
    static const uint8_t k_small_ticks[9] = {2, 2, 2, 2, 5, 5, 0, 2, 2}, k_big_ticks[7] = {1, 1, 2, 2, 2, 5, 5};
    if (lost(o, K_NOISE)) return;
    const int big = o->aux & BIG;
    int f = R(TICK(o)), goes = 0;
    f = (f & 0xC0) | ((f & 63) + 1) % 60;
    o->hidden = 1;
    o->timer = (o->timer + 1) & 0xFF;
    if (big) {
        if (o->timer >= k_big_ticks[o->phase]) { o->timer = 0; o->phase = o->phase >= 6 ? 5 : o->phase + 1; }
        if (o->phase >= 5) o->x += o->vx;
    } else {
        if (o->timer >= ((f & QUICK) && o->phase < 4 ? 1 : k_small_ticks[o->phase])) {
            o->timer = 0;
            o->phase = o->phase == 5 ? 4 : o->phase == 8 ? 2 : o->phase + 1;
        }
        if (f & TURNS) {                                   /* it still goes on into the wall */
            o->x += o->vx;
            if (o->phase == 2) { o->vx = -o->vx; o->x += (o->vx > 0 ? 13 : -13) * 256; f = (f & 63) | QUICK; }
        } else if (o->phase >= 4) {
            const int d = o->vx > 0 ? 1 : -1;
            f &= ~QUICK;
            o->x += o->vx;
            const int x = wpx(o->x), y = wpx(o->y), wall = x + 12 * d;
            const Box7 *b = &k_small[o->phase];
            if (o->aux < 7 && (solid(wall, y - 8 + b->t) || solid(wall, y - 8 + b->b)) && abs((int16_t)(x - o->vy)) >= 16) {
                o->phase = 7; o->timer = 0; ++o->aux; o->vy = (int16_t)x;
                f |= TURNS;
            }
        }
    }
    W(TICK(o), f);
    o->right = o->vx < 0;
    const int x = wpx(o->x), y = wpx(o->y), c = o->phase == 7 ? 3 : o->phase == 8 ? 2 : o->phase;
    if (away(x, y, big ? 24 : 16, 16)) { o->fate = 2; return; }
    const Box7 *b = big ? &k_big[c] : &k_small[c];
    const int w = big ? 48 : 32, h = big ? 32 : 16;
    /* does it meet him? (There at any time, but he stands still while it grows there: here, only after its first wall, or he would run into his own) */
    if (!big && !(f & TURNS) && o->aux && !wpn_foe()) {
        const int dx = (b->l + b->r - w) / 2;
        int px, py;
        wpn_player_pos(&px, &py);
        if (abs(x + (o->right ? -dx : dx) - px) < 7 + (b->r - b->l) / 2 && abs(y - py) < 11 + (b->b - b->t) / 2) {
            W(W_CHARGE, CHARGE_1);
            SFX7(wcharge, 0x29);
            o->fate = 2;
            return;
        }
    }
    const int t = in_box(x, y, b, w, h, o->right, 0x15);
    if (t < 0) return;
    if (bite(t, big ? 4 : 2) == BOUNCED) SFX7(atreflect, 0x27);
    o->fate = 2;
}
/* the tile set, and each slot's picture (-1: none): a big one's picture has a set of its own, with the small one's two last; else they take turns */
static int noise_view(int8_t pic[8])
{
    int big[2], n = 0, small = 0, tick = 0, five = 0;
    for (int s = 1; s <= 7; ++s) {
        pic[s] = -1;
        if (!wpn_has(K_NOISE, s) || fresh(s)) continue;
        const int ph = R(O_PHASE + s);
        tick = R(W_MISC + s - 1) & 63;
        if (!(R(O_AUX7 + s) & BIG)) small |= ph != 4 && ph != 5;
        else if (n < 2 && (!n || big[0] != ph)) big[n++] = ph;
    }
    const int turn = n + small ? tick % (n + small) : 0, now = n && turn < n ? big[turn] : -1;
    for (int s = 1; s <= 7; ++s) {
        if (!wpn_has(K_NOISE, s) || fresh(s)) continue;
        const int ph = R(O_PHASE + s);
        if (R(O_AUX7 + s) & BIG) { if (ph == now) pic[s] = (int8_t)(PIC_BIG + ph); }
        else if (now < 0) pic[s] = (int8_t)(ph == 7 ? 3 : ph == 8 ? 2 : ph);
        else if (ph == 4 || ph == 5) { pic[s] = (int8_t)((now >= 5 ? PIC_BESIDE2 : PIC_BESIDE) + ph - 4); five = ph == 5; }
    }
    return now + 1 + (now >= 5 && five ? 2 : 0);
}
static int noise_tiles(void) { int8_t pic[8]; return noise_view(pic); }
static void noise_draw(void)
{
    int8_t pic[8];
    (void)noise_view(pic);
    trace(K_NOISE);
    for (int i = 1; i <= 7; ++i) {
        const int s = turn_slot(K_NOISE, i);
        if (pic[s] >= 0) wpn_draw_frame(K_NOISE, 0, pic[s], shot_x(s), shot_y(s), turned(s));
    }
}
static const WpnDef k_noise = {noise_fire, noise_shot, 1, 0, 0, noise_tiles, 0, noise_draw};
const WpnDef *mm6_wpn7_noise(void) { return &k_noise; }

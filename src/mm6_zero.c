/* [ZERO] Zero as a player (user, 2027-01-02): the Buster as Mega Man has it, charge and all, with everybody's weapons, and the Z-Saber on the
 * button that fires the plain buster for the others (X). He has no Rush: a double jump from the start, a dash where they slide, one dash in
 * the air (the slide button, or Down + A) that he can jump out of, and platforms of his own where a stage was made for Rush.
 *
 * His pictures: tools/crossover/zero/make_sprites.py. Moves: mm6_bass.c's hooks call in here (the same places of MM6's player). */
#include "mm6_zero.h"
#include "mm6_bass.h"
#include "mm6_cells.h"
#include "mm6_char.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_enemies.h"
#include "mm6_enemies9x.h"
#include "mm6_music.h"
#include "mm6_music7.h"
#include "mm6_set4.h"
#include "mm6_shop.h"
#include "mm6_stats.h"
#include "mm6_weapons.h"
#include "mm6_weapons_ai.h"
#include "mm6_wpose.h"
#include "mm6_zero_sprites.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#undef R
#define R(a) cyc_mod_peek((uint16_t)(a))
#define P(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define LOG(...) do { if (getenv("MM6_ZERO_DEBUG")) fprintf(stderr, "[zero] frame %u: ", (unsigned)cyc_ring_frame), fprintf(stderr, __VA_ARGS__); } while (0)

/* the slash: 4 frames back, 6 the arc, 8 low; from CUT_AGAIN on the next one may begin */
enum { RAISED = 4, ARC = 10, SLASH = 18, CUT_AGAIN = 12, WISH = 8, SABER_SHOT = 0x13 };   /* (the buster's full charge: 3. MM5, MM9 and MM10 count a half charge as 1) */
enum { AIR_DASH = 20, DASH_SPEED = 0x280, FEET = 12 };
enum { M_STAND, M_STEP, M_RUN, M_DASH, M_LADDER, M_TOP, M_JUMP, M_HURT, MOTIONS };
typedef struct {
    uint8_t ver, motion, wish, slash;          /* wish: frames the saber's button waits; slash: frame of the swing + 1, 0 none */
    uint16_t tick;                             /* of the motion */
    uint8_t dashed;                            /* he left the ground out of a dash, or dashed in the air: that speed */
    uint8_t jumped, flown, air;                /* the double jump, the air dash are used up; frames of the air dash left */
    uint8_t flip, boxed;                       /* air dash: 1 right, 2 left; this swing has broken a box */
    uint32_t cut;                              /* object slots this swing has hit */
} Zero;
static Zero Z;

/* ---- pictures ------------------------------------------------------------------------------------ */
int mm6_zero_poses(void) { return Z_FRAMES; }
int mm6_zero_picture(int pose, Mm6ZeroPic *p)
{
    if (pose < 0 || pose >= Z_FRAMES) return 0;
    p->px = k_zero_data + k_zero_frame[pose].at;
    p->w = k_zero_frame[pose].w; p->h = k_zero_frame[pose].h; p->x = k_zero_frame[pose].x; p->y = k_zero_frame[pose].y;
    return 1;
}
/* A weapon's dark colour takes his red's place, its light one the gem's; the hair stays. Charged, he flashes as Proto Man does. */
uint32_t mm6_zero_color(int index, const Mm6ProtoBody *b)
{
    uint32_t c = k_zero_pal[index < (int)(sizeof k_zero_pal / sizeof *k_zero_pal) ? index : 1];
    if (!b) return c;
    if (b->palette[1] == 15 && b->palette[2] == 15 && b->palette[3] == 15) return 0xFF000000u;
    if (b->weapon && index == 2) return cyc_render_color_value(b->palette[3]);
    if (b->weapon && index == 5) return cyc_render_color_value(b->palette[2]);
    if (!b->weapon && b->charge >= 0x24 && index > 1 && cyc_ring_frame & 2)
        c = 0xFF000000u | ((c >> 16 & 255) + 255) / 2 << 16 | ((c >> 8 & 255) + 255) / 2 << 8 | ((c & 255) + 255) / 2;
    return c;
}
void mm6_zero_face(uint32_t px[256]) { for (int i = 0; i < 256; ++i) px[i] = k_zero_pal[k_zero_face[i]]; }
const uint8_t *mm6_zero_icon(void) { return k_zero_icon; }
int mm6_zero_stand_pose(void) { return Z_STAND; }
int mm6_zero_jump_pose(void) { return Z_JUMP; }
void mm6_zero_shop(void (*dot)(void *, int, int, uint32_t), void *ctx)
{
    Mm6ZeroPic p;
    if (!mm6_shop_zero() || !mm6_zero_picture(cyc_ring_frame % 180 >= 172 ? Z_BLINK : Z_STAND, &p)) return;
    for (int y = 0; y < p.h; ++y) for (int x = 0; x < p.w; ++x)
        if (p.px[y * p.w + x]) dot(ctx, MM6_SHOP_CUSTOMER_X + p.x + x, MM6_SHOP_FEET - 1 + p.y + y, mm6_zero_color(p.px[y * p.w + x], NULL));
}
int mm6_zero_stands(int dx, int row, int pose)
{
    Mm6ZeroPic p;
    if (!mm6_zero_picture(pose, &p)) return 0;
    const int u = -dx - 1 - p.x;
    return u >= 0 && u < p.w && row >= 0 && row < p.h ? p.px[row * p.w + u] : 0;
}
/* MM10's: 1 black, 2 and 3 the player's light and dark, 6 white, 7 skin */
const uint8_t *mm6_zero_life_face(void)
{
    static const uint8_t k[9] = {0, 1, 3, 2, 7, 2, 6, 2, 2};
    static uint8_t px[256];
    for (int i = 0; i < 256; ++i) px[i] = k[k_zero_face[i]];
    return px;
}

int mm6_zero_selected(void) { return mm6_char_zero() && !mm6_coop_enabled() && !mm6_proto_mega_only(); }
int mm6_zero_playing(void) { return !cyc_mod_isolated() && mm6_zero_selected() && R(0x3A0) == 4; }
void mm6_zero_landed(void) { Z.dashed = 0; }

static int right(void) { return (R(0x3B7) & 0x40) != 0; }
static int stands_still(void) { return mm6_wpose_stone() || mm6_en7x_seized(); }   /* as in mm6_bass.c */
static int motion(void)
{
    if (mm6_controls_hurt() || stands_still()) return M_HURT;
    if (Z.air) return M_DASH;
    if (mm6_shop_rescued()) return M_JUMP;
    switch (mm6_wpn4_wire_pose() >= MM6_WIRE_HANG ? 7 : R(0x94)) {
    case 1: return M_STEP;
    case 2: return M_RUN;
    case 3: return M_DASH;
    case 4: return M_LADDER;
    case 5: return M_TOP;
    case 7: return M_JUMP;
    default: return M_STAND;
    }
}
static int pose_of(int m, int t)
{
    const int fire = R(0x98) != 0;
    if (Z.slash && m != M_HURT && m != M_DASH) {
        const int i = Z.slash <= RAISED ? 0 : Z.slash <= ARC ? 1 : 2;
        return (m == M_JUMP ? Z_AIR_SLASH0 : m == M_LADDER || m == M_TOP ? Z_LADDER_SLASH0 : Z_SLASH0) + i;
    }
    switch (m) {
    case M_HURT: return Z_HURT;
    case M_DASH: return Z_DASH0 + (t >> 2 & 1);
    case M_LADDER: return fire ? Z_LADDER_SHOOT : Z_CLIMB0 + (R(0x510) >> 1 & 1);   /* (MM6's climbing phase: 0, then 2) */
    case M_TOP: return fire ? Z_LADDER_SHOOT : Z_TOP;
    case M_JUMP: return fire ? Z_JUMP_SHOOT : Z_JUMP;
    case M_RUN: return (fire ? Z_RUN_SHOOT0 : Z_RUN0) + t / 7 % 4;
    case M_STEP: return fire ? Z_SHOOT : Z_STEP;
    default: return fire ? Z_SHOOT : t % 180 >= 172 ? Z_BLINK : Z_STAND;
    }
}
void mm6_zero_body(Mm6ProtoBody *b)
{
    memset(b, 0, sizeof *b);
    b->who = MM6_BODY_ZERO;
    b->active = (uint8_t)(R(0x3A0) == 4 && R(0x3E5) < 28 && !mm6_proto_beaming());
    b->x = (uint8_t)(R(0x486) - R(0xF7)); b->y = (uint8_t)(R(0x4CB) - R(0xF9));
    b->right = (uint8_t)right(); b->flipped = (R(0x3B7) & 128) != 0 || mm6x_player_upside(); b->behind = (R(0x3B7) & 32) != 0;
    b->weapon = R(0x699); b->charge = R(0x9E);
    for (int i = 0; i < 8; ++i) b->palette[i] = R(0x370 + i);
    const int m = motion();
    b->pose = (uint8_t)pose_of(m, m == Z.motion && !stands_still() ? Z.tick : 0);
    if (b->pose == Z_CLIMB0 || b->pose == Z_CLIMB1 || b->pose == Z_TOP) b->right = 0;
}

/* ---- the Z-Saber ---------------------------------------------------------------------------------- */
void mm6_zero_slash(void) { if (mm6_zero_playing()) Z.wish = WISH; }
/* px ahead of his middle and below it: the arc, then the blade held low */
static const struct { int8_t x, y, w, h; } k_blade[2] = {{31, -7, 26, 22}, {27, 1, 22, 11}};
static int boss(int t) { return R(0x0642) && (t == 8 || R(0x3A0 + t) == R(0x3A0 + 8)); }
static void object(int type, int x, int y)
{
    int s = 0x15;
    while (s >= 8 && R(0x3A0 + s)) --s;
    if (s >= 8) mm6_cells_turn(s, type, x, y);
}
/* The boxes that only Power Mega Man breaks, and MM1's Guts blocks: one in the blade's way */
static void boxes(int x, int y, int side)
{
    for (int dx = 12; dx <= 44; dx += 8) for (int dy = -12; dy <= 8; dy += 10) {
        int bx, by;
        const int px = x + side * dx, py = y + dy, b = mm6_cells_box(px, py, &bx, &by);
        if (b >= 0) {
            mm6_cells_box_take(bx, by);
            object(0x7A, bx + (b & MM6_BOX_TALL ? 8 : 16), by + (b & MM6_BOX_TALL ? 32 : 16));
        } else if (wpn1_guts_block(px, py, &bx, &by)) { wpn1_guts_take(bx, by); object(0x7A, bx + 16, by + 16); }
        else continue;
        SOUND(0x36);
        LOG("box at %d,%d broken\n", bx, by);
        Z.boxed = 1;
        return;
    }
}
static void blade(void)
{
    if (Z.slash <= RAISED - 1 || Z.slash > SLASH - 4) return;
    const int i = Z.slash > ARC, side = wpn_player_right() ? 1 : -1;
    int x, y;
    wpn_player_pos(&x, &y);
    for (int t = 0x15; (t = wpn_target_box(x + side * k_blade[i].x, y + (mm6x_player_upside() ? -1 : 1) * k_blade[i].y, k_blade[i].w, k_blade[i].h, t, 0)) >= 0; --t) {
        if (Z.cut >> t & 1 || (R(0x0640) && boss(t))) continue;          /* (a boss's safety frames: it is hit when they are over) */
        Z.cut |= 1u << t;
        LOG("saber hits slot %d type %02X class %02X hp %d\n", t, R(0x3A0 + t), R(0x583 + t), (int8_t)R(0x3E5 + t));
        if (R(0x583 + t) >> 4 == 6) { P(0x56C + t, SABER_SHOT); mm6_coop_hit(t); }   /* one that deflects is told too (mm6_wpn7.c: strike) */
        else wpn_hit(t, SABER_SHOT);
    }
    if (!Z.boxed) boxes(x, y, side);
}
static void saber(int pad)
{
    const int kind = R(0x94), able = kind != 3 && kind <= 7 && kind != 6 && !Z.air && !mm6_jetski5_riding();
    if (Z.slash && (++Z.slash > SLASH || !able)) Z.slash = 0;
    if (Z.wish) {
        --Z.wish;
        if (able && (!Z.slash || Z.slash > CUT_AGAIN)) {
            Z.wish = 0; Z.slash = 1; Z.cut = 0; Z.boxed = 0;
            P(0x98, 0);                                                  /* (the buster's arm goes down) */
            SFX7(wclaw, 0x23);
            LOG("slash, state %d at %d,%d\n", kind, R(0x486), R(0x4CB));
        }
    }
    if (!Z.slash) return;
    P(0x42, R(0x42) & ~0x40);                                            /* one weapon at a time; a charge goes on (B held: $40) */
    P(0x40, pad & ~0x0C);                                                /* no dash, no climbing */
    if (kind <= 2) P(0x99, 0);                                           /* on the ground he stands */
    blade();
}

/* ---- his moves -------------------------------------------------------------------------------------- */
static int in_pit(void) { return mm6x_player_upside() ? R(0x4B4) == 0xFF : !R(0x4B4) && R(0x4CB) >= 0xF0; }
/* In the air A is the second jump, as in mm6_bass.c (double_jump says what the numbers are); with Down (the slide button is Down + A) the
 * dash: level for AIR_DASH frames. The dash gives the jump back while it lasts, so he can always jump out of it (user, 2027-01-02). */
static void in_the_air(int pad)
{
    if (R(0x94) != 7 || !R(0x5B1)) { Z.jumped = Z.flown = Z.air = 0; return; }
    const int v = (int16_t)(R(0x5C8) << 8 | R(0x5B1)), to = R(0x64B) == 9 ? -0x434 : -0x534, a = R(0x9A), down = (pad & 4) != 0;
    const int able = !mm6_shop_rescued() && !mm6_jetski5_riding() && !in_pit();
    if (a && able && down && !Z.flown) {
        Z.flown = 1; Z.air = AIR_DASH; Z.dashed = 1; Z.slash = 0;
        Z.flip = (uint8_t)((pad & 3) == 1 || (pad & 3) == 2 ? pad & 3 : right() ? 1 : 2);
        P(0x3CE, Z.flip); P(0x3B7, (R(0x3B7) & ~0x40) | (Z.flip == 1 ? 0x40 : 0));
        mm6_stats_add(STAT_SLIDES, 1);
        LOG("air dash at %d,%d\n", R(0x486), R(0x4CB));
    } else if (a && able && (Z.air || (!Z.jumped && v > to))) {
        LOG("%s at %d,%d\n", Z.air ? "jump out of the air dash" : "double jump", R(0x486), R(0x4CB));
        if (!Z.air) Z.jumped = 1;
        Z.air = 0;
        P(0x5C8, to >> 8); P(0x5B1, to);
        mm6_stats_add(STAT_JUMPS, 1);
    }
    if (!Z.air) return;
    --Z.air;
    P(0x5C8, 0); P(0x5B1, 1);                                            /* (a fraction of 0 would be standing to MM6) */
    P(0x99, Z.flip);
}
void mm6_zero_input(void)
{
    if (mm6_controls_hurt() || R(0x9B)) { Z.air = Z.slash = Z.wish = 0; return; }
    const int pad = R(0x40);
    in_the_air(pad);
    saber(pad);
}
int mm6_zero_air(void)
{
    const int d = R(0x99);
    if (R(0x94) != 7 || (d != 1 && d != 2) || !(Z.air || Z.dashed)) return 0;
    return d == 1 ? DASH_SPEED : -DASH_SPEED;
}
void mm6_zero_end(void)
{
    if (cyc_mod_isolated()) return;
    mm6_zero_plat_end();
    if (!mm6_zero_selected()) return;
    const int m = motion();
    if (m == Z.motion) ++Z.tick; else Z.tick = 0;
    Z.motion = (uint8_t)m;
    if (R(0x3A0) != 4) { Z.slash = Z.wish = Z.air = Z.dashed = Z.jumped = Z.flown = 0; return; }   /* dead, warping, the next stage */
    if (R(0x94) == 3) Z.dashed = 1;
    else if (R(0x94) != 7 && Z.dashed && ++Z.dashed > 4) Z.dashed = 0;   /* (a few frames between the dash and the jump) */
}

/* ---- the host --------------------------------------------------------------------------------------- */
void mm6_zero_power(void) { memset(&Z, 0, sizeof Z); mm6_zero_plat_power(); }
static int get(uint8_t *out, int cap) { if (cap < (int)sizeof Z) return -1; Z.ver = 1; memcpy(out, &Z, sizeof Z); return (int)sizeof Z; }
static int valid(const uint8_t *in, int len)
{
    if (!len) return 1;                                                  /* a state from before Zero */
    if (!in || len != (int)sizeof Z) return 0;
    Zero z;
    memcpy(&z, in, sizeof z);
    return z.ver == 1 && z.motion < MOTIONS && z.slash <= SLASH && z.wish <= WISH && z.air <= AIR_DASH && z.flip <= 2;
}
static int set(const uint8_t *in, int len) { if (!valid(in, len)) return 0; memset(&Z, 0, sizeof Z); if (len) memcpy(&Z, in, sizeof Z); return 1; }
void mm6_zero_register(void)
{
    mm6_zero_plat_register();
    nes_mod_register_savestate_hook("mm6.zero", get, set);
    nes_mod_register_savestate_validator("mm6.zero", valid);
}

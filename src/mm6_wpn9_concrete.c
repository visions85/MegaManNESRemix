/* MM9's Concrete Shot (weapon 50), Concrete Man's. Numbers from MM9's DOL: player-shot class $8027F250 (init
 * $800C3060, flight $800C341C, hardening $800C3610, block $800C36E0), fired by $800B325C. Its tiles come from the
 * player's own files (mm6_en9x_weapon_chr).
 * - New B press: 2 of 28 units (14 shots); at most 3 shots and blocks together. It starts 21 px ahead of Mega Man,
 *   11 px above his feet, flies at $380 with gravity $40 (fall at most $700).
 * - On an enemy: damage 3. An enemy it kills turns into a block where it was (MM9 has a list of them: here every one
 *   up to 40 px wide, never a boss), which falls until it lands. One that survives takes the shot.
 * - On terrain (the 16 x 16 box's sides) it hardens in 8 frames, then it is a solid block for 120 frames: 30 from when
 *   Mega Man stands on it, cracked for the last 30; 8 frames of rubble. Without terrain at its corners it breaks.
 * - Gone with a change of weapon, as in MM9. Not here: conveyor belts do not move it.
 * In flight it is a shot (phase 0; 1 = it hit the enemy in slot aux, whose type is in vx, and waits a frame to see what
 * became of it); hardened it is a platform object (wpn_plat_*): phase $060D below, timer $0624, y speed $05F6.$05DF,
 * $03CE = 1 once Mega Man is out of it (solid only then). */
#include "mm6_weapons_ai.h"
#include "mm6_music9.h"
#include <stdlib.h>

#define K 50
#define MAX_OUT 3
enum { A_FLY, A_FLY2, A_HARDEN, A_BLOCK, A_CRACK, A_RUBBLE };
enum { P_HARDEN, P_HARDEN_FALL, P_HANG, P_FALL, P_BLOCK, P_RUBBLE };
enum { O_TYPE = 0x03A0, O_CLEAR = 0x03CE, O_HP = 0x03E5, O_INDEX = 0x03FC, O_XPAGE = 0x046F, O_X = 0x0486, O_XSUB = 0x049D, O_YPAGE = 0x04B4,
       O_Y = 0x04CB, O_YSUB = 0x04E2, O_INBOX = 0x056C, O_CLASS = 0x0583, O_HITBOX = 0x059A, O_VYSUB = 0x05DF, O_VY = 0x05F6,
       O_PHASE = 0x060D, O_TIMER = 0x0624, BOSS_BAR = 0x0642 };

static int solid(int32_t x, int32_t y) { return y >= 0 && y < 0xF000 && wpn_solid(wpx(x), wpx(y)); }
static int corners(int32_t x, int32_t y)
{
    return solid(x - 0x800, y - 0x800) || solid(x - 0x800, y + 0x800) || solid(x + 0x800, y + 0x800) || solid(x + 0x800, y - 0x800);
}
/* out of the terrain ahead of a move along x / y: 1 = it touched */
static int push_x(int32_t *x, int32_t y, int v)
{
    int32_t e = *x + (v < 0 ? -0x7FF : 0x7FF);
    if (!v || (!solid(e, y - 0x7FF) && !solid(e, y + 0x7FF))) return 0;
    *x = v < 0 ? (e & ~0xFFF) + 0x1000 + 0x7FF : (e & ~0xFFF) - 0x800;
    return 1;
}
static int push_y(int32_t x, int32_t *y, int v)
{
    int32_t e = *y + (v < 0 ? -0x7FF : 0x7FF);
    if (!v || (!solid(x - 0x7FF, e) && !solid(x + 0x7FF, e))) return 0;
    *y = v < 0 ? (e & ~0xFFF) + 0x1000 + 0x7FF : (e & ~0xFFF) - 0x800;
    return 1;
}
static void put(int s, int32_t x, int32_t y)
{
    W(O_XPAGE + s, (uint8_t)(x >> 16)); W(O_X + s, (uint8_t)(x >> 8)); W(O_XSUB + s, (uint8_t)x);
    W(O_YPAGE + s, (uint8_t)(y >> 16)); W(O_Y + s, (uint8_t)(y >> 8)); W(O_YSUB + s, (uint8_t)y);
}
static void harden(int32_t x, int32_t y, int phase)
{
    int s = wpn_foe() ? -1 : wpn_plat_spawn(K, wpx(x), wpx(y), 0);   /* (the Copy Robot's only splashes) */
    if (s < 0) return;
    put(s, x, y);
    W(O_PHASE + s, phase); W(O_TIMER + s, 8); W(O_HITBOX + s, wpn_hitbox(16, 16));
    wpn_plat_frame(s, K, 0, A_HARDEN);
    if (!mm6_music9_sfx(SE9_CONGEAL)) SOUND(0x3B);
}

static int fire(int k)
{
    if (!(wpn_buttons_new() & 0x40) || wpn_energy(k) < 1 || !wpn_can_shoot() || wpn_count(k, -1) + (wpn_foe() ? 0 : wpn_plat_count(k)) >= MAX_OUT) return 0;
    int x, y, right = wpn_player_right();
    wpn_player_pos(&x, &y);
    int32_t sx = (int32_t)(x + (right ? 21 : -21)) << 8, sy = (int32_t)(y + 1) << 8;
    if (corners(sx < 0 ? 0 : sx, sy)) harden(sx, sy, P_HARDEN);            /* into a wall: a block at once */
    else {
        sx -= right ? 0x380 : -0x380;                                   /* (it moves this frame) */
        int s = wpn_spawn(k, 0, wpx(sx), wpx(sy), right, 0xE3, wpn_hitbox(10, 10), 1, 7);
        if (s < 0) return 0;
        W(O_XSUB + s, (uint8_t)sx);
        wpn_set_speed(s, right ? 0x380 : -0x380, 0);
    }
    wpn_use(k, 2);
    if (!mm6_music9_sfx(SE9_CEMENT_SHOT)) SOUND(0x23);
    return 1;
}

/* the enemy of slot t was hit last frame: 1 = it died (and where) */
static int killed(int t, int type, int32_t *x, int32_t *y)
{
    int now = R(O_TYPE + t);
    if (!now || (now == type && !(R(O_HP + t) == 0xFF && !R(O_CLASS + t)))) return 0;
    *x = (int32_t)(R(O_XPAGE + t) << 8 | R(O_X + t)) << 8; *y = (int32_t)R(O_Y + t) << 8;
    return *y < 0xF000;
}
static void shot(Shot *o)
{
    o->nohit = 1;
    if (o->phase == 1) {
        int32_t x, y;
        o->fate = 2;
        if (killed(o->aux, o->vx, &x, &y)) harden(x, y, P_HARDEN_FALL);
        return;
    }
    o->anim = o->timer / 6 ? A_FLY2 : A_FLY;
    if (++o->timer == 12) o->timer = 0;
    int hit = 0;
    o->x += o->vx; hit |= push_x(&o->x, o->y, o->vx);
    o->y += o->vy; hit |= push_y(o->x, &o->y, o->vy);
    if (!wpn_on_screen_x(wpx(o->x), 4) || o->y >= 0xF000) { o->fate = 2; return; }
    if (hit && corners(o->x, o->y)) { harden(o->x, o->y, P_HARDEN); o->fate = 2; return; }
    if ((o->vy += 0x40) > 0x700) o->vy = 0x700;
    int t = wpn_target(o, 0x15);
    if (t < 0) return;
    if (t < 8) { wpn_hit(t, 0xE3); o->fate = 2; return; }                /* Mega Man, from the Copy Robot */
    int shield = (R(O_CLASS + t) >> 4) == 6;                            /* as MM6's own test: a deflecting object gets it too */
    if (shield) W(O_INBOX + t, 0xE3);
    else if (!wpn_hit(t, 0xE3)) { o->fate = 2; return; }
    if (R(BOSS_BAR) || wpn_hb_w(R(O_HITBOX + t)) > 20) { o->fate = 2; return; }
    o->phase = 1; o->aux = t; o->vx = R(O_TYPE + t); o->vy = 0; o->hidden = 1; o->shot = 0;
}

static int rubble_only(void)                                             /* tile set 1 has the rubble, set 0 the flying shot */
{
    int rubble = 0;
    for (int n = 0, s; (s = wpn_plat_find(K, n)) >= 0; ++n) {
        if (R(O_PHASE + s) <= P_HARDEN_FALL) return 0;
        rubble |= R(O_PHASE + s) == P_RUBBLE;
    }
    return rubble && !wpn_count(K, -1);
}
static void platform(int s)
{
    int32_t x = (int32_t)(R(O_XPAGE + s) << 16 | R(O_X + s) << 8 | R(O_XSUB + s));
    int32_t y = (int32_t)((int8_t)R(O_YPAGE + s) * 65536 + (R(O_Y + s) << 8 | R(O_YSUB + s)));
    if (wpn_sel_k() != K || !wpn_on_screen_x(wpx(x), 8)) { wpn_plat_kill(s); return; }
    int px, py, phase = R(O_PHASE + s), t = R(O_TIMER + s), anim = A_BLOCK;
    wpn_player_pos(&px, &py);
    int dx = abs(px - wpx(x)), dy = py - wpx(y);
    int on = R(O_INBOX + s) == 0x20 && R(O_CLASS + s) && dy < -14;        /* stood on it in the last frame */
    W(O_INBOX + s, 0);
    switch (phase) {
    case P_HARDEN: case P_HARDEN_FALL:
        anim = t > 1 ? A_HARDEN : A_BLOCK;
        if (--t) break;
        if (phase == P_HARDEN || corners(x, y)) { phase = P_BLOCK; t = 120; } else { phase = P_HANG; t = 8; }
        break;
    case P_HANG:
        if (!--t) { phase = P_FALL; W(O_VY + s, 0); W(O_VYSUB + s, 0); }
        break;
    case P_FALL: {
        int v = R(O_VY + s) << 8 | R(O_VYSUB + s), y0 = wpx(y);
        y += v;
        if (y >= 0xF000) { wpn_plat_kill(s); return; }
        if (push_y(x, &y, v)) { phase = P_BLOCK; t = 120; }
        if ((v += 0x40) > 0x700) v = 0x700;
        W(O_VY + s, v >> 8); W(O_VYSUB + s, v);
        put(s, x, y);
        if (on && wpx(y) != y0) wpn_plat_carry(s);
        break; }
    case P_BLOCK:
        if (!--t || !corners(x, y)) { phase = P_RUBBLE; t = 8; SOUND(0x35); break; }
        if (t < 30) anim = A_CRACK;
        else if (on) t = 30;
        break;
    default:
        if (!--t) { wpn_plat_kill(s); return; }
        break;
    }
    W(O_PHASE + s, phase); W(O_TIMER + s, t);
    if (phase == P_RUBBLE) anim = rubble_only() ? A_RUBBLE : A_CRACK;
    /* solid once Mega Man is out of it, and not while it falls onto him */
    if (phase < P_HANG || phase == P_RUBBLE || (phase == P_FALL && !on && dx < 14 && dy > -14 && dy < 20)) W(O_CLEAR + s, 0);
    else if (dx >= 16 || dy <= -18 || dy >= 20) W(O_CLEAR + s, 1);
    W(O_CLASS + s, R(O_CLEAR + s) ? 0x50 : 0);
    wpn_plat_frame(s, K, 0, anim);
}

static const WpnDef k_def = {fire, shot, 1, platform, 0, rubble_only};
const WpnDef *mm6_wpn9_concrete(void) { return &k_def; }

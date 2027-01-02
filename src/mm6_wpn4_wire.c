/* MM4's Wire Adaptor (weapon 31; mm4_weapons.json "Wire Adaptor", special AI
 * 3A:8ED4). Up + B while standing, with none out, fires the hook (sub $3C,
 * cost 2) straight up from x +5 (facing left) / -5 (facing right), y -16:
 * - RISE: 4 px per frame. A solid tile above it hooks it (sub $3D, HOOKED), spikes too (they
 *   have MM4's solid bit): the only way out of the Wire's own room in Dive Man's stage;
 *   the top of the screen sends it back down (RETURN, 4 px per frame) until
 *   it reaches the anchor line (Mega Man's y -14), where it is gone.
 * - HOOKED: Mega Man is pulled up 4 px per frame (no gravity, no x speed)
 *   until his head meets the hook or a ceiling, then hangs there; A or Down
 *   lets go (the hook is gone and he falls). Getting hurt lets go too.
 * - While he hangs, B fires plain buster shots (3C:$85AB: only once the ceiling stops him).
 * - The rope (MM4 draws it: tile $95 rising, with alternate rows mirrored, $92
 *   once hooked; WPN4_ROPE_TILE / WPN4_ROPE_HOOKED_TILE) runs from 4 px below
 *   the hook every 8 px down to the anchor line.
 * - The hook hits whatever it passes (shot byte $E1: MM4 enemies take MM4's
 *   Wire table, others 1), each target once per throw, and is never used up.
 * - Mega Man does not walk or turn while it is out (MM4 holds him). It goes when
 *   another weapon is selected.
 * State: Shot.phase, Shot.timer (frames, for the rope's mirroring); W_MISC/+1
 * = targets hit. */
#include "mm6_weapons_ai.h"
#include "mm6_proto.h"
#include "mm6_wpose.h"
#include "mm6_stats.h"

int mm6_rush_buster(void);                       /* mm6_wpn3_coil.c: MM6's plain buster shot */

enum { RISE = 0, HOOKED = 1, RETURN = 2 };
enum { K_HOOK = 0, K_HOOKED = 1 };
enum { P_Y = 0x04CB, P_YSUB = 0x04E2, P_VYSUB = 0x05B1, P_VY = 0x05C8 };

static int fire(int k)
{
    int s = wpn_find(k, -1, -1), x, y;
    wpn_player_pos(&x, &y);
    if (s >= 0) {
        W(0xEB, 0); W(0xED, 0);                                  /* held: no walking */
        if (R(0x060D + s) != HOOKED) return 0;
        if (mm6_controls_hurt()) { wpn_kill(s); return 0; }
        int hy = R(0x04CB + s), up = y - 4 - 16 > hy + 4 && !wpn_solid(x, y - 4 - 16);
        if (up) y -= 4;
        else if (wpn_spike(R(0x046F + s) << 8 | R(0x0486 + s), hy - 4)) {   /* on into the spikes, by MM6's own move: that finds them */
            W(P_VYSUB, 0); W(P_VY, 0xFC);
            return 0;
        }
        W(P_Y, y); W(P_YSUB, 0); W(P_VYSUB, 0); W(P_VY, 0);
        if (up || !(wpn_buttons_new() & 0x40) || !wpn_can_shoot() || !mm6_rush_buster()) return 0;
        WSOUND(4, 0x21, 0x23);
        mm6_stats_pellet();
        return 1;
    }
    if (!(wpn_buttons_new() & 0x40) || !(wpn_buttons_held() & 0x08) || R(0x94) > 2 || !wpn4_can_pay(k) ||
        !wpn_can_shoot() || y < 32)
        return 0;
    int right = wpn_player_right();
    if (wpn_spawn(k, K_HOOK, x + (right ? -5 : 5), y - 16, right, 0xE1, wpn_hitbox(8, 8), 1, 7) < 0) return 0;
    wpn_mask_clear(W_MISC);
    wpn_use(k, 2);
    return 1;
}

static void shot(Shot *o)
{
    if (wpn_sel_k() != 31) { o->fate = 2; return; }
    int px, py;
    wpn_player_pos(&px, &py);
    o->nohit = 1; o->shot = 0xE1;
    if (o->timer < 0xFF) ++o->timer;
    switch (o->phase) {
    case RISE:
        o->loop = 1;
        if (wpn_solid(wpx(o->x), wpx(o->y) - 4) || wpn_spike(wpx(o->x), wpx(o->y) - 4)) { o->phase = HOOKED; wpn_set_kind(o, K_HOOKED); o->anim = 0; break; }
        if (wpx(o->y) - 4 < 8) { o->phase = RETURN; break; }
        o->y -= 4 << 8;
        break;
    case HOOKED:
        o->anim = 0;
        break;
    default:
        o->loop = 1;
        o->y += 4 << 8;
        if (wpx(o->y) >= py - 14) { o->fate = 2; return; }
        break;
    }
    if (o->phase != HOOKED && !(R(0xF3) & 7)) WSOUND(4, 0x32, 0);   /* the reel, 3A:$8EEF */
    wpn_hit_once(o, 0xE1, W_MISC);
}

/* the rope, from MM6's sprite pass */
static void draw(void)
{
    int s = wpn_find(31, -1, -1);
    if (s < 0) return;
    int px, py, hooked = R(0x060D + s) == HOOKED;
    wpn_player_pos(&px, &py);
    const WpnKind *kd = &k_wpn_kind[k_wpn[30].kind];
    int pal = k_wpn_spr[k_wpn_frame[kd->frame].spr].attr & 3;
    int sx = (R(0x046F + s) << 8 | R(0x0486 + s)) - wpn_cam_x() - 4, hy = R(0x04CB + s), t = R(0x0624 + s);
    for (int y = hy + 4, i = 0; y < py - 14; y += 8, ++i) {
        int attr = pal | (!hooked && ((i + t) & 1) ? 0x40 : 0);
        if (!wpn_oam(sx, y, hooked ? WPN4_ROPE_HOOKED_TILE : WPN4_ROPE_TILE, attr)) break;
    }
}

int mm6_wpn4_wire_out(void) { return wpn_find(31, -1, -1) >= 0; }
int mm6_wpn4_wire_holds(void)
{
    const int s = wpn_find(31, -1, -1);
    if (s < 0) return 0;
    W(0x99, 0);
    if (R(0x060D + s) == HOOKED && ((R(0x42) & 0x80) || (R(0x40) & 4))) {   /* (here, or A would be a jump and Down and A a slide: 3C:$85C5) */
        wpn_kill(s);
        W(0x9A, 0); W(0x42, R(0x42) & ~0x80);                    /* ($40 stays: what is new next frame is told by it) */
    }
    return 1;
}
int mm6_wpn4_wire_pose(void)
{
    const int s = wpn_find(31, -1, -1);
    if (s < 0) return wpn_sel_k() == 31 && !R(0x94) && !R(0x98) && (R(0x40) & 0x08) ? MM6_WIRE_LOOK : MM6_WIRE_NONE;
    return R(0x060D + s) != HOOKED ? MM6_WIRE_THROW : R(0x98) ? MM6_WIRE_SHOOT : MM6_WIRE_HANG;
}

static const WpnDef k_def = {fire, shot, 1, 0, draw};
const WpnDef *mm6_wpn4_wire(void) { return &k_def; }

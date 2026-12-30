/* MM1's Magnet Beam (weapon 49, MM1 id 7; MM1_WEAPONS.md 3.7: fire_magnet_beam
 * 05:$A893, magnet_flight 05:$A620, platform_ride_check 05:$9634). Obtained
 * from the item in Elec Man's stage (mm6_weapons_mm1_magnet_pickup).
 * - New B press with fewer than 5 beams out and 2 units left: cost 2, a new
 *   segment (lifetime $9C = 156 frames, counted once it is finished).
 * - While B stays held it grows: length + 1 a frame up to $41; its centre (the
 *   "tip") is Mega Man's x +- (2 x length + 16, + 8 when that is a multiple of
 *   8) at his y, facing his way. A solid tile at the tip, or B let go,
 *   finishes it; it then stays where it is.
 * - It is a platform: MM1 lands Mega Man on it within 2 x (length & $7C) + 16
 *   of the centre, on its top. Here: a one-way MM6 platform object
 *   (wpn_plat_*, enemy slots) that stays under him while he is over it.
 * - Drawn as MM1 does it, 16 x 8 pieces (two $E8 tiles) every 16 px across
 *   the span (centre +- 2 x (length & $7C)); MM1 drew one piece a frame
 *   (flicker); here all of them while the sprite budget lasts, else a
 *   rotating subset. It never hits anything.
 * State: the beam is a hidden shot (kind 0): Shot.phase = length, timer =
 * lifetime, aux = 1 while growing; its platform object keeps the shot's slot
 * in $060D. W_TIMER = frame count (drawing). */
#include "mm6_weapons_ai.h"
#include <stdlib.h>

#define K 49
#define MAX_BEAMS 5
enum { O_TYPE = 0x03A0, O_FLAGS = 0x03B7, O_SPRBANK = 0x0458, O_XPAGE = 0x046F, O_X = 0x0486, O_YPAGE = 0x04B4,
       O_Y = 0x04CB, O_HITBOX = 0x059A, O_PHASE = 0x060D, O_TIMER = 0x0624, S_KIND = 0x05B2 };

static int is_beam(int s)
{
    return s >= 1 && s <= 7 && R(O_TYPE + s) == 0x81 && R(O_SPRBANK + s) == 0xE4 && R(S_KIND + s - 1) - 1 == k_wpn[K - 1].kind;
}

static int fire(int k)
{
    W(W_TIMER, R(W_TIMER) + 1);
    for (int s = 1; s <= 7; ++s) if (is_beam(s) && R(0x03E5 + s) && R(0x97)) W(0x97, 0x10);   /* it grows: his arm stays out */
    if (!(wpn_buttons_new() & 0x40) || wpn_energy(k) < 1 || !wpn_can_shoot() || wpn_count(k, 0) >= MAX_BEAMS) return 0;
    int x, y, right = wpn_player_right();
    wpn_player_pos(&x, &y);
    int s = wpn_spawn(k, 0, x, y, right, 0, wpn_hitbox(16, 8), 1, 7);
    if (s < 0) return 0;
    W(O_PHASE + s, 0); W(O_TIMER + s, 0x9C); W(0x03E6 + s - 1, 1);   /* length 0, lifetime, growing */
    wpn_use(k, 2);
    return 1;
}

static int plat_of(int beam)
{
    for (int n = 0;; ++n) {
        int p = wpn_plat_find(K, n);
        if (p < 0 || R(O_PHASE + p) == beam) return p;
    }
}
/* The beam's one platform object is under his feet wherever he is over the beam (two wide ones side by side had a gap, and MM6 took the
 * one off the screen away: issue 117). MM1 (platform_ride_check) lands him up to 2 x (length & $7C) + 16 px from its middle and puts him
 * 16 px above it: the beam's top, 4 px up. */
void mm6_wpn1_magnet_under(int p)
{
    const int s = R(O_PHASE + p);
    if (!is_beam(s)) { wpn_plat_solid(p, 0); return; }
    int px, py;
    wpn_player_pos(&px, &py);
    const int span = 2 * (R(O_PHASE + s) & 0x7C) + 16, cx = R(O_XPAGE + s) << 8 | R(O_X + s), id = wpn_hitbox(16, 8), over = abs(px - cx) <= span;
    const int x = over ? px : cx + (px > cx ? span : -span), y = R(O_Y + s) - 4 + wpn_hb_h(id);
    W(O_XPAGE + p, x >> 8); W(O_X + p, x); W(O_YPAGE + p, y < 0 ? 0xFF : y >> 8); W(O_Y + p, y);
    W(O_HITBOX + p, id);
    if (R(0x056C + p) == 0x20 && R(0xA7) == 5) W(0xA7, 1);         /* he stands on it (38:8FAD): not on ice, whatever floor he came from (issue 122) */
    wpn_plat_solid(p, over);
}

static void shot(Shot *o)
{
    o->hidden = 1; o->nohit = 1; o->shot = 0; o->anim = 0;
    if (o->aux) {                                                  /* growing */
        if (wpn_sel_k() == K && (wpn_buttons_held() & 0x40)) {
            int len = o->phase, off = 2 * len + 16, px, py;
            if (len != 0x41) o->phase = len + 1;
            if (!(off & 7)) off += 8;
            wpn_player_pos(&px, &py);
            o->right = wpn_player_right();
            int x = px + (o->right ? off : -off);
            o->x = (int32_t)x << 8; o->y = (int32_t)py << 8;
            if (wpn_solid(x, py)) o->aux = 0;                      /* segment_edge_tile */
        } else o->aux = 0;
    } else if (--o->timer <= 0) {
        o->fate = 2;
        const int p = plat_of(o->slot);
        if (p >= 0) wpn_plat_kill(p);
        return;
    }
    if (plat_of(o->slot) < 0) {
        const int p = wpn_plat_spawn(K, wpx(o->x), wpx(o->y), o->right);
        if (p >= 0) { W(O_PHASE + p, o->slot); W(O_TIMER + p, 0); wpn_plat_frame(p, K, 0, 0); }
    }
}

static void platform(int s)
{
    if (!is_beam(R(O_PHASE + s))) { wpn_plat_kill(s); return; }
    mm6_wpn1_magnet_under(s);
    W(O_FLAGS + s, R(O_FLAGS + s) | 1);                           /* drawn by draw() */
}

static void late(void)                                           /* (after his sprites: he is in front, as in MM1) */
{
    int total = 0;
    for (int s = 1; s <= 7; ++s) if (is_beam(s)) total += (R(O_PHASE + s) & 0x7C) / 4 + 1;
    if (!total) return;
    int m = (total + 19) / 20, f = R(W_TIMER), j0 = 0;             /* about 20 pieces (40 sprites) a frame */
    for (int s = 1; s <= 7; ++s) {
        if (!is_beam(s)) continue;
        int span = 2 * (R(O_PHASE + s) & 0x7C), x = R(O_XPAGE + s) << 8 | R(O_X + s), y = R(O_Y + s);
        const int n = span / 8 + 1;
        for (int q = 0; q < n; ++q, ++j0) {                      /* (from another piece each frame: the console shows 8 sprites a line, his first) */
            const int j = (q + 2 * f) % n;
            if ((j0 + f) % m == 0) wpn_draw_frame(K, 0, 0, x - span + 16 * j, y, 0);
        }
    }
}

static const WpnDef k_def = {fire, shot, 0, platform, NULL, NULL, NULL, late};
const WpnDef *mm6_wpn1_magnet(void) { return &k_def; }

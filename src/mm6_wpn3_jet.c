/* Rush Jet (weapon 18, MM3's pictures). He rides as in MM4 and later (issue 80, the user's decision of 2026-12-29; until then as in MM3,
 * where Mega Man steers him freely and walks on him). MM4's code: type $04, arrival 3A:$891A, wait $89E3, ride $8A86; MM5's 1D:$B239 has
 * the same speeds. Summoned like Rush Coil (mm6_wpn3_coil.c, which has the Rush object and fire()), but:
 * - He stops in the air where Mega Man is: 12 px above his middle or lower, at the first place that is not solid. No floor is needed.
 *   There he waits 300 frames for him, facing as Mega Man did.
 * - Once Mega Man has stood on him (phase RIDE) he flies that way by himself, with or without him:
 *     by himself 1.4C px a frame; Up / Down held 1.33 and 0.7F up or down; back held 1.00; back and Up / Down 0.B5 and 0.B5.
 *   Up / Down work only while he stands there; Rush's y stays between $1C and $E8.
 * - Mega Man stands still on him: no walking, turning or sliding (MM4's $04B0, 3C:$820C; mm6_rush_jet_rider here, on_object in
 *   mm6_weapons.c). Jumping, shooting and taking a ladder work.
 * - 1 unit per 60 frames from then on. Empty, or at a wall, he beams out.
 * - Anim $D7: 2 frames of 5. */
#include "mm6_weapons_ai.h"
#include "mm6_wide.h"
#include <stdlib.h>

int mm6_rush_fire(int k);
int mm6_rush_x(int s);
int32_t mm6_rush_y(int s);
void mm6_rush_set_y(int s, int32_t y);
int mm6_rush_drain(int k, int frames);
void mm6_rush_beam_out(int s);
void mm6_rush_frame(int s, int k, int anim);

#define O_FLAGS 0x03B7
#define O_XPAGE 0x046F
#define O_X 0x0486
#define O_XSUB 0x049D
#define O_PHASE 0x060D
#define O_TIMER 0x0624
#define REST 15                                      /* Mega Man's y above the object (MM6's rest on hitbox $4A) */
#define RIDE_PHASE 4                                 /* mm6_wpn3_coil.c's RIDE */
#define FRONT 12                                     /* half his length, as his hitbox */

/* MM4's $8B32-$8B41: by himself, + Up / Down, back held, + Up / Down */
static const uint16_t k_vx[4] = {0x14C, 0x133, 0x100, 0x0B5}, k_vy[4] = {0, 0x7F, 0, 0xB5};

static int32_t x_of(int s) { return R(O_XPAGE + s) << 16 | R(O_X + s) << 8 | R(O_XSUB + s); }
static void set_x(int s, int32_t x) { W(O_XPAGE + s, (uint8_t)(x >> 16)); W(O_X + s, (uint8_t)(x >> 8)); W(O_XSUB + s, (uint8_t)x); }

/* does Mega Man stand on him in flight? (each player's own turn) */
int mm6_rush_jet_rider(void)
{
    const int s = wpn_plat_find(18, 0);
    if (s < 0 || R(O_PHASE + s) != RIDE_PHASE || (R(0x05C8) >= 0x80)) return 0;
    int x, y;
    wpn_player_pos(&x, &y);
    y = (int)(int8_t)R(0x04B4) * 256 + R(0x04CB);
    return abs(x - mm6_rush_x(s)) <= FRONT + 8 && abs(y + REST - (int)(mm6_rush_y(s) >> 8)) <= 2;
}
/* up (dir -1) or down with him on top; what is solid stops both */
static void climb(int s, int x, int dir, int v)
{
    const int32_t y = mm6_rush_y(s), ny = y + dir * v;
    const int at = (int)(ny >> 8);
    if (dir < 0) {
        if ((y >> 8) < 0x1C) return;
        if (wpn_solid(x - 7, at - REST - 12) || wpn_solid(x + 7, at - REST - 12)) return;      /* his head */
    } else if ((y >> 8) >= 0xE8 || wpn_solid(x - 8, at + 8) || wpn_solid(x + 8, at + 8)) return;   /* Rush's underside */
    mm6_rush_set_y(s, ny);
    if (at != (int)(y >> 8)) wpn_plat_carry(s);
}
/* Mega Man goes along; a wall he meets stops him alone */
static void carry(int v)
{
    const int32_t nx = x_of(0) + v;
    const int y = (int)(int8_t)R(0x04B4) * 256 + R(0x04CB), edge = (int)(nx >> 8) + (v > 0 ? 8 : -8);
    for (int dy = -8; dy <= 8; dy += 8) if (y + dy >= 0 && wpn_solid(edge, y + dy)) return;
    set_x(0, nx);
}
/* phase RIDE, every frame; on = he stands there */
void mm6_rush_jet_ride(int s, int on)
{
    const int right = (R(O_FLAGS + s) & 0x40) != 0, held = wpn_buttons_held(), lr = held & 3, ud = held & 0x0C;
    const int i = (lr && lr != (right ? 1 : 2) ? 2 : 0) + (ud ? 1 : 0), v = right ? k_vx[i] : -k_vx[i];
    if (mm6_rush_drain(18, 60)) { mm6_rush_beam_out(s); return; }
    if (on && ud) climb(s, mm6_rush_x(s), ud & 8 ? -1 : 1, k_vy[i]);
    const int32_t nx = x_of(s) + v;
    const int front = (int)(nx >> 8) + (right ? FRONT : -FRONT), y = (int)(mm6_rush_y(s) >> 8);
    if (wpn_solid(front, y - 3) || wpn_solid(front, y + 6)) { mm6_rush_beam_out(s); return; }
    set_x(s, nx);
    if (on) carry(v);
    const int t = (R(O_TIMER + s) + 1) % 10;
    W(O_TIMER + s, t);
    mm6_rush_frame(s, 18, t / 5);
}
/* he may fly on beside the console's picture, as far as the wide one shows the room */
int mm6_rush_jet_gone(int sx)
{
    int l, r;
    mm6_wide_sides(&l, &r);
    return sx < 4 - l || sx > 255 + r;
}

static int fire(int k) { return mm6_rush_fire(k); }
static void shot(Shot *o) { o->fate = 2; }
void mm6_rush_platform(int s);
static const WpnDef k_def = {fire, shot, 0, mm6_rush_platform};
const WpnDef *mm6_wpn3_jet(void) { return &k_def; }

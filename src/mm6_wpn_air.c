/* MM2's Air Shooter (fire_weapon_air $DAB3, air_shooter_ai $DE48;
 * MM2_WEAPONS.md). A new B press needs all three shot slots free (MM2 2,4,3:
 * here 1-3) and spawns 3 tornadoes at x+16, y; cost 2 per volley (no energy
 * check beyond not empty). Each tornado's x speed comes from its index
 * (1.19 / 1.99 / 2.33 forward); y speed starts 00.40 up and gains 00.10 up
 * per frame. Through walls until off screen. 16x16. */
#include "mm6_weapons_ai.h"
#include <stddef.h>

static const int k_vx[3] = {0x119, 0x199, 0x233};       /* $DE6E/$DE71 by slot 2,3,4 */

static int fire(int k)
{
    if (!(wpn_buttons_new() & 0x40) || wpn_energy(k) < 0 || !wpn_can_shoot()) return 0;
    for (int s = 1; s <= 3; ++s) if (R(0x03A0 + s)) return 0;
    int x, y, face = wpn_player_right();
    wpn_player_pos(&x, &y);
    x += face ? 16 : -16;
    for (int i = 0; i < 3; ++i) {
        int s = wpn_spawn(k, 0, x, y, face, 0xE2, wpn_hitbox(16, 16), 1 + i, 1 + i);
        if (s < 0) continue;
        wpn_set_speed(s, face ? k_vx[i] : -k_vx[i], -0x40);
    }
    wpn_use(k, 2);
    return 1;
}

static void shot(Shot *s)
{
    s->vy -= 0x10;                    /* MM2: y_vel += $00.10 (up) before moving */
    s->x += s->vx; s->y += s->vy;
    s->loop = 1;
}

/* What bounces off ends as a puff (bounce_run, mm6_weapons.c: kind 1, 4 pictures of 4 frames, MM2's sprite type $3D). Its four tiles follow the
 * tornado's 12 in MM2's ROM and only three fit: the last one is put where the first was, once no puff shows the first any more. */
enum { PUFF = 12, FIRST = 1, LAST = 4, O_TIMER = 0x0624 };
static int tiles(uint8_t *out)
{
    int first = 0, last = 0;
    for (int s = 1; s <= 3; ++s) if (wpn_has_kind(2, 1, s)) { const int t = R(O_TIMER + s); first |= t > 12; last |= t <= 4; }
    if (first || !last) return 0;
    const int n = wpn_sheet_tiles(2, out);
    wpn_rom_tile(2, PUFF, LAST - FIRST, out + 16 * PUFF);
    return n;
}

static const WpnDef k_def = {fire, shot, 0, NULL, NULL, NULL, tiles};
const WpnDef *mm6_wpn_air(void) { return &k_def; }

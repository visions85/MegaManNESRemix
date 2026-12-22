/* [MM10] Mega Man 10's weapons (58-). Numbers from MM10's DOL (Wii, USA); their tiles come from the player's own files
 * (mm6_en9x_weapon_chr, after MM9's), as MM9's do.
 * 58 Triple Blade, Blade Man's: fired by $8006B294 (input $8006D988), three player shots of index 1 (record $802EEC18:
 *    spawner $8007A86C, flight $8007AD38, its ends $8007AE10, on a hit $8007B1B4).
 *    - New B press, 1 of 28 units a volley; only while none of the last volley is left (one volley on the screen).
 *    - Three blades from one point, 21 px ahead of Mega Man and 11 px above his feet, straight on at $580 along angles 0,
 *      -16.9 and -33.75 degrees (bytes 00 F4 E8, $8067919C); in the air 0, +16.9 and +33.75 (00 0C 18, $806791A0), so
 *      the fan opens downward. Pictures (set $101): level 1, up 3 / 0, down 4 / 2 ($80679188 / $8067918C).
 *    - Through terrain; gone more than 4 px off the screen. Box 6 x 6, power 2 ($802EEC30). An enemy it kills does
 *      not stop it; one that survives takes it. A shield sends it back up ($580 the other way, -$420), harmless.
 *    Differences: MM10 lets a volley hit a boss twice (the blades' ranks 1 2 1 against his invulnerable frames, $8067D928):
 *    here the boss's 20 frames take the first blade only. The sound is MM9's shot (MM10's own is its effect 2). */
#include "mm6_weapons_ai.h"
#include "mm6_music9.h"
#include "mm6_music10.h"   /* MM10's own sounds */
#include <stdlib.h>

enum { O_TYPE = 0x03A0, O_CLASS = 0x0583 };
#define PLAY(id10, id9, mm6) do { if (!mm6_music10_sfx(id10) && !mm6_music9_sfx(id9)) SOUND(mm6); } while (0)   /* MM10's, else MM9's, else MM6's */

static int pressed(void) { return wpn_buttons_new() & 0x40; }
static int strike(int t, uint8_t shot)                 /* (as mm6_wpn9.c: a deflecting object gets the hit too; 0 = shielded) */
{
    if (t >= 8 && (R(O_CLASS + t) >> 4) == 6) { W(0x056C + t, shot); return 0; }
    return wpn_hit(t, shot);
}
static int killed(int t) { return t >= 8 && (!R(O_TYPE + t) || !R(O_CLASS + t) || R(O_TYPE + t) == 0x17); }
static int off_screen(const Shot *o, int m) { int y = wpx(o->y); return !wpn_on_screen_x(wpx(o->x), m) || y < -m || y >= 224 + m; }

/* ---- 58 Triple Blade: phase 0 flies, 1 = it hit slot aux a frame ago, 2 bounced off. W_MISC: 1 = this volley is the
 * air's (its tile set) ---- */
#define TB 58
static const int16_t k_tb_v[3][2] = {{0x580, 0}, {0x53E, 0x197}, {0x48E, 0x30D}};   /* (sin / cos of $0C, $18 times $580) */
static int blade_fire(int k)
{
    if (!pressed() || wpn_energy(k) < 0 || !wpn_can_shoot() || wpn_count(k, -1)) return 0;
    const int air = R(0x94) == 7, right = wpn_player_right();
    int x, y, n = 0;
    wpn_player_pos(&x, &y);
    W(W_MISC, air);
    for (int i = 0; i < 3; ++i) {
        int s = wpn_spawn(k, 0, x + (right ? 21 : -21), y + 1, right, 0xE2, wpn_hitbox(6, 6), 1, 7);
        if (s < 0) break;
        wpn_set_speed(s, right ? k_tb_v[i][0] : -k_tb_v[i][0], air ? k_tb_v[i][1] : -k_tb_v[i][1]);
        W(0x0624 + s, i);                                 /* (its timer: which blade) */
        ++n;
    }
    if (!n) return 0;
    wpn_use(k, 1);
    PLAY(SE10_T_BLADE, SE9_SHOT, 0x23);                   /* (MM10: $8007A9F8) */
    return 1;
}
static void blade_shot(Shot *o)
{
    static const uint8_t pic[2][3] = {{0, 1, 2}, {0, 3, 4}};
    o->nohit = 1;
    o->anim = pic[R(W_MISC) & 1][o->timer % 3];
    if (o->phase == 1) { if (!killed(o->aux)) { o->fate = 2; return; } o->phase = 0; }
    o->x += o->vx; o->y += o->vy;
    if (off_screen(o, 4)) { o->fate = 2; return; }
    if (o->phase == 2) return;
    int t = wpn_target(o, 0x15);
    if (t < 0) return;
    if (strike(t, o->shot)) { o->phase = 1; o->aux = t; if (t < 8) o->fate = 2; return; }
    o->phase = 2; o->vx = o->vx < 0 ? 0x580 : -0x580; o->vy = -0x420; o->right = !o->right;   /* (MM10: $8007AE10) */
    if (!mm6_music10_sfx(SE10_REFLECT)) (void)mm6_music9_sfx(SE9_REFLECT);   /* ($8007B06C) */
}
static int blade_set(void) { return R(W_MISC) & 1; }

static const WpnDef k_blade = {blade_fire, blade_shot, 1, 0, 0, blade_set};
const WpnDef *mm6_wpn10_blade(void) { return &k_blade; }

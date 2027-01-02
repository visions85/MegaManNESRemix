/* The weapons of MM9's other seven Robot Masters (51-57; Concrete Shot: mm6_wpn9_concrete.c). Numbers from MM9's DOL:
 * costs of 28 units ($100 = 1), speeds 1/256 px a frame, boxes half sizes doubled. All start 21 px ahead of Mega Man, 11 px
 * above his feet. Shot power = the shot byte's nibble. An enemy that a shot kills does not stop it ("through what it kills").
 * 51 Magma Bazooka ($800BC76C): three shots at 0 and +-39 degrees, $4C0, power 1, half a unit; B held 32 frames and let go:
 *    big ones, $3C0, power 3, 3 units. One volley at a time. A shield bounces them up and back.
 * 52 Hornet Chaser ($800BD2F0): 1 unit, at most 3, $200; 34 degrees up for 16 frames, then it turns 11 degrees a frame to the
 *    nearest enemy, or without one to an item, which it carries to Mega Man (prey). Power 1.
 * 53 Black Hole Bomb: 4 units, one; $C0, Up / Down steer it; B again opens it: 64 x 64 px for 240 frames, power 4, hits each
 *    enemy once and swallows small shots. An ordinary enemy it touches is dragged to its middle and dies there, whatever its hp
 *    ($800450DC: wpn_drag, mm6_weapons.c; user, 2026-12-26). The open hole breaks MM2's Crash Bomber walls, as every other game's
 *    bombs do here (user, 2026-12-21; MM9 has no such walls).
 * 54 Tornado Blow ($800BFCF0): 7 units; four tornadoes rise over the whole screen (accel $60, at most $580), power 4 to
 *    each enemy on it; Mega Man's gravity is 65 of 100 meanwhile.
 * 55 Jewel Satellite: 4 units; four jewels round Mega Man (20 px), power 2, take small shots; B again throws them, $300. They
 *    last until they hit something that survives.
 * 56 Laser Trident: half a unit, at most 3; $100 growing by $80 to $600, through everything, power 2.
 * 57 Plug Ball: half a unit, at most 3; falls, then crawls along floor, walls and ceiling at $480 for 240 frames, power 2.
 * Differences: the boxes are MM6's nearest; a fractional cost is taken every second shot. The Copy Robot (wpn_foe) cannot use
 * 54 and 55: their pictures are drawn for Mega Man's side only. */
#include "mm6_weapons_ai.h"
#include "mm6_stats.h"
#include "mm6_enemies.h"
#include "mm6_coop.h"
#include "mm6_music9.h"
#include "mm6_crossover.h"                                     /* [MM9] MM2 Crash Bomber walls */
#include <math.h>
#include <stdlib.h>

enum { O_TYPE = 0x03A0, O_HP = 0x03E5, O_INDEX = 0x03FC, O_XPAGE = 0x046F, O_X = 0x0486, O_YPAGE = 0x04B4, O_Y = 0x04CB, O_INBOX = 0x056C,
       O_CLASS = 0x0583, O_HITBOX = 0x059A, O_VYSUB = 0x05DF, O_VY = 0x05F6, O_PHASE = 0x060D, O_TIMER = 0x0624, BOSS_BAR = 0x0642 };
#define PLAY(id, mm6) do { if (!mm6_music9_sfx(id)) SOUND(mm6); } while (0)

/* ---- shared ---- */
static int pressed(void) { return wpn_buttons_new() & 0x40; }
/* a shot of weapon k at Mega Man's buster: slot or -1 */
static int launch(int k, int power, int box, int vx, int vy, int first, int last)
{
    int x, y, right = wpn_player_right();
    wpn_player_pos(&x, &y);
    int s = wpn_spawn(k, 0, x + (right ? 21 : -21), y + 1, right, (uint8_t)(0xE0 | power), box, first, last);
    if (s > 0) wpn_set_speed(s, right ? vx : -vx, vy);
    return s;
}
static void at(int t, int *x, int *y) { *x = R(O_XPAGE + t) << 8 | R(O_X + t); *y = R(O_Y + t); }
/* a hit that the shield test sees as MM6's own does: a deflecting object (class 6) gets it too. 0 = shielded */
static int strike(int t, uint8_t shot)
{
    if (t >= 8 && (R(O_CLASS + t) >> 4) == 6) { W(O_INBOX + t, shot); return 0; }
    return wpn_hit(t, shot);
}
/* the enemy hit a frame ago is gone (or is its explosion, type $17) */
static int killed(int t) { return t >= 8 && (!R(O_TYPE + t) || !R(O_CLASS + t) || R(O_TYPE + t) == 0x17); }
/* small contact-only objects (class $D: enemy shots) in the box go; how many */
static int swallow(int x, int y, int hw, int hh)
{
    int n = 0;
    if (wpn_foe() || R(BOSS_BAR)) return 0;                          /* (a boss's parts may be such objects) */
    for (int t = wpn_target_box(x, y, hw, hh, 0x15, 1); t >= 8; t = wpn_target_box(x, y, hw, hh, t - 1, 1)) {
        if ((R(O_CLASS + t) >> 4) != 0xD || wpn_hb_w(R(O_HITBOX + t)) > 8 || wpn_hb_h(R(O_HITBOX + t)) > 8) continue;
        W(O_TYPE + t, 0); W(O_INDEX + t, 0xFF); W(O_HP + t, 0xFF);   /* entity_deactivate (3F:E456) */
        ++n;
    }
    return n;
}
static int off_screen(const Shot *o, int margin) { int y = wpx(o->y); return !wpn_on_screen_x(wpx(o->x), margin) || y < -margin || y >= 240 + margin; }

/* ---- 51 Magma Bazooka: phase 0 flies, 1 = it hit slot aux a frame ago, 2 bounced off ---- */
#define CHARGED 32
static void bazooka_colours(int lit)
{
    if (wpn_foe()) return;
    uint8_t o = lit ? 0x27 : k_wpn[50].pal[0], l = lit ? 0x30 : k_wpn[50].pal[1];
    if (R(0x0371) == o && R(0x0372) == l) return;
    W(0x0371, o); W(0x0372, l); W(0x46, 1);
}
static int magma_fire(int k)
{
    int held = R(W_CHARGE), big = held > CHARGED;
    if (wpn_buttons_held() & 0x40) {
        if (held && held < 0xFF) {
            W(W_CHARGE, ++held);
            if (held == CHARGED && wpn_energy(k) >= 2) PLAY(SE9_CHARGE, 0x23);
        }
        if (held >= CHARGED && wpn_energy(k) >= 2) bazooka_colours(held >> 2 & 1);
        if (!pressed()) return 0;
        held = 1; big = 0;
    } else {
        if (!held) return 0;
        W(W_CHARGE, 0);
        bazooka_colours(0);
        if (!big || wpn_energy(k) < 2) return 0;
        held = 0;
    }
    W(W_CHARGE, held);
    if (wpn_energy(k) < 0 || !wpn_can_shoot() || wpn_count(k, -1)) return 0;
    static const int16_t v[2][3] = {{0x4C0, 940, 771}, {0x3C0, 742, 609}};
    int box = big ? wpn_hitbox(24, 24) : wpn_hitbox(12, 12), n = 0;
    for (int i = -1; i < 2; ++i) n += launch(k, big ? 3 : 1, box, i ? v[big][1] : v[big][0], i * v[big][2], 1, 7) > 0;
    if (!n) return 0;
    if (big) wpn_use(k, 3); else wpn_use_every(k, 2);
    PLAY(SE9_BAZOOKA, 0x23);
    return 1;
}
static void magma_shot(Shot *o)
{
    static const uint8_t seq[6] = {6, 7, 8, 0, 1, 2};
    o->nohit = 1;
    if (++o->timer >= 18) o->timer = 0;
    o->anim = seq[o->timer / 3] + ((o->shot & 0x0F) == 3 ? 3 : 0);
    if (o->phase == 1) { if (!killed(o->aux)) { o->fate = 2; return; } o->phase = 0; }
    o->x += o->vx; o->y += o->vy;
    if (off_screen(o, 8)) { o->fate = 2; return; }
    if (o->phase == 2) return;
    int t = wpn_target(o, 0x15);
    if (t < 0) return;
    if (strike(t, o->shot)) { o->phase = 1; o->aux = t; if (t < 8) o->fate = 2; return; }
    o->phase = 2; o->vx = o->vx < 0 ? 0x4C0 : -0x4C0; o->vy = -0x390;
    (void)mm6_music9_sfx(SE9_REFLECT);
}
static int magma_set(void)                        /* 0 the small ones; the big ones' trail has a tile of its own in two pictures */
{
    int s = wpn_find(51, 0, -1);
    return s < 0 || (R(O_CLASS + s) & 0x0F) != 3 ? 0 : (R(O_TIMER + s) / 3) % 3 == 2 ? 2 : 1;
}

/* ---- 52 Hornet Chaser: vx = its angle (65536 a turn, 0 right, down positive), timer its age (stays at 16), vy the
 * picture's clock, phase 0 flies, 1 carries the item of slot aux, aux = the slot it is after ---- */
static int is_item(int t)
{
    int y = R(O_TYPE + t);
    return (R(O_CLASS + t) >> 4) == 7 && (y == 0x1D || (y >= 0x37 && y <= 0x39) || y == 0x49 || y == 0x4A);
}
static int hornet_fire(int k)
{
    if (!pressed() || wpn_energy(k) < 0 || !wpn_can_shoot() || wpn_count(k, -1) >= 3) return 0;
    int s = launch(k, 1, wpn_hitbox(20, 20), 0, 0, 1, 7);
    if (s < 0) return 0;
    wpn_set_speed(s, wpn_player_right() ? (int16_t)0xE800 : (int16_t)0x9800, 0);
    wpn_use(k, 1);
    PLAY(SE9_HORNET, 0x23);
    return 1;
}
static int chased(int self, int t)
{
    for (int s = 1; s <= 7; ++s) if (s != self && wpn_find(52, 0, -1) > 0 && wpn_mine(s) && R(O_TYPE + s) == 0x81 && R(O_HP + s) == t) return 1;
    return 0;
}
/* t can be gone after ($800BDD9C): its middle is in the picture, or at most 8 px beside it */
static int in_reach(int t)
{
    int x, y;
    if (!(wpn_hittable(t) || (t && is_item(t))) || (t && R(O_YPAGE + t))) return 0;
    at(t, &x, &y);
    return wpn_on_screen_x(x, 8);
}
/* What a hornet goes after ($800BD4D4-$800BD558): what it is after already, as long as that is there; the nearest enemy no other hornet is after; an
 * enemy that one is after, when there is no other (three hornets for a single enemy: two of them flew on past it, F9 report 20270101-173206-b02427);
 * only without any enemy an item. MM9 marks what a hornet has no business with (bit 4 of +$0C, which only this search asks for, $800BDDCC: shots,
 * loose parts, the elephant's ball). The other games have no such mark: mm6_enemies_proof has the list, and those come last, after the items (Cossack
 * 3's crawlers drew every hornet, F9 report 20270101-213456-68eb9e). */
static int prey(const Shot *o)
{
    if (wpn_foe()) return in_reach(0) ? -1 : 0;
    if (o->aux >= 8 && o->aux <= 0x15 && in_reach(o->aux) && !mm6_enemies_proof(o->aux)) return o->aux;
    int best = 0, rank = 4; long bd = 0;
    for (int t = 0x15; t >= 8; --t) {
        if (!in_reach(t)) continue;
        const int item = !wpn_hittable(t), taken = chased(o->slot, t), r = item ? 2 : mm6_enemies_proof(t) ? 3 : taken;
        if (item && taken) continue;
        int x, y; at(t, &x, &y);
        const long dx = x - wpx(o->x), dy = y - wpx(o->y), d = dx * dx + dy * dy;
        if (r < rank || (r == rank && d < bd)) { rank = r; bd = d; best = t; }
    }
    return best;                                  /* 0 none, -1 Mega Man */
}
static void hornet_shot(Shot *o)
{
    int tx = 0, ty = 0, aim = 0;
    uint16_t a = (uint16_t)o->vx;
    o->vy = (o->vy + 1) & 3;
    o->nohit = 1;
    if (o->phase) {
        if (!is_item(o->aux)) { o->fate = 2; return; }
        wpn_player_pos(&tx, &ty); ty -= 10; aim = 1;
    } else if (o->timer < 16) ++o->timer;
    else {
        int t = prey(o);
        if (t) { aim = 1; if (t < 0) wpn_player_pos(&tx, &ty); else at(t, &tx, &ty); }
        o->aux = t > 0 ? t : 0;
    }
    if (aim) {
        uint16_t want = (uint16_t)(int)lround(atan2(ty - wpx(o->y), tx - wpx(o->x)) * 65536.0 / 6.283185307179586);
        int16_t d = (int16_t)(uint16_t)(want - a);
        a = (uint16_t)(d > 0x800 ? a + 0x800 : d < -0x800 ? a - 0x800 : want);
    }
    double r = a * 6.283185307179586 / 65536.0;
    int vx = (int)lround(cos(r) * 512), vy = (int)lround(sin(r) * 512);
    o->vx = (int16_t)a;
    o->x += vx; o->y += vy;
    o->right = vx > 0;
    o->anim = (o->phase ? 4 : o->timer < 16 ? 0 : 2) + (o->vy >> 1);
    if (off_screen(o, 16)) { o->fate = 2; return; }
    if (o->phase) {                               /* the item hangs under it until Mega Man has it */
        int x = wpx(o->x), y = wpx(o->y) + 8;
        W(O_XPAGE + o->aux, x >> 8); W(O_X + o->aux, x); W(O_YPAGE + o->aux, 0); W(O_Y + o->aux, y < 0 ? 0 : y);
        W(O_VY + o->aux, 0); W(O_VYSUB + o->aux, 0);
        return;
    }
    int t = wpn_target(o, 0x15);
    if (t >= 0) { strike(t, o->shot); o->fate = 2; return; }
    for (t = 8; t <= 0x15 && !wpn_foe(); ++t) {
        int x, y; at(t, &x, &y);
        if (!is_item(t) || abs(x - wpx(o->x)) > 12 || abs(y - wpx(o->y)) > 12 || chased(o->slot, t)) continue;
        o->phase = 1; o->aux = t;
        return;
    }
}

/* ---- 53 Black Hole Bomb: phase 0 the bomb, 1 the hole ---- */
static int hole_fire(int k)
{
    if (!pressed()) return 0;
    int s = wpn_find(k, 0, 0);
    if (s > 0) {
        if (!R(O_TIMER + s)) return 0;            /* (not in the frame it left) */
        W(O_PHASE + s, 1); W(O_TIMER + s, 0); wpn_set_speed(s, 0, 0); wpn_mask_clear(W_MISC);
        if (!wpn_foe()) wpn_drag_new();
        PLAY(0x29, 0x3B);
        return 0;
    }
    if (wpn_energy(k) < 3 || !wpn_can_shoot() || wpn_count(k, -1)) return 0;
    if (launch(k, 4, wpn_hitbox(16, 16), 0xC0, 0, 1, 7) < 0) return 0;
    wpn_use(k, 4);
    PLAY(0x28, 0x23);
    return 1;
}
static void hole_shot(Shot *o)
{
    o->nohit = 1;
    ++o->timer;
    if (wpn_sel_k() != 53 && !wpn_foe()) { o->fate = 2; return; }
    if (!o->phase) {
        int b = wpn_buttons_held();
        if (b & 0x0C) o->vy += b & 8 ? -0x20 : 0x20;
        else o->vy += o->vy > 8 ? -8 : o->vy < -8 ? 8 : -o->vy;
        if (o->vy > 0x200) o->vy = 0x200;
        if (o->vy < -0x200) o->vy = -0x200;
        if (o->timer > 240) o->timer = 1;
        o->x += o->vx; o->y += o->vy;
        o->anim = o->timer / 3 & 3;
        if (off_screen(o, 8)) o->fate = 2;
        return;
    }
    o->hitbox = wpn_hitbox(64, 64);
    o->anim = 4 + o->timer / 4 % 12;
    if (!wpn_foe()) mm6_crossover_crash_blast(wpx(o->x) - 32, wpx(o->y) - 32, wpx(o->x) + 32, wpx(o->y) + 32);   /* the walls other bombs break (user) */
    for (int t = wpn_target_box(wpx(o->x), wpx(o->y), 32, 32, 0x15, 0); t >= 0; t = wpn_target_box(wpx(o->x), wpx(o->y), 32, 32, t - 1, 0)) {
        int b = t >= 8 ? t - 8 : 15, m = R(W_MISC) | R(W_MISC + 1) << 8;
        if (wpn_drag(t, wpx(o->x), wpx(o->y))) continue;                 /* (a shielded one: when it opens) */
        if (m >> b & 1) continue;
        m |= 1 << b; W(W_MISC, m); W(W_MISC + 1, m >> 8);
        strike(t, o->shot);
    }
    swallow(wpx(o->x), wpx(o->y), 32, 32);
    if (o->timer >= 240) o->fate = 2;
}
static int hole_set(void) { return wpn_find(53, 0, 1) > 0; }

/* ---- 54 Tornado Blow: one unseen shot, its y = the middle of the four from 176 up to 48 ---- */
static int tornado_fire(int k)
{
    if (!pressed() || wpn_foe() || wpn_energy(k) < 6 || !wpn_can_shoot() || wpn_count(k, -1)) return 0;
    int s = wpn_spawn(k, 0, wpn_cam_x() + 128, 176, 0, 0, wpn_hitbox(16, 16), 1, 7);
    if (s < 0) return 0;
    wpn_mask_clear(W_MISC);
    wpn_use(k, 7);
    PLAY(SE9_TORNADO, 0x23);
    return 1;
}
static void tornado_shot(Shot *o)
{
    o->nohit = 1; o->hidden = 1; o->shot = 0;
    ++o->timer;
    o->y += o->vy;
    if (wpx(o->y) < 48) { o->fate = 2; return; }
    if ((o->vy -= 0x60) < -0x580) o->vy = -0x580;
    o->x = (int32_t)(wpn_cam_x() + 128) << 8;
    for (int t = 0x15; t >= 8; --t) {
        int x, y, m = R(W_MISC) | R(W_MISC + 1) << 8; at(t, &x, &y);
        if ((m >> (t - 8) & 1) || !wpn_hittable(t) || !wpn_on_screen_x(x, 8) || R(O_YPAGE + t)) continue;
        m |= 1 << (t - 8); W(W_MISC, m); W(W_MISC + 1, m >> 8);
        strike(t, 0xE4);
    }
    int x, y;
    wpn_player_pos(&x, &y);
    /* in the air: gravity $40 -> $29. His y speed is $05C8.$05B1 (+ = down), not the other objects' $05F6 (found 2026-12-26). $17 a frame
     * as $10 or $20: MM6 knows a jump that A may cut short by the fraction $xC (38:845F), and a fraction of 0 is standing (38:8441) */
    if (R(O_TYPE) == 0x04 && R(0x94) == 7 && !R(0x58) && R(0x05B1) && !wpn_solid(x - 7, y + 13) && !wpn_solid(x + 7, y + 13)) {
        int v = (int16_t)(R(0x05C8) << 8 | R(0x05B1)) - ((o->timer * 7 & 15) < 7 ? 0x20 : 0x10);
        W(0x05C8, v >> 8); W(0x05B1, v);
    }
}
int mm6_wpn9_tornado_age(void) { int s = wpn_find(54, 0, -1); return s < 0 ? -1 : R(O_TIMER + s); }
static void tornado_draw(void)
{
    static const int8_t at4[4][2] = {{-100, -40}, {-50, 40}, {50, -80}, {100, 80}};
    int s = wpn_find(54, 0, -1);
    if (s < 0) return;
    for (int i = 0; i < 4; ++i) {
        int y = R(O_Y + s) + at4[i][1];
        if (y > -16 && y < 236) wpn_draw_frame(54, 0, R(O_TIMER + s) / 4 & 3, wpn_cam_x() + 128 + at4[i][0], y, 0);
    }
}

/* ---- 55 Jewel Satellite: one unseen shot in the ring's middle; timer = the ring's angle, phase 0 round Mega Man, 1 thrown,
 * vy = the slot hit a frame ago (0 none), aux = the glint's clock (128 frames) ---- */
static int jewel_fire(int k)
{
    if (!pressed() || wpn_foe() || !wpn_can_shoot()) return 0;
    int s = wpn_find(k, 0, -1);
    if (s > 0) {
        if (R(O_PHASE + s)) return 0;
        W(O_PHASE + s, 1); wpn_set_speed(s, wpn_player_right() ? 0x300 : -0x300, 0);
        PLAY(SE9_JEWEL, 0x23);
        mm6_stats_same();
        return 1;
    }
    int x, y;
    wpn_player_pos(&x, &y);
    if (wpn_energy(k) < 3 || wpn_spawn(k, 0, x, y + 2, 0, 0xE2, wpn_hitbox(32, 32), 1, 7) < 0) return 0;
    wpn_use(k, 4);
    PLAY(SE9_JEWEL, 0x23);
    mm6_stats_use(k);
    return 0;                                     /* no pose */
}
static void jewel_shot(Shot *o)
{
    o->nohit = 1; o->hidden = 1;
    if (wpn_sel_k() != 55) { o->fate = 2; return; }
    if (o->vy) { if (!killed(o->vy)) { o->fate = 2; return; } o->vy = 0; }
    o->timer = (o->timer + 4) & 0xFF; o->aux = (o->aux + 1) & 0x7F;
    if (o->phase) { o->x += o->vx; if (!wpn_on_screen_x(wpx(o->x), 24)) { o->fate = 2; return; } }
    else {
        int x, y;
        wpn_player_pos(&x, &y);
        o->x = (int32_t)x << 8; o->y = (int32_t)(y + 2) << 8;
    }
    if (swallow(wpx(o->x), wpx(o->y), 16, 16)) PLAY(SE9_REFLECT, 0x27);
    int t = wpn_target_box(wpx(o->x), wpx(o->y), 16, 16, 0x15, 0);
    if (t < 0) return;
    if (strike(t, 0xE2)) o->vy = t; else o->fate = 2;
}
static void jewel_draw(void)
{
    int s = wpn_find(55, 0, -1);
    if (s < 0) return;
    int a = R(O_TIMER + s), x = R(O_XPAGE + s) << 8 | R(O_X + s), y = R(O_Y + s);
    double rad = 20 + 2 * sin(a * 2 * 6.283185307179586 / 256);
    for (int i = 0; i < 4; ++i) {
        double r = (a + 64 * i) * 6.283185307179586 / 256;
        int g = (R(O_HP + s) - (32 * i + 1)) & 0x7F;
        wpn_draw_frame(55, 0, g < 4 ? 1 : g < 8 ? 2 : g < 10 ? 3 : 0, x + (int)lround(cos(r) * rad), y + (int)lround(sin(r) * rad), 0);
    }
}

/* ---- 56 Laser Trident: the enemies each has hit: 2 bytes a slot (1-3) in W_MISC ---- */
static int trident_fire(int k)
{
    if (!pressed() || wpn_energy(k) < 0 || !wpn_can_shoot() || wpn_count(k, -1) >= 3) return 0;
    int s = launch(k, 2, wpn_hitbox(16, 24), 0x100, 0, 1, 3);
    if (s < 0) return 0;
    wpn_mask_clear((uint16_t)(W_MISC + 2 * (s - 1)));
    wpn_use_every(k, 2);
    PLAY(SE9_TRIDENT, 0x23);
    return 1;
}
/* a shield an enemy holds, MM6's class 3 or its own (en_pierce), does not stop it (issue 103) */
static void trident_strike(int t, uint8_t shot)
{
    const int c = t >= 8 ? R(O_CLASS + t) >> 4 : 0;
    if (t >= 8) mm6_enemies_pierce(t);
    if (c == 3 || c == 6) { W(O_INBOX + t, shot); mm6_coop_hit(t); }
    else strike(t, shot);
}
static void trident_shot(Shot *o)
{
    uint16_t mask = (uint16_t)(W_MISC + 2 * (o->slot - 1));
    o->nohit = 1;
    if (++o->timer >= 10) o->timer = 0;
    o->anim = o->timer / 5;
    o->x += o->vx;
    if (abs(o->vx) < 0x600) o->vx += o->right ? 0x80 : -0x80;
    if (off_screen(o, 8)) { o->fate = 2; return; }
    for (int t = wpn_target(o, 0x15); t >= 0; t = wpn_target(o, t - 1)) {
        int b = t >= 8 ? t - 8 : 15, m = R(mask) | R(mask + 1) << 8;
        if (m >> b & 1) continue;
        m |= 1 << b; W(mask, m); W(mask + 1, m >> 8);
        trident_strike(t, o->shot);
    }
}

/* ---- 57 Plug Ball: phase 0 falls, 1 crawls; aux = its way (0 right, 1 down, 2 left, 3 up) | 4 when the surface is on
 * its left hand ---- */
static const int8_t k_dx[4] = {1, 0, -1, 0}, k_dy[4] = {0, 1, 0, -1};
static int plug_fire(int k)
{
    if (!pressed() || wpn_energy(k) < 0 || !wpn_can_shoot() || wpn_count(k, -1) >= 3) return 0;
    if (launch(k, 2, wpn_hitbox(24, 24), 0, 0x480, 1, 7) < 0) return 0;
    wpn_use_every(k, 2);
    PLAY(SE9_PLUG, 0x23);
    return 1;
}
static int plug_solid(int x, int y, int d)       /* 6 px out towards d, 5 px to either side */
{

    int px = x + 7 * k_dx[d], py = y + 7 * k_dy[d], qx = 5 * abs(k_dy[d]), qy = 5 * abs(k_dx[d]);
    return (py - qy >= 0 && wpn_solid(px - qx, py - qy)) || (py + qy < 240 && wpn_solid(px + qx, py + qy));
}
static void plug_shot(Shot *o)
{
    int x = wpx(o->x), y = wpx(o->y), n = 4 + (o->timer & 1);             /* $480 */
    ++o->timer;
    o->anim = o->timer / 2 & 3;
    for (int i = 0; i < n; ++i) {
        if (!o->phase) {
            if (!plug_solid(x, y, 1)) { ++y; continue; }
            o->phase = 1; o->aux = o->right ? 0 : 2 | 4;
        }
        int d = o->aux & 3, left = o->aux & 4, in = (d + (left ? 3 : 1)) & 3;   /* in: towards the surface */
        if (plug_solid(x, y, d)) { o->aux = ((in + 2) & 3) | left; continue; }   /* a wall ahead: up along it */
        x += k_dx[d]; y += k_dy[d];
        if (plug_solid(x, y, in)) continue;
        x += k_dx[in]; y += k_dy[in];                                      /* the surface ends: round its corner */
        o->aux = in | left;
        if (!plug_solid(x, y, (in + (left ? 3 : 1)) & 3)) o->phase = 0;
    }
    o->x = ((int32_t)x << 8) | (o->x & 0xFF); o->y = ((int32_t)y << 8) | (o->y & 0xFF);
    if (o->timer >= 240 || off_screen(o, 8)) o->fate = 2;
}

static const WpnDef k_magma = {magma_fire, magma_shot, 1, 0, 0, magma_set}, k_hornet = {hornet_fire, hornet_shot, 1, 0, 0, 0},
    k_hole = {hole_fire, hole_shot, 1, 0, 0, hole_set}, k_tornado = {tornado_fire, tornado_shot, 1, 0, tornado_draw, 0},
    k_jewel = {jewel_fire, jewel_shot, 1, 0, jewel_draw, 0}, k_trident = {trident_fire, trident_shot, 1, 0, 0, 0}, k_plug = {plug_fire, plug_shot, 1, 0, 0, 0};
const WpnDef *mm6_wpn9_magma(void) { return &k_magma; }
const WpnDef *mm6_wpn9_hornet(void) { return &k_hornet; }
const WpnDef *mm6_wpn9_hole(void) { return &k_hole; }
const WpnDef *mm6_wpn9_tornado(void) { return &k_tornado; }
const WpnDef *mm6_wpn9_jewel(void) { return &k_jewel; }
const WpnDef *mm6_wpn9_trident(void) { return &k_trident; }
const WpnDef *mm6_wpn9_plug(void) { return &k_plug; }

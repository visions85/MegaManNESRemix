/* [MM10] The three weapons of Mega Man 10's special stages (DLC): 66 Mirror Buster (Enker), 67 Screw Crusher (Punk), 68 Ballade
 * Cracker (Ballade). Numbers from MM10's DOL (Wii, USA): costs of 28 units, speeds 1/256 px a frame, boxes w x h. All start 21 px
 * ahead of Mega Man, 11 px above his feet. Addresses, and what is not as in MM10: tools/crossover/mm10/DLC_WEAPONS.md.
 * 66 Mirror Buster ($800C0C24-$800C1B20): while B is held a mirror stands before him, wherever he goes. It hurts nothing. An enemy's
 *    shot that meets its 8 x 18 box is thrown back: 1 unit, and a laser of $4C0, power 3, 9 x 9, through walls, enemies (each
 *    once) and shields. While that flies the mirror still stops shots, for nothing. No body, and not every shot (mm6_en9x_mirror).
 * 67 Screw Crusher ($800C1B94-$800C2480; 1/8 unit, four, power 1, 12 x 12): $180 on, $500 up, gravity $40; through walls. The first enemy
 *    it hits ends it, a shield throws it back.
 * 68 Ballade Cracker ($800C24AC-$800C2F24; 1/2 unit, one, power 3, 12 x 12): $300 ahead, straight up with Up, at 45 degrees with Up or
 *    Down and a side (Down alone: ahead and down). On terrain, an enemy or a shield it bursts: power 3, 32 x 32, 16 frames, not for
 *    the enemy that the bomb itself hit. */
#include "mm6_weapons_ai.h"
#include "mm6_coop.h"
#include "mm6_music9.h"
#include "mm6_music10.h"
#include "mm6_crossover.h"                            /* walls that bombs break */
#include "mm6_weapons.h"
int mm6_en9x_mirror(int slot);                         /* mm6_enemies9x.h (its object names clash with ours) */

enum { O_TYPE = 0x03A0, O_HP = 0x03E5, O_INDEX = 0x03FC, O_BANK = 0x0441, O_INBOX = 0x056C, O_CLASS = 0x0583, O_HITBOX = 0x059A };
#define K_MIRROR 66
#define K_SCREW 67
#define K_CRACKER 68
#define PLAY(id10, id9, mm6) do { if (!mm6_music10_sfx(id10) && !mm6_music9_sfx(id9)) SOUND(mm6); } while (0)   /* MM10's, else MM9's, else MM6's */

/* ---- shared (as mm6_wpn10b.c) ---- */
static int can_fire(int k) { return (wpn_buttons_new() & 0x40) && wpn_energy(k) >= 0 && wpn_can_shoot(); }
static int launch(int k, int power, int box, int vx, int vy, int last)
{
    int x, y, right = wpn_player_right();
    wpn_player_pos(&x, &y);
    const int s = wpn_spawn(k, 0, x + (right ? 21 : -21), y + 1, right, (uint8_t)(0xE0 | power), box, 1, last);
    if (s > 0) wpn_set_speed(s, right ? vx : -vx, vy);
    return s;
}
static int strike(int t, uint8_t shot)                 /* 0 = shielded (a deflecting object gets the hit too) */
{
    if (t >= 8 && (R(O_CLASS + t) >> 4) == 6) { W(O_INBOX + t, shot); mm6_coop_hit(t); return 0; }
    return wpn_hit(t, shot);
}
static int off_screen(const Shot *o, int m) { const int y = wpx(o->y); return !wpn_on_screen_x(wpx(o->x), m) || y < -m || y >= 240 + m; }
static void veil(Shot *o) { if (!wpn_on_screen_x(wpx(o->x), 0)) o->hidden = 1; }
static int solid(int x, int y) { return y >= 0 && y < 240 && wpn_solid(x, y); }
static int unequipped(int k) { return !wpn_foe() && wpn_sel_k() != k; }
static int bit_of(int t) { return 1 << (t >= 8 ? t - 8 : 15); }
static void mask_add(uint16_t mask, int t) { const int m = R(mask) | R(mask + 1) << 8 | bit_of(t); W(mask, m); W(mask + 1, m >> 8); }
/* every enemy in the box takes `shot` once (2 bytes at `mask`) */
static void box_hits(int x, int y, int hw, int hh, uint8_t shot, uint16_t mask)
{
    for (int t = wpn_target_box(x, y, hw, hh, 0x15, 0); t >= 0; t = wpn_target_box(x, y, hw, hh, t - 1, 0)) {
        if ((R(mask) | R(mask + 1) << 8) & bit_of(t)) continue;
        mask_add(mask, t);
        strike(t, shot);
    }
}

/* ---- 66 Mirror Buster: phase 0 the mirror, 1 its laser (the enemies it hit: W_MISC, 2 bytes) ---- */
static int mirror_fire(int k)
{
    if (wpn_foe()) return 0;
    if (wpn_find(k, 0, 0) > 0) { if (R(0x97)) W(0x97, 0x10); return 0; }   /* (his arm stays out) */
    if (!can_fire(k) || wpn_count(k, -1)) return 0;
    if (launch(k, 0, wpn_hitbox(8, 18), 0, 0, 7) < 0) return 0;
    PLAY(SE10_M_BUSTER, SE9_JEWEL, 0x23);
    return 1;
}
/* An enemy's shot, by what MM6 has of it: contact only (class $D) and no larger than 16 x 16, or one that can be shot (class 1) with 1 hp,
 * no larger than 12 x 12 and not from the stage's list ($03FC: something made it); but mm6_en9x_mirror first */
static int is_shot(int t)
{
    const int own = mm6_en9x_mirror(t), c = R(O_CLASS + t) >> 4, w = wpn_hb_w(R(O_HITBOX + t)), h = wpn_hb_h(R(O_HITBOX + t));
    if (own >= 0) return own;
    return c == 0xD ? w <= 8 && h <= 8 : c == 1 && w <= 6 && h <= 6 && R(O_INDEX + t) == 0xFF && R(O_HP + t) <= 1;
}
/* A boss's or enemy's shot is blocked (this mirror, Proto Man's shield): it is gone. Three of MM6's Robot Masters stand still until their
 * shots have counted themselves off at their own end ($31:$A2E5, $AA8F, $A6A3), so that is done here. (The crossover's bosses look for
 * their live shots instead.) */
void mm6_weapons_shot_gone(int t)
{
    static const struct { uint8_t shot, boss; uint16_t count; } own[] = {
        {0x91, 0x90, 0x0615},                            /* Blizzard Man's four snowballs */
        {0xB4, 0x98, 0x0615},                            /* Yamato Man's three spear heads */
        {0x96, 0x95, 0x05FF},                            /* Knight Man's mace: back in his hand */
    };
    if (R(O_BANK + t) != 0x39 && R(O_BANK + 8) != 0x39)  /* (39: the crossover's kinds, which use some of these numbers) */
        for (unsigned i = 0; i < sizeof own / sizeof *own; ++i)
            if (R(O_TYPE + t) == own[i].shot && R(O_TYPE + 8) == own[i].boss) W(own[i].count, R(own[i].count) + 1);
    W(O_TYPE + t, 0); W(O_INDEX + t, 0xFF); W(O_HP + t, 0xFF);
}
/* those in the mirror's box are gone: how many */
static int mirror_takes(int x, int y)
{
    int n = 0;
    for (int t = wpn_target_box(x, y, 4, 9, 0x15, 1); t >= 9; t = wpn_target_box(x, y, 4, 9, t - 1, 1)) {
        if (!is_shot(t)) continue;
        mm6_weapons_shot_gone(t);
        ++n;
    }
    return n;
}
static void mirror_shot(Shot *o)
{
    o->nohit = 1; o->shot = 0;
    if (unequipped(K_MIRROR)) { o->fate = 2; return; }
    if (o->phase) {
        o->anim = 2; o->shot = 0xE3;
        o->x += o->vx;
        if (off_screen(o, 24)) { o->fate = 2; return; }
        veil(o);
        box_hits(wpx(o->x), wpx(o->y), 4, 4, 0xE3, W_MISC);
        return;
    }
    int x, y;
    const int demo = R(0x0698) != 0;                     /* the weapon-get demo only taps B: up 40 frames */
    if (demo ? o->timer >= 40 : !(wpn_buttons_held() & 0x40) || !wpn_can_shoot()) { o->fate = 2; return; }
    if (demo && R(0x97)) W(0x97, 0x10);
    wpn_player_pos(&x, &y);
    o->right = wpn_player_right();
    const int d = o->right ? 1 : -1;
    x += 21 * d; ++y;
    o->x = (int32_t)x << 8; o->y = (int32_t)y << 8;
    o->anim = o->timer / 4 & 1;
    o->timer = demo ? o->timer + 1 : (o->timer + 1) & 7;
    if (!wpn_on_screen_x(x, 12)) { o->fate = 2; return; }
    if (!mirror_takes(x + 2 * d, y) || wpn_find(K_MIRROR, 0, 1) > 0) return;
    const int s = wpn_spawn(K_MIRROR, 0, x, y, o->right, 0xE3, wpn_hitbox(9, 9), 1, 7);
    if (s > 0) {
        wpn_set_speed(s, 0x4C0 * d, 0);
        W(0x060D + s, 1);
        wpn_mask_clear(W_MISC);
    }
    PLAY(SE10_M_BUSTER_BEAM, SE9_BAZOOKA, 0x23);
    wpn_use(K_MIRROR, 1);
    if (wpn_energy(K_MIRROR) < 0) o->fate = 2;
}

/* ---- 67 Screw Crusher: phase 0 flies, 1 off a shield ---- */
static int screw_fire(int k)
{
    if (!can_fire(k) || wpn_count(k, -1) >= 4) return 0;
    if (launch(k, 1, wpn_hitbox(12, 12), 0x180, -0x500, 4) < 0) return 0;
    (void)wpn_use_every(k, 8);
    PLAY(SE10_S_CRUSHER, SE9_SHOT, 0x23);
    return 1;
}
static void screw_shot(Shot *o)
{
    o->nohit = 1;
    if (unequipped(K_SCREW)) { o->fate = 2; return; }
    o->x += o->vx;
    if (o->phase) { o->shot = 0; o->anim = o->aux; o->y += o->vy; }
    else {
        o->anim = o->aux = o->timer / 4 & 1;
        o->timer = (o->timer + 1) & 7;
        o->y += o->vy + 0x20;
        if ((o->vy += 0x40) > 0x700) o->vy = 0x700;
    }
    if (!wpn_on_screen_x(wpx(o->x), 16) || wpx(o->y) >= 256 || (o->vy < 0 && wpx(o->y) < -120)) { o->fate = 2; return; }   /* (above the screen it comes down again) */
    veil(o);
    if (o->phase || wpx(o->y) < 0) return;
    const int t = wpn_target_box(wpx(o->x), wpx(o->y), 6, 6, 0x15, 0);
    if (t < 0) return;
    if (strike(t, o->shot)) { o->fate = 2; return; }
    o->phase = 1; o->shot = 0;
    o->vx = o->vx > 0 ? -0x500 : 0x500; o->vy = -0x3C0;
    if (!mm6_music10_sfx(SE10_REFLECT)) (void)mm6_music9_sfx(SE9_REFLECT);
}

/* ---- 68 Ballade Cracker: phase 0 flies, 1 bursts; W_MISC, 2 bytes: the enemies it hit ---- */
static int cracker_fire(int k)
{
    if (!can_fire(k) || wpn_count(k, -1)) return 0;
    const int b = wpn_buttons_held(), up = b & 0x08, down = b & 0x04;
    const int vx = down || (up && (b & 0x03)) ? 0x21F : up ? 0 : 0x300, vy = up ? (vx ? -0x21F : -0x300) : down ? 0x21F : 0;
    if (launch(k, 3, wpn_hitbox(12, 12), vx, vy, 7) < 0) return 0;
    wpn_mask_clear(W_MISC);
    (void)wpn_use_every(k, 2);
    PLAY(SE10_B_CRACKER, SE9_SHOT, 0x23);
    return 1;
}
static void cracker_burst(Shot *o)
{
    const int x = wpx(o->x), y = wpx(o->y);
    o->phase = 1; o->timer = 0; o->vx = o->vy = 0; o->hitbox = wpn_hitbox(32, 32);
    wpn_explode(o);                                      /* MM10's is a ring that grows to 32 px: five of MM6's small ones */
    for (int i = 0; i < 4; ++i) wpn_explosion_at(o->k, x + (i & 1 ? 9 : -9), y + (i & 2 ? 9 : -9));
    PLAY(SE10_B_CRACKER_BLAST, SE9_EXPLOSION, 0x27);
}
static void cracker_shot(Shot *o)
{
    o->nohit = 1;
    if (unequipped(K_CRACKER)) { o->fate = 2; return; }
    if (!o->phase) {
        const int dx = o->vx > 0 ? 6 : o->vx < 0 ? -6 : 0, dy = o->vy > 0 ? 6 : o->vy < 0 ? -6 : 0;
        int x = wpx(o->x), y = wpx(o->y), boom = solid(x, y);   /* (thrown inside a wall) */
        o->anim = o->timer / 5;
        o->timer = (o->timer + 1) % 20;
        if (!boom) {
            o->x += o->vx; o->y += o->vy; x = wpx(o->x); y = wpx(o->y);
            const int t = wpn_target_box(x, y, 6, 6, 0x15, 0);
            if (t >= 0) { (void)strike(t, 0xE3); mask_add(W_MISC, t); boom = 1; }
            else if ((dx && solid(x + dx, y)) || (dy && solid(x, y + dy))) {
                for (int i = 0; i < 8 && ((dx && solid(x + dx, y)) || (dy && solid(x, y + dy))); ++i) { x -= dx / 6; y -= dy / 6; }
                o->x = (int32_t)x << 8; o->y = (int32_t)y << 8;
                boom = 1;
            }
        }
        if (!boom) { if (off_screen(o, 16)) o->fate = 2; else veil(o); return; }
        cracker_burst(o);
    }
    o->anim = -1; o->loop = 0;
    if (++o->timer > 16) { o->fate = 2; return; }
    o->shot = 0xE3;
    if (o->timer > wpn_expl_frames()) o->hidden = 1;
    const int x = wpx(o->x), y = wpx(o->y);
    box_hits(x, y, 16, 16, 0xE3, W_MISC);
    if (!wpn_foe()) mm6_crossover_crash_blast(x - 16, y - 16, x + 16, y + 16);
}

static const WpnDef k_mirror = {mirror_fire, mirror_shot, 1, 0, 0, 0}, k_screw = {screw_fire, screw_shot, 1, 0, 0, 0},
    k_cracker = {cracker_fire, cracker_shot, 1, 0, 0, 0};
const WpnDef *mm6_wpn10_mirror(void) { return &k_mirror; }
const WpnDef *mm6_wpn10_screw(void) { return &k_screw; }
const WpnDef *mm6_wpn10_cracker(void) { return &k_cracker; }

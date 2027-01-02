/* [MM10] The weapons of Mega Man 10's other seven Robot Masters (59-65; Triple Blade: mm6_wpn10.c). Numbers from MM10's DOL
 * (Wii, USA): costs of 28 units, speeds 1/256 px a frame, boxes w x h. All start 21 px ahead of Mega Man, 11 px above his feet.
 * Shot power = the shot byte's nibble. An enemy that a shot kills does not stop it.
 * 59 Water Shield (cost 4, one, power 2): eight bubbles 20 px round Mega Man, one more every 8 frames, 4/256 of a turn a frame. From
 *    frame 72 on B lets it go: its middle stays, it turns half as fast and grows 4 px a frame. A bubble pops on what it hits.
 * 60 Chill Spike (1, one): $200 on, $100 up, gravity $30. Power 1, box 13 x 8; an enemy that survives breaks it and is frozen for 240 frames. On terrain it
 *    freezes for 150 frames: ice of power 3, 22 x 8 on a floor or under a ceiling, 8 x 21 on a wall. Broken: three shards.
 * 61 Commando Bomb (3, one): $300; Up / Down turn it after 8 frames, Left / Right again 8 later. Power 1; on terrain five pairs of
 *    flames run along the surface, one every 4 frames, 4 to 36 px out, power 4, each side as far as the surface goes.
 * 62 Thunder Wool (4, two): a cloud (power 1, 14 x 14) that drifts up; after 90 frames, or as soon as it sinks, it stays for 120 with
 *    lightning down to the floor (at most 192 px, 6 wide, power 4, again after 60). An enemy that survives the cloud ends it.
 * 63 Rebound Striker (2, two): $3C0, with Up / Down at 45 degrees. Each bounce is 17/16 faster and 1 stronger (from 2), the sixth
 *    ends it; level, it goes up at 45 degrees from its first wall. A shield is a bounce too.
 * 64 Wheel Cutter (1, three, power 2): in his hand while B is held (8 frames or more), where it carries him up a wall ($400).
 *    Let go it falls, hops, rolls faster and faster ($1C, at most $400), climbs walls and comes down behind them; 240 frames.
 * 65 Solar Blaze (2, one, power 3): a ball, $380 slowing by $20; 30 frames after it stops, or on an enemy that survives, it
 *    splits into two arcs, $4C0 to both sides, 8 x 22.
 * Tables: power and boxes $802EEC30 on; code $8007B400 (59), $8007C390 (60), $8007DA98 (61), $8007F68C (62), $80080BD0 (63),
 * $80081DD8 (64), $800B4C48 (65).
 * Differences: a lasting box (ice, flames, lightning, arcs) hits an enemy once, as MM6's enemies have no frames of mercy; the
 * shards' speeds are by eye; the arcs leave out the enemy that split the ball. The Copy Robot (wpn_foe) cannot use 59, 61, 62 and
 * 64: their pictures are drawn for Mega Man's side only, or they need his buttons. */
#include "mm6_weapons_ai.h"
#include "mm6_coop.h"
#include "mm6_stats.h"
#include "mm6_music9.h"
#include "mm6_music10.h"
#include "mm6_crossover.h"                            /* walls that bombs break */
#include "mm6_enemies.h"
#include "mm6_weapons.h"
int b2w_slot_boss(int t);                             /* mm6_boss2w.c */
#include <math.h>
#include <stdlib.h>

enum { O_TYPE = 0x03A0, O_HP = 0x03E5, O_INDEX = 0x03FC, O_XPAGE = 0x046F, O_X = 0x0486, O_YPAGE = 0x04B4, O_Y = 0x04CB, O_YSUB = 0x04E2,
       O_INBOX = 0x056C, O_FLAGS = 0x03B7, O_CLASS = 0x0583, O_HITBOX = 0x059A, P_VYSUB = 0x05B1, P_VY = 0x05C8, O_PHASE = 0x060D, O_TIMER = 0x0624, BOSS_BAR = 0x0642 };
#define K_SHIELD 59
#define K_SPIKE 60
#define K_BOMB 61
#define K_WOOL 62
#define K_BALL 63
#define K_WHEEL 64
#define K_BLAZE 65
#define PLAY(id10, id9, mm6) do { if (!mm6_music10_sfx(id10) && !mm6_music9_sfx(id9)) SOUND(mm6); } while (0)   /* MM10's, else MM9's, else MM6's */

/* ---- shared ---- */
static int pressed(void) { return wpn_buttons_new() & 0x40; }
static int launch(int k, int power, int box, int vx, int vy, int last)
{
    int x, y, right = wpn_player_right();
    wpn_player_pos(&x, &y);
    int s = wpn_spawn(k, 0, x + (right ? 21 : -21), y + 1, right, (uint8_t)(0xE0 | power), box, 1, last);
    if (s > 0) wpn_set_speed(s, right ? vx : -vx, vy);
    return s;
}
static int can_fire(int k) { return pressed() && wpn_energy(k) >= 0 && wpn_can_shoot(); }
static int strike(int t, uint8_t shot)                 /* (as mm6_wpn9.c: a deflecting object gets the hit too; 0 = shielded) */
{
    if (t >= 8 && (R(O_CLASS + t) >> 4) == 6) { W(O_INBOX + t, shot); mm6_coop_hit(t); return 0; }
    return wpn_hit(t, shot);
}
static int killed(int t) { return t >= 8 && (!R(O_TYPE + t) || !R(O_CLASS + t) || R(O_TYPE + t) == 0x17); }
static int off_screen(const Shot *o, int m) { int y = wpx(o->y); return !wpn_on_screen_x(wpx(o->x), m) || y < -m || y >= 240 + m; }
/* past the screen's edge a sprite would come back on the other side: hidden while a shot may still return */
static void veil(Shot *o) { if (!wpn_on_screen_x(wpx(o->x), 0)) o->hidden = 1; }
static int solid(int x, int y) { return y >= 0 && y < 240 && wpn_solid(x, y); }
static void tink(void) { if (!mm6_music10_sfx(SE10_REFLECT)) (void)mm6_music9_sfx(SE9_REFLECT); }
static int unequipped(int k) { return !wpn_foe() && wpn_sel_k() != k; }
static void put_x(Shot *o, int x) { o->x = (int32_t)x << 8; }
static void put_y(Shot *o, int y) { o->y = (int32_t)y << 8; }
enum { NONE, SURVIVED, SHIELDED };
/* a flying shot's hits: what it hit a frame ago (o->aux low bits: slot + 1) is still there = SURVIVED; else a new hit */
static int flying_hit(Shot *o, int hw, int hh)
{
    int was = o->aux & 0x1F;
    if (was) { o->aux &= ~0x1F; if (!killed(was - 1)) return SURVIVED; }
    int t = wpn_target_box(wpx(o->x), wpx(o->y), hw, hh, 0x15, 0);
    if (t < 0) return NONE;
    if (!strike(t, o->shot)) return SHIELDED;
    if (t < 8) return SURVIVED;
    o->aux |= t + 1;
    return NONE;
}
/* every enemy in the box takes `shot` once (2 bytes at `mask`) */
static void box_hits(int x, int y, int hw, int hh, uint8_t shot, uint16_t mask)
{
    int m = R(mask) | R(mask + 1) << 8;
    for (int t = wpn_target_box(x, y, hw, hh, 0x15, 0); t >= 0; t = wpn_target_box(x, y, hw, hh, t - 1, 0)) {
        int b = t >= 8 ? t - 8 : 15;
        if (m >> b & 1) continue;
        m |= 1 << b;
        strike(t, shot);
    }
    W(mask, m); W(mask + 1, m >> 8);
}
static int swallow(int x, int y, int hw, int hh)       /* (as mm6_wpn9.c: small enemy shots in the box go) */
{
    int n = 0;
    if (wpn_foe() || R(BOSS_BAR)) return 0;
    for (int t = wpn_target_box(x, y, hw, hh, 0x15, 1); t >= 8; t = wpn_target_box(x, y, hw, hh, t - 1, 1)) {
        if ((R(O_CLASS + t) >> 4) != 0xD || wpn_hb_w(R(O_HITBOX + t)) > 8 || wpn_hb_h(R(O_HITBOX + t)) > 8) continue;
        W(O_TYPE + t, 0); W(O_INDEX + t, 0xFF); W(O_HP + t, 0xFF);
        ++n;
    }
    return n;
}
/* the small explosion that ends a shot (phase 15) */
#define ENDING 15
static void end_shot(Shot *o) { o->phase = ENDING; o->timer = 0; o->vx = o->vy = 0; o->shot = 0; o->nohit = 1; wpn_explode(o); }
static int ending(Shot *o)
{
    if (o->phase != ENDING) return 0;
    o->nohit = 1; o->anim = -1; o->loop = 0;
    if (++o->timer >= wpn_expl_frames()) o->fate = 2;
    return 1;
}
static int slot_x(int s) { return R(O_XPAGE + s) << 8 | R(O_X + s); }

/* ---- 59 Water Shield: one unseen shot, its middle; timer = the angle, phase 0 round Mega Man, 1 let go ---- */
enum { WS_GONE = W_MISC, WS_POP, WS_TICKS, WS_RADIUS, WS_AGE };   /* bubbles gone / popping (bits), the pop's frames left */
static int shield_fire(int k)
{
    if (!pressed() || wpn_foe() || !wpn_can_shoot()) return 0;
    int s = wpn_find(k, 0, -1), x, y;
    if (s > 0) {
        if (R(O_PHASE + s) || R(WS_AGE) < 72) return 0;
        W(O_PHASE + s, 1);
        PLAY(SE10_W_SHIELD_THROW, SE9_JEWEL, 0x23);
        mm6_stats_same();
        return 1;
    }
    if (wpn_energy(k) < 0) return 0;
    wpn_player_pos(&x, &y);
    s = wpn_spawn(k, 0, x, y + 1, wpn_player_right(), 0xE2, wpn_hitbox(8, 8), 1, 7);
    if (s < 0) return 0;
    W(O_TIMER + s, wpn_player_right() ? 0 : 0x80);
    W(WS_GONE, 0); W(WS_POP, 0); W(WS_TICKS, 0); W(WS_RADIUS, 20); W(WS_AGE, 0);
    wpn_use(k, 4);
    PLAY(SE10_W_SHIELD, SE9_JEWEL, 0x23);
    return 1;
}
static void bubble_at(int i, int angle, int right, int cx, int cy, int *x, int *y)
{
    double a = (angle + (right ? 32 : -32) * i) * 6.283185307179586 / 256;
    *x = cx + (int)lround(cos(a) * R(WS_RADIUS)); *y = cy + (int)lround(sin(a) * R(WS_RADIUS));
}
static void shield_shot(Shot *o)
{
    o->nohit = 1; o->hidden = 1; o->shot = 0;
    if (unequipped(K_SHIELD)) { o->fate = 2; return; }
    int gone = R(WS_GONE), pop = R(WS_POP), age = R(WS_AGE), hit = 0;
    if (R(WS_TICKS)) { W(WS_TICKS, R(WS_TICKS) - 1); if (!R(WS_TICKS)) pop = 0; }
    if (age < 72) W(WS_AGE, ++age);
    o->timer = (o->timer + (o->right ? -1 : 1) * (o->phase ? 2 : 4)) & 0xFF;
    if (o->phase) { int r = R(WS_RADIUS) + 4; if (r > 255) { o->fate = 2; return; } W(WS_RADIUS, r); }
    else { int x, y; wpn_player_pos(&x, &y); put_x(o, x); put_y(o, y + 1); }
    for (int i = 0; i < 8; ++i) {
        int x, y;
        if ((gone >> i & 1) || age <= 8 * i) continue;
        bubble_at(i, o->timer, o->right, wpx(o->x), wpx(o->y), &x, &y);
        if (o->phase && (!wpn_on_screen_x(x, 8) || y < -8 || y >= 248)) { gone |= 1 << i; continue; }
        int t = wpn_target_box(x, y, 4, 4, 0x15, 0);
        if (t >= 0) { if (hit >> t & 1) continue; hit |= 1 << t; strike(t, 0xE2); }
        else if (!swallow(x, y, 4, 4)) continue;
        gone |= 1 << i; pop |= 1 << i; W(WS_TICKS, 4);
    }
    W(WS_GONE, gone); W(WS_POP, pop);
    if (gone == 0xFF && !pop) o->fate = 2;
}
static void shield_draw(void)
{
    int s = wpn_find(K_SHIELD, 0, -1), gone = R(WS_GONE), pop = R(WS_POP), age = R(WS_AGE);
    if (s < 0) return;
    for (int i = 0; i < 8; ++i) {
        int x, y;
        if (age <= 8 * i || ((gone >> i & 1) && !(pop >> i & 1))) continue;
        bubble_at(i, R(O_TIMER + s), (R(0x03B7 + s) & 0x40) != 0, slot_x(s), R(O_Y + s), &x, &y);
        wpn_draw_frame(K_SHIELD, 0, pop >> i & 1, x, y, 0);
    }
}

/* ---- 60 Chill Spike: phase 0 flies, 1 ice, 2 a shard (aux = its picture) ---- */
enum { CS_ON = W_MISC, CS_MASK };                      /* what the ice stands on: 1 floor, 2 ceiling, 3 wall; hit mask (2 bytes) */
static int spike_fire(int k)
{
    if (!can_fire(k) || wpn_find(k, 0, 0) > 0 || wpn_find(k, 0, 1) > 0) return 0;
    if (launch(k, 1, wpn_hitbox(13, 8), 0x200, -0x100, 7) < 0) return 0;
    W(CS_ON, 0);
    wpn_use(k, 1);
    PLAY(SE10_C_SPIKE, SE9_SHOT, 0x23);
    return 1;
}
static void spike_break(Shot *o)
{
    static const int16_t v[3][2] = {{0, -0x300}, {-0x100, -0x200}, {0x100, -0x200}};
    PLAY(SE10_EM_ICE_BREAK, SE9_REFLECT, 0x27);
    for (int i = 1; i < 3; ++i) {
        int s = wpn_spawn(o->k, 0, wpx(o->x), wpx(o->y), i & 1, 0, 0x05, 1, 7);
        if (s < 0) break;
        wpn_set_speed(s, v[i][0], v[i][1]);
        W(O_PHASE + s, 2); W(O_HP + s, i & 1);
    }
    o->phase = 2; o->aux = 0; o->vx = v[0][0]; o->vy = v[0][1]; o->anim = 7; o->shot = 0;
}
static void spike_stick(Shot *o, int on)
{
    o->phase = 1; o->timer = 0; o->aux = 0; o->vx = o->vy = 0;
    W(CS_ON, on); wpn_mask_clear(CS_MASK);
    o->anim = on == 1 ? 3 : on == 2 ? 9 : 5;
    PLAY(SE10_C_SPIKE_STICK, SE9_CONGEAL, 0x23);
}
/* an enemy that lives through the flying spike stands still for 240 frames (MM10: the hit routines of about 20 kinds look for
 * weapon 5, e.g. $800976A4; their frozen state $80097E3C). Here as Ice Slasher's freeze: any enemy, no boss; it does not fall. */
static void spike_freeze(int t)
{
    const int st = mm6_crossover_current();
    if (t < 8 || wpn_foe() || R(BOSS_BAR) || b2w_slot_boss(t) >= 0) return;
    if (st >= 0 && mm6_enemies_boss_type(st) >= 0 && R(O_TYPE + t) == mm6_enemies_boss_type(st)) return;
    mm6_weapons_mm1_freeze(t, 240);
    W(O_FLAGS + t, R(O_FLAGS + t) & ~1);                 /* (it was in the hit's blink: shown again, as MM10 does) */
    PLAY(SE10_FREEZE, SE9_CONGEAL, 0x23);
}
static void spike_shot(Shot *o)
{
    int x = wpx(o->x), y = wpx(o->y), d = o->right ? 1 : -1;
    o->nohit = 1;
    if (unequipped(K_SPIKE)) { o->fate = 2; return; }
    if (o->phase == 2) {
        o->shot = 0; o->anim = 7 + (o->aux & 1);
        o->vy += 0x40; o->x += o->vx; o->y += o->vy;
        if (off_screen(o, 8)) o->fate = 2;
        return;
    }
    if (o->phase == 1) {
        int on = R(CS_ON), held = 0;
        for (int i = -8; i <= 8; i += 8) held |= on == 3 ? solid(x + d * 10, y + i) : solid(x + i, on == 1 ? y + 10 : y - 11);
        if (++o->timer > 150 || !held) { spike_break(o); return; }
        if (o->timer <= 3) return;
        o->anim = on == 1 ? 4 : on == 2 ? 10 : 6; o->shot = 0xE3;
        if (on == 3) box_hits(x, y, 4, 10, 0xE3, CS_MASK); else box_hits(x, y + (on == 1 ? 1 : -1), 11, 4, 0xE3, CS_MASK);
        return;
    }
    const int struck = (o->aux & 0x1F) - 1, hit = flying_hit(o, 6, 4);
    if (hit) { if (hit == SURVIVED && struck >= 8) spike_freeze(struck); spike_break(o); return; }
    o->anim = o->timer++ / 4 % 3;
    if (o->timer >= 12) o->timer = 0;
    if (solid(x, y)) { spike_break(o); return; }        /* (thrown inside a wall) */
    if ((o->vy += 0x30) > 0x700) o->vy = 0x700;
    o->x += o->vx; x = wpx(o->x);
    if (solid(x + d * 8, y)) { while (solid(x + d * 8, y)) x -= d; put_x(o, x); spike_stick(o, 3); return; }
    o->y += o->vy; y = wpx(o->y);
    if (o->vy > 0 && solid(x, y + 8)) { while (solid(x, y + 8)) --y; put_y(o, y); spike_stick(o, 1); return; }
    if (o->vy < 0 && solid(x, y - 9)) { while (solid(x, y - 9)) ++y; put_y(o, y); spike_stick(o, 2); return; }
    if (off_screen(o, 8)) o->fate = 2;
}
static int spike_set(void) { int on = R(CS_ON); return on == 3 ? 2 : on ? 1 : 0; }

/* ---- 61 Commando Bomb: phase 0 flies, 1 its flames (x, y = the point on the surface) ---- */
enum { CB_WAY = W_MISC, CB_TURNS, CB_WAIT, CB_ON, CB_MASK, CB_ENDS = W_MISC + 6 };   /* way 0 level, 1 up, 2 down; the surface is 0 below,
                                                                 * 1 above, 2 right, 3 left; flames on the left / up side (low nibble) and the other */
static const uint8_t k_flame_pic[4] = {0, 3, 2, 1}, k_flame_len[4] = {16, 40, 25, 8}, k_flame_wide[4] = {6, 8, 8, 6};
static int bomb_fire(int k)
{
    if (!can_fire(k) || wpn_foe() || wpn_count(k, -1)) return 0;
    if (launch(k, 1, wpn_hitbox(8, 8), 0x300, 0, 7) < 0) return 0;
    W(CB_WAY, 0); W(CB_TURNS, 0); W(CB_WAIT, 8);
    wpn_use(k, 3);
    PLAY(SE10_C_BOMB, SE9_BAZOOKA, 0x23);
    return 1;
}
static void bomb_steer(Shot *o)
{
    int b = wpn_buttons_held(), n = R(CB_TURNS);
    if (R(CB_WAIT)) { W(CB_WAIT, R(CB_WAIT) - 1); return; }
    if (n == 0 && (b & 0x0C)) { o->vx = 0; o->vy = b & 0x08 ? -0x300 : 0x300; W(CB_WAY, b & 0x08 ? 1 : 2); }
    else if (n == 1 && (b & 0x03)) { o->vy = 0; o->right = b & 1; o->vx = o->right ? 0x300 : -0x300; W(CB_WAY, 0); }
    else return;
    W(CB_TURNS, n + 1); W(CB_WAIT, 8);
    wpn_explosion_at(o->k, wpx(o->x), wpx(o->y));       /* (its puff) */
    PLAY(SE10_C_BOMB_TURN, SE9_BAZOOKA, 0);
}
static void flame_at(int on, int x, int y, int i, int side, int *fx, int *fy)   /* flame i's foot */
{
    int d = (4 + 8 * i) * side;
    *fx = on < 2 ? x + d : x; *fy = on < 2 ? y : y + d;
}
static void bomb_shot(Shot *o)
{
    o->nohit = 1;
    if (ending(o)) return;
    if (unequipped(K_BOMB)) { o->fate = 2; return; }
    if (!o->phase) {
        /* (MM2's Crash Bomber walls first: shots bounce off those, this one breaks them and flies on) */
        const int broke = mm6_crossover_crash_blast(wpx(o->x) - 8, wpx(o->y) - 8, wpx(o->x) + 8, wpx(o->y) + 8);
        int hit = broke ? 0 : flying_hit(o, 4, 4);
        if (hit) { end_shot(o); return; }
        bomb_steer(o);
        o->anim = R(CB_WAY);
        const int dx = o->vx > 0 ? 1 : o->vx < 0 ? -1 : 0, dy = o->vy > 0 ? 1 : o->vy < 0 ? -1 : 0;
        o->x += o->vx; o->y += o->vy;
        int x = wpx(o->x), y = wpx(o->y);
        mm6_crossover_crash_blast(x - 8, y - 8, x + 8, y + 8);
        if (!solid(x + dx * 6, y + dy * 6)) { veil(o); if (off_screen(o, 32)) o->fate = 2; return; }
        x += dx * 6; y += dy * 6;
        for (int i = 0; i < 32 && solid(x, y); ++i) { x -= dx; y -= dy; }
        o->x = (int32_t)x << 8; o->y = (int32_t)y << 8;       /* the last free pixel */
        o->phase = 1; o->timer = 0; o->vx = o->vy = 0; o->shot = 0; o->anim = -1; o->hidden = 1;
        W(CB_ON, dy > 0 ? 0 : dy < 0 ? 1 : dx > 0 ? 2 : 3); W(CB_ENDS, 0x55); wpn_mask_clear(CB_MASK);
        PLAY(SE10_C_BOMB_BLAST, SE9_BAZOOKA, 0x23);
        return;
    }
    const int on = R(CB_ON), x = wpx(o->x), y = wpx(o->y), ox = on == 2 ? -1 : on == 3 ? 1 : 0, oy = on == 0 ? -1 : on == 1 ? 1 : 0;   /* ox, oy: away from it */
    o->hidden = 1; o->shot = 0;
    for (int i = 0; i < 5; ++i) for (int side = 0; side < 2; ++side) {
        int t = o->timer - 4 * i, ends = R(CB_ENDS), n = ends >> (4 * side) & 15, fx, fy;
        if (t < 0 || t >= 8 || i >= n) continue;
        flame_at(on, x, y, i, side ? 1 : -1, &fx, &fy);
        if (!t && (solid(fx, fy) || !solid(fx - 4 * ox, fy - 4 * oy))) { W(CB_ENDS, side ? (ends & 15) | i << 4 : (ends & 0xF0) | i); continue; }
        int p = t / 2, len = k_flame_len[p], wide = k_flame_wide[p], cx = fx + ox * len / 2, cy = fy + oy * len / 2, hw = (ox ? len : wide) / 2, hh = (ox ? wide : len) / 2;
        box_hits(cx, cy, hw, hh, 0xE4, CB_MASK);
        mm6_crossover_crash_blast(cx - hw - 4, cy - hh - 4, cx + hw + 4, cy + hh + 4);
    }
    if (++o->timer >= 24) o->fate = 2;
}
static void bomb_draw(void)
{
    int s = wpn_find(K_BOMB, 0, 1), on = R(CB_ON);
    if (s < 0) return;
    for (int i = 0; i < 5; ++i) for (int side = 0; side < 2; ++side) {
        int t = R(O_TIMER + s) - 1 - 4 * i, fx, fy;
        if (t < 0 || t >= 8 || i >= (R(CB_ENDS) >> (4 * side) & 15)) continue;
        flame_at(on, slot_x(s), R(O_Y + s), i, side ? 1 : -1, &fx, &fy);
        wpn_draw_frame(K_BOMB, 0, (on == 0 ? 3 : on == 1 ? 11 : 7) + k_flame_pic[t / 2], fx, fy, on == 3);
    }
}
static int bomb_set(void) { return wpn_find(K_BOMB, 0, 1) > 0; }

/* ---- 62 Thunder Wool: slots 1-2; phase 0 drifts, 1 lightning; timer counts down. aux $20 = it sinks, $40 = it met a ceiling;
 * W_MISC: 2 bytes a slot, the enemies its lightning hit ---- */
static int wool_fire(int k)
{
    if (!can_fire(k) || wpn_foe() || wpn_count(k, -1) >= 2) return 0;
    int s = launch(k, 1, wpn_hitbox(14, 14), 0x80, 0, 2);
    if (s < 0) return 0;
    W(O_TIMER + s, 90);
    wpn_use(k, 4);
    PLAY(SE10_T_WOOL, SE9_SHOT, 0x23);
    return 1;
}
static int bolt_len(int x, int y)                      /* from 8 px under the cloud to the floor */
{
    int n = 0;
    while (n < 192 && y + 8 + n < 240 && !solid(x, y + 8 + n)) ++n;
    return n;
}
static int striking(void) { return wpn_find(K_WOOL, 0, 1) > 0; }
static void wool_shot(Shot *o)
{
    static const uint8_t drift[4] = {0, 2, 1, 3}, storm[4] = {0, 4, 1, 5};
    int x = wpx(o->x), y = wpx(o->y), hit;
    o->nohit = 1;
    if (ending(o)) return;
    if (unequipped(K_WOOL) || off_screen(o, 8)) { o->fate = 2; return; }
    if ((hit = flying_hit(o, 7, 7)) != NONE) { if (hit == SHIELDED) tink(); end_shot(o); return; }
    if (o->phase) {
        uint16_t mask = (uint16_t)(W_MISC + 2 * (o->slot - 1));
        o->anim = storm[o->timer / 3 & 3];
        if (o->timer == 60) wpn_mask_clear(mask);
        int n = bolt_len(x, y);
        if (n) box_hits(x, y + 8 + n / 2, 3, n / 2, 0xE4, mask);
        if (!o->timer--) { o->timer = 0; o->fate = 2; }
        return;
    }
    const int d = o->vx > 0 ? 1 : -1;
    if (o->timer < 60) o->vx = o->vx * 250 / 256;
    o->x += o->vx; x = wpx(o->x);
    if (o->vx && (solid(x + d * 7, y - 6) || solid(x + d * 7, y + 6))) {
        for (int i = 0; i < 8 && (solid(x + d * 7, y - 6) || solid(x + d * 7, y + 6)); ++i) x -= d;
        put_x(o, x); o->vx = 0;
    }
    if (!(o->aux & 0x40)) {
        if (o->aux & 0x20) o->vy += 8;
        else if ((o->vy -= 0x10) <= -0x200) { o->vy = -0x200; o->aux |= 0x20; }
        if ((o->aux & 0x20) && o->vy > 0) o->timer = 0;
        o->y += o->vy; y = wpx(o->y);
        if (y < 8 || solid(x - 6, y - 8) || solid(x + 6, y - 8)) {   /* (the picture's top is a ceiling too: user, F9 report 063816) */
            if (y < 8) y = 8;
            for (int i = 0; i < 8 && (solid(x - 6, y - 8) || solid(x + 6, y - 8)); ++i) ++y;
            put_y(o, y); o->vx = o->vy = 0; o->aux |= 0x40;
        }
    }
    if (!o->timer) {
        o->phase = 1; o->timer = 120; o->vx = o->vy = 0; o->anim = 0;
        wpn_mask_clear((uint16_t)(W_MISC + 2 * (o->slot - 1)));
        PLAY(SE10_T_WOOL_BOLT, SE9_SHOT, 0x23);
        return;
    }
    o->anim = o->timer >= 45 ? o->timer / 8 & 1 : drift[o->timer / 3 & 3];
    if (o->anim >= 2 && striking()) o->anim += 4;       /* (the tile set with the lightning has one of the sparks) */
    --o->timer;
}
static void wool_draw(void)
{
    for (int s = 1; s <= 2; ++s) {
        if (!wpn_mine(s) || R(O_PHASE + s) != 1 || (wpn_find(K_WOOL, 0, 1) != s && !(s == 2 && wpn_count(K_WOOL, -1) == 2))) continue;
        int x = slot_x(s), y = R(O_Y + s), n = bolt_len(x, y), turn = R(O_TIMER + s) / 3 & 1;
        if (n) wpn_draw_frame(K_WOOL, 0, 8 + turn, x, y + 8 + n, 0);
        for (int i = 0; 8 * i < n; ++i)
            wpn_oam(x - 4 - wpn_cam_x(), y + 8 + 8 * i, 0x71 + 9 + (turn ? 3 - (i & 3) : i & 3), turn ? 0xC0 : 0);   /* tiles 8-11; upside down */
    }
}

/* ---- 63 Rebound Striker: phase = its bounces; W_MISC + slot - 1: frames until a shield turns it again ---- */
static int ball_fire(int k)
{
    if (!can_fire(k) || wpn_count(k, -1) >= 2) return 0;
    int b = wpn_buttons_held() & 0x0C, v = b ? 0x3C0 * 181 / 256 : 0x3C0;
    int s = launch(k, 2, wpn_hitbox(12, 12), v, b & 0x08 ? -v : b ? v : 0, 7);
    if (s < 0) return 0;
    W(W_MISC + s - 1, 0);
    wpn_use(k, 2);
    PLAY(SE10_R_STRIKER, SE9_SHOT, 0x23);
    return 1;
}
static int ball_bounce(Shot *o)                        /* 1 = that was the sixth */
{
    if (++o->phase >= 6) { end_shot(o); return 1; }
    o->vx = o->vx * 17 / 16; o->vy = o->vy * 17 / 16;
    PLAY(SE10_R_STRIKER, SE9_SHOT, 0x23);
    return 0;
}
static int ball_side(int x, int y, int d) { return solid(x + d * 6, y - 5) || solid(x + d * 6, y + 5); }
static int ball_end(int x, int y, int d) { return solid(x - 5, y + d * 6) || solid(x + 5, y + d * 6); }
static void ball_shot(Shot *o)
{
    static const uint8_t pic[3][4] = {{0, 2, 1, 3}, {0, 1, 2, 3}, {6, 4, 7, 5}};
    o->nohit = 1;
    if (ending(o)) return;
    if (unequipped(K_BALL)) { o->fate = 2; return; }
    ++o->timer;
    o->anim = o->phase >= 4 ? pic[2][o->timer / 2 & 3] : o->phase >= 2 ? pic[1][o->timer / 2 & 3] : pic[0][o->timer / 4 & 3];
    int d = o->vx > 0 ? 1 : -1, x, y = wpx(o->y);
    o->x += o->vx; x = wpx(o->x);
    if (o->vx && ball_side(x, y, d)) {
        for (int i = 0; i < 12 && ball_side(x, y, d); ++i) x -= d;
        put_x(o, x);
        if (!o->vy) { o->vy = -abs(o->vx) * 181 / 256; o->vx = o->vx * 181 / 256; }
        o->vx = -o->vx; o->right = o->vx > 0;
        if (ball_bounce(o)) return;
    }
    d = o->vy > 0 ? 1 : -1;
    o->y += o->vy; y = wpx(o->y);
    if (o->vy && ball_end(x, y, d)) {
        for (int i = 0; i < 12 && ball_end(x, y, d); ++i) y -= d;
        put_y(o, y); o->vy = -o->vy;
        if (ball_bounce(o)) return;
    }
    if (off_screen(o, 16)) { o->fate = 2; return; }
    veil(o);
    o->shot = (uint8_t)(0xE2 + o->phase);
    uint16_t wait = (uint16_t)(W_MISC + o->slot - 1);
    if (R(wait)) { W(wait, R(wait) - 1); return; }
    int hit = flying_hit(o, 6, 6);
    if (hit == SURVIVED) end_shot(o);
    else if (hit == SHIELDED) { o->vx = -o->vx; o->vy = -o->vy; o->right = o->vx > 0; W(wait, 8); (void)ball_bounce(o); }
}

/* ---- 64 Wheel Cutter: slots 1-3; timer = its life; W_MISC + slot - 1 = frames to wait / hop. W_CHARGE = it takes him up now ---- */
enum { WH_HELD, WH_FALL, WH_HOP, WH_ROLL, WH_WAIT, WH_CLIMB, WH_THROWN };
static void wheel_lift(void)
{
    int x, y;
    if (!R(W_CHARGE)) return;
    W(W_CHARGE, 0);
    if (!wpn_can_shoot()) return;
    if (R(0x94) == 7) { W(P_VY, 0xFC); W(P_VYSUB, 0); return; }          /* in the air: 4 px a frame up */
    wpn_player_pos(&x, &y);
    for (int i = 0; i < 4 && y > 16 && !solid(x - 6, y - 12) && !solid(x + 6, y - 12); ++i) --y;   /* on the floor: off it */
    W(O_Y, y); W(O_YSUB, 0);
}
static int wheel_fire(int k)
{
    int s = wpn_find(k, 0, WH_HELD);
    if (wpn_foe()) return 0;
    wheel_lift();
    if (s > 0) { if (R(0x97)) W(0x97, 0x10); return 0; }                 /* (his arm stays out) */
    if (!can_fire(k) || wpn_count(k, -1) >= 3) return 0;
    if ((s = launch(k, 2, wpn_hitbox(12, 12), 0, 0, 3)) < 0) return 0;
    W(O_TIMER + s, 240); W(W_MISC + s - 1, 8);
    wpn_use(k, 1);
    PLAY(SE10_W_CUTTER, SE9_SHOT, 0x23);
    return 1;
}
static int wheel_side(int x, int y, int d) { return solid(x + d * 6, y - 5) || solid(x + d * 6, y + 5); }
static int wheel_floor(int x, int y) { return solid(x - 5, y + 6) || solid(x + 5, y + 6); }
static int wheel_roof(int x, int y) { return solid(x - 5, y - 7) || solid(x + 5, y - 7); }
static int wheel_wall(Shot *o, int d)                  /* moves it; 1 = it met a wall that way */
{
    int x, y = wpx(o->y);
    o->x += o->vx; x = wpx(o->x);
    if (!o->vx || !wheel_side(x, y, d)) return 0;
    for (int i = 0; i < 8 && wheel_side(x, y, d); ++i) x -= d;
    put_x(o, x); o->vx = 0;
    return 1;
}
static void wheel_shot(Shot *o)
{
    uint16_t cnt = (uint16_t)(W_MISC + o->slot - 1);
    int x, y, d = o->right ? 1 : -1, hit;
    o->nohit = 1;
    if (ending(o)) return;
    if (unequipped(K_WHEEL)) { o->fate = 2; return; }
    o->anim = R(0xF3) / 3 & 1;
    if (o->phase == WH_THROWN) { o->x += o->vx; o->y += o->vy; if (off_screen(o, 6)) o->fate = 2; return; }
    if (o->phase == WH_HELD) {
        wpn_player_pos(&x, &y);
        o->right = wpn_player_right(); d = o->right ? 1 : -1;
        put_x(o, x + 21 * d); put_y(o, y + 1);
        if (R(cnt)) W(cnt, R(cnt) - 1);
        if (solid(x + 21 * d, y + 1) && solid(x + 9 * d, y + 2)) W(W_CHARGE, 1);
        if (!(wpn_buttons_held() & 0x40) && !R(cnt)) {
            x += 21 * d; ++y;
            if (wheel_side(x, y, 1) || wheel_side(x, y, -1)) { end_shot(o); return; }
            o->phase = WH_FALL; o->vx = o->vy = 0;
        }
    } else {
        if (o->phase != WH_WAIT && !--o->timer) { end_shot(o); return; }
        switch (o->phase) {
        case WH_FALL:
            (void)wheel_wall(o, o->vx > 0 ? 1 : -1);
            if ((o->vy += 0x40) > 0x400) o->vy = 0x400;
            o->y += o->vy; x = wpx(o->x); y = wpx(o->y);
            if (o->vy < 0 && wheel_roof(x, y)) { end_shot(o); return; }
            if (o->vy > 0 && wheel_floor(x, y)) {
                for (int i = 0; i < 8 && wheel_floor(x, y); ++i) --y;
                put_y(o, y); o->phase = WH_HOP; o->vy = 0; o->vx = o->vx * 2 / 3; W(cnt, 2);
            }
            break;
        case WH_HOP:
            if (R(cnt)) { o->vy = -(R(cnt) << 8); W(cnt, R(cnt) - 1); } else o->vy += 0x40;
            o->vx += d * 0x0E;
            (void)wheel_wall(o, d);
            o->y += o->vy; x = wpx(o->x); y = wpx(o->y);
            if (o->vy > 0 && wheel_floor(x, y)) {
                for (int i = 0; i < 8 && wheel_floor(x, y); ++i) --y;
                put_y(o, y); o->phase = WH_ROLL; o->vy = 0;
                PLAY(SE10_W_CUTTER_LAND, SE9_PLUG, 0);
            }
            break;
        case WH_ROLL:
            if (abs(o->vx += d * 0x1C) > 0x400) o->vx = d * 0x400;
            if (wheel_wall(o, d)) { o->phase = WH_WAIT; W(cnt, 8); }
            else if (!wheel_floor(wpx(o->x), wpx(o->y) + 2)) o->phase = WH_FALL;
            break;
        case WH_WAIT:
            W(cnt, R(cnt) - 1);
            if (!R(cnt)) { o->phase = WH_CLIMB; o->vy = 0; }
            break;
        case WH_CLIMB:
            if ((o->vy -= 0x1C) < -0x400) o->vy = -0x400;
            o->y += o->vy; x = wpx(o->x); y = wpx(o->y);
            if (wheel_roof(x, y)) { end_shot(o); return; }
            if (!wheel_side(x + 2 * d, y, d)) { o->phase = WH_FALL; o->vx = d * 0x100; }   /* over the top */
            break;
        default: break;
        }
        if (off_screen(o, 6)) { o->fate = 2; return; }
    }
    o->shot = 0xE2;
    hit = flying_hit(o, 6, 6);
    if (hit == SURVIVED) end_shot(o);
    else if (hit == SHIELDED) { o->phase = WH_THROWN; o->shot = 0; o->vx = -d * 0x400; o->vy = -0x300; tink(); }
}

/* ---- 65 Solar Blaze: phase 0 slows down, 1 waits, 2 an arc (its enemies hit: W_MISC + 0 the right one's, + 2 the left one's) ---- */
static int blaze_fire(int k)
{
    if (!can_fire(k) || wpn_count(k, -1)) return 0;
    if (launch(k, 3, wpn_hitbox(12, 12), 0x380, 0, 7) < 0) return 0;
    wpn_use(k, 2);
    PLAY(SE10_S_BLAZE, SE9_BAZOOKA, 0x23);
    return 1;
}
static void blaze_split(Shot *o, int but)              /* but: the enemy the arcs leave out, -1 none */
{
    int m = but < 0 ? 0 : 1 << (but >= 8 ? but - 8 : 15), x = wpx(o->x), y = wpx(o->y);
    for (int i = 0; i < 4; i += 2) { W(W_MISC + i, m); W(W_MISC + i + 1, m >> 8); }
    int s = wpn_spawn(o->k, 0, x, y, 0, 0xE3, wpn_hitbox(8, 22), 1, 7);
    if (s > 0) { wpn_set_speed(s, -0x4C0, 0); W(O_PHASE + s, 2); }
    wpn_explosion_at(o->k, x, y);
    o->phase = 2; o->right = 1; o->vx = 0x4C0; o->timer = 0; o->aux = 0; o->anim = 2; o->hitbox = wpn_hitbox(8, 22);
    PLAY(SE10_S_BLAZE_SPLIT, SE9_BAZOOKA, 0x23);
}
static void blaze_shot(Shot *o)
{
    o->nohit = 1;
    if (unequipped(K_BLAZE)) { o->fate = 2; return; }
    if (o->phase == 2) {
        o->anim = 2 + (++o->timer / 4 & 1);
        o->x += o->vx;
        if (off_screen(o, 24)) { o->fate = 2; return; }
        veil(o);
        box_hits(wpx(o->x) + (o->right ? 2 : -2), wpx(o->y), 4, 11, 0xE3, (uint16_t)(W_MISC + (o->right ? 0 : 2)));
        return;
    }
    o->anim = R(0xF3) / 6 & 1;
    int was = o->aux & 0x1F, hit = flying_hit(o, 6, 6);
    if (hit) { blaze_split(o, hit == SURVIVED && was ? was - 1 : wpn_target_box(wpx(o->x), wpx(o->y), 6, 6, 0x15, 0)); return; }
    if (!o->phase) {
        o->vx += o->vx > 0 ? -0x20 : 0x20;
        o->x += o->vx;
        if (abs(o->vx) < 0x20) { o->vx = 0; o->phase = 1; o->timer = 30; }
        if (off_screen(o, 24)) o->fate = 2;
        veil(o);
    } else if (!--o->timer) blaze_split(o, -1);
}
static int blaze_set(void) { return wpn_find(K_BLAZE, 0, 2) > 0; }

static const WpnDef k_shield = {shield_fire, shield_shot, 1, 0, shield_draw, 0}, k_spike = {spike_fire, spike_shot, 1, 0, 0, spike_set},
    k_bomb = {bomb_fire, bomb_shot, 1, 0, bomb_draw, bomb_set}, k_wool = {wool_fire, wool_shot, 1, 0, wool_draw, striking},
    k_ball = {ball_fire, ball_shot, 1, 0, 0, 0}, k_wheel = {wheel_fire, wheel_shot, 1, 0, 0, 0}, k_blaze = {blaze_fire, blaze_shot, 1, 0, 0, blaze_set};
const WpnDef *mm6_wpn10_shield(void) { return &k_shield; }
const WpnDef *mm6_wpn10_spike(void) { return &k_spike; }
const WpnDef *mm6_wpn10_bomb(void) { return &k_bomb; }
const WpnDef *mm6_wpn10_wool(void) { return &k_wool; }
const WpnDef *mm6_wpn10_striker(void) { return &k_ball; }
const WpnDef *mm6_wpn10_wheel(void) { return &k_wheel; }
const WpnDef *mm6_wpn10_blaze(void) { return &k_blaze; }

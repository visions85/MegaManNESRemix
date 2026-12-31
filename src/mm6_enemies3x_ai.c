/* [S3] Enemies and platforms that only Mega Man 3's Doc Robot stages and its castle place (issue 118; mm6_enemies_ai.h). Until 0.99.8 these
 * types had no AI, and a kind without one is not spawned.
 *
 *   $0C, $14   Doc Gemini: the moles, and the unseen places they drop from
 *   $11        Wily 4: Junk Golem
 *   $2C        Wily 1: the flying fish
 *   $3C        Doc Needle: Metall DX, the Mets with a propeller
 *   $58, $59   Doc Spark: spinning wheels, belts of one block
 *   $5A        Doc Shadow, Wily 2: platforms that open under his feet
 * Those that share their routine with a Robot Master stage's enemy are in its file: $0E Gyoraibo (gemini), $15 Jamacy (snake), $22 Needle
 * Press from the floor (needle), $39 Hologran (shadow). The anims are named in tools/crossover/mm3/gen_mm3x_types.py (EXTRA).
 *
 * Numbers from bank1C_1D_entity_ai.asm (main_giant_metall, main_giant_metall_met, main_junk_golem, main_junk_block_thrown, main_bomb_flier,
 * main_metall_dx, main_spinning_wheel, main_trap_platform); start speeds: bank $00 $A500 -> $A600 / $A700. */
#include "mm6_enemies_ai.h"
#include "mm6_coop.h"
#include <stddef.h>
#include <stdlib.h>

#define MM3_FIX(a) (0x3C000u + ((unsigned)(a) - 0xC000u))   /* fixed bank $C000 -> en_mm3() offset */

/* ---- helpers (as in mm6_enemies3_magnet.c) ----------------------------------- */
static int hb3(Obj *o, int b, int dmg)
{
    const uint8_t *r = en_mm3();
    const int c = b & 0x80, s = b & 0x40, d = b & 0x20;
    o->hitbox = r ? (uint8_t)en_hitbox(2 * r[MM3_FIX(0xFC23) + (b & 0x1F)], 2 * r[MM3_FIX(0xFC03) + (b & 0x1F)]) : (uint8_t)en_hitbox(16, 16);
    if (d) o->cls = (uint8_t)(0x60 | (c ? dmg : 0));
    else if (s) o->cls = (uint8_t)(c ? 0x10 | dmg : 0xA0);
    else o->cls = (uint8_t)(c ? 0xD0 | dmg : 0);
    return s && !d;
}
static int dir_of(const Obj *o) { return o->right ? 1 : -1; }
static int dist_x(const Obj *o) { int x, y; en_player_pos(&x, &y); return abs(x - px(o->x)); }
static int dist_y(const Obj *o) { int x, y; en_player_pos(&x, &y); return abs(y - px(o->y)); }
static void unseen(Obj *o) { o->hidden = 1; o->cls = 0; W(O_INBOX + o->slot, 0); }
/* what stops MM3's enemies: collision bit 4, which its ladder tops ($40) have not */
static int wall3(int t) { return en_solid(t) && t != 3; }
static int wall_at(const Obj *o, int dx, int dy) { const int t = en_tile_here(o, dx, dy); return wall3(t) || t == 15; }
/* move_right / left_collide: the wall at x +- hx, rows ys; 1 = stopped there */
static int walk3(Obj *o, int speed, int hx, const int8_t *ys, int n)
{
    const int32_t x0 = o->x;
    o->x += dir_of(o) * speed;
    for (int i = 0; i < n; ++i) if (wall_at(o, dir_of(o) * hx, ys[i])) { o->x = x0; return 1; }
    return 0;
}
/* calc_homing_velocity: `speed` along the longer way, as much of it as the other needs along that */
static void homing3(Obj *o, int speed)
{
    int x, y; en_player_pos(&x, &y);
    const int dx = x - px(o->x), dy = y - px(o->y), ax = abs(dx), ay = abs(dy);
    o->vx = ay >= ax ? (ay ? speed * ax / ay : 0) : speed;
    o->vy = ay >= ax ? speed : speed * ay / ax;
    if (dx < 0) o->vx = -o->vx;
    if (dy < 0) o->vy = -o->vy;
}

/* ---- $0C, $14 the moles -------------------------------------------------------- */
/* One walks at 1.5 px/f and falls off ledges straight down (no step to the side in the air); walls turn it. Where both its feet are over a
 * ladder top it digs: anim $4F, 1.5 px/f straight down until the ground stops it (y + 8, x -4 / 0 / +4), and then walks on towards him.
 * $14 is unseen and sends one every 241 frames, the first at once; its place counts as his side from the mole before.
 * phase: MOLE_WALK, MOLE_DIG, | MOLE_SENT for one of $14's (its kind is that one's). */
enum { MOLE_WALK = 1, MOLE_DIG = 2, MOLE_SENT = 0x80 };
static void mole(Obj *o)
{
    if (!(o->phase & 3)) { if (!(o->phase & MOLE_SENT)) en_face_player(o); o->vy = 0x55; o->phase |= MOLE_WALK; }
    const int sent = o->phase & MOLE_SENT;
    hb3(o, 0xC0, 2);
    if (sent) en_child_hp(o, 1);
    if (en_take_hits(o) == 2) return;
    if ((o->phase & 3) == MOLE_DIG) {
        o->y += 0x180;
        en_anim(o, 0x4F, o->timer++ & 0xFF, 1);
        if (!wall_at(o, -4, 8) && !wall_at(o, 0, 8) && !wall_at(o, 4, 8)) return;
        o->y = (int32_t)(((px(o->y) + 8) & ~15) - 8) << 8;
        o->phase = sent | MOLE_WALK; o->timer = 0; o->vy = 0x55;
        en_face_player(o);
        return;
    }
    en_anim(o, 0x4E, o->timer++ & 0xFF, 1);
    o->y += o->vy;
    en_gravity3(o);
    const int l = en_tile_here(o, -7, 8), r = en_tile_here(o, 7, 8), ground = wall_at(o, -7, 8) || wall_at(o, 7, 8);
    if (ground) { o->y = (int32_t)(((px(o->y) + 8) & ~15) - 8) << 8; o->vy = 0x55; }
    if (l != 3 && r != 3 && !ground) return;
    if ((o->right ? l : r) == 3) { o->phase = sent | MOLE_DIG; o->timer = 0; return; }   /* the foot behind is over it too */
    static const int8_t ys[2] = {-7, 7};
    if (walk3(o, 0x180, 8, ys, 2)) o->right = !o->right;
}
static void mole_place(Obj *o)
{
    if (o->phase & MOLE_SENT) { mole(o); return; }
    unseen(o);
    if (!o->phase) { o->phase = 1; o->timer = 0; en_face_player(o); }
    if (o->timer) { --o->timer; return; }
    const int s = en_spawn(o->stage, o->kd->type, px(o->x), px(o->y), o->right);
    if (s >= 0) W(O_PHASE + s, MOLE_SENT);
    o->timer = 240;
    en_face_player(o);
}

/* ---- $11 Junk Golem -------------------------------------------------------------- */
/* Not there until he is within 118 px, then it falls onto the floor (y + 20, x -15 / 0 / +15) and stands, facing him. It calls a block from
 * the top of the picture (4 px/f down, 8 hp); when that is within 48 px of its own height it throws (anim $39, 18 frames), and 120 frames
 * later it calls the next. Within 32 px of its height the block flies at him at 4.5 px/f; a wall breaks it into four pieces.
 * Body: timer = frames to the next block, aux = that block's slot | GOLEM_THREW, vx = frames of the throw. Block: timer = the golem's y. */
enum { GOLEM_AWAY, GOLEM_FALL, GOLEM_STAND, GOLEM_THREW = 0x80, JUNK_FALL = 0x80, JUNK_FLY, JUNK_PIECE };
static void golem_block(Obj *o)
{
    if (o->phase == JUNK_PIECE) {                             /* $5B, routine $0C: thrown up, falls through everything */
        hb3(o, 0x8B, 2);
        W(O_INBOX + o->slot, 0);
        en_anim(o, 0x5B, o->timer++ & 0xFF, 1);
        o->x += o->vx; o->y += o->vy;
        en_gravity3(o);
        return;
    }
    if (!o->aux) { o->aux = 1; o->hp = 8; }
    hb3(o, 0xCA, 4);
    en_anim_hold(o, 0x94, 0);
    if (en_take_hits(o) == 2) return;
    if (o->phase == JUNK_FALL) {
        o->y += 0x400;
        if (abs(px(o->y) - o->timer) >= 0x20) return;
        homing3(o, 0x480);
        o->right = o->vx >= 0;
        o->phase = JUNK_FLY;
        return;
    }
    static const int8_t ys[3] = {-11, 0, 11};
    if (!walk3(o, abs(o->vx), 12, ys, 3)) { o->y += o->vy; return; }
    static const int16_t v[4][2] = {{0xCC, -0x49E}, {0x80, -0x344}, {-0xCC, -0x49E}, {-0x80, -0x344}};
    for (int i = 0; i < 4; ++i) {
        const int s = en_spawn(o->stage, o->kd->type, px(o->x), px(o->y), 0);
        if (s < 0) break;
        en_set_speed(s, v[i][0], v[i][1]);
        W(O_PHASE + s, JUNK_PIECE);
    }
    o->fate = 2;
}
static void junk_golem(Obj *o)
{
    if (o->phase >= JUNK_FALL) { golem_block(o); return; }
    if (o->phase == GOLEM_AWAY) {
        unseen(o);
        if (dist_x(o) >= 0x76) return;
        o->hidden = 0; o->phase = GOLEM_FALL; o->vy = 0x55; o->vx = 0;
    }
    hb3(o, 0xCA, o->kd->contact);
    en_face_player(o);
    en_anim_hold(o, 0x38, 0);
    if (en_take_hits(o) == 2) return;
    if (o->phase == GOLEM_FALL) {
        o->y += o->vy;
        en_gravity3(o);
        if (!wall_at(o, -15, 20) && !wall_at(o, 0, 20) && !wall_at(o, 15, 20)) return;
        o->y = (int32_t)(((px(o->y) + 20) & ~15) - 20) << 8;
        o->phase = GOLEM_STAND; o->timer = 0;
    }
    if (!o->timer) {
        const int s = en_spawn(o->stage, o->kd->type, px(o->x), 4, o->right);
        if (s < 0) return;
        W(O_PHASE + s, JUNK_FALL); W(O_TIMER + s, px(o->y));
        o->aux = s; o->timer = 120; o->vx = 0;
    }
    if (!(o->aux & GOLEM_THREW)) {
        const int s = o->aux, falls = R(O_TYPE + s) == R(O_TYPE + o->slot) && R(O_PHASE + s) == JUNK_FALL;
        if (falls && abs(px(en_get_y(s)) - px(o->y)) >= 0x30) return;   /* (shot on its way down: as if it had come) */
        o->aux |= GOLEM_THREW;
    }
    --o->timer;
    if (o->vx < en_anim_len(o, 0x39)) en_anim(o, 0x39, o->vx++, 0);
}

/* ---- $2C the flying fish ---------------------------------------------------------- */
/* Bomb Flier's wave (14 steps of 5 frames), but it starts at him when he is within 48 px: 2 px/f in a straight line, once. aux = step. */
enum { FISH_WAVE = 1, FISH_DIVE = 2 };
static void fish(Obj *o)
{
    static const int16_t k_y[14] = {0x11B, 0xD9, 0x75, 0, -0x75, -0xD9, -0x11B, -0x11B, -0xD9, -0x75, 0, 0x75, 0xD9, 0x11B};
    static const int16_t k_x[14] = {0x75, 0xD9, 0x11B, 0x133, 0x11B, 0xD9, 0x75, 0x75, 0xD9, 0x11B, 0x133, 0x11B, 0xD9, 0x75};
    if (!o->phase) { en_face_player(o); o->phase = FISH_WAVE; o->timer = 0; o->aux = 0; }
    hb3(o, 0xC0, o->kd->contact);
    en_anim(o, 0x93, R(0xF3), 1);
    if (en_take_hits(o) == 2) return;
    if (o->phase == FISH_WAVE) {
        if (!o->timer) {
            o->vy = k_y[o->aux % 14]; o->vx = dir_of(o) * k_x[o->aux % 14];
            o->aux = (o->aux + 1) % 14; o->timer = 5;
        }
        --o->timer;
    }
    en_move_free(o);
    if (o->phase == FISH_WAVE && dist_x(o) < 0x30) { homing3(o, 0x200); o->phase = FISH_DIVE; }   /* (its picture is not turned) */
}

/* ---- $3C Metall DX ------------------------------------------------------------------ */
/* Under its helmet (every shot bounces) until he is within 97 px; opens (anim $1E from its second picture, 20 frames), rises at 2 px/f until
 * it is 73 px from his height, flies over him at 2 px/f and fires three shots down as it passes him, waits 60 frames, comes down to his
 * height and flies on. */
enum { DX_HIDE, DX_OPEN, DX_RISE, DX_PASS, DX_DROP, DX_LEAVE, DX_SHOT = 0x80 };
static void metall_dx(Obj *o)
{
    if (o->phase == DX_SHOT) {                                /* routine $0F */
        hb3(o, 0x8B, 2);
        W(O_INBOX + o->slot, 0);
        en_anim(o, 0x73, o->timer++ & 0xFF, 1);
        en_move_free(o);
        return;
    }
    hb3(o, o->phase == DX_HIDE ? 0xA3 : 0xC3, o->kd->contact);
    if (o->phase >= DX_RISE) en_anim(o, 0x1F, R(0xF3), 1); else en_anim_hold(o, 0x1E, 0);
    if (en_take_hits(o) == 2) return;
    int x, y; en_player_pos(&x, &y); (void)y;
    switch (o->phase) {
    case DX_HIDE:
        en_face_player(o);
        if (dist_x(o) < 0x61) { o->phase = DX_OPEN; o->aux = 5; o->cls = (uint8_t)(0x10 | o->kd->contact); }
        break;
    case DX_OPEN:
        en_face_player(o);
        en_anim(o, 0x1E, o->aux++, 0);
        if (o->aux >= 25) o->phase = DX_RISE;
        break;
    case DX_RISE:
        en_face_player(o);
        if (dist_y(o) >= 0x49) o->phase = DX_PASS; else o->y -= 0x200;
        break;
    case DX_PASS:
        if (o->right ? x >= px(o->x) : x < px(o->x)) { o->x += dir_of(o) * 0x200; break; }
        for (int i = -1; i <= 1; ++i) {
            const int s = en_spawn(o->stage, o->kd->type, px(o->x), px(o->y), i > 0);
            if (s < 0) break;
            en_set_speed(s, i * 0xDB, i ? 0xDB : 0x133);
            W(O_PHASE + s, DX_SHOT);
        }
        o->phase = DX_DROP; o->timer = 60;
        break;
    case DX_DROP:
        en_face_player(o);
        if (o->timer) --o->timer; else if (dist_y(o) < 4) o->phase = DX_LEAVE; else o->y += 0x200;
        break;
    default:
        o->x += dir_of(o) * 0x200;
        break;
    }
}

/* ---- $58, $59 the spinning wheels ----------------------------------------------------- */
/* One-way platforms (flags bit 0) that push who stands on them 0.5 px/f: $58 (anim $B3) to the left, $59 ($B4) to the right. */
static void wheel(Obj *o)
{
    const int left = o->kd->type == 0x58;
    o->hitbox = 0x05; o->right = 0;                           /* 8 x 8 half size, as the elevator: MM3's shape $00 */
    en_anim(o, left ? 0xB3 : 0xB4, R(0xF3), 1);
    (void)en_oneway(o);
    MM6_EACH_PLAYER {
        int x, y; en_player_pos(&x, &y);
        const int up = px(o->y) - y;                          /* standing: 19 px over its middle; at 16 px MM6 still has him on it */
        if (abs(x - px(o->x)) <= 16 && up >= 17 && up <= 21 && (int8_t)R(0x05C8) >= 0) en_push_player(o->stage, left ? -0x80 : 0x80);
    }
}

/* ---- $5A the trap platforms -------------------------------------------------------------- */
/* A one-way platform until he stands on the ground within 24 px of its middle and up to 20 px over it. Then it opens (anim $A4, 5 pictures
 * of 4 frames); after 12 frames it holds nobody any more. The last picture stays 20 frames, and it is shut again. */
enum { TRAP_SHUT, TRAP_OPENS };
static void trap(Obj *o)
{
    int x, y; en_player_pos(&x, &y);
    o->hitbox = 0x05; o->right = 0;
    if (o->phase == TRAP_SHUT) {
        const int up = px(o->y) - y;
        (void)en_oneway(o);
        en_anim_hold(o, 0xA4, 0);
        o->timer = 0;
        if (R(0x94) <= 2 && up >= 0 && up < 0x15 && abs(x - px(o->x)) < 0x18) o->phase = TRAP_OPENS;
        return;
    }
    const int t = o->timer++;
    if (t < 12) (void)en_oneway(o); else { o->cls = 0; W(O_INBOX + o->slot, 0); }
    en_anim(o, 0xA4, t < 16 ? t : 16, 0);
    if (t >= 16 + 20) o->phase = TRAP_SHUT;
}

AiFn mm6_ai3x(uint8_t mm3)
{
    switch (mm3) {
    case 0x0C: return mole;
    case 0x14: return mole_place;
    case 0x11: return junk_golem;
    case 0x2C: return fish;
    case 0x3C: return metall_dx;
    case 0x58: case 0x59: return wheel;
    case 0x5A: return trap;
    default: return NULL;
    }
}

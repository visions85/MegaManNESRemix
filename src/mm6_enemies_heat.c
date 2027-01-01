/* Mega Man 2 enemies: Heat Man's stage, and the kinds other stages share with
 * it (Telly, Fly Boy, Springer, Sniper Armor / Joe and their shot).
 * Framework and helpers: mm6_enemies_ai.h. */
#include "mm6_enemies_ai.h"
#include "mm6_coop.h"
#include <stdio.h>
#include <stdlib.h>

/* ---- Heat Man ----------------------------------------------------------- */
/* $21 / $2B: invisible spawners, one attempt every `period` frames, `max` alive. */
static void spawner(Obj *o, uint8_t child, int max, int period)
{
    o->hidden = 1; o->cls = 0;
    if (o->timer == 0) {
        if (en_count(o->stage, child) < max) en_spawn(o->stage, child, px(o->x), px(o->y), 0);
        o->timer = period;
    }
    o->timer--;
}
static void ai_telly_spawner(Obj *o) { spawner(o, 0x22, 3, 218); }
static void ai_fly_boy_spawner(Obj *o) { spawner(o, 0x2C, 2, 125); }

/* $22 Telly: re-aims every 16 frames at 0.258 px/f (max-norm), flies through walls. */
static void ai_telly(Obj *o)
{
    en_take_hits(o);
    if (o->timer == 0) {
        int x, y; en_player_pos(&x, &y);
        en2_aim(x - px(o->x), y - px(o->y), 0x42, &o->vx, &o->vy);
        o->right = x >= px(o->x);
        o->timer = 0x10;
    }
    o->timer--;
    en_move_free(o);
    en_loop_all(o);
}

/* $2C Fly Boy: drop, spin up, rise, leap at the player. */
static void ai_fly_boy(Obj *o)
{
    if (en_take_hits(o) == 2) return;
    switch (o->phase) {
    case 0: o->vy = 0xA3; o->phase = 1; /* fall through */
    case 1:
        en_hold(o, 0);
        en_gravity(o);
        if (en_move_terrain(o, 8, 20)) { SFX(2, 0x39); o->vx = o->vy = 0; o->phase = 2; o->aux = 0; }
        break;
    case 2:                                                   /* ids 0-8 once */
        en_cycle(o, 0, 8, o->aux);
        if (++o->aux >= 9 * 5) { o->vy = -0xE5; o->timer = 71; o->phase = 3; o->aux = 0; }
        break;
    case 3:                                                   /* rise, ids 9-10 */
        en_cycle(o, 9, 10, o->aux++);
        en_move_free(o);
        if (--o->timer <= 0) {
            int x, y; en_player_pos(&x, &y);
            int dx = abs(x - px(o->x));
            en_face_player(o);
            o->vx = (o->right ? 1 : -1) * dx * 8;
            o->vy = -0x376;
            o->phase = 1;
        }
        break;
    }
}

/* $46 Springer: patrols its ledge, dashes on the player's level, springs up close. A buster shot bounces off it (on_meets,
 * mm6_enemies.c). */
static void ai_springer(Obj *o)
{
    en_take_hits(o);
    int x, y; en_player_pos(&x, &y);
    if (o->phase == 0) {
        en_hold(o, 0);
        int dir = o->right ? 1 : -1;
        int l, r; en_sides(&l, &r);
        const int ahead = px(o->x) + 8 * dir - (R(0x57) << 8 | R(0x56));   /* out of the picture it goes (MM2 takes it away 8 px before the edge; issue 140) */
        if (ahead >= -l && ahead < 256 + r &&
            (!en_tile(o->stage, px(o->x) + 8 * dir, px(o->y) + 9) || (en_tile(o->stage, px(o->x) + 8 * dir, px(o->y)) & ~8)))
            { o->right = !o->right; dir = -dir; }
        int level = abs((y + PLAYER_FEET) - (px(o->y) + 8)) < 6;
        o->vx = dir * (level ? 0x200 : 0x41);
        if (level && abs(x - px(o->x)) < 17) {
            o->y -= 8 << 8; o->timer = 112; o->phase = 1; o->aux = 0; o->vx = 0;
        }
        o->x += o->vx;
    } else {
        en_cycle(o, 1, 4, o->aux++);
        if (--o->timer <= 0) { o->phase = 0; o->y += 8 << 8; }
    }
}

/* A block that appears where he is, as in MM2 (issue 79): with his feet in its cell while he falls he lands on it; with only
 * his body in it he stays where he is, and it is not solid for him (on_platform, mm6_enemies.c) until he is out of it: he can
 * walk or jump away. MM6's own way with a solid object is to push him out, down into the pit or into the floor, where he is
 * crushed. Obj.aux: a bit for each player it is not solid for. */
static int body_free(int stage, int x, int y)
{
    for (int dy = -11; dy <= PLAYER_FEET - 1; dy += 11)
        if (en_solid(en_tile(stage, x - 7, y + dy)) || en_solid(en_tile(stage, x + 7, y + dy))) return 0;
    return 1;
}
static void block_meets1(Obj *o, int fresh)
{
    const int me = 1 << mm6_coop_seat(), was = o->aux & me;
    o->aux &= ~me;
    if (!en_player_placed() || (!fresh && !was)) return;
    int x, y; en_player_pos(&x, &y);
    const int top = px(o->y) - 8, feet = y + PLAYER_FEET, on = top - PLAYER_FEET + 1;
    if (abs(x - px(o->x)) >= 16 || feet <= top || y - PLAYER_FEET >= top + 16) return;
    const int lands = feet < top + 16 && (int8_t)R(0x05C8) >= 0 && !(R(0x42) & 0x40) && body_free(o->stage, x, on - 1);
    if (lands) { W(O_YPAGE, on >> 8); W(O_Y, on); W(O_YSUB, 0); }
    else o->aux |= me;
    if (fresh && en_trace()) fprintf(stderr, "[enemies] heat block at %d,%d came where he is (%d,%d): %s\n", px(o->x), px(o->y), x, y, lands ? "he lands on it" : "he stays in it");
}
static void block_meets(Obj *o, int fresh) { MM6_EACH_PLAYER block_meets1(o, fresh); }

/* $53/$54/$55 appearing blocks: hidden D frames, then 125 shown (solid), 125 hidden. */
static void appearing_block(Obj *o, int delay)
{
    if (o->phase == 0) {                                      /* the MM2 tile cell it stands for */
        o->x = (int32_t)((px(o->x) & ~15) + 8) << 8;
        o->y = (int32_t)((px(o->y) & ~15) + 8) << 8;
        o->timer = delay; o->phase = 1;
    }
    if (o->phase == 1) {
        o->hidden = 1; o->cls = 0;
        if (o->timer == 0) { o->phase = 2; o->timer = 0x7D; SOUND(0x3B); }
    }
    if (o->phase == 2) {
        int t = 0x7D - o->timer;
        en_hold(o, t / 7 < 5 ? t / 7 : 5);
        o->cls = 0x50;                                        /* solid, like MM6's appearing block */
        /* MM2 makes the block a solid 16x16 tile cell; the kind's MM2 contact box
         * is 16x32, which as a solid reached 8 px above the cell and walled off jumps */
        o->hitbox = (uint8_t)en_hitbox(16, 16);
        block_meets(o, t == 0);
        if (o->timer == 0) { o->phase = 1; o->timer = 0x7D; o->hidden = 1; o->cls = 0; o->aux = 0; }
    }
    o->timer--;
}
static void ai_block_a(Obj *o) { appearing_block(o, 125); }
static void ai_block_b(Obj *o) { appearing_block(o, 187); }
static void ai_block_c(Obj *o) { appearing_block(o, 250); }

/* $35 generic enemy shot: straight line; flags $81: not shootable, shots fly through it. */
static void ai_shot(Obj *o)
{
    en_unshootable(o); en_move_free(o); en_hold(o, 0);
    if (o->kd->type == 0x35 && o->aux) en_gravity(o);         /* spat by the Guts-Dozer: it comes down on him (issue 140: it flew up and away) */
}

/* $4E Sniper Armor: hops at the player; level with him, fires a fan of 5. */
static void ai_sniper_armor(Obj *o)
{
    if (en_take_hits(o) == 2) {
        int j = en_spawn(o->stage, 0x4F, px(o->x), px(o->y), o->right);
        if (j >= 0) { en_set_speed(j, 0, -0x2D4); W(O_TIMER + j, 0x7E); }
        return;
    }
    static const int16_t fan[5][2] = {{0x68C, 0x496}, {0x74E, 0x360}, {0x79A, 0x278}, {0x7C2, 0x1EE}, {0x7D2, 0x0A8}};
    switch (o->phase) {
    case 0:
        if (o->timer) { en_hold(o, 0); o->timer--; break; }
        en_cycle(o, 0, 2, o->aux++);
        if (o->aux >= 2 * 9) {
            en_face_player(o);
            o->vy = -0x478; o->vx = o->right ? 0x1C9 : -0x1C9; o->phase = 1; o->aux = 0;
        }
        break;
    case 1:
        en_hold(o, 2);
        en_gravity(o);
        if (en_move_terrain(o, 15, 28)) {
            int x, y; en_player_pos(&x, &y);
            o->vx = o->vy = 0; o->timer = 0x3E; o->phase = 0; o->aux = 0;
            SFX(2, 0x21);                                     /* lands */
            if (abs((y + PLAYER_FEET) - (px(o->y) + 28)) < 4) { o->timer = 0x12; o->phase = 2; }
        }
        break;
    default:                                                  /* 2..6: fire */
        en_hold(o, 0);
        if (o->timer == 0) {
            en_face_player(o);
            SFX(2, 0x25);
            int j = en_spawn(o->stage, 0x35, px(o->x), px(o->y), o->right);
            if (j >= 0) en_set_speed(j, o->right ? fan[o->phase - 2][0] : -fan[o->phase - 2][0], fan[o->phase - 2][1]);
            if (o->phase == 6) { o->phase = 0; o->timer = 0x3F; }
            else { o->phase++; o->timer = 0x12; }
        } else o->timer--;
        break;
    }
}

/* $4F Sniper Joe: guards behind his shield, then fires 3 shots. */
static void ai_sniper_joe(Obj *o)
{
    en_face_player(o);
    o->cls = (uint8_t)(0x10 | (o->cls & 0x0F));
    if (o->phase == 0) en_shield(o);                          /* guarding: MM2 shield (flags bit 3), every side */
    en_pierce(o);
    if (en_take_hits(o) == 2) return;
    if (o->phase == 0) en_shield(o);
    en_gravity(o);
    en_move_terrain(o, 11, 12);
    en_hold(o, o->phase);
    if (--o->timer > 0) return;
    if (o->phase == 0) { o->phase = 1; o->timer = 0x1F; return; }
    SFX(2, 0x25);
    int j = en_spawn(o->stage, 0x35, px(o->x), px(o->y), o->right);
    if (j >= 0) en_set_speed(j, o->right ? 0x200 : -0x200, 0);
    if (++o->aux >= 3) { o->aux = 0; o->phase = 0; o->timer = 0x7E; }
    else o->timer = 0x1F;
}

AiFn mm6_ai_heat(uint8_t mm2)
{
    switch (mm2) {
    case 0x21: return ai_telly_spawner;
    case 0x22: return ai_telly;
    case 0x2B: return ai_fly_boy_spawner;
    case 0x2C: return ai_fly_boy;
    case 0x35: return ai_shot;
    case 0x46: return ai_springer;
    case 0x4E: return ai_sniper_armor;
    case 0x4F: return ai_sniper_joe;
    case 0x53: return ai_block_a;
    case 0x54: return ai_block_b;
    case 0x55: return ai_block_c;
    default: return NULL;
    }
}

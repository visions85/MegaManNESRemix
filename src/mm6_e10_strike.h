/* [MM10] Strike Man's stage: its enemies and gimmicks (read by mm6_enemies9x.c, a section at a time: mm6_e10_all.h).
 * Offsets and numbers are MM10's (US DOL); Normal's where they depend on the difficulty. */
#ifdef E10_ENUM
       T_PITCH10, T_PITCHI10, T_LOCKER10, T_LOCKERW10, T_BASKET10, T_RUGBY10,
#endif
#ifdef E10_MAPS
    {T_PITCH10, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 15, 14}},
    {T_PITCHI10, 0, {0, 1, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 2}},
    {T_LOCKER10, 0, {0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 15, 13, 14}, 16},   /* (his face is 16 px left of the locker: the object is where he is) */
    {T_LOCKERW10, 0, {0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 15, 13, 14}, 16},
    {T_BASKET10, 0, {0, 0, 0, 0, 0, 0, 0, 14, 0, 0, 13, 14, 15, 15, 0, 0}},
    {T_RUGBY10, 0, {0, 0, 0, 0, 0, 0, 5, 6, 7, 7, 0, 0, 0, 0, 0, 0}},
#endif
#ifdef E10_ROWS
    {M10(0x01021000u), T_PITCH10, 17, 26, 0x1B, "MM10 pitcher", 4, 3, -13, {0, 0, 0, 3 | OWN}, 0x30000, 0, -1, 0},
    {M10(0x01021001u), T_PITCHI10, 17, 26, 0x1B, "MM10 pitcher (homing ball)", 4, 3, -13, {2 | OWN, 0, 0, 0}, 0x30000, 0, -1, 0},
    {M10(0x01021d00u), T_LOCKER10, 14, 14, 0x3F, "MM10 locker", 1, 2, 0, {0, 0, 0, 2 | OWN}, 0, 0, 0, 26},   /* (01021D00-3: type_of) */
    {M10(0x01021d01u), T_LOCKERW10, 14, 14, 0x3F, "MM10 locker (light blue)", 1, 2, 0, {0, 0, 0, 2 | OWN}, 0, 0, 0, 26, 1},   /* (the type record's parameter is 1) */
    {M10(0x01021e00u), T_BASKET10, 27, 30, 0x40, "MM10 basketball stand", 6, 4, -14, {0, 0, 0, 2 | OWN}, 0x7FC0, 0, -1, 0},
    {M10(0x01021e01u), T_RUGBY10, 27, 30, 0x40, "MM10 rugby ball stand", 6, 4, -14, {0, 3 | OWN, 0, 0}, 0x7FC0, 0, -1, 0},
#endif
#ifdef E10_CASES
    case T_PITCH10: case T_PITCHI10: return ai_pitcher10;
    case T_LOCKER10: case T_LOCKERW10: return ai_locker10;
    case T_BASKET10: case T_RUGBY10: return ai_basket10;
#endif
#ifdef E10_TICK                                          /* case 5: tick_strike(k); break; */
#endif
#ifdef E10_CODE
/* a child of o's (its aux names it, but for bit 7) is still there */
static int strike_ball(const Obj *o)
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s)
        if (R(O_TYPE + s) == R(O_TYPE + o->slot) && R(O_PHASE + s) >= 0x80 && (R(O_AUX + s) & 0x7F) == o->slot) return 1;
    return 0;
}

/* Pitcher (PITCHER_STRAIGHT 01021000, red; PITCHER_INDUCTION 01021001, blue, whose ball turns to Mega Man; class $802F4490: init
 * $800A8344, set $1B). It stands still. It faces him, 20 frames (motion 0, frame 0), winds up (motion 1: frames 2, 4, 6, 8; 12, 6,
 * 4, 4 ticks; the ball leaves at the second, from 25 px up), 20 frames, throws (motion 2: 10, 12, 14; 4 each), and once the
 * ball is gone it waits 30 more. The induction one's frames are one higher. The ball (class $802F4568, init $800A8CF0; frame 16 / 17)
 * is aimed at half his distance (24 px at least, 160 at most) 8 px below the lower one's feet in 30 frames, on a curve that is bent
 * upwards ($20 a frame): it dips to the ground and flies up. The homing one stops for 10 frames when it has risen for 30, then
 * goes straight to him at $300.
 * phase PCH_*; timer; ball: aux the pitcher's slot. */
enum { PCH_WAIT, PCH_FACE, PCH_WIND, PCH_HOLD, PCH_THROW, PCH_BALL = 0x80, PCH_CURVE, PCH_STOP, PCH_HOME };
static void ai_pitcher10(Obj *o)
{
    const int ind = o->kd->type == T_PITCHI10;
    int x, y; en_player_pos(&x, &y);
    if (o->phase >= PCH_BALL) {
        if (o->phase == PCH_BALL) {
            int d = abs(x - px(o->x)), low = y + HEAD, from = px(o->y) + 25;
            if (d > 160) d = 160;
            if (d < 24) d = 24;
            if (low < from) low = from;
            o->vx = (o->right ? d : -d) * 256 / 60;
            o->vy = (low + 8 - px(o->y)) * 256 / 30 + 480;
            o->hp = 1; o->timer = 0; o->phase = PCH_CURVE;
        }
        box(o, 1, 3, 11, 11);
        if (en_take_hits(o)) { o->fate = 5; return; }
        en_hold(o, 16 + ind);
        if (o->phase == PCH_CURVE) {
            o->vy -= 0x20;
            if (ind && o->vy < 0 && ++o->timer > 30) { o->phase = PCH_STOP; o->timer = 10; o->vx = o->vy = 0; }
        } else if (o->phase == PCH_STOP && !--o->timer) {
            const int dx = x - px(o->x), dy = y - px(o->y), d = (int)isqrt((uint32_t)(dx * dx + dy * dy)) + 1;
            o->vx = dx * 0x300 / d; o->vy = dy * 0x300 / d; o->phase = PCH_HOME;
        }
        o->x += o->vx; o->y += o->vy;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    if (o->phase == PCH_WAIT && !o->aux) { settle(o); o->aux = 1; o->timer = 0; en_face_player(o); }
    box(o, 1, 3, 17, 26);
    if (en_take_hits(o) == 2) return;
    int f = 0;
    switch (o->phase) {
    case PCH_WAIT:
        if (o->timer) --o->timer;
        else if (!strike_ball(o)) { o->phase = PCH_FACE; o->timer = 20; en_face_player(o); }
        break;
    case PCH_FACE: if (!--o->timer) { o->phase = PCH_WIND; o->timer = 0; } break;
    case PCH_WIND:
        f = o->timer < 12 ? 2 : o->timer < 18 ? 4 : o->timer < 22 ? 6 : 8;
        if (o->timer == 12) {
            const int c = child(o, px(o->x), feet(o) - 25, o->right, PCH_BALL);
            if (c >= 0) W(O_AUX + c, o->slot);
            SND10(SE10_EM_PITCH);
        }
        if (++o->timer == 26) { o->phase = PCH_HOLD; o->timer = 20; }
        break;
    case PCH_HOLD: f = 8; if (!--o->timer) { o->phase = PCH_THROW; o->timer = 0; } break;
    case PCH_THROW:
        f = 10 + o->timer / 4 * 2;
        if (++o->timer == 12) { o->phase = PCH_WAIT; o->timer = 30; }
        break;
    }
    en_hold(o, f + ind);
}

/* Lockers (01021D00-3; class $80302EE0: init $800E08B0, set $3F). A cell of the locker wall; MM6's clock opens it: every 256 frames, 64 later
 * for each number. Motion 2 (frames 1, 2, 3, 4; 5 ticks): the door flies open and a robot looks out, 16 px left of it; 64 frames
 * later it shoots at Mega Man ($280), 45 more and it closes (motion 3: 3, 2, 1). Only while it is open it hurts and can be shot
 * (one shot): then the cell stays an empty locker (the map's, mm6_crossover9.c). The shut door is the map's wall. It comes shut and
 * waits for its turn ($800E0D58: when the count is its own), not in the middle of it (F9 report d8c548).
 * aux: its placement. phase 1: shut so far, 2: it has opened, 0x80: the bullet (frame 6). */
static void ai_locker10(Obj *o)
{
    int x, y; en_player_pos(&x, &y);
    if (o->phase >= 0x80) {
        if (o->phase == 0x80) {
            const int dx = x - px(o->x), dy = y - px(o->y), d = (int)isqrt((uint32_t)(dx * dx + dy * dy)) + 1;
            o->vx = dx * 0x280 / d; o->vy = dy * 0x280 / d; o->phase = 0x81; o->hp = 1;
        }
        shot_box(o, 2, 6, 6);                             /* (MM10's common bullet, $802E9500: weapons pass through it; F9 reports 60cea4, 89b3fd) */
        en_hold(o, 6); o->x += o->vx; o->y += o->vy;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    if (!o->phase) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = i; o->phase = 1; o->x -= 16 * 256;
    }
    const Mm2Obj *b = place_of(o, o->aux);
    const int cell = mm6_crossover_switch_at(o->stage, b->screen * 256 + b->x, b->y, M9_SW_BLOCK);
    if (cell < 0) { o->fate = 2; return; }               /* (shot open before) */
    const int t = (R(0xF3) - 64 * param(o, o->aux)) & 255;
    o->right = 0; o->hidden = t >= 140;
    if (o->phase == 1) { if (t) { harmless(o); o->hidden = 1; en_hold(o, 0); return; } o->phase = 2; }
    if (t >= 10 && t < 130) {
        box(o, 1, 2, 14, 14);
        if (en_take_hits(o) == 2) { mm6_crossover_switch(o->stage, cell); return; }
    } else harmless(o);
    en_hold(o, t < 15 ? 1 + t / 5 : t < 125 ? 4 : t < 140 ? 3 - (t - 125) / 5 : 0);
    if (t == 80) child(o, px(o->x), px(o->y) + 4, 0, 0x80);
}

/* Ball stands (BASKET_BALL 01021E00, RUGBY 01021E01; class $80302FA0: init $800E1494, set $40). It stands and faces the way Mega Man was when
 * it came. Motion 1 (frames 2, 3), 20 frames, a ball out of its back, motion 2 (frame 1), 20 frames, then it waits 128 frames or
 * until the ball is gone (rugby: frames 15-18). The ball (class $80303000, init $800E1EB8) hops: 48 px far and 54 high, then a
 * basketball 48 and 48 again and again, a rugby ball 64, 16 and 40, 40 in turn (which first: chance), +$40 a frame down up to
 * $700. A wall or a shot breaks it.
 * phase BK_*; timer; ball: aux the stand's slot, bit 7 the next hop is the low one. */
enum { BK_INIT, BK_UP, BK_THROW, BK_IDLE, BK_BALL = 0x80, BK_FLY, BK_LAND };
static void basket_hop10(Obj *o, int dx, int h)
{
    const int v = (int)isqrt((uint32_t)(2 * 0x40 * h * 256));
    o->vy = -v; o->vx = (o->right ? dx : -dx) * 256 * 0x40 / (2 * v); o->phase = BK_FLY;
}
static void ai_basket10(Obj *o)
{
    const int rugby = o->kd->type == T_RUGBY10;
    if (o->phase >= BK_BALL) {
        if (o->phase == BK_BALL) { basket_hop10(o, 48, 54); o->hp = 1; o->timer = 0; if (rnd(o) & 1) o->aux |= 0x80; }
        else if (o->phase == BK_LAND) { basket_hop10(o, o->aux & 0x80 ? 64 : 40, o->aux & 0x80 ? 16 : 40); o->aux ^= 0x80; }
        box(o, 1, 3, rugby ? 13 : 10, rugby ? 13 : 10);
        if (en_take_hits(o)) { o->fate = 5; return; }
        o->x += o->vx; o->y += o->vy;
        o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
        ++o->timer;
        en_hold(o, rugby ? 10 + (o->timer / 6 & 3) : 6 + (o->timer / 4 & 3));
        if (en_offscreen(o)) { o->fate = 2; return; }
        if (o->vy > 0 && wall(o, px(o->x), px(o->y) + 4)) {
            o->y = (((px(o->y) + 4) & ~15) - 4) * 256;
            SND10(SE10_EM_BOUNCE);
            if (rugby) { o->phase = BK_LAND; o->vx = o->vy = 0; } else basket_hop10(o, 48, 48);
        }
        if (wall(o, px(o->x) + (o->right ? 4 : -4), px(o->y)) || (o->vy < 0 && wall(o, px(o->x), px(o->y) - 4))) o->fate = 5;
        return;
    }
    if (o->phase == BK_INIT) { settle(o); en_face_player(o); o->phase = BK_UP; o->timer = 20; }
    box(o, 1, 4, 27, 30);
    if (en_take_hits(o) == 2) return;
    int f = rugby ? 15 : 0;
    if (o->phase == BK_UP) f = (rugby ? 17 : 2) + (o->timer <= 14);
    if (o->phase == BK_THROW && o->timer > 14) f = rugby ? 16 : 1;
    en_hold(o, f);
    if (o->phase == BK_IDLE ? strike_ball(o) && --o->timer : --o->timer) return;
    if (o->phase == BK_UP) {
        const int c = child(o, px(o->x) + (o->right ? -8 : 8), feet(o) - 10, o->right, BK_BALL);
        if (c >= 0) W(O_AUX + c, o->slot);
        o->phase = BK_THROW; o->timer = 20;
    } else if (o->phase == BK_THROW) { o->phase = BK_IDLE; o->timer = 128; }
    else { o->phase = BK_UP; o->timer = 20; }
}
#endif

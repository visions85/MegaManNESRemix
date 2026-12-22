/* [MM10] Nitro Man's stage: its enemies and gimmicks (read five times by mm6_enemies9x.c: mm6_e10_all.h). */
#ifdef E10_ENUM
       T_HELI10, T_TIER10, T_JOE10, T_PUSH10, T_COUNT10, T_COUNTS10, T_CAR10,
#endif
#ifdef E10_ROWS
    {M10(0x01021900u), T_HELI10, 16, 16, 0x39, "MM10 flying Met", 1, 2, 3, {0, 0, 0, 2 | OWN}, 0, 0, 0, 26},   /* (01021900-1: type_of) */
    {M10(0x01021500u), T_TIER10, 23, 22, 0x33, "MM10 two-tier robot", 3, 3, -11, {0, 0, 0, 3 | OWN}, 0xF0, 0, 0, 26},
    {M10(0x01020000u), T_JOE10, 20, 24, 0x02, "MM10 shield soldier", 6, 3, -10, {0, 0, 0, 3 | OWN}, 0x4040, 0, -1, 0},
    {M10(0x01021601u), T_PUSH10, 24, 40, 0x35, "MM10 pusher", 6, 5, -20, {0, 0, 3 | OWN, 2 | OWN}, 0, 0, -1, 0},
    {M10(0x01050900u), T_COUNT10, 16, 24, 0x21, "MM10 countdown bomb", 0x7F, 4, -3, {0, 1, 0, 0}, 0, 0, -1, 0},   /* (01050900-F: type_of) */
    {M10(0x01050910u), T_COUNTS10, 24, 16, 0x21, "MM10 countdown bomb (on a wall)", 0x7F, 4, 0, {0, 1, 0, 0}, 0, 0, -1, 0},   /* (01050910-F) */
    {M10(0x04050c00u), T_CAR10, 64, 32, 0, "MM10 traffic", 0x7F, 5, 0, {0, 0, 0, 0}, 0, 0, -1, 0},   /* (04050c00-7: type_of; drawn by tick_nitro) */
#endif
#ifdef E10_CASES
    case T_HELI10: return ai_heli10;
    case T_TIER10: return ai_tier10;
    case T_JOE10: return ai_joe10;
    case T_PUSH10: return ai_push10;
    case T_COUNT10: case T_COUNTS10: return ai_count10;
    case T_CAR10: return ai_stub10;
#endif
#ifdef E10_TICK                                          /* case 6: tick_nitro(k); break; */

#endif
#ifdef E10_CODE
/* A shot that meets a shield Mega Man is in front of: used up (MM10's flies off). 1 = one did. */
static int shield10(Obj *o)
{
    const uint8_t v = R(O_INBOX + o->slot);
    if (!v || v == 0x20 || v == 0x30 || v == 0x40 || (player_x() > px(o->x)) != o->right) return 0;
    W(O_INBOX + o->slot, 0);
    SFX10(SE10_REFLECT, SE9_REFLECT, 0x27);
    return 1;
}
/* gravity $40 a frame up to $700 onto the floor under x +- side; 1 on it */
static int fall10(Obj *o, int side)
{
    o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
    if (wall(o, px(o->x) - side, feet(o) + 1) || wall(o, px(o->x) + side, feet(o) + 1)) {
        if (!floor_at(o, px(o->x) - side)) floor_at(o, px(o->x) + side);
        o->vy = 0;
        return 1;
    }
    o->y += o->vy;
    if (!floor_at(o, px(o->x) - side) && !floor_at(o, px(o->x) + side)) return 0;
    o->vy = 0;
    return 1;
}

/* Flying Met (HELIMET 01021900 up and down, 01021901 across; class $803006D0: init $800D9BF4, run $800D9F14, states
 * $803006F0; set $39; hp 2). Shut (motion 1: frames 0, 1; 4 ticks) every shot bounces off it. It moves ($800DA1C4) at $20, x
 * $110/256 a frame up to $180, until 16 px past its placement, then x $EC/256 down to $40; there it opens ($800DA69C;
 * motion 2, frames 2, 3, 5 frames), stays open 60 frames (motion 3: 4, 5), at the 30th fires three bullets the way it
 * faces, 45 degrees apart ($200, from 9 px down), shuts (5 frames), waits 30 frames bobbing ($800DA0A0: 3 px, 64 frames a turn) and
 * goes back. 00 starts down and always faces him; 01 starts towards him.
 * phase HM_* | HM_PLUS (going right / down); timer; aux its placement's y. Across: vx the speed, vy its placement's x;
 * up and down: vy the speed, vx the y it stopped at. */
enum { HM_INIT, HM_MOVE, HM_SLOW, HM_OPENS, HM_OPEN, HM_SHUTS, HM_REST, HM_ACROSS = 0x20, HM_PLUS = 0x40, HM_BULLET = 0x80, HM_FLY = 0x84 };
static void ai_heli10(Obj *o)
{
    if (o->phase >= HM_BULLET) {
        if (o->phase < HM_FLY) {
            static const uint8_t ang[3] = {0x00, 0x20, 0xE0};   /* (r2 - $7C70) */
            const int a = ang[o->phase & 3] << 8;
            o->vx = (o->right ? 0x200 : -0x200) * sin256(a + 0x4000) / 256; o->vy = 0x200 * sin256(a) / 256; o->phase = HM_FLY;
        }
        shot_box(o, 2, 6, 6); en_hold(o, 6);
        o->x += o->vx; o->y += o->vy;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    if (o->phase == HM_INIT) {
        const int i = placed(o), across = i >= 0 && param(o, i) & 1, plus = !across || player_x() > px(o->x);
        o->aux = px(o->y) & 255;
        if (across) { o->timer = 1; o->vx = plus ? 0x20 : -0x20; o->vy = px(o->x); } else { o->timer = 0; o->vy = plus ? 0x20 : -0x20; o->vx = 0; }
        o->phase = HM_MOVE | (plus ? HM_PLUS : 0) | (across ? HM_ACROSS : 0);
    }
    const int across = o->phase & HM_ACROSS, st = o->phase & 7, t = R(0xF3) >> 2 & 1;
    int plus = o->phase & HM_PLUS, next = st, v = across ? o->vx : o->vy;
    if (st == HM_OPEN) box(o, 1, 2, 14, 24); else box(o, 6, 2, 16, 16);
    if (en_take_hits(o) == 2) return;
    en_hold(o, (st == HM_OPEN ? 4 : st == HM_OPENS || st == HM_SHUTS ? 2 : 0) + t);
    if (!across || st >= HM_OPENS) en_face_player(o); else o->right = plus != 0;
    if (st <= HM_SLOW) {
        if (across) o->x += v; else o->y += v;
        const int past = across ? px(o->x) - (uint16_t)o->vy : px(o->y) - o->aux;
        if (st == HM_MOVE) {
            if (abs(v) < 0x180) v = v * 0x110 / 256;
            if (plus ? past > 16 : past < -16) next = HM_SLOW;
        } else if (abs(v) > 0x40) v = v * 0xEC / 256;
        else { next = HM_OPENS; plus = plus ? 0 : HM_PLUS; o->timer = 5; if (!across) o->vx = px(o->y); }
    } else if (!--o->timer) {
        next = st == HM_REST ? HM_MOVE : st + 1;
        o->timer = next == HM_OPEN ? 60 : next == HM_SHUTS ? 5 : 30;
        if (st == HM_REST) v = plus ? 0x20 : -0x20;
    } else if (st == HM_OPEN && o->timer == 30) {
        for (int i = 0; i < 3; ++i) child(o, px(o->x), px(o->y) - 3 + 9, o->right, HM_BULLET | i);
        SFX10(SE10_EM_SHOT, SE9_SHOT, 0x23);
    }
    if (across) o->vx = v; else o->vy = v;
    if (across) o->y = (int32_t)o->aux * 256 + sin256(R(0xF3) << 10 & 0xFFFF) * 3;   /* ($F3: its counter's period is 64 frames) */
    else if (st >= HM_OPENS) {
        const int n = st == HM_OPENS ? 5 - o->timer : st == HM_OPEN ? 65 - o->timer : st == HM_SHUTS ? 70 - o->timer : 100 - o->timer;
        if (next == st) o->y = (int32_t)o->vx * 256 + sin256(n << 10 & 0xFFFF) * 3;
    }
    o->phase = next | plus | across;
}

/* Two-tier robot (TIERED_ZAKO 01021500; class $802F90D8: init $800D088C; set $33). The lower one (hp 6) runs at $200 towards
 * where Mega Man was, with the upper one (hp 2) 26 px up and 2 px behind on it (motion 1: frames 0, 1; 5 ticks). A wall 9 px
 * ahead is its end. Without its rider it stops 8 frames and runs on (motion 2: frames 2, 3), + $20 a frame up to $400. The
 * rider without its mount waits 4 frames, then flies up ahead at $200 (45 degrees; motion 4: frames 7, 6), and every 30 frames
 * fires a bullet at him ($2C0, from 8 px ahead and 8 down), within 21 degrees of 45 degrees down ahead.
 * phase TZ_*; timer; aux: the lower's rider / the rider's mount (slot); vx, vy. */
enum { TZ_INIT, TZ_RUN, TZ_STOP, TZ_ALONE, TZ_RIDE = 0x80, TZ_WAIT, TZ_LEAP, TZ_BULLET = 0x90 };
static int tier_there(const Obj *o, int slot, int rider)
{
    return slot && en_slot_kind(slot) == T_TIER10 && (rider ? R(O_PHASE + slot) == TZ_RIDE : R(O_PHASE + slot) >= TZ_RUN && R(O_PHASE + slot) < TZ_RIDE) && R(O_AUX + slot) == o->slot;
}
static void ai_tier10(Obj *o)
{
    if (o->phase == TZ_BULLET) {
        shot_box(o, 2, 6, 6); en_hold(o, 8);
        o->x += o->vx; o->y += o->vy;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    if (o->phase >= TZ_RIDE) {
        if (!o->timer && o->phase == TZ_RIDE) { o->hp = 1; o->timer = 1; }
        box(o, 1, 3, 15, 15);
        if (en_take_hits(o) == 2) return;
        if (o->phase == TZ_RIDE) {
            en_hold(o, 4 + (R(0xF3) >> 2 & 1));
            if (!tier_there(o, o->aux, 0)) { o->phase = TZ_WAIT; o->timer = 4; return; }
            o->right = R(O_FLAGS + o->aux) >> 6 & 1;
            o->x = en_get_x(o->aux) + (o->right ? -2 : 2) * 256; o->y = en_get_y(o->aux) + (11 - 26) * 256;
            return;
        }
        if (o->phase == TZ_WAIT) {
            en_hold(o, 4);
            if (--o->timer) return;
            o->phase = TZ_LEAP; o->timer = 30; o->vx = o->right ? 0x16A : -0x16A; o->vy = -0x16A;
        }
        en_hold(o, 7 - (o->timer >> 2 & 1));
        o->x += o->vx; o->y += o->vy;
        if (--o->timer) return;
        o->timer = 30;
        const int s = child(o, px(o->x) + (o->right ? 8 : -8), px(o->y) + 8, o->right, TZ_BULLET);
        if (s < 0) return;
        Obj a = *o;
        aim_at(&a, px(o->x), px(o->y), player_x(), player_feet() - HEAD, 0x2C0);
        /* no flatter and no steeper than 45 -+ 21 degrees (24, 66) */
        const int fx = o->right ? a.vx : -a.vx;
        if (a.vy <= 0 || fx * 114 > a.vy * 256) { a.vx = o->right ? 0x283 : -0x283; a.vy = 0x11E; }
        else if (fx <= 0 || a.vy * 114 > fx * 256) { a.vx = o->right ? 0x11E : -0x11E; a.vy = 0x283; }
        en_set_speed(s, a.vx, a.vy);
        SFX10(SE10_EM_SHOT, SE9_SHOT, 0x23);
        return;
    }
    if (o->phase == TZ_INIT) {
        settle(o); en_face_player(o); o->phase = TZ_RUN; o->vy = 0;
        o->aux = 0;
        const int s = child(o, px(o->x) + (o->right ? -2 : 2), feet(o) - 26, o->right, TZ_RIDE);
        if (s >= 0) { o->aux = s; W(O_AUX + s, o->slot); }
    }
    box(o, 1, 3, 23, 22);
    if (en_take_hits(o) == 2) return;
    if (o->phase == TZ_RUN && !tier_there(o, o->aux, 1)) { o->phase = TZ_STOP; o->timer = 8; o->vx = 0; }
    if (o->phase == TZ_STOP) {
        en_hold(o, 2);
        fall10(o, 8);
        if (!--o->timer) o->phase = TZ_ALONE;
        return;
    }
    en_hold(o, (o->phase == TZ_RUN ? 0 : 2) + (R(0xF3) / 5 & 1));
    int sp = 0x200;
    if (o->phase == TZ_ALONE) { sp = abs(o->vx) + 0x20; if (sp > 0x400) sp = 0x400; o->vx = o->right ? sp : -sp; }
    o->x += o->right ? sp : -sp;
    fall10(o, 8);
    if (wall(o, px(o->x) + (o->right ? 9 : -9), feet(o) - 4)) { SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = 5; }
}

/* Shield soldier (BACK_MG_JOE 01020000; class $802E8D08: init $80039A10, states $802E8D38; set 2; hp 12). He turns with Mega
 * Man, his shield in front (motion 0): shots bounce off it. After 40 frames he fires ($80039FAC; frames 1, 2: open to
 * shots): 20 frames, three bullets 9 frames apart from 15 px ahead, 10 up, at $300, 20 frames, three more, 20 frames; then waits 120. After two
 * such he jumps ($480, + $40 a frame; frame 3) and waits 30; and when Mega Man jumps within 32 px of him, three times in a row at
 * most. Four shots on the shield, each within 18 frames of the last, knock it off (it falls behind him: $200, up $300) for good.
 * phase JX_*; timer; aux: bits 0-1 volleys, 2-3 jumps in a row, 4-6 shots on the shield, 7 it is gone; vx: frames since. */
enum { JX_INIT, JX_WAIT, JX_SHOOT, JX_JUMP, JX_LOSE, JX_BULLET = 0x80, JX_SHIELD };
static void ai_joe10(Obj *o)
{
    if (o->phase == JX_BULLET) { shot_box(o, 2, 12, 5); en_hold(o, 6); o->x += o->right ? 0x300 : -0x300; return; }
    if (o->phase == JX_SHIELD) {
        harmless(o); en_hold(o, 14);
        o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
        o->x += o->right ? -0x200 : 0x200; o->y += o->vy;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    if (o->phase == JX_INIT) { settle(o); en_face_player(o); o->phase = JX_WAIT; o->timer = 40; o->aux = 0; o->vx = 0; }
    const int bare = o->aux & 0x80 ? 1 : 0, up = !bare && (o->phase == JX_WAIT || o->phase == JX_JUMP);
    int volleys = o->aux & 3, jumps = o->aux >> 2 & 3, hits = o->aux >> 4 & 7;
    box(o, 1, 3, 20, 24);
    if (o->vx && !--o->vx) hits = 0;
    if (up && shield10(o)) {
        ++hits; o->vx = 18;
        if (hits >= 4) {
            hits = 0; o->aux |= 0x80; o->phase = JX_LOSE; o->timer = 30;
            const int s = child(o, px(o->x) + (o->right ? 8 : -8), feet(o) - 10, o->right, JX_SHIELD);
            if (s >= 0) en_set_speed(s, 0, -0x300);
        }
    }
    if (en_take_hits(o) == 2) return;
    const int x = player_x();
    switch (o->phase) {
    case JX_WAIT:
        en_hold(o, bare ? 8 : 0); en_face_player(o);
        if (jumps < 3 && abs(x - px(o->x)) < 32 && !wall(o, x - 7, player_feet() + 1) && !wall(o, x + 7, player_feet() + 1)) { ++jumps; o->phase = JX_JUMP; o->vy = -0x480; break; }
        if (--o->timer) break;
        if (volleys < 2) { ++volleys; jumps = 0; o->phase = JX_SHOOT; o->timer = 0; } else { volleys = 0; o->phase = JX_JUMP; o->vy = -0x480; }
        break;
    case JX_SHOOT: {
        const int t = ++o->timer, u = t > 71 ? t - 50 : t;
        en_hold(o, (bare ? 10 : 1) + (t > 7));
        if (u == 21 || u == 30 || u == 39) {
            child(o, px(o->x) + (o->right ? 15 : -15), feet(o) - 10, o->right, JX_BULLET);
            SFX10(SE10_EM_SHOT, SE9_SHOT, 0x23);
        }
        if (t == 121) { o->phase = JX_WAIT; o->timer = 120; }
        break; }
    case JX_JUMP:
        en_hold(o, bare ? 9 : 3);
        o->y += o->vy; o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
        if (feet(o) >= 29 && o->vy < 0 && wall(o, px(o->x), feet(o) - 29)) { set_feet(o, ((feet(o) - 29) | 15) + 30); o->vy = 0; }
        if (o->vy > 0 && floor_at(o, px(o->x))) { o->phase = JX_WAIT; o->timer = 30; volleys = 0; o->vy = 0; }
        break;
    default:
        en_hold(o, 7);
        if (!--o->timer) { o->phase = JX_WAIT; o->timer = 120; }
    }
    o->aux = (o->aux & 0x80) | hits << 4 | jumps << 2 | volleys;
}

/* Pusher (PUSH_ZAKO 01021601; class $802F94E0: init $800D4F10; set $35; hp 12). Its hands in front stop shots; one pushes it back
 * ($160, - $20 a frame, then 15 frames). Every 10 frames it looks: Mega Man less than 80 px up or down of it, ahead and within
 * 160 px: 20 frames, then it charges at $200 (motion 5: frames 0-3; 3 ticks) until a wall, an edge, 128 px from its post
 * or he is behind it, and walks back at $C0 after 20 frames (motion 1: 6 ticks); behind it: it turns (motions 3, 4: frames 8, 9, 10; 3 ticks each) and
 * its post is 128 px the other way.
 * phase PZ_*; timer; aux: the phase before it was pushed; vx: its post's x; vy. */
enum { PZ_INIT, PZ_LOOK, PZ_READY, PZ_CHARGE, PZ_STAY, PZ_HOME, PZ_TURN, PZ_PUSHED };
static int push_blocked(const Obj *o, int right)          /* a wall that way, or no floor */
{
    const int x = px(o->x) + (right ? 14 : -14);
    return wall(o, x, feet(o) - 8) || wall(o, x, feet(o) - 24) || !wall(o, px(o->x) + (right ? 8 : -8), feet(o) + 8);
}
static void ai_push10(Obj *o)
{
    if (o->phase == PZ_INIT) { const int i = placed(o); o->right = i >= 0 ? param(o, i) & 1 : 0; settle(o); o->vx = px(o->x); o->phase = PZ_LOOK; o->timer = 10; }
    box(o, 1, 5, 24, 40);
    if (o->phase != PZ_TURN && shield10(o) && o->phase != PZ_PUSHED) { o->aux = o->phase == PZ_CHARGE || o->phase == PZ_READY ? PZ_READY : PZ_STAY; o->phase = PZ_PUSHED; o->timer = 0; }
    if (en_take_hits(o) == 2) return;
    fall10(o, 8);
    const int home = (uint16_t)o->vx, d = player_x() - px(o->x), dy = player_feet() - feet(o), ahead = (d > 0) == o->right;
    ++o->timer;
    switch (o->phase) {
    case PZ_LOOK:
        en_hold(o, 0);
        if (o->timer < 10) break;
        o->timer = 0;
        if (abs(dy) >= 80 || (ahead && abs(d) >= 160)) { if (abs(px(o->x) - home) > 2) o->phase = PZ_STAY; break; }
        o->phase = ahead ? PZ_READY : PZ_TURN;
        break;
    case PZ_READY: {                                      /* (motion 2: frames 11 4 5 6 7, 3 ticks each, then 1) */
        static const uint8_t f[5] = {11, 4, 5, 6, 7};
        en_hold(o, o->timer < 15 ? f[o->timer / 3] : 1);
        if (o->timer >= 20) { o->phase = PZ_CHARGE; o->timer = 0; }
        break; }
    case PZ_CHARGE:
        en_hold(o, o->timer / 3 & 3);
        if (o->timer >= 240) o->timer = 0;
        if (push_blocked(o, o->right) || abs(px(o->x) - home) >= 128 || !ahead) { o->phase = PZ_STAY; o->timer = 0; break; }
        o->x += o->right ? 0x200 : -0x200;
        break;
    case PZ_STAY:
        en_hold(o, 0);
        if (o->timer >= 20) { o->phase = PZ_HOME; o->timer = 0; }
        break;
    case PZ_HOME: {
        const int left = o->right ? px(o->x) - home : home - px(o->x);   /* (backwards) */
        en_hold(o, 3 - (o->timer / 6 & 3));
        if (o->timer >= 240) o->timer = 0;
        if (left <= 0 || push_blocked(o, !o->right)) { o->phase = PZ_LOOK; o->timer = 0; break; }
        o->x += o->right ? -0xC0 : 0xC0;
        break; }
    case PZ_TURN:
        en_hold(o, o->timer < 4 ? 8 : o->timer < 7 ? 9 : 10);
        if (o->timer == 7) {
            o->right = !o->right;
            int h = px(o->x);
            for (int n = 0; n < 128 && !wall(o, h + (o->right ? -14 : 14), feet(o) - 8) && wall(o, h + (o->right ? -8 : 8), feet(o) + 8); ++n) h += o->right ? -1 : 1;
            o->vx = h;
        }
        if (o->timer >= 10) { o->phase = PZ_LOOK; o->timer = 0; }
        break;
    default: {
        const int v = 0x160 - 0x20 * (o->timer - 1);
        en_hold(o, 0);
        if (v > 0) { if (!push_blocked(o, !o->right)) o->x += o->right ? -v : v; }
        else if (o->timer >= 11 + 15) { o->phase = o->aux; o->timer = 0; }
    } }
}

/* Countdown bomb (COUNT_BOMB 010509xx; class $802F6348: init $800BE778; set $21): a block with a number, xx = 8 ^ n on the floor,
 * 10 ^ n with its plate to the left, 18 ^ n to the right. Shots bounce off it. Stood on (on its plate; the wall ones touched) its plate
 * goes in 4 px for 10 frames and it counts: 20 frames a number (blank the last 5), then 0 for 16, 20 frames blinking white, and it
 * bursts: 32 x 32, 4 damage, 12 frames. Frames 0 (blank), 1 + n; 7, 8 + n: pressed;
 * + 14, + 28: on a wall; 42-44: swollen and white.
 * phase CB_*; timer; aux: the number | side << 4; vx: frames since it was pressed. */
enum { CB_INIT, CB_WAIT, CB_COUNT, CB_LAST, CB_BURST };
static void ai_count10(Obj *o)
{
    if (o->phase == CB_INIT) {
        const int i = placed(o), xx = i < 0 ? 8 : param(o, i);
        o->aux = xx >= 0x18 ? 0x20 | (xx & 7) : xx >= 0x10 ? 0x10 | (xx & 7) : xx & 7;
        o->vx = 0; o->phase = CB_WAIT;
    }
    if (o->phase == CB_BURST) {
        W(O_INBOX + o->slot, 0); box(o, 0xD, 4, 32, 32); o->hidden = 1;
        if (!--o->timer) o->fate = 2;
        return;
    }
    const int side = o->aux >> 4, tall = o->kd->type == T_COUNT10;
    int n = o->aux & 15;
    const int32_t x0 = o->x, y0 = o->y;
    const int ride = en_rider(o);
    W(O_INBOX + o->slot, 0);
    if (o->phase == CB_WAIT && pl_alive() && (tall ? ride : ride || touches_player(o, 26, 18))) { o->phase = CB_COUNT; o->timer = 0; o->vx = 1; }
    if (o->vx) {                                          /* 4 px in, and back */
        const int d = o->vx == 1 ? 4 * 256 : o->vx == 11 ? -4 * 256 : 0;
        if (side == 0) o->y += d; else o->x += side == 1 ? d : -d;
        if (++o->vx > 11) o->vx = 0;
    }
    int blank = 0;
    o->hidden = 0;
    if (o->phase == CB_COUNT) {
        if (++o->timer == 1) SND10(SE10_COUNT);
        blank = o->timer > 15;
        if (o->timer >= (n ? 20 : 16)) { if (n) { o->aux = side << 4 | --n; o->timer = 0; blank = 0; } else { o->phase = CB_LAST; o->timer = 0; } }
    } else if (o->phase == CB_LAST) {
        blank = o->timer >> 1 & 1;
        if (++o->timer >= 20) {
            o->phase = CB_BURST; o->timer = 12; o->hidden = 1;
            box(o, 0xD, 4, 32, 32); en_show_burst(o);
            SFX10(SE10_BOMB, SE9_EXPLOSION, 0x27);
            return;
        }
    }
    en_hold(o, blank && o->phase == CB_LAST ? 42 + side : 14 * side + (o->phase == CB_WAIT ? 0 : 7) + (blank ? 0 : 1 + n));
    o->cls = 0x50; o->hitbox = (uint8_t)(tall ? en_hitbox(16, 24) : en_hitbox(24, 16)); o->right = 0;
    en_carry(o, ride, x0, y0);
}
#endif

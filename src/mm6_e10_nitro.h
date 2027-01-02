/* [MM10] Nitro Man's stage: its enemies and gimmicks (read five times by mm6_enemies9x.c: mm6_e10_all.h). */
#ifdef E10_ENUM
       T_HELI10, T_TIER10, T_JOE10, T_PUSH10, T_COUNT10, T_COUNTS10, T_CAR10,
#endif
#ifdef E10_ROWS
    {M10(0x01021900u), T_HELI10, 16, 16, 0x39, "MM10 flying Met", 1, 2, 3, {0, 0, 0, 2 | OWN}, 0, 0, 0, 26},   /* (01021900-1: type_of) */
    {M10(0x01021500u), T_TIER10, 23, 22, 0x33, "MM10 two-tier robot", 3, 3, -11, {0, 0, 0, 3 | OWN}, 0xF0, 0, 0, 26},
    {M10(0x01020000u), T_JOE10, 20, 24, 0x02, "MM10 shield soldier", 6, 3, -10, {0, 0, 0, 3 | OWN}, 0x4040, 0, -1, 0},
    {M10(0x01020001u), T_JOE10, 20, 24, 0x02, "MM10 shield soldier", 6, 3, -10, {0, 0, 0, 3 | OWN}, 0x4040, 0, -1, 0},   /* [E10] the one that leaps */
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
    case T_CAR10: return ai_car10;
#endif
#ifdef E10_TICK                                          /* case 6: tick_nitro(k); break; */
    case 6: tick_nitro(k); break;
#endif
#ifdef E10_CODE
/* A shot that meets a shield Mega Man is in front of, which reaches  px over the feet: used up (MM10's flies off). 1 = one did. */
static int shield10(Obj *o, int top)
{
    const uint8_t v = R(O_INBOX + o->slot);
    if (!v || v == 0x20 || v == 0x30 || v == 0x40 || (player_x() > px(o->x)) != o->right || en_pierce(o)) return 0;
    int low = -1;                                         /* which shot: the lowest beside it (none left: he fired at his own height) */
    for (int s = 1; s < 8; ++s) if (R(O_TYPE + s) && abs(px(en_get_x(s)) - px(o->x)) < 32 && px(en_get_y(s)) > low && px(en_get_y(s)) < feet(o)) low = px(en_get_y(s));
    if (low < 0) low = player_feet() - HEAD;
    if (low < feet(o) - top) return 0;
    W(O_INBOX + o->slot, 0);
    SFX10(SE10_REFLECT, SE9_REFLECT, 0x27);
    return 1;
}
/* gravity $40 a frame up to $700 onto the floor under x +- side; 1 on it */
static int nitro_fall10(Obj *o, int side)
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
        o->aux = mm6_tall_keep(px(o->y));                 /* (Wily 3's shafts: mm6_tall.h) */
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
    if (across) o->y = (int32_t)mm6_tall_kept(px(o->y), o->aux) * 256 + sin256(R(0xF3) << 10 & 0xFFFF) * 3;   /* ($F3: its counter's period is 64 frames) */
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
        nitro_fall10(o, 8);
        if (!--o->timer) o->phase = TZ_ALONE;
        return;
    }
    en_hold(o, (o->phase == TZ_RUN ? 0 : 2) + (R(0xF3) / 5 & 1));
    int sp = 0x200;
    if (o->phase == TZ_ALONE) { sp = abs(o->vx) + 0x20; if (sp > 0x400) sp = 0x400; o->vx = o->right ? sp : -sp; }
    o->x += o->right ? sp : -sp;
    nitro_fall10(o, 8);
    if (wall(o, px(o->x) + (o->right ? 9 : -9), feet(o) - 4)) { SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = 5; }
}

/* Shield soldier (BACK_MG_JOE 01020000; class $802E8D08: init $80039A10, states $802E8D38; set 2; hp 12). He turns with Mega
 * Man, his shield in front (motion 0): shots bounce off it. After 40 frames he fires ($80039FAC; frames 1, 2: open to
 * shots): 20 frames, three bullets 9 frames apart from 15 px ahead, 10 up, at $300, 20 frames, three more, 20 frames; then waits 120. After two
 * such he jumps ($480, + $40 a frame; frame 3) and waits 30; and when Mega Man jumps within 32 px of him, three times in a row at
 * most. Four shots on the shield, within 19 frames, knock it off (it falls behind him: $200, up $300) for good.
 * phase JX_*; timer; aux: bits 0-1 volleys, 2-3 jumps in a row, 4-6 shots on the shield, 7 it is gone; vx: frames left for them. */
enum { JX_INIT, JX_WAIT, JX_SHOOT, JX_JUMP, JX_LOSE, JX_STAND, JX_LEAP, JX_BULLET = 0x80, JX_SHIELD };
/* [E10] 01020001 JUMP_MG_JOE (Endless Attack, one): starts in state 5 ($80039E00, $8003A6E8): stands facing Mega Man; within 48 px of him three leaps at
 * his x, 24, 24 and 48 px high (state 6, $8003A7F8), not his height: one hop of 16 px. timer: 128 + the leap's speed / 4. */
static void joe_leap10(Obj *o, int high)
{
    int root = 0; while ((root + 1) * (root + 1) <= 2 * 0x40 * high * 256) ++root;
    const int dx = player_x() - px(o->x);
    o->vy = -root; o->timer = 128 + (high > 16 && abs(dx) <= 48 ? dx * 256 / (2 * root / 0x40) / 4 : 0); o->phase = JX_LEAP;
}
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
    if (o->phase == JX_INIT) { settle(o); en_face_player(o); o->phase = JX_WAIT; o->timer = 40; o->aux = 0; o->vx = 0; const int i = placed(o); if (i >= 0 && param(o, i) == 1) o->phase = JX_STAND; }
    const int bare = o->aux & 0x80 ? 1 : 0, up = !bare && (o->phase == JX_WAIT || o->phase == JX_JUMP || o->phase == JX_STAND || o->phase == JX_LEAP);
    int volleys = o->aux & 3, jumps = o->aux >> 2 & 3, hits = o->aux >> 4 & 7;
    box(o, 1, 3, 20, 24);
    if (o->vx && !--o->vx) hits = 0;
    if (up && shield10(o, 24)) {
        ++hits; if (!o->vx) o->vx = 19;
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
    case JX_STAND:                                       /* (jumps: the leaps left) */
        en_hold(o, bare ? 8 : 0); en_face_player(o);
        if (abs(x - px(o->x)) <= 48) { jumps = 2; joe_leap10(o, 24); }
        else if (abs(player_feet() - feet(o)) > 1) { jumps = 0; joe_leap10(o, 16); }
        break;
    case JX_LEAP: {
        en_hold(o, bare ? 9 : 3);
        const int v = (o->timer - 128) * 4;
        if (v && !wall(o, px(o->x) + (v > 0 ? 8 : -8), feet(o) - 14) && !wall(o, px(o->x) + (v > 0 ? 8 : -8), feet(o) - 28)) o->x += v;
        o->y += o->vy; o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
        if (feet(o) >= 29 && o->vy < 0 && wall(o, px(o->x), feet(o) - 29)) { set_feet(o, ((feet(o) - 29) | 15) + 30); o->vy = 0; }
        if (o->vy > 0 && floor_at(o, px(o->x))) {
            o->vy = 0; en_face_player(o);
            if (jumps) joe_leap10(o, --jumps ? 24 : 48); else o->phase = JX_STAND;
        }
        break; }
    default:
        en_hold(o, 7);
        if (!--o->timer) { const int i = placed(o); o->phase = i >= 0 && param(o, i) == 1 ? JX_STAND : JX_WAIT; o->timer = 120; }
    }
    o->aux = (o->aux & 0x80) | hits << 4 | jumps << 2 | volleys;
}

/* Pusher (PUSH_ZAKO 01021601; class $802F94E0: init $800D4F10; set $35; hp 12). Its hands in front, up to 31 px, stop shots; one pushes it back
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
    if (o->phase != PZ_TURN && shield10(o, 31) && o->phase != PZ_PUSHED) { o->aux = o->phase == PZ_CHARGE || o->phase == PZ_READY ? PZ_READY : PZ_STAY; o->phase = PZ_PUSHED; o->timer = 0; }
    if (en_take_hits(o) == 2) return;
    nitro_fall10(o, 8);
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
        W(O_INBOX + o->slot, 0); box(o, 0xD, 4, 32, 32);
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
            o->phase = CB_BURST; o->timer = 12;
            box(o, 0xD, 4, 32, 32); en_show_burst(o);
            SFX10(SE10_BOMB, SE9_EXPLOSION, 0x27);
            return;
        }
    }
    en_hold(o, blank && o->phase == CB_LAST ? 42 + side : 14 * side + (o->phase == CB_WAIT ? 0 : 7) + (blank ? 0 : 1 + n));
    o->cls = 0x50; o->hitbox = (uint8_t)(tall ? en_hitbox(16, 24) : en_hitbox(24, 16)); o->right = 0;
    en_carry(o, ride, x0, y0);
}

/* Traffic (SMALL_CAR / BIG_CAR 04050C00-07; class $802F77C8: init $800C6288; set $2C): 00 / 04 buses to the left, 01 / 05 to the
 * right, 02 / 06 trucks to the left, 03 / 07 to the right: the two ends of four roads, one manager a road. Every 196 frames
 * (100, then the car's own wait) a car is made 64 px behind the road's end; it waits 96 frames, then drives at $380 to 64 px past
 * the other end. Two of the road's signs (32 x 16, every 128 px, 8 px into the floor) show its way ahead of it (12 frames of
 * every 20) and move on when it is 32 px past one; it hoots once ($B0) within 256 px of Mega Man. Its roof (46 px up; the truck's
 * trailer 62) carries him; its front (5 damage) takes him, and it stops ($380, the truck $500, back, x $C0/256 a frame) and
 * blows up (8 frames apart: 2 bursts, the truck 4). Shots bounce off it. A traffic light over the middle of each screen, blue: shot, it is
 * red for 185 frames, then blinks (11 frames each, $B3) until 240: no new car, those not in sight are gone, the signs are blank.
 * The cars are more than sprites can show (96 x 64), so all of it is drawn into the background, in BG row 1, which these rooms
 * leave free, and row 2's blue-green (as the fort: mm6_blade10x.h); the objects are only boxes.
 * Stage RAM NR_*: the road + 1; frames to the next car; the light's; three cars' ages (frames since made + 1, bit 15: has hooted);
 * the one that crashed (+ 1), since when, where; cars were drawn.
 * Boxes: phase CR_*, aux: the car (0-2). */
enum { NR_ROAD, NR_TIMER, NR_LIGHT, NR_AGE, NR_CRASH = NR_AGE + 6, NR_CTIME, NR_CX, NR_DRAWN = NR_CX + 2 };
enum { CR_INIT, CR_FRONT = 0x80, CR_ROOF, CR_CAB, CR_SHELL, CR_SHELL2, CR_BOOM, CR_LAMP };
enum { NC_W = 112, NC_H = 64, NC_X = 56 };
static const struct { uint8_t page, pages, big, right; } k_road[4] = {{4, 4, 0, 0}, {9, 4, 0, 1}, {14, 4, 1, 0}, {18, 5, 1, 1}};
static int nit_age(const uint8_t *m, int i) { return (m[NR_AGE + 2 * i] | m[NR_AGE + 2 * i + 1] << 8) & 0x7FFF; }
static void nit_set_age(uint8_t *m, int i, int a, int hoot) { m[NR_AGE + 2 * i] = (uint8_t)a; m[NR_AGE + 2 * i + 1] = (uint8_t)(a >> 8 | (hoot ? 0x80 : 0)); }
/* car i's middle (world px) */
static int nit_x(const uint8_t *m, int i)
{
    const int v = m[NR_ROAD] - 1, a = nit_age(m, i) - 1 - 96, far = a > 0 ? a * 7 / 2 : 0;
    if (m[NR_CRASH] == i + 1) {
        int d = 0;
        for (int n = 0, sp = k_road[v].big ? 0x500 : 0x380; n < m[NR_CTIME]; ++n, sp = sp * 3 / 4) d += sp;
        return (m[NR_CX] | m[NR_CX + 1] << 8) + (k_road[v].right ? -d : d) / 256;
    }
    return k_road[v].right ? k_road[v].page * 256 - 64 + far : (k_road[v].page + k_road[v].pages) * 256 - 16 + 64 - far;
}
static void ai_car10(Obj *o)
{
    uint8_t *m = sram();
    const uint8_t v = R(O_INBOX + o->slot);
    const int road = m[NR_ROAD] - 1, i = o->aux;
    o->hidden = 1; en_hold(o, 0);
    if (o->phase < CR_FRONT || road < 0) { harmless(o); o->fate = 2; return; }   /* (a placement: tick_nitro has the road) */
    if (o->phase == CR_BOOM) { harmless(o); o->fate = 5; return; }
    if (o->phase == CR_LAMP) {
        box(o, 1, 0, 18, 16);
        W(O_INBOX + o->slot, 0);
        if (v && v != 0x20 && v != 0x30 && v != 0x40 && !m[NR_LIGHT]) { m[NR_LIGHT] = 240; SND10(SE10_SIGNAL); }
        return;
    }
    if (i > 2 || !nit_age(m, i)) { harmless(o); o->fate = 2; return; }
    const int big = k_road[road].big, dir = k_road[road].right ? 1 : -1, x = nit_x(m, i), f = 192;
    if (m[NR_CRASH] == i + 1) {
        if (o->phase == CR_FRONT && m[NR_CTIME] <= 2) return;   /* (his hit may come a frame later) */
        harmless(o); o->fate = 2;
        return;
    }
    const int32_t x0 = o->x, y0 = o->y;
    const int ride = en_rider(o);
    W(O_INBOX + o->slot, 0);
    switch (o->phase) {
    case CR_FRONT: {
        static const int8_t bus[2][4] = {{29, -21, 12, 42}, {4, -21, 62, 42}}, truck[3][4] = {{36, -20, 29, 40}, {21, -28, 10, 58}, {47, -22, 8, 44}};   /* ahead, y, w, h */
        int hx, hy, hit = 0; en_player_pos(&hx, &hy);
        for (int n = 0; n < (big ? 3 : 2) && pl_alive(); ++n) {
            const int8_t *b = big ? truck[n] : bus[n];
            hit |= abs(hx - x - dir * b[0]) < b[2] / 2 + 8 && abs(hy - f - b[1]) < b[3] / 2 + HEAD;
        }
        harmless(o);
        o->x = x * 256; o->y = (f - 24) * 256;
        if (!hit || m[NR_CRASH]) return;
        o->x = hx * 256; o->y = hy * 256; box(o, 0xD, 5, 8, 8);   /* (one box where he is) */
        m[NR_CRASH] = (uint8_t)(i + 1); m[NR_CTIME] = 0; m[NR_CX] = (uint8_t)x; m[NR_CX + 1] = (uint8_t)(x >> 8);
        return; }
    case CR_ROOF: case CR_CAB:                            /* (its real box: mm6_en9x_platform) */
        o->x = (x + (!big ? dir : o->phase == CR_CAB ? dir * 37 : -dir * 8)) * 256;
        o->y = (f - (big && o->phase == CR_ROOF ? 62 : 46) + 4) * 256;
        solid_box(o, CLS_ONEWAY, 64, 16);
        en_carry(o, ride, x0, y0);
        return;
    case CR_SHELL: case CR_SHELL2:
        o->x = (x + (!big ? 0 : o->phase == CR_SHELL ? -dir * 8 : dir * 37)) * 256;
        o->y = (f - (big && o->phase == CR_SHELL ? 62 - 32 : big ? 24 : 46 - 32)) * 256;
        if (big && o->phase == CR_SHELL2) solid_box(o, CLS_DEFLECT, 24, 48); else solid_box(o, CLS_DEFLECT, 64, 64);
        return;
    }
}

/* its pictures: 1 white, 2 orange, 3 a light or an arrow, 4 black */
static uint8_t s_npic[4][NC_H][NC_W], s_nlamp[24][32], s_nsign[2][16][32], s_nnes[4];
static int s_nmade, s_nwhere = -1, s_nwait;               /* stage * 256 + page whose free tiles hold them; frames until they go back */
static void nit_codes(uint8_t *p, size_t n)
{
    static const uint8_t c2c[16] = {0, 1, 4, 2, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 1, 2};
    while (n--) { *p = c2c[*p & 15]; ++p; }
}
static int nit_pictures(void)
{
    if (s_nmade) return s_nmade > 0;
    const int g10 = s_g10;
    s_g10 = 1;
    int ok = 1;
    for (unsigned n = 0; n < 4; ++n) ok &= layout_put(0x2C, n, s_npic[n][0], NC_W, NC_H, NC_X, NC_H);
    for (unsigned n = 0; n < 2; ++n) ok &= layout_put(0x2C, 4 + n, s_nsign[n][0], 32, 16, 16, 8);
    ok = ok && layout_put(0x2C, 8, s_nlamp[0], 32, 24, 16, 24) && set_nes(0x2C, 14, &s_nnes[0]) && set_nes(0x2C, 15, &s_nnes[1]) && set_nes(0x2C, 5, &s_nnes[2]) && set_nes(0x2C, 4, &s_nnes[3]);
    s_g10 = g10;
    nit_codes((uint8_t *)s_npic, sizeof s_npic);
    nit_codes((uint8_t *)s_nlamp, sizeof s_nlamp);
    nit_codes((uint8_t *)s_nsign, sizeof s_nsign);
    s_nmade = ok ? 1 : -1;
    return ok;
}
typedef struct { const uint8_t *p; int w, h, ox, oy, x, y, flip; } NitPic;   /* w x h, its origin at ox, oy; there at world x, y */
static uint8_t s_ntile[256][16];
static int s_nused;
/* the part of a picture in the 16x16 cells right of `left`, in BG row `row` with colours c3 (the stage's own, beside it, in the nearest) */
static void nit_draw(int s, const NitPic *q, int left, int row, const uint8_t c3[3])
{
    const uint8_t *bg = mm6x9_chr(s);
    const int x0 = q->flip ? q->x - (q->w - q->ox) : q->x - q->ox, y0 = q->y - q->oy;
    for (int cy = y0 >> 4; cy <= (y0 + q->h - 1) >> 4; ++cy)
        for (int cx = x0 >> 4; cx <= (x0 + q->w - 1) >> 4; ++cx) {
            uint8_t tile[4], p;
            int any = 0;
            if (cx * 16 <= left - 8 || cx * 16 > left + 240 || cy < 0 || mm6x9_cell(s, cx >> 4, cx & 15, cy, tile, &p) < 0) continue;
            if (cx * 16 < left) { en_put_cell(cx * 16, cy * 16, tile, p); continue; }
            const uint8_t *pal = mm6x9_page_palette(s, cx >> 4);
            uint8_t n[4][16] = {{0}};
            for (int i = 0; i < 256; ++i) {
                const int X = cx * 16 + (i & 15) - q->x, lx = (q->flip ? -1 - X : X) + q->ox, ly = cy * 16 + (i >> 4) - y0;
                const int v0 = lx >= 0 && lx < q->w && ly >= 0 && ly < q->h ? q->p[ly * q->w + lx] : 0;
                const int t = (i >> 7) * 2 + (i >> 3 & 1), yy = i >> 4 & 7, bit = 7 - (i & 7);
                int v = v0 == 4 ? 0 : v0;
                any |= v0;
                if (!v0) {
                    const uint8_t *b = bg + tile[t] * 16;
                    const int c = (b[yy] >> bit & 1) | (b[yy + 8] >> bit & 1) << 1;
                    v = c ? near_body(pal[p * 4 + c], c3) : 0;
                } else if (row == 2 && v == 3) v = 1;     /* (the arrows: that row's first colour) */
                n[t][yy] |= (uint8_t)((v & 1) << bit); n[t][yy + 8] |= (uint8_t)((v >> 1) << bit);
            }
            if (!any) continue;
            for (int t = 0; t < 4; ++t) {
                static const uint8_t none[16];
                if (!memcmp(n[t], none, 16)) { tile[t] = 0; continue; }
                int j = 0;
                while (j < s_nused && memcmp(s_ntile[j], n[t], 16)) ++j;
                if (j >= s_fnslot) { tile[t] = 0; continue; }
                if (j == s_nused) memcpy(s_ntile[s_nused++], n[t], 16);
                tile[t] = s_fslot[j];
            }
            en_put_cell(cx * 16, cy * 16, tile, row);
        }
}
static void nit_scene(int k, int road)
{
    uint8_t *m = sram();
    const int s = mm6x_x9_stage(k), page = R(0x57), cam = page << 8 | R(0x56), big = k_road[road].big, right = k_road[road].right;
    const int left = cam + 8;   /* (the column at the left edge may be the right one already, and is not drawn again: the road as it is goes there first) */
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!chr || len < 0x2000 || !nit_pictures() || !mm6x9_row_free(s, page, 1)) return;
    if (s_nwhere != k * 256 + page) {                     /* other tiles are free here */
        if (s_nwhere >> 8 == k) fort_restore(s); else memset(s_fdirty, 0, sizeof s_fdirty);
        s_nwhere = k * 256 + page;
    }
    fort_slots(s, page);
    if (page == k_road[road].page) {                      /* nor those of the room he came from */
        uint8_t used[256] = {0};
        int n = 0;
        for (int i = 0; i < 256; ++i) {
            uint8_t tile[4], p;
            if (mm6x9_cell(s, page - 1, i & 15, i >> 4, tile, &p) >= 0) for (int q = 0; q < 4; ++q) used[tile[q]] = 1;
        }
        for (int i = 0; i < s_fnslot; ++i) if (!used[s_fslot[i]]) s_fslot[n++] = s_fslot[i];
        s_fnslot = n;
    }
    s_nused = 0; s_nwait = 90;
    /* the light: blue, red, blinking at the end */
    const int l = m[NR_LIGHT], red = l > 55 || (l && (55 - l) / 11 & 1);
    const uint8_t c3[3] = {s_nnes[0], s_nnes[1], s_nnes[red ? 3 : 2]};
    const uint8_t *row2 = mm6x9_page_palette(s, page) + 8;
    put_colours(0x0365, c3);
    if (mm6x9_row_free(s, page, 2)) put_colours(0x0369, row2 + 1);
    mm6x9_lend_rows(page, 1u << 1 | (mm6x9_row_free(s, page, 2) ? 1u << 2 : 0));
    /* the road as it is, where a car was */
    if (m[NR_DRAWN])
        for (int cx = (cam + 16) >> 4; cx <= (cam + 248) >> 4; ++cx)
            for (int cy = 8; cy < 12; ++cy) {
                uint8_t tile[4], p;
                if (cx >= 0 && mm6x9_cell(s, cx >> 4, cx & 15, cy, tile, &p) >= 0) en_put_cell(cx * 16, cy * 16, tile, p);
            }
    m[NR_DRAWN] = 0;
    for (int p = page; p < page + 2 && p < k_road[road].page + k_road[road].pages; ++p) {
        const int y = road == 3 ? 32 : 48;
        if (en_solid(en_tile(k, p * 256 + 128, y - 4))) continue;
        const NitPic q = {s_nlamp[0], 32, 24, 16, 24, p * 256 + 128, y, 0};
        nit_draw(s, &q, left, 1, c3);
    }
    /* the signs */
    int sign[3], lit[3];
    for (int i = 0; i < 3; ++i) {
        const int a = nit_age(m, i), x = nit_x(m, i);
        sign[i] = !a || m[NR_CRASH] == i + 1 ? -1 : right ? (x - 32 + 127) & ~127 : (x + 32) & ~127;
        lit[i] = a % 20 < 12;
    }
    for (int x = (cam - 16) & ~127; x < cam + 272; x += 128) {
        int show = l ? 2 : 0;
        for (int i = 0; i < 3 && !l; ++i) if (sign[i] >= 0 && (x == sign[i] || x == sign[i] + (right ? 128 : -128))) show = lit[i] ? 1 : 2;
        for (int cx = (x >> 4) - 1; cx <= x >> 4; ++cx) {
            uint8_t tile[4], p;
            if (cx < k_road[road].page * 16 || cx * 16 <= cam || mm6x9_cell(s, cx >> 4, cx & 15, 13, tile, &p) < 0) continue;
            const int over = show && cx * 16 >= left;
            if (over) memset(tile, 0, sizeof tile);
            en_put_cell(cx * 16, 13 * 16, tile, over ? 2 : p);
        }
        if (show != 1) continue;
        const NitPic q = {s_nsign[right ? 0 : 1][0], 32, 16, 16, 8, x, 216, 0};
        nit_draw(s, &q, left < k_road[road].page * 256 ? k_road[road].page * 256 : left, 2, row2 + 1);
    }
    for (int i = 0; i < 3; ++i) {
        const int a = nit_age(m, i), x = nit_x(m, i);
        if (a <= 96 || x < cam - 64 || x > cam + 256 + 64) continue;
        const NitPic q = {s_npic[2 * big + (a / 6 & 1)][0], NC_W, NC_H, NC_X, NC_H, x, 192, right};
        nit_draw(s, &q, left, 1, c3);
        m[NR_DRAWN] = 1;
    }
    for (int j = 0; j < s_nused; ++j) {
        const unsigned at = s_fslot[j] * 16u;
        s_fdirty[s_fslot[j] >> 3] |= (uint8_t)(1u << (s_fslot[j] & 7));
        if (memcmp(chr + at, s_ntile[j], 16)) for (unsigned b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(at + b), s_ntile[j][b]);
    }
}
static void nit_need(int k, int phase, int aux, int x, int y)   /* a box of ours, if it is not there */
{
    for (int n = FIRST_SLOT; n <= LAST_SLOT; ++n) if (en_slot_kind(n) == T_CAR10 && R(O_PHASE + n) == phase && R(O_AUX + n) == aux) return;
    const int n = en_spawn(k, T_CAR10, x, y, 0);
    if (n >= 0) { W(O_PHASE + n, phase); W(O_AUX + n, aux); }
}
static void tick_nitro(int k)
{
    uint8_t *m = sram();
    const int page = R(0x57), cam = page << 8 | R(0x56);
    int v = 0;
    while (v < 4 && (page < k_road[v].page || page >= k_road[v].page + k_road[v].pages)) ++v;
    if (v == 4 || R(0x51)) {
        if (v == 4 && m[NR_ROAD]) memset(m, 0, EN_STAGE_RAM);
        /* (while the room scrolls away its signs still show: the tiles are free in the room beside it too; 90 frames) */
        if (s_nwhere >= 0 && (s_nwhere >> 8 != k || (v == 4 && !s_nwait--))) { if (s_nwhere >> 8 == k) fort_restore(mm6x_x9_stage(k)); s_nwhere = -1; }
        return;
    }
    if (m[NR_ROAD] != v + 1) { memset(m, 0, EN_STAGE_RAM); m[NR_ROAD] = (uint8_t)(v + 1); m[NR_TIMER] = 100; }
    const int big = k_road[v].big, right = k_road[v].right, x9 = (k_road[v].page + k_road[v].pages) * 256 - 16;
    if (m[NR_LIGHT]) {
        const int l = m[NR_LIGHT]--;
        if (l == 240)
            for (int i = 0; i < 3; ++i) { const int x = nit_x(m, i); if (m[NR_CRASH] != i + 1 && (nit_age(m, i) <= 96 || x < cam - 64 || x > cam + 256 + 64)) nit_set_age(m, i, 0, 0); }
        if (l <= 55 && l % 11 == 0) SND10(SE10_SIGNAL);
        if (l == 1) m[NR_TIMER] = 100;
    } else if (!--m[NR_TIMER]) {
        for (int i = 0; i < 3; ++i) if (!nit_age(m, i)) { nit_set_age(m, i, 1, 0); break; }
        m[NR_TIMER] = 100 + 96;
    }
    int hx, hy; en_player_pos(&hx, &hy);
    for (int i = 0; i < 3; ++i) {
        const int a = nit_age(m, i);
        int hoot = m[NR_AGE + 2 * i + 1] >> 7;
        if (!a) continue;
        const int x = nit_x(m, i);
        if (m[NR_CRASH] == i + 1) {
            static const int8_t at[2][4][2] = {{{-25, -32}, {15, -8}, {-25, -8}, {15, -32}}, {{-32, -32}, {24, -16}, {-32, -8}, {24, -48}}};   /* $802F7A80 */
            const int t = m[NR_CTIME]++, n = t >> 3;
            if (!(t & 7) && n < (big ? 4 : 2)) {
                const int b = en_spawn(k, T_CAR10, x + (right ? -1 : 1) * at[big][n][0], 192 + at[big][n][1], 0);
                if (b >= 0) W(O_PHASE + b, CR_BOOM);
                SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27);
            }
            if (t >= (big ? 32 : 16)) { m[NR_CRASH] = 0; nit_set_age(m, i, 0, 0); }
            continue;
        }
        if (right ? x > x9 + 64 : x < k_road[v].page * 256 - 64) { nit_set_age(m, i, 0, 0); continue; }
        if (!hoot && a > 96 && abs(hx - x) < 256 && (hx > x) == right && abs(hy - 180) < 128) { SND10(SE10_CAR_HORN); hoot = 1; }
        nit_set_age(m, i, a + 1, hoot);
        if (a > 96 && x > cam - 64 && x < cam + 256 + 64)
            for (int p = CR_FRONT; p <= CR_SHELL2; ++p) if (big || (p != CR_CAB && p != CR_SHELL2)) nit_need(k, p, i, x, 168);
    }
    for (int p = page; p < page + 2 && p < k_road[v].page + k_road[v].pages; ++p) {
        const int x = p * 256 + 128, y = v == 3 ? 32 : 48;
        if (x > cam && x < cam + 256 && !en_solid(en_tile(k, x, y - 4))) nit_need(k, CR_LAMP, p, x, y - 6);
    }
    nit_scene(k, v);
}
#endif

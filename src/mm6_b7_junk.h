/* [MM7] Junk Man (TJunkMan 4673D0; mm6_e7_junk.h takes this in). 28 bars, 4 by touch. He is in slot 8 (phase = move << 4 | step), what he throws is
 * T_JK_DUST7 in the others. All of it from the demake; his axis is 24 px into his picture when he faces right, 40 when he faces left; heights from
 * 15 over the floor. A fall: v / 4 px a frame, v 1 more each frame, up to 28.
 *   stomp (467664)  a leap on the spot, 108 px high; the floor shakes, who stands on it sinks in up to his knees until frame 210; five rocks from the roof
 *   magnet (467968) shots bounce off; scrap flies to his claw and grows to a pile; he throws it to the wall. Then he whirls up and away, and comes down on it
 *   shield (467CCA) if the pile was still there: eight pieces go round him, nothing hits him; a hop, and they fly at Mega Man and hold him: 28 buttons
 *   magnet jump (467F11) hops to the wall, leaps off it across the room, a rock at Mega Man from the top of the leap; twice, then the stomp
 * Thunder Bolt takes 4 (467048). */
enum { JM7_INIT, JM7_STOMP, JM7_MAGNET, JM7_SHIELD, JM7_JUMP };
enum { JB7_SPRAY = 1, JB7_ROCK, JB7_BIT, JB7_PILE, JB7_LOOSE, JB7_TOP, JB7_GROW, JB7_FLY, JB7_HELD, JB7_BALL, JB7_POP };   /* the phases of his things */
/* of ram7: the frames of his entrance, FFFF done; 1 landed in it; the shaking; for each of two players: his height while he is stuck in the floor, 1 not this time */
enum { JB_IN7 = JK_END7, JB_INH7, JB_DOWN7, JB_SHAKE7, JB_KNEE7, JB_SPARED7 = JB_KNEE7 + 2, JB_END7 = JB_SPARED7 + 2 };
_Static_assert(JB_END7 <= OWN7, "Junk Man's bytes");
enum { JB_FLOOR7 = 193, JB_X7 = 200, JB_SINK7 = 6 };
static int jb_dust7(void) { return run7(T_JK_DUST7, "junk_dust2"); }
static void jb_go7(Obj *o, int move, int step) { o->phase = move << 4 | step; o->timer = 0; if (en_trace()) fprintf(stderr, "[junk7] move %d.%d\n", move, step); }
static void jb_turn7(Obj *o) { o->x += (o->right ? -4 : 4) * 256; o->right = !o->right; }   /* (468518) */
static void jb_quake7(void) { ram7()[JB_SHAKE7] = 60; SFX7(eq, 0x26); }
static int jb_find7(int from, int to)                     /* the slot of one of his things, 0 none */
{
    for (int i = 9; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_JK_DUST7 && R(O_PHASE + i) >= from && R(O_PHASE + i) <= to) return i;
    return 0;
}
/* a frame of a fall: 1 when he lands */
static int jb_fall7(Obj *o)
{
    o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
    if (o->vy <= 0 || !solid7(o, 0, 14)) return 0;
    o->y = JB_FLOOR7 * 256; o->vy = 0;
    return 1;
}
/* v px / 256 his way: 1 at a wall (4680BD) */
static int jb_walk7(Obj *o, int v)
{
    const int w = o->right ? 1 : -1;
    o->x += v * w;
    if (!solid7(o, 12 * w, -17)) return 0;
    const int c = (px(o->x) + 12 * w) & ~15;
    o->x = (o->right ? c - 12 : c + 29) * 256;
    return 1;
}
static void jb_bits7(Obj *o, int x, int y)                /* TJunkBroken 468B84 */
{
    SFX7(explosion, 0x27);
    for (int i = 0; i < 3; ++i) {
        const int s = child_as(o, T_JK_DUST7, x, y, 0, JB7_BIT), r = rnd(o) + 85 * i + R(0xE2 + i);
        if (s >= 0) { W(O_AUX + s, 1 + (r + i) % 8); en_set_speed(s, (r % 9 - 4) * 64, (r / 9 % 12 - 22) * 64); }
    }
}
/* the stomp, for each player: who stands on the floor in the first 30 frames is stuck in it until frame 210, or until something hits him (4677D2-46793B): no step, no shot */
static void jb_knee7(int t)
{
    uint8_t *m = ram7() + mm6_coop_seat();
    if (m[JB_KNEE7]) {
        if (t < 210 && !R(0xA2) && jk_here7()) { held_input(0); mm6_coop_filter(0, 0, 0); } else { m[JB_KNEE7] = 0; held_input(1); }
    } else if (t < 30 && !m[JB_SPARED7] && jk_here7() && R(0x94) != 7 && R(0x94) != 4) {
        m[JB_SPARED7] = 1;
        if (!R(0xA2)) { m[JB_KNEE7] = (uint8_t)(R(O_Y) + JB_SINK7); held_input(0); mm6_coop_filter(0, 0, 0); }
    }
}
static void junk_man7(Obj *o)
{
    const int t = ++o->timer, room = px(o->x) & ~255, spin = 8 + R(0xF3) / 2 % 6;
    switch (o->phase) {
    case JM7_INIT: settle(o); o->right = 0; en_hold(o, 3); o->vx = o->vy = 0; jb_go7(o, JM7_STOMP, 0); break;

    case JM7_STOMP << 4:
        en_hold(o, t <= 10 ? 1 : t <= 15 ? 2 : t <= 20 ? 1 : 0);
        if (t >= 50) { o->vy = -29 * 64; jb_go7(o, JM7_STOMP, 1); }
        break;
    case JM7_STOMP << 4 | 1:
        en_hold(o, o->vy < -9 * 64 || o->vy >= 9 * 64 ? 7 : 14);
        if (!jb_fall7(o)) break;
        jb_go7(o, JM7_STOMP, 2); en_hold(o, 0); jb_quake7();
        for (int i = 1; i <= 5; ++i) { const int s = child_as(o, T_JK_DUST7, room + 128, 8, 0, JB7_ROCK); if (s >= 0) W(O_TIMER + s, i * 40); }
        break;
    case JM7_STOMP << 4 | 2:
        MM6_EACH_PLAYER jb_knee7(t);
        en_hold(o, t > 150);
        if (t >= 240) jb_go7(o, JM7_MAGNET, 0);
        break;

    case JM7_MAGNET << 4:
        en_hold(o, t <= 30 ? 3 : 4 + (t - 31) / 5 % 2);
        if (t == 60 && !jb_find7(JB7_PILE, JB7_LOOSE)) child_as(o, T_JK_DUST7, px(o->x) + (o->right ? 24 : -25), px(o->y) - 9, 0, JB7_PILE);
        if (t >= 210) jb_go7(o, JM7_MAGNET, 1);
        break;
    case JM7_MAGNET << 4 | 1:                             /* (the throw: 467A00) */
        en_hold(o, t <= 40 ? 18 : t <= 43 ? 19 : t <= 83 ? 20 : t <= 86 ? 19 : t <= 126 ? 18 : 0);
        if (t == 44) { const int s = jb_find7(JB7_PILE, JB7_LOOSE); if (s) en_set_speed(s, o->right ? 64 : -64, 0); }
        if (t >= 141) jb_go7(o, JM7_MAGNET, 2);
        break;
    case JM7_MAGNET << 4 | 2: {                           /* up, 8 px a frame, to 224 px over the room */
        en_hold(o, spin);
        const int y = JB_FLOOR7 - 8 * t;
        o->y = (y > 0 ? y : 0) * 256;
        if (y > -240) break;
        const int s = jb_find7(JB7_PILE, JB7_LOOSE);
        o->x = (s ? px(en_get_x(s)) : room + (o->right ? 184 : 56)) * 256;
        jb_turn7(o); jb_go7(o, JM7_MAGNET, 3);
        break;
    }
    case JM7_MAGNET << 4 | 3: {
        en_hold(o, spin);
        const int y = -240 + 8 * t;
        o->y = (y > 0 ? y < JB_FLOOR7 ? y : JB_FLOOR7 : 0) * 256;
        if (y < JB_FLOOR7) break;
        const int s = jb_find7(JB7_PILE, JB7_LOOSE);
        if (s) { jb_bits7(o, px(en_get_x(s)), px(en_get_y(s))); W(O_PHASE + s, JB7_POP); W(O_TIMER + s, 1); }
        jb_go7(o, JM7_MAGNET, s ? 4 : 5); en_hold(o, 0);
        break;
    }
    case JM7_MAGNET << 4 | 4: en_hold(o, 0); if (t >= 30) jb_go7(o, JM7_SHIELD, 0); break;
    case JM7_MAGNET << 4 | 5: en_hold(o, t > 30); if (t >= 90) { o->aux = 0; jb_go7(o, JM7_JUMP, 0); } break;

    case JM7_SHIELD << 4:
        en_hold(o, 1);
        if (t == 1) child_as(o, T_JK_DUST7, px(o->x), px(o->y) - 9, 0, JB7_GROW);
        if (t > 90) jb_go7(o, JM7_SHIELD, 1);
        break;
    case JM7_SHIELD << 4 | 1: en_hold(o, 0); if (t >= 10) { o->vy = -27 * 64; jb_go7(o, JM7_SHIELD, 2); } break;
    case JM7_SHIELD << 4 | 2:
        en_hold(o, 14); jb_walk7(o, 307);
        if (jb_fall7(o)) { jb_go7(o, JM7_SHIELD, 3); en_hold(o, 0); SFX7(junkhit, 0x26); }
        break;
    case JM7_SHIELD << 4 | 3:
        en_hold(o, t <= 10 ? 0 : t <= 20 ? 1 : t <= 30 ? 2 : 3);
        if (t == 11 && (player_x() > px(o->x)) != o->right) jb_turn7(o);
        if (t == 21) {
            const int s = jb_find7(JB7_GROW, JB7_GROW);
            if (s) { W(O_PHASE + s, JB7_FLY); W(O_TIMER + s, 0); en_set_speed(s, o->right ? 1 : -1, 0); }
        }
        if (t >= 150) { o->aux = 0; jb_go7(o, JM7_JUMP, 0); }
        break;

    case JM7_JUMP << 4:                                   /* (vx: how fast he hops, 0 he met the wall) */
        en_hold(o, 0);
        if (t == 1) { const int d = abs(px(o->x) - player_x()) * 256 / 50; o->vx = d < 474 ? 474 : d > 563 ? 563 : d; }
        if (t >= 20) { o->vy = -27 * 64; jb_go7(o, JM7_JUMP, 1); }
        break;
    case JM7_JUMP << 4 | 1:
        en_hold(o, 14);
        if (o->vx && jb_walk7(o, o->vx)) o->vx = 0;
        if (!jb_fall7(o)) break;
        SFX7(junkhit, 0x26); en_hold(o, 0);
        if (o->vx) { jb_go7(o, JM7_JUMP, 0); break; }
        jb_turn7(o); ++o->aux; jb_go7(o, JM7_JUMP, 2);
        break;
    case JM7_JUMP << 4 | 2: en_hold(o, 0); if (t >= 10) { o->vy = -29 * 64; jb_go7(o, JM7_JUMP, 3); } break;
    case JM7_JUMP << 4 | 3: {                             /* (timer: from the top of the leap on, 468331) */
        if (o->vy <= -14 * 64) o->timer = 0;
        en_hold(o, !o->timer ? 14 : o->timer <= 3 ? 15 : o->timer <= 6 ? 16 : 17);
        if (o->timer == 4) {
            int hx, hy; en_player_pos(&hx, &hy);
            const int x = px(o->x) + (o->right ? 8 : -8), y = px(o->y) - 17, s = child_as(o, T_JK_DUST7, x, y, 0, JB7_BALL);
            const int dx = hx - x, dy = hy - y, d = (int)isqrt((uint32_t)(dx * dx + dy * dy));
            if (s >= 0) en_set_speed(s, d ? dx * 1536 / d : 0, d ? dy * 1536 / d : 1536);
        }
        jb_walk7(o, 896);
        if (jb_fall7(o)) { SFX7(junkhit, 0x26); jb_go7(o, JM7_JUMP, 4); en_hold(o, 0); }
        break;
    }
    case JM7_JUMP << 4 | 4:
        en_hold(o, t > 10);
        if (t == 11) jb_turn7(o);
        if (t >= 40) { if (o->aux >= 2) { o->aux = 0; jb_go7(o, JM7_STOMP, 0); } else jb_go7(o, JM7_JUMP, 0); }
        break;
    default: jb_go7(o, JM7_INIT, 0);
    }
}
/* his weapon table in bars (467048-4670BE), hit7's order */
static const uint8_t k_jb_hit7[8] = {1, 1, 1, 2, 4, 1, 0, 1};
static void ai_jk_junk7(Obj *o)
{
    const int v = R(O_INBOX + o->slot), hp = o->hp, move = o->phase >> 4, step = o->phase & 15;
    /* the magnet: shots bounce off; the shield: they fly through him (what they hit is the shield) */
    const int cls = move == JM7_MAGNET && step < 2 ? 6 : move == JM7_SHIELD && !(step == 3 && o->timer >= 21) ? 0xD : 1;
    int w = -1;
    box(o, cls, 4, 20, 38);
    for (int i = 0; i < 8; ++i) if (hit7(v, i)) w = i;
    if (cls == 0xD || (w >= 0 && !k_jb_hit7[w])) { if (v && cls != 0xD && !R(0x0640)) SFX7(atreflect, 0x27); W(O_INBOX + o->slot, 0); }
    int hit = en_boss_hits(o);
    if (hit && w >= 0) {
        o->hp = hp - mm6_cheats_dmg(k_jb_hit7[w]); o->fate = 0; hit = 1;
        if (o->hp < 0) { o->hp = -1; o->fate = 4; hit = 2; }
    }
    if (hit == 2) { W(SHAKE_Y, 0); ram7()[JB_SHAKE7] = 0; return; }
    junk_man7(o);
    const int hurt = R(0x0640);
    o->flash = 0; o->hidden = px(o->y) <= 0;
    if (o->hidden) harmless(o);
    if (hurt) { const int f = (60 - hurt) / 3 % 3; if (f == 1) en_hold(o, 21); else if (f == 2) o->hidden = 1; }
}

/* The shield's piece i, t frames on, from its middle (4699E0): going round him, wider for 60 frames, to 16 x 24; let go, in a stream, the first piece up to
 * 10 px a frame, the others 4; round Mega Man 12 */
static void jb_piece7(int phase, int t, int w, int i, int *x, int *y)
{
    static const int16_t from[8] = {0, 50, 90, 140, 180, 230, 270, 320};
    const int a = from[i] + (i & 1 ? -10 : 10) * (phase == JB7_FLY ? 2 * t : t), c = mm6_cos7(a), s = mm6_cos7(a - 90);
    if (phase == JB7_GROW) { const int g = t < 60 ? t : 60; *x = c * g * 16 / 15360; *y = s * g * 24 / 15360; return; }
    if (phase == JB7_HELD) { *x = c * 12 / 256; *y = s * 12 / 256; return; }
    const int top = i ? 16 : 40, n = t > i ? t - i : 0, far_ = n <= top ? n * (n + 1) / 2 : top * (top + 1) / 2 + top * (n - top);
    *x = far_ / 4 * w + c / 64; *y = s / 64;
}
static void ai_jk_dust7(Obj *o)
{
    const int dust = jb_dust7(), t = o->timer;
    if (child7(o)) return;
    if (o->phase != JB7_SPRAY && o->phase != JB7_BIT && !master_alive(T_JK_JUNK7)) {   /* (whom it held is free) */
        if (o->phase == JB7_TOP || o->phase == JB7_POP) o->fate = 2; else if (o->phase == JB7_HELD || o->phase == JB7_GROW) jb_bits7(o, px(o->x), px(o->y));
        o->fate = 2; o->hidden = 1;
        return;
    }
    switch (o->phase) {
    case JB7_SPRAY:                                       /* (46877C: out of the scrap he comes from) */
        harmless(o); en_hold(o, dust + 1 + o->aux % 2); o->timer = t < 99 ? t + 1 : 99;
        o->x += o->vx; o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (t > 10 && o->vy > 0 && px(o->y) >= 216) { SFX7(explosion, 0x27); o->fate = 5; }
        break;
    case JB7_ROCK:                                        /* (468A1C; timer: its delay. Shots bounce off) */
        if (o->timer) {
            harmless(o); o->hidden = 1;
            if (--o->timer) break;
            const int r = R(0xE1) ^ R(0xE3) ^ R(0xF3) * 7;
            o->x = r % 10 ? ((px(o->x) & ~255) + 32 + r / 10 % 12 * 16) * 256 : player_x() * 256;
            o->y = 12 * 256; o->vy = 0;
            break;
        }
        box(o, 6, 2, 16, 20); W(O_INBOX + o->slot, 0); en_hold(o, dust);
        o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (o->vy > 14 * 64 && solid7(o, 0, 2)) { jb_bits7(o, px(o->x), px(o->y)); o->fate = 2; o->hidden = 1; }
        break;
    case JB7_BIT:
        harmless(o); en_hold(o, dust + (o->aux ? o->aux : 1));
        o->x += o->vx; o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (px(o->y) > 244) { o->fate = 2; o->hidden = 1; }
        break;
    case JB7_PILE: case JB7_LOOSE: {                      /* (469188) grows 90 frames, hangs there 60 more, falls; thrown (vx, not 0): faster and faster, to 12 px a frame */
        if (R(0xF3) % 6 == 0) SFX7(tstrike, 0x35);
        en_hold(o, o->phase == JB7_PILE && t < 90 ? t / 30 : 3 + (t < 92 || o->phase != JB7_PILE ? R(0xF3) / 2 % 4 : (t - 90) / 2 % 4));
        if (o->phase == JB7_PILE) {
            const int w = t < 30 ? 14 : t < 60 ? 16 : t < 90 ? 28 : 30;
            box(o, 1, 2, w, w > 28 ? 22 : w); o->hp = 36;
            if (R(O_INBOX + o->slot)) en_take_hits(o);    /* (its 36 hits begin when it is loose: 4695A8) */
            o->hp = 36; o->fate = 0; o->flash = 0;
            if (t == 90) child_as(o, T_JK_DUST7, px(o->x), px(o->y) - 10, 0, JB7_TOP);
            if (++o->timer >= 150) { o->phase = JB7_LOOSE; o->timer = 0; }
            break;
        }
        box(o, 1, 2, 30, 22);                             /* (MM6's 32 x 16: who stands on it is not touched) */
        if (en_take_hits(o) == 2) { o->fate = 5; SFX7(explosion, 0x27); break; }
        o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (solid7(o, 0, 16)) { o->y = (((px(o->y) + 16) & ~15) - 16) * 256; o->vy = 0; }
        if (!o->vx) break;
        const int w = o->vx > 0 ? 1 : -1;
        o->x += o->vx; if (abs(o->vx) < 48 * 64) o->vx += 64 * w;
        if (solid7(o, w > 0 ? 16 : -17, 0)) { const int c = (px(o->x) + (w > 0 ? 16 : -17)) & ~15; o->x = (w > 0 ? c - 16 : c + 33) * 256; o->vx = 0; }
        break;
    }
    case JB7_TOP: {                                       /* one can stand on the pile */
        const int s = jb_find7(JB7_PILE, JB7_LOOSE);
        o->hidden = 1; W(O_INBOX + o->slot, 0);
        if (!s) { o->fate = 2; o->cls = 0; break; }
        o->x = en_get_x(s); o->y = en_get_y(s) - 10 * 256;
        solid_box(o, CLS_ONEWAY, 24, 12);
        break;
    }
    case JB7_GROW: {                                      /* round him: takes the shots (280 hits, 46973F: as good as any number) */
        box(o, 0xA, 0, 36, 48); o->hp = 100; if (R(O_INBOX + o->slot)) en_take_hits(o);
        o->hp = 100; o->fate = 0; o->flash = 0; o->hidden = 1;
        o->x = en_get_x(8); o->y = en_get_y(8) - 9 * 256;
        o->timer = t < 240 ? t + 1 : 240 - 36 + 1;        /* (36 frames once round) */
        break;
    }
    case JB7_FLY: {
        const int w = o->vx > 0 ? 1 : -1;
        int who = 0;
        harmless(o); o->hidden = 1; o->timer = t + 1;
        MM6_EACH_PLAYER for (int i = 0; i < 8 && !who; ++i) {
            int x, y; jb_piece7(o->phase, t, w, i, &x, &y);
            if (jk_here7() && !R(0xA2) && abs(px(en_get_x(0)) - px(o->x) - x) < 14 && abs(R(O_Y) - px(o->y) - y) < 18) who = mm6_coop_seat() + 1;
        }
        if (who) { o->phase = JB7_HELD; o->aux = who; o->timer = 28; o->hp = 0xCF; o->vx = 0; SFX7(damage, 0x2B); break; }
        if (t > 80) o->fate = 2;
        break;
    }
    case JB7_HELD: {                                      /* (469DC4; timer: the buttons left; hp: those he held) */
        int there = 0;
        harmless(o); o->hidden = 1; o->vx = (o->vx + 1) % 36;
        MM6_EACH_PLAYER if (mm6_coop_seat() + 1 == o->aux) {
            there = jk_here7() && !R(0xA2);
            const int held = mm6_coop_held() & 0xCF;
            for (int b = held & ~o->hp; b && o->timer; b &= b - 1) --o->timer;
            o->hp = held; o->x = en_get_x(0); o->y = en_get_y(0);
            if (there && o->timer) { held_input(0); mm6_coop_filter(0, 0, 0); } else held_input(1);
        }
        if (there && o->timer) break;
        SFX7(explosion, 0x27);
        for (int i = 0; i < 8; i += 2) { int x, y; jb_piece7(o->phase, o->vx, 1, i, &x, &y); child_as(o, T_JK_DUST7, px(o->x) + x, px(o->y) + y, 0, JB7_POP); }
        o->fate = 2;
        break;
    }
    case JB7_BALL:                                        /* (46A23C) */
        box(o, 1, 2, 16, 16); en_hold(o, dust);
        if (!t) { o->hp = 28; o->timer = 1; }
        if (en_take_hits(o) == 2) { o->fate = 5; break; }
        o->x += o->vx; o->y += o->vy;
        if (solid7(o, -8, -8) || solid7(o, 7, -8) || solid7(o, -8, 7) || solid7(o, 7, 7)) { jb_bits7(o, px(o->x), px(o->y)); o->fate = 2; o->hidden = 1; }
        break;
    default: harmless(o); o->hidden = 1; if (o->timer++) o->fate = o->phase == JB7_POP ? 5 : 2;
    }
}

/* His entrance (467404), before MM6's falling: scrap flies up where he will come from, he whirls out of it, 175 px up, and lands. JB_IN: its frames. 1: not
 * over yet, his picture in *pic (-1 none); then a fall of nothing, and his pose. */
static int jb_intro7(int k, int *pic)
{
    uint8_t *m = ram7();
    int t = m[JB_IN7] | m[JB_INH7] << 8;
    if (t == 0xFFFF) return 0;
    ++t;
    const int x7 = JB_X7 + (duel7() ? 16 : 0);           /* (his places in Wily 4: scenedata.txt 27, 83; at home 298, 39) */
    W(O_X + 8, x7); W(O_XSUB + 8, 0); W(O_FLAGS + 8, R(O_FLAGS + 8) & ~0x40);
    int up = 0;                                          /* (in quarters of a px) */
    for (int i = 200, v = -37; i < t; ++i) { up += v; if (v < 28) ++v; }
    const int y = JB_FLOOR7 + (duel7() ? 80 : 48) + (up >> 2);
    if (t >= 80 && t <= 210 && t % 10 == 0) {             /* (to 230 there: MM6 would hold the last ones in the air while the bar fills) */
        Obj o; memset(&o, 0, sizeof o);
        o.stage = k; o.slot = 8; o.x = (R(O_XPAGE + 8) * 256 + x7) * 256; o.y = 200 * 256;
        const int s = child_as(&o, T_JK_DUST7, px(o.x), y < 200 && t > 200 ? y : 200, 0, JB7_SPRAY), r = rnd(&o) + t * 13;
        if (s >= 0) { W(O_AUX + s, r & 1); en_set_speed(s, (r % 11 - 5) * 64, (r / 11 % 8 - 22) * 64); }
    }
    *pic = y > 250 ? -1 : 8 + t / 2 % 6;
    if (t > 240 && y >= JB_FLOOR7) { t = 0xFFFF; m[JB_DOWN7] = 0; W(O_Y + 8, JB_FLOOR7 - 1); jb_quake7(); }
    else W(O_Y + 8, y > 250 ? 250 : y);
    m[JB_IN7] = (uint8_t)t; m[JB_INH7] = (uint8_t)(t >> 8);
    return t != 0xFFFF;
}
/* once a frame for the game: the shaking */
static void jb_tick7(void)
{
    uint8_t *m = ram7();
    if (m[JB_SHAKE7]) { --m[JB_SHAKE7]; W(SHAKE_Y, m[JB_SHAKE7] & 2 ? 2 : 0); }
}
/* once a frame for each player: in the way of the pile (4693C2), which takes him along, hurt or not */
static void jb_each7(int k)
{
    const int there = master_alive(T_JK_JUNK7) && jk_here7();
    if (!there || R(O_PHASE + 8) != (JM7_STOMP << 4 | 2)) ram7()[JB_KNEE7 + mm6_coop_seat()] = ram7()[JB_SPARED7 + mm6_coop_seat()] = 0;
    const int s = there ? jb_find7(JB7_LOOSE, JB7_LOOSE) : 0, v = s ? (int16_t)(R(O_VX + s) << 8 | R(O_VXSUB + s)) : 0, w = v > 0 ? 1 : -1;
    if (!v) return;
    const int x = px(en_get_x(0)), d = (x - px(en_get_x(s))) * w, y = R(O_Y);
    if (d < -8 || d >= 26 || y + HEAD <= px(en_get_y(s)) - 12 || y - HEAD > px(en_get_y(s)) + 14) return;
    int to = 26 - d;
    while (to > 0 && en_solid(en_tile(k, x + (to + 8) * w, y))) --to;
    if (en_solid(en_tile(k, x + (to + 6 + 8) * w, y))) {  /* he is at the wall: both go back 8 px, and it lies there */
        en_set_speed(s, 0, 0); W(O_X + s, R(O_X + s) - 8 * w); to -= 8;
    }
    W(O_X, R(O_X) + to * w);                             /* (one screen, 16 px of wall at its sides) */
}
/* the sprites that are nobody's: the shield's pieces; the scrap that flies to the pile (46907C: sixteen there, eight here, half of them by turns) */
static void jb_draw7(int s)
{
    uint8_t *m = ram7();
    if (R(O_TYPE + 8) == 0x93 && m[JB_INH7] == 0xFF && !m[JB_DOWN7]) {   /* MM6's fall: none of its thunder and lightning (burst_draw7) */
        if (R(0xDC) == 0x61) { W(0xDC, 0xFF); W(0x0370, 0x0F); }
        if (R(0x11) & 1) m[JB_DOWN7] = 1;
    }
    MM6_EACH_PLAYER if (m[JB_KNEE7 + mm6_coop_seat()]) W(O_Y, m[JB_KNEE7 + mm6_coop_seat()]);   /* (6 px in the floor; MM6 puts him back on it every frame) */
}
static void jb_parts7(int s)
{
    for (int q = 9; q <= LAST_SLOT; ++q) {
        static const uint8_t cell[8] = {4, 6, 3, 8, 5, 7, 2, 6};
        if (en_slot_kind(q) != T_JK_DUST7) continue;
        const int ph = R(O_PHASE + q), t = ph == JB7_HELD ? R(O_VX + q) << 8 | R(O_VXSUB + q) : R(O_TIMER + q), X = px(en_get_x(q)) - CAM_X, Y = px(en_get_y(q));
        for (int j = 0; j < 8 && ph >= JB7_GROW && ph <= JB7_HELD; ++j) {
            const int i = R(0xF3) & 1 ? j : 7 - j;
            int x, y; jb_piece7(ph, t, R(O_VX + q) & 0x80 ? -1 : 1, i, &x, &y);
            jk_put7(s, T_JK_DUST7, jb_dust7() + cell[i], X + x, Y + y, 0);
        }
        for (int i = R(0xF3) & 1; i < 8 && ph == JB7_PILE; i += 2) {
            const int x0 = (px(en_get_x(q)) & ~255) + 32 + (i * 5 + 1) % 12 * 16 - px(en_get_x(q)), y0 = 212 + (i & 1) * 8 - Y, d = (int)isqrt((uint32_t)(x0 * x0 + y0 * y0));
            const int v = 307 + i * 37 % 10 * 26, at = d * 256 - v * t;   /* (1.2 to 2.1 px a frame) */
            if (at > 0 && d) jk_put7(s, T_JK_DUST7, jb_dust7() + 1 + i, X + x0 * (at / 256) / d, Y + y0 * (at / 256) / d, 0);
        }
    }
}

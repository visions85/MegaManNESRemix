/* [MM7] Slash Man (TSlashMan $46AC6C; mm6_e7_slash.h takes this in). 28 bars, 4 by touch. He is in slot 8 (phase = move), his things are T_SL_BLADE7.
 * All of it from the demake; heights and widths from his axis (24 px into his picture when he faces right), 15 over the floor.
 *   first ($46B11B): leaps at Mega Man, half a second and as far as he is (or, 2 in 3 the first time, 24 px), and with him before him a claw, which
 *     throws the buster's shots back; after two hits, or four claws, or one of a weapon he fears, the second
 *   second ($46B3EE), nothing hurts him: up backwards to the wall, from there to the other and out over the girders; five slimes; he slides down in
 *     the other corner, hangs there and pounces at Mega Man (1 in 5: he just drops)
 * A slime ($46C684) on Mega Man holds him for 300 frames, 7 less for every button; one on the floor holds who steps into it for 360. */
enum { SM7_INIT, SM7_CROUCH, SM7_LEAP, SM7_LAND, SM7_CLAW, SM7_AWAY, SM7_FLEE, SM7_WALL, SM7_UP, SM7_ROOF, SM7_DOWN, SM7_HANG, SM7_POUNCE, SM7_ROLL, SM7_DROP, SM7_RISE };
enum { SX7_CLAW = 1, SX7_SHOT, SX7_WAIT, SX7_FALL, SX7_PUDDLE, SX7_ON, SX7_BURN, SX7_BIT };
enum { S7_IN = 32, S7_DOWN, S7_HITS, S7_CLAWS, S7_NEAR };   /* (of ram7: his entrance, 255 done; 1 landed in it; hits taken, claws, short leaps in a row) */
enum { SM7_GIRDER = 80 };                                 /* what is over it is behind the girders */
static void slash_go7(Obj *o, int move) { o->phase = move; o->timer = 0; if (en_trace()) fprintf(stderr, "[slash7] move %d\n", move); }
static void slash_turn7(Obj *o) { o->x += o->right ? -8 * 256 : 8 * 256; o->right = !o->right; }
static int slash_back7(const Obj *o) { const int x = player_x() - px(o->x); return o->right ? x < -2 : x > 6; }
/* the next leap, or up and away */
static void slash_next7(Obj *o)
{
    uint8_t *m = ram7();
    if (m[S7_HITS] >= 2 || m[S7_CLAWS] >= 4) { m[S7_HITS] = m[S7_CLAWS] = m[S7_NEAR] = 0; slash_go7(o, SM7_AWAY); return; }
    const int d = abs(player_x() - px(o->x)) - 14;
    slash_go7(o, SM7_CROUCH); o->vy = -22 * 64;
    if (rnd(o) * 3 >> 8 > m[S7_NEAR]) { ++m[S7_NEAR]; o->vx = 140; } else { m[S7_NEAR] = 0; o->vx = abs(d) * 256 / 44; }
}
static int slash_floor7(Obj *o)
{
    if (o->vy < 0 || !solid7(o, 8 * (o->right ? 1 : -1), 12)) return 0;
    o->y = (sl_cell7(px(o->y) + 12) - 15) * 256; o->vy = 0; SFX7(etyakuti, 0x26);
    return 1;
}
static void slash_man7(Obj *o)
{
    static const uint8_t spin[4] = {0, 19, 18, 17}, roll[4] = {0, 17, 18, 19}, cling[3] = {15, 21, 22};
    uint8_t *m = ram7();
    const int t = o->timer++, r = o->right ? 1 : -1, room = px(o->x) & ~255, crouch = t < 4 ? 4 : t < 8 ? 1 : 4;
    int x = px(o->x) & 255;
    switch (o->phase) {
    case SM7_INIT: settle(o); en_hold(o, 4); m[S7_HITS] = m[S7_CLAWS] = m[S7_NEAR] = 0; en_face_player(o); slash_next7(o); break;
    case SM7_CROUCH: case SM7_AWAY: en_hold(o, 4); if (t >= 3) ++o->phase; break;
    case SM7_LEAP:
        en_hold(o, 0); o->x += o->vx * r; x = px(o->x) & 255;
        if (x > 228 || x < 28) o->x = (room | (x > 228 ? 228 : 28)) * 256;
        sl_drop7(o);
        if (slash_floor7(o)) slash_go7(o, SM7_LAND);
        break;
    case SM7_LAND: case SM7_RISE:
        en_hold(o, crouch);
        if (t < 12) break;
        if (slash_back7(o)) slash_turn7(o);
        if (o->phase == SM7_LAND && m[S7_HITS] < 2 && (player_x() - px(o->x)) * (o->right ? 1 : -1) < 40) slash_go7(o, SM7_CLAW); else slash_next7(o);
        break;
    case SM7_CLAW:
        en_hold(o, t < 20 ? 4 : t < 22 ? 3 : t < 24 ? 14 : t < 26 ? 13 : t < 28 ? 12 : t < 38 ? 11 : t < 40 ? 1 : 4);
        if (t == 21) { child_as(o, T_SL_BLADE7, px(o->x) + 22 * r, px(o->y) - 1, o->right, SX7_CLAW); SFX7(claw, 0x2D); ++m[S7_CLAWS]; }
        if (t < 45) break;
        if (slash_back7(o)) slash_turn7(o);
        slash_next7(o);
        break;
    case SM7_FLEE: case SM7_UP:                           /* (backwards: 30 degrees, 7 px a frame) */
        en_hold(o, o->phase == SM7_FLEE ? 0 : roll[t / 4 & 3]);
        o->x -= 1552 * r; x = px(o->x) & 255; if (px(o->y) > 8) o->y -= 896;
        if (x > 24 && x < 232 && (o->right ? x > 31 : x < 225)) break;
        o->x = (room | (o->right ? 32 : 224)) * 256; SFX7(etyakuti, 0x26); slash_go7(o, o->phase + 1);
        break;
    case SM7_WALL: en_hold(o, t < 4 || t >= 8 ? 15 : 16); if (t >= 12) { slash_turn7(o); o->x = (room | (o->right ? 224 : 32)) * 256; slash_go7(o, SM7_UP); } break;
    case SM7_ROOF:
        en_hold(o, cling[t / 2 % 3]);
        if (t == 60) for (int i = 0; i < 5; ++i) {
            const int s = child_as(o, T_SL_BLADE7, room + 32 + (R(0xE1 + (i & 3)) * (17 + 2 * i) + R(0xF3) * 29 & 255) * 3 / 4, 32, 0, SX7_WAIT);
            if (s >= 0) W(O_TIMER + s, i * 50);
        }
        if (t >= 120) { o->right = !o->right; o->x = (room | (o->right ? 31 : 224)) * 256; o->y = 48 * 256; slash_go7(o, SM7_DOWN); }
        break;
    case SM7_DOWN: en_hold(o, cling[t / 2 % 3]); o->y += 256; if (px(o->y) >= 112) slash_go7(o, SM7_HANG); break;
    case SM7_HANG:                                        /* (vx, vy: the way to him, 25 to 85 degrees down) */
        en_hold(o, cling[t / 2 % 3]);
        if (t == 54) {
            int hx, hy, vx, vy; en_player_pos(&hx, &hy);
            int dx = (hx - px(o->x)) * r - 8, dy = hy - px(o->y) - 3;
            if (dx <= 0 || dy > dx * 11) { dx = 87; dy = 1000; } else if (dy * 2145 < dx * 1000) { dx = 906; dy = 423; }
            sl_aim7(dx, dy, 1792, &vx, &vy); o->vx = vx * r; o->vy = vy;
        }
        if (t < 60) break;
        if (rnd(o) * 100 >> 8 < 20) { o->vx = o->vy = 0; slash_go7(o, SM7_DROP); } else { SFX7(pounce, 0x2D); slash_go7(o, SM7_POUNCE); }
        break;
    case SM7_POUNCE: {
        static const uint8_t flat[3] = {20, 26, 27}, steep[3] = {25, 28, 29};
        en_hold(o, (o->vy > abs(o->vx) * 3 / 2 ? steep : flat)[t / 2 % 3]);
        o->x += o->vx; o->y += o->vy; x = px(o->x) & 255;
        if (x > 228 || x < 28) o->x = (room | (x > 228 ? 228 : 28)) * 256;
        if (solid7(o, 8 * r, 12)) { o->vy = 0; slash_go7(o, SM7_ROLL); }
        break;
    }
    case SM7_ROLL:
        en_hold(o, spin[1 + t / 4]);
        if (t < 11) break;
        o->x += 12 * 256 * r; x = px(o->x) & 255;
        if (x > 228 || x < 28) o->x = (room | (x > 228 ? 228 : 28)) * 256;
        slash_go7(o, SM7_DROP);
        break;
    default: en_hold(o, 0); sl_drop7(o); if (slash_floor7(o)) slash_go7(o, SM7_RISE);
    }
}
static void ai_slash7(Obj *o)
{
    const int safe = o->phase >= SM7_AWAY, had = o->hp, v = R(O_INBOX + o->slot);
    box(o, safe ? 6 : 1, 4, 20, 30);
    if (en_boss_hits(o) == 2) return;
    if (had > o->hp) { const int n = ram7()[S7_HITS] + (had - o->hp >= 4 || hit7(v, 2) || hit7(v, 6) ? 100 : 1); ram7()[S7_HITS] = (uint8_t)(n > 200 ? 200 : n); }
    slash_man7(o);
    const int hurt = R(0x0640);
    o->flash = 0; o->hidden = px(o->y) + 15 < SM7_GIRDER;
    if (hurt) { const int f = (60 - hurt) / 3 % 3; if (f == 1) en_hold(o, 30); else if (f == 2) o->hidden = 1; }
}

/* He has slime on him: no buttons, its colours (they wait in vx and vy); 1: free. o->timer: what is left, in 2 frames; hp: the buttons he held */
static void slime_colours7(Obj *o, int on)
{
    static const uint8_t c[3] = {0x0F, 0x05, 0x26};
    if (mm6_coop_ready()) return;
    const int is = R(0x0371) == c[0] && R(0x0372) == c[1] && R(0x0373) == c[2];
    if (is == on) return;
    if (on) { o->vx = R(0x0371) | R(0x0372) << 8; o->vy = R(0x0373); }
    const uint8_t his[3] = {(uint8_t)(o->vx & 63), (uint8_t)(o->vx >> 8 & 63), (uint8_t)(o->vy & 63)};
    for (int i = 0; i < 3; ++i) W(0x0371 + i, on ? c[i] : his[i]);
    W(0x46, 1);
}
static int taps7(Obj *o)                                  /* the buttons he pressed since the last frame */
{
    const int held = mm6_coop_held() & 0xCF;
    int n = 0;
    for (int b = held & ~o->hp; b; b &= b - 1) ++n;
    o->hp = held;
    return n;
}
static void slime_bits7(Obj *o)
{
    for (int i = 0; i < 3; ++i) {
        const int s = child(o, px(o->x), px(o->y) + (i & 1) * 4, 0, SX7_BIT);
        if (s >= 0) { W(O_AUX + s, i); en_set_speed(s, (i - 1) * 128 + 26, -10 * 64); }
    }
    o->fate = 2; o->hidden = 1;
}
/* his claw, the shots it throws back, the slimes. aux: a slime's: whom it holds, + 1 */
static void ai_sl_blade7(Obj *o)
{
    const int t = o->timer++, beto = run7(T_SL_BLADE7, "slashman_beto");
    if (child7(o)) return;
    if (o->phase == SX7_ON) {
        int there = 0, off = 0;
        harmless(o);
        MM6_EACH_PLAYER if (mm6_coop_seat() + 1 == o->aux) {
            there = pl_alive();
            const int left = (t - 1) * 2 + (R(0xF3) & 1) - 7 * taps7(o);   /* (timer counts down here) */
            o->timer = left > 0 ? left / 2 : 0; off = left <= 0 || (R(0xA2) && t < 149);
            o->x = en_get_x(0); o->y = en_get_y(0) - 3 * 256;
            if (there && !off) { held_input(0); mm6_coop_filter(0, 0, 0); } else held_input(1);
        }
        if (there && !off && !master_alive(T_SLASH7)) off = 1;
        slime_colours7(o, there && !off);
        en_hold(o, beto + (o->timer > 145 ? 9 : o->timer > 140 ? 10 : 11));
        if (!there) { o->fate = 2; o->hidden = 1; } else if (off) slime_bits7(o);
        return;
    }
    if (!master_alive(T_SLASH7) && o->phase != SX7_BIT) { o->fate = 2; o->hidden = 1; return; }
    switch (o->phase) {
    case SX7_CLAW:                                        /* (its near edge moves on, 8 px a frame) */
        shot_box(o, 2, t < 3 ? 48 : t < 5 ? 34 : 20, 24); en_hold(o, run7(T_SL_BLADE7, "slashman_claw") + t / 2);
        for (int i = 1; i <= 3 && t < 8; ++i) {
            const int x = px(en_get_x(i)), y = px(en_get_y(i));
            if (R(O_TYPE + i) < 0x09 || R(O_TYPE + i) > 0x0F || !R(O_CLASS + i) || abs(x - px(o->x)) > 32 || abs(y - px(o->y)) > 20) continue;
            const int s = child(o, x, y, !o->right ? 0 : 1, SX7_SHOT);
            if (s >= 0) en_set_speed(s, R(O_FLAGS + i) & 0x40 ? -0x400 : 0x400, 0);
            W(O_TYPE + i, 0); W(O_INDEX + i, 0xFF); W(O_HP + i, 0xFF); SFX7(atreflect, 0x2A);
        }
        if (t >= 9) { o->fate = 2; o->hidden = t > 9; }
        break;
    case SX7_SHOT: shot_box(o, 1, 8, 6); en_hold(o, run7(T_SL_BLADE7, "buster")); en_move_free(o); break;
    case SX7_WAIT: harmless(o); o->hidden = 1; o->timer = t ? t - 1 : 0; if (!t) { o->phase = SX7_FALL; SFX7(fall, 0x2B); } break;
    case SX7_FALL: {
        int who = 0;
        harmless(o); en_hold(o, beto);
        o->y += o->vy; if (o->vy < 20 * 64) o->vy += 64;
        o->hidden = px(o->y) + 8 < SM7_GIRDER;
        MM6_EACH_PLAYER if (!who && !R(0xA2) && pl_alive() && touches_player(o, 16, 14)) who = mm6_coop_seat() + 1;
        for (int i = FIRST_SLOT; who && i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_SL_BLADE7 && R(O_PHASE + i) == SX7_ON && R(O_AUX + i) == who) { o->fate = 2; o->hidden = 1; return; }
        if (who) { o->phase = SX7_ON; o->aux = who; o->timer = 150; o->hp = 0xCF; o->vx = o->vy = 0; SFX7(mucus, 0x3B); en_hold(o, beto + 9); return; }
        if (solid7(o, 0, 4)) { SFX7(mucus, 0x3B); o->y = (sl_cell7(px(o->y) + 4) - 8) * 256; o->vy = 0; o->phase = SX7_PUDDLE; o->timer = 0; o->aux = 0; }
        break;
    }
    case SX7_PUDDLE: {                                    /* (vx: the 360 frames of the one in it) */
        int there = 0;
        harmless(o); en_hold(o, beto + (t < 5 ? 3 : t < 10 ? 6 : t < 15 ? 7 : 8));
        if (t > 200) o->timer = 200;
        if (t >= 15) MM6_EACH_PLAYER {
            if (!o->aux && pl_alive() && R(0x94) != 7 && R(0x94) != 4 && R(O_TYPE) != 3 && abs(px(en_get_x(0)) - px(o->x)) < 16 && abs(px(en_get_y(0)) + 8 - px(o->y)) < 8) {
                o->aux = mm6_coop_seat() + 1; o->vx = 360; o->hp = 0xCF;
            }
            if (mm6_coop_seat() + 1 == o->aux) {
                there = pl_alive() && !R(0xA2);
                o->vx -= 1 + 7 * taps7(o);
                if (there && o->vx > 0) { W(0x40, R(0x40) & 0x70); W(0x42, R(0x42) & 0x70); W(0x43, 0); W(0x99, 0); W(0x9A, 0); mm6_coop_filter(0x70, 0, 0); }   /* (he can shoot) */
            }
        }
        if (o->aux ? !there || o->vx <= 0 : t >= 75) slime_bits7(o);
        break;
    }
    case SX7_BURN: child_as(o, T_SL_BLADE7, px(o->x) - 8, px(o->y), 0, C7_PUFF); child_as(o, T_SL_BLADE7, px(o->x) + 8, px(o->y), 0, C7_PUFF); o->fate = 2; o->hidden = 1; break;
    default: harmless(o); en_hold(o, beto + 3 + o->aux); o->x += o->vx; sl_drop7(o);
    }
}
/* His entrance ($46AC92), before MM6's falling: spins in from the left down to the floor, up to the right wall, and away over the top.
 * S7_IN: its frames. 1: not over yet, his picture in *pic (-1 none) */
static int slash_in7(int k, int *pic)
{
    static const uint8_t spin[4] = {0, 19, 18, 17}, roll[4] = {0, 17, 18, 19};
    uint8_t *m = ram7();
    int t = m[S7_IN], x, y, right = 1;
    (void)k;
    if (t == 255) return 0;
    m[S7_IN] = (uint8_t)++t; m[S7_DOWN] = 0;
    if (t == 27 || t == 57) SFX7(etyakuti, 0x26);
    if (t <= 27) { x = (1684 * t >> 8) - 40; y = 136 + (613 * t >> 8); *pic = spin[t / 4 & 3]; }
    else if (t < 40) { x = 137; y = 193; *pic = t < 32 ? 4 : t < 36 ? 1 : 4; }
    else if (t < 57) { x = 137 + (1152 * (t - 39) >> 8); y = 193 - (1373 * (t - 39) >> 8); *pic = spin[(t - 39) / 4 & 3]; }
    else if (t < 70) { x = 224; y = 96; right = 0; *pic = t < 61 || t >= 65 ? 15 : 16; }
    else { x = 209 - (1267 * (t - 69) >> 8); y = 96 - (1267 * (t - 69) >> 8); *pic = roll[(t - 69) / 4 & 3]; }
    if (y > 193) y = 193;
    if (t >= 119) { m[S7_IN] = 255; W(O_X + 8, 199); W(O_Y + 8, 24); W(O_FLAGS + 8, R(O_FLAGS + 8) & ~0x40); return 0; }
    if (x < 4 || y + 15 < SM7_GIRDER) *pic = -1;
    W(O_X + 8, x < 0 ? 0 : x); W(O_XSUB + 8, 0); W(O_Y + 8, y < 0 ? 0 : y); W(O_FLAGS + 8, (R(O_FLAGS + 8) & ~0x40) | (right ? 0x40 : 0));
    return 1;
}
/* MM6's falling after it, without its lightning (as burst_draw7), and with his landing's sound */
static void slash_draw7(void)
{
    if (R(O_TYPE + 8) != 0x93 || ram7()[S7_IN] != 255 || ram7()[S7_DOWN]) return;
    if (R(0xDC) == 0x61) { W(0xDC, 0xFF); W(0x0370, 0x0F); }
    if ((R(0x11) & 1) && R(O_Y + 8) > 120) { ram7()[S7_DOWN] = 1; SFX7(etyakuti, 0x26); }
}

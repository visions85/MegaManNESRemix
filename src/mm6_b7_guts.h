/* [MM7] Guts Man in his machine (TGutsman 4B3E24; mm6_e7_wily1.h takes this in): page 27, Wily 1's last boss. 28 bars, 4 by touch; only his head can be hit, from the
 * rest shots bounce off. His picture is 64 x 80, his place 24 px into it and 40 down (the middle of the head's box), its last line 39 under it. v / 4 px a frame.
 *   leap      on the spot, 34 px high; the floor shakes until the rock lies
 *   rock      (TGutsRock 4B3050) with each one the ceiling comes down a row, three times (sub_4B38DC). It bounces once and lies; he can stand on it
 *   rush      4 px a frame to the rock and against it: it slides to the left wall. Who stands in its way takes 4, in the air it only shoves him along
 *   grab      1 time in 4 instead: the claw open, faster and faster to the left; a shot throws him back a little. Whom he gets he carries to the left, 1 px a
 *             frame, and rams into the ceiling: 2 bars, 2 more for each row it has come down
 * Slash Claw and a full Noise Crush send the rock back at him: 4 bars (4B38B4, 4B4212). */
enum { GMC_WAIT, GMC_QUIET, GMC_FALL, GMC_SHOWN, GMC_ARM, GMC_FILL, GMC_ARMDOWN, GMC_STAND, GMC_LEAP, GMC_LANDED, GMC_ROCK, GMC_RUSH, GMC_PUSH, GMC_BACK, GMC_GRAB, GMC_GO, GMC_CARRY, GMC_UP, GMC_LET, GMC_DEAD,
       GMC_BODY = 0x40, GMC_PART, GMC_BOOM };
enum { RK_WAIT, RK_FALL, RK_LIE, RK_SHIELD = 0x40, RK_PIECE, RK_HURT };
enum { GMC_X7 = 216, GMC_FOOT7 = 39, GMC_SAFE7 = 60, GMC_DROPS7 = 3 };
/* the machine and the rock are more sprites than the console has: by turns from either end (TWICE7) */
static void gu_cell7(Obj *o, int f) { en_hold(o, f + 27 * (R(0xF3) & 1)); }
static void rk_cell7(Obj *o, int f) { en_hold(o, f + 7 * (R(0xF3) & 1)); }
static void gu_go7(Obj *o, int phase) { o->phase = phase; o->timer = 0; ram7()[W1_GHIGH7] = 0; if (en_trace()) fprintf(stderr, "[wily1] Guts Man: phase %d at %d, ceiling %d\n", phase, px(o->x) & 255, ram7()[W1_DROPS7]); }
static void gu_quake7(int frames) { ram7()[W1_SHAKE7] = (uint8_t)(frames / 2); }
static void gu_fall7(Obj *o, int most) { o->y += o->vy; if (o->vy < most * 64) o->vy += 64; }
static int gu_rock7(void)                                /* the rock's slot, 0 none */
{
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_W1_ROCK7 && R(O_PHASE + i) <= RK_LIE) return i;
    return 0;
}
static int gu_v7(int s) { return (int8_t)R(O_AUX + s); }  /* (its speed sideways: aux) */
static void gu_boom7(Obj *o, int x, int y) { child_as(o, T_W1_GUTS7, x, y, 0, GMC_BOOM); SFX7(explosion, 0x27); }

/* ---- the rock ---- */
static void rk_burst7(Obj *o)                            /* TRockBroken 4B2C54 */
{
    SFX7(explosion, 0x27);
    for (int i = 0; i < 6; ++i) {
        const int r = (rnd(o) + 37 * i + R(0xE2 + (i & 1))) & 255, left = i < 3, s = child_as(o, T_W1_ROCK7, px(o->x) - (left ? 16 : 0) + r % 16, px(o->y) - 16 + 16 * (i % 3), 0, RK_PIECE);
        if (s >= 0) { W(O_AUX + s, 1 + (r + i) % 6); en_set_speed(s, left ? -128 : 128, (-4 - r / 16 % 12) * 64); }
    }
    o->phase = RK_PIECE; o->fate = 2; o->hidden = 1; o->cls = 0; W(O_INBOX + o->slot, 0);
}
static void rk_hurt7(const Obj *o) { int x, y; en_player_pos(&x, &y); child_as(o, T_W1_ROCK7, x, y, 0, RK_HURT); }   /* 4 for him (none while he is safe) */
static void ai_w1_rock7(Obj *o)
{
    const int t = o->timer, page0 = W1_GUTS7 * 256;
    o->right = 0; o->hidden = 0;
    if (o->phase == RK_PIECE) {
        harmless(o); rk_cell7(o, o->aux); o->x += o->vx; gu_fall7(o, 28);
        if (px(o->y) > 236) { o->fate = 2; o->hidden = 1; }
        return;
    }
    if (o->phase == RK_HURT) { shot_box(o, 4, 16, 16); o->hidden = 1; o->timer = t + 1; if (t >= 2) { o->fate = 2; o->cls = 0; } return; }
    if (!master_alive(T_W1_GUTS7)) { harmless(o); o->fate = 2; o->hidden = 1; return; }
    if (o->phase == RK_SHIELD) {                         /* shots bounce off the rock; two weapons push it (aux: its slot) */
        const int s = o->aux, v = R(O_INBOX + o->slot);
        W(O_INBOX + o->slot, 0); o->hidden = 1;
        if (en_slot_kind(s) != T_W1_ROCK7 || R(O_PHASE + s) > RK_LIE) { o->fate = 2; o->cls = 0; return; }
        o->x = en_get_x(s); o->y = en_get_y(s);
        solid_box(o, CLS_DEFLECT, 46, 48);
        if ((hit7(v, 3) || (hit7(v, 7) && (v & 15) >= 4)) && !gu_v7(s) && player_x() < px(o->x)) { W(O_AUX + s, 1); SFX7(athit, 0x35); }
        return;
    }
    rk_cell7(o, 0);
    if (o->phase == RK_WAIT) {
        harmless(o); o->hidden = 1; o->timer = t + 1; o->vx = 0;
        if (t < 8) return;
        o->phase = RK_FALL; o->timer = 0; o->y = 0; o->vy = 9 * 64; o->aux = 0;
        const int s = child_as(o, T_W1_ROCK7, px(o->x), px(o->y), 0, RK_SHIELD);
        if (s >= 0) W(O_AUX + s, o->slot);
        return;
    }
    if (R(O_PHASE + 8) == GMC_DEAD) { if (px(o->x) > page0 + 232 || R(O_HP + 8) == 0xFE) { harmless(o); o->fate = 2; o->hidden = 1; return; } }
    const int ride = en_rider(o);
    const int32_t x0 = o->x, y0 = o->y;
    int v = (int8_t)o->aux;
    W(O_INBOX + o->slot, 0);
    if (o->phase == RK_FALL) {                           /* (o->timer: it has bounced) */
        gu_fall7(o, 28);
        if (px(o->y) > 152 && o->vy > 0 && solid7(o, 0, 23)) {
            o->y = (((px(o->y) + 23) & ~15) - 23) * 256; SFX7(eq, 0x26);
            if (!t && !v) { o->timer = 1; o->vy = -12 * 64; } else { o->phase = RK_LIE; o->timer = 0; o->vy = 0; ram7()[W1_SHAKE7] = 0; }
        }
        if (o->phase == RK_FALL) {                       /* on his head: 4, and it bursts (once the machine is beaten it only bursts: solid as it is it would press him through the floor) */
            int hit = 0;
            MM6_EACH_PLAYER if (pl_alive() && R(O_TYPE) != 3 && !R(O_YPAGE) && o->vy > 0 && abs(R(O_X) - (px(o->x) & 255)) < 27 && R(O_Y) - 8 >= px(o->y) && R(O_Y) - 8 <= px(o->y) + 26) { if (R(O_PHASE + 8) != GMC_DEAD) rk_hurt7(o); hit = 1; }
            if (hit) { rk_burst7(o); return; }
        }
    }
    if (v) {
        o->x += v * 64;
        if (v > 0) { if (v < 120) ++v; }
        else {
            if (v > -120) --v;
            int hit = solid7(o, -24, 0);
            if (hit && ride) rk_hurt7(o);
            MM6_EACH_PLAYER if (pl_alive() && R(O_TYPE) != 3 && !R(O_YPAGE) && R(O_XPAGE) == W1_GUTS7) {
                const int x = R(O_X) + page0, y = R(O_Y), low = R(0x94) == 3;
                if (x + (low ? 12 : 5) < px(o->x) - 22 || x > px(o->x) || y + 14 < px(o->y) - 20 || y - (low ? 1 : 7) > px(o->y) + 23) continue;
                if (R(0x94) == 7 && px(o->x) > page0 + 24 + 28) en_push_player(o->stage, (int)(o->x - x0)); else { rk_hurt7(o); hit = 1; }
            }
            if (hit) { rk_burst7(o); return; }
        }
        o->aux = (uint8_t)v;
    }
    solid_box(o, 0x50, 44, 48);
    if (ride) en_carry(o, 1, x0, y0);
}

/* ---- he whom he carries (as mm6_b7_shademan.h) ---- */
static void gu_hold7(int last) { ram7()[W1_GHOLD7] = last ? 2 : 1; if (mm6_coop_ready()) held_input(last); }
static void gu_held7(void)                               /* (one player: his pad counts only when written before he moves) */
{
    if (mm6_coop_ready() || !ram7()[W1_GHOLD7]) return;
    held_input(ram7()[W1_GHOLD7] == 2); ram7()[W1_GHOLD7] = 0;
}
static void w1_guts_each7(void)
{
    uint8_t *m = ram7();
    if (R(O_XPAGE) != W1_GUTS7 || R(O_YPAGE) || !pl_alive()) { if (m[W1_GSEAT7] == mm6_coop_seat() + 1) m[W1_GSEAT7] = 0; return; }
    const int roof = (3 + m[W1_DROPS7]) * 16 + HEAD, mine = m[W1_GSEAT7] == mm6_coop_seat() + 1;
    if (!mine) { if (m[W1_DROPS7] && R(O_Y) < roof && R(O_TYPE) != 3 && !mm6_wily7_won(mm6_crossover_current())) { W(O_Y, roof); W(O_YSUB, 0); } return; }   /* (it has come down on him; not on his beam, when he leaves) */
    const int x = R(O_XPAGE + 8) * 256 + R(O_X + 8) - 20, last = R(O_PHASE + 8) != GMC_CARRY && R(O_PHASE + 8) != GMC_UP;
    gu_hold7(last);
    W(O_XPAGE, x >> 8); W(O_X, x); W(O_Y, last ? roof : m[W1_GY7]); W(O_YSUB, 0); W(O_VX, 0); W(O_VXSUB, 0);
    if (!last && m[W1_GRAM7] == 1) {                     /* into the ceiling */
        const int hp = R(O_HP) - 2 * (1 + m[W1_DROPS7]);
        m[W1_GRAM7] = 2;
        W(O_HP, hp >= 0 ? hp : 0x80); SFX7(athit, 0x2B); W(0xA2, 90);
        if (hp < 0) { m[W1_GSEAT7] = 0; gu_hold7(1); return; }
    }
    if (last) {                                          /* he falls (speed 0 is standing, to MM6) */
        m[W1_GSEAT7] = 0; W(0xA2, 90); W(O_VXSUB, 0x40);
        if (!mm6_controls_hurt()) W(0x94, 7);
    }
}

/* ---- the machine ---- */
static int gu_take7(Obj *o, int dmg)                     /* what the rock does to him: 1 it was the last */
{
    if (R(0x0640)) return 0;
    if (o->hp > 0x7F) o->hp -= 0x100;
    o->hp -= mm6_cheats_dmg(dmg); W(0x0640, GMC_SAFE7); W(0x063F, 2); SFX7(athit, 0x35);
    if (en_trace()) fprintf(stderr, "[wily1] Guts Man: his own rock, %d bars\n", o->hp + 1);
    if (o->hp >= 0) return 0;
    o->hp = -1;
    return 1;
}
static void gu_dead7(Obj *o)
{
    ram7()[W1_GSEAT7] = 0; W(0x0640, 0); W(0xDC, 0x1A); gu_quake7(420);
    gu_go7(o, GMC_DEAD); o->aux = 0; o->vx = o->vy = 0; harmless(o); gu_cell7(o, 24);
    const int s = child_as(o, T_W1_GUTS7, px(o->x), px(o->y), 0, GMC_PART);
    if (s >= 0) en_set_speed(s, 0, 0);
}
static void gu_make7(Obj *o)                             /* a rock (4B2CA0) */
{
    uint8_t *m = ram7();
    const int page0 = W1_GUTS7 * 256, r = rnd(o) % 100, him = player_x();
    int x = r < 15 ? him + 40 : r < 30 ? him : r < 45 ? page0 + 40 + (R(0xE3) & 95) : page0 + 168;
    if (m[W1_DROPS7] < GMC_DROPS7) { mm6_crossover_switch_group(o->stage, W1_SW_ROOF7 + m[W1_DROPS7]); ++m[W1_DROPS7]; }
    if (x < page0 + 56) x = page0 + 56;
    if (x > page0 + 168) x = page0 + 168;
    child_as(o, T_W1_ROCK7, x, 0, 0, RK_WAIT);
}
static void ai_w1_guts7(Obj *o)
{
    uint8_t *m = ram7();
    const int page0 = W1_GUTS7 * 256, t = o->timer | (o->slot == 8 ? m[W1_GHIGH7] << 8 : 0);   /* (one of his phases takes longer than a byte) */
    if (o->phase == GMC_BOOM) { harmless(o); o->hidden = 1; o->fate = 5; return; }
    if (o->phase == GMC_PART) {                           /* a piece of the machine comes off, bounces once and is gone (4B4EDE) */
        harmless(o); gu_cell7(o, 25); o->right = 0; gu_fall7(o, 28);
        if (!o->aux && o->vy > 0 && solid7(o, 8, 24)) { o->aux = 1; o->vy = -12 * 64; }
        if (px(o->y) > 236) { o->fate = 2; o->hidden = 1; }
        return;
    }
    if (o->phase == GMC_BODY) {                           /* all but his head: a hit does nothing */
        const int v = R(O_INBOX + o->slot);
        W(O_INBOX + o->slot, 0); o->hidden = 1; o->right = 0;
        if (!master_alive(T_W1_GUTS7) || R(O_PHASE + 8) == GMC_DEAD) { o->fate = 2; o->cls = 0; return; }
        o->x = en_get_x(8) + 8 * 256; o->y = en_get_y(8) + 24 * 256;
        if (!R(O_CLASS + 8)) { o->cls = 0; return; }
        box(o, 6, 4, 32, 32);
        if (v && v != 0x20 && v != 0x30 && v != 0x40 && R(O_PHASE + 8) == GMC_GO && !R(O_AUX + 8)) W(O_AUX + 8, 16);
        return;
    }
    if (o->phase == GMC_WAIT) {
        harmless(o); o->hidden = 1;
        if (CAM_X != page0 || R(O_XPAGE) != W1_GUTS7 || !b5w_player_free() || R(O_YPAGE) || R(0x58) || R(0xF9)) return;
        if (w1_air7(o)) return;
        o->slot = b4w_to_slot8(o->slot);
        o->x = (page0 + GMC_X7) * 256; o->y = 0; o->right = 0; o->hp = -1; o->vx = o->vy = 0; o->aux = 0;
        for (int i = W1_SHAKE7; i < W1_GEND7; ++i) m[i] = 0;
        gu_go7(o, GMC_QUIET);
        return;
    }
    if (b4w_moved_now(o)) { harmless(o); return; }
    gu_held7();
    const int next = t + 1, begins = o->phase < GMC_ARMDOWN, open = o->phase >= GMC_STAND && o->phase < GMC_DEAD && o->phase != GMC_CARRY && (o->phase != GMC_UP || m[W1_GRAM7]);
    int cell = 0;
    o->hidden = 0; o->flash = 0; o->right = 0;
    if (begins) b2w_lock_input(1);
    { static const uint8_t red[3] = {0x0F, 0x15, 0x26}, grey[3] = {0x0F, 0x10, 0x30}; put_colours(0x0379, red); put_colours(0x037D, grey); }   /* (his and the rock's) */
    if (!open) harmless(o);
    else {
        int body = 0;
        for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) body |= en_slot_kind(i) == T_W1_GUTS7 && R(O_PHASE + i) == GMC_BODY;
        if (!body) child_as(o, T_W1_GUTS7, px(o->x) + 8, px(o->y) + 24, 0, GMC_BODY);
        box(o, 1, 4, 16, 16);
        const int hit = cs_hits7(o, C7_GUTS, GMC_SAFE7);
        if (hit == 2) { gu_dead7(o); return; }
        if (hit && o->phase == GMC_GO && !o->aux) o->aux = 16;
    }
    int rock = o->phase >= GMC_ROCK && o->phase <= GMC_PUSH ? gu_rock7() : 0;
    if (rock && gu_v7(rock) > 0 && px(o->x) < px(en_get_x(rock)) + 31) {   /* it has been sent back at him */
        W(O_AUX + rock, 0); W(O_X + rock, (uint8_t)(px(o->x) - 30)); W(O_PHASE + rock, RK_LIE);
        Obj q; memset(&q, 0, sizeof q); q.stage = o->stage; q.slot = rock; q.x = en_get_x(rock); q.y = en_get_y(rock); q.kd = o->kd;
        rk_burst7(&q); W(O_TYPE + rock, 0); W(O_CLASS + rock, 0); rock = 0;
        if (gu_take7(o, 4)) { gu_dead7(o); return; }
    }
    switch (o->phase) {
    case GMC_QUIET:                                       /* (his picture is over the room's edge until frame 254) */
        o->hidden = 1;
        if (next == 60) W(0xDC, 0x1A);
        if (next == 90) { SOUND(0x0C); gu_quake7(120); }
        if (next >= 254) { o->y = 0; o->vy = 14 * 64; gu_go7(o, GMC_FALL); return; }
        break;
    case GMC_FALL:
        gu_fall7(o, 40);
        if (px(o->y) < 64 || !solid7(o, 8, GMC_FOOT7)) break;
        o->y = (((px(o->y) + GMC_FOOT7) & ~15) - GMC_FOOT7) * 256; o->vy = 0; SFX7(eq, 0x26); gu_quake7(30);
        gu_go7(o, GMC_SHOWN); gu_cell7(o, 0);
        return;
    case GMC_SHOWN: if (next >= 60) { gu_go7(o, GMC_ARM); return; } break;
    case GMC_ARM: cell = t < 8 ? 6 + t / 2 : 10; if (next >= 38) { gu_go7(o, GMC_FILL); return; } break;
    case GMC_FILL: gu_cell7(o, 10); if (cs_fill7(o)) gu_go7(o, GMC_ARMDOWN); return;   /* (it counts o->timer) */
    case GMC_ARMDOWN: cell = 9 - t / 2; if (next >= 8) { o->aux = 30; gu_go7(o, GMC_STAND); return; } break;

    case GMC_STAND: cell = t >= o->aux; if (next >= o->aux + 5) { o->vy = -16 * 64; SFX7(car, 0x3B); gu_go7(o, GMC_LEAP); return; } break;
    case GMC_LEAP:
        cell = (o->vy < 0 ? 4 : 2) + t / 5 % 2;
        gu_fall7(o, 28);
        if (o->vy <= 0 || !solid7(o, 8, GMC_FOOT7)) break;
        o->y = (((px(o->y) + GMC_FOOT7) & ~15) - GMC_FOOT7) * 256; o->vy = 0; SFX7(eq, 0x26); gu_quake7(360);
        gu_go7(o, GMC_LANDED); gu_cell7(o, 0);
        return;
    case GMC_LANDED: cell = t / 5 == 1; if (next >= 15) { gu_go7(o, GMC_ROCK); return; } break;
    case GMC_ROCK:
        cell = 13 + t / 7 % 4;
        if (next == 60 && !rock) { gu_make7(o); break; }
        if (next > 60 && !rock) { o->aux = 0; gu_go7(o, GMC_BACK); return; }
        if (next >= 130) { SFX7(car, 0x3B); gu_go7(o, GMC_RUSH); return; }
        break;
    case GMC_RUSH:
        cell = 18 + t / 2 % 2;
        if (!rock) { o->aux = 0; gu_go7(o, GMC_BACK); return; }
        o->x -= 4 * 256;
        if (px(o->x) < px(en_get_x(rock)) + 33) { gu_go7(o, GMC_PUSH); return; }
        break;
    case GMC_PUSH:
        cell = 20 + t / 2 % 2;
        if (!rock) { o->aux = 0; gu_go7(o, GMC_BACK); return; }
        o->x -= 640;
        if (!gu_v7(rock) && R(O_PHASE + rock) == RK_LIE && px(o->x) < px(en_get_x(rock)) + 29) W(O_AUX + rock, (uint8_t)-12);
        break;
    case GMC_BACK:                                        /* aux: 1 after a grab: then it is the rock again for certain */
        cell = t < 30 ? 0 : t / 5 % 2;
        if (t < 30) break;
        o->x += 384;
        if (px(o->x) < page0 + GMC_X7) break;
        o->x = (page0 + GMC_X7) * 256;
        if (!o->aux && (rnd(o) & 3) == 0) gu_go7(o, GMC_GRAB); else { o->aux = 50; gu_go7(o, GMC_STAND); }
        return;

    case GMC_GRAB: cell = 12 + t / 10 % 2; if (next >= 80) { o->vx = 0; o->aux = 0; gu_go7(o, GMC_GO); return; } break;
    case GMC_GO:                                          /* (vx: v; aux: the frames he is still thrown back) */
        cell = 2 + t / 5 % 2;
        MM6_EACH_PLAYER {
            int x, y; en_player_pos(&x, &y);
            if (m[W1_GSEAT7] || !pl_alive() || R(O_TYPE) == 3 || R(0xA2) || R(O_YPAGE) || x < px(o->x) - 24 || x > px(o->x) || y < px(o->y) - 28 || y > px(o->y) + 30) continue;
            m[W1_GSEAT7] = (uint8_t)(mm6_coop_seat() + 1); m[W1_GRAM7] = 0; m[W1_GY7] = (uint8_t)(px(o->y) + 14);
        }
        if (m[W1_GSEAT7]) { harmless(o); gu_go7(o, GMC_CARRY); gu_hold7(0); return; }
        if (!o->aux) { o->x += o->vx * 64; if (o->vx > -16) --o->vx; }
        if (next > 300 || px(o->x) - 8 < player_x()) { o->aux = 1; gu_go7(o, GMC_BACK); return; }
        if (o->aux) { --o->aux; o->x += 128; }
        break;
    case GMC_CARRY:
        cell = 22 + t / 5 % 2;
        if (!m[W1_GSEAT7]) { o->aux = 1; gu_go7(o, GMC_BACK); return; }
        m[W1_GY7] = (uint8_t)(px(o->y) + 14 + t / 5 % 2);
        if (px(o->x) < page0 + 88) o->x += 256; else if (next > 60) { gu_go7(o, GMC_UP); return; }
        break;
    case GMC_UP: {                                        /* the arm goes up with him, 10 px a frame */
        const int roof = 3 + m[W1_DROPS7], y = px(o->y) - 6 - 10 * next;   /* (y: the demake's, his picture's top: 20 over his middle; at last he sticks in the ceiling, 4B474F) */
        cell = t < 3 ? 11 : 10;
        if (!m[W1_GRAM7]) { if (y + 24 < roof * 16) { m[W1_GY7] = (uint8_t)(roof * 16 - 4); m[W1_GRAM7] = 1; } else m[W1_GY7] = (uint8_t)(y + 20); }
        if (next >= 63) { gu_go7(o, GMC_LET); return; }
        break;
    }
    case GMC_LET: cell = t < 5 ? 11 : 0; if (next >= 20) { o->aux = 1; gu_go7(o, GMC_BACK); o->timer = 30; return; } break;

    default:                                             /* GMC_DEAD (4B49F3) */
        cell = 24;
        if (t < 420) {
            if (t == o->vx) { gu_boom7(o, px(o->x) - 24 + 16 + (rnd(o) & 31), px(o->y) - 24 + (R(0xE3) & 31) + 16); o->vx = t + 20 - t * 15 / 420; }
        } else o->hidden = 1;
        if (t == 420) { m[W1_WHITE7] = 16; m[W1_SHAKE7] = 0; o->hp = -2; cs_beaten7(o, 60); }
        if (t >= 440) { o->fate = 2; return; }
        break;
    }
    o->timer = next & 255; m[W1_GHIGH7] = (uint8_t)(next >> 8);
    gu_cell7(o, cell);
    if (open && R(0x0640)) { const int f = (GMC_SAFE7 - R(0x0640)) % 9 / 3; o->flash = 0; if (f == 1) gu_cell7(o, 26); else if (f == 2) o->hidden = 1; }
}

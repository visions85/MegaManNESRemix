/* [MM7] Burst Man (TBurstMan $46520D; mm6_e7.h's E7_CODE takes this in). 28 bars, 4 by touch; nothing else of his hurts but the bombs' blasts (3).
 * He is in slot 8 (phase = move << 4 | step), his bubbles are T_BWRAP7 in the others. Heights and widths from the middle of his box, 15 over the
 * floor. A hit: 60 frames nothing else hits him, 3 each himself, a white burst, nothing.
 *   wait ($465B17) 60 frames, facing Mega Man; then the wraps, or (1 in 2) the bubbles from the side, the rising ones and the wraps
 *   wraps ($465B7F) three, 70 frames apart; then a jump, 88 px high, the way of the last
 *   side bubbles ($465D89) three, 5 frames apart, one over the other: they only push, into the bumpers of the walls
 *   rising bubbles ($465E2F) four under Mega Man, whenever the room's clock can be divided by 50: they carry him to the spikes
 * A Danger Wrap ($488BA8) flies in waves; at Mega Man, on the way down, or at a wall it rises; at the ceiling it lets its bomb fall. Mega Man
 * in it ($4891BC): the big bubble takes him to the spikes; 16 buttons or 8 of his shots break it, its bomb falls. A bomb lies there, blinks and
 * goes off after 120 frames.
 * The walls' bumpers ($4901DC) push 5 px a frame, less each frame, and up while A is held. */
enum { BM7_INIT, BM7_WAIT, BM7_WRAPS, BM7_JUMP, BM7_SIDE, BM7_RISING };
enum { BW7_FLY, BW7_RISE, BW7_POP, BW7_BIG, BW7_BOMB, BW7_SIDE, BW7_SEED, BW7_UP, BW7_TOP };
enum { BU7_SEAT = CR7_BLINK, BU7_TAPS = CR7_HOT, BU7_IN = CR7_BLINK + 1, BU7_DOWN };   /* who is in the big bubble, + 1; the halves of a shot's worth his buttons did; his entrance; 1 landed in it */
_Static_assert(BU7_DOWN < EN_STAGE_RAM, "Burst Man's state");
static void burst_go7(Obj *o, int move) { o->phase = move << 4; o->timer = 0; o->aux = 0; o->vx = o->vy = 0; if (en_trace()) fprintf(stderr, "[burst7] move %d\n", move); }
static int burst_make7(const Obj *o, int x, int y, int vx, int phase)
{
    const int s = child_as(o, T_BWRAP7, x, y, 0, phase);
    if (s >= 0) en_set_speed(s, vx, 0);
    return s;
}
static void burst_man7(Obj *o)
{
    const int t = ++o->timer, w = o->right ? 1 : -1;
    switch (o->phase >> 4) {
    case BM7_INIT:
        sram()[BU7_SEAT] = 0;
        settle(o); en_face_player(o); en_hold(o, 0); burst_go7(o, BM7_WAIT);
        break;
    case BM7_WAIT:
        en_hold(o, 0); en_face_player(o);
        if (t >= 60) burst_go7(o, rnd(o) & 1 ? BM7_WRAPS : BM7_SIDE);
        break;
    case BM7_WRAPS: {                                     /* (aux: how many are off) */
        en_hold(o, o->aux < 3 && t > 60 ? 11 : 10);
        if (o->aux < 3 && t == 61) {
            en_face_player(o);
            const int s = burst_make7(o, px(o->x) + (o->right ? 16 : -15), px(o->y), o->right ? 154 : -154, BW7_FLY);
            if (s >= 0) W(O_AUX + s, px(o->y));
        }
        if (o->aux < 3 && t >= 70) { ++o->aux; o->timer = 0; }
        else if (o->aux >= 3 && t >= 51) burst_go7(o, BM7_JUMP);
        break;
    }
    case BM7_JUMP:
        if (o->phase & 15) {
            if ((o->phase & 15) == 1) {
                en_hold(o, 16);
                if (!solid7(o, 16 * w, -12)) o->x += 192 * w;
                o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
                if (o->vy > 0 && floor_at(o, px(o->x))) { SFX7(etyakuti, 0x26); ++o->phase; o->timer = 0; o->vy = 0; en_hold(o, 15); }
            } else { en_hold(o, 15); if (t >= 11) burst_go7(o, BM7_WAIT); }
        } else { en_hold(o, 15); if (t >= 11) { ++o->phase; o->timer = 0; o->vy = -26 * 64; } }
        break;
    case BM7_SIDE:
        en_hold(o, t < 2 ? 0 : t < 8 ? 12 : t < 14 ? 13 : 14);
        if (t == 44 || t == 49 || t == 54) burst_make7(o, px(o->x) + 16 * w, px(o->y) - 16 + 14 * ((t - 44) / 5), 192 * w, BW7_SIDE);
        if (t >= 94) burst_go7(o, BM7_RISING);
        break;
    default:
        en_hold(o, t < 2 ? 0 : t < 8 ? 6 : t < 14 ? 7 : 8 + ((t - 14) / 10 & 1));
        if (t >= 33) o->timer = 13;
        if (room_time7() % 50 == 0) {
            burst_make7(o, player_x(), px(o->y) + 16, 0, BW7_SEED);
            if (++o->aux >= 4) { en_face_player(o); burst_go7(o, BM7_WRAPS); }
        }
    }
}
static void ai_burst7(Obj *o)
{
    box(o, 1, 4, 16, 32);
    if (en_boss_hits(o) == 2) return;
    burst_man7(o);
    const int hurt = R(0x0640);
    o->flash = 0; o->hidden = 0;
    if (hurt) { const int f = (60 - hurt) / 3 % 3; if (f == 1) en_hold(o, 23); else if (f == 2) o->hidden = 1; }
}

static int rnd7_close(const Obj *o, int w, int h) { return pl_alive() && R(O_TYPE) != 3 && touches_player(o, w, h); }
/* it bursts: the picture, and what was in it stays */
static void wrap_pop7(Obj *o, int bomb, int sound)
{
    if (sound) SFX7(bubble, 0x3B);
    if (bomb) { child(o, px(o->x), px(o->y), 0, BW7_POP); o->phase = BW7_BOMB; } else o->phase = BW7_POP;
    o->timer = 0; o->vx = o->vy = 0; o->fate = 0; o->flash = 0; o->hidden = 0; harmless(o);
}
static void ai_bwrap7(Obj *o)
{
    uint8_t *m = sram();
    if (!master_alive(T_BURST7)) { if (o->phase == BW7_BIG) m[BU7_SEAT] = 0; o->fate = 2; o->hidden = 1; return; }
    if (child7(o)) return;
    o->right = 0; o->fate = 0;
    const int t = ++o->timer;
    switch (o->phase) {
    case BW7_FLY: case BW7_RISE: {
        static const uint8_t pic[4] = {0, 1, 0, 2};
        int who = 0;
        o->flash = 0; box(o, 0xA, 0, 16, 16);            /* (shots only) */
        if (t == 1 && o->phase == BW7_FLY && o->hp > 28) o->hp = 28;
        if (en_take_hits(o) == 2) { wrap_pop7(o, 1, 1); return; }
        en_hold(o, pic[R(0xF3) / 10 & 3]);
        MM6_EACH_PLAYER if (!who && !m[BU7_SEAT] && rnd7_close(o, 16, 16)) {
            who = mm6_coop_seat() + 1;
            o->x = en_get_x(0); o->y = en_get_y(0) + 256;
        }
        if (who) {
            m[BU7_SEAT] = (uint8_t)who; m[BU7_TAPS] = 0;
            o->phase = BW7_BIG; o->timer = 0; o->vx = o->vx > 0 ? 51 : -51; o->vy = 0; o->hp = 8; o->aux = 0xFF; en_hold(o, 11); harmless(o);
            return;
        }
        o->x += o->vx;
        if (o->phase == BW7_FLY) {                        /* (aux: its line; a wave is 144 frames, up first) */
            const int a = t % 144, down = a > 72;
            o->y = o->aux * 256 - 16 * sin256(a * 65536 / 144);
            if (t >= 144) o->timer = 0;
            if (solid7(o, -9, -8) || solid7(o, 7, -8) || (down && (o->vx > 0 ? px(o->x) >= player_x() : px(o->x) <= player_x()))) { o->phase = BW7_RISE; o->vy = 0; }
        } else {
            o->y += o->vy; if (o->vy > -512) o->vy -= 32;
            if (solid7(o, -1, -8)) wrap_pop7(o, 1, 1);
        }
        break;
    }
    case BW7_BIG: {                                       /* (hold7 keeps him in it) */
        const int was = o->hp;
        int free_ = 0, there = 0;
        box(o, 0xA, 0, 48, 48); o->flash = 0; en_hold(o, 11);
        MM6_EACH_PLAYER if (mm6_coop_seat() + 1 == m[BU7_SEAT]) {
            there = pl_alive();
            for (int b = mm6_coop_held() & ~o->aux & 0x8F; b; b &= b - 1) ++m[BU7_TAPS];
            o->aux = mm6_coop_held() & 0xFF;
        }
        for (int i = 1; i <= 3; ++i) {                   /* (his buster's shots start at its rim, and only leave it: MM6 finds them there one time in two) */
            if (R(O_TYPE + i) < 0x09 || R(O_TYPE + i) > 0x0F || !R(O_CLASS + i) || abs(px(en_get_x(i)) - px(o->x)) > 30 || abs(px(en_get_y(i)) - px(o->y)) > 24) continue;
            o->hp -= (R(O_CLASS + i) & 15) >= 3 ? 3 : 1;
            W(O_TYPE + i, 0); W(O_INDEX + i, 0xFF); W(O_HP + i, 0xFF); W(O_INBOX + o->slot, 0); SFX7(athit, 0x35);
        }
        if (en_take_hits(o) == 2 || o->hp <= 0) free_ = 1;
        else { while (m[BU7_TAPS] >= 2) { m[BU7_TAPS] -= 2; --o->hp; } free_ = o->hp <= 0; }
        if (en_trace() && was != o->hp) fprintf(stderr, "[burst7] big bubble %d\n", o->hp);
        if (!solid7(o, o->vx > 0 ? 17 : -18, 0)) o->x += o->vx;
        o->y += o->vy; if (o->vy > -512) o->vy -= 16;
        if (there && !free_ && solid7(o, 0, -16))        /* at the ceiling: up into what is there */
            MM6_EACH_PLAYER if (mm6_coop_seat() + 1 == m[BU7_SEAT]) { W(0x94, 7); W(O_VX, 0xFD); W(O_VXSUB, 0x0B); }
        if (free_ || !there || solid7(o, 0, -16)) { m[BU7_SEAT] = 0; wrap_pop7(o, 1, 1); }
        break;
    }
    case BW7_BOMB:
        harmless(o); o->hp = 1;
        en_hold(o, t > 60 && (t - 61) / 5 % 2 ? 4 : 3);
        if (!solid7(o, 0, 3)) {
            o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
            for (int i = 0; i < 16 && solid7(o, 0, 2); ++i) o->y -= 256;
        } else o->vy = 0;
        if (t >= 120) blast7(o, 3);
        break;
    case BW7_SIDE:                                        /* (pushed7: whom it touches) */
        box(o, 0xA, 0, 16, 16); o->flash = 0;
        if (t == 1) o->hp = 2;
        if (en_take_hits(o) == 2) { wrap_pop7(o, 0, 1); return; }
        en_hold(o, 5 + ((t - 1) / 10 & 1)); if (t >= 20) o->timer = 0;
        if (o->hp > 2) o->hp = 2;
        o->x += o->vx;
        if (solid7(o, 0, 0)) wrap_pop7(o, 0, 0);
        break;
    case BW7_SEED: harmless(o); en_hold(o, 7); if (t >= 30) { o->phase = BW7_UP; o->timer = 0; } break;
    case BW7_UP: {
        const int32_t x0 = o->x, y0 = o->y;
        const int on = en_oneway(o);
        o->hitbox = (uint8_t)en_hitbox(16, 12); W(O_INBOX + o->slot, 0);
        en_hold(o, on ? 9 : 8);
        o->y -= 384; en_carry(o, on, x0, y0);
        if (solid7(o, 0, -15)) { o->phase = BW7_TOP; o->timer = 0; harmless(o); }
        break;
    }
    case BW7_TOP: harmless(o); en_hold(o, 10); if (t >= 6) wrap_pop7(o, 0, 1); break;
    default: harmless(o); en_hold(o, 13); if (t > 4) { o->fate = 2; o->hidden = 1; }
    }
}
/* His entrance ($46586F), before MM6's falling: he comes up through the floor in a bubble, 1 px a frame and swaying, to the spikes; there it
 * bursts. 1: not there yet, his picture in *pic (-1 none). BU7_IN: the frames, 255 done. */
enum { UP7 = 192, TOP7 = 480 - 448 + 16 + 28 };
static int burst_intro7(int k, int *pic)
{
    uint8_t *t = sram() + BU7_IN;
    if (*t == 255) return 0;
    if (!*t) W(O_XSUB + 8, 0);
    if (++*t > UP7) {
        SFX7(bubble, 0x3B); *t = 255; sram()[BU7_DOWN] = 0; W(O_Y + 8, TOP7);
        return 0;
    }
    const int y = TOP7 + UP7 - *t, x = (R(O_X + 8) << 8 | R(O_XSUB + 8)) + (*t / 30 % 2 ? 64 : -64);
    *pic = y > 252 ? -1 : 18 + *t / 10 % 3;
    W(O_X + 8, (uint8_t)(x >> 8)); W(O_XSUB + 8, (uint8_t)x); W(O_Y + 8, y > 252 ? 252 : y);
    return 1;
}
/* The fall is MM6's (31:98CA-992B: it draws once a frame, $11 bit 0 = landed), but without its lightning ($DC the thunder, $0370 the white
 * backdrop), and with his landing's sound. The bubble's burst: over him for the first 8 frames. */
static void burst_draw7(int s)
{
    if (s != BURST7 || R(O_TYPE + 8) != 0x93 || sram()[BU7_IN] != 255) return;
    if (!sram()[BU7_DOWN]) {
        if (R(0xDC) == 0x61) { W(0xDC, 0xFF); W(0x0370, 0x0F); }
        if ((R(0x11) & 1) && R(O_Y + 8) > TOP7 + 40) { sram()[BU7_DOWN] = 1; SFX7(etyakuti, 0x26); }
    }
    if (R(O_Y + 8) < TOP7 || R(O_Y + 8) > TOP7 + 9) return;
    for (int i = 0; i < s_st[s].def.nkinds; ++i) {
        const Mm2Kind *kd = &s_kind[s_st[s].kind[i] - MM6_EN9X_KBASE];
        if (kd->type != T_BWRAP7) continue;
        const Mm2Frame *fr = &s_frame[kd->frame - MM6_EN9X_FBASE + run7(T_BWRAP7, "burstman") + 1];
        for (unsigned q = 0; q < fr->n && R(0x8C) < 0xFC; ++q) {
            const Mm2Spr *p = &s_spr[fr->spr - MM6_EN9X_SBASE + q];
            const int o = R(0x8C);
            W(0x0200 + o, (uint8_t)(R(O_Y + 8) + p->y)); W(0x0201 + o, p->chr); W(0x0202 + o, p->attr); W(0x0203 + o, (uint8_t)(R(O_X + 8) + p->x));
            W(0x8C, o + 4);
        }
    }
}
/* A player's frame in his room, after MM6 has moved him: held in the big bubble; or shoved by a side bubble or a bumper */
static void burst_room7_1(int k, int s)
{
    uint8_t *m = sram();
    const M4Layout *L = mm6x9_layout(s);
    int push = (int8_t)m[SW7_PUSH];
    if (s != BURST7 || !L || R(O_XPAGE) != L->pages - 1 || R(0x58) || !pl_alive() || R(O_TYPE) == 3 || R(O_YPAGE)) { m[SW7_PUSH] = 0; return; }
    if (m[BU7_SEAT] == mm6_coop_seat() + 1) {
        for (int i = 9; i <= LAST_SLOT; ++i) {
            if (en_slot_kind(i) != T_BWRAP7 || R(O_PHASE + i) != BW7_BIG) continue;
            W(O_XPAGE, R(O_XPAGE + i)); W(O_X, R(O_X + i)); W(O_XSUB, R(O_XSUB + i)); W(O_Y, R(O_Y + i) - 5); W(O_YSUB, 0);
            W(O_VX, 0); W(O_VXSUB, 0);
        }
        m[SW7_PUSH] = 0;
        return;
    }
    const int x = R(O_X), row = (R(O_Y) - 3) >> 4, wall_ = row < 3 ? 0 : x <= 25 && row <= 7 ? 1 : x >= 232 && row <= 11 ? -1 : 0;
    for (int i = 9; i <= LAST_SLOT; ++i)
        if (en_slot_kind(i) == T_BWRAP7 && R(O_PHASE + i) == BW7_SIDE && abs(x - R(O_X + i)) < 16 && abs(R(O_Y) - R(O_Y + i)) < 8 + HEAD) push = x > R(O_X + i) ? 36 : -36;
    if (wall_) {
        push = 40 * wall_;
        if (R(0x94) == 7 && mm6_coop_held() & 0x80) { W(O_VX, 0xFA); W(O_VXSUB, 0x0B); }   /* (6 px up; the digit: swim7_1) */
    }
    if (push) { en_push_player(k, push * 32); push -= push > 0 ? 1 : -1; }
    m[SW7_PUSH] = (uint8_t)push;
}

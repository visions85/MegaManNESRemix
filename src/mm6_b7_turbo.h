/* [MM7] Turbo Man (TTurboMan $4A7444; mm6_e7_turbo.h's E7_CODE_OWN takes this in). 28 bars, 4 by touch. He is in slot 8 (phase = state << 4 | step), his wheel,
 * his flames and the exhaust are T_TB_BWHEEL7 in the others. One state after the other for good:
 *   1 the burning wheel: it grows round him, he jumps 88 px high and throws it at Mega Man (straight down at most), 4 px a frame; from the floor it rolls on
 *     after 20 frames, up the wall, and at the ceiling its four fires fall and burn on the floor for 100 frames
 *   2 the engine: he pulls Mega Man to him, 2 px a frame, for 60 to 180 frames; then 90 more without that
 *   3 the car: nothing hurts it; it starts after 10 to 30, or 60 to 80 frames, 6 px a frame to the other wall, brakes and turns round. After the first
 *     time 15 in 100, the second 50 in 85, the third 15 in 35, the fourth always: state 1. Whom it hits it takes along, 10 px a frame, less and less;
 *     driven into the wall he loses two bars more. */
enum { TM_INIT, TM_WHEEL, TM_ENGINE, TM_CAR };
enum { BW_GROW = 1, BW_FLY, BW_WAIT, BW_ROLL, BW_CLIMB, BW_FIRE = 0x10, BW_DROP = 0x20, BW_BURN, BW_GAS };   /* the wheel; one of its eight fires; the flames; the exhaust */
static const uint8_t k_tm_cell7[19] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 11, 12, 0, 0, 13, 14, 15};   /* (turboman.bmp's cells that have something) */
static void tm_show7(Obj *o, int cell) { en_hold(o, k_tm_cell7[cell]); }
static void tm_go7(Obj *o, int state) { o->phase = state << 4; o->timer = 0; o->vx = o->vy = 0; if (state == TM_WHEEL) o->aux = 0; if (en_trace()) fprintf(stderr, "[turbo7] state %d\n", state); }
static void tm_step7(Obj *o) { ++o->phase; o->timer = 0; }
static int tm_list7(const uint8_t (*l)[2], int t) { while (l[1][1] && t >= l[0][1]) { t -= l[0][1]; ++l; } return l[0][0]; }   /* cells and their ticks; the last one stays */
static void tm_gas7(const Obj *o)                        /* ($4A7F4C) */
{
    const int w = o->right ? 1 : -1, x = px(o->x), y = px(o->y);
    if (o->phase >> 4 == TM_CAR) { (void)child_as(o, T_TB_BWHEEL7, x - 16 * w, y + 8, o->right, BW_GAS); return; }
    (void)child_as(o, T_TB_BWHEEL7, x + (o->right ? -4 : 6), y - 17, o->right, BW_GAS);
    (void)child_as(o, T_TB_BWHEEL7, x + (o->right ? 1 : -1), y - 18, o->right, BW_GAS);
}
static int tm_wheel7(void) { for (int i = 9; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_TB_BWHEEL7 && R(O_PHASE + i) >= BW_GROW && R(O_PHASE + i) <= BW_CLIMB) return i; return -1; }
static void ai_tb_bwheel7(Obj *o)
{
    const int f1 = run7(T_TB_BWHEEL7, "turbo_bw1"), w = o->right ? 1 : -1, t = o->timer;
    if (o->phase == FIRE7) { fire_player7(o, run7(T_TB_BWHEEL7, "rockman_fire"), master_alive(T_TB_TURBO7)); return; }
    if (R(O_TYPE + 8) != 0x93 && !master_alive(T_TB_TURBO7)) { o->fate = 2; o->hidden = 1; return; }
    W(O_INBOX + o->slot, 0);
    if (o->phase == BW_GAS) {                            /* TTurboGas ($4A8120) */
        harmless(o); en_hold(o, run7(T_TB_BWHEEL7, "exgus") + t / 4); o->x -= 256 * w; o->y -= 26;
        if (++o->timer >= 16) { o->fate = 2; o->hidden = t >= 16; }
        return;
    }
    if (o->phase == BW_DROP || o->phase == BW_BURN) {    /* TTurboFlame ($4A8918). aux: the floor */
        static const uint8_t mid[3] = {4, 9, 14};        /* the middle of its box over the floor */
        const int tall = o->phase == BW_DROP || t >= 90 ? 0 : t < 10 || t >= 70 ? 1 : 2, f3 = run7(T_TB_BWHEEL7, "turbo_bw3");
        o->right = 0;
        en_hold(o, f3 + 2 * tall + R(0xF3) / 5 % 2);
        shot_box(o, 2, 8, 10 + 10 * tall);
        if (o->phase == BW_BURN) { o->y = (o->aux - mid[tall]) * 256; if (++o->timer >= 100) { o->fate = 2; o->hidden = 1; } return; }
        o->x += o->vx; o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (solid7(o, 0, 4)) { o->phase = BW_BURN; o->timer = 0; o->aux = (px(o->y) + 4) & ~15; }
        return;
    }
    if (o->phase == BW_FIRE) {                           /* aux: 0-3 a big fire, 4-7 a small one, on the ring round the wheel's middle ($4A854C) */
        const int up = tm_wheel7(), small = o->aux >> 2;
        harmless(o); o->right = 0;
        if (up < 0) { o->fate = 2; o->hidden = 1; return; }
        const int a = R(O_AUX + up), r = R(O_PHASE + up) == BW_GROW ? R(O_TIMER + up) * 8 * 256 / 15 : 16 * 256;
        const uint32_t turn = (uint32_t)((small ? a * 1024 : a * 2048) + (o->aux & 3) * 16384) & 0xFFFF;
        o->x = en_get_x(up) + r / 256 * sin256((int)((turn + 16384) & 0xFFFF)); o->y = en_get_y(up) + r / 256 * sin256((int)turn) - (small ? 8 * 256 : 0);
        en_hold(o, (small ? run7(T_TB_BWHEEL7, "turbo_bw2") : f1) + R(0xF3) / 5 % 2);
        return;
    }
    o->hidden = 1; en_hold(o, f1);
    (void)fire_on7(o, 2, 40, 40);
    o->aux = (o->aux + w) & 63;
    switch (o->phase) {
    case BW_GROW:                                        /* round him, until he throws it */
        o->x = en_get_x(8) + 3 * 256 * w; o->y = en_get_y(8) - 5 * 256;
        if (o->timer < 30) ++o->timer;
        return;
    case BW_FLY:
        en_move_free(o);
        if (solid7(o, 0, 19)) { tb_snap7(o, 19); o->phase = BW_WAIT; o->timer = 0; }
        else if (solid7(o, -24, 0) || solid7(o, 23, 0)) o->phase = BW_CLIMB;
        return;
    case BW_WAIT: if (++o->timer > 20) o->phase = BW_ROLL; return;
    case BW_ROLL: o->x += 4 * 256 * w; if (solid7(o, -24, 0) || solid7(o, 23, 0)) o->phase = BW_CLIMB; return;
    default:
        o->y -= 4 * 256;
        if (px(o->y) > 40 && !solid7(o, 0, -24)) return;
        int v = player_x() - px(o->x);                   /* (from the wall, 85 at most: 36ths of a pixel) */
        if (o->right ? v > 0 : v < 0) v = 0;
        if (v > 85) v = 85; else if (v < -85) v = -85;
        for (int i = 0; i < 4; ++i) {
            const int a = o->aux * 2048 + i * 16384;
            const int s = child(o, px(o->x) + 4 + (16 * sin256((a + 16384) & 0xFFFF) >> 8), px(o->y) + 3 + (16 * sin256(a & 0xFFFF) >> 8), 0, BW_DROP);
            if (s >= 0) en_set_speed(s, v * 256 / 36, 0);
        }
        o->fate = 2;
    }
}
static void tm_man7(Obj *o)
{
    static const uint8_t wind[][2] = {{2, 15}, {3, 2}, {4, 2}, {5, 10}, {6, 2}, {7, 65}, {0, 0}}, land[][2] = {{12, 5}, {13, 5}, {12, 1}, {0, 0}},
                         open[][2] = {{2, 15}, {3, 2}, {4, 2}, {5, 10}, {12, 1}, {0, 0}}, fold[][2] = {{3, 5}, {16, 5}, {17, 5}, {16, 1}, {0, 0}},
                         halt[][2] = {{18, 5}, {12, 5}, {13, 1}, {0, 0}};
    uint8_t *m = ram7();
    const int t = o->timer++, w = o->right ? 1 : -1;
    m[TB_CAR] = 0;
    switch (o->phase) {
    case TM_WHEEL << 4: {
        tm_show7(o, t < 91 ? tm_list7(wind, t) : 5);
        if (t == 32) {
            const int s = child_as(o, T_TB_BWHEEL7, px(o->x) + 3 * w, px(o->y) - 5, o->right, BW_GROW);
            if (s >= 0) { W(O_TIMER + s, 0); W(O_AUX + s, 0); }
            for (int i = 0; s >= 0 && i < 8; ++i) { const int c = child_as(o, T_TB_BWHEEL7, px(o->x), px(o->y), 0, BW_FIRE); if (c >= 0) W(O_AUX + c, i); }
            SFX7(bwheel, 0x31);
        }
        if (t >= 95) { tm_step7(o); o->vy = -26 * 64; }
        break;
    }
    case TM_WHEEL << 4 | 1:                              /* up, to where he stops */
        tm_show7(o, 8);
        o->y += o->vy; o->vy += 64;
        if (o->vy >= 0) { tm_step7(o); o->vy = 0; }
        break;
    case TM_WHEEL << 4 | 2:
        tm_show7(o, t < 5 ? 9 : 10);
        if (t == 6) {                                    /* ($4A86F4) */
            const int s = tm_wheel7();
            int x, y;
            en_player_pos(&x, &y);
            if (s >= 0) {
                int dx = x - px(en_get_x(s)), dy = y - px(en_get_y(s));
                if (o->right ? dx <= 0 : dx >= 0 || dy < 0) { dx = 0; dy = 1; }
                const int len = (int)isqrt((uint32_t)(dx * dx + dy * dy) << 8);
                en_set_speed(s, dx * 1024 * 16 / (len ? len : 1), dy * 1024 * 16 / (len ? len : 1));
                W(O_PHASE + s, BW_FLY);
            }
        }
        if (t >= 34) { tm_step7(o); o->vy = 0; }
        break;
    case TM_WHEEL << 4 | 3:
        tm_show7(o, 8);
        o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (solid7(o, 0, 15)) { tb_snap7(o, 15); o->vy = 0; SFX7(etyakuti, 0x26); tm_step7(o); }
        break;
    case TM_WHEEL << 4 | 4: tm_show7(o, tm_list7(land, t)); if (t >= 40) tm_go7(o, TM_ENGINE); break;
    case TM_ENGINE << 4: tm_show7(o, tm_list7(open, t)); if (t >= 88) tm_step7(o); break;
    case TM_ENGINE << 4 | 1:                             /* (tm_room7 pulls) */
        tm_show7(o, 12 + (t >> 1 & 1));
        if (t % 8 == 0) tm_gas7(o);
        if ((t >= 59 && rnd(o) % 120 == 0) || t >= 179) tm_step7(o);
        break;
    case TM_ENGINE << 4 | 2: tm_show7(o, 12 + t / 7 % 2); if (t >= 89) tm_go7(o, TM_CAR); break;
    case TM_CAR << 4: tm_show7(o, tm_list7(fold, t)); if (t >= 29) { tm_step7(o); o->vx = 0; SFX7(turbocharge, 0x3B); } break;
    case TM_CAR << 4 | 1: case TM_CAR << 4 | 2: {        /* vx: its speed, half px */
        const int stop = o->phase & 2;
        tm_show7(o, stop ? tm_list7(halt, t) : 17 - (t >> 1 & 1));
        if (R(0xF3) % 8 == 0) tm_gas7(o);
        if (!stop) {
            const int n = t + 1;
            if (n >= 100) o->timer = 100;
            if ((((n >= 10 && n < 30) || (n >= 60 && n < 80)) && rnd(o) % 20 == 0) || n == 80) o->timer = 90;
            if (o->timer == 90) { mm6_music7_sfx_stop(SE7_turbocharge); SFX7(turborun, 0x3B); }
            if (o->timer == 95) o->vx = 12;
        }
        if (!stop && o->vx == 12) m[TB_CAR] = 1 + o->right;
        o->x += o->vx * 128 * w;
        if (o->right ? solid7(o, 27, -8) : solid7(o, -28, -8)) o->x = (o->right ? ((px(o->x) + 27) & ~15) - 27 : ((px(o->x) - 28) & ~15) + 43) * 256;
        if (o->vx == 12) { if (o->right ? solid7(o, 57, -8) : solid7(o, -58, -8)) { o->vx = 11; o->phase = TM_CAR << 4 | 2; o->timer = 0; } }
        else if (stop && o->vx > 0) --o->vx;
        if (stop && t >= 19) { tm_step7(o); o->vx = 0; }
        break;
    }
    case TM_CAR << 4 | 3: {
        static const uint8_t odds[4][2] = {{100, 15}, {85, 50}, {35, 15}, {1, 1}};
        tm_show7(o, 0);
        if (t == 9) { o->right = !o->right; o->x += (o->right ? -4 : 4) * 256; }
        if (t < 19) break;
        const int n = o->aux < 4 ? o->aux : 3;
        if (rnd(o) % odds[n][0] < odds[n][1]) tm_go7(o, TM_WHEEL); else { o->aux = n + 1; o->phase = TM_CAR << 4; o->timer = 0; }
        break;
    }
    default: tm_go7(o, TM_WHEEL);
    }
}
static void ai_tb_turbo7(Obj *o)
{
    if (!o->phase) { settle7(o, 15); o->right = 0; }
    const int car = o->phase == (TM_CAR << 4 | 1) || (o->phase == TM_CAR << 4 && o->timer > 1) || (o->phase == (TM_CAR << 4 | 2) && o->timer <= 6);   /* (shots bounce off the car: $4A7DC8) */
    box(o, car ? 6 : 1, 4, car ? 38 : 32, car ? 12 : 32);
    if (en_boss_hits(o) == 2) { mm6_music7_sfx_stop(SE7_turbocharge); ram7()[TB_CAR] = 0; return; }
    tm_man7(o);
    const int hurt = R(0x0640);
    o->flash = 0; o->hidden = 0;
    if (hurt) { const int f = (60 - hurt) / 3 % 3; if (f == 1) en_hold(o, run7(T_TB_TURBO7, "damage")); else if (f == 2) o->hidden = 1; }
}
/* a player moved by dx (8.8) whether he is hurt or not; 1: a wall is in the way */
static int tm_shove7(int k, int dx)
{
    const int dir = dx > 0 ? 1 : -1;
    for (int n = dx; n * dir > 0; n -= dir * 256) {
        const int32_t x = en_get_x(0) + n;
        int wall_ = 0;
        for (int dy = -8; dy <= 8; dy += 8) wall_ |= en_solid(en_tile(k, px(x) + 8 * dir, R(O_Y) + dy));
        if (wall_) continue;
        W(O_XPAGE, (uint8_t)(x >> 16)); W(O_X, (uint8_t)(x >> 8)); W(O_XSUB, (uint8_t)x);
        return n != dx;
    }
    return 1;
}
/* A player's frame in his room: pulled by the engine ($4A7882), taken along by the car ($4A8010, $4A794E) */
static void tm_room7(int k, int s)
{
    uint8_t *m = ram7();
    int v = (int8_t)m[TB_TAKEN];
    const int safe = m[TB_SAFE];
    m[TB_SAFE] = R(0xA2) != 0;
    if (!last7(s) || R(0x58) || !pl_alive() || R(O_TYPE) == 3 || en_slot_kind(8) != T_TB_TURBO7) { m[TB_TAKEN] = 0; return; }
    const int d = R(O_X) - R(O_X + 8);
    if (R(O_PHASE + 8) == (TM_ENGINE << 4 | 1) && !R(0xA2) && d) en_push_player(k, d > 0 ? -512 : 512);
    if (!v && !safe && m[TB_CAR] && abs(d) < 19 + 8 && abs(R(O_Y) - R(O_Y + 8)) < 6 + HEAD && (m[TB_CAR] == 2 ? d > 0 : d < 0)) v = m[TB_CAR] == 2 ? 40 : -40;
    if (v) {
        if (tm_shove7(k, v * 64)) {
            const int hp = R(O_HP);
            v = 0;
            W(O_HP, hp & 0x80 ? hp : hp >= 2 ? hp - 2 : 0x80);
            SFX7(damage, 0x2A);
        } else v -= v > 0 ? 1 : -1;
    }
    m[TB_TAKEN] = (uint8_t)v;
}
/* MM6's fall ($9F state of 31:98CA) without its lightning, with his landing's sound; then his engine runs, the exhaust with it ($4A757B) */
static void turbo_draw7(int k, int s)
{
    (void)k; (void)s;
    uint8_t *m = ram7();
    if (R(O_TYPE + 8) != 0x93) return;
    if (R(0xDC) == 0x61) { W(0xDC, 0xFF); W(0x0370, 0x0F); }
    if (!(R(0x11) & 1)) return;
    if (!m[TB_LANDED]) SFX7(etyakuti, 0x26);
    if (m[TB_LANDED] < 255) ++m[TB_LANDED];
}
static void tm_enter7(int k)                             /* once a frame */
{
    const int t = ram7()[TB_LANDED], x = R(O_XPAGE + 8) << 8 | R(O_X + 8);
    if (R(O_TYPE + 8) != 0x93 || t < 40 || t > 110 || t % 8) return;
    for (int i = 0; i < 2; ++i) { const int s = en_spawn(k, T_TB_BWHEEL7, x + (i ? -1 : 6), R(O_Y + 8) - 17 - i, 0); if (s >= 0) { W(O_PHASE + s, BW_GAS); W(O_TIMER + s, 0); } }
}

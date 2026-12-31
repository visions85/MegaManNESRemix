/* [MM7] The Wily Capsule of Wily 4 (TWCapsule $4C0A70), its shots (TWAttack $4C2A0C, TWThunder $4C2C84, TWThunderBall $4C2F7C, TWThunderWave $4C31A4) and what
 * comes after it (its states 4 to 6, TWilyJunk1-3, TWilyGospel); read by mm6_e7_wily4.h after mm6_b7_machine.h, whose room and drawing it uses.
 * It comes down on wires' ends; then: gone for 3 seconds; there at one of eight places for 2, four balls out of it, which stop and aim twice; struck in that time
 * it charges itself with a lightning and drops a ball that runs along the floor both ways. In the background: capsule, lightning, ball and waves (hidden objects
 * hurt for them); the four balls are sprites. A ball burns (red: held, a bar each 36 frames), freezes (blue: Freeze Man's ice) or just hurts (yellow). */
enum { CPS_INIT, CPS_COME, CPS_AWAY, CPS_HERE, CPS_STRUCK, CPS_DOWN, CPS_OUT, CPS_BEG, CPS_BASS, CPS_LEAVE };
enum { SH_BALL, SH_FALL, SH_WAVE, SH_FIRE, SH_BOOM };
enum { WL_WILY, WL_GIRDER, WL_BIT, WL_TREBLE, WL_BASS };
enum { WL_JUNK3 = 0, WL_DOG = 5, WL_FORTE = 12 };        /* their first pictures (E7_PICS; Wily and the girders: wc_put7) */
enum { W4_LOW = 64 };                                    /* 1/64 px */
static int wc_phase7(void) { return ram7()[W4_WHO] == W4_CAPSULE && en_slot_kind(8) == T_W4_CAPS7 ? R(O_PHASE + 8) : -1; }
static void wc_step7(int step) { ram7()[W4_STEP] = (uint8_t)step; ram7()[W4_TICK] = 0; }
/* its pictures' steps: cell (below 0: on to that step, a loop more), frames (0: it stays) */
static const struct { int8_t cell, t; } k_wc7[25] = {{0, 0}, {1, 7}, {2, 7}, {3, 0}, {0, 0}, {12, 5}, {13, 5}, {14, 5}, {15, 10}, {0, 0}, {0, 0}, {0, 0},
    {15, 5}, {14, 5}, {13, 5}, {12, 5}, {-4, 0}, {0, 0}, {0, 0}, {0, 0}, {4, 5}, {5, 5}, {6, 2}, {7, 2}, {-23, 0}};
static void wc_anim7(void)
{
    uint8_t *m = ram7();
    int s = m[W4_STEP];
    if (s > 24) s = m[W4_STEP] = 3;
    if (!k_wc7[s].t || ++m[W4_TICK] < k_wc7[s].t) return;
    m[W4_TICK] = 0; ++s;
    if (k_wc7[s].cell < 0) { if (m[W4_LOOPS] < 255) ++m[W4_LOOPS]; s = -k_wc7[s].cell - 1; }
    m[W4_STEP] = (uint8_t)s;
}
static void wc_letters7(void);
static int wc_put7(int *white)
{
    const uint8_t *m = ram7();
    const int p = wc_phase7(), x = w4_int7(W4_X), y0 = w4_int7(W4_Y), f = R(0xF3) % 10, cell = k_wc7[m[W4_STEP] % 25].cell;
    int any = 0;
    if (p >= CPS_COME && p <= CPS_DOWN && y0 > -64) {
        const int blown = p == CPS_DOWN && w4_get7(W4_T) >= 120, y = y0 + (p == CPS_DOWN && !blown ? (f < 5 ? f : 10 - f) - 2 : 0);
        const int out = blown ? w4_get7(W4_T) % 3 == 0 : R(0x0640) % 3 == 1;   /* struck: one frame of three it is not there, but he is */
        if (!out) w4_put7("wcapsule", x, y, cell % 4 * 80, cell / 4 * 64, 80, 64, 0);
        w4_put7("wcockpit", x + 24, y, R(0xF3) / 10 % 2 * 32, 0, 32, 32, 0);
        *white = m[W4_WHITE] % 5 > 2;
        any = 1;
    }
    if (m[W4_BOLT]) {
        const int by = w4_get7(W4_BOLTY), h = 64 - (m[W4_BOLT] & 0xF0), c = (m[W4_BOLT] & 15) / 2 % 3;
        w4_put7("wthunder_a", x - 10, by, c * 32, 0, 32, h, 0);
        w4_put7("wthunder_a", x + 60, by, c * 32, 0, 32, h, 0);
        any = 1;
    }
    for (int i = 9; i <= LAST_SLOT; ++i) {
        const int ph = R(O_PHASE + i);
        if (!R(O_TYPE + i) || en_slot_kind(i) != T_W4_SHOT7 || (ph != SH_FALL && ph != SH_WAVE)) continue;
        const int c = (ph == SH_WAVE ? 3 : 0) + R(O_TIMER + i) / 2 % 3;
        w4_put7("wthunder_b", px(en_get_x(i)) - W4_PAGE * 256 - 16, px(en_get_y(i)) - 16, c % 3 * 32, c / 3 * 32, 32, 32, 0);
        any = 1;
    }
    for (int i = 9; p >= CPS_OUT && i <= LAST_SLOT; ++i) {   /* Wily in his own colours and the girders on him; as sprites they would leave no room for the others */
        const int ph = R(O_PHASE + i), kind = R(O_AUX + i) & 7, c = m[W4_FACE] & 15;
        if (!R(O_TYPE + i) || en_slot_kind(i) != T_W4_WILY7) continue;
        if (ph == WL_WILY && p <= CPS_BEG) w4_put7("wily", x, y0, c % 4 * 64, c / 4 * 32, 64, 32, m[W4_LEFT]);
        else if (ph == WL_GIRDER) w4_put7(kind == 3 ? "wily_junk2" : "wily_junk1", px(en_get_x(i)) - W4_PAGE * 256 - (kind == 3 ? 32 : 16), px(en_get_y(i)) - 16, kind == 3 ? 0 : kind * 32, 0, kind == 3 ? 64 : 32, 32, 0);
        any = 1;
    }
    if (m[W4_WORDS]) { wc_letters7(); any = 1; }
    return any;
}

/* ---- its shots ---- */
static int w4_burning7(int seat)                         /* that player (-1: anyone) is */
{
    for (int i = 9; i <= LAST_SLOT; ++i) if (R(O_TYPE + i) && en_slot_kind(i) == T_W4_SHOT7 && R(O_PHASE + i) == SH_FIRE && (seat < 0 || R(O_AUX + i) == seat)) return 1;
    return 0;
}
static void w4_hurts7(int n) { const int e = R(O_HP) & 0x7F; W(O_HP, e >= n ? e - n : 0x80); }   /* (0 is his last bar; MM6 runs his death) */
/* a ball that burns or freezes has met one: 1 */
static int w4_seized7(Obj *o, int fire)
{
    int got = 0;
    MM6_EACH_PLAYER if (!got && fz_alive7() && R(O_TYPE) != 3 && !R(0xA2) && !R(0x58) && touches_player(o, 16, 16) && !fm_frozen7(mm6_coop_seat()) && !w4_burning7(mm6_coop_seat())) {
        const int s = child_as(o, fire ? T_W4_SHOT7 : T_FZSHOT7, px(en_get_x(0)), px(en_get_y(0)), (R(O_FLAGS) & 0x40) != 0, fire ? SH_FIRE : FS7_HELD);
        got = 1;
        w4_hurts7(2); w4_calm7();
        if (s >= 0) { W(O_AUX + s, mm6_coop_seat()); W(O_TIMER + s, 180); }
        if (fire) SFX7(damage, 0x33); else SFX7(icemake, 0x3B);
        W4TRACE("player %d %s, energy %d\n", mm6_coop_seat() + 1, fire ? "burns" : "frozen", R(O_HP));
    }
    return got;
}
/* A player on fire ($48EA86): he cannot move, each press takes 5 frames off the 180; a bar at once and each 36th frame. His picture is the demake's for Mega Man
 * alone, else his own in its colours (as with the ice: fm_player7) */
static void w4_fire7(Obj *o)
{
    static const uint8_t hot[3] = {0x0F, 0x27, 0x16};
    int left = o->timer;
    const int own = !fm_plain7();
    harmless(o); en_hold(o, 9 + left % 18 / 6); o->hidden = own;
    MM6_EACH_PLAYER if (mm6_coop_seat() == o->aux) {
        const int pad = mm6_coop_held() & 0xCF;
        const int there = fz_alive7() && R(O_TYPE) != 3 && wc_phase7() >= CPS_COME && wc_phase7() <= CPS_STRUCK;
        if (left == 180) o->hp = pad;
        if (there && left % 36 == 0) w4_hurts7(1);
        for (int b = pad & ~o->hp; b; b &= b - 1) left -= left % 36 && left % 36 <= 5 ? left % 36 - (left > 5) : 5;   /* (no step over a bar's frame) */
        o->hp = pad; --left;
        if (!there) left = 0;
        held_input(left <= 0);
        W(0xA2, left > 0 ? 0x20 : there ? 0x38 : 0);     /* (nothing else hurts him, and 90 frames after) */
        if (own) {
            const int is = R(0x0371) == hot[0] && R(0x0372) == hot[1] && R(0x0373) == hot[2];
            if (!is && left > 0) { o->vx = R(0x0371) | R(0x0372) << 8; o->vy = R(0x0373); }
            const uint8_t his[3] = {(uint8_t)(o->vx & 63), (uint8_t)(o->vx >> 8 & 63), (uint8_t)(o->vy & 63)};
            if (is != (left > 0)) { for (int i = 0; i < 3; ++i) W(0x0371 + i, left > 0 ? hot[i] : his[i]); W(0x46, 1); }
        }
        o->x = en_get_x(0); o->y = en_get_y(0);
    }
    if (left > 0) { o->timer = left; return; }
    W4TRACE("player %d free\n", o->aux + 1);
    o->fate = 2; o->hidden = 1;
}
/* A ball: 18 frames out of the capsule (aux & 3: right up, left up, left down, right down), 18 still, 18 at him, 18 still, and at him until it is out of the room.
 * aux: 4 it waits, 8 and 16 the stage, >> 5 its kind */
static void w4_ball7(Obj *o)
{
    const int kind = o->aux >> 5, stage = o->aux >> 3 & 3, x = px(o->x) - W4_PAGE * 256, y = px(o->y);
    const int t = ++o->timer;
    en_hold(o, kind * 3 + R(0xF3) / 5 % 3);
    if (o->aux & 4) {
        if (t == 18) {                                   /* (from its corner to his: his picture's is 19 px over MM6's place, 16 to its left) */
            int hx, hy; en_player_pos(&hx, &hy);
            const int dx = hx - W4_PAGE * 256 - x, dy = hy - 19 - (y - 16), d = (int)isqrt((uint32_t)(dx * dx + dy * dy) << 8);
            o->vx = d ? dx * 1126 * 16 / d : 0; o->vy = d ? dy * 1126 * 16 / d : 1126;
            SFX7(dwrap, 0x26); o->aux &= ~4; o->timer = 0;
        }
    } else {
        o->x += o->vx; o->y += o->vy;
        if (t == 18 && stage < 2) { o->aux = (o->aux & ~24) | (stage + 1) << 3 | 4; o->timer = 0; }
        else if (t == 18) o->timer = 17;
    }
    if (px(o->y) < 8 || px(o->y) > 232 || x < -8 || x > 264) { if (stage == 2 && !(o->aux & 4)) { o->fate = 2; o->hidden = 1; return; } }
    if (kind == 1) { shot_box(o, 4, 16, 16); MM6_EACH_PLAYER if (pl_alive() && !R(0xA2) && touches_player(o, 16, 16)) o->aux |= 4 | 24; }
    else { harmless(o); if (w4_seized7(o, kind == 0)) { o->fate = 2; o->hidden = 1; } }
}
static void ai_w4_shot7(Obj *o)
{
    if (o->phase == SH_FIRE) { w4_fire7(o); return; }
    if (o->phase == SH_BOOM) { harmless(o); o->hidden = 1; o->fate = 5; return; }
    if (wc_phase7() < CPS_COME || wc_phase7() > CPS_STRUCK) { o->fate = 2; o->hidden = 1; return; }
    if (o->phase == SH_BALL) { w4_ball7(o); return; }
    const int t = o->timer++;
    o->hidden = 1; en_hold(o, 0);
    if (o->phase == SH_FALL) {                           /* 6 px a frame, and from the floor four run on: two ways, two speeds */
        o->y += 6 * 256; if (o->timer >= 60) o->timer = 0;
        shot_box(o, 4, 24, 24);
        if (px(o->y) + 5 < W4_FLOOR) return;
        for (int i = 0; i < 4; ++i) { const int s = child(o, px(o->x), W4_FLOOR - 5, i & 1, SH_WAVE); if (s >= 0) W(O_AUX + s, i & 2 ? 8 : 4); }
        harmless(o); o->fate = 2;
        return;
    }
    shot_box(o, 4, 28, 28);
    if (t < 10) return;
    const int d = (t - 10) * 256 / (o->aux ? o->aux : 4);   /* (a quarter or an eighth px a frame faster each frame) */
    o->x += o->right ? d : -d;
    if (px(o->x) < W4_PAGE * 256 - 14 || px(o->x) > W4_PAGE * 256 + 270 || t > 200) { harmless(o); o->fate = 2; }
}

/* ---- the capsule ---- */
static void wc_go7(Obj *o, int phase)
{
    uint8_t *m = ram7();
    o->phase = phase; w4_set7(W4_T, 0); m[W4_SUB] = m[W4_LOOPS] = m[W4_TICK] = 0;
    if (phase == CPS_AWAY) wc_step7(5);
    if (phase == CPS_HERE) {
        static const uint8_t at[8][2] = {{0, 32}, {120, 32}, {128, 48}, {56, 64}, {176, 80}, {0, 88}, {168, 96}, {0, 128}};
        const int i = chance(o) >> 4 & 7;
        w4_set7(W4_X, at[i][0] * W4_LOW); w4_set7(W4_Y, (at[i][1] + 16) * W4_LOW);
        m[W4_HURT] = 0; wc_step7(12);
    }
    W4TRACE("capsule %d, %d %d\n", phase, w4_int7(W4_X), w4_int7(W4_Y));
}
static void wc_boom7(Obj *o, int x, int y) { child_as(o, T_W4_SHOT7, W4_PAGE * 256 + x, y < 8 ? 8 : y, 0, SH_BOOM); SFX7(explosion, 0x27); }
static void wc_balls7(Obj *o, int x, int y)              /* $4C26E8 */
{
    static const int8_t way[4][2] = {{1, -1}, {-1, -1}, {-1, 1}, {1, 1}};
    for (int i = 0; i < 4; ++i) {
        const int s = child_as(o, T_W4_SHOT7, W4_PAGE * 256 + x + 40, y + 24, 0, SH_BALL);
        if (s < 0) continue;
        W(O_AUX + s, i | (int)(((unsigned)chance(o) >> 3 ^ (unsigned)(i * 0x35 + s)) % 3) << 5); W(O_TIMER + s, 0);
        en_set_speed(s, way[i][0] * 796, way[i][1] * 796);   /* (4.4 px at 45 degrees) */
    }
    SFX7(dwrap, 0x26);
}
static int wc_actor7(const Obj *o, int phase, int x, int y, int right, int aux)
{
    const int s = child_as(o, T_W4_WILY7, W4_PAGE * 256 + x, y < 8 ? 8 : y, right, phase);
    if (s >= 0) { W(O_AUX + s, aux); W(O_TIMER + s, 0); }
    return s;
}
static void wc_rubble7(const Obj *o)                     /* $4C282C */
{
    const unsigned r = (unsigned)chance(o);
    wc_actor7(o, WL_BIT, ((int)(r % 14) + 1) * 16 + 8, 8, 0, (int)(r >> 6) % 5);
}
static int wc_near7(int x, int y, int step)              /* $4C0EB8: straight there, step 1/64 px a frame. 1: there */
{
    const int X = w4_get7(W4_X), Y = w4_get7(W4_Y), dx = x * W4_LOW - X, dy = y * W4_LOW - Y, d = (int)isqrt((uint32_t)(dx * dx + dy * dy));
    if (d <= step) { w4_set7(W4_X, x * W4_LOW); w4_set7(W4_Y, y * W4_LOW); return 1; }
    w4_set7(W4_X, X + dx * step / d); w4_set7(W4_Y, Y + dy * step / d);
    return 0;
}
static void wc_come7(Obj *o, int t)                      /* $4C0AAA */
{
    uint8_t *m = ram7();
    if (t == 1) { m[W4_HELD] = WH_HELD; SOUND(0xF0); }
    if (t == 59) SOUND(0x0D);
    if (t == 60 && w4_int7(W4_Y) < 40 + 16) { w4_set7(W4_Y, w4_get7(W4_Y) + 96); w4_set7(W4_T, 59); return; }
    if (t == 90) { wc_step7(1); SFX7(fcracker, 0x26); }
    if (t < 150) return;
    w4_set7(W4_T, 150); m[W4_HELD] = WH_FREE;
    if (cs_fill7(o)) { m[W4_OPEN] = 1; wc_go7(o, CPS_AWAY); }
}
static void wc_struck7(Obj *o, int t)                    /* $4C0D30 */
{
    uint8_t *m = ram7();
    const int x = w4_int7(W4_X), y = w4_int7(W4_Y);
    if (!m[W4_SUB]) {
        if (t == 15) { SFX7(thunder, 0x61); m[W4_BOLT] = 1; w4_set7(W4_BOLTY, -64 + 16); }
        w4_set7(W4_Y, w4_get7(W4_Y) + (t % 6 < 3 ? W4_LOW : -W4_LOW));
    } else if (m[W4_SUB] == 1) { if (m[W4_LOOPS] > 5) { wc_step7(3); m[W4_SUB] = 2; w4_set7(W4_T, 0); } }
    else if (t == 20) { child_as(o, T_W4_SHOT7, W4_PAGE * 256 + x + 40, y + 68, 0, SH_FALL); SFX7(thunder, 0x61); }
    else if (t == 40) { wc_go7(o, CPS_AWAY); return; }
    if (!m[W4_BOLT]) return;
    m[W4_BOLT] = (uint8_t)((m[W4_BOLT] & 0xF0) | ((m[W4_BOLT] & 15) + 1) % 12);   /* (its picture's clock, never 0 with the rest: below) */
    w4_set7(W4_BOLTY, w4_get7(W4_BOLTY) + 16);
    if (m[W4_BOLT] >> 4) { if ((m[W4_BOLT] >> 4) >= 3) m[W4_BOLT] = 0; else m[W4_BOLT] = (uint8_t)(m[W4_BOLT] + 16); }
    else if (w4_get7(W4_BOLTY) + 63 >= y + 25) { m[W4_SUB] = 1; m[W4_LOOPS] = 0; wc_step7(20); w4_set7(W4_BOLTY, y + 25 - 64); m[W4_BOLT] |= 16; }
    else if (!m[W4_BOLT]) m[W4_BOLT] = 1;
}
static void wc_down7(Obj *o, int t)                      /* $4C0E63, t 1 .. 180: it goes to its place, and he to his; then it blinks */
{
    uint8_t *m = ram7();
    const int x = w4_int7(W4_X), y = w4_int7(W4_Y);
    if (t == 1) {
        w4_set7(W4_T, 0);
        if (m[W4_NEXT] >= 10) m[W4_NEXT] = 0;
        if (!m[W4_NEXT]++) { const int r = chance(o); wc_boom7(o, x + (r & 63) + 16, y + (r >> 6) % 48 + 16); }
        m[W4_HELD] = WH_WALK;
        if (wc_near7(160, 48 + 16, 96) && w4_there7()) w4_set7(W4_T, 120);
        return;
    }
    m[W4_HELD] = WH_HELD; m[W4_WHITE] = (uint8_t)t;
    if (t < 180) return;
    m[W4_WHITE] = 0; m[W4_LIGHT] = 16; w4_burst7(x + 40, y + 24);
    w4_set7(W4_X, w4_get7(W4_X) + 8 * W4_LOW); m[W4_V30] = (uint8_t)-10; m[W4_FACE] = 0; m[W4_LEFT] = 0; wc_step7(0);
    wc_go7(o, CPS_OUT); wc_actor7(o, WL_WILY, x + 40, y + 16, 1, 0);
}
/* ---- after it: Wily falls out and bows ($4C104E); Mega Man takes aim, the castle shakes, scrap comes down on Wily; Treble comes and takes him away ($4C1119) ---- */
static void wc_out7(Obj *o, int t)
{
    uint8_t *m = ram7();
    m[W4_HELD] = WH_HELD;
    if (!m[W4_SUB]) {
        const int v = (int8_t)m[W4_V30];
        w4_set7(W4_T, 0);
        w4_set7(W4_X, w4_get7(W4_X) - 58); w4_set7(W4_Y, w4_get7(W4_Y) + v * 16); m[W4_V30] = (uint8_t)(v + 1);
        if (w4_int7(W4_Y) + 31 < W4_FLOOR) return;
        w4_set7(W4_Y, (W4_FLOOR - 31) * W4_LOW); m[W4_SUB] = 1;
        return;
    }
    m[W4_FACE] = (uint8_t)(1 + t / 15 % 2);
    if (t == 59) SOUND(0x0E);
    if (t >= 359) { wc_go7(o, CPS_BEG); W4TRACE("he begs\n"); }
}
static void wc_beg7(Obj *o, int t)
{
    uint8_t *m = ram7();
    const int x = w4_int7(W4_X), y = w4_int7(W4_Y);
    m[W4_HELD] = t < 300 ? WH_CHARGE : t < 540 ? WH_LOOK : t == 540 ? WH_JUMP : t < 640 ? WH_BACK : t > 790 && t < 910 && t % 20 < 10 ? WH_ON : WH_HELD;
    if (t < 300) {
        if (t == 30) SFX7(charge, 0x29); else if (t >= 90) SFX7(chargeloop, 0x29);
        if (t < 90) return;
        m[W4_FACE] = (uint8_t)(4 + (t - 90) / 10 % 2);
        if (t > 120 && t % 10 == 0) w4_set7(W4_X, w4_get7(W4_X) + W4_LOW);
    } else if (t < 750) {
        if (t == 300) { mm6_music7_sfx_stop(SE7_chargeloop); m[W4_QUAKE] = 255; m[W4_SUB] = 0; w4_set7(W4_VX, x); m[W4_V34] = 0; W4TRACE("the castle shakes\n"); }
        SFX7(alert, 0x3B); m[W4_ALARM] = (uint8_t)(1 + (t - 300) / 10 % 6);
        if (t % 10 == 0 && t > 300) wc_rubble7(o);
        if (t < 540) {                                   /* to and fro */
            m[W4_FACE] = (uint8_t)(6 + (t - 300) / 10 % 2);
            const int from = w4_get7(W4_VX);
            if (m[W4_LEFT]) { if (t < 505 || x - from < 16) w4_set7(W4_X, w4_get7(W4_X) + W4_LOW); if (x + 1 - from >= 16) m[W4_LEFT] = 0; }
            else if (from - x < 16) { w4_set7(W4_X, w4_get7(W4_X) - W4_LOW); if (from - x + 1 >= 16 && t < 505) m[W4_LEFT] = 1; }
        } else {
            if (t == 540) wc_actor7(o, WL_GIRDER, x + 6 + 16, 8, 0, 0);
            if (t == 550) wc_actor7(o, WL_GIRDER, x + 18 + 16, 8, 0, 2);
            if (t == 560) wc_actor7(o, WL_GIRDER, x + 2 + 32, 8, 0, 3);
            if (!m[W4_SUB]) m[W4_FACE] = (uint8_t)(6 + (t - 300) / 10 % 2);   /* (W4_SUB: the first has hit him; W4_V34: frames since) */
            else if (++m[W4_V34] < 20) m[W4_FACE] = 2; else { m[W4_V34] = 20; m[W4_FACE] = 8; }
        }
    } else if (t == 750) { mm6_music7_sfx_stop(SE7_alert); m[W4_ALARM] = 0; m[W4_QUAKE] = 0; W(SHAKE_Y, 0); m[W4_V34] = 0; }
    else if (t == 790) { m[W4_SUB] = 2; wc_actor7(o, WL_BIT, x + 16 + 8, 8, 0, 3 | 0x80); }
    else if (t < 1068) {
        if (m[W4_SUB] == 3 && m[W4_V34] < 10) { ++m[W4_V34]; m[W4_FACE] = 9; } else m[W4_FACE] = 8;   /* (a last piece on his head) */
        if (t == 915) wc_actor7(o, WL_TREBLE, x - 32 + 24, 8, 0, 0);
    } else if (t == 1068) {
        m[W4_FACE] = 15; wc_actor7(o, WL_GIRDER, x + 6 + 16, y + 16, 0, 0x80); wc_actor7(o, WL_GIRDER, x + 18 + 16, y + 16, 0, 0x82); wc_actor7(o, WL_GIRDER, x + 2 + 32, y + 16, 0, 0x83);
    } else if (y > -200) w4_set7(W4_Y, w4_get7(W4_Y) - 8 * W4_LOW);
    else if (mm6_bass_guest()) { wc_go7(o, CPS_LEAVE); }  /* (he plays himself: no words to Mega Man) */
    else { wc_go7(o, CPS_BASS); wc_actor7(o, WL_BASS, 136 + 24, 8, 0, 0); m[W4_FACE] = 0; }
}
/* What Bass says ($4C1E30): "Mega Man, this time we have lost ... / But!! I will become even stronger!! / We'll meet again, Mega Man!! See you!!" */
static const char *const k_wc_words7[3][3] = {{"MEGA MAN...", "THIS TIME WE HAVE LOST.", ""}, {"BUT!! I WILL BECOME", "EVEN STRONGER!!", ""}, {"WE'LL MEET AGAIN,", "MEGA MAN!!  SEE YOU!!", ""}};
static void wc_letters7(void)                            /* $4D1EB8: white on black at the top */
{
    int w = 0, h = 0, n = ram7()[W4_CHARS];
    const uint8_t *t = mm6_rm7_sheet("text", &w, &h);
    if (!t || w != 128 || h < 128) return;
    if (own7(k_wc_words7[(ram7()[W4_WORDS] - 1) % 3], 3)) return;   /* (wc_bass7 has them painted) */
    for (int l = 0; l < 3; ++l) for (const char *s = k_wc_words7[(ram7()[W4_WORDS] - 1) % 3][l], *c = s; *c && n > 0; ++c, --n) {
        const int g = *c >= 'A' && *c <= 'O' ? 65 + *c - 'A' : *c >= 'P' && *c <= 'Z' ? 80 + *c - 'P' : *c == '.' ? 91 : *c == '\'' ? 92 : *c == '!' ? 196 : -1;
        for (int j = 0; j < 64 && g >= 0; ++j) if (t[(g / 16 * 8 + (j >> 3)) * w + g % 16 * 8 + (j & 7)] == 0x30) s_w4px[(24 + l * 16 + (j >> 3)) * 256 + 48 + (int)(c - s) * 8 + (j & 7)] = 0x30;
    }
}
static void wc_bass7(Obj *o, int t)                      /* $4C188E; W4_SUB: 0 he comes, 1 he is there, 2 his words, 3 he goes, 4 he is gone (ai_w4_wily7) */
{
    uint8_t *m = ram7();
    const int next = m[W4_NEXTKEY];
    m[W4_NEXTKEY] = 0;
    m[W4_HELD] = w4_there7() ? WH_HELD : WH_WALK;
    if (!m[W4_SUB]) { w4_set7(W4_T, 0); return; }
    if (m[W4_SUB] == 1) { if (t >= 58) { m[W4_SUB] = 2; m[W4_WORDS] = 1; m[W4_CHARS] = 0; w4_set7(W4_T, 0); } return; }
    if (m[W4_SUB] == 2) {
        const char *const *w = k_wc_words7[(m[W4_WORDS] - 1) % 3];
        const int all = all7(w, 3);
        show7(w, 3, m[W4_CHARS], 48, 24, 0x30, 0);
        if (m[W4_CHARS] < all) {
            if (next) m[W4_CHARS] = (uint8_t)(m[W4_CHARS] + 10); else if (t % 5 == 0) ++m[W4_CHARS];
            if (m[W4_CHARS] >= all) { m[W4_CHARS] = (uint8_t)all; w4_set7(W4_T, 0); }
        } else if (t >= 180 || next) {
            m[W4_CHARS] = 0; w4_set7(W4_T, 0);
            if (++m[W4_WORDS] > 3) { m[W4_WORDS] = 0; m[W4_SUB] = 3; SFX7(teleportout, 0x3C); }
        }
        return;
    }
    if (m[W4_SUB] == 4) wc_go7(o, CPS_LEAVE);
}
static void wc_leave7(Obj *o, int t)                     /* $4C1B40: it all goes up, and he beams away after 240 frames (mm6_wily7.c) */
{
    uint8_t *m = ram7();
    m[W4_HELD] = WH_FREE;
    if (t == 1) { m[W4_QUAKE] = 255; cs_beaten7(o, 1); W4TRACE("over\n"); }
    if (t > 700) { m[W4_QUAKE] = 0; w4_set7(W4_T, 700); return; }
    SFX7(dcrasherloop, 0x27);
    if (t % 10 == 0) wc_rubble7(o);
    if (t >= 150 && t % 7 == 0) { const int r = chance(o); wc_boom7(o, (r % 11 + 2) * 16 + 16, (r / 11 % 9 + 2) * 16 + 32); }
}
static void ai_w4_caps7(Obj *o)
{
    uint8_t *m = ram7();
    o->cls = 0; o->hidden = 1; en_hold(o, 0);            /* (its hit stays for the end of this) */
    if (b4w_moved_now(o)) return;
    if (o->phase == CPS_INIT) {
        if (en_slot_kind(8) == T_W4_MACH7 && R(O_TYPE + 8)) return;   /* (the machine goes first) */
        const uint8_t light = m[W4_LIGHT];
        memset(m, 0, OWN7);
        m[W4_WHO] = W4_CAPSULE; m[W4_LIGHT] = light; w4_set7(W4_X, 88 * W4_LOW); w4_set7(W4_Y, (-64 + 16) * W4_LOW);
        o->slot = b4w_to_slot8(o->slot); o->hp = -1; o->phase = CPS_COME; W(0x0640, 0);
        W4TRACE("the capsule\n");
        return;
    }
    const int t = w4_get7(W4_T) + 1;
    w4_set7(W4_T, t);
    if (m[W4_WHITE] && o->phase < CPS_DOWN) --m[W4_WHITE];
    if (o->phase != CPS_HERE) { if (R(0x0640)) W(0x0640, R(0x0640) - 1); W(O_INBOX + o->slot, 0); }
    switch (o->phase) {
    case CPS_COME: wc_come7(o, t); break;
    case CPS_AWAY:                                       /* $4C0C71 */
        if (m[W4_STEP] == 8 && m[W4_TICK] == 5) { m[W4_LIGHT] = 12; w4_set7(W4_Y, (-128 + 16) * W4_LOW); w4_set7(W4_T, t - 1); }
        else if (t >= 180) wc_go7(o, CPS_HERE);
        break;
    case CPS_HERE:                                       /* $4C0CEF */
        if (t == 90) wc_balls7(o, w4_int7(W4_X), w4_int7(W4_Y));
        if (t == 120) wc_go7(o, m[W4_HURT] ? CPS_STRUCK : CPS_AWAY);
        break;
    case CPS_STRUCK: wc_struck7(o, t); break;
    case CPS_DOWN: wc_down7(o, t); break;
    case CPS_OUT: wc_out7(o, t); break;
    case CPS_BEG: wc_beg7(o, t); break;
    case CPS_BASS: wc_bass7(o, t); break;
    case CPS_LEAVE: wc_leave7(o, t); break;
    }
    if (o->phase <= CPS_DOWN) wc_anim7();
    const int y = w4_int7(W4_Y) + 24;
    o->x = (W4_PAGE * 256 + w4_int7(W4_X) + 40) * 256; o->y = (y < 8 ? 8 : y > 200 ? 200 : y) * 256;
    if (o->phase == CPS_HERE) {
        box(o, 1, 4, 37, 48);
        const int hit = cs_hits7(o, C7_CAPSULE, 30);
        o->flash = 0;
        if (hit == 1) { m[W4_HURT] = 1; m[W4_WHITE] = 60; }
        if (hit == 2) {                                  /* $4C23E8 */
            W4TRACE("capsule beaten\n");
            harmless(o); wc_go7(o, CPS_DOWN); w4_set7(W4_NEXT, 0); m[W4_WHITE] = 0; m[W4_STEP] = 3; W(0x0640, 0); W(0x0642, 0); SOUND(0xF0);
        }
    }
    if (!mm6_coop_ready()) w4_listen7();                 /* (before he moves; two: w4_each7) */
}
/* Wily himself (his place and picture: ram7), girders and scrap, Treble and Bass */
static void ai_w4_wily7(Obj *o)
{
    uint8_t *m = ram7();
    const int p = wc_phase7(), t = o->timer;
    harmless(o); W(O_INBOX + o->slot, 0);
    if (p < CPS_OUT) { o->fate = 2; o->hidden = 1; return; }
    if (o->timer < 250) ++o->timer;
    if (o->phase == WL_WILY) {
        const int y = w4_int7(W4_Y) + 16;
        o->hidden = 1; en_hold(o, 0);
        if (p > CPS_BEG) { o->fate = 2; return; }
        o->x = (W4_PAGE * 256 + w4_int7(W4_X) + 32) * 256; o->y = (y < 8 ? 8 : y) * 256;
        return;
    }
    if (o->phase == WL_TREBLE) {                         /* $4C390C; timer: frames since he landed */
        static const struct { uint8_t to, pic; } k[] = {{3, 5}, {6, 6}, {26, 0}, {30, 0}, {34, 1}, {38, 0}, {42, 1}, {46, 0}, {50, 1}, {54, 2}, {84, 3}, {88, 2}, {98, 0}, {102, 0}, {106, 1}, {110, 0}, {114, 1}, {118, 0}, {122, 1}, {125, 6}, {128, 5}};
        int i = 0;
        if (!o->aux) {
            en_hold(o, WL_DOG + 4); o->timer = 0; o->y += 8 * 256;
            if (px(o->y) + 15 >= W4_FLOOR) { o->y = (W4_FLOOR - 15) * 256; o->aux = 1; SFX7(teleportin, 0x3C); }
            return;
        }
        while (i < 21 && t >= k[i].to) ++i;
        if (t == 51) SFX7(sirokuma, 0x26);
        if (t == 127) { SFX7(teleportout, 0x3C); SFX7(explosion, 0x27); }
        en_hold(o, WL_DOG + (i < 21 ? k[i].pic : 4));
        if (i == 21) { if (px(o->y) < 16) { o->fate = 2; o->hidden = 1; } else o->y -= 8 * 256; }
        return;
    }
    if (o->phase == WL_BASS) {
        const int s = m[W4_SUB];
        o->right = 0; o->hidden = 0;
        if (!s) {
            en_hold(o, WL_FORTE); o->timer = 0; o->y += 8 * 256;
            if (px(o->y) + 23 >= W4_FLOOR) { o->y = (W4_FLOOR - 23) * 256; m[W4_SUB] = 1; SFX7(teleportin, 0x3C); }
        } else if (s < 3) { en_hold(o, WL_FORTE + (t < 3 ? 1 : t < 6 ? 2 : 3)); o->aux = 0; }
        else {
            if (!o->aux) { o->aux = 1; o->timer = 0; }
            en_hold(o, WL_FORTE + (o->timer < 3 ? 2 : o->timer < 6 ? 1 : 0));
            if (o->timer >= 6) { if (px(o->y) < 32) { o->fate = 2; o->hidden = 1; m[W4_SUB] = 4; } else o->y -= 8 * 256; }
        }
        return;
    }
    /* what falls, a quarter px a frame faster each frame, 7 at most; aux 0x80: a girder that flies off, the piece meant for his head */
    const int girder = o->phase == WL_GIRDER, kind = o->aux & 7, own = o->aux & 0x80;
    en_hold(o, girder ? 0 : WL_JUNK3 + kind); o->hidden = girder;
    if (!t) { o->vy = girder && !own ? -6 * 64 : 0; }
    if (girder && !own && m[W4_SUB] && m[W4_V34] >= 20) { o->fate = 2; o->hidden = 1; return; }   /* (they lie on him now: his picture has them) */
    if (girder && !own && o->vx) return;                 /* it lies there */
    o->y += o->vy; if (o->vy < 7 * 256) o->vy += 64;
    if (girder && own) o->x += kind == 2 ? 128 : kind ? -128 : -102;
    const int foot = px(o->y) + (girder ? 15 : own ? 23 : 7);
    if (px(o->y) < 8) o->y = 8 * 256;
    if (girder && !own && foot >= W4_FLOOR) { o->y = (W4_FLOOR - 15) * 256; o->vx = 1; SFX7(eq, 0x26); if (!m[W4_SUB]) m[W4_SUB] = 1; o->x -= 1; return; }
    if (!girder && !(o->aux & 0x40) && foot >= W4_FLOOR) { o->aux |= 0x40; o->vy = -12 * 64; if (own) { m[W4_SUB] = 3; m[W4_V34] = 0; SFX7(etyakuti, 0x26); } }
    if (girder && own && !(o->aux & 0x40) && foot >= W4_FLOOR) { o->aux |= 0x40; o->vy = -12 * 64; }
    if (px(o->y) > 228) { o->fate = 2; o->hidden = 1; }
}

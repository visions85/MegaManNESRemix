/* [MM10] Sheep Man, the Robot Master; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
       T_SHEEP10,
#endif
#ifdef B10_MASTERS                                       /* k_master: his pictures' colours and his intro (stage MM6X_X9_MM10 + 4) */
    /* Sheep Man (set $2F: 1 pink, 2 orange, 3 black, 5 white; row 2 the wool, row 3 the skin and the sparks). The fall, the landing
     * (motion 2), then motion 4 ($800CDF7C) */
    {MM6X_X9_MM10 + 4, T_SHEEP10, 40, 9, {3, 1, 5}, {3, 2, 5}, {0, 0x22, 0x32, BK, 0, WH, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 2, 3, 3}, {0}, 0, 20,
     /* (MM6 steps it once in 4 frames, 28 or so times: the durations are motion 4's / 4, its sparks 1 for 3 ticks) */
     {{3, 1}, {1, 1}, {0, 3}, {1, 2}, {0, 2}, {1, 3}, {2, 1}, {1, 1}, {2, 1}, {1, 1}, {2, 1}, {1, 1}, {2, 1}, {1, 1}, {2, 1}, {1, 1},
      {2, 1}, {1, 1}, {2, 1}, {1, 1}}},
#endif
#ifdef B10_ROWS                                          /* k_type: he is id M10(0x3FFFFF04u), what he needs besides M10(0x3FFFFF41u) up */
    {M10(0x3FFFFF04u), T_SHEEP10, 16, 16, 0x2F, "Sheep Man", 28, 4, -9, {0, 0, 2 | OWN, 3 | OWN}, 0xDFFFFFC0u, 0, -1, 0},   /* (free: clouds, lightning, sparks; 32 and 33 too) */
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 4, T_X}: kinds of their own (another set) loaded with his room */
#endif
#ifdef B10_CASES
    case T_SHEEP10: return ai_sheep10;
#endif
#ifdef B10_CODE
/* ---- Sheep Man (class 1 index 7: record $802F8C58, init $800CDCC0, run $800CDE74; set $2F) ---------------------------
 * 28 hits. Each turn (state 1, $800CE2E4): one of two attacks, sparks 9 times in 16, clouds 7 (the same one counted a third time
 * becomes the other), he faces Mega Man, 31 frames, the attack, 6 frames.
 * Sparks ($800CE520): he discharges 21 frames, throws a spark that flies in waves, and hops away from Mega Man, up to three hops, each
 * higher ($155 / $300, $180 / $400, $199 / $640, gravity $40), until he is past the next of two lines 80 px from the sides (which one:
 * $800CDAF4); already past the last one, he turns into clouds at once. In Superhero Mode (MM10's Hard) every landing sends a spark
 * along the floor both ways.
 * Clouds ($800CE97C): he jumps straight up ($780), charges 21 frames in the air and becomes four clouds (class 12, record $802F8138,
 * variant 0). One goes over Mega Man, one to a random place of each of three rows (7, 6 and 7 places, no two in a column). They
 * drift apart, then travel one after the other, and once all before it have, each sparks 31 frames and drops lightning for 33
 * (variant 1: pieces of 32 px, $700 down, then a 64 px spread on the floor), then bursts. The last cloud is himself: only it hurts
 * him; its lightning sends a spark along the floor both ways ($480; Hard, and
 * there the first cloud's too: $400). 3 hp lost there, or its end, and he
 * is back: all clouds burst and he falls. The other three take 6 hits each.
 * Superhero Mode is MM10's Hard, difficulty byte 3 ($800CC800): the clouds follow each other after 17 frames, not 31.
 * A strong hit of his weakness ($800CDA20: weapon $B, strength 6 up) breaks off what he does: here a hit of 4 up.
 * Cloud: phase $80 | step << 2 | which, aux = its place (row << 4 | column), timer. Lightning: $C0 | cloud << 3 | piece, 7 the tip.
 * m: SHM_*. phase = move << 4 | step. His y in the clouds is the cloud's middle; else as everybody's (k_type cy). */
enum { SHE_INIT, SHE_THINK, SHE_REST, SHE_SPARKS, SHE_CLOUDS, SHE_FALL,
       SHP_CLOUD = 0x80, SHP_WAVE = 0xA0, SHP_FLOOR = 0xA4, SHP_PIECE = 0xA8, SHP_FLASH = 0xAC, SHP_BOLT = 0xC0, SHP_TIP = 7 };
enum { SHC_DRIFT, SHC_WAIT, SHC_TURN, SHC_FLY, SHC_NEXT, SHC_SPARK, SHC_BOLT, SHC_BURST };
enum { SHM_WHAT = MS_LAST, SHM_RUN, SHM_WAVES, SHM_JUMPS, SHM_HOPS, SHM_LINE, SHM_HP };
static int sh_find(int mask, int phase)                                 /* the slot of one of his, -1 none */
{
    for (int s = 9; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == T_SHEEP10 && R(O_BANK + s) == 0x39 && (R(O_PHASE + s) & mask) == phase) return s;
    return -1;
}
static int sh_cloud_step(int i)                                         /* SHC_*, -1 gone (or bursting) */
{
    const int s = sh_find(0xE3, SHP_CLOUD | i), st = s < 0 ? -1 : R(O_PHASE + s) >> 2 & 7;
    return st == SHC_BURST ? -1 : st;
}
static int sh_before(int i)                                             /* the last cloud before i that is there: its step, 8 none */
{
    while (--i >= 0) { const int st = sh_cloud_step(i); if (st >= 0) return st; }
    return 8;
}
/* MM10's generator, started from what the moment has: MM6's numbers (read, never stepped), the frame, both places, his hp */
static uint32_t sh_seed(const Obj *o)
{
    int x, y; en_player_pos(&x, &y);
    uint32_t s = (uint32_t)rnd(o) << 16 ^ (uint32_t)R(0xE2) << 8 ^ R(0xE1);
    const int a[5] = {R(0xF3), x, y, px(o->x) + 256 * px(o->y), o->hp};
    for (int i = 0; i < 5; ++i) s = (s ^ (uint32_t)a[i]) * 0x01000193u;
    return s ^ s >> 15;
}
static int sh_rand(uint32_t *s) { *s = *s * 0x343FD + 0x269EC3; return (int)(*s >> 16 & 0x7FFF); }

/* 64 sprites are not enough for the clouds, two bolts and Mega Man: while more than one cloud is there each piece is drawn every other frame */
static int sh_turn(int k)
{
    int n = 0;
    for (int i = 0; i < 4; ++i) n += sh_find(0xE3, SHP_CLOUD | i) >= 0;
    return n > 1 && (R(0xF3) + k) & 1;
}
static int sh_discharge(int t) { return 1 + ((t - 1) / 3 & 1); }        /* motion 15 */
static void sh_floor_sparks(Obj *o, int x, int y)
{
    SFX10(SE10_EM_ELECBALL, SE9_SHOT, 0x23);
    child(o, x, y, 1, SHP_FLOOR); child(o, x, y, 0, SHP_FLOOR | 1);
}
static void sh_spark(Obj *o)                                            /* $800CB97C: in waves $800CCF10, along the floor $800CD094 */
{
    const int along = o->phase >= SHP_FLOOR, low = o->phase & 1;
    if (!o->timer) {
        o->timer = 1; o->hp = px(o->y) - (along || !low ? 0 : 12);
        o->vx = along ? s_mode >= 2 ? 0x400 : 0x480 : low ? 0x200 : 0x380;
        if (!o->right) o->vx = -o->vx;
        o->aux = low ? 0x60 : 0x80;
    }
    shot_box(o, 4, 12, 12);
    en_hold(o, 30 + (R(0xF3) >> 1 & 3));
    o->x += o->vx;
    if (!along) {
        o->y = (o->hp & 255) * 256 + (low ? 0x1C : 0x0C) * sin256((o->aux & 255) << 8);
        o->aux = (o->aux + (low ? 7 : 10)) & 255;
    }
    if (wall(o, px(o->x), px(o->y) - (along ? 4 : 8)) || (px(o->x) & 255) < 16 || (px(o->x) & 255) >= 240) o->fate = 2;
}
static void sh_bolt(Obj *o)                                             /* $800CC940 falling, $800CCBE8 hanging, $800CCDD0 on the floor */
{
    const int i = o->phase >> 3 & 3, k = o->phase & 7, tip = k == SHP_TIP, flick = R(0xF3) >> 1 & 1;
    int up = -1;                                                        /* what it hangs from: the piece above, else the cloud */
    for (int q = k - 1; q >= 0 && up < 0; --q) up = sh_find(0xFF, SHP_BOLT | i << 3 | q);
    if (up < 0) up = sh_find(0xE3, SHP_CLOUD | i);
    if (up < 0 || o->hp == 0x55) {                                      /* (hp $55: going, 3 frames after what is above) */
        if (o->hp != 0x55) { o->hp = 0x55; o->vx = 0; }
        if (++o->vx >= 3) { o->fate = 2; return; }
    }
    if (!tip) {
        const int s = sh_find(0xFF, SHP_BOLT | i << 3 | SHP_TIP);
        int gap = 32;
        if (s >= 0) gap = px(en_get_y(s)) - px(o->y) + (R(O_AUX + s) ? 0 : 8);
        const int size = gap >= 32 ? 2 : gap >= 16 ? 1 : 0;
        shot_box(o, 4, 8, 8 << size);
        en_hold(o, 18 + 2 * size + flick); o->hidden = sh_turn(k);
        return;
    }
    if (!o->aux) o->y += 0x700;
    if (sh_cloud_step(i) >= 0) {                                        /* the pieces above it (later, while there is no free slot) */
        const int y0 = px(en_get_y(sh_find(0xE3, SHP_CLOUD | i)));
        for (int q = 0; q < SHP_TIP && y0 + 32 * q < px(o->y); ++q)
            if (sh_find(0xFF, SHP_BOLT | i << 3 | q) < 0) child(o, px(o->x), y0 + 32 * q, 0, SHP_BOLT | i << 3 | q);
    }
    if (!o->aux) {
        shot_box(o, 4, 8, 8);
        en_hold(o, 18 + flick);
        if (!wall(o, px(o->x), px(o->y) + 8) && px(o->y) < 232) return;
        o->y = floor_below(o, px(o->x), px(o->y) - 8) * 256;
        o->aux = 1; o->timer = 0;
        if (i == 3 || (!i && s_mode >= 2)) { SFX10(SE10_EM_ELECBALL, SE9_SHOT, 0x23); o->vy = 3; }
        else child(o, px(o->x), px(o->y), 0, SHP_FLASH | i);
    }
    if (o->vy) {                                                        /* its two sparks, a few frames later while there is no free slot */
        if (o->vy & 1 && child(o, px(o->x), px(o->y), 1, SHP_FLOOR) >= 0) o->vy &= ~1;
        if (o->vy & 2 && child(o, px(o->x), px(o->y), 0, SHP_FLOOR | 1) >= 0) o->vy &= ~2;
        if (!o->vy) child(o, px(o->x), px(o->y), 0, SHP_FLASH | i);
    }
    const int t = ++o->timer;                                           /* motion 13: 24, 25, then 26 and 27 */
    if (o->timer > 200) o->timer = 197;
    if (t <= 4) { shot_box(o, 4, 16, 8); en_hold(o, 24 + (t - 1) / 2); }
    else { shot_box(o, 4, 64, 8); en_hold(o, 26 + ((t - 1) / 2 & 1)); o->hidden = sh_turn(0); }
}
static void sh_cloud_go(Obj *o, int st) { o->phase = SHP_CLOUD | st << 2 | (o->phase & 3); o->timer = 0; }
static void sh_cloud(Obj *o)                                            /* $800CC0CC */
{
    const int i = o->phase & 3, st = o->phase >> 2 & 7;
    if (st == SHC_BURST) { harmless(o); en_hold(o, 9); if (++o->timer >= 5) o->fate = 2; return; }
    if (R(O_PHASE + 8) >> 4 != SHE_CLOUDS || (R(O_PHASE + 8) & 15) >= 4) { harmless(o); en_hold(o, 9); sh_cloud_go(o, SHC_BURST); return; }
    if (i == 3) { harmless(o); if (R(0x0640) & 2 && (R(O_PHASE + 8) & 15) == 3) o->hidden = 1; }   /* (he is this one) */
    else {
        if (st == SHC_DRIFT && !o->timer) o->hp = 6;
        box(o, 1, 2, 16, 16);
        if (en_take_hits(o) == 2) { o->fate = 0; o->hp = 1; harmless(o); en_hold(o, 9); sh_cloud_go(o, SHC_BURST); return; }
    }
    int t = ++o->timer;
    if (o->timer > 250) o->timer = 250;
    if (st <= SHC_NEXT) {                                               /* motion 5 */
        if (st == SHC_DRIFT && t <= 6) en_hold(o, 6); else en_hold(o, 7 + (R(0xF3) / 10 & 1));
    } else if (st == SHC_SPARK) { static const uint8_t p[4] = {15, 8, 14, 7}; en_hold(o, p[(t - 1) >> 2 & 3]); }
    else { static const uint8_t p[4] = {10, 13, 11, 12}; en_hold(o, p[(t - 1) >> 2 & 3]); }
    const int col = o->aux & 15, row = o->aux >> 4 & 3;
    const int32_t tx = (page_x(o) + (row == 1 ? 0x30 + 0x20 * col : !col ? 0x1F : 0x20 + 0x20 * col)) * 256, ty = (0x30 + 0x20 * row + 16) * 256;   /* $802F8CC0 */
    switch (st) {
    case SHC_DRIFT:                                                     /* 10 frames out, 10 still, then on until it stops */
        if (t > 10 && t <= 20) break;
        o->vx = o->vx * 0xF0 / 256; o->vy = o->vy * 0xF0 / 256;
        o->x += o->vx; o->y += o->vy;
        if (abs(o->vx) < 0x20) { o->vx = o->vy = 0; sh_cloud_go(o, SHC_WAIT); }
        break;
    case SHC_WAIT: if (t > 20 && sh_before(i) >= SHC_FLY) sh_cloud_go(o, SHC_TURN); break;
    case SHC_TURN: {
        if (t <= 16) break;
        const int32_t dx = tx - o->x, dy = ty - o->y;
        const int n = dy < 0 ? (int)isqrt((uint32_t)(-dy * 2 / 8)) & 255 : 0;
        sh_cloud_go(o, SHC_FLY);
        if (n < 40) { o->vx = dx / 40; o->vy = dy / 40; } else { o->vx = dx / n; o->vy = 0; o->timer = 1; }   /* (timer 1: it speeds up, 8 a frame) */
        MTRACE("cloud %d to %d, %d from %d, %d: %d frames\n", i, px(tx) & 255, px(ty), px(o->x) & 255, px(o->y), n < 40 ? 40 : n);
        break; }
    case SHC_FLY: {
        o->timer = t - 1;
        const int32_t ax = tx / 256 - px(o->x), ay = ty / 256 - px(o->y);
        const int f = ax * ax + ay * ay < 100 ? 0xA0 : 0x100;
        if (o->timer && o->vy > -0x700) o->vy -= 8;
        const int mx = o->vx * f / 256;
        if (!mx) o->vx = 0;
        o->x += mx; o->y += o->vy * f / 256;
        if (o->vx > 0 ? o->x > tx : o->x < tx && o->vx) { o->x = tx; o->vx = 0; }
        if (o->vy > 0 ? o->y > ty : o->y < ty && o->vy) { o->y = ty; o->vy = 0; o->timer = 0; }
        if (!o->vx && !o->vy) { o->x = tx; o->y = ty; sh_cloud_go(o, SHC_NEXT); }
        break; }
    case SHC_NEXT:
        if (t == 1 && sh_before(i) < SHC_SPARK) { o->timer = 0; break; }
        if (t > (s_mode >= 2 ? 16 : 30)) sh_cloud_go(o, SHC_SPARK);
        break;
    case SHC_SPARK:
        if (t <= 30) break;
        sh_cloud_go(o, SHC_BOLT);
        o->vx = 1;                                                      /* (not made yet: once there is a free slot) */
        break;
    default:
        if (o->vx) {
            if (child(o, px(o->x), px(o->y), 0, SHP_BOLT | i << 3 | SHP_TIP) < 0) { o->timer = 0; break; }
            o->vx = 0;
            SFX10(SE10_EM_WOOL_ELEC, SE9_THUNDER, 0x23);
            MTRACE("cloud %d: lightning\n", i);
        }
        if (t > 32) sh_cloud_go(o, SHC_BURST);
    }
}
static void sh_made(Obj *o)                                             /* what is not him */
{
    if (!master_alive(T_SHEEP10)) { o->fate = 2; return; }
    if (o->phase >= SHP_BOLT) { sh_bolt(o); return; }
    if (o->phase >= SHP_FLASH) {                                        /* $800CB098: where the lightning strikes */
        harmless(o); en_hold(o, 16 + (R(0xF3) >> 1 & 1)); o->hidden = sh_turn(1);
        if (sh_find(0xFF, SHP_BOLT | (o->phase & 3) << 3 | SHP_TIP) < 0) o->fate = 2;
    } else if (o->phase >= SHP_PIECE) {                                 /* $800CCE74: a puff of the wool he comes back from */
        const int t = ++o->timer;
        harmless(o); en_hold(o, t <= 6 ? 6 : t <= 11 ? 7 : 9);
        if (t > 16) o->fate = 2;
    } else if (o->phase >= SHP_WAVE) sh_spark(o);
    else sh_cloud(o);
}
static void sh_split(Obj *o)                                            /* the four clouds' places ($800CEAD0) and first directions ($800CECD4) */
{
    static const uint8_t k_n[3] = {7, 6, 7};
    static const int8_t k_dir[4][2] = {{1, 1}, {-1, 1}, {-1, -1}, {1, -1}};   /* $802F8198 */
    uint8_t *m = sram();
    int row[4] = {-1, -1, -1, -1}, col[4] = {-1, -1, -1, -1};
    uint32_t seed = sh_seed(o);
    const int x0 = page_x(o), r = sh_rand(&seed);
    int mx, my, i = r & 3, d, rot = m[SHM_JUMPS] & 3;
    en_player_pos(&mx, &my);
    d = abs(x0 + 0x20 - mx) / 16;
    if (d > 12) d = 12;
    row[i] = d & 1 ? 1 : r & 2; col[i] = d >> 1;                        /* over Mega Man */
    for (int q = 0; q < 3; ++q) {
        i = (i + 1) & 3;
        int c = r % k_n[q];
        for (int j = 0; j < 4; ++j) if (col[j] == c && (q != 1 || row[j] == 1)) { c = (c + sh_rand(&seed) % (k_n[q] - 1)) % k_n[q]; j = -1; }
        row[i] = q; col[i] = c;
    }
    if (px(o->x) - x0 < 0x28) rot = r & 1; else if (px(o->x) - x0 > 0xD8) rot = 2 + (r & 1);
    SFX10(SE10_EM_WOOL, SE9_SHOT, 0x23);
    for (i = 0; i < 4; ++i) {
        const int s = child(o, px(o->x), feet(o) - 12, 0, SHP_CLOUD | i);
        if (s < 0) continue;
        W(O_AUX + s, row[i] << 4 | col[i]);
        en_set_speed(s, k_dir[(i + rot) & 3][0] * 0x100, k_dir[(i + rot) & 3][1] * 0x100);
    }
    MTRACE("clouds: %d.%d %d.%d %d.%d %d.%d, turned %d\n", row[0], col[0], row[1], col[1], row[2], col[2], row[3], col[3], rot);
}
/* $800CDAF4: which line he hops to, away from Mega Man; 0: he is past the last */
static int sh_line(Obj *o)
{
    uint8_t *m = sram();
    int mx, my; en_player_pos(&mx, &my);
    const int x = px(o->x) - page_x(o), zone = x > 0xB0 ? 2 : x > 0x50 ? 1 : 0, right = mx > px(o->x);
    if (zone == (right ? 0 : 2)) return 0;
    m[SHM_LINE] = right ? zone == 1 ? 0x50 : 0xB0 : zone == 1 ? 0xB0 : 0x50;
    return 1;
}
static void sh_drop(Obj *o) { if (o->vy < 0x700) o->vy += 0x40; o->y += o->vy; }
static void ai_sheep10(Obj *o)
{
    if (o->phase >= 0x80) { sh_made(o); return; }
    uint8_t *m = sram();
    const int mv = o->phase >> 4, st = o->phase & 15, cloud = mv == SHE_CLOUDS && st == 3, hp = o->hp;
    if (cloud) box(o, 1, 2, 18, 18); else box(o, 1, 4, 16, 16);
    const int r = en_boss_hits(o);
    if (r == 2) { for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0; mm6_music10_sfx_stop(SE10_EM_WOOL_ELEC); return; }
    if (r == 1 && hp - o->hp >= 4 && mv != SHE_INIT) {                   /* $800CDA20 */
        if (cloud) { o->phase = SHE_CLOUDS << 4 | 4; o->timer = 0; MTRACE("broken off\n"); }
        else if (mv != SHE_CLOUDS || st < 4) { go(o, wall(o, px(o->x), feet(o)) ? SHE_THINK : SHE_FALL); MTRACE("broken off\n"); }
    }
    const int t = ++o->timer, dir = o->right ? 1 : -1;
    if (o->timer > 250) o->timer = 250;
    switch (o->phase) {
    case SHE_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        settle(o); en_hold(o, 0); en_face_player(o); go(o, SHE_THINK);
        break;
    case SHE_THINK << 4:
        en_hold(o, 0);
        if (t == 1) {
            uint32_t seed = sh_seed(o);
            int what = (sh_rand(&seed) & 15) > 8;
            if (what != m[SHM_WHAT]) m[SHM_WHAT] = (uint8_t)what;         /* (the count goes on: MM10 does not clear it) */
            else if (++m[SHM_RUN] > 2) { m[SHM_RUN] = 0; m[SHM_WHAT] = (uint8_t)!what; }
            en_face_player(o);
        }
        if (t > 30) go(o, m[SHM_WHAT] ? SHE_CLOUDS : SHE_SPARKS);
        break;
    case SHE_REST << 4:
        en_hold(o, 0);
        if (t > 5) go(o, SHE_THINK);
        break;

    case SHE_SPARKS << 4:
        if (t == 1) { m[SHM_HOPS] = 0; SFX10(SE10_EM_DISCHARGE, SE9_SHOCK, 0x23); en_face_player(o); }
        en_hold(o, sh_discharge(t));
        if (t > 20) step(o);
        break;
    case SHE_SPARKS << 4 | 1:
        en_hold(o, 29);
        if (t == 1) { SFX10(SE10_EM_ELECBALL, SE9_SHOT, 0x23); child(o, px(o->x) + 10 * dir, feet(o) - 17, o->right, SHP_WAVE | (m[SHM_WAVES]++ & 1)); }
        if (t > 10) step(o);
        break;
    case SHE_SPARKS << 4 | 2:
        en_hold(o, 3);
        if (t <= 4) break;
        if (!sh_line(o)) { m[SHM_WHAT] = 1; go(o, SHE_CLOUDS); break; }
        en_face_player(o); o->right = !o->right;
        step(o);
        break;
    case SHE_SPARKS << 4 | 3: {
        static const uint16_t k_hop[3][2] = {{0x155, 0x300}, {0x180, 0x400}, {0x199, 0x640}};   /* $802F8CA8 */
        en_hold(o, 3);
        if (t == 1) { const int h = m[SHM_HOPS]++ % 3; o->vx = k_hop[h][0] * dir; o->vy = -k_hop[h][1]; MTRACE("hop %d from %d to line %d\n", h, px(o->x) & 255, m[SHM_LINE]); }
        if (o->vy < 0x700) o->vy += 0x40;
        o->x += o->vx;
        for (int i = 0; i < 16 && wall(o, px(o->x) + 8 * dir, feet(o) - 1); ++i) o->x -= 256 * dir;
        keep_in(o, 8);
        o->y += o->vy;
        if (o->vy > 0 && floor_at(o, px(o->x))) { o->vx = o->vy = 0; step(o); }
        break; }
    case SHE_SPARKS << 4 | 4:
        en_hold(o, sh_discharge(t));
        if (t == 1 && s_mode >= 2) sh_floor_sparks(o, px(o->x), feet(o));
        if (t <= 6) break;
        if (m[SHM_HOPS] > 2 || (o->right ? px(o->x) - page_x(o) > m[SHM_LINE] : px(o->x) - page_x(o) < m[SHM_LINE])) go(o, SHE_REST);
        else { o->phase = SHE_SPARKS << 4 | 3; o->timer = 0; }
        break;

    case SHE_CLOUDS << 4:
        en_hold(o, 3);
        if (t == 1) { m[SHM_JUMPS] = (m[SHM_JUMPS] + 1) & 3; o->vx = 0; o->vy = -0x780; }
        sh_drop(o);
        if (o->vy > 0) { o->vy = 0; step(o); }
        break;
    case SHE_CLOUDS << 4 | 1:
        if (t == 1) SFX10(SE10_EM_DISCHARGE, SE9_SHOCK, 0x23);
        en_hold(o, 5 - ((t - 1) / 3 & 1));
        if (t > 21) { sh_split(o); step(o); }
        break;
    case SHE_CLOUDS << 4 | 2:
        en_hold(o, 5 - ((t - 1) / 3 & 1));
        if (t <= 15) break;
        m[SHM_HP] = (uint8_t)o->hp; step(o);
        break;
    case SHE_CLOUDS << 4 | 3: {                                          /* he is the last cloud */
        const int s = sh_find(0xE3, SHP_CLOUD | 3), on = sh_cloud_step(3) >= 0;
        o->hidden = 1; en_hold(o, 7);
        if (s >= 0) { o->x = en_get_x(s); o->y = en_get_y(s); }
        if (on && m[SHM_HP] - o->hp < 3) break;
        MTRACE("back at %d, %d (%d lost)\n", px(o->x) & 255, px(o->y), m[SHM_HP] - o->hp);
        step(o);
        break; }
    case SHE_CLOUDS << 4 | 4: {
        static const int8_t k_puff[4][2] = {{-8, -8}, {0, -16}, {8, -8}, {0, 0}};   /* $802F8218 */
        o->cls = 0; en_hold(o, 9);
        if (t == 1) for (int i = 0; i < 4; ++i) child(o, px(o->x) + k_puff[i][0], px(o->y) + k_puff[i][1], 0, SHP_PIECE | i);
        if (t <= 5) break;
        mm6_music10_sfx_stop(SE10_EM_WOOL_ELEC);
        set_feet(o, px(o->y)); o->vx = o->vy = 0;
        step(o);
        break; }
    case SHE_CLOUDS << 4 | 5: case SHE_FALL << 4:
        en_hold(o, 3);
        sh_drop(o);
        if (floor_at(o, px(o->x))) { o->vy = 0; step(o); }
        break;
    case SHE_CLOUDS << 4 | 6: case SHE_FALL << 4 | 1:                     /* motion 2 */
        en_hold(o, t <= 4 ? 1 : 0);
        if (t > 6) go(o, mv == SHE_FALL ? SHE_THINK : SHE_REST);
        break;
    default: go(o, SHE_THINK);
    }
}
#endif

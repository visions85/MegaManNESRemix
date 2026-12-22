/* [MM10] Strike Man, the Robot Master; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
       T_STRIKE10,
#endif
#ifdef B10_MASTERS                                       /* k_master: his pictures' colours and his intro (stage MM6X_X9_MM10 + 5) */
    /* (set $2B: black, red, white, orange; his balls black, white, magenta, pink. The fall is motion 3, the landing motion 2, then motion 1 and 0: $800C3238;
     * MM6 steps these once in 4 frames while the bar fills: a quarter of MM10's ticks 20 6 10 10 6 1) */
    {MM6X_X9_MM10 + 5, T_STRIKE10, 72, 11, {1, 2, 4}, {1, 15, 14}, {0, BK, 0x22, WH, 0x23, BK, BK, BK, BK, BK, BK, BK, BK, 0x32, 0x33, 0x32},
     {0, 2, 0, 0}, {0}, 0, 9,
     {{4, 1}, {8, 1}, {1, 5}, {2, 2}, {3, 2}, {1, 3}, {2, 1}, {3, 1}, {0, 1}}},
#endif
#ifdef B10_ROWS                                          /* k_type: he is id M10(0x3FFFFF05u), what he needs besides M10(0x3FFFFF51u) up */
    {M10(0x3FFFFF05u), T_STRIKE10, 22, 22, 0x2B, "Strike Man", 28, 4, -11, {0, 0, 2 | OWN, 3 | OWN}, 0x1FE0000, 0, -1, 0},   /* (free: his balls) */
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 5, T_X}: kinds of their own (another set) loaded with his room */
#endif
#ifdef B10_CASES
    case T_STRIKE10: return ai_strike10;
#endif
#ifdef B10_CODE
/* ---- Strike Man (class 1 index $0C: record $802F7190, init $800C2F74, run $800C3148; set $2B) ----------------------
 * 28 hits, 4 by touch. Gravity $40, at most $700. A round: he looks (state 1, $800C34E8) 20 frames, then throws one ball:
 * a small hop and level (state 2, $800C371C), or from the top of an 80 px leap and down at 45 degrees (state 3, $800C3A78);
 * 12 / 10 / 8 of 16 for the hop when Mega Man is nearer than 47 / 95 / 175 px, 12 past that. 20 frames' rest (state 5, $800C4890),
 * then he is the ball himself (state 6, $800C49B4), and shots bounce off him: a leap (vy -$400 or -$600), curled up from its top on,
 * then a bounce 80 high and 32 far and one 32 high and 80 far, or (every other time, the first by chance) 48 and 96 high, both 32 far;
 * 32 px above the floor he uncurls. A wall stops him: he comes down there and then uncurls.
 * Balls (class 1 index $0D, $800C5480, run $800C5768, move $800C5980, terrain $800C5360): $480, no gravity, +-6 px probes; a level
 * one goes up at 45 degrees from its first wall; off the ceiling each flies at Mega Man (12 px below his feet), off floor and walls as
 * light does. Five bounces, the sixth ends it; damage 2 and 1 more a bounce. Shots go through them; Triple Blade ends one (and does him 4 in MM10's table: weapon id 3, his class 7).
 * MM10's Expert (Superhero Mode here) has one more move, 2, 4 or 4 of 16 (4 / 2 / 2 for the leap): state 4 ($800C3E64) leaps to the
 * room's middle, 64 px up, spins there (shots bounce) and lets out four balls 20 frames apart, two to each side, level or down, which do not
 * aim; he comes down when two are left, dizzy for 60 frames if that took over 90; while any is left he goes on as a ball. Its balls
 * fly at $500 with six bounces (these four five), and he hangs at the top of his leap 5 frames less.
 * m: SM_*. phase = move << 4 | step; balls STK_SHOT | bounces << 3 | kind (0 level, 1 down; 3 down, 4 level: state 4's), aux set once they are out. */
enum { STK_INIT, STK_LOOK, STK_HOP, STK_LEAP, STK_SPIN, STK_REST, STK_BALL, STK_SHOT = 0x80 };
enum { SM_WAY = MS_A, SM_OUT, SM_LANDED, SM_N, SM_ORDER, SM_WAIT, SM_SEED };
static int strike_rnd10(Obj *o)                           /* 0-15 (rnd alone goes with the frame count, and his rounds can take 32 times something) */
{
    uint8_t *m = sram();
    m[SM_SEED] = (uint8_t)((m[SM_SEED] * 77 + 41) ^ rnd(o));
    return m[SM_SEED] >> 4;
}
static int strike_push10(int32_t *at, int solid, int32_t edge, int most)    /* an edge going + (most > 0) or - in a block: out of it; 1 = it was */
{
    const int d = most > 0 ? (int)(edge & 0xFFF) : 0x1000 - (int)(edge & 0xFFF), m = abs(most);
    if (!solid || !d || d >= m) return 0;
    *at += most > 0 ? -d : d;
    return 1;
}
static int strike_angle10(int dx, int dy)                 /* atan2 as a byte: 0 right, $40 down */
{
    int best = 0; long most = -(1L << 40);
    for (int a = 0; a < 256; ++a) { long d = (long)dx * sin256((a << 8) + 0x4000) + (long)dy * sin256(a << 8); if (d > most) { most = d; best = a; } }
    return best;
}
static int strike_cut10(const Obj *o)                     /* a Triple Blade on it ($800C531C: weapon id 3, alone, ends a ball) */
{
    if (mm6_weapons_selected() != 58) return 0;
    for (int s = 1; s <= 7; ++s)
        if (R(O_TYPE + s) && R(O_CLASS + s) == 0xE2 && abs((R(O_XPAGE + s) << 8 | R(O_X + s)) - px(o->x)) < 11 && abs(R(O_Y + s) - px(o->y)) < 10) { MTRACE("ball %d cut\n", o->slot); return 1; }
    return 0;
}
static void strike_shot10(Obj *o)
{
    uint8_t *m = sram();
    const int kind = o->phase & 7, expert = s_mode >= 2, speed = expert ? 0x500 : 0x480, diag = 181 * speed / 256, most = expert && kind < 3 ? 6 : 5;
    int n = o->phase >> 3 & 15;
    if (!master_alive(T_STRIKE10)) { o->fate = 2; return; }
    if (strike_cut10(o)) n = 15;
    if (n > most || outside(o, 64)) { if (m[SM_OUT]) --m[SM_OUT]; o->fate = 5; return; }
    const int first = !o->aux;
    if (first) {                                                     /* (MM10 lets it wait a frame) */
        const int down = kind == 1 || kind == 3, v = down ? diag : speed;
        o->vx = o->right ? v : -v; o->vy = down ? diag : 0; o->aux = 1; o->timer = 0;
    } else { o->x += o->vx; o->y += o->vy; }
    int hit = 0;
    if (o->vy > 0) { if (strike_push10(&o->y, wall(o, px(o->x), px(o->y + 0x600)), o->y + 0x600, 0x800)) hit = 1; }
    else if (o->vy < 0) { if (strike_push10(&o->y, wall(o, px(o->x), px(o->y - 0x600)), o->y - 0x600, -0x7FF)) hit = 1; }
    if (o->vx > 0) { if (strike_push10(&o->x, con_solid(o, px(o->x + 0x600), px(o->y)), o->x + 0x600, first ? 0x1000 : 0x800)) hit |= 2; }
    else if (o->vx < 0) { if (strike_push10(&o->x, con_solid(o, px(o->x - 0x600), px(o->y)), o->x - 0x600, first ? -0x1000 : -0x7FF)) hit |= 2; }
    if (first) hit = 0;
    if (hit & 1) {
        if (kind < 3 && o->vy < 0) {
            const int a = strike_angle10(player_x() - px(o->x), player_feet() + 12 - px(o->y));
            o->vx = speed * sin256((a << 8) + 0x4000) / 256; o->vy = speed * sin256(a << 8) / 256;
            MTRACE("ball %d aims: %d %d\n", o->slot, o->vx, o->vy);
        } else o->vy = -o->vy;
    }
    if (hit & 2) {
        o->vx = -o->vx;
        if (!o->vy) { o->vx = o->vx > 0 ? diag : -diag; o->vy = kind ? diag : -diag; }
    }
    if (hit) {
        SFX10(SE10_EM_ATTACKER, SE9_LANDING, 0x24);
        ++n; o->phase += 8;
        if (n == 1 || n == most || n == 5) o->timer = 0;
        MTRACE("ball %d kind %d bounce %d at %d,%d: %d %d\n", o->slot, kind, n, px(o->x), px(o->y), o->vx, o->vy);
    }
    shot_box(o, 2 + (n > 5 ? 5 : n), 11, 10);
    static const uint8_t pic[3][4] = {{17, 19, 18, 20}, {17, 18, 19, 20}, {23, 21, 24, 22}};   /* motions $A, $B, $C: 4, 2, 2 ticks */
    en_hold(o, n >= 5 ? pic[2][o->timer / 2 & 3] : n ? pic[1][o->timer / 2 & 3] : pic[0][o->timer / 4 & 3]);
    o->timer = (o->timer + 1) & 15;
}
static void strike_throw10(Obj *o, int kind, int dir, int dx, int up)
{
    const int s = child(o, px(o->x) + dir * dx, feet(o) - up, dir > 0, STK_SHOT | kind);
    MTRACE("throws kind %d to %d from %d,%d\n", kind, dir, px(o->x) + dir * dx, feet(o) - up);
    if (s >= 0 && kind >= 3) ++sram()[SM_OUT];
}
static void strike_fall10(Obj *o) { o->y += o->vy; if (o->vy < 0x700) o->vy += 0x40; }
static int strike_land10(Obj *o)                          /* 1: on the floor */
{
    if (o->vy <= 0 || !floor_at(o, px(o->x))) return 0;
    MTRACE("lands at %d (step %d)\n", px(o->x) & 255, o->phase & 15);
    return 1;
}
static int strike_wall10(Obj *o)                          /* out of a wall 12 px ahead */
{
    const int32_t e = o->x + (o->vx > 0 ? 0xC00 : -0xC00);
    return strike_push10(&o->x, con_solid(o, px(e), px(o->y)), e, o->vx > 0 ? 0x1000 : -0x1000);
}
static void strike_bounce10(Obj *o, int second)           /* $802F74B0 how far, $802F74F0 how high */
{
    static const uint8_t k[2][2][2] = {{{32, 80}, {80, 32}}, {{32, 48}, {32, 96}}};
    const int way = sram()[SM_WAY] & 1, h = k[way][second][1], v = (int)isqrt((uint32_t)h << 15), vx = (k[way][second][0] << 16) / (8 * v);
    o->vy = -v; o->vx = o->right ? vx : -vx;
    MTRACE("bounce %d %d: %d %d\n", way, second, o->vx, o->vy);
}
static void ai_strike10(Obj *o)
{
    if (o->phase >= STK_SHOT) { strike_shot10(o); return; }
    uint8_t *m = sram();
    const int mv = o->phase >> 4, st = o->phase & 15, expert = s_mode >= 2;
    /* his box: standing, in the air, throwing; the ball and the spin (hit data $802F72F8, $802F7388): shots bounce */
    if (mv == STK_BALL && st >= 3 && st <= 5) box(o, 6, 4, 19, 20);
    else if (mv == STK_SPIN && st >= 3 && st <= 5) box(o, 6, 4, 40, 20);
    else if ((mv == STK_HOP && st == 2) || (mv == STK_LEAP && st == 3)) box(o, 1, 4, 23, 24);
    else if ((mv == STK_HOP && st == 1) || (mv == STK_LEAP && (st == 1 || st == 2 || st == 4)) || (mv == STK_BALL && (st == 2 || st == 6)) || (mv == STK_SPIN && (st == 2 || st == 6)))
        box(o, 1, 4, 20, 26);
    else box(o, 1, 4, 22, 22);
    if (en_boss_hits(o) == 2) return;
    int t = ++o->timer;
    if (o->timer > 250) o->timer = 250;
    switch (o->phase) {
    case STK_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        m[SM_WAY] = strike_rnd10(o) & 1;
        settle(o); en_hold(o, 0);
        go(o, STK_LOOK);
        break;

    case STK_LOOK << 4: {
        en_hold(o, 0);
        if (t < 21) break;
        if (m[SM_OUT]) { go(o, STK_BALL); break; }
        static const uint8_t hop[4] = {12, 10, 8, 12}, hop_x[4] = {10, 8, 2, 10}, leap_x[4] = {14, 12, 12, 14};   /* $80679B04; $802F7404 */
        const int d = abs(player_x() - px(o->x)), near = d < 47 ? 0 : d < 95 ? 1 : d < 175 ? 2 : 3, r = strike_rnd10(o);
        go(o, expert ? r < hop_x[near] ? STK_HOP : r < leap_x[near] ? STK_LEAP : STK_SPIN : r < hop[near] ? STK_HOP : STK_LEAP);
        break; }

    case STK_HOP << 4:                                     /* crouch */
        if (t == 1) en_face_player(o);
        en_hold(o, 8);
        if (t >= 11) step(o);
        break;
    case STK_HOP << 4 | 1:
        if (t == 1) { en_face_player(o); o->vy = -0x380; }
        en_hold(o, 5);
        strike_fall10(o);
        if (strike_land10(o)) { o->vy = 0; step(o); }
        break;
    case STK_HOP << 4 | 2: case STK_LEAP << 4 | 3: {         /* the throw: motion 5 */
        en_hold(o, t <= 4 ? 6 : 7);
        if (t == 1) {
            SFX10(SE10_EM_B_THROW, SE9_SHOT, 0x23);
            strike_throw10(o, mv == STK_LEAP, o->right ? 1 : -1, 17, mv == STK_LEAP ? 7 : 17);
        }
        if (t >= (mv == STK_HOP ? 16 : 15)) step(o);
        break; }
    case STK_HOP << 4 | 3:
        en_hold(o, 4);
        if (t >= 11) go(o, STK_REST);
        break;

    case STK_LEAP << 4:
        if (t == 1) en_face_player(o);
        en_hold(o, 8);
        if (t >= 10) step(o);
        break;
    case STK_LEAP << 4 | 1:
        if (t == 1) o->vy = -0x653;                       /* 80 px */
        en_hold(o, 5);
        o->y += o->vy; o->vy += 0x40;
        if (o->vy > 0) { MTRACE("top of the leap: %d\n", feet(o)); step(o); }
        break;
    case STK_LEAP << 4 | 2:                                /* he hangs there */
        en_hold(o, 5);
        if (t >= (expert ? 20 : 25)) step(o);
        break;
    case STK_LEAP << 4 | 4:
        if (t == 1) o->vy = 0;
        en_hold(o, o->vy > 0x280 ? 4 : 7);
        strike_fall10(o);
        if (strike_land10(o)) { o->vy = 0; step(o); }
        break;
    case STK_LEAP << 4 | 5:
        en_hold(o, 8);
        if (t >= 5) go(o, STK_REST);
        break;

    case STK_SPIN << 4:                                    /* to the room's middle */
        if (t == 1) o->right = px(o->x) - page_x(o) < 128;
        en_hold(o, 8);
        if (t >= 10) step(o);
        break;
    case STK_SPIN << 4 | 1:                                /* (this step is the leap's first frame) */
        o->vy = -0x680;
        o->vx = ((page_x(o) + 128) * 256 - o->x) * 256 / (0x680 * 4 + 3861);   /* (3861: the fall's time as its four Newton steps leave it, $800C4024) */
        step(o);
        /* fall through */
    case STK_SPIN << 4 | 2: {
        en_hold(o, o->vy > 0 ? 11 : 4);
        o->x += o->vx; o->y += o->vy;
        if (o->vy > 0 && feet(o) < 200 && floor_below(o, px(o->x), px(o->y)) - feet(o) < 64) {
            o->y -= o->vy; o->vx = o->vy = 0;
            SFX10(SE10_EM_STRIKE_SPIN, SE9_SAUCER, 0x23);
            m[SM_N] = m[SM_WAIT] = 0; m[SM_ORDER] = strike_rnd10(o) & 1;
            en_face_player(o);
            MTRACE("spins at %d, %d\n", px(o->x) & 255, feet(o));
            step(o);
        } else o->vy += 0x40;
        break; }
    case STK_SPIN << 4 | 3: {
        static const uint8_t kind[2][4] = {{4, 3, 3, 4}, {3, 4, 4, 3}};      /* $80679B10; the sides: $80679B18 */
        en_hold(o, 12 + t / 3 % 2);
        if (t < 20) break;
        strike_throw10(o, kind[m[SM_ORDER]][m[SM_N] & 3], (o->right ? 1 : -1) * (m[SM_N] < 2 ? -1 : 1), 8, 22);
        o->timer = 0;
        if (++m[SM_N] >= 4) step(o);
        break; }
    case STK_SPIN << 4 | 4:
        en_hold(o, 12 + t / 3 % 2);
        o->timer = t % 6;
        if (m[SM_WAIT] < 255) ++m[SM_WAIT];
        if (m[SM_OUT] <= 2) { o->vy = 0; step(o); }
        break;
    case STK_SPIN << 4 | 5: case STK_SPIN << 4 | 6:         /* down, out of the spin above $3C0 */
        if (st == 5 && o->vy > 0x3C0) step(o);
        en_hold(o, (o->phase & 15) == 6 ? 4 : 12 + t / 3 % 2);
        strike_fall10(o);
        if (strike_land10(o)) { o->vy = 0; o->phase = STK_SPIN << 4 | 7; o->timer = 0; }
        break;
    case STK_SPIN << 4 | 7:
        en_hold(o, 8);
        if (t < 20) break;
        MTRACE("the balls took %d\n", m[SM_WAIT]);
        if (m[SM_WAIT] > 90) step(o); else go(o, STK_REST);
        break;
    case STK_SPIN << 4 | 8: {                              /* dizzy: motion 9 */
        static const uint8_t pic[4] = {15, 14, 16, 14};
        if (t == 1) SFX10(SE10_EM_GROGGY, SE9_WHISTLE, 0x24);
        en_hold(o, pic[(t - 1) / 10 & 3]);
        if (t >= 60) go(o, STK_REST);
        break; }

    case STK_REST << 4:
        en_hold(o, 0);
        if (t >= 20) go(o, STK_BALL);
        break;

    case STK_BALL << 4:
        if (t == 1) { en_face_player(o); m[SM_WAY] = expert ? strike_rnd10(o) & 1 : m[SM_WAY] ^ 1; }
        en_hold(o, 8);
        if (t >= 5) step(o);
        break;
    case STK_BALL << 4 | 1:
        o->vy = m[SM_WAY] & 1 ? -0x600 : -0x400;
        step(o);
        /* fall through */
    case STK_BALL << 4 | 2:
        en_hold(o, 4);
        if (o->vy <= 0) { strike_fall10(o); break; }
        o->y -= 9 * 256;                                  /* the ball's middle is where his was */
        MTRACE("curls up at %d\n", feet(o));
        step(o);
        t = 1; o->timer = 1;
        /* fall through */
    case STK_BALL << 4 | 3:                                /* the ball: motion 6 */
        en_hold(o, 9 + t / 3 % 2);
        o->timer = t % 6;
        strike_fall10(o);
        if (strike_land10(o)) {
            SFX10(SE10_EM_BOUND, SE9_LANDING, 0x24);
            strike_bounce10(o, 0);
            m[SM_LANDED] = 0; m[SM_WAIT] = 3;
            step(o);
        }
        break;
    case STK_BALL << 4 | 4:                                /* on the floor for 2 frames, then in the air */
        en_hold(o, 9 + t / 3 % 2);
        o->timer = t % 6;
        if (m[SM_WAIT]) { --m[SM_WAIT]; if (m[SM_WAIT]) break; }
        if (m[SM_LANDED] != 1 || o->vy <= 0 || feet(o) <= floor_below(o, px(o->x), px(o->y)) - 32) {
            o->x += o->vx;
            strike_fall10(o);
            if (strike_land10(o)) {
                SFX10(SE10_EM_BOUND, SE9_LANDING, 0x24);
                strike_bounce10(o, 1);
                ++m[SM_LANDED]; m[SM_WAIT] = 3;
            }
            if (o->vx && strike_wall10(o)) { m[SM_LANDED] = 1; o->vx = 0; MTRACE("a wall stops the ball at %d\n", px(o->x) & 255); }
            if (m[SM_LANDED] != 2) break;
            o->vy = -0x480;                               /* ($800C4EE4; a wall comes first, so MM10 is not seen to get here either) */
        }
        o->phase = STK_BALL << 4 | 5;
        /* fall through */
    case STK_BALL << 4 | 5:                                /* uncurls once he falls */
        if (o->vy > 0) { o->y += 9 * 256; o->phase = STK_BALL << 4 | 6; MTRACE("uncurls at %d\n", feet(o)); }
        /* fall through */
    case STK_BALL << 4 | 6: {
        const int down = (o->phase & 15) == 6;
        en_hold(o, down ? 4 : 9 + t / 3 % 2);
        o->x += o->vx;
        strike_fall10(o);
        if (strike_land10(o)) { o->phase = STK_BALL << 4 | 7; o->timer = 0; o->vy = 0; }
        strike_wall10(o);
        break; }
    case STK_BALL << 4 | 7:
        en_hold(o, 8);
        o->vx = 0;
        if (t >= 3) go(o, STK_LOOK);
        break;
    default:
        go(o, STK_LOOK);
    }
}
#endif

/* [MM10] Solar Man, the Robot Master; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
    T_SOLAR10, T_BLAZE10,
#endif
#ifdef B10_MASTERS                                       /* k_master: his pictures' colours and his intro (stage MM6X_X9_MM10 + 7) */
    /* set $2D: 1, 5 black, 2 yellow, 3 red, 6 white. Row 2 is his fire's (set $2E: orange, cream, white), row 3 (the bar's) his own;
     * 8-10 is the sun in the intro's pictures (solar_canvas10). Intro ($800C885C): falls, 10 frames' crouch, motion 1 (7: 15 frames,
     * 8); 30 frames later the sun comes out of his crown, 1 px a frame, and grows; 50 more; the bar with motion 0.
     * Here all of it goes on while the bar fills: MM6 steps the pictures once in 4 frames then, 28 times */
    {MM6X_X9_MM10 + 7, T_SOLAR10, 72, 10, {0x11, 0x12, 0x13}, {1, 3, 2}, {0, BK, 0x33, 0x32, 0, BK, WH, 0x13, 0x21, 0x22, 0x23, 0, 0, 0, 0, 0},
     {0, 2, 3, 0}, {0}, 0, 18,
     {{2, 1}, {3, 3}, {7, 4}, {8, 7}, {9, 1}, {10, 1}, {11, 1}, {12, 1}, {13, 1}, {12, 1}, {13, 1}, {12, 1}, {13, 1}, {12, 1}, {13, 1}, {12, 1}, {13, 1}, {14, 1}}},
#endif
#ifdef B10_ROWS                                          /* k_type: he is id M10(0x3FFFFF07u), what he needs besides M10(0x3FFFFF71u) up */
    {M10(0x3FFFFF07u), T_SOLAR10, 19, 23, 0x2D, "Solar Man", 28, 4, -10, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x3FFFFF71u), T_BLAZE10, 17, 16, 0x2E, "Solar Man's sun and fire", 0x7F, 5, 0, {2 | OWN, 0, 0, 0}, 0, 0, -1, 0},
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 7, T_X}: kinds of their own (another set) loaded with his room */
    {MM6X_X9_MM10 + 7, T_BLAZE10},
#endif
#ifdef B10_CASES
    case T_SOLAR10: return ai_solar10;
    case T_BLAZE10: return ai_blaze10;
#endif
#ifdef B10_CODE
/* ---- Solar Man (class 1 index 9: record $802F7AC0, init $800C856C, run $800C8758; set $2D) -----------------------
 * 28 hits, 20 frames without hits after one, 4 by touch. Over his head he carries a sun (class 2 index $0E: record $802F7CD8,
 * init $800CA1E8, run $800CA460; set $2E), with a level 0-2 (MM10 $CE): it hurts (4, 5, 6 by level) and swallows every shot that
 * meets it; two in one round, and it grows by one (at most 2). MM10's weapon id 4 makes it one smaller instead. Its usual level
 * ($80679B90) is 1, in Superhero Mode (MM10's Hard, difficulty 3) 2. [ ] = Superhero Mode.
 *   IDLE ($800C8D40) 30 [24] frames, then a jump; with the sun below its level first CHARGE ($800C8E50): arms up 48 frames, after
 * 24 it grows, once in 11 frames, to its level. LEAN ($800C8F30), only out of IDLE ($800C8B7C; at most two without a jump): his
 * nearest shot is between them and less than 12 px above or below the line 11 px over his feet, or Mega Man is within 32 px of
 * him and 12 px of that line; he turns to him and bows 48 frames, so that the sun is in front of him; then a jump.
 *   JUMP ($800C93D0): five places, 0, +-56, +-96 px from the room's middle (pillar, floor, pillar); three jumps make a round, of
 * 1, 2 and 3 places in any order, each to a random side (back where there is no room). 8 frames' crouch; up to 90 px over the
 * middle pillars with gravity $40, $40, $28, $18 by places ($802F7CA0), down at most $700; over each place between he drops the
 * sun's likeness (a blaze of its level) and turns over for 10 frames; the last one brings a sun above its level back to it.
 * 10 frames' crouch; at the walls he turns round.
 *   A blaze ($800CABAC) falls at $300; on the floor it bursts into two waves ($800CAE48), $400 to either side, through
 * walls. 4, 5, 6 damage by level; shots go through them, weapon id 4 puts them out.
 *   [Superhero Mode, a round that ended at a wall with the sun at level 2: one time in two RAIN ($800C9C10), else ($800C9B70) the
 * next jump is over all four places. RAIN: 20 frames, arms up 20, then three blazes of level 2, one in 21 frames, straight up at
 * $400 ($800CA9DC); 48 frames after the first is over the screen it falls at $500 where Mega Man is then, the others 40 after
 * one another; they burst on the floor or 12 px over Mega Man's feet. He goes on idling (and bowing) 40 frames after the third,
 * but does not jump before all three are down.]
 * m: SO_*. phase = move << 4 | step; blazes: BZ_* | level (0-2) | 4, right: the rain's number | 8: put out. */
enum { SO_INIT, SO_IDLE, SO_CHARGE, SO_LEAN, SO_JUMP, SO_RAIN };
enum { SO_AT = MS_A, SO_TO, SO_NEXT, SO_USED, SO_LEVEL, SO_SHOTS, SO_SUN, SO_MID, SO_TURN, SO_LEANS };
enum { BZ_SUN = 0x80, BZ_DROP = 0x90, BZ_WAVE = 0xA0, BZ_UP = 0xB0, BZ_WAIT = 0xC0, BZ_RAIN = 0xD0 };
static const int8_t k_so_place[5] = {-96, -56, 0, 56, 96};                    /* $802F7C88 */
static const uint8_t k_so_ticks[3] = {4, 4, 3};
static int so_level(void) { return s_mode >= 2 ? 2 : 1; }           /* $80679B90 */
static unsigned so_rnd(const Obj *o)                                /* MM6's numbers, with where both are, his hits and the frame */
{
    uint32_t h = (uint32_t)(rnd(o) | R(0xF3) << 8 | (px(o->x) & 255) << 16) ^ (uint32_t)player_x() << 23 ^ (uint32_t)player_feet() << 12 ^ (uint32_t)o->hp << 5;
    h ^= h >> 16; h *= 0x9E3779B1u; h ^= h >> 15; h *= 0x85EBCA77u;
    return h >> 12;
}
/* the sun's place from his feet's middle, forwards and down, by motion (0 stands, 2 leaps, 3 crouches, 4 turns over, 5 bows, 6 arms
 * up, 7 begins to bow) and level ($802F7F50) */
static const int8_t k_so_sun[8][3][2] = {{{3, -28}, {3, -30}, {3, -35}}, {{-1, -28}, {-1, -30}, {-1, -35}}, {{0, -31}, {0, -33}, {0, -38}}, {{3, -27}, {3, -29}, {3, -34}},
    {{0, -23}, {0, -25}, {0, -30}}, {{22, -10}, {24, -10}, {29, -10}}, {{0, -35}, {0, -35}, {0, -35}}, {{17, -24}, {17, -24}, {17, -24}}};
/* his pictures: the set's nine, then 9-14 the intro's with the sun beside him (left of his middle: he faces left) */
static int solar_canvas10(unsigned i, uint8_t c[EB_H][EB_W])
{
    static const int8_t k_pic[6][4] = {{8, -8, -22, 0}, {8, -8, -26, 1}, {8, -8, -29, 0}, {8, -9, -29, 2}, {8, -9, -29, 3}, {0, -3, -30, 2}};
    static uint8_t sun[EB_H][EB_W];
    if (i < 9) return layout_canvas(0x2D, i, c);
    const int8_t *p = k_pic[i - 9];
    const int left = s_left, up = s_up;
    int ok = layout_canvas(0x2D, (unsigned)p[0], c);
    s_left += p[1]; s_up += p[2];
    ok = ok && layout_canvas(0x2E, (unsigned)p[3], sun);
    s_left = left; s_up = up;
    for (int y = 0; y < EB_H; ++y) for (int x = 0; x < EB_W; ++x) if (sun[y][x]) c[y][x] = (uint8_t)(sun[y][x] + 7);
    return ok;
}
/* The weapon in Mega Man's hand is water or ice, for MM10's weapon id 4 (its best against him, damage 6): Bubble Lead, Rain Flush,
 * Water Wave, Ice Slasher, MM9's Laser Trident, MM10's own Water Shield, MM7's Freeze Cracker; MM6's Blizzard Attack by its hit (v). */
static int so_water(uint8_t v)
{
    const int k = mm6_weapons_selected();
    return k == 4 || k == 24 || k == 34 || k == 45 || k == 56 || k == 59 || k == 71 || v >> 4 == 7;
}
static int so_doused(const Obj *o, uint8_t v, int w, int h)         /* a shot of such a weapon at a blaze (others go through) */
{
    if (o->phase & 8) return 1;                                     /* (so_thaw) */
    if (!so_water(v)) return 0;
    if (v && v != 0x20 && v != 0x30 && v != 0x40) return 1;
    for (int s = 1; s < FIRST_SLOT; ++s)
        if (R(O_TYPE + s) && abs(px(en_get_x(s)) - px(o->x)) < w / 2 + 6 && abs(px(en_get_y(s)) - px(o->y)) < h / 2 + 6) return 1;
    return 0;
}
static void ai_blaze10(Obj *o)
{
    static const uint8_t k_sun[3][2] = {{11, 10}, {17, 16}, {21, 23}}, k_drop[3] = {8, 13, 17}, k_low[3] = {9, 12, 17};
    static const uint8_t k_wave[3][3] = {{8, 12, 2}, {8, 25, 5}, {11, 28, 4}};    /* w, h, behind the picture's origin */
    static const uint8_t k_land[3] = {SE10_EM_BLAZE_LAND_S, SE10_EM_BLAZE_LAND, SE10_EM_BLAZE_LAND_L};
    uint8_t *m = sram();
    const uint8_t v = R(O_INBOX + o->slot);
    W(O_INBOX + o->slot, 0);
    if (!master_alive(T_SOLAR10)) { harmless(o); o->fate = 5; return; }
    int lv = o->phase & 3;
    const int rain = (o->phase & 0xF0) == BZ_RAIN;
    if ((o->phase & 0xF0) == BZ_SUN) {
        if (v && v != 0x20 && v != 0x30 && v != 0x40) {
            if (so_water(v)) { if (m[SO_LEVEL]) --m[SO_LEVEL]; m[SO_SHOTS] = 0; }
            else if (++m[SO_SHOTS] >= 2) { m[SO_SHOTS] = 0; if (m[SO_LEVEL] < 2) { ++m[SO_LEVEL]; SFX10(SE10_EM_SOLAR, SE9_SHOT, 0x23); } }
            MTRACE("sun hit $%02X: level %d, %d shots\n", v, m[SO_LEVEL], m[SO_SHOTS]);
        }
        lv = m[SO_LEVEL];
        box(o, 1, 4 + lv, k_sun[lv][0], k_sun[lv][1]);
    } else if ((o->phase & 0xF0) == BZ_UP) {
        shot_box(o, 4 + lv, k_drop[lv], k_drop[lv]);
        if (so_doused(o, v, k_drop[lv], k_drop[lv])) { harmless(o); o->fate = 5; return; }
        if (px(o->y) <= 12) {                                       /* MM10's goes on to 32 px above the screen: 10 frames up, 8 down */
            const int i = o->right | (o->phase >> 1 & 2);
            harmless(o); o->phase = BZ_WAIT | (o->phase & 7); o->y = 247 * 256; en_hold(o, 0); o->timer = 66 + 21 * i;
            return;
        }
        o->y -= 0x400;
    } else if ((o->phase & 0xF0) == BZ_WAIT) {
        harmless(o); o->phase &= 0xF7;                               /* (the small picture under the screen: $F8 would remove it) */
        if (o->timer && --o->timer) return;
        const int x = player_x(), bx = px(en_get_x(8));                 /* (he is slot 8) */
        int same = !(o->phase & 4) && !o->right && bx == x;         /* ($800CAB30: the one before it over the same place) */
        for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s)
            same |= s != o->slot && R(O_TYPE + s) && en_slot_kind(s) == T_BLAZE10 && (R(O_PHASE + s) & 0xF0) == BZ_RAIN && px(en_get_x(s)) == x;
        o->x = (x + (same ? bx > x ? 8 : -8 : 0)) * 256; o->y = 8 * 256; o->phase = BZ_RAIN | (o->phase & 7); o->timer = 0;
        MTRACE("rain %d falls at %d\n", o->right | (o->phase >> 1 & 2), px(o->x) & 255);
    } else if (rain || (o->phase & 0xF0) == BZ_DROP) {
        shot_box(o, 4 + lv, k_drop[lv], k_drop[lv]);
        if (so_doused(o, v, k_drop[lv], k_drop[lv])) { harmless(o); o->fate = 5; return; }
        o->y += rain ? 0x500 : 0x300;
        const int x = px(o->x), y = px(o->y) + k_low[lv];
        const int head = player_feet() - 12, floor = wall(o, x, y);
        if (px(o->y) > 64 && (floor || (rain && px(o->y) > head && head > 8))) {
            if (floor) o->y = ((y & ~15) - k_low[lv]) * 256;
            SFX10(k_land[lv], SE9_EXPLOSION, 0x36);
            for (int r = 0; r < 2; ++r) child(o, x + (r ? -k_wave[lv][2] : k_wave[lv][2]), px(o->y), r, BZ_WAVE | lv);
            MTRACE("blaze %d bursts at %d, %d\n", lv, x & 255, px(o->y));
            harmless(o); o->fate = 5;
            return;
        }
        if (outside(o, 32)) { o->fate = 2; return; }
    } else {
        shot_box(o, 4 + lv, k_wave[lv][0], k_wave[lv][1]);
        if (so_doused(o, v, k_wave[lv][0], k_wave[lv][1])) { harmless(o); o->fate = 5; return; }
        o->x += o->right ? 0x400 : -0x400;
        if (outside(o, 24)) { o->fate = 2; return; }
    }
    en_hold(o, ((o->phase & 0xF0) == BZ_WAVE ? 6 : 0) + 2 * lv + o->timer / k_so_ticks[lv]);
    o->timer = (o->timer + 1) % (2 * k_so_ticks[lv]);
}
static void so_thaw(void)                                           /* Ice Slasher freezes what it meets: here it puts it out (runs for a frozen one, too) */
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) {
        if (en_slot_kind(s) != T_BLAZE10 || !R(O_TYPE + s) || !mm6_weapons_mm1_frozen(s)) continue;
        mm6_weapons_mm1_freeze(s, 0);
        if (R(O_PHASE + s) == BZ_SUN) W(O_INBOX + s, 0x11); else W(O_PHASE + s, R(O_PHASE + s) | 8);
        MTRACE("ice at slot %d\n", s);
    }
}
static void so_sun(Obj *o, int motion)                              /* the sun goes where he is now (it ran before him) */
{
    uint8_t *m = sram();
    int s = m[SO_SUN], made = 0;
    if (s <= 8 || en_slot_kind(s) != T_BLAZE10 || R(O_PHASE + s) != BZ_SUN) {
        s = child_as(o, T_BLAZE10, px(o->x), px(o->y), o->right, BZ_SUN);
        m[SO_SUN] = (uint8_t)(s < 0 ? 0 : s);
        if (s < 0) return;
        made = 1;
    }
    const int8_t *at = k_so_sun[motion][m[SO_LEVEL]];
    const int32_t x = o->x + (o->right ? at[0] : -at[0]) * 256, y = o->y + (at[1] - cy_of(o)) * 256;
    W(O_XPAGE + s, x >> 16); W(O_X + s, x >> 8); W(O_XSUB + s, x); W(O_Y + s, y >> 8); W(O_YSUB + s, y);
    if (made) en_run_now(s);
}
static int so_near(const Obj *o)                                    /* $800C8B7C: he bows */
{
    int mx, my, best = 1 << 30, bx = 0, by = 0;
    const int x = px(o->x), y = feet(o) - 11;
    en_player_pos(&mx, &my);
    for (int s = 1; s < FIRST_SLOT && !so_water(0); ++s) {
        const int sx = px(en_get_x(s)), sy = px(en_get_y(s)), d = (sx - x) * (sx - x) + (sy - feet(o)) * (sy - feet(o));
        if (R(O_TYPE + s) && d < best) { best = d; bx = sx; by = sy; }
    }
    if (best < 1 << 30 && ((bx > mx && bx < x) || (bx < mx && bx > x)) && abs(by - y) < 12) return 1;
    return abs(my + HEAD - y) < 12 && abs(mx - x) < 32;
}
static int so_raining(void)
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s)
        if (R(O_TYPE + s) && en_slot_kind(s) == T_BLAZE10 && R(O_PHASE + s) >= BZ_UP) return 1;
    return 0;
}
static void so_choose(Obj *o)                                       /* the next place */
{
    uint8_t *m = sram();
    const int at = m[SO_AT], r = (int)so_rnd(o);
    int can[3], n = 0;
    for (int d = 1; d <= 3; ++d) if (!(m[SO_USED] >> d & 1) && (at + d <= 4 || at - d >= 0)) can[n++] = d;
    if (!n) { m[SO_USED] = 0; can[n++] = 1; }                       /* (cannot be: rounds end on an even place) */
    const int d = can[(r >> 4 & 0x3FF) % n];
    int to = at + (r >> 2 & 1 ? d : -d);
    if (to > 4) to -= 2 * d; else if (to < 0) to += 2 * d;
    m[SO_USED] |= (uint8_t)(1 << d); m[SO_TO] = (uint8_t)to;
}
static void so_drop(Obj *o)
{
    static const uint8_t k_se[3] = {SE10_EM_BLAZE_S, SE10_EM_BLAZE, SE10_EM_BLAZE_L};
    uint8_t *m = sram();
    child_as(o, T_BLAZE10, px(o->x), feet(o) - 5, 0, BZ_DROP | m[SO_LEVEL]);
    SFX10(k_se[m[SO_LEVEL]], SE9_SHOT, 0x23);
    MTRACE("blaze %d at place %d, x %d, y %d\n", m[SO_LEVEL], m[SO_NEXT], px(o->x) & 255, feet(o));
}
static void ai_solar10(Obj *o)
{
    static const uint8_t k_pic[8] = {0, 8, 1, 3, 4, 5, 6, 2};       /* the motions' pictures */
    static const uint8_t k_g[4] = {0x40, 0x40, 0x28, 0x18};         /* $802F7CA0 */
    uint8_t *m = sram();
    const int x0 = page_x(o), mv = o->phase >> 4;
    int mo = 0;
    so_thaw();
    if (o->phase == (SO_JUMP << 4 | 2)) box(o, 1, 4, 16, 25);
    else if (mv == SO_LEAN) box(o, 1, 4, 20, 20);
    else box(o, 1, 4, 19, 23);
    if (en_boss_hits(o) == 2) return;
    int t = ++o->timer;
    if (mv == SO_IDLE && m[SO_LEANS] < 2 && so_near(o)) { ++m[SO_LEANS]; MTRACE("bows\n"); go(o, SO_LEAN); t = o->timer = 1; }
    switch (o->phase) {
    case SO_INIT << 4: {
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        settle(o);
        const int x = px(o->x), y = 100;                          /* (over the pillars) */
        int l = x, r = x;
        while (l > x0 + 16 && !wall(o, l - 1, y)) --l;
        while (r < x0 + 240 && !wall(o, r, y)) ++r;
        m[SO_MID] = (uint8_t)((l + r) / 2 - x0);
        m[SO_AT] = m[SO_TO] = 4; m[SO_LEVEL] = (uint8_t)so_level(); o->right = 0;
        MTRACE("room %d-%d, he at %d, %d\n", l - x0, r - x0, x - x0, feet(o));
        go(o, SO_IDLE);
        break; }
    case SO_IDLE << 4:
        if (t == 1) { m[SO_SHOTS] = 0; if (m[SO_LEVEL] < so_level()) { go(o, SO_CHARGE); break; } }
        if (so_raining()) break;
        m[SO_LEANS] = 0;
        if (t >= (s_mode >= 2 ? 25 : 31)) go(o, SO_JUMP);
        break;
    case SO_CHARGE << 4:
        mo = 6;
        if ((t == 24 || t == 35) && m[SO_LEVEL] < so_level()) { ++m[SO_LEVEL]; SFX10(SE10_EM_SOLAR, SE9_SHOT, 0x23); MTRACE("sun lit\n"); }
        if (t >= 49) { mo = 0; go(o, SO_IDLE); o->timer = 1; }
        break;
    case SO_LEAN << 4:
        if (t == 2) en_face_player(o);
        mo = t < 2 || t > 48 ? 0 : t <= 5 ? 7 : 5;
        if (t >= 50) go(o, so_raining() ? SO_IDLE : SO_JUMP);
        break;
    case SO_JUMP << 4:
        if (m[SO_AT] == m[SO_TO]) so_choose(o);
        o->right = m[SO_TO] >= m[SO_AT];
        step(o);
        break;
    case SO_JUMP << 4 | 1: {
        mo = 3;
        if (t < 10) break;
        const int to = m[SO_TO], g = k_g[abs(to - m[SO_AT]) - 1];
        const int32_t x1 = (x0 + m[SO_MID] + k_so_place[to]) * 256;
        const int top = floor_below(o, x0 + m[SO_MID], 40) - 90, h0 = abs(feet(o) - top) * 256, h1 = (floor_below(o, px(x1), 40) - top) * 256;
        const int up = (int)isqrt((uint32_t)(2 * h0 * g)), time = up * 256 / g + (int)isqrt((uint32_t)(h1 * 512 / g) * 256u);   /* ($800C9250) */
        o->vx = (int)((int64_t)(x1 - o->x) * 256 / time); o->vy = -up;
        o->right = o->vx > 0;
        m[SO_NEXT] = (uint8_t)(m[SO_AT] + (o->right ? 1 : -1)); m[SO_TURN] = 0;
        MTRACE("jumps %d -> %d: vx %d vy %d g %d, %d frames\n", m[SO_AT], to, o->vx, o->vy, g, time / 256);
        o->phase = SO_JUMP << 4 | 2; o->timer = 0; }
        /* fall through: the first step up is this frame's */
    case SO_JUMP << 4 | 2: {
        const int to = m[SO_TO], dir = o->vx > 0 ? 1 : -1, x1 = x0 + m[SO_MID] + k_so_place[to], down = floor_below(o, x1, 40);
        o->y += o->vy; o->x += o->vx;
        if (o->vy < 0x700) o->vy += k_g[abs(to - m[SO_AT]) - 1];
        if (m[SO_NEXT] != to && (o->x - (x0 + m[SO_MID] + k_so_place[m[SO_NEXT]]) * 256) * dir > 0) {
            so_drop(o);
            m[SO_TURN] = 11; m[SO_NEXT] = (uint8_t)(m[SO_NEXT] + dir);
            if (m[SO_NEXT] == to && m[SO_LEVEL] > so_level()) m[SO_LEVEL] = (uint8_t)so_level();
        }
        if (m[SO_TURN]) --m[SO_TURN];
        mo = m[SO_TURN] ? 4 : 2;
        if ((o->x - x1 * 256) * dir > 0 || (o->vy > 0 && feet(o) >= down)) {
            o->x = x1 * 256; set_feet(o, down); o->vx = o->vy = 0;
            MTRACE("lands at %d, %d\n", x1 - x0, down);
            step(o);
        }
        break; }
    case SO_RAIN << 4:
        if (t < 21) break;
        mo = 6;
        for (int i = 0; i < 3; ++i) if (t == 42 + 21 * i) {
            child_as(o, T_BLAZE10, px(o->x), feet(o) - 35, i & 1, BZ_UP | 2 | (i >> 1) << 2);
            SFX10(SE10_EM_BLAZE_UP, SE9_SHOT, 0x23);
            MTRACE("rain %d thrown\n", i);
        }
        if (t >= 125) { mo = 0; go(o, SO_IDLE); }
        break;
    default:                                                        /* SO_JUMP | 3 */
        mo = 3;
        if (t == 1) { m[SO_AT] = m[SO_TO]; if (m[SO_AT] == 0 || m[SO_AT] == 4) o->right = !o->right; }
        if (t < 11) break;
        if (m[SO_USED] == 0x0E) {
            m[SO_USED] = 0;
            if (s_mode >= 2 && (m[SO_AT] == 0 || m[SO_AT] == 4)) {
                if (m[SO_LEVEL] == 2 && (so_rnd(o) & 1)) { go(o, SO_RAIN); break; }
                if (m[SO_LEVEL] == 2) m[SO_TO] = (uint8_t)(4 - m[SO_AT]);
            }
        }
        go(o, SO_IDLE);
    }
    en_hold(o, k_pic[mo]);
    so_sun(o, mo);
}
#endif

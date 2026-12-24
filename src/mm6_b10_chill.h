/* [MM10] Chill Man, the Robot Master; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
       T_CHILL10,
#endif
#ifdef B10_MASTERS                                       /* k_master: his pictures' colours and his intro (stage MM6X_X9_MM10 + 2) */
    /* (set $1D: 1 black, 2 white, 3 skin, 4 blue; his ice 14, 15 and white, which
     * is 14's here (row 3 alone: half the sprites; black stays there for the bar). The fall, the landing, motion 1: $800AEFC0) */
    {MM6X_X9_MM10 + 2, T_CHILL10, 72, 13, {1, 2, 4}, {1, 14, 15}, {0, 0x21, WH, 0x13, 0x23, BK, BK, BK, BK, BK, BK, BK, BK, BK, 0x32, 0x33},
     {0, 2, 2, 2}, {0}, 0, 9,                              /* (MM6 steps these every 4th frame while his bar fills) */
     {{9, 1}, {1, 2}, {1, 3}, {2, 2}, {3, 2}, {4, 2}, {2, 4}, {0, 1}, {0, 1}}},
#endif
#ifdef B10_ROWS                                          /* k_type: he is id M10(0x3FFFFF02u), what he needs besides M10(0x3FFFFF21u) up */
    {M10(0x3FFFFF02u), T_CHILL10, 15, 22, 0x1D, "Chill Man", 28, 4, -13, {0, 0, 2 | OWN, 3 | OWN}, 0xFFFFC000u, 0, -1, 0},   /* (free: his ice) */
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 2, T_X}: kinds of their own (another set) loaded with his room */
#endif
#ifdef B10_CASES
    case T_CHILL10: return ai_chill10;
#endif
#ifdef B10_CODE
/* ---- Chill Man (class 1 index 2: record $802F4DB0, init $800AED64, run $800AEF04; set $1D) ------------------------------
 * 28 hits. A round of his ($800AF2D8): 11 frames' rest; the leap or the dash (even odds); 11 frames' rest, in which what is left of his
 * speed slides on (x $F0/256 a frame, 0 below $40); then the Chill Spikes (2 of 3) or nothing (1 of 3); 11 frames' rest. Neither choice
 * comes 3 times running ($800AEC10, $800AEC90).
 * - Leap ($800AF8B4): 11 frames' crouch, vy -$500, gravity $40 to $700, vx |dx| / 48: he comes down a little short of Mega Man.
 * - Dash ($800AF614): 31 frames on the spot, then $280 to a wall or until Mega Man is behind him.
 * - Chill Spikes ($800AFAF0): the picture 16 frames, one straight at $300 that drops into Mega Man's 32 px column of the room (at least
 *   the next column to his own, 1-7); 11 + 11 frames; 16 frames again, one in an arc to the wall ahead (vy -$1D0, + $10 a frame).
 * MM10's Hard (difficulty byte 3, from the menu's table $8067B6F0; Superhero Mode here): spikes at $3C0, a third one like the first after
 * 11 + 11 + 16 frames, crouch 6 frames, and half of the spike rounds are the high leap ($800B0678): 27 frames up to the middle of the
 * room, and from there 5 spikes at $580 to columns 0, 2, 4, 6, 8, 16 frames apart, from the side away from Mega Man to his.
 * Spike (class $802F4DA0 - 8, init $800ADE2C, run $800AE038): 9 x 9, 2 damage, can't be shot. Mega Man hit by one is frozen: 100 frames, or
 * until Chill Man touches him ($800AE85C, $800AEB40); the spikes he has not thrown yet stay with him then. On the floor or a wall it is ice
 * ($800AE690): 121 frames, 4 damage, 2 hits, 24 px long; Mega Man, another spike or the end of its time breaks it ($800AEA7C, 2 pieces).
 * State: the stage's ice blocks have all of the stage RAM but its last two bytes (mm6_e10_chill.h): those are CH_COL and CH_HELD (frames left
 * + 1); his last choices are in aux, Mega Man's colours in the frozen spike's speeds. phase = move << 4 | step; what he throws C_*, aux = its column (0-8). */
enum { CH_INIT, CH_PLAN, CH_LEAP, CH_DASH, CH_REST, CH_SPIKES, CH_HIGH, CH_END };
enum { CH_COL = 14, CH_HELD = 15 };                          /* (aux: bits 0-1 the last move, 2 twice; 4-5 the last spikes, 6 twice) */
_Static_assert(ICE_MARK < CH_COL && CH_HELD < EN_STAGE_RAM, "the ice blocks' state");
enum { CI_LEVEL = 0x80, CI_DROP, CI_ARC, CI_AIMED, CI_FLOOR, CI_WALL, CI_PIECE, CI_HOLD };
static int ch_hard(void) { return s_mode >= 2; }
static int ch_colx(int c) { return c <= 0 ? 16 : c >= 8 ? 240 : c * 32; }                /* $802F4E00 */
/* Mega Man in ice (o, the frozen spike): its colours for his (sprite row 0), which wait in vx and vy */
static void ch_ice(Obj *o, int on)
{
    static const uint8_t ice[3] = {0x0F, 0x3C, 0x1C};
    const int is = R(0x0371) == ice[0] && R(0x0372) == ice[1] && R(0x0373) == ice[2];
    if (is == on) return;
    if (on) { o->vx = R(0x0371) | R(0x0372) << 8; o->vy = R(0x0373); }
    const uint8_t his[3] = {(uint8_t)(o->vx & 63), (uint8_t)(o->vx >> 8 & 63), (uint8_t)(o->vy & 63)};
    for (int i = 0; i < 3; ++i) W(0x0371 + i, on ? ice[i] : his[i]);
    W(0x46, 1);
}
static void ch_free(Obj *o)
{
    MTRACE("free, %d frames left\n", sram()[CH_HELD] - 1);
    sram()[CH_HELD] = 0; ch_ice(o, 0); held_input(1); o->fate = 2;
}
/* MM6's random numbers with the frame, both places and his hp mixed in (alone they gave every fight the same order) */
static unsigned ch_rnd(const Obj *o)
{
    uint32_t v = (uint32_t)rnd(o) | (uint32_t)R(0xF3) << 8 | (uint32_t)(o->x >> 4 & 0xFFF) << 16;
    v = (v ^ (uint32_t)en_get_x(0) ^ (uint32_t)o->hp << 13) * 0x9E3779B1u;
    return (v ^ v >> 15) * 0x85EBCA6Bu >> 8;
}
static void ch_break(Obj *o, const char *why)
{
    MTRACE("ice at %d,%d broken: %s\n", px(o->x) & 255, px(o->y), why);
    SFX10(SE10_EM_ICE_BREAK, SE9_EXPLOSION, 0x35);
    static const int16_t up[4] = {0x100, 0x180, 0x200, -0x80};                             /* $802F4C88 */
    for (int i = 0; i < 2; ++i) {
        int s = child(o, px(o->x), px(o->y), 0, CI_PIECE);
        if (s >= 0) { W(O_AUX + s, i); en_set_speed(s, i ? 0x80 : -0x80, -0x100 - up[ch_rnd(o) >> 2 * i & 3]); }
    }
    o->fate = 2;
}
static void ch_stick(Obj *o, int phase)
{
    SFX10(SE10_EM_ICE_STICK, SE9_LANDING, 0x3B);
    for (int s = 9; s <= LAST_SLOT; ++s) {                   /* (the ice that is there breaks; it sees this mark) */
        int p = R(O_PHASE + s);
        if (s == o->slot || en_slot_kind(s) != T_CHILL10 || (p != CI_FLOOR && p != CI_WALL)) continue;
        if (abs(px(en_get_x(s)) - px(o->x)) < 16 && abs(px(en_get_y(s)) - px(o->y)) < 12) W(O_TIMER + s, 122);
    }
    o->phase = (uint8_t)phase; o->timer = 0; o->vx = o->vy = 0; o->hp = 2;
    MTRACE("ice at %d,%d (%s)\n", px(o->x) & 255, px(o->y), phase == CI_FLOOR ? "floor" : o->right ? "right wall" : "left wall");
}
static void ch_thrown(Obj *o)
{
    uint8_t *m = sram();
    const int tick = R(0xF3) >> 2;
    if (!master_alive(T_CHILL10)) { if (o->phase == CI_HOLD) ch_free(o); o->fate = 2; return; }
    switch (o->phase) {
    case CI_PIECE:
        harmless(o); en_hold(o, 30 + (o->aux & 1));
        if (o->vy < 0x700) o->vy += 0x40;
        o->x += o->vx; o->y += o->vy;
        if (outside(o, 8)) o->fate = 2;
        return;
    case CI_HOLD:
        harmless(o); o->hidden = 1; en_hold(o, 14);
        o->x = en_get_x(0); o->y = en_get_y(0);
        if (!pl_alive() || !mm6_coop_keep()) { m[CH_HELD] = 0; ch_ice(o, 0); o->fate = 2; return; }
        if (m[CH_HELD] > 1) --m[CH_HELD];
        if (abs(px(en_get_x(8)) - px(o->x)) < 7 + 8 && abs(px(en_get_y(8)) - px(o->y)) < 9 + HEAD) { MTRACE("he has him\n"); W(0xA2, 0); ch_free(o); return; }
        if (m[CH_HELD] <= 1) { ch_free(o); return; }
        ch_ice(o, 1); held_input(0);
        return;
    case CI_FLOOR: case CI_WALL: {
        const int fl = o->phase == CI_FLOOR, w = fl ? 22 : 10, h = fl ? 10 : 24;
        en_hold(o, (fl ? 28 : 26) + (o->timer >= 4));
        box(o, 1, 4, w, h);
        if (en_take_hits(o) == 2) { o->fate = 0; ch_break(o, "shot"); return; }
        if (touches_player(o, w - 5, h - 2) && pl_alive()) { if (o->aux & 0x80) { ch_break(o, "Mega Man"); return; } o->aux |= 0x80; }   /* (a frame later: MM6's contact does the damage) */
        if (++o->timer > 121) ch_break(o, o->timer > 122 ? "another" : "time");
        return; }
    }
    /* in the air */
    shot_box(o, 2, 9, 9);
    if (o->phase == CI_AIMED && o->timer) { --o->timer; en_hold(o, 14 + tick % 3); }
    else {
        const int c = o->aux & 15, aimed = o->phase == CI_AIMED;
        en_hold(o, (aimed && c == 4 ? 23 : aimed && c > 1 && c < 7 ? 20 : 17) + tick % 3);
        if (o->phase == CI_LEVEL) {
            const int v = abs(o->vx), d = abs(page_x(o) * 256 + ch_colx(c) * 256 - o->x), f = v / 256 * 0xC00;
            if (d < f) {                                      /* $800AE48C */
                const int n = d / v, k = abs(f / v - n);
                if (n / 2) o->timer = (uint8_t)(k * 64 / (n / 2) / 4); else { o->vx = 0; o->timer = 0; }
                o->phase = CI_DROP;
            }
        } else if (o->phase == CI_DROP) {
            o->vy += 0x40 + o->timer * 4;
            if (o->vy > 0x700) o->vy = 0x700;
        } else if (o->phase == CI_ARC) o->vy += 0x10;
        o->x += o->vx;
        const int x = px(o->x), side = o->right != 0;
        if (con_solid(o, x, px(o->y))) {                     /* (thrown inside the wall too: out of it) */
            o->x = (side ? x & ~15 : (x & ~15) + 16) * 256; o->right = side;
            ch_stick(o, CI_WALL);
            return;
        }
        o->y += o->vy;
        if (o->vy > 0 && wall(o, px(o->x), px(o->y))) { o->y = (px(o->y) & ~15) * 256; o->right = 0; ch_stick(o, CI_FLOOR); return; }
        if (outside(o, 16)) { o->fate = 2; return; }
    }
    if (touches_player(o, 9, 9) && pl_alive()) {
        if (!m[CH_HELD] && !R(0xA2)) {                        /* (this frame's contact does the damage) */
            m[CH_HELD] = 101; o->phase = CI_HOLD; o->vx = o->vy = 0;
            SFX10(SE10_FREEZE, SE9_CONGEAL, 0x3B);
            MTRACE("frozen\n");
        } else if (m[CH_HELD]) o->fate = 5;
    }
}
static void ch_throw(Obj *o, int arc)
{
    const int c = arc ? (o->right ? 8 : 0) : sram()[CH_COL], v = ch_hard() ? 0x3C0 : 0x300;
    int s = child(o, px(o->x) + (o->right ? 21 : -21), feet(o) - 11, o->right, arc ? CI_ARC : CI_LEVEL);
    if (s >= 0) { W(O_AUX + s, c); en_set_speed(s, o->right ? v : -v, arc ? -0x1E0 : 0); }
    SFX10(SE10_EM_ICE_THROW, SE9_SHOT, 0x23);
    MTRACE("spike from %d to column %d%s\n", px(o->x) & 255, c, arc ? " (arc)" : "");
}
static void ch_aim(Obj *o, int clamp)                          /* the column: Mega Man's, at least the next one ahead */
{
    int mx, my; en_player_pos(&mx, &my);
    int c = abs(mx - page_x(o)) / 32, own = abs(px(o->x) + (o->right ? 21 : -21) - page_x(o)) / 32;
    if (o->right ? c <= own : c >= own) c = own + (o->right ? 1 : -1);
    if (clamp && c == 8) c = 7;
    if (clamp ? c < 1 : c < 0) c = clamp;
    sram()[CH_COL] = (uint8_t)(c > 8 ? 8 : c);
}
static int ch_wall(Obj *o)                                    /* a wall 16 px ahead: out of it */
{
    const int d = o->vx < 0 ? -1 : 1, x = px(o->x);
    if (!o->vx) return 0;
    if (keep_in(o, 16) && px(o->x) != x) return 1;
    if (!wall(o, x + d * 16, feet(o) - 8)) return 0;
    for (int i = 0; i < 16 && wall(o, px(o->x) + d * 16, feet(o) - 8); ++i) o->x -= d * 256;
    return 1;
}
static void ch_slide(Obj *o)                                  /* $800B0C24 */
{
    if (!o->vx) return;
    o->vx = o->vx * 0xF0 / 256; o->x += o->vx;
    if (abs(o->vx) < 0x40 || ch_wall(o)) o->vx = 0;
}
static int ch_choose(Obj *o, int c, int other, int sh)        /* never the same 3 times running; sh: where in aux */
{
    const int was = o->aux >> sh & 7;
    if ((was & 3) == c && was & 4) c = other;
    o->aux = (o->aux & ~(7 << sh)) | (c | ((was & 3) == c) << 2) << sh;
    return c;
}
static void ch_go(Obj *o, int move) { o->phase = (uint8_t)(move << 4); o->timer = 0; MTRACE("move %d at %d\n", move, px(o->x) & 255); }   /* (he slides on: vx stays) */
static void ai_chill10(Obj *o)
{
    if (o->phase >= 0x80) { ch_thrown(o); return; }
    uint8_t *m = sram();
    static const uint8_t run[4] = {6, 7, 8, 7};
    box(o, 1, 4, 15, 22);
    if (en_boss_hits(o) == 2) return;
    int t = ++o->timer, mx, my;
    if (o->timer > 250) o->timer = 250;
    en_player_pos(&mx, &my);
    switch (o->phase) {
    case CH_INIT << 4:
        m[CH_COL] = m[CH_HELD] = 0; o->aux = 0x33;
        settle(o); en_face_player(o); en_hold(o, 0); o->vx = o->vy = 0;
        ch_go(o, CH_PLAN);
        break;
    case CH_PLAN << 4:
        en_hold(o, 0);
        if (t == 1) en_face_player(o);
        if (t < 11) break;
        o->vx = o->vy = 0;
        { int r = ch_rnd(o) >> 3 & 1; ch_go(o, CH_LEAP + ch_choose(o, r, !r, 0)); }
        break;

    case CH_LEAP << 4:
        en_hold(o, 1);
        if (t < (ch_hard() ? 6 : 11)) break;
        o->vx = abs(mx * 256 - o->x) / 48; o->vy = -0x500;
        if (!o->right) o->vx = -o->vx;
        en_hold(o, 9); step(o);
        break;
    case CH_LEAP << 4 | 1:
        en_hold(o, 9);
        if (o->vy < 0x700) o->vy += 0x40;
        o->x += o->vx;
        if (ch_wall(o)) o->vx = 0;
        o->y += o->vy;
        if (o->vy > 0 && floor_at(o, px(o->x))) { en_hold(o, 1); o->vy = 0; ch_go(o, CH_REST); }
        break;

    case CH_DASH << 4:
        en_hold(o, 0);
        if (t == 1) en_face_player(o);
        if (t < 31) break;
        o->vx = o->right ? 0x280 : -0x280; step(o);
        break;
    case CH_DASH << 4 | 1:
        en_hold(o, run[(t - 1) / 7 & 3]);
        if (t >= 249) o->timer = 24;
        o->x += o->vx;
        if (ch_wall(o)) { o->vx = 0; ch_go(o, CH_REST); break; }
        if ((mx * 256 > o->x) != (o->right != 0)) { en_face_player(o); en_hold(o, 0); ch_go(o, CH_REST); }
        break;

    case CH_REST << 4: {
        if (t > 1) en_hold(o, 0);
        ch_slide(o);
        if (t < 11) break;
        en_face_player(o);
        int r = (int)(ch_rnd(o) % 6), hard = ch_hard(), c = r % 3 == 0 ? 2 : r % 3 == 1 && hard ? 1 : 0;
        c = ch_choose(o, c, !hard ? 2 - c : c == 0 ? (r > 2 ? 2 : 1) : c == 1 ? (r > 2 ? 2 : 0) : r > 2, 4);
        ch_go(o, c == 0 ? CH_SPIKES : c == 1 ? CH_HIGH : CH_END);
        break; }
    case CH_END << 4:                                         /* nothing (he slides to a stop first), then 11 frames */
        en_hold(o, 0);
        if (o->vx) { ch_slide(o); o->timer = 0; break; }
        if (t >= 11) ch_go(o, CH_PLAN);
        break;

    case CH_SPIKES << 4: case CH_SPIKES << 4 | 3: case CH_SPIKES << 4 | 6:   /* aims, 16 frames, throws */
        ch_slide(o);
        if (m[CH_HELD]) { o->vx = 0; ch_go(o, CH_END); break; }
        if (t == 1 && (o->phase & 15) != 3) { en_face_player(o); ch_aim(o, (o->phase & 15) == 0); }
        en_hold(o, 5);
        if (t < 16) break;
        ch_throw(o, (o->phase & 15) == 3);
        en_hold(o, 0);
        if ((o->phase & 15) == (ch_hard() ? 6 : 3)) ch_go(o, CH_END); else step(o);
        break;
    case CH_SPIKES << 4 | 1: case CH_SPIKES << 4 | 2: case CH_SPIKES << 4 | 4: case CH_SPIKES << 4 | 5:   /* 11 frames, turns, 11 frames */
        ch_slide(o);
        en_hold(o, 0);
        if (m[CH_HELD]) { o->vx = 0; ch_go(o, CH_END); break; }
        if (t < 11) break;
        if ((o->phase & 15) % 3 == 1) en_face_player(o);
        step(o);
        break;

    case CH_HIGH << 4:
        en_hold(o, 1);
        if (t < 6) break;
        o->vx = (page_x(o) + 128 - px(o->x)) * 256 / 27; o->vy = -1774;
        step(o);
        break;
    case CH_HIGH << 4 | 1:
        en_hold(o, 9);
        o->vy += 0x40;
        if (o->vy < 0) { o->x += o->vx; o->y += o->vy; break; }
        o->right = mx * 256 <= o->x; o->vx = o->vy = 0;        /* (he turns his back to Mega Man: $800B0834) */
        step(o);
        break;
    case CH_HIGH << 4 | 2: {
        en_hold(o, t <= 20 ? 10 : 11);
        if (t < 21) break;
        static const int8_t from[5][2] = {{-24, -14}, {-16, 0}, {0, 4}, {16, 0}, {24, -14}};   /* $802F4FD8 */
        const int fl = floor_below(o, px(o->x), px(o->y)), away = !o->right;   /* away: Mega Man is on the right */
        for (int k = 0; k < 5; ++k) {
            const int i = away ? k : 4 - k, c = 2 * i, x = px(o->x) + from[i][0], y = feet(o) + from[i][1];
            const int dx = page_x(o) + ch_colx(c) - x, dy = fl - (i == 0 || i == 4 ? 32 : 0) - y, d = (int)isqrt((uint32_t)(dx * dx + dy * dy));
            int s = child(o, x, y, dx > 0, CI_AIMED);
            if (s < 0) continue;
            W(O_AUX + s, c); W(O_TIMER + s, 18 * (k + 1)); en_set_speed(s, 0x580 * dx / (d ? d : 1), 0x580 * dy / (d ? d : 1));
        }
        SFX10(SE10_EM_ICE_HIGH, SE9_SHOT, 0x23);
        MTRACE("five spikes from %d,%d\n", px(o->x) & 255, feet(o));
        step(o);
        break; }
    case CH_HIGH << 4 | 3:                                    /* he hangs there while they go */
        en_hold(o, t <= 5 ? 11 : t <= 10 ? 12 : 13);
        if (t >= 97) step(o);
        break;
    case CH_HIGH << 4 | 4:
        if (o->vy < 0x700) o->vy += 0x40;
        if (o->vy == 0x280) o->right = !o->right;
        en_hold(o, o->vy > 0x240 ? 9 : 13);
        o->y += o->vy;
        if (floor_at(o, px(o->x))) { en_hold(o, 1); o->vy = 0; step(o); }
        break;
    case CH_HIGH << 4 | 5:
        en_hold(o, 1);
        if (t >= 6) { en_hold(o, 0); ch_go(o, CH_END); }
        break;
    default:
        ch_go(o, CH_PLAN);
    }
}
#endif

/* [MM10] Nitro Man, the Robot Master; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
    T_NITRO10, T_NIWHEEL10,
#endif
#ifdef B10_MASTERS                                       /* k_master: his pictures' colours and his intro (stage MM6X_X9_MM10 + 6) */
    /* (set $43: black, red, grey, white, cream (the skin's place). $800E8E14: in on his bike, back to himself, motion 1) */
    {MM6X_X9_MM10 + 6, T_NITRO10, 72, 12, {1, 2, 6}, {1, 3, 6}, {0, BK, 0x22, 0x32, BK, BK, WH, 0x13, BK, BK, BK, BK, BK, BK, BK, BK},
     {0, 2, 3, 3}, {0}, 0, 13,
     {{9, 1}, {5, 1}, {6, 1}, {5, 1}, {6, 1}, {3, 2}, {1, 1}, {0, 4}, {2, 2}, {17, 3}, {2, 2}, {17, 5}, {0, 1}}},   /* (while the bar fills MM6 steps this once in 4 frames) */
#endif
#ifdef B10_ROWS                                          /* k_type: he is id M10(0x3FFFFF06u), what he needs besides M10(0x3FFFFF61u) up */
    {M10(0x3FFFFF06u), T_NITRO10, 14, 24, 0x43, "Nitro Man", 28, 4, -12, {0, 0, 2 | OWN, 3 | OWN}, 0xC0000, 0, -1, 0},   /* (free: his dust) */
    {M10(0x3FFFFF61u), T_NIWHEEL10, 14, 14, 0x44, "MM10 Wheel Cutter (Nitro Man's)", 1, 4, 0, {3 | OWN, 0, 0, 0}, 0x3, 0, -1, 0},
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 6, T_X}: kinds of their own (another set) loaded with his room */
    {MM6X_X9_MM10 + 6, T_NIWHEEL10},
#endif
#ifdef B10_CASES
    case T_NITRO10: return ai_nitro10;
    case T_NIWHEEL10: return ai_niwheel10;
#endif
#ifdef B10_CODE
/* ---- Nitro Man (class 1 index 11: record $80303A90, init $800E8B58, run $800E8D04; set $43) ---------------------------
 * 28 hits, 20 frames without hits after one. Two moves, chosen ($800EA6D4) by Mega Man's distance: the bike 6 / 8 / 10 times
 * in 16 within 64 px / 128 px / farther, else the wheels; none more than twice running.
 * The wheels ($800EA160): arm up (frame 15) 17 frames, a wheel (16) and 31 frames' rest, the same with a second one, 31 frames.
 * The bike ($800E9464): a 40 px hop to 32 px from the room's edge away from Mega Man (gravity $40), 10 frames into a bike, 31
 * frames' revving with dust; then at $480 (Hard $600). Past Mega Man, or his braking distance (NITRO_BRAKE) from 32 px off the edge,
 * he brakes ($28 a frame, Hard $70) and comes back ($40, Hard $70, a frame faster), 0 / 1 / 2 times (4 / 6 / 6 in 16; Hard 2 / 3 / 4, 4 / 8 / 4);
 * the last run is on his back wheel, to the wall (11 px) and up it, at most $480. NITRO_BRAKE before 64 px from the top he
 * is himself again, slows down ($28) and drifts 16 px off the wall; in the air 17 frames' arm, two wheels, 17 frames, 30 more, down
 * on Mega Man's place (32 px from the edges at most), 9 frames, 31 frames.
 * Wheel Cutters (record $80303A20, $800E8134; set $44): 1 hp, 4 damage. The first falls $200 forwards, the second goes 96 px up
 * towards Mega Man; the wall's two fall 16 px to the wall and 154 px across. All bounce twice (2/3 of the speed), then roll ($20 a frame up to $3C0;
 * Hard $30, $480), up the wall likewise, and drop from the ceiling at Mega Man (at most 106 px across): that landing, or a second one, ends them.
 * Hard is difficulty byte 3, the tables' last column (2 is never chosen); his code itself only asks for Easy. Easy (no second wheel, no climb) is not here. phase = move << 4 | step; NITRO_DUST $80. */
enum { NITRO_INIT, NITRO_BIKE, NITRO_THROW, NITRO_DUST = 0x80 };
enum { NITROM_FORM = MS_A, NITROM_TURNS };                        /* NITROM_FORM: NITROF_* while he drives; NITROM_TURNS: the ones left */
enum { NITROF_RIDE, NITROF_BRAKE, NITROF_WHEELIE };
static int nitro_rnd(const Obj *o)                        /* 0-15; the plain rnd() gave the same moves from run to run */
{
    int x, y; en_player_pos(&x, &y);
    uint32_t v = (uint32_t)rnd(o) | (uint32_t)R(0xF3) << 8 | (uint32_t)R(0xE3) << 16;
    v = (v ^ (uint32_t)x * 0x9E37u ^ (uint32_t)y * 0x6D2Bu ^ (uint32_t)o->x * 0x35u ^ (uint32_t)(o->hp << 5 | R(O_HP)) * 0x2F1Du) * 0x9E3779B1u;
    v ^= v >> 15; v *= 0x85EBCA6Bu;
    return (int)(v >> 28);
}
#define NITRO_HARD (s_mode >= 2)
static int nitro_max(void) { return NITRO_HARD ? 0x600 : 0x480; }                     /* $80303C48 */
static int nitro_acc(void) { return NITRO_HARD ? 0x70 : 0x40; }                       /* $80303C58 */
static int nitro_dec(void) { return NITRO_HARD ? 0x70 : 0x28; }                       /* $80303C68 */
static int nitro_brake(void) { int d = 0; for (int v = nitro_max(); v > 0; v -= nitro_dec()) d += v - nitro_dec() / 2; return d; }   /* +$E0, 1/256 px */
static int nitro_time(int h, int g)                          /* the frames (8.8) for h (1/256 px) with g a frame */
{
    const int t = h > 0 ? (int)isqrt((uint32_t)(h * (65536 / g * 2) / 256)) << 4 : 0;
    return t ? t : 16;
}
static int nitro_fall(Obj *o)                                /* the frame's move, gravity $40; 1: on the floor */
{
    o->x += o->vx; o->y += o->vy + 0x20; o->vy += 0x40;
    if (o->vy > 0x700) o->vy = 0x700;
    return o->vy > 0 && floor_at(o, px(o->x));
}
static void nitro_wheel(const Obj *o, int how)
{
    child_as(o, T_NIWHEEL10, px(o->x) + (o->right ? 16 : -16), feet(o) - 16, o->right, 0x80 | how);
    MTRACE("wheel %d from %d, %d\n", how, px(o->x) & 255, feet(o) - 16);
}
static void nitro_choose(Obj *o)
{
    const int d = abs(player_x() - px(o->x)), bike = nitro_rnd(o) < (d <= 64 ? 6 : d <= 128 ? 8 : 10);
    const int mv = in_turn(bike ? NITRO_BIKE : NITRO_THROW, bike ? NITRO_THROW : NITRO_BIKE, 2);
    go(o, mv);
}
static void nitro_dust(Obj *o)                               /* the exhaust behind him while he revs ($800E8068; motion 14) */
{
    harmless(o);
    if (!master_alive(T_NITRO10) || R(O_PHASE + 8) != (NITRO_BIKE << 4 | 3)) { o->fate = 2; return; }
    o->x = en_get_x(8) + (o->right ? -9 : 9) * 256; o->y = en_get_y(8) + (12 + 2) * 256;
    en_hold(o, 18 + o->timer / 3);
    o->timer = (o->timer + 1) % 6;
}
static void ai_nitro10(Obj *o)
{
    static const uint8_t turns[2][16] = {{0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2}, {2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4}};   /* $80303CB0, $80303CD0 */
    if (o->phase >= NITRO_DUST) { nitro_dust(o); return; }
    uint8_t *m = sram();
    const int mv = o->phase >> 4, st = o->phase & 15, x0 = page_x(o), f3 = R(0xF3) / 3 & 1;
    if (mv != NITRO_BIKE || st < 2 || (st == 9 && o->aux) || st >= 10) box(o, 1, st == 9 ? 5 : 4, 14, 24);
    else if (st == 5 && m[NITROM_FORM] == NITROF_BRAKE) box(o, 1, 5, 18, 23);
    else if (st == 5 && m[NITROM_FORM] == NITROF_WHEELIE) box(o, 1, 5, 20, 28);
    else box(o, 1, 5, 19, 26);
    if (en_boss_hits(o) == 2) return;
    int t = ++o->timer;
    if (o->timer > 250) o->timer = 250;
    switch (o->phase) {
    case NITRO_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        settle(o); en_face_player(o); en_hold(o, 0);
        MTRACE("brakes in %d px\n", nitro_brake() / 256);
        nitro_choose(o);
        break;
    case NITRO_BIKE << 4: {                                  /* the hop away from him */
        const int time = nitro_time(40 * 256, 0x40), to = x0 + (player_x() > px(o->x) ? 32 : 224);
        en_hold(o, 1);
        o->vy = -(time * 0x40 / 256);
        o->vx = (to * 256 - o->x) * 128 / time;
        en_face_player(o);
        step(o);
        nitro_fall(o);
        break; }
    case NITRO_BIKE << 4 | 1:
        en_hold(o, 1);
        if (!nitro_fall(o)) break;
        o->vx = o->vy = 0;
        step(o); t = ++o->timer;
        /* fallthrough */
    case NITRO_BIKE << 4 | 2:                                /* into the bike (motion 8) */
        en_hold(o, t <= 6 ? 3 : 4);
        if (t < 11) break;
        step(o);
        child(o, px(o->x) + (o->right ? -9 : 9), feet(o) + 2, o->right, NITRO_DUST);
        en_hold(o, 5);
        break;
    case NITRO_BIKE << 4 | 3:                                /* revving */
        en_hold(o, 5 + f3);
        if (t >= 31) step(o);
        break;
    case NITRO_BIKE << 4 | 4:
        m[NITROM_TURNS] = turns[NITRO_HARD][nitro_rnd(o)];
        m[NITROM_FORM] = m[NITROM_TURNS] ? NITROF_RIDE : NITROF_WHEELIE;
        o->vx = o->right ? nitro_max() : -nitro_max();
        SND10(SE10_EM_BIKE);
        MTRACE("off from %d, %d turns\n", px(o->x) - x0, m[NITROM_TURNS]);
        step(o);
        /* fallthrough */
    case NITRO_BIKE << 4 | 5: {
        const int way = o->right ? 1 : -1, ax = m[NITROM_FORM] == NITROF_BRAKE ? -way * nitro_dec() : way * nitro_acc();
        o->x += o->vx + ax / 2; o->vx += ax;
        if (o->vx > nitro_max()) o->vx = nitro_max();
        if (o->vx < -nitro_max()) o->vx = -nitro_max();
        en_hold(o, (m[NITROM_FORM] == NITROF_BRAKE ? 7 : m[NITROM_FORM] == NITROF_WHEELIE ? 9 : 5) + f3);
        if (m[NITROM_FORM] == NITROF_RIDE) {
            const int past = o->right ? o->x > player_x() * 256 : o->x < player_x() * 256;
            const int edge = o->right ? o->x > (x0 + 224) * 256 - nitro_brake() : o->x < (x0 + 32) * 256 + nitro_brake();
            if ((past && abs(o->vx) == nitro_max()) || edge) {
                m[NITROM_FORM] = NITROF_BRAKE; en_hold(o, 7 + f3);
                SND10(SE10_EM_BIKE_BRAKE);
                MTRACE("brakes at %d\n", px(o->x) - x0);
            }
        } else if (m[NITROM_FORM] == NITROF_WHEELIE) {
            const int at = px(o->x) + 11 * way;
            if (at >= x0 + 16 && at < x0 + 240 && !wall(o, at, feet(o) - 1)) break;
            bl_walls(o, 11, 11);
            if (px(o->x) < x0 + 27) o->x = (x0 + 27) * 256;
            if (px(o->x) > x0 + 229) o->x = (x0 + 229) * 256;
            MTRACE("up the wall at %d\n", px(o->x) - x0);
            o->phase = NITRO_BIKE << 4 | 8; o->timer = 0; o->aux = 0;
        } else if (o->right ? o->vx < 0 : o->vx >= 0) {   /* turned round */
            o->right = !o->right;
            m[NITROM_FORM] = m[NITROM_TURNS] ? NITROF_RIDE : NITROF_WHEELIE;
            if (m[NITROM_TURNS]) --m[NITROM_TURNS];
            en_hold(o, (m[NITROM_FORM] == NITROF_WHEELIE ? 9 : 5) + f3);
            SND10(SE10_EM_BIKE);
            MTRACE("turns at %d, %d left\n", px(o->x) - x0, m[NITROM_TURNS]);
        }
        break; }
    case NITRO_BIKE << 4 | 8:
        o->vx = o->vy = 0;
        step(o);
        /* fallthrough */
    case NITRO_BIKE << 4 | 9: {                              /* up (aux 0), then himself again and slowing down (aux 1) */
        const int ay = o->aux ? nitro_dec() : -nitro_acc();
        o->x += o->vx; o->y += o->vy + ay / 2; o->vy += ay;
        if (o->vy < -nitro_max()) o->vy = -nitro_max();
        if (!o->aux) {
            en_hold(o, 11 + f3);
            if (o->y + 12 * 256 >= (16 + 64) * 256 + nitro_brake() && t < 200) break;
            o->aux = 1; o->timer = 0;
            o->right = !o->right;
            o->vx = (o->right ? 1 : -1) * 0x100000 / nitro_time(nitro_brake(), nitro_dec());
            en_hold(o, 3);
        } else {
            en_hold(o, t <= 6 ? 3 : 1);
            if (o->vy < 0) break;
            step(o);
            MTRACE("top: %d, %d\n", px(o->x) - x0, feet(o));
        }
        break; }
    case NITRO_BIKE << 4 | 10:
        en_hold(o, 13);
        o->vx = o->vy = 0;
        if (t < 17) break;
        en_hold(o, 14);
        nitro_wheel(o, 2); nitro_wheel(o, 3);
        SFX10(SE10_EM_W_CUTTER, SE9_SHOT, 0x23);
        step(o);
        break;
    case NITRO_BIKE << 4 | 11:
        en_hold(o, 14);
        if (t >= 17) step(o);
        break;
    case NITRO_BIKE << 4 | 12: {                             /* 30 frames, then down on him; aux 1: falling */
        en_hold(o, 1);
        if (t == 1) {
            const int time = nitro_time((floor_below(o, px(o->x), feet(o)) - feet(o)) * 256, 0x40);
            int to = player_x();
            if (to < x0 + 32) to = x0 + 32;
            if (to > x0 + 224) to = x0 + 224;
            o->vy = 0; o->vx = (to * 256 - o->x) * 256 / time;
            en_face_player(o);
        }
        if (t <= 30 || !nitro_fall(o)) break;
        o->vx = o->vy = 0;
        MTRACE("down at %d\n", px(o->x) - x0);
        step(o);
        en_hold(o, 2);
        break; }
    case NITRO_BIKE << 4 | 13:
        en_hold(o, t < 9 ? 2 : 0);
        if (t >= 9 + 31) nitro_choose(o);
        break;
    case NITRO_THROW << 4: case NITRO_THROW << 4 | 2:           /* the arm up */
        if (t == 1) en_face_player(o);
        en_hold(o, 15);
        if (t < 17) break;
        en_hold(o, 16);
        nitro_wheel(o, st >> 1);
        SFX10(SE10_EM_W_CUTTER, SE9_SHOT, 0x23);
        step(o);
        break;
    case NITRO_THROW << 4 | 1: case NITRO_THROW << 4 | 3:
        en_hold(o, 16);
        if (t >= 31) step(o);
        break;
    default:                                              /* NITRO_THROW | 4 */
        en_hold(o, 0);
        if (t >= 31) nitro_choose(o);
    }
}
static int nitro_wall(const Obj *o, int x, int y) { return (x & 255) < 16 || (x & 255) >= 240 || wall(o, x, y); }   /* (the door's cells are open in the map) */
/* A wheel. phase $80 | how it was thrown; aux NITROW_*; timer its picture. */
enum { NITROW_ROLL, NITROW_AIR, NITROW_CLIMB, NITROW_WAY = 3, NITROW_BOUNCE = 0x04, NITROW_BOUNCES = 0x0C, NITROW_WALL = 0x10, NITROW_FIRST = 0x20, NITROW_RIGHT = 0x40, NITROW_ON = 0x80 };
static void ai_niwheel10(Obj *o)
{
    const int how = o->phase & 3, acc = NITRO_HARD ? 0x30 : 0x20, max = NITRO_HARD ? 0x480 : 0x3C0;   /* $80303A80, $80303A70 */
    if (!master_alive(T_NITRO10)) { o->fate = 2; return; }
    box(o, 1, 4, 12, 12);
    if (en_take_hits(o) == 2) { o->fate = 5; return; }
    if (!(o->aux & NITROW_ON)) {
        const int left = (px(o->x) & 255) < 128, down = nitro_time((floor_below(o, px(o->x), px(o->y)) - px(o->y) - 6) * 256, 0x40);
        o->vy = 0;
        if (how == 0) o->vx = o->right ? 0x200 : -0x200;
        else if (how == 1) {
            const int time = nitro_time(96 * 256, 0x40), dx = player_x() * 256 - o->x;
            o->vy = -(time * 0x40 / 256);
            o->vx = (o->right ? dx < 0 : dx > 0) ? (o->right ? 0x100 : -0x100) : dx * 128 / time;   /* (behind him: $100 on) */
        } else o->vx = (how == 2 ? left ? -16 : 16 : left ? 154 : -154) * 65536 / down;
        o->aux = NITROW_ON | NITROW_AIR | 2 * NITROW_BOUNCE | NITROW_WALL | (how >= 2 ? NITROW_FIRST : 0);
    }
    const int way = o->aux & NITROW_WAY, ax = way != NITROW_ROLL ? 0 : o->aux & NITROW_RIGHT ? acc : -acc, ay = way == NITROW_AIR ? 0x40 : way == NITROW_CLIMB ? -acc : 0;
    en_hold(o, o->timer / 3);
    o->timer = (o->timer + 1) % 6;
    o->x += o->vx + ax / 2; o->vx += ax;
    if (way != NITROW_AIR) o->vx = o->vx > max ? max : o->vx < -max ? -max : o->vx;
    o->y += o->vy + ay / 2; o->vy += ay;
    if (o->vy < -max && way == NITROW_CLIMB) o->vy = -max;
    if (o->vy > 0x700) o->vy = 0x700;
    if (o->vx) {                                          /* a wall */
        const int d = o->vx > 0 ? 6 : -6;
        int hit = 0;
        while (hit < 16 && nitro_wall(o, px(o->x) + d, px(o->y))) { o->x -= d > 0 ? 256 : -256; ++hit; }
        if (hit) {
            o->vx = 0;
            if (way == NITROW_ROLL) { o->aux = (o->aux & ~NITROW_WAY) | NITROW_CLIMB; o->vy = 0; MTRACE("wheel %d climbs at %d\n", how, px(o->x) & 255); return; }
        }
    }
    if (o->vy < 0 && (px(o->y) - 6 <= 16 || wall(o, px(o->x), px(o->y) - 6))) {       /* the ceiling: off it, at him */
        while (px(o->y) < 120 && wall(o, px(o->x), px(o->y) - 6)) o->y += 256;
        const int time = nitro_time((floor_below(o, px(o->x), px(o->y)) - px(o->y)) * 256, 0x40);
        int dx = player_x() * 256 - o->x;
        dx = dx > 106 * 256 ? 106 * 256 : dx < -106 * 256 ? -106 * 256 : dx;
        o->vy = 0; o->vx = dx * 256 / time;
        o->aux = (o->aux & ~(NITROW_WAY | NITROW_WALL)) | NITROW_AIR;
        MTRACE("wheel %d drops from %d, %d\n", how, px(o->x) & 255, px(o->y));
    } else if (o->vy > 0 && wall(o, px(o->x), px(o->y) + 6)) {
        while (wall(o, px(o->x), px(o->y) + 6)) o->y -= 256;
        if (!(o->aux & NITROW_WALL)) { o->fate = 5; MTRACE("wheel %d ends at %d\n", how, px(o->x) & 255); return; }
        if (o->aux & NITROW_BOUNCES) {
            o->vy = -o->vy * 2 / 3;
            if (o->aux & NITROW_FIRST) {
                if (how == 3) o->right = !o->right;
                o->vx = o->right ? 0x100 : -0x100;
                o->aux &= ~NITROW_FIRST;
            } else o->vx = o->vx * 2 / 3;
            o->aux -= NITROW_BOUNCE;
        } else {
            SND10(SE10_EM_W_CUTTER_ROLL);
            o->vy = 0;
            o->aux = (o->aux & ~(NITROW_WAY | NITROW_RIGHT)) | NITROW_ROLL | 2 * NITROW_BOUNCE | (o->right ? NITROW_RIGHT : 0);
            o->right = !o->right;                         /* (his picture only, as MM10's) */
            MTRACE("wheel %d rolls %s from %d at %d\n", how, o->aux & NITROW_RIGHT ? "right" : "left", px(o->x) & 255, o->vx);
        }
    }
}
#undef NITRO_HARD
#endif

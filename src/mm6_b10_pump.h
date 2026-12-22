/* [MM10] Pump Man, the Robot Master; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
       T_PUMP10,
#endif
#ifdef B10_MASTERS                                       /* k_master: his pictures' colours and his intro (stage MM6X_X9_MM10 + 1) */
    /* (set $1A: 11 blue, 12 pale blue, 1 / 10 / 13 black, 9 / 14 white, 8 cyan, 15 skin; 14, his eyes' and the drops' glint, is pale where that
     * saves a sprite: in the drops. Hard's wave: 4-6 he, 16-19 it) */
    {MM6X_X9_MM10 + 1, T_PUMP10, 72, 15, {1, 11, 12}, {1, 8, 9}, {0, BK, BK, BK, BK, BK, BK, BK, 0x32, WH, BK, 0x22, 0x23, BK, OT, 0x13},
     {0, 2, 0, 3}, {0, 2, 3, 0}, 0, 11,                  /* (the fall, 8 frames of landing, motion 1: $800AC78C, $800AC818, $800AC86C; ticks / 4: MM6 steps them every 4 frames) */
     {{7, 1}, {8, 2}, {10, 3}, {11, 5}, {4, 2}, {12, 2}, {4, 2}, {12, 2}, {4, 2}, {8, 1}, {0, 1}}},
#endif
#ifdef B10_ROWS                                          /* k_type: he is id M10(0x3FFFFF01u), what he needs besides M10(0x3FFFFF11u) up */
    {M10(0x3FFFFF01u), T_PUMP10, 17, 31, 0x1A, "Pump Man", 28, 4, -15, {0, 0, 2 | OWN, 3 | OWN}, 0xFE000, 0, -1, 0},   /* (free: the drops, their burst, the wave) */
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 1, T_X}: kinds of their own (another set) loaded with his room */
#endif
#ifdef B10_CASES
    case T_PUMP10: return ai_pump10;
#endif
#ifdef B10_CODE
/* ---- Pump Man (class 1 index 1: record $802F4960, init $800AC448, run $800AC5FC; set $1A) ------------------------------
 * 28 hits, 4 by touch. Three states in turn; MM10 goes through state 1 (a frame that does nothing) between them.
 * Shield ($800ACA14): turns to Mega Man, bends to his pump (frame 1); 6 frames, and until no drop of the last shield is left;
 * then pumps (frames 2 / 3, 7 ticks each) and every 8 frames a drop comes out, 8 in all; 30 frames' rest after the last.
 * Jumps ($800ACD60): 1, 2 or 3 of them (of 16: 5, 6, 5; Hard 6, 8, 2). The same number a third time running is drawn again from
 * the other two. Each at Mega Man, gravity $40, at most $700 down: 64 px far and 80 high (vy -$653), or 48 far and 56 high (Hard 48),
 * the first at random, then the other kind (Hard: random). On the floor (frame 8) 20 frames before a far one (Hard 8) and after the
 * last, 10 before a near one. After them: drops left -> the throw, none -> a new shield.
 * Throw ($800AD310): straight up ($5C0), 10 frames in the air at the top, then the arms-up picture and 40 frames' stop while the drops
 * fly apart, down, 20 frames on the floor, a new shield.
 * Wave (Hard only: Superhero Mode here; $800AD644), after a round of 1 or 2 jumps, before the new shield: turns to Mega Man, 12 frames, then he
 * becomes a pump (frames 5, 6) and sends a wave out from 35 px before him, 13 up, and waits until it is back in him; 30 frames' rest.
 * Drops (class 4 index 6: record $802F4870, $800AB580 / $800AB66C; end $800ABBF4): round a point 18 px above his floor line, 24 px away
 * (5 px at first, +1 a frame), 4 angle steps a frame from a quarter behind him, his way round; thrown (state 1, $800AB8A4) round
 * the point he was at, 1 step and 4 px further a frame, through everything, Mega Man too, until off the screen. 8 x 8, 4 damage, 6 HP
 * (= 3 shots here), then its burst (frame 15, 6 frames); all of them burst when he is hit by weapon id 10, his weakness ($800AC3CC): here a hit
 * of 4 or more, the chart's.
 * The wave (class 4 index 7: $800ABD8C / $800ABE64, states $800ABF90 / $800AC080): 8 x 8, 8 damage, shots bounce off. $600 to the wall (6 px before it),
 * or to Mega Man ($800ABD58), then back: from Mega Man in an arc (up at $600, gravity $40, his distance in 48 frames), from the wall level at $600 (by
 * its +$CC, which nothing sets for the wall: what the object's last user left there, mostly a drop's angle; 0 would be the arc). It is in when
 * within 16 px of him and lower than 25 px up.
 * m: BPM_* (the bytes before them are the stage's, SR_*). phase = move << 4 | step; drops BPD_* | his facing, aux = angle (0 down, $40 right), vy = distance in px. */
enum { BPU_INIT, BPU_SHIELD, BPU_JUMP, BPU_THROW, BPU_WAVE };
enum { BPD_ROUND = 0x80, BPD_OUT = 0x90, BPD_WAVE = 0xA0, BPD_BACK = 0xB0, BPD_BURST = 0xF0 };
enum { BPM_N = MS_C, BPM_DONE, BPM_PREV, BPM_SAME, BPM_KIND, BPM_POP, BPM_CX, BPM_CY };
static int bpu_drops(void) { return count_parts(T_PUMP10, BPD_ROUND) - count_parts(T_PUMP10, BPD_WAVE); }
static int bpu_waves(void) { return count_parts(T_PUMP10, BPD_WAVE) - count_parts(T_PUMP10, BPD_BURST); }
static void bpu_wave(Obj *o)
{
    static const uint8_t pic[4] = {16, 19, 18, 17};
    const int s = o->phase & 1 ? 1 : -1, x0 = page_x(o), struck = R(O_INBOX + o->slot) == 0x30 || touches_player(o, 8, 8);
    if (!master_alive(T_PUMP10)) { mm6_music10_sfx_stop(SE10_EM_PUMPSLUGGER); o->fate = 2; return; }
    W(O_INBOX + o->slot, 0); box(o, 6, 8, 8, 8);
    o->right = 0;                                            /* (never mirrored: $800ABDF4) */
    if ((o->phase & 0xF0) == BPD_WAVE) {
        if (struck && pl_alive() && o->aux) {
            o->vy = -0x600; o->vx = -s * abs(o->x - en_get_x(8)) / 48; o->phase = BPD_BACK | (o->phase & 1);
            MTRACE("the wave comes back from Mega Man: %d, %d\n", o->vx, o->vy);
        } else {
            o->x += s * 0x600; o->aux = 1;
            const int x = px(o->x) - x0;
            if (x < 22 || x > 234) {
                o->x = (x0 + (x < 22 ? 22 : 234)) * 256; o->vx = -s * 0x600; o->vy = 0; o->aux = 2; o->phase = BPD_BACK | (o->phase & 1);
                MTRACE("the wave comes back from the wall\n");
            }
        }
    } else {
        o->x += o->vx; o->y += o->vy;
        if (o->aux != 2 && o->vy < 0x700) o->vy += 0x40;
        if (abs(o->x - en_get_x(8)) < 0x1000 && px(o->y) > px(en_get_y(8)) + 15 - 25) {
            mm6_music10_sfx_stop(SE10_EM_PUMPSLUGGER); o->fate = 2;
            MTRACE("the wave is in\n");
            return;
        }
        if (outside(o, 32)) { mm6_music10_sfx_stop(SE10_EM_PUMPSLUGGER); o->fate = 2; return; }
    }
    en_hold(o, pic[o->timer / 3]);
    o->timer = (o->timer + 1) % 12;
}
static void bpu_drop(Obj *o)
{
    uint8_t *m = sram();
    if (!master_alive(T_PUMP10)) { o->fate = 2; return; }
    if (o->phase == BPD_BURST) { harmless(o); en_hold(o, 15); if (++o->timer > 6) o->fate = 2; return; }
    if (o->phase >= BPD_WAVE) { bpu_wave(o); return; }
    const int s = o->phase & 1 ? 1 : -1;
    o->right = 0;                                            /* (never mirrored: $800AB5F0) */
    if (!o->vy) { o->hp = 3; o->vy = 5; o->aux = -s * 32 & 255; o->timer = 0; }
    box(o, 1, 4, 8, 8);
    if (en_take_hits(o) == 2 || m[BPM_POP]) { o->fate = 0; o->flash = 0; o->hp = 1; harmless(o); o->phase = BPD_BURST; o->timer = 1; en_hold(o, 15); return; }
    if (o->phase < BPD_OUT && R(O_PHASE + 8) == (BPU_THROW << 4 | 2)) o->phase += BPD_OUT - BPD_ROUND;
    int cx = px(en_get_x(8)), cy = px(en_get_y(8)) + 15 - 18;     /* (his k_type.cy) */
    if (o->phase < BPD_OUT) { o->aux = (o->aux + 4 * s) & 255; if (o->vy < 24) ++o->vy; }
    else { o->aux = (o->aux + s) & 255; o->vy += 4; cx = (cx & ~255) + m[BPM_CX]; cy = m[BPM_CY]; }
    o->x = cx * 256 + o->vy * sin256(o->aux << 8);
    o->y = cy * 256 + o->vy * sin256((o->aux << 8) + 0x4000);
    if (o->timer < 5) ++o->timer;
    en_hold(o, o->timer < 5 ? 13 : 14);
    if (o->phase >= BPD_OUT && outside(o, 8)) o->fate = 2;
}
static void bpu_next(Obj *o) { go(o, s_mode >= 2 && sram()[BPM_N] < 3 ? BPU_WAVE : BPU_SHIELD); }   /* ($800ACD00, $800AD2C8) */
static void bpu_fall(Obj *o) { o->y += o->vy; if (o->vy < 0x700) o->vy += 0x40; }
static void ai_pump10(Obj *o)
{
    if (o->phase >= 0x80) { bpu_drop(o); return; }
    uint8_t *m = sram();
    const int mv = o->phase >> 4, st = o->phase & 15, was = o->hp, hard = s_mode >= 2;
    if (mv == BPU_THROW && st == 2) box(o, 1, 4, 16, 38);
    else if (mv == BPU_WAVE && st == 1) box(o, 1, 4, 20, 24);
    else if (mv == BPU_SHIELD) box(o, 1, 4, 18, 30);
    else if ((mv == BPU_JUMP && st < 2) || (mv == BPU_THROW && st < 4)) box(o, 1, 4, 17, 33);
    else box(o, 1, 4, 17, 31);
    const int r = en_boss_hits(o);
    if (r == 2) return;
    if (r == 1 && was - o->hp >= 4) { m[BPM_POP] = 1; MTRACE("the shield bursts\n"); }
    const int t = ++o->timer;
    switch (o->phase) {
    case BPU_INIT << 4:
        for (int i = BPM_N; i <= BPM_CY; ++i) m[i] = 0;
        settle(o); en_face_player(o); en_hold(o, 0);
        go(o, BPU_SHIELD);
        break;
    case BPU_SHIELD << 4:
        if (t == 1) break;                                   /* (state 1) */
        if (t == 2) { en_face_player(o); m[BPM_POP] = 0; }
        en_hold(o, 1);
        if (t >= 8) { if (bpu_drops()) o->timer = 8; else step(o); }
        break;
    case BPU_SHIELD << 4 | 1:
        en_hold(o, t <= 70 ? 2 + ((t - 1) / 7 & 1) : 1);
        if (t <= 64 && t % 8 == 0) {
            if (t == 8) SFX10(SE10_EM_W_SHIELD_OP, SE9_SHOT, 0x23);        /* ($800ACBE4; Easy's is $9F) */
            m[BPM_POP] = 0;
            child(o, px(o->x), feet(o) - 18, o->right, BPD_ROUND | o->right);
        }
        if (t >= 94) go(o, BPU_JUMP);
        break;
    case BPU_JUMP << 4: {
        if (t == 1 && !o->aux) {                             /* how many */
            const int q = rnd(o), v = q & 15, q2 = q >> 4 & 1;
            int n = hard ? (v < 6 ? 1 : v < 14 ? 2 : 3) : v < 5 ? 1 : v < 11 ? 2 : 3;
            m[BPM_DONE] = 0;
            if (n == m[BPM_PREV]) ++m[BPM_SAME]; else m[BPM_SAME] = 0;
            if (m[BPM_SAME] == 2) n = n == 1 ? 2 + q2 : n == 2 ? 1 + 2 * q2 : 1 + q2;
            m[BPM_N] = m[BPM_PREV] = (uint8_t)n;
            m[BPM_KIND] = q >> 5 & 1;
            o->aux = 1;
            MTRACE("%d jumps\n", n);
        }
        const int far_ = m[BPM_KIND] ? 48 : 64, high = m[BPM_KIND] ? hard ? 48 : 56 : 80;
        en_face_player(o);
        o->vy = -(int)isqrt((uint32_t)high * 256 * 128);
        o->vx = far_ * 65536 / (8 * -o->vy);
        if (player_x() <= px(o->x)) o->vx = -o->vx;
        MTRACE("jump %d px, %d high: %d, %d\n", far_, high, o->vx, o->vy);
        step(o); }
        /* fallthrough */
    case BPU_JUMP << 4 | 1:
        en_hold(o, 7);
        o->x += o->vx;
        bpu_fall(o); keep_in(o, 9);
        if (o->vy > 0 && floor_at(o, px(o->x))) { o->vx = o->vy = 0; step(o); }
        break;
    case BPU_JUMP << 4 | 2:
        if (t == 1) {
            m[BPM_KIND] = hard ? rnd(o) >> 2 & 1 : m[BPM_KIND] ^ 1;
            ++m[BPM_DONE];
        }
        en_hold(o, 8);
        if (t < (m[BPM_DONE] == m[BPM_N] ? 20 : m[BPM_KIND] ? 10 : hard ? 8 : 20)) break;
        if (m[BPM_DONE] < m[BPM_N]) { o->phase = BPU_JUMP << 4; o->timer = 0; break; }
        if (bpu_drops()) go(o, BPU_THROW); else bpu_next(o);
        break;
    case BPU_THROW << 4:
        if (t == 1) { en_face_player(o); o->vy = -0x5C0; }
        en_hold(o, 7);
        bpu_fall(o);
        if (o->vy > 0) { o->vy = 0; step(o); }
        break;
    case BPU_THROW << 4 | 1:
        en_hold(o, 7);
        if (t < 10) break;
        m[BPM_CX] = (uint8_t)px(o->x); m[BPM_CY] = (uint8_t)(feet(o) - 18);
        step(o);
        break;
    case BPU_THROW << 4 | 2:
        if (t == 1) { SFX10(SE10_EM_W_SHIELD_ST, SE9_SHOT, 0x23); MTRACE("%d drops thrown from %d, %d\n", bpu_drops(), m[BPM_CX], m[BPM_CY]); }   /* ($800AD49C) */
        en_hold(o, 9);
        if (t >= 40) step(o);
        break;
    case BPU_THROW << 4 | 3:
        bpu_fall(o);
        en_hold(o, o->vy > 0x280 ? 7 : 9);
        if (floor_at(o, px(o->x))) { o->vy = 0; step(o); }
        break;
    case BPU_THROW << 4 | 4:
        en_hold(o, 8);
        if (t >= 20) bpu_next(o);
        break;
    case BPU_WAVE << 4:
        if (t == 1) en_face_player(o);
        en_hold(o, 4);
        if (t >= 12) step(o);
        break;
    case BPU_WAVE << 4 | 1:
        en_hold(o, t <= 4 ? 5 : 6);
        if (t == 1) {
            SFX10(SE10_EM_PUMPSLUGGER, SE9_SHOT, 0x23);          /* ($800AD778) */
            child(o, px(o->x) + (o->right ? 35 : -35), feet(o) - 13, o->right, BPD_WAVE | o->right);
        } else if (!bpu_waves()) step(o);
        break;
    case BPU_WAVE << 4 | 2:
        en_hold(o, t < 16 ? 4 : 0);
        if (t >= 30) go(o, BPU_SHIELD);
        break;
    default:
        go(o, BPU_SHIELD);
    }
}
#endif

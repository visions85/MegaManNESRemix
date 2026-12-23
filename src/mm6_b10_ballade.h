/* [MM10] Ballade, the boss of the DLC's third special stage; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
    T_BALLADE10, T_BALBOMB10,
#endif
#ifdef E10_MAPS                                          /* (the bomb's colours in the order of row 3: black, purple, white) */
    {T_BALBOMB10, 0, {0, 1, 3, 2}},
#endif
#ifdef B10_MASTERS                                       /* k_master: his pictures' colours and his intro (stage MM6X_X9_MM10 + 15) */
    /* (set $64: 1 black, 2 orange, 3 purple, 6 white, 7 cream (the skin's place). $800FEB98: he falls in motion 2 and strikes a pose, motion 4;
     * the other look's: mm6_en10x_intro_form) */
    {MM6X_X9_MM10 + 15, T_BALLADE10, 72, 15, {1, 3, 2}, {1, 3, 6}, {0, BK, 0x23, OT, BK, BK, WH, 0x13, BK, BK, BK, BK, BK, BK, BK, BK},
     {0, 2, 0, 3}, {0, 0, 2, 2}, 0, 3, {{1, 1}, {6, 1}, {7, 1}}},
#endif
#ifdef B10_ROWS                                          /* k_type: he is id M10(0x3FFFFF0Au), what he needs besides M10(0x3FFFFFC1u) up */
    {M10(0x3FFFFF0Au), T_BALLADE10, 15, 29, 0x64, "Ballade", 28, 4, -15, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x3FFFFFC1u), T_BALBOMB10, 14, 14, 0x65, "MM10 Ballade Cracker (Ballade's)", 1, 5, 0, {3, 0, 0, 0}, 0xF, 0, 0x65, 0},   /* (frame 4: it blinks) */
#endif
#ifdef B10_GUARD                                         /* {MM6X_X9_MM10 + 15, page, T_X}: made with its room */
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 15, T_X}: kinds of their own (another set) loaded with his room */
    {MM6X_X9_MM10 + 15, T_BALBOMB10},
#endif
#ifdef B10_CASES
    case T_BALLADE10: return ai_ballade10;
    case T_BALBOMB10: return ai_balbomb10;
#endif
#ifdef B10_CODE
/* ---- Ballade (class 1 index 14: record $803086A8, init $800FE944, run $800FEAC8; set $64) ----------------------------
 * Three moves, always in this order, each after 13 frames' standing ($800FEE68; he turns to Mega Man then):
 *  - 2, 3 or 4 jumps ($800FEFD8): 3 frames, a bomb where he stands (none while one of this round's is within 16 px of him), up at $6A2,
 *    gravity $40, half the way to Mega Man in 26 frames, so down on him.
 *  - a run ($800FF3CC) at $380 to the wall; one that hurts Mega Man stops there, and the jumps come again.
 *  - a throw ($800FF590): 11 frames, 5 with his arm out, the bomb; he stays so until it has gone off, and 9 frames more.
 * One time in 8 he has his other look ($800FE9A8: pictures 8-15, the horns up), for the whole fight; nothing else is different.
 * Bombs (class 3 index $1A: record $80308890, init $800FF954; set $65), 1 hp, 5 damage, blast 32 x 32, 5, for 8 frames ($800FFB78):
 *  laid ($800FFD58): 8 px over the floor, 115 frames, or until Mega Man touches it, then it blinks for 75, every 6 frames, 4 under 45, 2 under 10;
 *  thrown ($800FFE94): from 16 px before him, 12 up, level at $4C0; Mega Man or a wall sets it off. A shot sets off either.
 * Easy (a throw at $300) is not here; Hard is as Normal in all his tables. phase = move << 4 | step. */
enum { BAL_INIT, BAL_STAND, BAL_JUMP, BAL_RUN, BAL_THROW };
enum { BALM_NEXT = MS_A, BALM_JUMPS, BALM_ROUND, BALM_BOMB, BALM_HP, BALM_FORM = MS_J };   /* BALM_FORM: 1 his usual look, 2 the other (kept from his intro on) */
enum { BALB_LAID = 0x80, BALB_THROWN = 0x90, BALB_BOOM = 0xA0 };       /* BALB_LAID | the round */
static unsigned ballade_rnd10(int salt)                      /* (the plain rnd() gave the same from run to run) */
{
    int x, y; en_player_pos(&x, &y);
    uint32_t v = (uint32_t)(R(0xE1) ^ R(0xE3)) | (uint32_t)R(0xF3) << 8 | (uint32_t)R(0xE2) << 16;
    v = (v ^ (uint32_t)x * 0x9E37u ^ (uint32_t)y * 0x6D2Bu ^ (uint32_t)(salt << 5 | R(O_HP)) * 0x2F1Du) * 0x9E3779B1u;
    v ^= v >> 15; v *= 0x85EBCA6Bu;
    return v >> 16;
}
/* MM6's intro object starts (f -1), or its sprites are about to be drawn with frame f of his kind: the frame to show instead, -1 none */
int mm6_en10x_intro_form(int k, int f)
{
    uint8_t *m = sram();
    if (mm6x_x9_stage(k) != MM6X_X9_MM10 + 15) return -1;
    if (f < 0) {
        const char *qa = getenv("MM6_BALLADE_FORM");      /* QA: 1 / 2 */
        m[BALM_FORM] = (uint8_t)(qa ? atoi(qa) : ballade_rnd10(0) & 7 ? 1 : 2);
        MTRACE("ballade: look %d\n", m[BALM_FORM]);
        return -1;
    }
    if (m[BALM_FORM] != 2) return -1;
    return f == 14 ? 15 : f == 16 ? 9 : f == 17 || f == 18 ? 14 : -1;     /* (16-18: k_master's intro; motions 7 and 9) */
}
static int ballade_wall10(const Obj *o, int x, int y) { return (x & 255) < 16 || (x & 255) >= 240 || wall(o, x, y); }   /* (the door's cells are open in the map) */
static int ballade_bomb10(const Obj *o, int thrown)
{
    const int s = child_as(o, T_BALBOMB10, px(o->x) + (!thrown ? 0 : o->right ? 16 : -16), feet(o) - (thrown ? 12 : 8), o->right, thrown ? BALB_THROWN : BALB_LAID | sram()[BALM_ROUND]);
    SFX10(thrown ? SE10_EM_BALLADE_THROW : SE10_EM_BALLADE_LAY, SE9_SHOT, 0x23);
    MTRACE("ballade: bomb %s at %d, %d (slot %d)\n", thrown ? "thrown" : "laid", px(o->x) & 255, feet(o), s);
    return s;
}
static int ballade_near10(const Obj *o)                      /* one of this round's bombs is still where he stands */
{
    for (int s = 9; s <= LAST_SLOT; ++s)
        if (en_slot_kind(s) == T_BALBOMB10 && R(O_PHASE + s) == (BALB_LAID | sram()[BALM_ROUND]) && abs(en_get_x(s) - o->x) < 16 * 256) return 1;
    return 0;
}
static void ai_ballade10(Obj *o)
{
    uint8_t *m = sram();
    const int cls = spec_class10(o);
    const int mv = o->phase >> 4, look = m[BALM_FORM] == 2 ? 8 : 0;
    if (mv == BAL_JUMP && (o->phase & 15) == 1) box(o, cls, 4, 13, 27);
    else if (mv == BAL_THROW && (o->phase & 15)) box(o, cls, 4, 12, 24);
    else box(o, cls, 4, 15, 29);
    if (en_boss_hits(o) == 2) return;
    const int hurt = R(O_HP) < m[BALM_HP];
    m[BALM_HP] = R(O_HP);
    int t = ++o->timer;
    if (o->timer > 250) o->timer = 250;
    switch (o->phase) {
    case BAL_INIT << 4:
        for (int i = MS_LAST; i < MS_J; ++i) m[i] = 0;
        settle(o); en_hold(o, look);
        m[BALM_NEXT] = BAL_JUMP;
        go(o, BAL_STAND);
        break;
    case BAL_STAND << 4:
        en_hold(o, look);
        if (t == 2) en_face_player(o);
        if (t < 14) break;
        go(o, m[BALM_NEXT]);
        if (mv == BAL_STAND && m[BALM_NEXT] == BAL_JUMP) {
            m[BALM_JUMPS] = (uint8_t)(2 + ballade_rnd10(o->hp) % 3);
            m[BALM_ROUND] = (m[BALM_ROUND] + 1) & 7;
            MTRACE("ballade: %d jumps\n", m[BALM_JUMPS]);
        }
        break;
    case BAL_JUMP << 4:
        en_hold(o, look);
        if (t == 1) en_face_player(o);
        if (t < 4) break;
        if (!ballade_near10(o)) ballade_bomb10(o, 0);
        o->vy = -0x6A2;
        o->vx = abs(player_x() * 256 - o->x) / 2 / 26;
        if (!o->right) o->vx = -o->vx;
        step(o);
        /* fallthrough */
    case BAL_JUMP << 4 | 1:
        en_hold(o, look + 1);
        if (abs(o->vy) < 0x700) o->vy += 0x40;
        o->x += o->vx;
        keep_in(o, 8);
        o->y += o->vy;
        if (o->vy <= 0 || !floor_at(o, px(o->x))) break;
        MTRACE("ballade: down at %d, Mega Man at %d\n", px(o->x) & 255, player_x() & 255);
        step(o);
        break;
    case BAL_JUMP << 4 | 2:
        en_hold(o, look);
        if (t < 4) break;
        if (--m[BALM_JUMPS]) { o->phase = BAL_JUMP << 4; o->timer = 0; o->vx = o->vy = 0; break; }
        m[BALM_NEXT] = BAL_RUN;
        go(o, BAL_STAND);
        break;
    case BAL_RUN << 4: {
        static const uint8_t pic[4] = {3, 2, 3, 4};
        const int a = (t - 1) % 22;
        o->timer = a + 1;
        en_hold(o, look + pic[a < 4 ? 0 : a < 11 ? 1 : a < 15 ? 2 : 3]);
        o->x += o->right ? 0x380 : -0x380;
        const int at_wall = keep_in(o, 8);
        if (hurt && touches_player(o, 24, 32)) { MTRACE("ballade: ran into Mega Man at %d\n", px(o->x) & 255); m[BALM_NEXT] = BAL_JUMP; o->phase |= 1; o->timer = 0; }
        else if (at_wall) { m[BALM_NEXT] = BAL_THROW; o->phase |= 1; o->timer = 0; }
        break; }
    case BAL_RUN << 4 | 1:
        en_hold(o, look);
        go(o, BAL_STAND);
        break;
    case BAL_THROW << 4:
        en_hold(o, look);
        if (t >= 11) step(o);
        break;
    case BAL_THROW << 4 | 1:
        en_hold(o, look + 5);
        if (t < 6) break;
        m[BALM_BOMB] = (uint8_t)(ballade_bomb10(o, 1) + 1);
        step(o);
        break;
    case BAL_THROW << 4 | 2: {
        const int s = m[BALM_BOMB] - 1;
        en_hold(o, look + 5);
        if (s < 0 || en_slot_kind(s) != T_BALBOMB10 || R(O_PHASE + s) != BALB_THROWN) step(o);
        break; }
    case BAL_THROW << 4 | 3:
        en_hold(o, look + 5);
        if (t < 10) break;
        m[BALM_NEXT] = BAL_JUMP;
        go(o, BAL_STAND);
        break;
    default:
        go(o, BAL_STAND);
    }
}
/* A bomb. timer: its frames in this step; aux: bits 0-4 its picture's clock, $40 it has started, $80 it blinks. */
static void ai_balbomb10(Obj *o)
{
    if (o->phase == BALB_BOOM) {
        shot_box(o, 5, 32, 32); o->fs = -1;
        if (!--o->timer) o->fate = 2;
        return;
    }
    if (!master_alive(T_BALLADE10)) { o->fate = 2; return; }
    const int thrown = o->phase == BALB_THROWN, first = !(o->aux & 0x40);
    int boom = 0;
    if (first) {
        o->hp = 1; o->aux = 0x40; o->timer = 0;
        o->vx = !thrown ? 0 : o->right ? 0x4C0 : -0x4C0;
    }
    box(o, 1, 5, 13, 13);
    if (en_take_hits(o) == 2) { o->fate = 0; boom = 1; }
    const int touched = !first && pl_alive() && touches_player(o, 13, 13), clock = ((o->aux & 31) + 1) % 20;
    en_hold(o, (o->aux & 31) / 5);
    o->aux = (o->aux & 0xE0) | clock;
    if (thrown) {
        if (touched) boom = 1;
        o->x += o->vx;
        for (int i = 0; i < 16 && ballade_wall10(o, px(o->x) + (o->vx > 0 ? 8 : -8), px(o->y)); ++i) { o->x -= o->vx > 0 ? 256 : -256; boom = 1; }
    } else if (!(o->aux & 0x80)) {
        if (++o->timer >= 115 || touched) { o->aux |= 0x80; o->timer = 0; MTRACE("ballade: slot %d blinks%s\n", o->slot, touched ? " (touched)" : ""); }
    } else {
        const int left = 75 - ++o->timer;
        if (left % (left < 10 ? 2 : left < 45 ? 4 : 6) == 0) en_hold(o, 4);
        if (left <= 0) boom = 1;
    }
    if (!boom) return;
    MTRACE("ballade: slot %d goes off at %d, %d\n", o->slot, px(o->x) & 255, px(o->y));
    o->phase = BALB_BOOM; o->timer = 8; o->vx = 0;
    shot_box(o, 5, 32, 32); en_show_burst(o);
    SFX10(SE10_EM_BALLADE_BLAST, SE9_EXPLOSION, 0x27);
}
#endif

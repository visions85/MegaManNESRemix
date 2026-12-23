/* [MM10] Punk (special stage 2); included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
    T_PUNK10, T_PUCRUSH10,
#endif
#ifdef B10_MASTERS                                       /* k_master: his pictures' colours and his intro (stage MM6X_X9_MM10 + 14) */
    /* (set $61: black, orange, red, white, cream (the skin's place). Row 3 is the Screw Crusher's: 16 + a colour of set $62. $800FA714:
     * he falls as the wheel, uncurls, stands, motion 5) */
    {MM6X_X9_MM10 + 14, T_PUNK10, 72, 12, {1, 3, 2}, {17, 18, 19}, {0, BK, 0x23, OT, BK, BK, WH, 0x13, BK, BK, BK, BK, BK, BK, BK, BK},
     {0, 2, 0, 0}, {0, 0, 2, 2}, 0, 5,
     {{6, 1}, {0, 5}, {9, 4}, {0, 4}, {10, 1}}},             /* (while the bar fills MM6 steps this once in 4 frames; the fall: mm6_en9x_fall_pic) */
#endif
#ifdef B10_ROWS                                          /* k_type: he is id M10(0x3FFFFF09u), what he needs besides M10(0x3FFFFFB1u) up */
    {M10(0x3FFFFF09u), T_PUNK10, 20, 22, 0x61, "Punk", 28, 5, -12, {0, 0, 2 | OWN, 3 | OWN}, 0x1800, 0, -1, 0},   /* (free: the debris) */
    {M10(0x3FFFFFB1u), T_PUCRUSH10, 12, 12, 0x62, "MM10 Screw Crusher (Punk's)", 1, 6, 0, {3 | OWN, 0, 0, 0}, 0, 0, -1, 0},
#endif
#ifdef B10_GUARD                                         /* {MM6X_X9_MM10 + 14, page, T_X}: made with its room */
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 14, T_X}: kinds of their own (another set) loaded with his room */
    {MM6X_X9_MM10 + 14, T_PUCRUSH10},
#endif
#ifdef B10_CASES
    case T_PUNK10: return ai_punk10;
    case T_PUCRUSH10: return ai_pucrush10;
#endif
#ifdef B10_CODE
/* ---- Punk (class 1 index 13: record $80307598, init $800FA488, run $800FA604; set $61) ---------------------------------
 * 28 hits, 20 frames without hits after one. Two states that follow each other for ever; nothing in his code asks for the difficulty.
 * Jumps ($800FAB38): 2-4 times (80 px, gravity $40) on the spot, 9 frames between, 31 after the last. Falling, from 64 px above
 * the floor on, he raises his arm (motion 4), and 4 frames later throws one Screw Crusher from 30 px ahead, 24 px up. He does not turn to Mega Man.
 * The wheel ($800FAF00): curls up in 7 frames, 18 more on the floor, then hops of 32 px (vy -$400), 1 or 2 by chance, and a way to go off that
 * is not the last one's: 0 from the top of one more hop, 1 in one more hop's fall 16 px above the floor, 2 from the last landing. 8 frames there,
 * then $5C0 to the wall (12 px), off it at $80 with a hop of 32 px, uncurls at its top (9 frames), falls, 17 frames, the jumps again.
 * He turns at the wall only. Touch 5, the wheel 8 and shots bounce off it (hit data $80307650).
 * Screw Crusher (made $800FDD74 with variant 0, state $800FE07C; set $62): $480 straight at 10 or 48 px above Mega Man's feet, by chance, neither
 * more than twice running; through walls, 6 damage, shots bounce off ($803085D8). phase = move << 4 | step. */
enum { PUNK_INIT, PUNK_JUMP, PUNK_WHEEL };
enum { PUM_N = MS_A, PUM_HOW, PUM_THROWN };                /* the jumps / hops left (+$16), the way he went off (+$DC), thrown in this jump (+$17) */
static int punk_rnd(const Obj *o)                        /* 0-$7FFF (as MM10's); mixed as Nitro Man's */
{
    int x, y; en_player_pos(&x, &y);
    uint32_t v = (uint32_t)rnd(o) | (uint32_t)R(0xF3) << 8 | (uint32_t)R(0xE3) << 16;
    v = (v ^ (uint32_t)x * 0x9E37u ^ (uint32_t)y * 0x6D2Bu ^ (uint32_t)o->x * 0x35u ^ (uint32_t)(o->hp << 5 | R(O_HP)) * 0x2F1Du) * 0x9E3779B1u;
    v ^= v >> 15; v *= 0x85EBCA6Bu;
    return (int)(v >> 17);
}
static int punk_fall(Obj *o)                                 /* the frame's move up or down, gravity $40; 1: on the floor */
{
    o->y += o->vy + 0x20; o->vy += 0x40;
    if (o->vy > 0x700) o->vy = 0x700;
    return o->vy > 0 && floor_at(o, px(o->x));
}
static int punk_uncurl(int t) { return t <= 3 ? 3 : t <= 6 ? 2 : 1; }                /* motion 8 */
/* MM6's intro drops him in: as the wheel, which uncurls 112 px below the top of MM10's picture ($800FA714) */
int mm6_en9x_fall_pic(int k, int y)
{
    static const uint8_t pic[4] = {3, 2, 1, 6};
    if (mm6x_x9_stage(k) != MM6X_X9_MM10 + 14) return -1;
    y -= 16 + 112 - 12;
    return y < 0 ? 4 + (R(0xF3) >> 2 & 1) : pic[y / 6 > 3 ? 3 : y / 6];
}
static void ai_punk10(Obj *o)
{
    uint8_t *m = sram();
    const int cls = spec_class10(o);
    const int mv = o->phase >> 4, st = o->phase & 15, spin = 4 + (R(0xF3) >> 2 & 1);
    if (mv == PUNK_JUMP && st == 0) box(o, cls, 5, 20, 22);
    else if ((mv == PUNK_JUMP && st == 1) || (mv == PUNK_WHEEL && st == 8)) box(o, cls, 5, 16, 30);
    else if (mv == PUNK_WHEEL && ((st == 0 && o->timer >= 7) || (st >= 1 && st <= 7))) box(o, 6, 8, 16, 16);
    else box(o, cls, 5, 20, 22);
    if (en_boss_hits(o) == 2) return;
    int t = ++o->timer;
    if (o->timer > 250) o->timer = 250;
    switch (o->phase) {
    case PUNK_INIT << 4:
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        m[PUM_HOW] = 0xFF;
        settle(o); o->right = 0; en_hold(o, 0);
        go(o, PUNK_JUMP);
        break;

    case PUNK_JUMP << 4:
        if (!m[PUM_N]) m[PUM_N] = (uint8_t)(punk_rnd(o) % 3 + 2);
        --m[PUM_N]; m[PUM_THROWN] = 0;
        o->vy = -0x653;                                   /* 80 px */
        MTRACE("jumps at %d, %d more\n", px(o->x) & 255, m[PUM_N]);
        step(o); o->aux = 0;
        /* fallthrough */
    case PUNK_JUMP << 4 | 1:                                 /* aux: the arm's frames + 1 (motion 4) */
        if (o->aux && o->aux < 250) ++o->aux;
        if (punk_fall(o)) {
            o->vy = 0; en_hold(o, o->aux ? o->aux <= 4 ? 7 : 8 : 6);
            step(o);
            break;
        }
        if (o->vy > 0 && !o->aux && floor_below(o, px(o->x), feet(o)) - feet(o) <= 64) o->aux = 1;
        else if (o->aux == 5 && !m[PUM_THROWN]) {
            const int x = px(o->x) + (o->right ? 30 : -30), y = feet(o) - 24, b = punk_rnd(o) & 1, high = in_turn(1 + b, 2 - b, 2) - 1;
            child_as(o, T_PUCRUSH10, x, y, o->right, 0x80 | high);
            SFX10(SE10_EM_PNK_CRUSHER, SE9_SHOT, 0x23);
            m[PUM_THROWN] = 1; o->aux = 1;
            MTRACE("throws %s from %d, %d\n", high ? "high" : "low", x & 255, y);
        }
        en_hold(o, o->aux ? o->aux <= 4 ? 7 : 8 : 6);
        break;
    case PUNK_JUMP << 4 | 2:
        en_hold(o, 0);
        if (t >= (m[PUM_N] ? 9 : 31)) go(o, m[PUM_N] ? PUNK_JUMP : PUNK_WHEEL);
        break;

    case PUNK_WHEEL << 4:
        en_hold(o, t <= 3 ? 1 : t <= 6 ? 2 : t == 7 ? 3 : spin);
        if (t < 26) break;
        m[PUM_N] = (uint8_t)((punk_rnd(o) & 1) + 1);
        {
            int how = punk_rnd(o) % 3;
            if (how == m[PUM_HOW]) how = (how + 1 + (punk_rnd(o) >> 7 & 1)) % 3;      /* (MM10 draws until it is another one) */
            m[PUM_HOW] = (uint8_t)how;
        }
        o->vy = -0x400;
        MTRACE("%d hops, then way %d\n", m[PUM_N], m[PUM_HOW]);
        step(o);
        /* fallthrough */
    case PUNK_WHEEL << 4 | 1: {                              /* the hops */
        en_hold(o, spin);
        const int land = punk_fall(o), fl = floor_below(o, px(o->x), feet(o));
        if (m[PUM_HOW] < 2 && !m[PUM_N] && !land && o->vy >= 0 && (m[PUM_HOW] == 0 || feet(o) > fl - 16)) {
            if (m[PUM_HOW] == 1) set_feet(o, fl - 16);
            step(o);
        } else if (land) {
            --m[PUM_N];
            if (!m[PUM_N] && m[PUM_HOW] == 2) step(o); else o->vy = -0x400;
        }
        break; }
    case PUNK_WHEEL << 4 | 2:                                /* 8 frames, then off */
        en_hold(o, spin);
        o->vy = 0; o->vx = o->right ? 0x5C0 : -0x5C0;
        if (t < 8) break;
        SND10(SE10_EM_PNK_MOVE);
        MTRACE("off at %d, %d\n", px(o->x) & 255, feet(o));
        step(o);
        break;
    case PUNK_WHEEL << 4 | 3: {
        const int dir = o->right ? 1 : -1;
        int hit = 0;
        en_hold(o, spin);
        o->x += o->vx;
        while (hit < 16 && con_solid(o, px(o->x) + 12 * dir, px(o->y))) { o->x -= dir * 256; ++hit; }
        if (!hit) break;
        SFX10(SE10_COM_LAND, SE9_LANDING, 0x24);
        MTRACE("the wall at %d after %d\n", px(o->x) & 255, t);
        step(o);
        break; }
    case PUNK_WHEEL << 4 | 4:                                /* off the wall, turned round */
        o->right = !o->right;
        o->vx = o->right ? 0x80 : -0x80; o->vy = -0x400;
        step(o);
        /* fallthrough */
    case PUNK_WHEEL << 4 | 5:
        en_hold(o, spin);
        o->x += o->vx;
        punk_fall(o);
        if (o->vy >= 0) { o->vx = o->vy = 0; step(o); }
        break;
    case PUNK_WHEEL << 4 | 6:                                /* uncurls in the air */
        en_hold(o, punk_uncurl(t));
        if (t >= 10) { o->phase = PUNK_WHEEL << 4 | 8; o->timer = 0; en_hold(o, 6); }
        break;
    case PUNK_WHEEL << 4 | 8:
        en_hold(o, 6);
        if (punk_fall(o)) { o->vy = 0; en_hold(o, 0); step(o); }
        break;
    default:                                                 /* PUNK_WHEEL | 9 */
        en_hold(o, 0);
        if (t >= 17) { m[MS_LAST] = 0; go(o, PUNK_JUMP); }
    }
}
/* A Screw Crusher. phase $80 | how high it aims */
static void ai_pucrush10(Obj *o)
{
    if (!master_alive(T_PUNK10) || outside(o, 32)) { o->fate = 2; return; }
    W(O_INBOX + o->slot, 0);
    box(o, 6, 6, 12, 12);
    if (!o->vx && !o->vy) {
        aim_at(o, px(o->x), px(o->y), player_x(), player_feet() - (o->phase & 1 ? 48 : 10), 0x480);
        MTRACE("crusher %d: %d %d\n", o->phase & 1, o->vx, o->vy);
    }
    en_hold(o, o->timer / 4);
    o->timer = (o->timer + 1) & 7;
    o->x += o->vx; o->y += o->vy;
}
#endif

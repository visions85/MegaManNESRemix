/* [MM10] Commando Man, the Robot Master; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
    T_COMMANDO10, T_COMBOMB10,
#endif
#ifdef B10_MASTERS                                       /* k_master: his pictures' colours and his intro (stage MM6X_X9_MM10 + 3) */
    /* set $22: black, yellow, green, white (7 is not drawn). Row 3's third is his bombs' red: 16 + colour 3 of the next set, $23 */
    {MM6X_X9_MM10 + 3, T_COMMANDO10, 72, 13, {1, 3, 6}, {1, 2, 16 + 3}, {0, BK, 0x32, 0x22, 0, 0, 0x23, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 2, 0, 0}, {0}, 0, 6,                            /* (the fall, the landing's crouch 4 + 5 frames, motion 1 12 + 31, motion 0: $800B2BD8;
                                                             MM6 steps it once every 4 frames while the bar fills) */
     {{1, 1}, {2, 1}, {3, 1}, {11, 3}, {12, 8}, {0, 1}}},
#endif
#ifdef B10_ROWS                                          /* k_type: he is id M10(0x3FFFFF03u), what he needs besides M10(0x3FFFFF31u) up */
    {M10(0x3FFFFF03u), T_COMMANDO10, 30, 27, 0x22, "Commando Man", 28, 4, -13, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x3FFFFF31u), T_COMBOMB10, 10, 10, 0x23, "Commando Man's bomb", 1, 5, 0, {3, 0, 0, 1}, 0xFFF, 0, -1, 0},   /* (colours: k_map10, mm6_e10_commando.h) */
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 3, T_X}: kinds of their own (another set) loaded with his room */
    {MM6X_X9_MM10 + 3, T_COMBOMB10},
#endif
#ifdef B10_CASES
    case T_COMMANDO10: return ai_commando10;
    case T_COMBOMB10: return ai_combomb10;
#endif
#ifdef B10_CODE
/* ---- Commando Man (class 1: record $802F5220, init $800B298C, run $800B2B1C; set $22) ------------------------------
 * 28 hits. Nothing changes with his hp. $800B2FA8: turns to Mega Man, picks a move, stands 30 frames (Hard 20), does it, again;
 * the first one at once. The pick ($800B2868), of 16: hop 6, leap 6, shot 4; Hard: hop 4, leap 4, shot 2, punch 6; never one a
 * third time running. Moves 0-2 are $800B3158, 3 is $800B384C; numbers a move: $802F5278 (way, height), $806797E8 (frames n):
 * vy = -(height / n + 24 n), vx = way / 2 / n the way he looks, gravity $30, $50 where noted, up to $700.
 *  0 hop: 48 px, 64 high, n 25: vy -$4E7, vx $F5. At the top he hangs, fires a bomb at once, 10 frames later comes down; 20 rest.
 *  1 leap: 80 px, 96 high, n 39: vy -$61E, vx $106. At the top he stops, fires after 10 frames, 10 later drops straight down ($50)
 *    with his arms up; the ground shakes 20 frames, and who stands on it in the first 12 is stunned; 48 rest.
 *  2 shot: 16 frames rocking, 15 aiming, a bomb straight ahead (never turns; $240, Hard $300), 10 frames.
 *  3 punch (Hard only): after 10 frames 48 px, 48 high, n 23: vy -$43E, vx $10B, turning to Mega Man, down at $50, his fist into the
 *    floor: the leap's shaking and stun, and a flame that goes along the floor to the wall, 8 px every 7 frames; 60 rest.
 * MM10's difficulty byte: the menu writes 0 Easy, 1 Normal, 3 Hard ($8067B6F0, $801322C4), so Superhero Mode takes the 3 of each table.
 * Stage RAM 0-8 belong to the stage's own tick (mm6_e10_commando.h). timer = MM10's +$17, aux = +$16. phase = CO_* << 4 | step. */
enum { CO_INIT, CO_REST, CO_JUMP, CO_SHOT, CO_PUNCH };
enum { COM_MOVE = 9, COM_RUN, COM_CHAIN, COM_STUN, COM_HP, COM_SAFE };   /* +$E4, +$E5, +$E6; the stun's frames left, Mega Man's hp in it, his invulnerability before this frame's bombs */
enum { CB_AIM = 0x80, CB_AHEAD, CB_DOWN, CB_HIT = 0x84, CB_BOOM = 0x88, CB_FLAME = 0x90 };
static int co_hard(void) { return s_mode >= 2; }
static void co_pick(Obj *o)                                         /* $800B2868 */
{
    uint8_t *m = sram();
    const int hard = co_hard();
    int c = 0;
    uint32_t h = 0x811C9DC5u;                                        /* MM6's numbers hardly move in a fight: the frame, he and Mega Man join in */
    const uint8_t in[8] = {R(0xE0), R(0xE1), R(0xE2), R(0xE3), R(0xF3), R(O_X), R(O_X + 8), R(O_HP + 8)};
    for (int i = 0; i < 8; ++i) h = (h ^ in[i]) * 0x01000193u;
    for (;;) {
        h = (h * 0x343FDu + 0x269EC3u) & 0x7FFFFFFFu;                /* (as MM10's own) */
        const int r = h >> 16 & 15;
        c = hard ? r < 4 ? 0 : r < 8 ? 1 : r < 10 ? 2 : 3 : r < 6 ? 0 : r < 12 ? 1 : 2;
        m[COM_RUN] = c == m[COM_MOVE] ? m[COM_RUN] + 1 : 0;
        if (m[COM_RUN] < 2) break;
    }
    m[COM_MOVE] = (uint8_t)c;
    MTRACE("commando: move %d\n", c);
}
static void co_leap(Obj *o, int way, int high, int n)
{
    o->vy = -(high / n + 24 * n);
    o->vx = way / 2 / n;
    if (!o->right) o->vx = -o->vx;
    MTRACE("commando: jump %d %d from %d,%d\n", o->vx, o->vy, px(o->x) & 255, feet(o));
}
static int co_fly(Obj *o)                                           /* a frame in the air; 1: a wall (16 px to the sides) */
{
    int hit = 0;
    o->x += o->vx;
    if (o->vx) {
        const int e = px(o->x) + (o->vx > 0 ? 16 : -16);
        if (con_solid(o, e, feet(o) - 1)) { hit = 1; o->x = (int32_t)(o->vx > 0 ? (e & ~15) - 17 : (e & ~15) + 32) * 256; o->vx = 0; }
    }
    return hit;
}
static void co_quake(Obj *o, int rest)                              /* the frames after a heavy landing, timer from `rest` down */
{
    uint8_t *m = sram();
    if (o->timer > rest - 12 && !m[COM_STUN] && floor_stun()) { m[COM_STUN] = 70; m[COM_HP] = R(O_HP); no_input(0); MTRACE("commando: stun\n"); }
    W(SHAKE_Y, o->timer > rest - 20 && (o->timer & 2) ? 2 : 0);
}
static void co_fire(Obj *o, int dx, int dy, int phase)
{
    SFX10(SE10_COM_FIRE, SE9_SHOT, 0x23);
    child_as(o, T_COMBOMB10, px(o->x) + (o->right ? dx : -dx), feet(o) - 1 - dy, o->right, phase);
}
static void co_done(Obj *o) { W(SHAKE_Y, 0); o->phase = CO_REST << 4 | 3; o->timer = 0; o->vx = o->vy = 0; en_hold(o, 0); }
static void ai_commando10(Obj *o)
{
    uint8_t *m = sram();
    const int leap = m[COM_MOVE] == 1, dir = o->right ? 1 : -1;
    if (o->phase >> 4 != CO_INIT && m[COM_STUN]) {                   /* the stun ($8006A270): 69 frames, or until he is hit */
        if (!pl_alive() || (R(O_HP) < m[COM_HP] && !mm6_coop_ready())) m[COM_STUN] = 0;
        else no_input(--m[COM_STUN] == 0);
    }
    m[COM_SAFE] = R(0xA2);
    switch (o->phase) {                                              /* (MM10: two or three boxes a pose; here one round his hurt boxes) */
    case CO_JUMP << 4 | 1: case CO_JUMP << 4 | 2: box(o, 1, 4, 29, 31); break;
    case CO_JUMP << 4 | 5: box(o, 1, 4, 40, 24); break;
    case CO_SHOT << 4 | 2: case CO_SHOT << 4 | 3: case CO_JUMP << 4 | 3: box(o, 1, 4, 32, 28); break;
    case CO_PUNCH << 4 | 3: case CO_PUNCH << 4 | 4: box(o, 1, 4, 33, 27); break;
    default: box(o, 1, 4, 30, 27);
    }
    if (en_boss_hits(o) == 2) { m[COM_STUN] = 0; W(SHAKE_Y, 0); return; }
again:
    switch (o->phase) {
    case CO_INIT << 4:
        m[COM_MOVE] = 0xFF; m[COM_RUN] = m[COM_CHAIN] = m[COM_STUN] = m[COM_SAFE] = 0;
        settle(o); en_face_player(o); en_hold(o, 0); co_pick(o);
        o->timer = 0; o->phase = CO_REST << 4 | 1;
        break;
    case CO_REST << 4:
        en_face_player(o); co_pick(o);
        o->timer = co_hard() ? 20 : 30;
        ++o->phase;
        /* fall through */
    case CO_REST << 4 | 1:
        en_hold(o, 0);
        if (o->timer) --o->timer; else ++o->phase;
        break;
    case CO_REST << 4 | 2:
        o->phase = (m[COM_MOVE] < 2 ? CO_JUMP : m[COM_MOVE] == 2 ? CO_SHOT : CO_PUNCH) << 4;
        goto again;
    case CO_REST << 4 | 3:                                           /* (the rest after a move is 0 frames; Easy 30) */
        en_hold(o, 0);
        o->phase = CO_REST << 4;
        break;

    case CO_JUMP << 4:
        co_leap(o, leap ? 0x5000 : 0x3000, leap ? 0x6000 : 0x4000, leap ? 39 : 25);
        ++o->phase;
        /* fall through */
    case CO_JUMP << 4 | 1:                                           /* up */
        en_hold(o, 8);
        if (o->vy < 0x700) o->vy += 0x30;
        co_fly(o);
        o->y += o->vy;
        if (o->vy < 0) break;
        en_hold(o, 6);
        o->timer = leap ? 10 : 0;
        if (leap) o->vx = 0;
        MTRACE("commando: top at %d,%d\n", px(o->x) & 255, feet(o));
        ++o->phase;
        break;
    case CO_JUMP << 4 | 2:                                           /* hangs, then the bomb */
        en_hold(o, 6);
        if (o->timer) { --o->timer; break; }
        co_fire(o, 28, 19, CB_AIM);
        en_hold(o, 7); o->timer = 10; ++o->phase;
        break;
    case CO_JUMP << 4 | 3:
        en_hold(o, o->timer > 7 ? 7 : 6);
        if (o->timer) { --o->timer; break; }
        en_hold(o, leap ? 1 : 8); ++o->phase;
        break;
    case CO_JUMP << 4 | 4:                                           /* down */
        en_hold(o, leap ? 1 : 8);
        if (o->vy < 0x700) o->vy += leap ? 0x50 : 0x30;
        if (co_fly(o) && o->vy < 0) o->vy = 0;
        o->y += o->vy;
        if (!floor_at(o, px(o->x))) break;
        o->vx = o->vy = 0;
        if (leap) SFX10(SE10_COM_LAND, SE9_QUAKE, 0x3B);
        MTRACE("commando: lands at %d,%d\n", px(o->x) & 255, feet(o));
        en_hold(o, leap ? 2 : 13);
        o->timer = leap ? 48 : 20; ++o->phase;
        break;
    case CO_JUMP << 4 | 5:
        en_hold(o, !leap ? 13 : o->timer > 45 ? 2 : 3);
        if (!o->timer) { co_done(o); break; }
        if (leap) co_quake(o, 48);
        --o->timer;
        break;

    case CO_SHOT << 4:
        o->timer = 16; ++o->phase;
        break;
    case CO_SHOT << 4 | 1:                                           /* 8 frames each of pictures 0, 13 */
        if (!o->timer) { en_hold(o, 4); o->timer = 15; ++o->phase; break; }
        --o->timer;
        en_hold(o, o->timer && o->timer <= 8 ? 13 : 0);
        break;
    case CO_SHOT << 4 | 2:
        en_hold(o, 4);
        if (o->timer) { --o->timer; break; }
        co_fire(o, 32, 16, CB_AHEAD);
        en_hold(o, 5); o->timer = 10; ++o->phase;
        break;
    case CO_SHOT << 4 | 3:
        en_hold(o, o->timer > 7 ? 5 : 4);
        if (o->timer) --o->timer; else { en_hold(o, 0); ++o->phase; }
        break;
    case CO_SHOT << 4 | 4:
        co_done(o);
        break;

    case CO_PUNCH << 4:
        co_leap(o, 0x3000, 0x3000, 23);
        o->timer = 10; ++o->phase;
        /* fall through */
    case CO_PUNCH << 4 | 1:
        en_hold(o, 0);
        if (o->timer) --o->timer; else { en_hold(o, 1); ++o->phase; }
        break;
    case CO_PUNCH << 4 | 2:
        en_hold(o, 1);
        if (o->vy < 0x700) { en_face_player(o); o->vy += o->vy < 0 ? 0x30 : 0x50; }
        co_fly(o);
        o->y += o->vy;
        if (o->vy <= 0 || !floor_at(o, px(o->x))) break;
        o->vx = o->vy = 0;
        MTRACE("commando: lands at %d,%d\n", px(o->x) & 255, feet(o));
        en_hold(o, 9); o->timer = 60; ++o->phase;
        break;
    case CO_PUNCH << 4 | 3:
        SFX10(SE10_COM_FLAME, SE9_QUAKE, 0x3B);
        child_as(o, T_COMBOMB10, px(o->x) + 32 * dir, feet(o) - 1, o->right, CB_FLAME | 2 | (o->right ? 0 : 4) | 8);
        ++o->phase;
        /* fall through */
    default:                                                         /* CO_PUNCH, 4 */
        en_hold(o, o->timer > 57 ? 9 : 10);
        if (!o->timer) { co_done(o); break; }
        co_quake(o, 60);
        --o->timer;
    }
}
/* His bombs and their flames (class 2 index $0A, $800B3F44, run $800B41F8; set $23). A bomb has 1 hp and 5 damage, flies at $300; the
 * jumps' turn down once ($300), within 24 px of Mega Man's x. On Mega Man it blows up (32 x 32, 8 frames, 5 damage). On a wall or
 * the floor it bursts ($800B4978) into two flames that go apart along it: each makes the next, 8 px on, after 4 frames, until 10 are
 * counted (+$E6 of his: 2 for the first two, 1 each more; a wall in the way takes half of what is left). A flame lasts 8 frames,
 * four pictures, 5 damage, its box $802F5660 up. The punch's: every 6 frames, to the wall, not counted.
 * phase CB_*: CB_DOWN turned; CB_HIT | side; CB_FLAME | side (0 left wall, 1 right, 2 floor) | 4 going up / left | 8 the punch's. */
static int co_solid(const Obj *o, int x, int y) { const int x0 = CAM_X & ~255; return x < x0 + 16 || x >= x0 + 240 || wall(o, x, y); }
static void co_flame(Obj *o)
{
    static const uint8_t pic[2][4] = {{8, 11, 10, 9}, {4, 7, 6, 5}};
    static const struct { int8_t x, y; uint8_t w, h; } k_box[2][4] = {   /* (looking left) */
        {{-7, 0, 15, 8}, {-20, 0, 41, 8}, {-13, 0, 27, 8}, {-5, 0, 11, 8}}, {{0, -5, 8, 15}, {0, -20, 8, 44}, {0, -12, 8, 29}, {0, -3, 8, 11}}};
    uint8_t *m = sram();
    const int side = o->phase & 3, up = side == 2, neg = o->phase & 4, punch = o->phase & 8, t = o->timer++;
    if (t >= 8) { o->fate = 2; return; }
    if (!t) MTRACE("commando: flame %d at %d,%d\n", o->phase & 15, px(o->x) & 255, px(o->y));
    o->right = side == 0;
    en_hold(o, pic[up][t / 2]);
    /* its box is beside the object, MM6's round it: a box round it that reaches him, when he is in the real one */
    const int bx = px(o->x) + (o->right ? -k_box[up][t / 2].x : k_box[up][t / 2].x), by = px(o->y) + k_box[up][t / 2].y;
    int x, y; en_player_pos(&x, &y);
    W(O_INBOX + o->slot, 0);
    if (abs(x - bx) < k_box[up][t / 2].w / 2 + 8 && abs(y - by) < k_box[up][t / 2].h / 2 + HEAD) box(o, 0xD, 5, 2 * abs(x - px(o->x)) + 8, 2 * abs(y - px(o->y)) + 8);
    else o->cls = 0;
    if (t != (punch ? 6 : 4) || (!punch && m[COM_CHAIN] >= 10)) return;
    const int nx = px(o->x) + (up ? neg ? -8 : 8 : 0), ny = px(o->y) + (up ? 0 : neg ? -8 : 8);
    if (co_solid(o, nx, ny)) m[COM_CHAIN] = (uint8_t)(m[COM_CHAIN] + (10 - m[COM_CHAIN]) / 2);
    else { if (punch) SFX10(SE10_COM_FLAME, SE9_QUAKE, 0x3B); child(o, nx, ny, o->right, o->phase); }
    ++m[COM_CHAIN];
}
static void ai_combomb10(Obj *o)
{
    if (!master_alive(T_COMMANDO10)) { o->fate = 2; return; }
    if (o->phase >= CB_FLAME) { co_flame(o); return; }
    if (o->phase == CB_BOOM) { shot_box(o, 5, 32, 32); o->fs = -1; if (!--o->timer) o->fate = 2; return; }
    if (o->phase >= CB_HIT) {
        const int side = o->phase & 3, x = px(o->x), y = px(o->y);
        o->up = 0;
        if (o->timer) { --o->timer; return; }
        SFX10(SE10_COM_BURST, SE9_EXPLOSION, 0x27);
        sram()[COM_CHAIN] = 2;
        for (int neg = 0; neg < 2; ++neg)
            child(o, side == 0 ? x - 4 : side == 1 ? x + 4 : neg ? x - 4 : x + 4, side == 2 || !neg ? y + 4 : y - 4, 0, CB_FLAME | side | neg << 2);
        o->fate = 2;
        return;
    }
    if (!o->vx && !o->vy) {
        o->vx = o->phase == CB_AHEAD && !co_hard() ? 0x240 : 0x300;
        if (!o->right) o->vx = -o->vx;
        o->hp = 1;
    }
    box(o, 1, 5, 10, 10);
    if (en_take_hits(o) == 2) { o->fate = 5; return; }
    int x, y; en_player_pos(&x, &y);
    if (touches_player(o, 8, 8) && pl_alive() && !sram()[COM_SAFE]) {
        o->phase = CB_BOOM; o->timer = 8; o->vx = o->vy = 0; o->up = 0;
        shot_box(o, 5, 32, 32); en_show_burst(o); SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27);
        MTRACE("commando: bomb on Mega Man at %d,%d\n", px(o->x) & 255, px(o->y));
        return;
    }
    const int t = o->aux++;
    if (o->aux == 12) o->aux = 0;
    en_hold(o, (o->phase == CB_DOWN ? 2 : 0) + (t % 6 < 3));
    if (o->vx) {
        const int r = o->vx > 0;
        int e = px(o->x += o->vx) + (r ? 4 : -4);
        if (co_solid(o, e, px(o->y))) {
            for (int i = 0; i < 64 && co_solid(o, e, px(o->y)); ++i) e += r ? -1 : 1;   /* (he stands so near a wall that it may start in it) */
            o->x = (int32_t)(r ? e - 4 : e + 4) * 256;
            o->phase = CB_HIT | (o->vx > 0); o->right = !o->right; o->timer = 1; o->vx = 0;
            return;
        }
    }
    o->y += o->vy;
    if (o->phase == CB_AIM && abs(x - px(o->x)) <= 24) {
        o->phase = CB_DOWN; o->vx = 0; o->vy = 0x300; o->up = 1; o->aux = 0;
        en_hold(o, 3);
        SFX10(SE10_COM_TURN, SE9_SHOT, 0x23);
        MTRACE("commando: bomb turns at %d,%d\n", px(o->x) & 255, px(o->y));
    }
    const int e = px(o->y) + 4;
    if (co_solid(o, px(o->x), e)) { o->y = (int32_t)((e & ~15) - 5) * 256; o->phase = CB_HIT | 2; o->timer = 1; o->vx = o->vy = 0; o->up = 0; }
}
#endif

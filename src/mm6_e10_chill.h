/* [MM10] Chill Man's stage: its enemies and gimmicks (read five times by mm6_enemies9x.c: mm6_e10_all.h). */
#ifdef E10_ENUM
       T_SHIELD10, T_SHIELD10W, T_ICEBREAK10, T_BIGEYE10, T_BIGEYE10P, T_DARUMA10, T_BIRD10, T_ICEBLOCK10,
#endif
#ifdef E10_ROWS
    /* (the rows whose id ends in 1: the kind whose type record has parameter 1, another palette: build_) */
    {M10(0x01020600u), T_SHIELD10, 18, 30, 0x0A, "MM10 shield attacker", 4, 3, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {M10(0x01020601u), T_SHIELD10W, 18, 30, 0x0A, "MM10 shield attacker (water)", 4, 3, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0, 2},
    {M10(0x01020a00u), T_ICEBREAK10, 14, 20, 0x12, "MM10 ice breaker", 2, 3, -10, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0, 2},
    {M10(0x01020e00u), T_BIGEYE10, 30, 46, 0x18, "MM10 Big Eye", 12, 6, -23, {0, 0, 0, 2 | OWN}, 0x1800, 0, -1, 0},
    {M10(0x01020e01u), T_BIGEYE10P, 30, 46, 0x18, "MM10 Big Eye (pink)", 12, 6, -23, {0, 0, 0, 2 | OWN}, 0x1800, 0, -1, 0, 1},
    {M10(0x01020f00u), T_DARUMA10, 20, 15, 0x19, "MM10 snowman", 2, 3, -7, {3 | OWN, 0, 0, 0}, 0x1E, 0, 0, 26},
    {M10(0x01050200u), T_ICEBLOCK10, 8, 8, 0x11, "MM10 ice block", 0x7F, 0, 0, {0, 0, 0, 3}, 0, 0, -1, 0},   /* (01050201-4, 10050208: type_of; its pieces, the block is the map's) */
    {M10(0x01022401u), T_BIRD10, 26, 12, 0x66, "MM10 egg bird", 1, 3, 0, {1, 0, 1, 2 | OWN}, 0, 0, -1, 0},
    {M10(0x01022400u), T_BIRD10, 26, 12, 0x66, "MM10 egg bird", 1, 3, 0, {1, 0, 1, 2 | OWN}, 0, 0, -1, 0},   /* [E10] BIRD_RIGHT: the same object ($80100E08) */
#endif
#ifdef E10_CASES
    case T_SHIELD10: case T_SHIELD10W: return ai_shield10;
    case T_ICEBREAK10: return ai_icebreak10;
    case T_BIGEYE10: case T_BIGEYE10P: return ai_bigeye10;
    case T_DARUMA10: return ai_daruma10;
    case T_BIRD10: return ai_bird10;
    case T_ICEBLOCK10: return ai_iceblock10;
#endif
#ifdef E10_TICK
    case 2: tick_chill(k); break;
#endif
#ifdef E10_CODE
static int in_front10(const Obj *o) { return (player_x() >= px(o->x)) == !!o->right; }
/* a child still there: its slot runs the kind, in a phase of lo .. hi (0 = gone) */
static int alive10(const Obj *o, int slot, int lo, int hi)
{
    return slot >= FIRST_SLOT && slot <= LAST_SLOT && en_slot_kind(slot) == o->kd->type && R(O_PHASE + slot) >= lo && R(O_PHASE + slot) <= hi;
}
static void chill_fall10(Obj *o) { o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40; }
/* it came down on (x, feet y): ice blocks under it (reach: from their left edge) crack */
static void chill_land10(const Obj *o, int reach);

/* Ice blocks (ICE_BLOCK 01050201-4 and, as an object only, 10050208; class 5 index 2, $802F3280, init $800A0634, run $800A0AE0, break
 * $800A0D54, contacts $800A02A8; pieces $8009FF38, set $11). 61 blocks of 32 x 32 px in the map (blocks $100-$103, solid ice). A block cracks
 * (blocks $104-$107, sound $B5), and cracked it breaks (sound $B6, its variant's other cells, four pieces), when: Mega Man lands
 * on it from the air (feet within 4 px of its top, up to 6 px beside it), an ice breaker or Big Eye lands on it, a shot hits
 * it (used up). It breaks 10 frames after a landing, at once when shot; an explosive (weapons 3, 8, $D) breaks a whole one at once.
 * Broken blocks stay so until the stage starts again (a restart too).
 * Here: switch cells (mm6_crossover9.c, group M10_SW_ICE). Cells of pages 4 or more apart share ids, so MM6's $0340 bits are set each
 * frame for the pages about the camera from our own state: a bit per block, broken (stage RAM) and cracked (stage RAM and MM4's
 * random number bytes, free in this stage). The object: a block about to break (phase IC_WAIT, aux its number), then a piece. */
enum { IC_WAIT = 0x80, IC_PIECE = 0x90, IC_FALL = 0x94 };
enum { ICE_MAX = 64, ICE_BROKEN = 0, ICE_CRACKED = 8, ICE_AIR = 7, ICE_REST = 12, ICE_MARK = 13 };   /* stage RAM: bits per block (byte 7's top bits: he was in the air), frames until a weapon that is not used up counts again, 1 = begun */
typedef struct { struct { uint8_t page, x, y, v; } b[ICE_MAX - 3]; int n; } Ice10;   /* (x, y: px in the page, the top left) */
static Ice10 s_ice10s[2], *s_ice10p = s_ice10s;          /* Chill Man's, Wily 2's; the current stage's (ice_stage10) */
#define s_ice10 (s_ice10p->b)
#define s_nice10 (s_ice10p->n)
static int ice_stage10(int s)                            /* mm6_crossover9.c's stage s has ice blocks: they are the ones meant */
{
    if (s != MM6X_X9_MM10 + 2 && s != MM6X_X9_MM10 + 9) return 0;
    s_ice10p = &s_ice10s[s == MM6X_X9_MM10 + 9];
    return 1;
}
static int ice_add10(int s, int page, int x, int y, int variant)
{
    if (!ice_stage10(s)) return 0;
    for (int i = 0; i < s_nice10; ++i) if (s_ice10[i].page == page && s_ice10[i].x == (x & 0xF0) && s_ice10[i].y == (y & 0xF0)) return 1;   /* (built before) */
    if (s_nice10 == ICE_MAX - 3) return 0;
    s_ice10[s_nice10].page = (uint8_t)page; s_ice10[s_nice10].x = (uint8_t)(x & 0xF0); s_ice10[s_nice10].y = (uint8_t)(y & 0xF0);
    s_ice10[s_nice10++].v = (uint8_t)variant;
    return 1;
}
static int ice_x10(int i) { return s_ice10[i].page * 256 + s_ice10[i].x; }
static int ice_broken10(int i) { return sram()[ICE_BROKEN + (i >> 3)] >> (i & 7) & 1; }
static int ice_cracked10(int i)
{
    static const uint16_t more[4] = {EN_RNG4_E4, EN_RNG4_E5, EN_RNG4_E6, EN_RNG4_E7};
    return (i < 32 ? sram()[ICE_CRACKED + (i >> 3)] : R(more[(i >> 3) - 4])) >> (i & 7) & 1;
}
static void ice_crack10(int i, int on)
{
    static const uint16_t more[4] = {EN_RNG4_E4, EN_RNG4_E5, EN_RNG4_E6, EN_RNG4_E7};
    const uint8_t bit = (uint8_t)(1 << (i & 7));
    if (i < 32) { uint8_t *m = &sram()[ICE_CRACKED + (i >> 3)]; *m = (uint8_t)((*m & ~bit) | (on ? bit : 0)); }
    else { const uint16_t a = more[(i >> 3) - 4]; W(a, (R(a) & ~bit) | (on ? bit : 0)); }
}
/* the background shows tiles at world px x, y (as en_put_cell finds the place) */
static int ice_shown10(int x, int y, const uint8_t tiles[4])
{
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    const int dp = (x >> 8) - R(0x57);
    if (!ci || len < 0x800 || dp < 0 || dp > 1) return 0;
    const uint8_t *at = ci + ((R(0xFA) + dp) & 1) * 0x400 + (y >> 4) * 64 + ((x & 255) >> 4) * 2;
    return at[0] == tiles[0] && at[1] == tiles[1] && at[32] == tiles[2] && at[33] == tiles[3];
}
static void ice_break10(int k, int i)
{
    static const int8_t dx[4] = {20, 4, 16, 28}, dy[4] = {8, 18, 24, 30};
    const int st = mm6x_x9_stage(k), x = ice_x10(i), y = s_ice10[i].y;
    if (ice_broken10(i)) return;
    sram()[ICE_BROKEN + (i >> 3)] |= (uint8_t)(1 << (i & 7)); ice_crack10(i, 0);
    for (int q = 0; q < 4; ++q) {
        const int cx = x + (q & 1) * 16, cy = y + (q >> 1) * 16;
        uint8_t t[4], pal = 0;
        const int c = mm6_crossover_switch_at(k, cx, cy, M10_SW_ICE);
        if (c >= 0) mm6_crossover_switch(k, c);
        mm6x9_alt(st, s_ice10[i].page, (cx & 255) >> 4, cy >> 4, t, &pal);
        en_put_cell(cx, cy, t, pal);
    }
    SFX10(SE10_ICE_BREAK, SE9_EXPLOSION, 0x27);
    for (int p = 0; p < 4; ++p) {
        const int s = en_spawn(k, T_ICEBLOCK10, x + dx[p], y + dy[p], 0);
        if (s >= 0) W(O_PHASE + s, IC_PIECE + p);
    }
}
/* block i is hit: hard 0 a landing, 1 a shot, 2 an explosive */
static void ice_hit10(int k, int i, int hard)
{
    if (ice_broken10(i)) return;
    if (hard == 2 || (hard && ice_cracked10(i))) { ice_break10(k, i); return; }
    if (!ice_cracked10(i)) { ice_crack10(i, 1); SFX10(SE10_ICE_CRACK, SE9_LANDING, 0x3B); return; }
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s)
        if (en_slot_kind(s) == T_ICEBLOCK10 && R(O_PHASE + s) == IC_WAIT && R(O_AUX + s) == i) return;
    const int s = en_spawn(k, T_ICEBLOCK10, ice_x10(i) + 16, s_ice10[i].y + 16, 0);
    if (s < 0) { ice_break10(k, i); return; }
    W(O_PHASE + s, IC_WAIT); W(O_AUX + s, i); W(O_TIMER + s, 10);
}
/* something came down with its feet at y: the blocks whose top is there, x from lo to hi px from their left edge */
static void ice_land10(int k, int x, int y, int lo, int hi)
{
    for (int i = 0; i < s_nice10; ++i)
        if (abs(s_ice10[i].y - y) <= 4 && x - ice_x10(i) > lo && x - ice_x10(i) < hi) ice_hit10(k, i, 0);
}
static void chill_land10(const Obj *o, int reach) { if (ice_stage10(mm6x_x9_stage(o->stage))) ice_land10(o->stage, px(o->x), feet(o), 32 - reach, reach); }
int mm6_en10x_ice_blast(int k, int x0, int y0, int x1, int y1)
{
    int n = 0;
    if (k < 0 || !ice_stage10(mm6x_x9_stage(k))) return 0;
    for (int i = 0; i < s_nice10; ++i) {
        const int x = ice_x10(i), y = s_ice10[i].y;
        if (ice_broken10(i) || x1 <= x || x0 >= x + 32 || y1 <= y || y0 >= y + 32) continue;
        ice_hit10(k, i, 2); ++n;
    }
    return n;
}
static void tick_chill(int k)                            /* (Wily 2's too) */
{
    if (!ice_stage10(mm6x_x9_stage(k))) return;
    uint8_t *m = sram();
    if (!m[ICE_MARK] || !pl_alive()) {                    /* a new start: every block whole */
        memset(m, 0, ICE_MARK); m[ICE_MARK] = 1;
        for (int i = 32; i < s_nice10; ++i) ice_crack10(i, 0);
        for (int i = 0; i < 4 * s_nice10; ++i)            /* (MM6's bits too: the restart draws the page before he is there) */
            mm6_crossover_switch_set(k, ice_x10(i >> 2) + (i & 1) * 16, s_ice10[i >> 2].y + (i >> 1 & 1) * 16, M10_SW_ICE, 0);
        if (!pl_alive()) return;
    }
    const int cam = R(0x57), st = mm6x_x9_stage(k);
    /* Mega Man coming down */
    const int air = R(0x94) == 7;
    int x, y; en_player_pos(&x, &y);
    if (!air && m[ICE_AIR] >> 7 && R(0x94) <= 2) ice_land10(k, x, y + HEAD, -7, 39);
    m[ICE_AIR] = (uint8_t)((m[ICE_AIR] & 0x7F) | air << 7);
    /* his shots: MM6's own (types $09-$0F), and the other games' (mm6_weapons.c, $81), which go on */
    if (m[ICE_REST]) --m[ICE_REST];
    for (int s = 1; s <= 7; ++s) {
        const int t = R(O_TYPE + s), own = t >= 0x09 && t <= 0x0F;
        if (!own && (t != 0x81 || m[ICE_REST] || mm6_weapons_selected() == 60)) continue;   /* (Chill Spike does nothing to it: MM10's weapons 5 and 6) */
        const int sx = px(en_get_x(s)), sy = px(en_get_y(s));
        for (int i = 0; i < s_nice10; ++i) {
            if (ice_broken10(i) || sx < ice_x10(i) || sx >= ice_x10(i) + 32 || sy < s_ice10[i].y || sy >= s_ice10[i].y + 32) continue;
            ice_hit10(k, i, 1);
            if (own) { W(O_TYPE + s, 0); W(O_INDEX + s, 0xFF); W(O_HP + s, 0xFF); } else m[ICE_REST] = 16;
            break;
        }
    }
    /* the pages about the camera: MM6's bits, and the cracked ones' picture */
    for (int i = 0; i < s_nice10; ++i) {
        const int d = s_ice10[i].page - cam;
        if (d < -1 || d > 2) continue;
        const int broken = ice_broken10(i), cracked = ice_cracked10(i);
        for (int q = 0; q < 4; ++q) {
            const int cx = ice_x10(i) + (q & 1) * 16, cy = s_ice10[i].y + (q >> 1) * 16;
            mm6_crossover_switch_set(k, cx, cy, M10_SW_ICE, broken);
            uint8_t t[4], pal = 0;
            const uint8_t *c = cracked && !broken ? mm6x9_ice_crack(st, q) : NULL;
            if (!c || d < 0 || d > 1) continue;
            mm6x9_cell(st, s_ice10[i].page, (cx & 255) >> 4, cy >> 4, t, &pal);
            if (ice_shown10(cx, cy, t)) en_put_cell(cx, cy, c, pal);
        }
    }
}
static void ai_iceblock10(Obj *o)
{
    static const int16_t vx[4] = {0x40, -0x60, -0x40, 0x60}, vy[4] = {-0x240, -0x200, -0x2C0, -0x200};
    static const uint8_t pic[4] = {2, 1, 0, 0};
    harmless(o); o->right = 0;
    if (o->phase == IC_WAIT) {
        o->hidden = 1; en_hold(o, 0);
        if (o->timer && --o->timer) return;
        const int i = o->aux;
        o->fate = 2;
        if (i < s_nice10) ice_break10(o->stage, i);
        return;
    }
    if (o->phase < IC_PIECE) { o->fate = 2; return; }
    if (o->phase < IC_FALL) {                             /* $8009FF38: x speed times 1-2, y speed times 1-1.5 */
        const int p = o->phase - IC_PIECE, r = rnd(o) * 37 + p * 91;
        o->vx = vx[p] * (256 + (r & 255)) / 256; o->vy = vy[p] * (256 + (r >> 3 & 127)) / 256;
        o->aux = pic[p]; o->phase = IC_FALL; o->timer = 60;
    }
    en_hold(o, o->aux);
    o->x += o->vx; o->y += o->vy; chill_fall10(o);
    if (!--o->timer) o->fate = 2;
}

/* Shield attacker (SHILD_ATTACKER 01020601 left / 01020602 right; class $802F0FE8, init $800980A4, set $A, HP 8; Normal's
 * numbers). It flies at $200 ($800988C4), 8 px below its placement, 128 px in its direction and back, or to a wall 8 px ahead
 * (rows -14, 0, 14); its shield (12 x 32, in front) stops shots. It turns in motions 1 (frames 2-4: 4, 5, 5 ticks) and 2
 * (3, 2: 5, 6), open to shots meanwhile. The fourth shot on the shield, each within 18 frames of the one before, knocks it off: motion 3
 * (frame 10) 48 frames while the shield flies away backwards ($8009833C: -$500 up, $133, +$40 a frame), then it turns round
 * (motions 5 and 6) and leaves (motion 4) for good.
 * vy = the middle of its way (px); aux: bits 0-2 the shots in a row, 3-7 frames since the last; timer: the motion. */
enum { SA10_INIT, SA10_FLY, SA10_TURN, SA10_HIT, SA10_FLEE, SA10_AWAY, SA10_LOST = 0x80 };
static void ai_shield10(Obj *o)
{
    if (o->phase == SA10_LOST) {
        box(o, 1, 3, 16, 30); en_hold(o, 11);
        if (en_take_hits(o) == 2) { o->fate = 5; return; }
        o->x += o->vx; o->y += o->vy; chill_fall10(o);
        if (px(o->y) < 1 || px(o->y) > 244) o->fate = 2;
        return;
    }
    if (o->phase == SA10_INIT) {
        const int i = placed(o), v = i < 0 ? 0 : param(o, i);
        o->right = v == 1 ? 0 : v == 2 ? 1 : player_x() > px(o->x);
        o->y += 8 * 256; o->vy = px(o->x) + (o->right ? 64 : -64);
        o->phase = SA10_FLY; o->timer = o->aux = 0;
    }
    const int d = o->right ? 1 : -1;
    if (o->phase == SA10_FLY) {
        const int struck = R(O_INBOX + o->slot), shield = in_front10(o);
        en_pierce(o);                                    /* (no shot on the shield, then) */
        box(o, shield ? 6 : 1, 3, 18, 30);
        int n = o->aux & 7, gap = o->aux >> 3;
        if (gap > 18) n = 0; else ++gap;
        if (struck >> 4 && struck != 0x20 && struck != 0x30 && struck != 0x40 && R(O_CLASS + o->slot) >> 4 == 6) { ++n; gap = 0; }
        o->aux = n | gap << 3;
        if (en_take_hits(o) == 2) return;
        if (n >= 4) {
            const int s = child(o, px(o->x), px(o->y), o->right, SA10_LOST);
            if (s >= 0) en_set_speed(s, -d * 0x133, -0x500);
            o->phase = SA10_HIT; o->timer = 0; o->aux = 0;
            return;
        }
        en_hold(o, o->timer < 3 ? 0 : 1); o->timer = (o->timer + 1) % 6;
        o->x += d * 0x200;
        const int x = px(o->x), side = x + d * 8;
        int turn = (x - o->vy) * d > 64;
        if (turn) o->x = (o->vy + d * 64) * 256;
        for (int y = -14; y <= 14 && !turn; y += 14)
            if (wall(o, side, px(o->y) + y)) { o->x = (o->right ? (side & ~15) - 8 : (side | 15) + 9) * 256; turn = 1; }
        if (turn) { o->phase = SA10_TURN; o->timer = 0; }
        return;
    }
    box(o, 1, 3, o->phase == SA10_TURN ? 18 : 16, o->phase == SA10_TURN ? 30 : 20);
    if (en_take_hits(o) == 2) return;
    const int t = o->timer++;
    switch (o->phase) {
    case SA10_TURN:
        if (t == 14) o->right = !o->right;
        en_hold(o, t < 4 ? 2 : t < 9 ? 3 : t < 14 ? 4 : t < 19 ? 3 : 2);
        if (t == 24) { o->phase = SA10_FLY; o->timer = 0; }
        break;
    case SA10_HIT: en_hold(o, 10); if (t == 47) { o->phase = SA10_FLEE; o->timer = 0; } break;
    case SA10_FLEE:
        if (t == 14) o->right = !o->right;
        en_hold(o, t < 4 ? 7 : t < 9 ? 8 : t < 14 ? 9 : t < 19 ? 8 : 7);
        if (t == 24) { o->phase = SA10_AWAY; o->timer = 0; }
        break;
    case SA10_AWAY: en_hold(o, 5 + (t / 3 & 1)); o->timer = (t + 1) % 6; o->x += d * 0x200; break;
    }
}

/* Ice breaker (ICE_BREAK_ENEMY 01020A00; class $802F30C0, init $8009F454, set $12, palette 2 for its placements' parameter 1, HP 4).
 * It stands 2 px in the floor, faces Mega Man once, and hops, 7 frames between hops: high (-$680) or low (-$400) at random,
 * at most four of a kind in a row, each hop 32 px long (vx = $200000 / (8 |vy|)); +$40 a frame, up to $700. It turns round after a high
 * hop with a wall before it all the way. Terrain ($8009F294): ceiling 20 px up, feet, x +-6, rows -20 and -2.
 * Its landing (sound $65) cracks ice blocks.
 * phase IB_*; aux: bit 0 high, 1-3 how often in a row, 7 a wall all the way. */
enum { IB_INIT, IB_WAIT, IB_AIR, IB_LAND };
static void ai_icebreak10(Obj *o)
{
    box(o, 1, 3, 14, 20);
    if (o->phase == IB_INIT) { settle(o); set_feet(o, feet(o) + 2); en_face_player(o); o->phase = IB_WAIT; o->timer = 7; o->aux = 0; }
    if (en_take_hits(o) == 2) return;
    if (o->phase == IB_WAIT || o->phase == IB_LAND) {
        en_hold(o, o->phase == IB_WAIT ? 0 : o->timer > 4 ? 2 : 1);
        if (o->timer && --o->timer) return;
        if ((o->aux & 0x81) == 0x81) o->right = !o->right;
        int high = rnd(o) >> 2 & 1, n = o->aux >> 1 & 7;
        if (n && high == (o->aux & 1)) { if (n == 4) { high = !high; n = 0; } } else n = 0;
        o->aux = high | (n + 1) << 1 | 0x80;
        o->vy = high ? -0x680 : -0x400; o->vx = high ? 0x9D : 0x100;
        if (!o->right) o->vx = -o->vx;
        o->phase = IB_AIR;
        return;
    }
    en_hold(o, 3);
    o->x += o->vx;
    int hit = 0;
    for (int y = 2; y <= 20 && !hit; y += 18) {
        const int c = px(o->x) + (o->vx > 0 ? 6 : -6);
        if (feet(o) - y >= 0 && wall(o, c, feet(o) - y)) { o->x = (o->vx > 0 ? (c & ~15) - 7 : (c | 15) + 7) * 256; hit = 1; }
    }
    if (!hit) o->aux &= 0x7F;
    o->y += o->vy; chill_fall10(o);
    for (int x = -6; x <= 6 && o->vy < 0; x += 12)
        if (feet(o) - 20 >= 0 && wall(o, px(o->x) + x, feet(o) - 20)) { set_feet(o, ((feet(o) - 20) | 15) + 21); o->vy = 0; }
    for (int x = -6; x <= 6 && o->vy > 0; x += 12) {
        const int y = feet(o) - 3;
        if (!wall(o, px(o->x) + x, y) || (y & 15) > 8) continue;
        set_feet(o, (y & ~15) + 2); o->vx = o->vy = 0;
        o->phase = IB_LAND; o->timer = 7;
        SFX10(SE10_EM_LAND_S, SE9_LANDING, 0x3B);
        chill_land10(o, 38);
        return;
    }
    if (feet(o) > 252) o->fate = 2;
}

/* Big Eye (BIGEYE 01020E00; class $802F3548, init $800A3C28, set $18, palette by the type record's parameter: 0 red, 1 commando's pink;
 * HP $18). It waits (motion 1; 0 frames at first), its siren flashes ($802F4478: motion 6, frame 11), and it hops at Mega Man
 * ($800A4490): a small hop after 12 frames (32 px, 32 up: $111, -$4D1; then 48 frames' wait), or, while he is in the air ($800750E0), a
 * big one after 16 (64 px, 48 up: $222, -$559; 60 frames). +$40 a frame up to $700. Walls 16 px to the sides (rows 0, -16, -32, -48),
 * ceiling 50 px up, floor at x -12, 0, 12. Its landing (sound $66, motion 3) cracks ice blocks.
 * phase BE10_*; aux 1 = the big hop. */
enum { BE10_INIT, BE10_WAIT, BE10_READY, BE10_AIR, BE10_LAND, BE10_SIREN = 0x80 };
static int bigeye_floor10(const Obj *o, int y)
{
    for (int x = -12; x <= 12; x += 12) if (wall(o, px(o->x) + x, y)) return 1;
    return 0;
}
static void ai_bigeye10(Obj *o)
{
    if (o->phase == BE10_SIREN) {
        harmless(o); en_hold(o, o->timer / 6 & 1 ? 12 : 11);
        if (++o->timer == 18) o->fate = 2;
        return;
    }
    if (o->phase == BE10_INIT) { settle(o); o->phase = BE10_WAIT; o->timer = 0; o->aux = 0; }
    box(o, 1, 6, 30, 46);
    if (en_take_hits(o) == 2) { SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x35); return; }
    const int f = R(0xF3);
    if (o->phase != BE10_AIR && !bigeye_floor10(o, feet(o) + 2)) { o->phase = BE10_AIR; o->vx = 0; o->vy = 0; }
    switch (o->phase) {
    case BE10_WAIT:
        en_hold(o, (f >> 2) % 3);
        if (o->timer) { --o->timer; break; }
        child(o, px(o->x), feet(o), 0, BE10_SIREN);
        o->aux = R(0x94) == 7;
        o->right = player_x() + (o->right ? 16 : -16) > px(o->x);
        o->vx = (o->right ? 1 : -1) * (o->aux ? 0x222 : 0x111);
        o->phase = BE10_READY; o->timer = 0;
        break;
    case BE10_READY: {
        const int t = o->timer++;
        en_hold(o, !o->aux ? (f >> 2) % 3 : t < 4 ? 7 : 8 + ((t - 4) >> 1) % 3);
        if (t < (o->aux ? 15 : 11)) break;
        o->phase = BE10_AIR; o->vy = o->aux ? -0x559 : -0x4D1;
        break;
    }
    case BE10_LAND:
        en_hold(o, o->timer < 4 ? 6 : 10);
        if (++o->timer >= 8) { o->phase = BE10_WAIT; o->timer = o->aux ? 60 : 48; }
        break;
    case BE10_AIR:
        en_hold(o, 3 + (f >> (o->aux ? 1 : 2)) % 3);
        chill_fall10(o);
        o->x += o->vx;
        for (int i = 0; i < 4; ++i)
            for (int s = -16; s <= 16; s += 32) {
                const int c = px(o->x) + s, y = feet(o) - (i ? 16 * i : 1);
                if (y >= 0 && wall(o, c, y)) o->x = (s > 0 ? (c & ~15) - 17 : (c | 15) + 17) * 256;
            }
        o->y += o->vy;
        for (int x = -12; x <= 12 && o->vy < 0; x += 12)
            if (feet(o) - 50 >= 0 && wall(o, px(o->x) + x, feet(o) - 50)) { set_feet(o, ((feet(o) - 50) | 15) + 51); o->vy = 0; }
        if (o->vy > 0 && bigeye_floor10(o, feet(o) - 1)) {
            set_feet(o, (feet(o) - 1) & ~15);
            o->phase = BE10_LAND; o->timer = 0; o->vx = o->vy = 0;
            SFX10(SE10_EM_LAND_L, SE9_LANDING, 0x3B);
            chill_land10(o, 45);
        }
        if (feet(o) > 252) o->fate = 2;
        break;
    }
}

/* Snowman (SNOW_DARUMA 01020F00; class $802F4328, init $800A6DC4, set $19, HP 4). Its head is an object of its own (variant 1, HP 2,
 * 21 px up). Within 112 px of Mega Man it takes the head back (motion 1, 20 frames) and throws it (motion 2, sound $67): $200, -$3D9,
 * +$40 a frame up to $700; on a wall (7 px ahead) or the floor it bursts into four shots at $2C0, left, right, up and down
 * ($8003D25C); shot or at Mega Man it just bursts. 30 frames after its head is gone it makes a new one (motion 3). Killed, it lets
 * the head fall ($C0, -$280).
 * phase DA_*; aux: the head's slot (the head: its body's); timer. */
enum { DA_INIT, DA_WAIT, DA_AIM, DA_THROW, DA_MAKE, DA_HEAD = 0x80, DA_FLY, DA_BIT, DA_BITFLY = DA_BIT + 4 };
static void daruma_bits10(Obj *o)
{
    for (int i = 0; i < 4; ++i) child(o, px(o->x), px(o->y), 0, DA_BIT + i);
    SFX10(SE10_EM_SHOT, SE9_CANNON, 0x23);
    o->fate = 5;
}
static void daruma_head10(Obj *o)
{
    if (o->phase >= DA_BIT) {
        shot_box(o, 2, 6, 6); en_hold(o, 16);
        if (o->phase < DA_BITFLY) {
            const int i = o->phase - DA_BIT;
            o->vx = i == 0 ? 0x2C0 : i == 1 ? -0x2C0 : 0; o->vy = i == 2 ? 0x2C0 : i == 3 ? -0x2C0 : 0;
            o->phase = DA_BITFLY; o->aux = 0;
        }
        en_move_free(o);
        if (touches_player(o, 6, 6)) o->aux = 1; else if (o->aux) o->fate = 2;
        return;
    }
    if (!o->timer) { o->hp = 1; o->timer = 1; }
    box(o, 1, 3, 16, 16); en_hold(o, 1);
    if (en_take_hits(o) == 2) { o->fate = 5; return; }
    if (o->phase == DA_HEAD) {
        if (alive10(o, o->aux, DA_WAIT, DA_MAKE)) {       /* on its body */
            const int b = o->aux, aim = R(O_PHASE + b) == DA_AIM;
            o->right = R(O_FLAGS + b) >> 6 & 1;
            o->x = en_get_x(b) + (aim ? (o->right ? -6 : 6) * 256 : 0);
            o->y = en_get_y(b) + (7 - (aim ? 25 : 21)) * 256;
            return;
        }
        o->vx = o->right ? 0xC0 : -0xC0; o->vy = -0x280; o->phase = DA_FLY;
    }
    o->x += o->vx; o->y += o->vy; chill_fall10(o);
    const int x = px(o->x), y = px(o->y), c = x + (o->vx > 0 ? 7 : -7);
    if (y >= 8 && (wall(o, c, y - 7) || wall(o, c, y + 5) || (o->vy > 0 && (wall(o, x - 6, y + 7) || wall(o, x + 6, y + 7))))) { daruma_bits10(o); return; }
    if (touches_player(o, 16, 16)) o->aux = 0xFF; else if (o->aux == 0xFF) o->fate = 5;
}
static void ai_daruma10(Obj *o)
{
    if (o->phase >= DA_HEAD) { daruma_head10(o); return; }
    box(o, 1, 3, 20, 15);
    if (o->phase == DA_INIT) {
        settle(o); en_face_player(o); o->phase = DA_WAIT; o->timer = 0;
        o->aux = child(o, px(o->x), feet(o) - 21, o->right, DA_HEAD) & 255;
        if (o->aux < 255) W(O_AUX + o->aux, o->slot);
    }
    if (en_take_hits(o) == 2) return;
    const int head = alive10(o, o->aux, DA_HEAD, DA_FLY);
    switch (o->phase) {
    case DA_WAIT:
        en_hold(o, 0);
        if (!head) { o->phase = DA_MAKE; o->timer = 0; break; }
        if (o->timer) { --o->timer; break; }
        if (abs(player_x() - px(o->x)) >= 112) break;
        en_face_player(o); o->phase = DA_AIM; o->timer = 20;
        break;
    case DA_AIM:
        en_hold(o, 5);
        if (!head) { o->phase = DA_MAKE; o->timer = 0; break; }
        if (--o->timer) break;
        W(O_PHASE + o->aux, DA_FLY);
        en_set_speed(o->aux, o->right ? 0x200 : -0x200, -0x3D9);
        SFX10(SE10_EM_THROW, SE9_CANNON, 0x23);
        o->phase = DA_THROW; o->timer = 0;
        break;
    case DA_THROW:                                        /* timer: 1-6 motion 2, then the 30 frames without a head */
        en_hold(o, o->timer < 3 ? 6 : o->timer < 5 ? 7 : 8);
        if (o->timer < 6 || !head) ++o->timer;
        if (o->timer >= 36) { o->phase = DA_MAKE; o->timer = 6; }
        break;
    case DA_MAKE: {
        const int t = o->timer++;
        en_hold(o, t < 3 ? 6 : t < 5 ? 7 : t < 6 ? 8 : 9 + (t - 6) / 3);
        if (t < 25) break;
        o->aux = child(o, px(o->x), feet(o) - 21, o->right, DA_HEAD) & 255;
        if (o->aux < 255) W(O_AUX + o->aux, o->slot);
        o->phase = DA_WAIT; o->timer = 30;
        break;
    }
    }
}

/* Egg bird (BIRD 01022401; class $80309AE8, init $80100DC0, set $66, HP 2; its egg: $8030A5C0, HP 4). The placement, unseen, lets
 * out a bird at its height, 16 px outside the edge Mega Man looks at, and another 210 frames later when that one is gone. The bird
 * flies at $300; over Mega Man it slows down evenly ($24 a frame: 32 px) to $40, lets go of its egg (motion 2) and
 * flies on, from $100, x $120/256 a frame up to $400. The egg hangs 13 px under it; it falls (+$40 a frame up to $700), opens
 * towards Mega Man 48 px above his height less 12 (motions 4 / 5: $100, its fall slowed to nothing there), then flies level, x $120/256
 * a frame up to $4C0 (sound $5D). A bird shot down: the egg opens at once. It breaks on Mega Man.
 * phase EB_*; aux: the bird's slot (the egg falling: the height it stops at). */
enum { BD_INIT, BD_WAIT, BD_FLY = 0x80, BD_SLOW, BD_OUT, BD_EGG = 0x90, BD_FALL, BD_OPEN, BD_LEVEL };
static void bird_open10(Obj *o) { o->vx = player_x() > px(o->x) ? 0x100 : -0x100; }
static void bird_egg10(Obj *o)
{
    box(o, 1, 4, 12, 8);
    if (!o->timer) { o->hp = 2; o->timer = 1; }
    if (en_take_hits(o) == 2) return;
    if (o->timer == 2) { if (!touches_player(o, 11, 8)) { o->fate = 5; return; } }
    else if (touches_player(o, 11, 8)) o->timer = 2;
    const int shut = o->phase <= BD_FALL, open = (o->vx > 0 ? 7 : 5) + (R(0xF3) / 3 & 1);
    en_hold(o, shut ? 4 : open);
    o->right = 0;
    switch (o->phase) {
    case BD_EGG:
        if (!alive10(o, o->aux, BD_FLY, BD_OUT)) { bird_open10(o); o->phase = BD_LEVEL; SFX10(SE10_EM_CHICK, SE9_CANNON, 0x23); break; }
        o->x = en_get_x(o->aux); o->y = en_get_y(o->aux) + 13 * 256;
        if (R(O_PHASE + o->aux) != BD_OUT) break;
        o->aux = player_feet() - 12 - 12; if (o->aux < 0) o->aux = 0;
        o->phase = BD_FALL; o->vx = o->vy = 0;
        break;
    case BD_FALL:
        o->y += o->vy; chill_fall10(o);
        if (abs(px(o->y) - o->aux) < 48) { bird_open10(o); o->vy = o->vy < 0x200 ? 0x200 : o->vy > 0x380 ? 0x380 : o->vy; o->phase = BD_OPEN; }
        if (px(o->y) >= o->aux) { bird_open10(o); o->vy = 0; o->phase = BD_LEVEL; SFX10(SE10_EM_CHICK, SE9_CANNON, 0x23); }
        break;
    case BD_OPEN: {
        const int left = o->aux * 256 - o->y;
        if (left > 0 && o->vy > 0x10) { const int a = o->vy * o->vy / (2 * left); o->y += o->vy; o->vy -= a < 1 ? 1 : a; if (o->vy > 0) break; }
        o->vy = 0; o->phase = BD_LEVEL; SFX10(SE10_EM_CHICK, SE9_CANNON, 0x23);
        break;
    }
    default:
        o->x += o->vx;
        if (abs(o->vx) < 0x4C0) o->vx = o->vx * 0x120 / 256;
    }
}
static void ai_bird10(Obj *o)
{
    if (o->phase >= BD_EGG) { bird_egg10(o); return; }
    if (o->phase >= BD_FLY) {
        const int d = o->right ? 1 : -1;
        box(o, 1, 3, 26, 12);
        if (!o->vx) {
            const int s = child(o, px(o->x), px(o->y) + 13, 0, BD_EGG);
            if (s >= 0) W(O_AUX + s, o->slot);
            o->vx = d * 0x300;
        }
        if (en_take_hits(o) == 2) return;
        en_hold(o, (o->phase == BD_OUT ? 2 : 0) + (R(0xF3) / 3 & 1));
        if (o->phase == BD_OUT && abs(o->vx) < 0x400) o->vx = o->vx * 0x120 / 256;
        o->x += o->vx;
        if (o->phase == BD_FLY && (px(o->x) - player_x()) * d > 0) o->phase = BD_SLOW;
        else if (o->phase == BD_SLOW) { o->vx -= d * 0x24; if (o->vx * d <= 0x40) { o->vx = d * 0x100; o->phase = BD_OUT; } }
        return;
    }
    harmless(o); o->hidden = 1; en_hold(o, 0);
    if (o->phase == BD_WAIT) {
        if (o->timer) { --o->timer; return; }
        if (alive10(o, o->aux, BD_FLY, BD_OUT)) return;
    }
    const int left = !(R(O_FLAGS) & 0x40);                /* he looks left: from the left */
    const int s = child(o, CAM_X + (left ? -16 : 272), px(o->y), left, BD_FLY);
    if (s < 0) return;
    o->aux = s; o->phase = BD_WAIT; o->timer = 210;
}
#endif

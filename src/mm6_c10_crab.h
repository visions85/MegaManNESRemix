/* [MM10] The crab of Wily 2; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
       T_CRAB10,
#endif
#ifdef B10_MASTERS                                       /* k_master: the pictures' colours (stage MM6X_X9_MM10 + 9) */
    /* (set $6C: 10 gold, 12 red, 13 white. As sprites only its rings; the rest is drawn into the background. Black is the empty room's) */
    {MM6X_X9_MM10 + 9, T_CRAB10, 72, 0, {12, 10, 13}, {12, 13, 10}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x22, 0x21, 0x21, 0x23, 0x23, 0},
     {0, 2, 0, 0}, {0}, 0x1FFFF, 0, {{0, 0}}},
#endif
#ifdef B10_ROWS                                          /* k_type: ids M10(0x3FFFFF41u) up, 15 of them */
    {M10(0x3FFFFF41u), T_CRAB10, 16, 16, 0x6C, "MM10 crab machine", 28, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0x7FFFFF, 0, -1, 0},
#endif
#ifdef B10_GUARD                                         /* {MM6X_X9_MM10 + 9, page, T_X}: made with its room (page 32) */
    {MM6X_X9_MM10 + 9, 32, T_CRAB10},
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 9, T_X}: kinds of their own (another set) loaded with the room */
#endif
#ifdef B10_CASES
    case T_CRAB10: return ai_crab10;
#endif
#ifdef B10_CODE
#include "mm6_wily10.h"
/* ---- Wily 2: the crab machine (class 1 index $0F, record $8030AA28: init $80106638, run $80106954, states $80106BB0 / $80106DAC /
 * $80106E70, beaten $801073AC; its parts class kind $26 (record $8030A6A0), $15 the arm's joint, $14 the platforms ($80105A30), $1D foam and
 * rings; set $6C). It comes in from the right at $100, its middle 88 px over the floor, and stays at the right side: it presses on at $40,
 * and any shot that meets its body or a claw throws it back at $200 ($40 less a frame), within 32 px (80 on MM10's Hard).
 * The floor carries Mega Man to it at $80. Only the two eyes can be hurt, 14 hits each; the bar shows both together. They stand up or lean
 * forward, and change every 120-360 frames (while it waits; up for the foam, leaning for the claws; Hard: each by itself, always). The claws break after 20 hits and stay away.
 * A round: 120 frames (Hard 60), 30 more, then one of two moves, not the same three times running:
 *   the claws, the lower first: it shakes 32 frames, flies at $480 with $200 up or down after Mega Man (not in the last 96 px), rests 30, goes home at $300;
 *   the foam: the claws close before the middle (shots bounce), 120 frames, foam at the mouth, 60, they open, then for 120 frames (Hard 180)
 *   a ring every 15 frames ($280, up and down $80 in turn) and every 60 one more, at him ($300).
 * All the time platforms come in at the left ($80, 2 or 4 blocks, three heights, spikes below); the wide ones lose their right half 68 px
 * before its middle, all break 48 px before it (64 the wide ones' rest).
 * All but the rings is drawn into the background each frame (crab_tick10), from the objects and the stage RAM: CR_*. While it is there
 * the ice's frame (tick_chill) does not run: the bytes are the same.
 * phase: CRB_* the body (slot 8), CP_* the parts | which (0 the upper, 1 the lower). */
enum { CRB_INIT, CRB_ENTER, CRB_FILL, CRB_WAIT, CRB_PICK, CRB_PUNCH, CRB_FOAM, CRB_DOWN,
       CP_EYE = 0x80, CP_CLAW = 0x90, CP_PLAT = 0xA0, CP_RING = 0xB0, CP_AIMED = 0xB2, CP_BOOM = 0xC0, CP_BIGBOOM };
enum { CR_XH, CR_XL, CR_DH, CR_DL, CR_LEAN, CR_T0, CR_T1, CR_GO, CR_LAST, CR_RUN, CR_PLAT, CR_PWAIT, CR_FOAM, CR_HIT, CR_ON, CR_SHAKE };
enum { CG_CLOSE = 4, CG_OPEN = 8, CG_PUSH = 0x80,         /* CR_GO: 1, 2 a claw's turn */
       CE_UP = 0, CE_HALF, CE_LEAN, CE_DEAD,             /* an eye's aux */
       CC_HOME = 0, CC_SHAKE, CC_FLY, CC_REST, CC_BACK, CC_CLOSE, CC_MEET, CC_SHUT, CC_PART, CC_RETURN };   /* a claw's */
enum { CRAB_PAGE = 32, CRAB_Y = 120, CRAB_FLOOR = 208, CRAB_MAGIC = 0xC7 };
static int32_t crab_x10(void) { const uint8_t *m = sram(); return CRAB_PAGE * 0x10000 + 2 * (m[CR_XH] << 8 | m[CR_XL]); }   /* (1/256 px; in 1/128: it comes from past the page) */
static void crab_set_x10(int32_t x) { const int v = (int)(x - CRAB_PAGE * 0x10000) / 2; sram()[CR_XH] = (uint8_t)(v >> 8); sram()[CR_XL] = (uint8_t)v; }
static int crab_phase10(void) { return en_slot_kind(8) == T_CRAB10 && R(O_PHASE + 8) < 0x80 ? R(O_PHASE + 8) : -1; }
static int crab_part10(int phase) { for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == T_CRAB10 && R(O_PHASE + s) == phase) return s; return -1; }

/* ---- its picture ---- */
enum { CX_BLACK = 1, CX_RED, CX_PINK, CX_WHITE, CX_GOLD, CX_GREY };
enum { CV_W = 144, CV_H = 168, CV_N = 17 };
static uint8_t s_crab10[CV_N][CV_H][CV_W];                /* set $6C's pictures 0-16, about the middle (made once) */
static int s_crab10_made;                                /* 1 made, -1 not possible */
static int crab_pics10(void)
{
    static const uint8_t to[16] = {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, CX_GOLD, CX_PINK, CX_RED, CX_WHITE, CX_GREY, CX_BLACK};
    if (s_crab10_made) return s_crab10_made > 0;
    const int g10 = s_g10;
    int ok = 1;
    s_g10 = 1;
    for (unsigned i = 0; ok && i < CV_N; ++i) {
        ok = layout_put(0x6C, i, s_crab10[i][0], CV_W, CV_H, CV_W / 2, CV_H / 2);
        for (int v = 0; v < CV_H; ++v) for (int u = 0; u < CV_W; ++u) s_crab10[i][v][u] = to[s_crab10[i][v][u] & 15];
    }
    s_g10 = g10;
    s_crab10_made = ok ? 1 : -1;
    return ok;
}
static void crab_put10(uint8_t *scr, int pic, int x, int y, int flip, int white)   /* x, y: on the screen */
{
    for (int v = 0; v < CV_H; ++v) {
        const int Y = y + (flip ? CV_H / 2 - 1 - v : v - CV_H / 2);
        if (Y < 0 || Y >= CRAB_FLOOR) continue;
        for (int u = 0; u < CV_W; ++u) {
            const int c = s_crab10[pic][v][u], X = x + u - CV_W / 2;
            if (c && X >= 0 && X < 256) scr[Y * 256 + X] = (uint8_t)(white && c != CX_BLACK ? CX_WHITE : c);
        }
    }
}
static void crab_scene10(uint8_t *scr)
{
    static const uint8_t jet[4] = {1, 2, 3, 2}, eye[4] = {7, 8, 9, 10};
    const uint8_t *m = sram();
    const int ph = crab_phase10(), cx = px(crab_x10()) - CRAB_PAGE * 256, cy = CRAB_Y + (int8_t)m[CR_SHAKE], t = R(0xF3);
    memset(scr, 0, 256 * 240);
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) {
        const int p = R(O_PHASE + s);
        if (en_slot_kind(s) == T_CRAB10 && p >= CP_PLAT && p < CP_RING) crab_put10(scr, p & 4 ? 12 : 11, px(en_get_x(s)) - CRAB_PAGE * 256, R(O_Y + s) - 8, 0, 0);
    }
    if (ph <= CRB_INIT) return;
    for (int i = 0; i < 2; ++i) {                        /* the arms: from (-16, +-72) to the claw, the joint half way, bent to the middle (closing: away from it) */
        const int s = crab_part10(CP_CLAW | i);
        if (s < 0) continue;
        const int x = px(en_get_x(s)) - CRAB_PAGE * 256, y = R(O_Y + s), ax = cx - 16, ay = cy + (i ? 72 : -72), d = abs(y - ay), st = R(O_AUX + s);
        const int bend = st < CC_CLOSE ? d / 4 : -d / 8;
        crab_put10(scr, 6, ax + (x - ax) / 2, ay + (i ? -bend : bend), 0, 0);
        crab_put10(scr, st >= CC_MEET && st <= CC_PART ? 5 : 4, x, y, i, 0);
    }
    crab_put10(scr, ph == CRB_DOWN ? 0 : jet[t / 3 & 3], cx, cy, 0, 0);
    for (int i = 0; i < 2; ++i) {
        const int s = crab_part10(CP_EYE | i);
        if (s >= 0) crab_put10(scr, eye[R(O_AUX + s) & 3], cx - 49, cy + (i ? 23 : -23), i, m[CR_HIT] >> 4 * i & 2);
    }
    if (m[CR_FOAM]) crab_put10(scr, 14 + t / 5 % 3, cx - m[CR_FOAM], cy, 0, 0);
}
static void crab_draw10(int st)
{
    static uint8_t scr[256 * 240];
    static const uint8_t tri[3][3] = {{CX_RED, CX_PINK, CX_WHITE}, {CX_RED, CX_WHITE, CX_GOLD}, {CX_PINK, CX_WHITE, CX_GOLD}};
    static const uint8_t from[3][3] = {{12, 11, 13}, {12, 13, 10}, {11, 13, 10}};
    static const uint8_t fit[3][7] = {{0, 0, 1, 2, 3, 3, 3}, {0, 0, 1, 1, 2, 3, 2}, {0, 0, 1, 1, 2, 3, 2}};   /* a colour's place there, or the nearest one's */
    uint8_t row[3];
    unsigned rows = 0;
    int n = 0;
    for (int r = 0; r < 4 && n < 3; ++r) if (!mm6x9_row_own(st, CRAB_PAGE, r)) { row[n++] = (uint8_t)r; rows |= 1u << r; }
    if (!n || !crab_pics10() || !bt_begin(st, CRAB_PAGE * 256)) return;
    mm6x9_lend_rows(CRAB_PAGE, rows);
    const int g10 = s_g10;
    s_g10 = 1;
    for (int r = 0; r < n; ++r) set_bg_row(0x6C, row[r], from[n < 3 ? 1 + r : r], 0);
    s_g10 = g10;
    crab_scene10(scr);
    for (int c = 0; c < CRAB_FLOOR; ++c) {               /* (13 rows of 16 cells) */
        const int x0 = (c & 15) * 16, y0 = (c >> 4) * 16;
        uint8_t tile[4], bg, v[256];
        int cnt[7] = {0}, best = 0, least = 1 << 30;
        if (mm6x9_cell(st, CRAB_PAGE, c & 15, c >> 4, tile, &bg) < 0) continue;
        for (int i = 0; i < 256; ++i) ++cnt[scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]];
        if (cnt[0] == 256) { en_put_cell(CRAB_PAGE * 256 + x0, y0, tile, bg); continue; }
        for (int r = 0; r < n; ++r) {
            const uint8_t *q = tri[n < 3 ? 1 + r : r];
            int lost = 0;
            for (int k = CX_RED; k <= CX_GREY; ++k) if (q[0] != k && q[1] != k && q[2] != k) lost += cnt[k];
            if (lost < least) { least = lost; best = r; }
        }
        for (int i = 0; i < 256; ++i) v[i] = fit[n < 3 ? 1 + best : best][scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]];
        bt_cell(v, tile);
        en_put_cell(CRAB_PAGE * 256 + x0, y0, tile, row[best]);
    }
    bt_end("crab");
}
/* once a frame in Wily 2: its picture. 1: it has the stage RAM */
static int crab_tick10(int k)
{
    if (sram()[CR_ON] != CRAB_MAGIC || CAM_X != CRAB_PAGE * 256) return 0;
    if (!cyc_mod_isolated() && !R(0x58) && !R(0xF9)) crab_draw10(mm6x_x9_stage(k));
    return 1;
}

/* ---- the parts ---- */
static void crab_push10(int slot) { if (pu_hit(R(O_INBOX + slot))) sram()[CR_GO] |= CG_PUSH; }
/* what an eye loses: MM10's weapons 1 but the Commando Bomb's blast and Thunder Wool's lightning 4 ($802EAEA0, class $0A); others as any enemy. 2: it is out */
static int crab_eye_hit10(Obj *o)
{
    const uint8_t v = R(O_INBOX + o->slot);
    const int w = mm6_weapons_selected(), own = v >> 4 == 0xE && w >= 58 && w <= 68, hp = o->hp, r = en_take_hits(o);
    o->flash = 0; o->fate = 0;
    if (!r || !own) return r;
    o->hp = hp - mm6_cheats_dmg((w == 61 || w == 62) && (v & 15) >= 4 ? 4 : 1);
    return o->hp <= 0 ? 2 : 1;
}
static void crab_eye10(Obj *o)
{
    static const int8_t at[3][2] = {{0, -26}, {-11, -24}, {-20, -18}};
    uint8_t *m = sram();
    const int i = o->phase & 1, x = px(crab_x10()) - 49, y = CRAB_Y + (i ? 23 : -23), ph = crab_phase10();
    if (ph < 0) { harmless(o); o->fate = 2; return; }
    if (o->aux == CE_DEAD) { harmless(o); o->x = x * 256; o->y = y * 256; return; }
    if (ph >= CRB_WAIT) {
        const int to = m[CR_LEAN] >> i & 1 ? CE_LEAN : CE_UP;
        if (o->aux == CE_HALF) { if (!o->timer || !--o->timer) o->aux = to; }
        else if (o->aux != to) { o->aux = CE_HALF; o->timer = 6; }
    }
    o->x = (x + at[o->aux][0]) * 256; o->y = (y + (i ? -at[o->aux][1] : at[o->aux][1])) * 256;
    if (ph < CRB_WAIT) o->hp = 14;                        /* (a child starts with its kind's) */
    if (ph < CRB_WAIT || ph == CRB_DOWN) { harmless(o); return; }
    box(o, 1, 4, 14, 14);
    const int r = crab_eye_hit10(o);
    if (r) { m[CR_HIT] |= (uint8_t)(3 << 4 * i); MTRACE("eye %d: %d left\n", i, o->hp < 0 ? 0 : o->hp); }
    if (r != 2) return;
    o->hp = 1; o->aux = CE_DEAD; harmless(o);
    child(o, x - 8, y + (i ? 16 : -16), 0, CP_BIGBOOM);
}
static int crab_near10(int32_t *v, int32_t to, int step)  /* 1: there */
{
    if (abs(*v - to) <= step) { *v = to; return 1; }
    *v += *v < to ? step : -step;
    return 0;
}
static void crab_claw10(Obj *o)
{
    uint8_t *m = sram();
    const int i = o->phase & 1, ph = crab_phase10();
    const int32_t cx = crab_x10(), hx = cx - 32 * 256, hy = (CRAB_Y + (i ? 72 : -72)) * 256;
    if (ph < 0 || ph == CRB_DOWN) { harmless(o); o->fate = 3; return; }
    crab_push10(o->slot);
    if (o->aux != CC_HOME) o->x += (int16_t)(m[CR_DH] << 8 | m[CR_DL]);   /* (what it does is relative to the body) */
    switch (o->aux) {
    case CC_HOME:
        o->x = hx; o->y = hy; o->vx = o->vy = 0; o->timer = 0;
        if (m[CR_GO] >> i & 1) { o->aux = CC_SHAKE; SFX10(SE10_EM_W2_SIGN, SE9_SWITCH, 0x24); MTRACE("claw %d\n", i); }
        else if (m[CR_GO] & CG_CLOSE) o->aux = CC_CLOSE;
        break;
    case CC_SHAKE:
        o->y = hy + sin256(((i * 0x80 + 0x20 * ++o->timer) & 255) << 8);
        if (o->timer >= 32) { o->y = hy; o->aux = CC_FLY; SFX10(SE10_EM_W2_CLAW, SE9_CANNON, 0x24); }
        break;
    case CC_FLY: {
        const int d = player_feet() - 16 - px(o->y);
        if (px(o->x) - CRAB_PAGE * 256 > 96) o->vy = d > 16 ? 0x200 : d < -16 ? -0x200 : 0;
        else if (abs(d) <= 16) o->vy = 0;
        o->x -= 0x480; o->y += o->vy;
        if (px(o->x) <= CRAB_PAGE * 256 || o->x < hx - 156 * 256) { o->aux = CC_REST; o->timer = 30; o->vy = 0; MTRACE("claw %d out at %d,%d\n", i, px(o->x) & 255, px(o->y)); }
        break; }
    case CC_REST:
        if (!--o->timer) o->aux = CC_BACK;
        break;
    case CC_BACK: {
        const int dx = (int)(hx - o->x) / 16, dy = (int)(hy - o->y) / 16, d = (int)isqrt((uint32_t)(dx * dx + dy * dy));
        if (d <= 0x300 / 16) { o->x = hx; o->y = hy; o->aux = CC_HOME; m[CR_GO] &= (uint8_t)~(1 << i); break; }
        o->x += dx * 0x300 / d; o->y += dy * 0x300 / d;
        break; }
    case CC_CLOSE:
        if (crab_near10(&o->x, cx - 72 * 256, 0x200)) o->aux = CC_MEET;
        break;
    case CC_MEET:
        if (crab_near10(&o->y, (CRAB_Y + (i ? 39 : -39)) * 256, 0x200)) o->aux = CC_SHUT;
        break;
    case CC_SHUT:
        if (m[CR_GO] & CG_OPEN) o->aux = CC_PART;
        break;
    case CC_PART:
        if (crab_near10(&o->y, hy, 0x200)) o->aux = CC_RETURN;
        break;
    default:
        if (crab_near10(&o->x, hx, 0x200) && !(m[CR_GO] & (CG_CLOSE | CG_OPEN))) o->aux = CC_HOME;
    }
    if (ph < CRB_WAIT) { harmless(o); o->hp = 20; return; }
    const int shut = o->aux >= CC_MEET && o->aux <= CC_PART;
    box(o, shut ? 6 : 1, 4, shut ? 30 : 46, shut ? 46 : 28);
    if (shut) { W(O_INBOX + o->slot, 0); return; }
    if (en_take_hits(o) != 2) return;
    m[CR_GO] &= (uint8_t)~(1 << i);
    o->fate = 3; SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27);
    MTRACE("claw %d is out\n", i);
}
/* phase: row | 4 a wide one; x its middle, y its box's (8 px under MM10's) */
static void crab_plat10(Obj *o)
{
    const int ph = crab_phase10(), wide = o->phase & 4, d = px(crab_x10()) - px(o->x), ride = en_rider(o);
    if (ph < CRB_WAIT || ph == CRB_DOWN) { harmless(o); o->fate = 5; return; }
    const int32_t x0 = o->x, y0 = o->y;
    W(O_INBOX + o->slot, 0);
    o->x += 0x80;
    if (wide && d <= 68) {                               /* its right half goes; o->aux: it was a wide one */
        child(o, px(o->x) + 8, px(o->y), 0, CP_BOOM);
        o->phase &= ~4; o->aux = 1; o->x -= 8 * 256;
        SFX10(SE10_EM_W2_BREAK, SE9_COLLAPSE, 0x27);
        solid_box(o, CLS_ONEWAY, 16, 16);
        if (ride) en_push_player(o->stage, -8 * 256);
        return;
    }
    if (!wide && d <= (o->aux ? 64 : 48)) { harmless(o); SFX10(SE10_EM_W2_BREAK, SE9_COLLAPSE, 0x27); o->fate = 5; return; }
    solid_box(o, CLS_ONEWAY, wide ? 32 : 16, 16);
    en_carry(o, ride, x0, y0);
}
static void crab_ring10(Obj *o)
{
    static const uint8_t pic[2][4] = {{17, 18, 17, 19}, {20, 21, 20, 22}};
    const int ph = crab_phase10(), aimed = o->phase == CP_AIMED;
    if (ph < CRB_WAIT || ph == CRB_DOWN) { harmless(o); o->hidden = 0; o->fate = 5; return; }
    if (!o->aux) {
        o->aux = 1; o->hp = 1; o->timer = 0;
        if (aimed) aim_at(o, px(o->x), px(o->y), player_x(), player_feet() - 8, 0x300);
        else { o->vx = -0x280; o->vy = o->phase & 1 ? 0x80 : -0x80; }
    }
    o->hidden = 0; o->right = 0;
    box(o, 1, 3, 16, 16);
    if (en_take_hits(o) == 2) { o->fate = 5; return; }
    if (touches_player(o, 14, 14) && pl_alive()) { if (++o->aux > 2) { o->fate = 5; return; } }   /* (a frame for MM6 to see the touch) */
    o->x += o->vx; o->y += o->vy;
    en_hold(o, pic[aimed][o->timer / 3 & 3]);
    o->timer = (o->timer + 1) % 12;
    if (outside(o, 8)) o->fate = 2;
}

/* ---- the body ---- */
/* Mega Man in a box of its (x, y: from its middle): the object goes to him */
static int crab_in10(Obj *o, int x, int y, int w, int h, int damage)
{
    int X, Y; en_player_pos(&X, &Y);
    if (abs(X - px(crab_x10()) - x) >= w / 2 + 8 || abs(Y - CRAB_Y - y) >= h / 2 + HEAD) return 0;
    o->x = X * 256; o->y = Y * 256; box(o, 0xD, damage, 8, 8);
    return 1;
}
static void crab_touch10(Obj *o)
{
    const uint8_t *m = sram();
    const int cx = px(crab_x10());
    W(O_INBOX + o->slot, 0);
    if (crab_in10(o, -48, 0, 12, 40, 6) || crab_in10(o, -7, 1, 62, 106, 6)) return;
    if (m[CR_FOAM] && crab_in10(o, -m[CR_FOAM], 0, 14, 14, 3)) return;
    for (int i = 0; i < 2; ++i) {                        /* the eyes' stalks, and what is left of one */
        const int s = crab_part10(CP_EYE | i), e = s < 0 ? -1 : R(O_AUX + s), f = i ? -1 : 1, y = f * -23;
        if (e < 0) continue;
        if (e == CE_DEAD || e == CE_UP ? crab_in10(o, -49, y - 9 * f, e ? 10 : 8, 21, 4) :
            e == CE_LEAN && (crab_in10(o, -63, y - 12 * f, 8, 8, 4) || crab_in10(o, -57, y - 7 * f, 8, 8, 4))) return;
    }
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) {      /* the platforms' spikes */
        const int p = R(O_PHASE + s);
        if (en_slot_kind(s) == T_CRAB10 && p >= CP_PLAT && p < CP_RING && crab_in10(o, px(en_get_x(s)) - cx, R(O_Y + s) + 6 - CRAB_Y, p & 4 ? 30 : 13, 8, 3)) return;
    }
    int nose = 0;                                        /* shots bounce off it: off the mouth (and the foam) or the shell beside it */
    for (int s = 1; s <= 7; ++s) if (R(O_TYPE + s) && abs(R(O_Y + s) - CRAB_Y) < 28 && px(en_get_x(s)) > cx - 104) nose = 1;
    if (nose) { o->x = (cx - (m[CR_FOAM] > 42 ? 54 : 44)) * 256; o->y = CRAB_Y * 256; box(o, 6, 6, 24, 40); }
    else { o->x = (cx - 25) * 256; o->y = (CRAB_Y + 1) * 256; box(o, 6, 6, 30, 108); }
}
static int crab_hp10(void)
{
    int n = 0;
    for (int i = 0; i < 2; ++i) { const int s = crab_part10(CP_EYE | i); if (s >= 0 && R(O_AUX + s) != CE_DEAD) n += R(O_HP + s); }
    return n;
}
static void crab_next10(Obj *o, int phase)
{
    uint8_t *m = sram();
    o->phase = phase; o->timer = 0; o->aux = 0;
    if (phase != CRB_WAIT) return;
    m[CR_FOAM] = 0; m[CR_GO] &= CG_PUSH;
    if (s_mode < 2) m[CR_T0] = (uint8_t)(30 * (1 + (chance(o) >> 3) % (m[CR_LEAN] & 1 ? 3 : 2)));   /* (4 frames each) */
}
static void crab_fight10(Obj *o)                          /* what goes on all the time */
{
    static const uint8_t row[11] = {2, 0, 0, 2, 0, 2, 0, 2, 0, 2, 0}, wait[11] = {150, 28, 40, 28, 28, 28, 28, 28, 28, 28, 28};   /* (4 frames each; the wide ones are 1, 2, 4, 6, 8, 10) */
    static const int8_t high[3] = {-8, 24, 40};
    uint8_t *m = sram();
    const int hard = s_mode >= 2, tick = !(R(0xF3) & 3);
    if (m[CR_GO] & CG_PUSH) { o->vx = hard ? 0x280 : 0x200; m[CR_GO] &= (uint8_t)~CG_PUSH; }
    else if (o->vx > -0x40) { o->vx -= 0x40; if (o->vx < -0x40) o->vx = -0x40; }
    const int32_t x = crab_x10(), right = (CRAB_PAGE + 1) * 0x10000;
    int32_t to = x + o->vx;
    if (to < right - (hard ? 80 : 32) * 256) to = right - (hard ? 80 : 32) * 256;
    if (to > right - 8 * 256) to = right - 8 * 256;
    crab_set_x10(to);
    m[CR_DH] = (uint8_t)((to - x) >> 8); m[CR_DL] = (uint8_t)(to - x);
    if (tick) {
        if (m[CR_PWAIT]) --m[CR_PWAIT];
        if (!m[CR_PWAIT]) {
            const int i = m[CR_PLAT], wide = i && (i == 1 || !(i & 1));
            child(o, CRAB_PAGE * 256 - 16, CRAB_Y + high[row[i]] + 8, 1, CP_PLAT | (wide ? 4 : 0) | row[i]);
            m[CR_PLAT] = (uint8_t)((i + 1) % 11); m[CR_PWAIT] = wait[m[CR_PLAT]];
        }
        if (hard || o->phase == CRB_WAIT)                 /* (Hard: each eye by itself, all the time) */
            for (int i = 0; i < (hard ? 2 : 1); ++i) {
                if (m[CR_T0 + i] && --m[CR_T0 + i]) continue;
                m[CR_LEAN] ^= hard ? 1 << i : 3;
                m[CR_T0 + i] = (uint8_t)(30 * (1 + (chance(o) >> (3 + 4 * i)) % (!hard && m[CR_LEAN] & 1 ? 3 : 2)));
                MTRACE("eyes %d for %d\n", m[CR_LEAN], 4 * m[CR_T0 + i]);
            }
    }
    MM6_EACH_PLAYER if (pl_alive() && R(0x94) != 7 && player_feet() >= CRAB_FLOOR - 1) en_push_player(o->stage, 0x80);   /* the floor runs */
}
static void ai_crab10(Obj *o)
{
    uint8_t *m = sram();
    if (o->phase >= CP_EYE) {
        o->hidden = 1; en_hold(o, 17);
        if (o->phase >= CP_BOOM) { harmless(o); SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = o->phase == CP_BIGBOOM ? 3 : 5; }
        else if (o->phase >= CP_RING) crab_ring10(o);
        else if (o->phase >= CP_PLAT) crab_plat10(o);
        else if (o->phase >= CP_CLAW) crab_claw10(o);
        else crab_eye10(o);
        return;
    }
    const int hard = s_mode >= 2;
    o->hidden = 1; en_hold(o, 17); o->right = 0;
    if (b4w_moved_now(o)) { harmless(o); return; }
    if (o->phase == CRB_INIT) {
        harmless(o);
        if (CAM_X != CRAB_PAGE * 256 || !b5w_player_free() || R(O_XPAGE) != CRAB_PAGE || R(0x58) || R(0xF9)) return;   /* (he falls into the room) */
        memset(m, 0, 16);
        m[CR_ON] = CRAB_MAGIC; m[CR_LEAN] = 3;
        crab_set_x10((CRAB_PAGE * 256 + 256 + 80) * 256);
        o->x = (CRAB_PAGE * 256 + 248) * 256; o->y = CRAB_Y * 256; o->vx = o->vy = 0;
        o->phase = CRB_ENTER; o->timer = 0; o->aux = 0;
        SOUND(0x0C);
        o->slot = b4w_to_slot8(o->slot);
        MTRACE("the crab\n");
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;                    /* (the bar's byte: $FF empty) */
    MM6_EACH_PLAYER if (pl_alive() && player_x() > px(crab_x10()) - 53) { const int to = px(crab_x10()) - 53; W(O_XPAGE, to >> 8); W(O_X, to & 255); W(O_XSUB, 0); }
    for (int i = 0; i < 2; ++i) if (m[CR_HIT] >> 4 * i & 3) m[CR_HIT] -= (uint8_t)(1 << 4 * i);
    if (m[CR_FOAM] && m[CR_FOAM] < 54 && R(0xF3) & 1) ++m[CR_FOAM];
    if (o->phase >= CRB_WAIT && o->phase < CRB_DOWN) {
        const int hp = crab_hp10();
        o->hp = hp - 1;
        if (hp <= 0) {
            crab_next10(o, CRB_DOWN); m[CR_FOAM] = 0; o->hp = -1;
            SOUND(0xF0);
            MTRACE("beaten\n");
        } else {
            crab_push10(o->slot);
            crab_fight10(o);
            crab_touch10(o);
        }
    } else harmless(o);
    const int t = ++o->timer;
    switch (o->phase) {
    case CRB_ENTER: {
        b2w_lock_input(1);
        const int32_t x = crab_x10() - 0x100;
        if (t == 1)
            for (int i = 0; i < 2; ++i) {
                const int s = child(o, px(o->x), CRAB_Y, 0, CP_EYE | i);
                if (s >= 0) W(O_AUX + s, CE_LEAN);
                child(o, px(o->x), CRAB_Y, 0, CP_CLAW | i);
            }
        crab_set_x10(x);
        if (px(x) <= CRAB_PAGE * 256 + 248) { crab_next10(o, CRB_FILL); b4w_start_bar(o); }
        break; }
    case CRB_FILL:
        b2w_lock_input(1);
        if (t % 4 == 0 && o->hp < 0x1B) { ++o->hp; SFX10(SE10_GAGE, 6, 0x31); }
        if (o->hp < 0x1B || t < 116) break;
        b2w_lock_input(0);
        crab_next10(o, CRB_WAIT); o->vx = -0x40; m[CR_T0] = m[CR_T0] ? m[CR_T0] : 30; m[CR_T1] = 60;
        MTRACE("bar full\n");
        break;
    case CRB_WAIT:
        if (t >= (hard ? 60 : 120)) crab_next10(o, CRB_PICK);
        break;
    case CRB_PICK:
        if (t == 1) {
            int what = 1 + (chance(o) >> 5 & 1);
            if (what != m[CR_LAST]) m[CR_RUN] = 0;
            else if (++m[CR_RUN] >= 2) { what = 3 - what; m[CR_RUN] = 0; }
            m[CR_LAST] = (uint8_t)what;
            if (!hard) m[CR_LEAN] = what == 1 ? 3 : 0;
            MTRACE("move %d\n", what);
        }
        if (t >= 30) crab_next10(o, m[CR_LAST] == 1 ? CRB_PUNCH : CRB_FOAM);
        break;
    case CRB_PUNCH: {                                      /* aux: 0 the lower's turn, 1 it is out, 2 the upper's, 3 */
        const int i = o->aux < 2;
        o->timer = 0;
        if (o->aux & 1) { if (crab_part10(CP_CLAW | i) < 0 || !(m[CR_GO] >> i & 1)) ++o->aux; }
        else { if (crab_part10(CP_CLAW | i) >= 0) m[CR_GO] |= (uint8_t)(1 << i); ++o->aux; }
        if (o->aux > 3) crab_next10(o, CRB_WAIT);
        break; }
    case CRB_FOAM:                                         /* aux: 0 the claws close, 1 the foam comes, 2 rings */
        if (!o->aux) { m[CR_GO] = (uint8_t)((m[CR_GO] & CG_PUSH) | CG_CLOSE); if (t >= 120) { o->aux = 1; o->timer = 0; m[CR_FOAM] = 34; } }
        else if (o->aux == 1) { if (t >= 60) { o->aux = 2; o->timer = 0; m[CR_GO] = (uint8_t)((m[CR_GO] & CG_PUSH) | CG_OPEN); } }
        else {
            const int cx = px(crab_x10()), left = (hard ? 180 : 120) - t;
            if (left % 15 == 0) { child(o, cx - 54, CRAB_Y, 0, CP_RING | (t / 15 & 1)); SFX10(SE10_EM_W2_BUBBLE, SE9_SHOT, 0x24); }
            if (left % 60 == 0) child(o, cx - 64, CRAB_Y, 0, CP_AIMED);
            if (left <= 0) crab_next10(o, CRB_WAIT);
        }
        break;
    case CRB_DOWN:
        m[CR_SHAKE] = (uint8_t)(int8_t)(sin256(((0x28 * t) & 255) << 8) / 256);
        if (t % 8 == 1) { const int r = chance(o); child(o, px(crab_x10()) - 30 + r % 61, CRAB_Y - 30 + (r >> 7) % 61, 0, CP_BIGBOOM); }
        if (t < 64) break;
        W(0x0642, 0); o->fate = 2;
        mm6_wily10_boss_down(o->stage, 60);
        break;
    default: break;
    }
}
#endif

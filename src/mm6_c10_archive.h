/* [MM10] The Weapons Archives of Wily 1; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
       T_ARC10, T_ARCS10,
#endif
#ifdef B10_MASTERS                                       /* k_master: the pictures' colours (stage MM6X_X9_MM10 + 8) */
    {MM6X_X9_MM10 + 8, T_ARC10, 40, 0, {1, 2, 3}, {1, 2, 3}, {0, 0x21, 0x22, 0x23}, {0, 0, 3, 0}, {0}, 0, 0, {{0, 0}}},
#endif
#ifdef B10_ROWS                                          /* k_type: ids M10(0x3FFFFF31u) up, 15 of them */
    {M10(0x3FFFFF81u), T_ARC10, 17, 18, 0x7B, "MM10 Weapons Archive", 28, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M10(0x3FFFFF82u), T_ARCS10, 8, 8, 0x7C, "MM10 Weapons Archive's weapons", 1, 4, 0, {0, 0, 0, 3}, 0, 0, -1, 0},   /* (its colours: ar_colours; not OWN, view_colours would change them) */
#endif
#ifdef B10_GUARD                                         /* {MM6X_X9_MM10 + 8, page, T_X}: made with its room (page 4, 30 and 45) */
    {MM6X_X9_MM10 + 8, 4, T_ARC10}, {MM6X_X9_MM10 + 8, 30, T_ARC10}, {MM6X_X9_MM10 + 8, 45, T_ARC10},
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 8, T_X}: kinds of their own (another set) loaded with the room */
    {MM6X_X9_MM10 + 8, T_ARCS10},
#endif
#ifdef B10_CASES
    case T_ARC10: return ai_archive10;
    case T_ARCS10: return ai_arcshot10;
#endif
#ifdef B10_CODE
#include "mm6_weak.h"
#include "mm6_wily10.h"
/* ---- The Weapons Archives (class 1 index $10: record $8030C878, init $8010FA28, run $8010FCBC; set $7E) ----------------------
 * A machine with three balls (made by $8010B97C, set $7B) in the wall's sockets, 64 px apart: 9, 10 and 9 HP ($8067B394), the bar shows
 * their sum. It takes one of them at random ($80110050: of 16, 5 / 6 / 5; a third time running only when it has to or 10 HP are left at
 * most), shows the hologram of the Robot Master whose data it holds for 60 frames, and the ball comes out, opens, plays his moves and goes home; in
 * the sockets nothing touches it, closed it deflects. A ball beaten is gone, all three: the explosions of $801103BC, 40 frames.
 * Which (table $8030C8C8 / $8030BFA0), from left to right: page 4 Elec Man, Gemini Man, Wood Man; page 30 Ring Man, Napalm Man, Flame
 * Man; page 45 Frost Man, Slash Man, Tornado Man. Their moves are at AF_* below; the times are Normal's, Superhero Mode has Hard's.
 * The first two stand in the middle of the stage: no boss song, and what they shut opens again (page 30: the floor, $80110628); the last is
 * the stage's boss.
 * The machine: slot 8, unseen, phase ARX_*. A ball: phase $80 | its number << 5 | step; hp its own; only the one that is out uses the
 * stage RAM's ARM_* (tick_archive10 keeps the stage's own use of these bytes away meanwhile). */
enum { ARX_INIT, ARX_FILL, ARX_PICK, ARX_FIGHT, ARX_DEAD, ARX_BALL = 0x80, ARX_BOOM = 0xFF };
enum { ARM_BALL, ARM_LAST, ARM_RUN, ARM_N, ARM_A, ARM_B, ARM_CX, ARM_CY, ARM_SHOW, ARM_COL, ARM_DIRTY, ARM_INK, ARM_DONE = 12, ARM_ON };   /* stage RAM; BALL, COL: + 1 */
enum { ARB_INIT, ARB_HOME, ARB_OPEN, ARB_FLY, ARB_BACK, ARB_MOVE };   /* a ball's steps; from ARB_MOVE its form's */
enum { AF_ELEC = 1, AF_WOOD, AF_GEMINI, AF_RING, AF_NAPALM, AF_FLAME, AF_SLASH, AF_FROST, AF_TORNADO };   /* (set $7C's palettes, set $7D's pictures) */
enum { AS_BEAM = 0x10, AS_LEAF = 0x20, AS_FALL = 0x30, AS_LASER = 0x40, AS_RING = 0x50, AS_BOMB = 0x60, AS_BLAST = 0x70, AS_FIRE = 0x80, AS_PILLAR = 0x90,
       AS_CLAW = 0xA0, AS_SPIKE = 0xB0, AS_TORNADO = 0xC0 };
enum { ARC_PAGE0 = 4, ARC_PAGE1 = 30, ARC_PAGE2 = 45, ARC_FLOOR = 208, ARC_HOME = 115, ARC_IFRAMES = 20 };
enum { SE10_ARC_SHOW = 0x72, SE10_ARC_OPEN = 0x73, SE10_ARC_BEAM = 0x74, SE10_ARC_LEAF = 0x75, SE10_ARC_LASER = 0x76, SE10_ARC_RING = 0x77, SE10_ARC_BLAST = 0x78,
       SE10_ARC_FIRE = 0x79, SE10_ARC_PILLAR = 0x7A, SE10_ARC_CLAW = 0x7B, SE10_ARC_SHATTER = 0x7C, SE10_ARC_TORNADO = 0x7D, SE10_ARC_ICE = 0xAA };
static const uint8_t k_ar_form[3][3] = {{AF_ELEC, AF_GEMINI, AF_WOOD}, {AF_RING, AF_NAPALM, AF_FLAME}, {AF_FROST, AF_SLASH, AF_TORNADO}};
static const uint8_t k_ar_hp[3] = {9, 10, 9};
/* the Robot Master of MM10 with whose row of $802EAEA0 a form is hurt (0 Blade Man .. 7 Solar Man) */
static const uint8_t k_ar_like[10] = {0, 3, 5, 3, 2, 4, 7, 6, 0, 1};
static int ar_no(int page) { return page == ARC_PAGE0 ? 0 : page == ARC_PAGE1 ? 1 : 2; }
static int ar_hard(void) { return s_mode >= 2; }
static int ar_wait(void) { return ar_hard() ? 24 : 30; }
static int ar_phase(void) { return en_slot_kind(8) == T_ARC10 && R(O_PHASE + 8) < ARX_BALL ? R(O_PHASE + 8) : -1; }
static int ar_ball(int i)                                /* ball i's slot, -1 gone */
{
    for (int s = 9; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == T_ARC10 && R(O_PHASE + s) != ARX_BOOM && R(O_PHASE + s) >> 5 == (ARX_BALL >> 5) + i) return s;
    return -1;
}
static int ar_shots(int kind)
{
    int n = 0;
    for (int s = 9; s <= LAST_SLOT; ++s) n += en_slot_kind(s) == T_ARCS10 && (R(O_PHASE + s) & 0xF0) == kind;
    return n;
}
static int ar_shot(const Obj *o, int x, int y, int right, int phase, int vx, int vy)
{
    const int s = child_as(o, T_ARCS10, x, y, right, phase);
    if (s >= 0) { en_set_speed(s, vx, vy); W(O_TIMER + s, 0); W(O_AUX + s, 0); }
    return s;
}
static int ar_row(uint8_t type, int g) { int t = 0; while (k_type[t].type != type) ++t; return row_of(MM6X_X9_MM10 + 8, t, g); }
/* the ball's colours, and those of form n's weapon */
static void ar_colours(int n)
{
    uint32_t len;
    uint8_t c[3];
    for (int i = 0; i < 2; ++i) {
        const uint8_t *f = mm6_en9x_part(1, (i ? 0x7Cu : 0x7Bu) | MM6_EN9X_SET10, &len);
        const uint32_t at = f && len >= 20 ? 20 + be16(f + 4) * 8u + 32u * (unsigned)(i ? n : 0) + (i ? 26 : 2) : 0;
        if (!at || at + 6 > len || (i && !n)) continue;
        for (int k = 0; k < 3; ++k) c[k] = mm6_select_mm9_color(be16(f + at + 2 * k));
        put_colours(0x0371 + 4 * (i ? ar_row(T_ARCS10, 3) : ar_row(T_ARC10, 2)), c);
    }
}

/* ---- the hologram (set $7D: ten fonts, a header of 20 bytes each; class at (128, 40)): drawn into the background, one colour row: the
 * wall's blue behind it and the picture's two commonest colours, black is the backdrop ---- */
enum { ARH_W = 64, ARH_H = 48, ARH_X = 96, ARH_Y = 32 }; /* its cells: 4 x 3 */
static int ar_picture(unsigned frame, uint8_t *c, uint8_t pal[16])   /* c: colours 0-15; pal: MM6's for them */
{
    uint32_t nd, nf;
    const uint8_t *d = mm6_en9x_part(0, 0x7Du | MM6_EN9X_SET10, &nd), *f = mm6_en9x_part(1, 0x7Du | MM6_EN9X_SET10, &nf);
    memset(c, 0, ARH_W * ARH_H);
    if (!d || !f || nd < 8 || nf < 200) return 0;
    const uint32_t lay = be32(d) + 4;
    if (lay + 4 * (frame + 1) > nd) return 0;
    const uint8_t *e = d + lay + 4 * frame, *h = f + 20u * e[3];
    const uint32_t at = lay + be16(e);
    if (at + 6u * e[2] > nd || e[3] > 9) return 0;
    const uint32_t font = be32(h) + 20u * e[3], tiles = be16(h + 4) * 8u, colours = be32(h + 12) + 20u * e[3] + 12 + 32u * (frame < 2 ? 0 : (frame - 2) / 4 + 1);
    if (font + tiles > nf || colours + 32 > nf) return 0;
    for (int i = 0; i < 16; ++i) pal[i] = i ? mm6_select_mm9_color(be16(f + colours + 2 * i)) : 0;
    for (int q = e[2] - 1; q >= 0; --q) {
        const uint8_t *sp = d + at + 6 * q;
        const int w = 8 << (sp[2] >> 3 & 3), hh = 8 << (sp[2] & 3);
        if ((be16(sp) + (unsigned)(w * hh / 64)) * 32u > tiles) return 0;
        for (int y = 0; y < hh; ++y)
            for (int x = 0; x < w; ++x) {
                const uint8_t *t = f + font + (be16(sp) + (unsigned)(y / 8 * (w / 8) + x / 8)) * 32u;
                const int v = t[y % 8 * 4 + x % 8 / 2] >> (x & 1 ? 4 : 0) & 15;
                const int X = (int8_t)sp[4] + (sp[2] & 0x80 ? w - 1 - x : x) + 128 - ARH_X, Y = (int8_t)sp[5] + (sp[2] & 0x40 ? hh - 1 - y : y) + 56 - ARH_Y;
                if (v && X >= 0 && X < ARH_W && Y >= 0 && Y < ARH_H) c[Y * ARH_W + X] = (uint8_t)v;
            }
    }
    return 1;
}
/* the cells as the stage has them, and what the hologram's tiles have overwritten */
static void ar_no_picture(int k, int page)
{
    uint8_t *m = sram(), w[4], p;
    if (!m[ARM_DIRTY]) return;
    const int s = mm6x_x9_stage(k);
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len), *bg = mm6x9_chr(s);
    for (int i = 0; i < 12; ++i)
        if (mm6x9_cell(s, page, (ARH_X >> 4) + i % 4, (ARH_Y >> 4) + i / 4, w, &p) >= 0) en_put_cell(page * 256 + ARH_X + i % 4 * 16, ARH_Y + i / 4 * 16, w, p);
    if (!chr || len < 0x2000 || !bg || !bt_begin(s, page * 256)) return;
    for (int j = 0; j < s_bt.free; ++j) {
        const unsigned at = s_bt.id[j] * 16u;
        if (memcmp(chr + at, bg + at, 16)) for (unsigned q = 0; q < 16; ++q) cyc_mod_chr_poke((uint16_t)(at + q), bg[at + q]);
    }
    m[ARM_DIRTY] = 0;
}
static void ar_draw_picture(int k, int page, int n, int t)   /* form n's, t frames after it came */
{
    static uint8_t c[ARH_W * ARH_H], first[ARH_W * ARH_H];
    static const uint8_t when[4] = {4, 8, 11, 14};
    uint8_t pal[16], pf[16], col[3], to[16] = {0};
    const int s = mm6x_x9_stage(k);
    const uint8_t *bg = mm6x9_chr(s);
    unsigned frame = t < 3 ? 0 : 1;
    if (t >= 6) { int at = (t - 6) % 14, i = 0; while (at >= when[i]) ++i; frame = 2u + 4u * (unsigned)(n - 1) + (unsigned)i; }
    int row = 3;
    while (row > 0 && mm6x9_row_own(s, page, row)) --row;
    if (!row || !bg || !ar_picture(frame, c, pal) || !ar_picture(frame < 2 ? frame : 2u + 4u * (unsigned)(n - 1), first, pf) || !bt_begin(s, page * 256)) return;
    int cnt[64] = {0}, best[2] = {-1, -1};               /* (counted in its first picture: the same for all four) */
    for (int i = 0; i < ARH_W * ARH_H; ++i) if (first[i] && pf[first[i]] != 0x0F) ++cnt[pf[first[i]] & 63];
    for (int i = 0; i < 64; ++i)
        if (cnt[i] && (best[0] < 0 || cnt[i] > cnt[best[0]])) { best[1] = best[0]; best[0] = i; }
        else if (cnt[i] && (best[1] < 0 || cnt[i] > cnt[best[1]])) best[1] = i;
    col[0] = mm6_select_mm9_color(0x19D6);               /* the wall between its lines */
    col[1] = (uint8_t)(best[0] < 0 ? 0x20 : best[0]); col[2] = (uint8_t)(best[1] < 0 ? col[1] : best[1]);
    for (int i = 1; i < 16; ++i) {
        if (pal[i] == 0x0F) continue;                    /* black */
        to[i] = (uint8_t)near_body(pal[i], col);
        if (to[i] < 2) to[i] = 2;
    }
    mm6x9_lend_rows(page, 1u << row);
    put_colours(0x0361 + 4 * row, col);
    if (!t) return;                                      /* (they are there a frame later) */
    for (int i = 0; i < 12; ++i) {
        uint8_t v[256], tile[4], p;
        const int x0 = i % 4 * 16, y0 = i / 4 * 16;
        int any = 0;
        if (mm6x9_cell(s, page, (ARH_X + x0) >> 4, (ARH_Y + y0) >> 4, tile, &p) < 0) continue;
        for (int q = 0; q < 256; ++q) any |= c[(y0 + (q >> 4)) * ARH_W + x0 + (q & 15)];
        if (any) {
            for (int q = 0; q < 256; ++q) {              /* (behind it the wall, blue or black) */
                const int a = c[(y0 + (q >> 4)) * ARH_W + x0 + (q & 15)], X = q & 15, Y = q >> 4;
                const uint8_t *g = bg + tile[(Y >> 3) * 2 + (X >> 3)] * 16 + (Y & 7);
                v[q] = a ? to[a] : (g[0] | g[8]) >> (7 - (X & 7)) & 1;
            }
            bt_cell(v, tile); p = (uint8_t)row;
        }
        en_put_cell(page * 256 + ARH_X + x0, ARH_Y + y0, tile, p);
    }
    bt_end("Weapons Archive");
    sram()[ARM_DIRTY] = 1;
}

/* ---- the balls ---- */
static void ar_next(Obj *o) { ++o->phase; o->timer = 0; }
static void ar_to(Obj *o, int step) { o->phase = (o->phase & 0xE0) | step; o->timer = 0; }
static int ar_pic(const Obj *o, int open) { return open ? 3 : o->timer < 3 ? 2 : o->timer < 6 ? 1 : 0; }
static int ar_fire(Obj *o) { const int t = o->timer++; en_hold(o, t < 5 ? 7 : t < 8 ? 8 : 3); return t >= 7; }   /* motion 4; 1: its end */
static int ar_ahead(const Obj *o) { int x, y; en_player_pos(&x, &y); return x > px(o->x) ? 1 : -1; }
static int ar_go_to(Obj *o, int x, int y, int speed)     /* straight there (page px); 1: there */
{
    const int32_t dx = (page_x(o) + x) * 256 - o->x, dy = y * 256 - o->y;
    const int d = (int)isqrt((uint32_t)((dx >> 8) * (dx >> 8) + (dy >> 8) * (dy >> 8)));
    if (d * 256 <= speed) { o->x += dx; o->y += dy; return 1; }
    o->x += dx / d * speed / 256; o->y += dy / d * speed / 256;
    return 0;
}
static int ar_up(Obj *o, int speed, int height)          /* 1: up there */
{
    o->y -= speed;
    if (px(o->y) > ARC_FLOOR - height) return 0;
    o->y = (ARC_FLOOR - height) * 256;
    return 1;
}
static int ar_down(Obj *o, int speed)
{
    o->y += speed;
    if (px(o->y) < ARC_FLOOR - 16) return 0;
    o->y = (ARC_FLOOR - 16) * 256;
    return 1;
}
static void ar_leap(Obj *o, int frames, int up) { int x, y; en_player_pos(&x, &y); o->vx = (x - px(o->x)) * 256 / frames; o->vy = -up; }
static int ar_fall(Obj *o, int gravity)                  /* the leap's frames; 1: down */
{
    o->x += o->vx; keep_in(o, 16);
    o->y += o->vy; o->vy = o->vy + gravity > 0x700 ? 0x700 : o->vy + gravity;
    if (o->vy <= 0 || px(o->y) < ARC_FLOOR - 16) return 0;
    o->y = (ARC_FLOOR - 16) * 256; o->vx = o->vy = 0;
    return 1;
}
static void ar_side(const Obj *o, int other)             /* where it flies: the side away from Mega Man, or the other than the one it is at */
{
    int x, y; en_player_pos(&x, &y);
    sram()[ARM_A] = (other ? (px(o->x) & 255) < 128 : (x & 255) < 128) ? 192 : 64;
}
static void ar_near(void)                                /* 32 px before Mega Man, or behind him */
{
    int x, y, d = R(O_FLAGS) & 0x40 ? 32 : -32; en_player_pos(&x, &y);
    x &= 255;
    if (x + d < 32 || x + d > 224) d = -d;
    sram()[ARM_A] = (uint8_t)(x + d);
}
static int ar_hits(Obj *o, int n)                        /* 1 beaten. As a boss's hits (boss_hits): the pause after one is slot 8's */
{
    const uint8_t v = R(O_INBOX + o->slot), t = R(0x0640);
    W(O_INBOX + o->slot, 0);
    if (t) { W(0x0640, t - 1); o->flash = (t & 2) != 0; return 0; }
    if (!v || v == 0x20 || v == 0x30 || v == 0x40) return 0;
    const int w = v >> 4, chart = mm6_weak_hit(MM6X_MM10_FIRST + k_ar_like[n], v);
    const int dmg = v == 0x14 ? 2 : w == 1 ? (v & 15) >= 3 ? 3 : 1 : chart >= 0 ? chart : w == 9 || w == 12 ? 0 : 1;
    if (!dmg) { SOUND(0x27); return 0; }
    SOUND(0x35); W(0x0640, ARC_IFRAMES); o->flash = 1;
    MTRACE("archive form %d: shot $%02X, hp %d -> %d\n", n, v, o->hp, o->hp - dmg);
    { const int takes = mm6_cheats_dmg(dmg); o->hp = o->hp > takes ? o->hp - takes : 0; }
    return !o->hp;
}
/* Robot Masters' moves, step by step (st 0: the ball has flown where its form starts). 1: over, home */
static int ar_move(Obj *o, int n, int st)
{
    uint8_t *m = sram();
    const int t = o->timer, dir = ar_ahead(o), x = px(o->x), y = px(o->y);
    en_hold(o, 3);
    switch (n) {
    case AF_RING:                                        /* $8010BD2C: a ring; rises 112 px, a ring, falls; dashes to the other side, again */
        switch (st) {
        case 0: case 5: if (o->timer++ >= ar_wait()) ar_next(o); break;
        case 1: case 6:
            if (!t) { const int s = ar_shot(o, x, y, dir > 0, AS_RING, dir * (ar_hard() ? 0x500 : 0x400), 0); if (s >= 0) W(O_AUX + s, o->slot); SND10(SE10_ARC_RING); }
            if (ar_fire(o)) ar_next(o);
            break;
        case 2: if (ar_up(o, 0x500, 128)) ar_next(o); break;
        case 3: case 8: if (!ar_shots(AS_RING)) ar_next(o); break;
        case 4: ar_next(o); break;
        case 7: if (ar_down(o, 0x500)) ar_next(o); break;
        case 9: if (m[ARM_N]++) return 1; ar_side(o, 1); ar_next(o); break;
        default: if (ar_go_to(o, m[ARM_A], ARC_FLOOR - 16, 0x300)) ar_to(o, ARB_MOVE); break;
        }
        break;
    case AF_NAPALM:                                      /* $8010C61C: two bombs at Mega Man, a leap at him; three times */
        switch (st) {
        case 0: if (o->timer++ >= ar_wait()) ar_next(o); break;
        case 1:
            if (!t) {
                int X, Y; en_player_pos(&X, &Y);
                const int d = abs(X - x);
                for (int i = 0; i < 2; ++i) ar_shot(o, x, y, dir > 0, AS_BOMB, dir * (d + 32 * i) * 256 / 36, -0x478);
            }
            if (ar_fire(o)) { ar_leap(o, 54, 0x6EE); ar_next(o); }
            break;
        default: if (ar_fall(o, 0x40)) { if (++m[ARM_N] >= (ar_hard() ? 4 : 3)) return 1; ar_to(o, ARB_MOVE); }
        }
        break;
    case AF_SLASH:                                       /* $8010C7E0: a claw where Mega Man stood, a leap at him; three claws */
        switch (st) {
        case 0: if (o->timer++ >= ar_wait()) ar_next(o); break;
        case 1:
            if (!t) { m[ARM_B] = dir > 0; m[ARM_CX] = (uint8_t)((x & 255) + 48 * dir); m[ARM_CY] = (uint8_t)y; }
            ++o->timer;
            en_hold(o, t < 10 ? 3 : t < 15 ? 7 : t < 18 ? 8 : t < 21 ? 4 : t < 24 ? 5 : 6);
            if (t == 21) { ar_shot(o, page_x(o) + m[ARM_CX], m[ARM_CY], m[ARM_B], AS_CLAW, 0, 0); SND10(SE10_ARC_CLAW); }
            if (t < 26) break;
            if (++m[ARM_N] >= (ar_hard() ? 4 : 3)) return 1;
            ar_leap(o, 40, 0x54C); ar_next(o);
            break;
        default: if (ar_fall(o, 0x40)) ar_to(o, ARB_MOVE);
        }
        break;
    case AF_WOOD:                                        /* $8010C9A0: the leaf shield, and four leaves from above */
        switch (st) {
        case 0: if (o->timer++ >= ar_wait()) ar_next(o); break;
        case 1:
            if (!t) {
                const int right = (x & 255) < 128;
                for (int i = 0; i < 4; ++i) { const int s = ar_shot(o, x, y, right, AS_LEAF | i, (x & 255) * 64, 0); if (s >= 0) W(O_AUX + s, i << 6); }
                for (int i = 0; i < 4; ++i) ar_shot(o, page_x(o) + 32 + 64 * i, 20, 0, AS_FALL | i, 0, 0);
                SND10(SE10_ARC_LEAF);
            }
            if (ar_fire(o)) ar_next(o);
            break;
        case 2: if (!ar_shots(AS_LEAF) && !ar_shots(AS_FALL)) ar_next(o); break;
        default: if (o->timer++ >= 10) return 1;
        }
        break;
    case AF_GEMINI:                                      /* $8010CC74: four lasers from the floor; a figure of eight until they are gone */
        switch (st) {
        case 0: {
            const int d = ARC_FLOOR - 20 - y;
            if (!t) { o->timer = 1; o->vy = 0x500; }
            if (d <= 21) o->vy = o->vy * 4 / 5 < 0x40 ? 0x40 : o->vy * 4 / 5;
            o->y += o->vy;
            if (px(o->y) < ARC_FLOOR - 20) break;
            o->y = (ARC_FLOOR - 20) * 256; o->vy = 0; ar_next(o);
            break; }
        case 1: if (o->timer++ >= ar_wait()) ar_next(o); break;
        case 2:
            if (!t) {
                for (int i = 0; i < 4; ++i) { const int s = ar_shot(o, x + dir * (16 - 4 * i), y, dir > 0, AS_LASER, dir * 0x380, 0); if (s >= 0) W(O_AUX + s, 9); }
                m[ARM_A] = m[ARM_B] = 64; m[ARM_CX] = (uint8_t)x; m[ARM_CY] = (uint8_t)(y - 24); m[ARM_N] = dir > 0;
                SND10(SE10_ARC_LASER);
            }
            if (ar_fire(o)) ar_next(o);
            break;
        default: {
            const int d = m[ARM_N] ? 1 : -1;
            m[ARM_A] = (uint8_t)(m[ARM_A] + d); m[ARM_B] = (uint8_t)(m[ARM_B] + 4 * d);
            o->x = (page_x(o) + m[ARM_CX]) * 256 + 96 * sin256((uint16_t)((m[ARM_A] + 64) << 8));
            o->y = m[ARM_CY] * 256 + 24 * sin256((uint16_t)(m[ARM_B] << 8));
            if (!ar_shots(AS_LASER) && abs((px(o->x) & 255) - m[ARM_CX]) < 4) return 1; }
        }
        break;
    case AF_FLAME: {                                     /* $8010CDEC: three fireballs, then twice pillars of fire along the floor */
        static const uint8_t far_[7] = {16, 48, 88, 120, 160, 200, 232};
        switch (st) {
        case 0: case 3: if (o->timer++ >= ar_wait()) ar_next(o); break;
        case 1:
            if (!t) { ar_shot(o, x, y, dir > 0, AS_FIRE, dir * 0x140, 0); SND10(SE10_ARC_FIRE); }
            if (ar_fire(o)) ar_next(o);
            break;
        case 2: if (++m[ARM_N] < 3) ar_to(o, ARB_MOVE); else { m[ARM_N] = 0; ar_next(o); } break;
        case 4:                                          /* one every 6 frames */
            if (!t) m[ARM_B] = dir > 0;
            if (t % 6 == 0) {
                const int X = x + (m[ARM_B] ? 1 : -1) * far_[t / 6];
                if (X > page_x(o) + 16 && X < page_x(o) + 240) { ar_shot(o, X, ARC_FLOOR, m[ARM_B], AS_PILLAR, 0, 0); SND10(SE10_ARC_PILLAR); }
            }
            ar_fire(o);
            if (t >= 36) ar_next(o);
            break;
        case 5: if (!ar_shots(AS_PILLAR)) { if (m[ARM_N]++) return 1; ar_next(o); } break;
        default: if (o->timer++ >= (ar_hard() ? 48 : 60)) ar_to(o, ARB_MOVE + 4);
        }
        break; }
    case AF_FROST:                                       /* $8010D2E4: a wave of ice, a leap at Mega Man; three times */
        switch (st) {
        case 0: if (o->timer++ >= ar_wait()) ar_next(o); break;
        case 1:
            if (!t) { ar_shot(o, x + 14 * dir, ARC_FLOOR, dir > 0, AS_SPIKE, 0, 0); SND10(SE10_ARC_ICE); }
            if (ar_fire(o)) { o->timer = 8; if (!ar_shots(AS_SPIKE)) { ar_leap(o, 54, 0x6EE); ar_next(o); } }
            break;
        case 2: if (ar_fall(o, 0x40)) { if (++m[ARM_N] < (ar_hard() ? 4 : 3)) ar_to(o, ARB_MOVE); else ar_next(o); } break;
        default: if (o->timer++ >= 20) return 1;
        }
        break;
    case AF_TORNADO:                                     /* $8010D594: tornadoes from the floor, from 112 px up again, down at Mega Man, again */
        switch (st) {
        case 0: case 3: case 6: if (o->timer++ >= ar_wait()) ar_next(o); break;
        case 1: case 4: case 7: {                        /* $8010F6EC / $801151F4: every 11 frames one, at the column nearest to him that has had none */
            int X, Y; en_player_pos(&X, &Y); X &= 255;
            en_hold(o, 4 + t / 3 % 3);
            o->timer = t < 250 ? t + 1 : t;
            if (!t) { m[ARM_A] = 0; m[ARM_B] = (X + 8) >> 4 & 1; SND10(SE10_ARC_TORNADO); }
            if (t % 11 == 0 && t <= 33) {
                int best = -1;
                const int first = m[ARM_B] ? 16 : 32;
                for (int i = 0; i < (m[ARM_B] ? 8 : 7); ++i)
                    if (!(m[ARM_A] >> i & 1) && (best < 0 || abs(first + 32 * i - X) < abs(first + 32 * best - X))) best = i;
                m[ARM_A] |= (uint8_t)(1 << best);
                ar_shot(o, page_x(o) + first + 32 * best, 234, 0, AS_TORNADO, 0, 0);
            }
            if (!R(0xAD) && !mm6_controls_hurt() && R(0x94) > 2 && R(0x94) != 5 && R(0x05B1) && pl_alive()) {   /* his fall: 30 % (as ai_tornado's) */
                const int v = (int)(int8_t)R(0x05C8) * 256 + R(0x05B1) - (t % 16 % 5 == 4 ? 0x20 : 0x30);
                W(0x05C8, v >> 8); W(0x05B1, v);
            }
            if (t > 33 && !ar_shots(AS_TORNADO)) { if (st == 7) return 1; ar_next(o); }
            break; }
        case 2: if (ar_up(o, 0x500, 112)) ar_next(o); break;
        default: if (!t) { o->timer = 1; ar_leap(o, 35, 0); } if (ar_fall(o, 0x30)) ar_next(o);
        }
        break;
    default:                                             /* AF_ELEC, $8010D89C: a thunder beam from the floor, from 32 px up, from the floor */
        switch (st) {
        case 0: if (o->timer++ >= ar_wait()) ar_next(o); break;
        case 1:
            if (!t) { ar_shot(o, x + 40 * dir, y, dir > 0, AS_BEAM, 0, 0); SND10(SE10_ARC_BEAM); }
            if (!ar_fire(o)) break;
            if (++m[ARM_N] >= (ar_hard() ? 5 : 3)) return 1;
            ar_next(o);
            break;
        default: if (m[ARM_N] & 1 ? ar_up(o, 0x300, 48) : ar_down(o, 0x300)) ar_to(o, ARB_MOVE);
        }
    }
    return 0;
}
static void ar_ball_ai(Obj *o)
{
    uint8_t *m = sram();
    const int i = o->phase >> 5 & 3, st = o->phase & 31, n = k_ar_form[ar_no(px(o->x) >> 8)][i], home = 64 * (i + 1);
    if (m[ARM_ON] != 1 || ar_phase() < 0 || ar_phase() == ARX_DEAD) { harmless(o); o->fate = 2; return; }
    if (st == ARB_INIT) { o->hp = k_ar_hp[i]; ar_next(o); }
    o->right = 0;
    if (st <= ARB_HOME) {
        harmless(o); en_hold(o, 0);
        o->hidden = count_parts(T_ARCS10, 1) > 4 && (R(0xF3) ^ i) & 1;   /* (more sprites than an NES has: Wood Man's leaves and the balls at rest take turns) */
        if (m[ARM_BALL] != i + 1) return;
        o->hidden = 0;
        ar_to(o, ARB_OPEN); SND10(SE10_ARC_OPEN);
        m[ARM_N] = 0;
        return;
    }
    const int shut = st == ARB_BACK || (st == ARB_OPEN && o->timer < 3);
    if (shut) { o->cls = CLS_DEFLECT; o->hitbox = (uint8_t)en_hitbox(19, 17); W(O_INBOX + o->slot, 0); }
    else {
        box(o, 1, 4, 16, 22);
        if (ar_hits(o, n)) {                             /* gone; the next one's turn */
            m[ARM_BALL] = 0;
            SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = 3;
            MTRACE("archive form %d beaten\n", n);
            return;
        }
    }
    switch (st) {
    case ARB_OPEN:
        en_hold(o, o->timer < 3 ? 1 : o->timer < 6 ? 2 : 3);
        if (++o->timer < 12) break;
        if (n == AF_NAPALM || n == AF_SLASH) ar_near(); else if (n != AF_GEMINI) ar_side(o, 0);
        ar_to(o, n == AF_GEMINI ? ARB_MOVE : ARB_FLY);
        break;
    case ARB_FLY:
        en_hold(o, 3);
        if (ar_go_to(o, m[ARM_A], ARC_FLOOR - 16, 0x500)) ar_to(o, ARB_MOVE);
        break;
    case ARB_BACK:
        en_hold(o, ar_pic(o, 0));
        if (o->timer < 6) ++o->timer;
        if (ar_go_to(o, home, ARC_HOME, 0x500)) { m[ARM_BALL] = 0; ar_to(o, ARB_HOME); }
        break;
    default:
        if (ar_move(o, n, st - ARB_MOVE)) ar_to(o, ARB_BACK);
    }
}

/* ---- their weapons (class 2 index $1F: $80113EB0; set $7C, records $8030CF68 up) ---- */
typedef struct { int8_t x, y; uint8_t w, h; } ArBox;
/* MM10 tests several boxes; MM6 has one to an object: it is over Mega Man while he is in one of them */
static void ar_boxes(Obj *o, const ArBox *b, int n, int dmg)
{
    int x, y, in = 0; en_player_pos(&x, &y);
    W(O_INBOX + o->slot, 0);
    for (int i = 0; i < n; ++i) {
        const int cx = px(o->x) + (o->right ? b[i].x : -b[i].x);
        in |= abs(x - cx) < b[i].w / 2 + 8 && abs(y - px(o->y) - b[i].y) < b[i].h / 2 + HEAD;
    }
    if (in) { box(o, 0xD, dmg, 96, 64); return; }
    o->cls = 0;
}
static void ai_arcshot10(Obj *o)
{
    const int k = o->phase & 0xF0, i = o->phase & 15, t = o->timer, page = page_x(o);
    if (o->timer < 255) ++o->timer;
    if (sram()[ARM_ON] != 1 || ar_phase() < 0 || ar_phase() == ARX_DEAD) { mm6_music10_sfx_stop(SE10_ARC_LEAF); harmless(o); o->fate = 2; return; }
    o->hidden = (k == AS_LEAF || k == AS_FALL) && (R(0xF3) ^ i) & 1;
    switch (k) {
    case AS_BEAM: {                                      /* 40 px further every 14 frames ($8030D0B0 / $8030D0D0: picture, boxes by the frames left) */
        static const ArBox b[8][4] = {
            {{8, 11, 16, 23}, {23, 4, 15, 8}, {17, -4, 14, 8}, {32, -8, 17, 16}}, {{-4, -8, 8, 16}, {7, 11, 15, 23}, {22, 4, 15, 9}, {17, -4, 14, 8}},
            {{-8, -8, 16, 16}, {7, 11, 15, 23}, {22, 4, 15, 9}, {17, -4, 14, 8}}, {{-8, -8, 16, 16}, {7, 11, 15, 23}, {-16, 4, 15, 9}, {17, -4, 14, 8}},
            {{-8, -8, 16, 16}, {7, 11, 15, 23}, {-16, 4, 15, 9}, {-23, -4, 14, 8}}, {{-8, -8, 16, 16}, {6, 12, 13, 24}, {-21, 4, 22, 9}, {-23, -4, 14, 8}},
            {{-8, -8, 16, 16}, {-21, 4, 22, 9}, {-23, -4, 14, 8}, {-32, 16, 15, 15}}, {{-8, -8, 16, 16}, {-25, 4, 30, 9}, {-23, -4, 14, 8}, {-32, 16, 15, 15}}};
        const int p = (t + 1) / 2;
        en_hold(o, p);
        ar_boxes(o, b[p], 4, 6);
        if (t < 13) break;
        o->timer = 0; o->x += o->right ? 40 * 256 : -40 * 256;
        if (px(o->x) < page - 60 || px(o->x) > page + 316) o->fate = 2;
        break; }
    case AS_LEAF: {                                      /* vx: the middle, in 1/64 px; aux: its angle */
        const int r = t < 16 ? t + 1 : 16, right = o->right;
        const int base = CAM_X & ~255;
        if (!t) o->vy = px(o->y);
        if (t == 60) mm6_music10_sfx_stop(SE10_ARC_LEAF);    /* (it loops: off as they set out, $80114E44) */
        if (t >= 60) o->vx += (right ? 1 : -1) * (ar_hard() ? 0x100 : 0xE0);
        o->aux = (o->aux + 6) & 255;
        o->x = base * 256 + o->vx * 4 + r * sin256((uint16_t)((o->aux + 64) << 8));
        o->y = o->vy * 256 + r * sin256((uint16_t)(o->aux << 8));
        box(o, 6, 4, 11, 11); W(O_INBOX + o->slot, 0);
        en_hold(o, 8); o->right = right;
        if (o->vx < -32 * 64 || o->vx > 288 * 64) o->fate = 2;
        break; }
    case AS_FALL: {                                      /* 30 frames, then down at $140, 16 px to both sides; aux: the angle */
        static const uint8_t w[3] = {15, 14, 15}, h[3] = {15, 11, 8};
        const int x0 = page + 32 + 64 * i;
        if (t >= 30) { o->y += 0x140; o->aux = (o->aux + 8) & 255; }
        const int s = sin256((uint16_t)((o->aux + 64) << 8)) * 16, a = abs(s) >> 8, p = a > 12 ? 0 : a > 8 ? 1 : 2;
        o->x = x0 * 256 + s; o->right = 0;
        shot_box(o, 4, w[p], h[p]); en_hold(o, 8 + p);
        if (px(o->y) >= 240) o->fate = 2;
        break; }
    case AS_LASER: {                                     /* aux: bounces left. From the wall back and up, then off everything */
        o->x += o->vx; o->y += o->vy;
        const int x = px(o->x) - page, y = px(o->y);
        shot_box(o, 5, 8, 8);
        if (o->aux) {
            const int side = x + 4 > 240 && o->vx > 0 ? 236 : x - 4 < 16 && o->vx < 0 ? 20 : 0, flat = y + 4 > ARC_FLOOR && o->vy > 0 ? ARC_FLOOR - 4 : y - 4 < 32 && o->vy < 0 ? 36 : 0;
            if (side) { o->x = (page + side) * 256; o->vx = -o->vx; --o->aux; if (!o->vy) o->vy = -0x380; }
            if (flat && o->aux) { o->y = flat * 256; o->vy = -o->vy; --o->aux; }
        }
        o->right = o->vy ? (o->vx > 0) != (o->vy > 0) : o->vx > 0;   /* (its picture leans one way or the other) */
        en_hold(o, o->vy ? 12 : 11);
        if (outside(o, 8)) o->fate = 2;
        break; }
    case AS_RING: {                                      /* aux: its ball's slot. Out until 16 px past Mega Man, 15 frames, back */
        int x, y; en_player_pos(&x, &y);
        const int from = o->aux, X = px(o->x), d = o->right ? 1 : -1;
        shot_box(o, 5, 15, 14);
        en_hold(o, 13 + (R(0xF3) / 5 & 3));
        if (en_slot_kind(from) != T_ARC10 || R(O_PHASE + from) == ARX_BOOM) { o->fate = 5; return; }
        if (i == 0) {
            o->x += o->vx;
            if ((X - x) * d < 16 && X > page + 8 && X < page + 248) break;
            ++o->phase; o->timer = 0; break;
        }
        const int fx = px(en_get_x(from)), fy = R(O_Y + from);
        if (i == 1) {
            if (t < 15) break;
            const int dx = fx - X, dy = (px(o->y) > fy ? 80 : 192) - px(o->y), len = (int)isqrt((uint32_t)(dx * dx + dy * dy)) + 1;
            o->vx = dx * 0x600 / len; o->vy = dy * 0x600 / len; ++o->phase;
            if (!o->vx) o->vx = d < 0 ? 0x40 : -0x40;
        }
        o->x += o->vx; o->y += o->vy;
        if (o->vy > 0 ? px(o->y) >= fy : o->vy < 0 && px(o->y) <= fy) { o->y = fy * 256; o->vy = 0; }
        if (o->vx > 0 ? px(o->x) >= fx : px(o->x) <= fx) o->fate = 2;
        break; }
    case AS_BOMB:
        o->x += o->vx; o->y += o->vy; o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
        shot_box(o, 6, 13, 13);
        en_hold(o, 17 + t / 3 % 4);
        if (!wall(o, px(o->x) + (o->vx > 0 ? 6 : -6), px(o->y)) && !(o->vy > 0 && wall(o, px(o->x), px(o->y) + 6))) break;
        SND10(SE10_ARC_BLAST);
        child_as(o, T_ARC10, px(o->x), px(o->y), 0, ARX_BOOM);
        o->phase = AS_BLAST; o->timer = 0;
        break;
    case AS_BLAST:                                       /* (the picture is ARX_BOOM's) */
        o->hidden = 1; shot_box(o, 6, 32, 32); en_hold(o, 17);
        if (t >= 8) o->fate = 2;
        break;
    case AS_FIRE:
        o->x += o->vx; shot_box(o, 4, 8, 8);
        en_hold(o, 21 + (t / 3 & 1));
        if (t == 254) o->timer = 0;
        o->right = o->vx > 0;
        if (outside(o, 12)) o->fate = 2;
        break;
    case AS_PILLAR: {                                    /* (its box is as high above the floor as MM10's) */
        const int a = t / 6, p = a < 3 ? a : 4 - a;
        if (a > 4) { o->fate = 2; return; }
        shot_box(o, 6, 8, p == 0 ? 16 : p == 1 ? 36 : 50);
        en_hold(o, 23 + 2 * p + (t / 3 & 1));
        break; }
    case AS_CLAW: {
        static const ArBox b[3] = {{12, 0, 40, 8}, {-16, -8, 32, 8}, {-16, 8, 32, 8}};
        ar_boxes(o, b, 3, 6);
        en_hold(o, t < 6 ? 29 : 30);
        if (t >= 10) o->fate = 2;
        break; }
    case AS_SPIKE:                                       /* aux 1: the next one is there */
        if (t == 24) SND10(SE10_ARC_SHATTER);
        if (t >= 24) { harmless(o); en_hold(o, 34); if (t >= 31) o->fate = 2; break; }
        { const int p = t < 4 ? 0 : t < 8 ? 1 : 2; box(o, 6, 6, p == 0 ? 10 : p == 1 ? 13 : 14, p == 0 ? 28 : p == 1 ? 66 : 70); en_hold(o, 31 + p); }
        W(O_INBOX + o->slot, 0);
        if (t == 8) { const int X = px(o->x) + (o->right ? 14 : -14); if (X > page + 16 && X < page + 240) ar_shot(o, X, ARC_FLOOR, o->right, AS_SPIKE, 0, 0); }
        break;
    default:                                             /* AS_TORNADO: 32 frames in the floor, then up */
        box(o, 6, 4, 20, 21); W(O_INBOX + o->slot, 0); o->right = 0;
        en_hold(o, 35 + (R(0xF3) >> 2 & 3));
        if (t < 32) break;
        o->y += o->vy; o->vy = o->vy - 0x18 < -0x580 ? -0x580 : o->vy - 0x18;
        if (px(o->y) < -24) o->fate = 2;
    }
}

/* ---- the machine ---- */
static void ar_keep_him1(int page)                        /* in the room, until the machine is broken */
{
    if (!pl_alive()) return;
    const int x = R(O_X), y = R(O_Y);
    if (page == ARC_PAGE1) {
        if (R(O_YPAGE) == 0xFF || (!R(O_YPAGE) && y < 40)) { W(O_YPAGE, 0); W(O_Y, 40); }   /* the way he came: up */
        return;
    }
    W(0x71, 0);                                          /* (the camera stays) */
    if (R(O_XPAGE) != page || x < 24 || x > 232) {
        const int left = R(O_XPAGE) < page || (R(O_XPAGE) == page && x < 24);
        W(O_XPAGE, page); W(O_X, left ? 24 : 232); W(O_XSUB, 0);
    }
}
static void ar_keep_him(int page) { MM6_EACH_PLAYER ar_keep_him1(page); }
static int ar_sum(void)
{
    int n = 0;
    for (int i = 0; i < 3; ++i) { const int s = ar_ball(i); if (s >= 0) n += (R(O_PHASE + s) & 31) == ARB_INIT ? k_ar_hp[i] : R(O_HP + s); }
    return n;
}
static void ar_pick(Obj *o)
{
    uint8_t *m = sram();
    static int qa = -2;                                  /* QA: MM6_ARCHIVE_BALL=0-2: always this one, while it is there */
    if (qa == -2) { const char *e = getenv("MM6_ARCHIVE_BALL"); qa = e ? atoi(e) : -1; }
    const int r = chance(o) & 15;
    int b = qa >= 0 && qa < 3 ? qa : r < 5 ? 0 : r < 11 ? 1 : 2;
    while (ar_ball(b) < 0) b = (b + 1) % 3;
    if (qa < 0 && b + 1 == m[ARM_LAST] && m[ARM_RUN] >= 2 && o->hp + 1 > 10)
        for (int i = 1; i < 3; ++i) if (ar_ball((b + i) % 3) >= 0) { b = (b + i) % 3; break; }
    m[ARM_RUN] = (uint8_t)(b + 1 == m[ARM_LAST] ? m[ARM_RUN] + 1 : 1); m[ARM_LAST] = (uint8_t)(b + 1);
    m[ARM_COL] = (uint8_t)(b + 1);
    MTRACE("archive ball %d, form %d\n", b, k_ar_form[ar_no(px(o->x) >> 8)][b]);
}
static void ai_archive10(Obj *o)
{
    static const int8_t boom[4][2] = {{-30, -30}, {30, 30}, {30, -30}, {-30, 30}};
    uint8_t *m = sram();
    const int page = px(o->x) >> 8, v = ar_no(page), k = o->stage;
    if (o->phase == ARX_BOOM) { harmless(o); o->hidden = 1; o->fate = 3; return; }
    if (o->phase >= ARX_BALL) { ar_ball_ai(o); return; }
    harmless(o); o->hidden = 1; en_hold(o, 0);
    if (b4w_moved_now(o)) return;
    if (o->phase == ARX_INIT) {
        if (m[ARM_DONE] >> v & 1) { o->fate = 2; return; }
        if (v == 1 && !o->aux) { o->aux = 1; mm6_crossover_unswitch_group(k, M10_SW_ARCHIVE); }
        if (CAM_X != page * 256 || R(0x58) || !b5w_player_free() || R(O_XPAGE) != page || R(O_YPAGE)) return;
        for (int i = 0; i < ARM_DONE; ++i) m[i] = 0;
        m[ARM_ON] = 1;
        o->phase = ARX_FILL; o->timer = 0; o->aux = 0;
        for (int i = 0; i < 3; ++i) child(o, page * 256 + 64 * (i + 1), ARC_HOME, 0, ARX_BALL | i << 5);
        b4w_start_bar(o);
        SOUND(0x0C);                                     /* (each of the three: st09's scripts $80304940, $803049D0, $80304A60) */
        o->slot = b4w_to_slot8(o->slot);
        MTRACE("Weapons Archive %d\n", v);
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;                    /* (the bar's byte: $FF empty) */
    if (m[ARM_ON] != 1) { o->fate = 2; return; }
    ar_keep_him(page);
    {                                                    /* (the last form's weapons keep their colours until they are gone or this one uses its own) */
        const int b = m[ARM_BALL] ? ar_ball(m[ARM_BALL] - 1) : -1;
        if (!count_parts(T_ARCS10, 1) || (b >= 0 && (R(O_PHASE + b) & 31) > ARB_MOVE)) m[ARM_INK] = m[ARM_COL] ? k_ar_form[v][m[ARM_COL] - 1] : 0;
        ar_colours(m[ARM_INK]);
    }
    switch (o->phase) {
    case ARX_FILL:                                        /* (MM10's room gets light first: 20 frames) */
        b2w_lock_input(1);
        if (o->timer == 8 && mm6_music10_ready() && mm6_music10_song() != M10_WILYBOSS) SOUND(0x0C);   /* (another sound took the request) */
        if (o->timer >= 20 && o->timer % 4 == 0 && o->hp < 0x1B) { ++o->hp; SFX10(SE10_GAGE, 6, 0x31); }
        if (++o->timer < 136 || o->hp < 0x1B) return;
        b2w_lock_input(0); o->phase = ARX_PICK; o->timer = 0;
        MTRACE("bar full\n");
        return;
    case ARX_PICK:                                        /* the hologram, 60 frames, then its ball */
        if (!o->timer) { ar_no_picture(k, page); ar_pick(o); m[ARM_SHOW] = 0; SND10(SE10_ARC_SHOW); }
        if (++o->timer > 60) { o->phase = ARX_FIGHT; o->timer = 0; m[ARM_BALL] = m[ARM_COL]; }
        break;
    case ARX_FIGHT:
        if (m[ARM_BALL]) break;
        o->phase = ARX_PICK; o->timer = 0;
        break;
    default:                                             /* ARX_DEAD: 32 frames of explosions, 8 more */
        b2w_lock_input(1);
        if (o->timer < 32 && o->timer % 9 == 0) {
            const int8_t *b = boom[o->timer / 9 & 3];
            child(o, px(o->x) + b[0], px(o->y) + 8 + b[1], 0, ARX_BOOM); SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27);
        }
        if (++o->timer < 40) return;
        b2w_lock_input(0);
        W(0x0642, 0); m[ARM_ON] = 0; m[ARM_DONE] |= (uint8_t)(1 << v);
        for (int i = 0; i < ARM_DONE; ++i) m[i] = 0;
        o->fate = 2;
        if (v < 2) SOUND(0x01);                          /* ($80304B20: the stage's second song, mm10_song_for) */
        if (v < 2) W(0x71, 0);                           /* (its page is its room: the door, or the way down, takes the picture on; let go to the right it was ahead of him behind the door) */
        if (v == 1) {
            mm6_crossover_switch_group(k, M10_SW_ARCHIVE);
            for (int i = 0; i < 2; ++i) child(o, page * 256 + 112 + 32 * i, ARC_FLOOR + 8, 0, ARX_BOOM);
        }
        if (v == 2) { o->fate = 4; mm6_wily10_boss_down(k, 180); }
        MTRACE("Weapons Archive %d broken\n", v);
        return;
    }
    const int sum = ar_sum();
    o->hp = sum - 1;
    if (!sum) {
        o->phase = ARX_DEAD; o->timer = 0; ar_no_picture(k, page);
        return;
    }
    if (m[ARM_COL]) { ar_draw_picture(k, page, k_ar_form[v][m[ARM_COL] - 1], m[ARM_SHOW]); if (++m[ARM_SHOW] >= 6 + 14 * 17) m[ARM_SHOW] = 6; }
}
/* the light of its room ($8010FE10): dark until it wakes, a step after 10 and 20 frames, then on (palette cycle 2 of st09; mm6_crossover9.c) */
int mm6_c10_archive_light(int page)
{
    const uint8_t *m = sram();
    if (page != ARC_PAGE0 && page != ARC_PAGE1 && page != ARC_PAGE2) return 2;
    if (m[ARM_DONE] >> ar_no(page) & 1) return 2;
    if (m[ARM_ON] != 1) return 0;
    return ar_phase() != ARX_FILL || R(O_TIMER + 8) >= 20 ? 2 : R(O_TIMER + 8) / 10;
}
int mm6_c10_archives(void) { return sram()[ARM_DONE]; }  /* Wily 1: those beaten since the last restart, a bit each */
/* once a frame in the stage: an Archive that is on has the stage RAM (1); a restart ends its fight and puts all three back */
static int tick_archive10(int k)
{
    uint8_t *m = sram(), keep[ARM_DONE];
    if (!en_player_placed()) {
        if (m[ARM_ON]) memset(m, 0, ARM_DONE);
        m[ARM_ON] = m[ARM_DONE] = 0;
        return 0;
    }
    if (!m[ARM_ON]) return 0;
    if (!pl_alive()) { memcpy(keep, m, sizeof keep); cyber_tick(k); memcpy(m, keep, sizeof keep); }   /* (the blocks that had vanished) */
    return 1;
}
#endif

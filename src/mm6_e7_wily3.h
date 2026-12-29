/* [MM7] Wily 3 (wily3), from Rockman 7 FC: its machines, its rooms' rules and its boss (mm6_b7_ned.h). Sections as mm6_e7.h's, read with them
 * (mm6_e7_all.h). What the demake's program does and where: tools/crossover/mm7/STAGE_wily3.md. The crab, the spikes over it and the shaft the liquid
 * takes him up are Burst Man's (mm6_e7.h: crab_room7, swim7_1). */
#ifdef E7_ENUM
       T_W3_JET7, T_W3_NED7, T_W3_NEDM7,
#endif
#ifdef E7_MATES                                          /* (the blasts of the jets, of Ned's bombs and of the crab's end) */
    {MM6X_X9_MM7 + 10, T_CBOMB7}, {MM6X_X9_MM7 + 10, T_W3_NEDM7},
#endif
#ifdef E7_ROWS
    {M7(0x23000u), T_W3_JET7, 32, 22, 0, "MM7 counting rocket", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x23100u), T_W3_NED7, 16, 26, 0, "MM7 Hannya Ned", 0x7F, 4, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x23200u), T_W3_NEDM7, 24, 24, 0, "MM7 Hannya Ned's shots", 0x7F, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_W3_JET7: return ai_w3_jet7;
    case T_W3_NED7: return ai_w3_ned7;
    case T_W3_NEDM7: return ai_w3_nedm7;
#endif
#ifdef E7_PICS
    {T_W3_JET7, "countjet", 64, 32, 0, 18, 48, 21, 0, 6},
    /* (Ned himself is background: only what is red of him, in three parts of 48 lines, and the ring of his jet) */
    {T_W3_NED7, "ned2", 144, 48, 0, 3, 72, 24, 0, 4}, {T_W3_NED7, "ned2_jet", 48, 48, 0, 1, 24, 24, 0, 4},
    {T_W3_NEDM7, "ned2_missile", 64, 32, 0, 4, 52, 16, 0, 14}, {T_W3_NEDM7, "ned2_bomb", 32, 32, 0, 1, 16, 16, 0, 4}, {T_W3_NEDM7, "ned2_beam", 16, 16, 0, 4, 8, 8, 0, 8},
#endif
#ifdef E7_COLS
    {T_W3_JET7, {{0x0F, 0x30, 0x1B}, {0}}}, {T_W3_NED7, {{0x05, 0x26, 0x27}, {0}}}, {T_W3_NEDM7, {{0x05, 0x26, 0x27}, {0x1C, 0x2B, 0x30}}},
#endif
#ifdef E7_HOW
    {T_W3_NED7, ONLY7 | HERE7}, {T_W3_JET7, KEEP7(64)},
#endif
#ifdef E7_AS
    {T_W3_NEDM7, 0x0F, 0xFF},                            /* (black on black) */
#endif
#ifdef E7_SPAWN                                          /* (scan and wcan: any stage of the demake's; the remix's M- and W-tanks) */
    {"countjet", M7(0x23000u), 0, 48, 21, NULL, 11}, {"scan", 0x02060006u, 0, 8, 8}, {"wcan", 0x0206000Bu, 0, 8, 8},
#endif
#ifdef E7_MORE
    {10, 37, M7(0x23100u), 128, 100},
#endif
#if defined E7_TERRAIN || defined E7_CODE_OWN
enum { W3_TOP7 = 0x40 };                                 /* (a moving cell's name: the liquid's surface) */
#endif
#ifdef E7_TERRAIN
/* The crab's room: its shutter, and the spikes over it, open once it is beaten: the map's next row there ($4D1199) */
static int w3_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    const Rm7Map *m = mm6_rm7_map(10);
    if (y >= 9 && y < 13 && ((p == 28 && x == 15) || (p == 29 && x == 0))) { *attr = M9_WATER; *chip = RM7_BACK; return M9_SW_SHUT; }
    if (m && p == 29 && y == 1 && x > 0 && x < 15) { *attr = M9_WATER; *chip = m->chip[0][99 * m->w + 160 + x]; return M10_SW_EXIT; }
    return 0;
}
static int w3_cell7(int x, int y, int chip, int f, uint8_t px[16][16], uint8_t *who)
{
    static const uint8_t from[3] = {0x03, 0x13, 0x33}, to[3] = {0x17, 0x27, 0x35};   /* (yakueki.pc: what turns into these) */
    if (chip != RM7_BOTH) return 0;
    if (y < 49 || y > 51 || x < 161 || x > 173) return 0;    /* $4D0C85: 32 lines from 792 on, three pictures of 20 frames */
    int w = 0, h = 0;
    const uint8_t *top = mm6_rm7_sheet("yakueki", &w, &h);
    if (!top || w < 96 || h < 32) return 0;
    for (int i = 0; i < 256; ++i) {
        const int Y = y * 16 + (i >> 4) - 792, c = Y < 0 || Y >= 32 ? 255 : top[Y * w + f * 32 + ((x - 161) & 1) * 16 + (i & 15)];
        for (int q = 0; q < 3 && c != 255; ++q) if ((c & 0x3F) == from[q]) px[i >> 4][i & 15] = to[q];
    }
    *who = W3_TOP7;
    return 3;
}
#endif
#ifdef E7_CHANGES
    [10] = w3_change7,
#endif
#ifdef E7_CELLS
    [10] = w3_cell7,
#endif
#ifdef E7_CODE_OWN
enum { W37 = WILY37 };
enum { W3_SEEN7, W3_SEENEND7 = W3_SEEN7 + 4 };           /* ram7: a bit a cell of the glass; then Ned's (mm6_b7_ned.h) */
/* The front map's cells of rooms 0 to 3 (pages 4 to 6; solid): drawn only within 64 px of him ($4CBC18), as Cloud Man's glass. Their x and y in the map */
static const uint8_t k_w3_glass7[][2] = {
    {21, 102}, {22, 102}, {23, 102}, {24, 102}, {26, 105}, {27, 105}, {30, 105}, {31, 105}, {26, 106}, {34, 106}, {35, 106}, {26, 107}, {44, 107}, {45, 107}, {46, 107}, {47, 107},
    {50, 107}, {16, 108}, {17, 108}, {20, 108}, {21, 108}, {22, 108}, {23, 108}, {26, 108}, {38, 108}, {39, 108}, {40, 108}, {41, 108}};
enum { W3_NGLASS7 = sizeof k_w3_glass7 / sizeof k_w3_glass7[0] };
static void w3_seen_tick7(int p)
{
    uint8_t *m = ram7() + W3_SEEN7;
    if (p > 8) return;
    memset(m, 0, 4);
    MM6_EACH_PLAYER {
        const int hx = (R(O_XPAGE) << 8 | R(O_X)) - 8, hy = R(O_YPAGE) ? 512 : R(O_Y) - 11;
        for (int n = 0; pl_alive() && n < W3_NGLASS7; ++n) {
            const int q = 4 + (k_w3_glass7[n][0] >> 4) - 1;  /* (17 to 63: the rooms (1, 7) to (3, 7)) */
            if (abs(q * 256 + (k_w3_glass7[n][0] & 15) * 16 - hx) <= 64 && abs((k_w3_glass7[n][1] % 14 + 1) * 16 - hy) <= 64) m[n >> 3] |= (uint8_t)(1 << (n & 7));
        }
    }
}
static int w3_step7(int who, unsigned t)
{
    return who == W3_TOP7 ? (int)(t % 60 / 20) : 0;
}
static int w3_unseen7(int n) { return !(ram7()[W3_SEEN7 + (n >> 3)] >> (n & 7) & 1); }
/* After each upload of MM6's: black where one is that is not to be seen, and the map's again. The console has one page's width of the room, which goes round;
 * where rooms change either table can have it. (No tiles of their own, so that nothing of the other room shows in their places then) */
static void w3_glass7(int k, int s)
{
    static const uint8_t none[4] = {0};
    static const uint64_t no[4] = {0};
    const int page = R(0x57), cam = page << 8 | R(0x56), turns = R(0x58) != 0;
    size_t nl = 0;
    const uint8_t *nt = cyc_ppu_ciram(&nl);
    if (!nt || nl < 0x800) return;
    if (!mm6x7_lent()) mm6x7_lend(k, no);                /* (a wide picture asks w3_over7 then) */
    for (int n = 0; n < W3_NGLASS7; ++n) {
        const int p = 3 + (k_w3_glass7[n][0] >> 4), c = k_w3_glass7[n][0] & 15, r = k_w3_glass7[n][1] % 14 + 1, x = p * 256 + c * 16, hide = w3_unseen7(n);
        uint8_t map[4], pal;
        if (!turns && (x <= cam - 8 || x > cam + 248)) continue;
        if (mm6x9_cell(s, p, c, r, map, &pal) < 0) continue;
        for (unsigned b = 0; b < 0x800; b += 0x400) {
            const unsigned at = b + (unsigned)(r * 64 + c * 2);
            const uint8_t *is = hide ? map : none, *to = hide ? none : map;
            if (!turns && b != (unsigned)(R(0xFA) & 1) * 0x400u) continue;
            for (unsigned h = 0; h < 2; ++h) {           /* (each 8 px come along by themselves) */
                if (nt[at + h] != is[h] || nt[at + 32 + h] != is[2 + h]) continue;   /* (it is that already, or something else is there still) */
                cyc_mod_ciram_upload(at + h, to + h, 1); cyc_mod_ciram_upload(at + 32 + h, to + 2 + h, 1);
            }
        }
    }
}
/* a frame of kind `type` as sprites, its point at x, y of the picture: what is no object of its own */
static void w3_pic7(int s, int type, int frame, int x, int y)
{
    for (int i = 0; i < s_st[s].def.nkinds; ++i) {
        const Mm2Kind *kd = &s_kind[s_st[s].kind[i] - MM6_EN9X_KBASE];
        if (kd->type != type) continue;
        const Mm2Frame *fr = &s_frame[kd->frame - MM6_EN9X_FBASE + frame];
        for (unsigned q = 0; q < fr->n && R(0x8C) < 0xFC; ++q) {
            const Mm2Spr *p = &s_spr[fr->spr - MM6_EN9X_SBASE + q];
            const int o = R(0x8C), X = x + p->x, Y = y + p->y;
            if (X < 0 || X > 255 || Y < 0 || Y > 238) continue;
            W(0x0200 + o, Y); W(0x0201 + o, p->chr); W(0x0202 + o, p->attr); W(0x0203 + o, X);
            W(0x8C, o + 4);
        }
    }
}
/* The counting rockets (TCountJet $4BADC8; room 6): they wait until he stands on one; then half a pixel a frame to the right and a number every 50
 * frames, 4 to 0, a blast after the last. timer: the frames of a number, aux: the number's step */
static void ai_w3_jet7(Obj *o)
{
    const int ride = en_rider(o);
    const int32_t x0 = o->x, y0 = o->y;
    W(O_INBOX + o->slot, 0);
    if (o->phase == 2) { o->fate = 2; o->hidden = 1; o->cls = 0; return; }
    if (!o->phase) { o->phase = 1; o->timer = 0; o->aux = 0; }
    solid_box(o, 0x50, 32, 22);
    if (!o->aux && ride) { o->aux = 1; o->timer = 0; }
    en_hold(o, o->aux * 3 + (o->aux ? R(0xF3) % 9 / 3 : 0));
    if (!o->aux || R(0x58)) return;
    o->x += 0x80;
    en_carry(o, ride, x0, y0);
    if (++o->timer < 50) return;
    o->timer = 0;
    if (++o->aux <= 5) { SFX7(countdown, 0x31); return; }
    const int s = child_as(o, T_CBOMB7, px(o->x) - 8, px(o->y) + 3, 0, C7_BLAST);
    if (s >= 0) W(O_AUX + s, 2);
    SFX7(d6s2, 0x27);
    o->aux = 5; o->phase = 2; o->hidden = 1; o->fate = 2; o->cls = 0;
}
#include "mm6_b7_ned.h"
static int w3_over7(int s, int page, int x16, int y16, uint8_t t[4], uint8_t *pal)
{
    if (page > 3 && page < 7) for (int n = 0; n < W3_NGLASS7; ++n) {
        if (3 + (k_w3_glass7[n][0] >> 4) != page || (k_w3_glass7[n][0] & 15) != x16 || k_w3_glass7[n][1] % 14 + 1 != y16 || !w3_unseen7(n)) continue;
        if (mm6x9_cell(s, page, x16, y16, t, pal) < 0) return 0;
        memset(t, 0, 4);
        return 1;
    }
    return ned_over7(s, page, x16, y16, t, pal);
}
static void w3_sent7(int k, int s) { if (R(0x57) >= 3 && R(0x57) <= 7) w3_glass7(k, s); else ned_draw7(k, s); }
static void w3_tick7(int k, int s)
{
    crab_room7(k, s);
    if (mm6_coop_leading()) return;
    w3_seen_tick7(R(O_XPAGE)); ned_tick7(k, s);
}
static void w3_each7(int k, int s) { swim7_1(k, s); ned_each7(k); }
#endif
#ifdef E7_STAGES
    [10] = {.tick = w3_tick7, .each = w3_each7, .step = w3_step7, .draw = ned_red7, .late = ned_beam7, .sent = w3_sent7, .cell = w3_over7},
#endif

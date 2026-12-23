/* [MM10] The special stages (DLC, st0e-st10): what no other stage of MM10 has (read like the other mm6_e10_*.h: mm6_e10_all.h). */
#ifdef E10_ENUM
       T_BOMB10,
#endif
#ifdef E10_ROWS
    {M10(0x01051500u), T_BOMB10, 40, 40, 0, "MM10 bomb block", 0x7F, 4, 0, {0, 0, 0, 0}, 0, 0, -1, 0},   /* (01051500-1: type_of; its blast, the block is the map's) */
#endif
#ifdef E10_CASES
    case T_BOMB10: return ai_bomb10;
#endif
#ifdef E10_TICK
    case 15: tick_bombs10(k); break;                     /* 3 (st10): the bomb blocks */
#endif
#ifdef E10_CODE
/* Bomb blocks (BOMB_LAND 01051500 / 01; class 5 index $15, record $8030AB88: init $80107A4C, contacts $80107788, run $80107D64, blast $80107E3C).
 * 32 x 16 px, solid. Any of Mega Man's shots sets one off, but the Rebound Striker's (weapon $0B); the shot is used up. Then 12 frames of a
 * 40 x 40 blast that takes 4 from Mega Man (box $8030AB70), sound $1F, and a hole, until the stage starts again (a restart too). The blast
 * does not set off the ones beside it. An explosion of ours (mm6_crossover_crash_blast) sets off all it reaches. (MM10 also lets the weapons that
 * are not used up set off one below another in one frame; here one every BOMB_REST frames.)
 * Here: switch cells of the ice blocks' group, for the same reason (mm6_e10_chill.h), a bit per block in the stage RAM. */
enum { BOMB_MAX = 64, BOMB_GONE = 0, BOMB_TURN = 11, BOMB_WAIT = 12, BOMB_MARK = 13, BOMB_REBOUND = 63, BOMB_REST = 6, BOMB_LASTPAGE = 22 };   /* (from page 23 on the RAM is Ballade's) */
static struct { uint8_t page, x, y; } s_bomb10[BOMB_MAX];   /* px in the page, the top left */
static int s_nbomb10;
static int bomb_add10(int page, int x, int y)            /* x: the middle */
{
    x = (x & 0xF0) - 16; y &= 0xF0;
    for (int i = 0; i < s_nbomb10; ++i) if (s_bomb10[i].page == page && s_bomb10[i].x == x && s_bomb10[i].y == y) return 1;   /* (built before) */
    if (x < 0 || s_nbomb10 == BOMB_MAX) return 0;
    s_bomb10[s_nbomb10].page = (uint8_t)page; s_bomb10[s_nbomb10].x = (uint8_t)x; s_bomb10[s_nbomb10++].y = (uint8_t)y;
    return 1;
}
static int bomb_x10(int i) { return s_bomb10[i].page * 256 + s_bomb10[i].x; }
static int bomb_gone10(int i) { return sram()[BOMB_GONE + (i >> 3)] >> (i & 7) & 1; }
static void bomb_blow10(int k, int i)
{
    const int x = bomb_x10(i), y = s_bomb10[i].y;
    if (bomb_gone10(i)) return;
    sram()[BOMB_GONE + (i >> 3)] |= (uint8_t)(1 << (i & 7));
    for (int q = 0; q < 2; ++q) {
        const uint8_t none[4] = {0, 0, 0, 0};
        const int c = mm6_crossover_switch_at(k, x + q * 16, y, M10_SW_ICE);
        if (c >= 0) mm6_crossover_switch(k, c);
        en_put_cell(x + q * 16, y, none, 0);
    }
    SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x35);
    for (int p = 0; p < 2; ++p) {                         /* the picture, the blast */
        const int s = en_spawn(k, T_BOMB10, x + 16, y + 8, 0);
        if (s >= 0) W(O_PHASE + s, p + 1);
    }
}
int mm6_en10x_bomb_blast(int k, int x0, int y0, int x1, int y1)
{
    int n = 0;
    if (k < 0 || mm6x_x9_stage(k) != MM6X_X9_MM10 + 15 || R(0x57) > BOMB_LASTPAGE) return 0;
    for (int i = 0; i < s_nbomb10; ++i) {
        const int x = bomb_x10(i), y = s_bomb10[i].y;
        if (bomb_gone10(i) || x1 <= x || x0 >= x + 32 || y1 <= y || y0 >= y + 16) continue;
        bomb_blow10(k, i); ++n;
    }
    return n;
}
static void tick_bombs10(int k)
{
    uint8_t *m = sram();
    const int cam = R(0x57);
    if (cam > BOMB_LASTPAGE) return;
    if (m[BOMB_MARK] != 0xB0 || !pl_alive()) {            /* a new start: every block there */
        memset(m, 0, BOMB_MARK); m[BOMB_MARK] = 0xB0;
        for (int i = 0; i < 2 * s_nbomb10; ++i) mm6_crossover_switch_set(k, bomb_x10(i >> 1) + (i & 1) * 16, s_bomb10[i >> 1].y, M10_SW_ICE, 0);
        if (!pl_alive()) return;
    }
    /* his shots: MM6's own (types $09-$0F), and the other games' (mm6_weapons.c, $81), which go on */
    if (m[BOMB_WAIT]) --m[BOMB_WAIT];
    for (int s = 1; s <= 7; ++s) {
        const int t = R(O_TYPE + s), own = t >= 0x09 && t <= 0x0F;
        if (!own && (t != 0x81 || m[BOMB_WAIT] || mm6_weapons_selected() == BOMB_REBOUND)) continue;
        const int sx = px(en_get_x(s)), sy = px(en_get_y(s));
        for (int i = 0; i < s_nbomb10; ++i) {
            if (bomb_gone10(i) || sx < bomb_x10(i) - 1 || sx >= bomb_x10(i) + 33 || sy < s_bomb10[i].y - 1 || sy >= s_bomb10[i].y + 17) continue;
            bomb_blow10(k, i);
            if (own) { W(O_TYPE + s, 0); W(O_INDEX + s, 0xFF); W(O_HP + s, 0xFF); } else m[BOMB_WAIT] = BOMB_REST;
            break;
        }
    }
    for (int i = 0; i < s_nbomb10; ++i) {                /* the pages about the camera: MM6's bits */
        const int d = s_bomb10[i].page - cam;
        for (int q = 0; q < 2 && d >= -1 && d <= 2; ++q) mm6_crossover_switch_set(k, bomb_x10(i) + q * 16, s_bomb10[i].y, M10_SW_ICE, bomb_gone10(i));
    }
    if (++m[BOMB_TURN] >= 48) m[BOMB_TURN] = 0;           /* they turn */
    size_t len = 0;
    int first;
    const uint8_t *chr = cyc_chr_ram(&len), *t = mm6x10_bomb_tiles(m[BOMB_TURN] / 12, &first);
    int there = 0;                                       /* (not over another screen's: one of the four steps is in place) */
    for (int i = 0; chr && t && len >= 0x1000 && i < 4; ++i) { int at; there |= !memcmp(chr + first * 16, mm6x10_bomb_tiles(i, &at), BOMB10_TILES * 16); }
    for (int i = 0; there && i < BOMB10_TILES; ++i)
        if (memcmp(chr + (first + i) * 16, t + i * 16, 16)) for (int b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)((first + i) * 16 + b), t[i * 16 + b]);
}
static void ai_bomb10(Obj *o)
{
    en_hold(o, 0);
    if (o->phase == 1) { harmless(o); o->fate = 5; return; }
    o->hidden = 1;
    shot_box(o, 4, 40, 40);
    if (++o->timer > 12) o->fate = 2;
}
int mm6_en10x_bomb_picture(unsigned frame, uint8_t c[16][32], uint8_t pal[32])
{
    uint32_t n;
    const int g10 = s_g10;
    s_g10 = 1;
    memset(c, 0, 16 * 32);
    const uint8_t *f = part(F_FNT, 0x6A, &n);
    const uint32_t at = f && n >= 20 ? 20 + be16(f + 4) * 8u : 0;
    const int ok = at && at + 32 <= n && layout_put(0x6A, frame, c[0], 32, 16, 16, 8);
    if (ok) memcpy(pal, f + at, 32);
    s_g10 = g10;
    return ok;
}
#endif

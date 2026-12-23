/* [MM10] The Block Devil of Wily 3; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
       T_BLOCK10,
#endif
#ifdef B10_MASTERS                                       /* k_master: the pictures' colours (stage MM6X_X9_MM10 + 10) */
    /* row 2 the blocks' violets and white, row 3 the shots' white and pink and the eye's red; the core's black and white are MM6's row 1 */
    {MM6X_X9_MM10 + 10, T_BLOCK10, 72, 0, {13, 14, 9}, {10, 9, 11}, {0, 0x11, 0, 0, 0, 0, 0, 0, 0, WH, 0x31, 0x33, 0, 0x21, 0x22, 0x12},
     {0, 2, 3, 2}, {0}, 0, 0, {{0, 0}}},
#endif
#ifdef B10_ROWS                                          /* k_type: ids M10(0x3FFFFF51u) up, 15 of them */
    {M10(0x3FFFFF51u), T_BLOCK10, 18, 18, 0x80, "MM10 Block Devil", 28, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef B10_GUARD                                         /* {MM6X_X9_MM10 + 10, page, T_X}: made with its room (page 35) */
    {MM6X_X9_MM10 + 10, 35, T_BLOCK10},
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 10, T_X}: kinds of their own (another set) loaded with the room */
#endif
#ifdef B10_CASES
    case T_BLOCK10: return ai_block10;
#endif
#ifdef B10_CODE
#include "mm6_wily10.h"
/* ---- The Block Devil (class 1 index $12, record $8030D3D8: init $80117570, run $80117758, states $8030D42C; its parts record $8030D4E0:
 * init $80118B3C, run $80118C20, by variant: 0 block $80119110, 1 eye $801198A4, 2 aimed shot $80119C2C, 3 side beam $80119EB8, 4 lights
 * $80119F08; sprite set $80) ----
 * Sixteen blocks stand in the room: two in the ceiling, four in each wall (the map has cracked, solid cells there) and six in the floor, which
 * is open without them. Round (Normal; Superhero Mode MM10's Hard in brackets):
 * GATHER $80117A9C: by twos and ones, in eleven groups, the next when the last is there, they turn into rollers (15 frames) and go along the
 *   room's paths at $240 [$400] to their places in a 4 x 4 body round (128, 96); then the core comes up from under the screen, $240 [$400],
 *   along y 152 to the middle and into the body: only it can be hurt, through the blocks. 60 frames.
 * FIGHT $80117DBC: 48 px up or down first (random), then the other way, then home, $100 [$200]. At the top 108 frames: after 48 one aimed shot
 *   ($280 [$380]) that breaks on a wall into four ($380 [$480], 33.75 and 67.5 degrees to both sides of the way back). At the bottom 40 n + 70
 *   frames: n = 2 [4] beams along the floor's height, $400, the core meanwhile follows Mega Man's height ($80 a frame, 8 px at most). 30 frames.
 * SCATTER $801182B8: the core goes down, left, middle or right (not where it was last), and the blocks go back, last group first; 120 frames.
 * THROW $80118620: the core looks out under the floor; after 120 frames the blocks, each 16 [8] frames after the last, from the first to the last
 *   or back (in turn, the first random), shoot out of their places at $600, slow by $40 a frame and come back (72 px); 120 frames.
 * Attack boxes: block 3, core 4, shot and beam 4, broken shot 3 (its hurt box: one buster hit). Speeds and times are read at index 1 [3].
 * MM10's y + 16 here. The core rests at y 246, not 272, and waits those 12 frames.
 * The blocks at rest, the body and the flash over it are drawn into the background (block_draw10), all else is sprites.
 * Kinds of object (all T_BLOCK10): slot 8 the core; $80.. a moving block (aux: number | way << 4); $A0.. the body's four rows, $B0.. shots. */
enum { BDV_INIT, BDV_FILL, BDV_GATHER, BDV_FIGHT, BDV_SCATTER, BDV_THROW, BDV_END };
enum { BDB_GO_OPEN = 0x80, BDB_GO, BDB_GO_LAST, BDB_GO_SHUT, BDB_BK_OPEN, BDB_BK, BDB_BK_LAST, BDB_BK_SHUT, BDB_TH_OPEN, BDB_TH, BDB_TH_SHUT,
       BDV_ROW = 0xA0, BDS_BIG = 0xB0, BDS_SMALL, BDS_BEAM, BDS_LIGHT, BDS_BOOM };
/* stage RAM (byte 0 is the lift's) */
enum { BDM_ON = 1, BDM_BODY, BDM_BODY2, BDM_OFF, BDM_EYE, BDM_WAY, BDM_TIME, BDM_SHOTS, BDM_TURNS, BDM_GROUP, BDM_DONE, BDM_SIDE, BDM_FROM, BDM_FLASH, BDM_BUILT, BDV_MAGIC = 0xB5, BDV_BEATEN = 0xB6 };
enum { BDV_PAGE = 35, BDV_HOME = 112, BDV_LANE = 168, BDV_DEEP = 246, BDV_PEEP = 224, BDV_LAG = 12, BDV_CORE = 17, BDV_PICS = 34 };
/* ways ($8030D7D0; counts $8030D810), MM10's room px; the last point is the place in the body. Groups $8030D5D8, pictures $8030D870 */
static const uint8_t k_bd_n[16] = {3, 1, 3, 3, 2, 3, 4, 5, 5, 2, 3, 3, 2, 2, 1, 3};
static const uint8_t k_bd_group[16] = {10, 0, 8, 6, 2, 1, 4, 9, 9, 7, 1, 8, 5, 3, 0, 10};
static const uint8_t k_bd_many[12] = {2, 2, 1, 1, 1, 1, 1, 1, 2, 2, 2, 0};
static const uint8_t k_bd_pic[16] = {30, 22, 24, 25, 32, 26, 20, 18, 19, 28, 27, 21, 29, 17, 23, 31};
static const uint8_t k_bd_at[16][6][2] = {
    {{72, 8}, {72, 168}, {120, 168}, {120, 120}}, {{24, 88}, {120, 88}}, {{24, 136}, {168, 136}, {168, 88}, {152, 88}},
    {{24, 152}, {88, 152}, {88, 104}, {104, 104}}, {{24, 168}, {152, 168}, {152, 120}}, {{40, 184}, {40, 136}, {120, 136}, {120, 104}},
    {{56, 184}, {56, 152}, {168, 152}, {168, 72}, {152, 72}}, {{120, 184}, {120, 136}, {56, 136}, {56, 56}, {120, 56}, {120, 72}},
    {{136, 184}, {136, 136}, {200, 136}, {200, 56}, {136, 56}, {136, 72}}, {{200, 184}, {200, 104}, {152, 104}},
    {{216, 184}, {216, 136}, {136, 136}, {136, 104}}, {{232, 168}, {88, 168}, {88, 88}, {104, 88}}, {{232, 152}, {104, 152}, {104, 120}},
    {{232, 136}, {104, 136}, {104, 72}}, {{232, 88}, {136, 88}}, {{184, 8}, {184, 168}, {136, 168}, {136, 120}}};
static const int8_t k_bd_dir[16][2] = {{3, 0}, {3, 1}, {2, 2}, {1, 3}, {0, 3}, {-1, 3}, {-2, 2}, {-3, 1}, {-3, 0}, {-3, -1}, {-2, -2}, {-1, -3}, {0, -3}, {1, -3}, {2, -2}, {3, -1}};
/* the sprites: 0-9 the roller, 10-11 the shot, 12-16 beam and lights, 17 the core looking ahead, 18-33 its eye 3 px that way ($801198A4) */
static int block_canvas10(unsigned i, uint8_t c[EB_H][EB_W])
{
    static uint8_t e[EB_H][EB_W];
    if (i < BDV_CORE) return layout_canvas(0x80, i, c);
    if (!layout_canvas(0x80, 34, c) || !layout_canvas(0x80, 33, e)) return 0;
    const int dx = i > BDV_CORE ? k_bd_dir[i - BDV_CORE - 1][0] : 0, dy = i > BDV_CORE ? k_bd_dir[i - BDV_CORE - 1][1] : 0;
    for (int y = 0; y < EB_H; ++y) for (int x = 0; x < EB_W; ++x) if (c[y][x] == 14) c[y][x] = 15;
    for (int y = 4; y < EB_H - 4; ++y) for (int x = 4; x < EB_W - 4; ++x) if (e[y][x]) c[y + dy][x + dx] = e[y][x];
    return 1;
}
static int bd_hard(void) { return s_mode >= 2; }
static int bd_speed(void) { return bd_hard() ? 0x400 : 0x240; }
static unsigned bd_body(void) { const uint8_t *m = sram(); return (unsigned)(m[BDM_BODY] << 8 | m[BDM_BODY2]); }
static void bd_body_set(unsigned v) { uint8_t *m = sram(); m[BDM_BODY] = (uint8_t)(v >> 8); m[BDM_BODY2] = (uint8_t)v; }
static int bd_px(int i, int p) { return BDV_PAGE * 256 + k_bd_at[i][p][0]; }
static int bd_py(int i, int p) { return k_bd_at[i][p][1] + 16; }
static int bd_phase(void) { return sram()[BDM_ON] == BDV_MAGIC && en_slot_kind(8) == T_BLOCK10 && R(O_PHASE + 8) < 0x80 ? R(O_PHASE + 8) : -1; }
static unsigned bd_away(void)                            /* the blocks that are neither in their places nor in the body */
{
    unsigned v = bd_body();
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == T_BLOCK10 && R(O_PHASE + s) >= BDB_GO_OPEN && R(O_PHASE + s) <= BDB_TH_SHUT) v |= 1u << (R(O_AUX + s) & 15);
    return v;
}
static void bd_floor(int k, int i, int there)            /* the floor's cells go and come back with their blocks */
{
    int on = 0;
    const int c = mm6_crossover_cell_at(k, bd_px(i, 0), bd_py(i, 0), M10_SW_BLOCKS, &on);
    if (c < 0 || on == !there) return;
    if (there) mm6_crossover_unswitch(k, c); else mm6_crossover_switch(k, c);
}
static void block_draw10(int k)                          /* once a frame, from the stage's own (tick_wily3): nothing to remember */
{
    static uint8_t scr[240 * 256];
    static const uint8_t from[3] = {12, 13, 14}, flash[16] = {37, 38, 39, 39, 40, 40, 40, 41, 41, 41, 42, 42, 43, 43, 44, 44};
    const int s = mm6x_x9_stage(k), cam = CAM_X, page = BDV_PAGE, in = R(0x57) == page && !R(0x56), g10 = s_g10;
    uint8_t *m = sram();
    int row = 3;
    if (R(0x57) != page) return;
    if (cyc_mod_isolated() || R(0x51) || R(0x0698) || (R(O_TYPE + 0x16) != 0x80 && R(O_TYPE) != 3 && R(O_TYPE) != 4)) return;
    while (row > 0 && mm6x9_row_own(s, page, row)) --row;
    if (!row || !in || !bt_begin(s, cam)) return;
    const int on = m[BDM_ON] == BDV_MAGIC, over = m[BDM_ON] == BDV_BEATEN || (on && bd_phase() == BDV_END);
    const unsigned body = on ? bd_body() : 0, away = over ? 0xFFFF : on ? bd_away() : 0;
    s_g10 = 1;
    mm6x9_lend_rows(page, 1u << row);
    set_bg_row(0x80, row, from, 0);
    memset(scr, 0, sizeof scr);
    for (int i = 0; i < 16; ++i) {
        const int n = k_bd_n[i];
        if (body >> i & 1) (void)layout_put(0x80, k_bd_pic[i], scr, 256, 240, k_bd_at[i][n][0], bd_py(i, n) + (int8_t)m[BDM_OFF]);
        else if (!(away >> i & 1)) (void)layout_put(0x80, 35, scr, 256, 240, k_bd_at[i][0][0], bd_py(i, 0));
    }
    if (on && m[BDM_FLASH]) { (void)layout_put(0x80, flash[16 - m[BDM_FLASH]], scr, 256, 240, 128, BDV_HOME + (int8_t)m[BDM_OFF]); --m[BDM_FLASH]; }
    s_g10 = g10;
    for (int c = 16; c < 15 * 16; ++c) {
        static const uint8_t to[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 1, 2, 3, 3};
        const int x0 = (c & 15) * 16, y0 = (c >> 4) * 16;
        uint8_t tile[4], bg, v[256];
        int n = 0;
        if (mm6x9_cell(s, page, c & 15, c >> 4, tile, &bg) < 0) continue;
        for (int i = 0; i < 256; ++i) { const int q = scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]; v[i] = to[q & 15]; n += q != 0; }
        if (n) { bt_cell(v, tile); bg = (uint8_t)row; }
        else for (int i = 5; i < 11; ++i)                /* a hole in the floor */
            if (k_bd_at[i][0][1] == 184 && k_bd_at[i][0][0] >> 4 == (c & 15) && bd_py(i, 0) >> 4 == c >> 4 && !over) memset(tile, 0, 4);
        en_put_cell(page * 256 + x0, y0, tile, bg);
    }
    bt_end("Block Devil");
}
static void bd_aim(int x, int y, int *dx, int *dy)       /* Mega Man, 10 px over his feet */
{
    int X, Y; en_player_pos(&X, &Y);
    *dx = X - x; *dy = Y + PLAYER_FEET - 10 - y;
}
static void bd_roll(Obj *o, int flat)                    /* motions 3 and 2: 3, then 4 5 6 3 or 7 8 9 3 round, 5 frames each */
{
    static const uint8_t pic[2][5] = {{3, 7, 8, 9, 3}, {3, 4, 5, 6, 3}};
    if (o->right != flat) { o->right = flat; o->timer = 0; }
    en_hold(o, pic[flat][o->timer / 5]);
    if (++o->timer == 25) o->timer = 5;
}
static int bd_step(Obj *o, int x, int y)                 /* along the way: 1 there */
{
    const int v = bd_speed(), flat = px(o->x) != x;
    int32_t *p = flat ? &o->x : &o->y;
    const int32_t to = (flat ? x : y) * 256, d = to - *p;
    bd_roll(o, flat);
    if (abs(d) > v) { *p += d < 0 ? -v : v; return 0; }
    *p = to;
    return px(o->x) == x && px(o->y) == y;
}
static void bd_block(Obj *o)
{
    uint8_t *m = sram();
    const int i = o->aux & 15, leg = o->aux >> 4, n = k_bd_n[i], ph = o->phase;
    if (bd_phase() < 0 || bd_phase() == BDV_END) { harmless(o); SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = 5; return; }
    shot_box(o, 3, 14, 14);
    o->hidden = 0;
    switch (ph) {
    case BDB_GO_OPEN: case BDB_BK_OPEN: case BDB_TH_OPEN:   /* motion 1 */
        en_hold(o, o->timer / 5);
        if (++o->timer < 15) break;
        o->timer = 0; ++o->phase;
        if (ph != BDB_TH_OPEN) break;
        {                                                /* the way of its first step ($80119588) */
            const int dx = k_bd_at[i][1][0] - k_bd_at[i][0][0], dy = k_bd_at[i][1][1] - k_bd_at[i][0][1];
            o->vx = dx > 0 ? 0x600 : dx < 0 ? -0x600 : 0; o->vy = dx ? 0 : dy > 0 ? 0x600 : -0x600;
            SFX10(SE10_BD_THROW, SE9_BLOCK_UP, 0x27);
        }
        break;
    case BDB_GO: case BDB_BK: {
        const int to = ph == BDB_GO ? leg + 1 : leg - 1;
        if (!bd_step(o, bd_px(i, to), bd_py(i, to))) break;
        o->aux = i | to << 4;
        if (to != (ph == BDB_GO ? n : 0)) break;
        if (ph == BDB_GO) ++m[BDM_DONE];
        ++o->phase;
        break; }
    case BDB_GO_LAST: case BDB_BK_LAST:                    /* to the end of the turn */
        bd_roll(o, o->right);
        if (o->timer == 5) { o->timer = 0; ++o->phase; }
        break;
    case BDB_TH: {
        const int32_t x0 = bd_px(i, 0) * 256, y0 = bd_py(i, 0) * 256;
        const int side = k_bd_at[i][1][0] != k_bd_at[i][0][0];
        const int way = k_bd_at[i][1][side ? 0 : 1] > k_bd_at[i][0][side ? 0 : 1] ? 1 : -1;
        bd_roll(o, side);
        if (side) { o->x += o->vx - 0x20 * way; o->vx -= 0x40 * way; } else { o->y += o->vy - 0x20 * way; o->vy -= 0x40 * way; }
        if ((side ? (o->x - x0) * way : (o->y - y0) * way) > 0) break;
        o->x = x0; o->y = y0; o->vx = o->vy = 0; o->timer = 0; o->phase = BDB_TH_SHUT;
        break; }
    default:                                             /* motion 4 */
        en_hold(o, 2 - o->timer / 3);
        if (++o->timer < 9) break;
        if (ph == BDB_GO_SHUT) bd_body_set(bd_body() | 1u << i);
        else { bd_floor(o->stage, i, 1); if (ph == BDB_BK_SHUT) ++m[BDM_DONE]; }
        o->fate = 2;
    }
}
static void bd_row(Obj *o)                               /* a row of the body, or what is there of it */
{
    const int r = o->phase & 3;
    const unsigned body = bd_body();
    int x0 = 999, x1 = 0;
    W(O_INBOX + o->slot, 0);
    o->hidden = 1; en_hold(o, 0);
    if (bd_phase() < 0 || bd_phase() == BDV_END) { harmless(o); o->fate = 2; return; }
    for (int i = 0; i < 16; ++i) {
        const uint8_t *p = k_bd_at[i][k_bd_n[i]];
        if (!(body >> i & 1) || (p[1] - 72) / 16 != r) continue;
        if (p[0] < x0) x0 = p[0];
        if (p[0] > x1) x1 = p[0];
    }
    o->y = (88 + 16 * r + (int8_t)sram()[BDM_OFF]) * 256;
    if (!x1) { harmless(o); o->x = (BDV_PAGE * 256 + 128) * 256; return; }
    o->x = (BDV_PAGE * 256 + (x0 + x1) / 2) * 256;
    shot_box(o, 3, x1 - x0 + 14, 14);
}
static void bd_shot(Obj *o)
{
    const int t = o->timer;
    const uint8_t *m = sram();
    o->hidden = 0;
    if (o->phase == BDS_BOOM) { harmless(o); o->hidden = 1; if (o->aux) { --o->aux; return; } SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = 5; return; }
    if (bd_phase() < 0 || bd_phase() == BDV_END) { harmless(o); o->fate = 2; return; }
    if (++o->timer >= 240) o->timer = 0;
    switch (o->phase) {
    case BDS_LIGHT:                                       /* motion 7, on the core; aux frames */
        harmless(o);
        o->x = en_get_x(8); o->y = en_get_y(8);
        en_hold(o, t < 3 ? 14 : (t / 3 & 1) ? 16 : 15);
        if (!o->aux--) o->fate = 2;
        return;
    case BDS_BEAM:
        shot_box(o, 4, 26, 12);
        en_hold(o, 12 + (t >> 1 & 1));
        o->x += o->vx;
        break;
    case BDS_SMALL: {
        box(o, 1, 3, 8, 8);
        en_hold(o, 14 + (t >> 1) % 3);
        if (en_take_hits(o)) { o->fate = 5; return; }
        en_move_free(o);
        const int by = px(o->y) - BDV_HOME - (int8_t)m[BDM_OFF];
        if (bd_body() && abs(px(o->x) - BDV_PAGE * 256 - 128) < 35 && abs(by) < 35) { o->fate = 5; return; }   /* ($8011A02C: on the blocks) */
        break; }
    default: {                                           /* BDS_BIG */
        static const int16_t k[4][2] = {{0x2EA, 0x1F2}, {0x2EA, -0x1F2}, {0x157, 0x33B}, {0x157, -0x33B}};
        int turn = -1;
        shot_box(o, 4, 18, 18);
        en_hold(o, 10 + (t >> 1 & 1));
        o->x += o->vx;
        const int x = px(o->x), y = px(o->y), sx = o->vx < 0 ? -4 : 4;
        if (wall(o, x + sx, y - 4) || wall(o, x + sx, y)) turn = o->vx < 0 ? 0 : 2;
        else {
            o->y += o->vy;
            const int yy = px(o->y) + (o->vy < 0 ? -4 : 4);
            if (wall(o, x - 4, yy) || wall(o, x, yy)) turn = o->vy < 0 ? 1 : 3;
        }
        if (turn < 0) break;
        for (int i = 0; i < 4; ++i) {
            const int a = bd_hard() ? k[i][0] * 9 / 7 : k[i][0], b = bd_hard() ? k[i][1] * 9 / 7 : k[i][1];
            const int c = child(o, x, px(o->y), 0, BDS_SMALL);
            if (c >= 0) en_set_speed(c, turn == 0 ? a : turn == 2 ? -a : turn == 1 ? -b : b, turn == 0 ? b : turn == 2 ? -b : turn == 1 ? a : -a);
        }
        SFX10(SE10_BD_BREAK, SE9_EXPLOSION, 0x27);
        MTRACE("shot broken at %d, %d (%d)\n", x & 255, px(o->y), turn);
        o->fate = 2;
        return; }
    }
    if (en_offscreen(o)) o->fate = 2;
}
/* once a frame, on every page of the stage: what he took is back when nobody is in his room, and when Mega Man beams in */
static void block_tick10(int k)
{
    uint8_t *m = sram();
    if (cyc_mod_isolated()) return;
    if (R(0x57) != BDV_PAGE || R(O_TYPE) == 3) {
        if (m[BDM_ON] == BDV_MAGIC || m[BDM_ON] == BDV_BEATEN) m[BDM_ON] = 0;          /* (elsewhere the lift's bytes: a page number there) */
        if (!R(0x58) && mm6x_group_on(k, M10_SW_BLOCKS)) mm6_crossover_unswitch_group(k, M10_SW_BLOCKS);
    }
    block_draw10(k);
}
/* the blocks whose turn it is start; one that finds no object free goes a frame later */
static void bd_send(Obj *o, unsigned which, int phase)
{
    for (int i = 0; i < 16; ++i) {
        if (!(which >> i & 1)) continue;
        const int back = phase == BDB_BK_OPEN, at = back ? k_bd_n[i] : 0;
        const int s = child(o, bd_px(i, at), bd_py(i, at), phase != BDB_TH_OPEN, phase);
        if (s < 0) continue;
        W(O_AUX + s, i | at << 4);
        if (back) bd_body_set(bd_body() & ~(1u << i)); else bd_floor(o->stage, i, 0);
    }
}
static unsigned bd_of_group(int g) { unsigned v = 0; for (int i = 0; i < 16; ++i) if (k_bd_group[i] == g) v |= 1u << i; return v; }
static void bd_go(Obj *o, int phase) { o->phase = phase; o->aux = 0; o->timer = 0; o->vx = o->vy = 0; MTRACE("Block Devil phase %d, x %d\n", phase, px(o->x) & 255); }
static void bd_next(Obj *o) { ++o->aux; o->timer = 0; }
static int bd_to(int32_t *v, int to)                     /* the core on its way: 1 there */
{
    const int32_t d = to * 256 - *v;
    if (abs(d) <= bd_speed()) { *v = to * 256; return 1; }
    *v += d < 0 ? -bd_speed() : bd_speed();
    return 0;
}
static void bd_fight(Obj *o)                             /* $80117DBC; BDM_WAY 1 down, 255 up; BDM_TIME the stop's frames */
{
    uint8_t *m = sram();
    const int many = bd_hard() ? 4 : 2, v = (int8_t)m[BDM_WAY] * (bd_hard() ? 2 : 1), x = px(o->x), y = px(o->y);
    int dx, dy;
    if (o->aux == 1) { if (++o->timer >= 30) bd_go(o, BDV_SCATTER); return; }
    if (!m[BDM_WAY]) { m[BDM_WAY] = chance(o) & 0x40 ? 1 : 0xFF; m[BDM_TIME] = m[BDM_TURNS] = m[BDM_SHOTS] = 0; MTRACE("first %s\n", m[BDM_WAY] == 1 ? "down" : "up"); return; }
    const int home = BDV_HOME + (int8_t)m[BDM_OFF], low = (int8_t)m[BDM_WAY] < 0;   /* (at a stop the way is turned already) */
    if (m[BDM_TIME]) {
        if (!--m[BDM_TIME]) return;
        bd_aim(x, y, &dx, &dy);
        if (!low && m[BDM_TIME] == 60) {                  /* at the top: the aimed shot */
            const int c = child(o, x, y, 0, BDS_BIG), v0 = bd_hard() ? 0x380 : 0x280;
            int d = (int)isqrt((uint32_t)(dx * dx + dy * dy) * 256);
            if (!d) d = 1;
            if (c >= 0) en_set_speed(c, dx * v0 * 16 / d, dy * v0 * 16 / d);
            SFX10(SE10_BD_SHOT, SE9_CANNON, 0x27);
            m[BDM_EYE] = 0;
            MTRACE("aimed shot from %d, %d: %d, %d\n", x & 255, y, dx, dy);
        }
        if (low && m[BDM_SHOTS] && m[BDM_TIME] == 40 * many + 70 - 40 * (many - m[BDM_SHOTS] + 1)) {
            const int c = child(o, x, y, dx > 0, BDS_BEAM);
            if (c >= 0) en_set_speed(c, dx > 0 ? 0x400 : -0x400, 0);
            SFX10(SE10_BD_BEAM, SE9_CANNON, 0x27);
            MTRACE("beam at %d\n", y);
            if (!--m[BDM_SHOTS]) m[BDM_EYE] = 0;
        }
        if (low && m[BDM_SHOTS]) {                        /* it follows him */
            o->y += dy + y == home ? 0 : dy + y < home ? -0x80 : 0x80;
            if (o->y < (home - 8) * 256) o->y = (home - 8) * 256;
            if (o->y > (home + 8) * 256) o->y = (home + 8) * 256;
        } else if (o->y != home * 256) o->y += o->y < home * 256 ? 0x80 : -0x80;
        return;
    }
    const int off = (int8_t)m[BDM_OFF] + v;
    m[BDM_OFF] = (uint8_t)off; o->y = (BDV_HOME + off) * 256;
    if (m[BDM_TURNS] == 2) {
        if (off * v < 0) return;
        m[BDM_OFF] = 0; m[BDM_WAY] = 0; o->y = BDV_HOME * 256;
        bd_next(o);
        return;
    }
    if (off * (v < 0 ? -1 : 1) < 48) return;
    m[BDM_OFF] = (uint8_t)(v < 0 ? -48 : 48); o->y = (BDV_HOME + (v < 0 ? -48 : 48)) * 256;
    ++m[BDM_TURNS]; m[BDM_EYE] = 1; m[BDM_WAY] = (uint8_t)-m[BDM_WAY];
    m[BDM_TIME] = (uint8_t)(v < 0 ? 108 : 40 * many + 70); m[BDM_SHOTS] = (uint8_t)(v < 0 ? 0 : many);
    const int c = child(o, x, px(o->y), 0, BDS_LIGHT);
    if (c >= 0) W(O_AUX + c, v < 0 ? 48 : 40 * many);
}
static void ai_block10(Obj *o)
{
    uint8_t *m = sram();
    const int page = BDV_PAGE * 256;
    if (o->phase >= 0x80) { if (o->phase >= BDS_BIG) bd_shot(o); else if (o->phase >= BDV_ROW) bd_row(o); else bd_block(o); return; }
    o->hidden = 1; o->right = 0;
    if (b4w_moved_now(o)) { harmless(o); return; }
    if (o->phase == BDV_INIT) {
        harmless(o); en_hold(o, BDV_CORE);
        if (CAM_X != page || !b5w_player_free() || R(O_XPAGE) != BDV_PAGE || R(O_YPAGE)) return;
        memset(m + 1, 0, EN_STAGE_RAM - 1);
        m[BDM_ON] = BDV_MAGIC; m[BDM_SIDE] = 1; m[BDM_FROM] = 0xFF;   /* (the first middle one: $801178DC) */
        mm6_crossover_unswitch_group(o->stage, M10_SW_BLOCKS);
        o->phase = BDV_FILL; o->timer = 0; o->aux = 0; o->x = (page + 128) * 256; o->y = BDV_DEEP * 256;
        SOUND(0x0C);
        o->slot = b4w_to_slot8(o->slot);
        MTRACE("the Block Devil\n");
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;                    /* (the bar's byte: $FF empty) */
    if (R(O_XPAGE) == BDV_PAGE && !R(O_YPAGE) && R(O_Y) < 44 && (R(O_X) >> 6 == 1 || R(O_X) >> 6 == 2) && pl_alive()) W(O_Y, 44);   /* the shutter he came through is shut */
    if (o->phase == BDV_FILL) {
        harmless(o); en_hold(o, BDV_CORE);
        b2w_lock_input(1);
        if (!o->timer) b4w_start_bar(o);
        if (o->timer++ % 4 == 0 && o->hp < 0x1B) { ++o->hp; SFX10(SE10_GAGE, 6, 0x31); }
        if (o->hp < 0x1B || o->timer < 120) return;
        b2w_lock_input(0);
        MTRACE("bar full\n");
        bd_go(o, BDV_GATHER);
        return;
    }
    if (o->phase == BDV_END) {
        harmless(o);
        if (o->timer++ == 0) return;
        W(0x0642, 0); o->fate = 4; m[BDM_ON] = BDV_BEATEN;
        mm6_wily10_boss_down(o->stage, 180);
        return;
    }
    for (int r = 0; r < 4; ++r) {                        /* the body's rows */
        int s = FIRST_SLOT;
        while (s <= LAST_SLOT && !(en_slot_kind(s) == T_BLOCK10 && R(O_PHASE + s) == BDV_ROW + r)) ++s;
        if (s > LAST_SLOT) { child(o, page + 128, 88 + 16 * r, 0, BDV_ROW + r); break; }
    }
    int bare = 1;
    switch (o->phase) {
    case BDV_GATHER:
        if (!o->aux) {
            if (m[BDM_DONE] == k_bd_many[m[BDM_GROUP]]) { ++m[BDM_GROUP]; m[BDM_DONE] = 0; }
            if (m[BDM_GROUP] == 11) { bd_next(o); break; }
            bd_send(o, bd_of_group(m[BDM_GROUP]) & ~bd_away(), BDB_GO_OPEN);
            bare = 0;
        } else if (o->aux == 1) { if (++o->timer > BDV_LAG) bd_next(o); else bare = 0; }
        else if (o->aux == 2) { if (bd_to(&o->y, BDV_LANE)) bd_next(o); }
        else if (o->aux == 3) { if (bd_to(&o->x, page + 128)) bd_next(o); }
        else if (o->aux == 4) {
            if (!bd_to(&o->y, BDV_HOME)) break;
            SFX10(SE10_BD_WHOLE, SE9_BLOCK_UP, 0x27);
            m[BDM_FLASH] = 16; m[BDM_BUILT] = 1; m[BDM_WAY] = 0;
            MTRACE("body %04X\n", bd_body());
            bd_next(o);
        } else if (++o->timer > 60) bd_go(o, BDV_FIGHT);
        break;
    case BDV_FIGHT: bd_fight(o); break;
    case BDV_SCATTER: {
        static const uint8_t to[3] = {48, 128, 208};
        if (!o->aux) {
            int n = chance(o) % 2;                       /* one of the other two */
            m[BDM_BUILT] = 0; m[BDM_EYE] = 0;
            m[BDM_SIDE] = (uint8_t)(n + (n >= m[BDM_SIDE]));
            bd_next(o);
        }
        if (o->aux == 1) { if (bd_to(&o->y, BDV_LANE)) bd_next(o); }
        else if (o->aux == 2) { if (bd_to(&o->x, page + to[m[BDM_SIDE] % 3])) bd_next(o); }
        else if (o->aux == 3) { if (bd_to(&o->y, BDV_DEEP)) { bd_next(o); m[BDM_GROUP] = 11; m[BDM_DONE] = 0; } }
        else {
            bare = 0;
            if (++o->timer <= BDV_LAG && o->aux == 4) break;
            if (o->aux == 4) o->timer = BDV_LAG;
            if (o->aux == 4 && m[BDM_GROUP] && m[BDM_DONE] == k_bd_many[m[BDM_GROUP]]) { --m[BDM_GROUP]; m[BDM_DONE] = 0; }
            bd_send(o, bd_of_group(m[BDM_GROUP]) & bd_body(), BDB_BK_OPEN);
            if (o->aux == 4 && !m[BDM_GROUP]) bd_next(o);
            else if (o->aux == 5 && o->timer > 120 && !(bd_away())) { m[BDM_GROUP] = m[BDM_DONE] = 0; bd_go(o, BDV_THROW); }
        }
        break; }
    default:                                             /* BDV_THROW */
        if (!o->aux) {
            m[BDM_FROM] = (uint8_t)(m[BDM_FROM] == 0xFF ? (chance(o) & 0x20) != 0 : !m[BDM_FROM]);
            m[BDM_GROUP] = m[BDM_FROM] ? 15 : 0;
            bd_next(o);
        }
        if (o->aux == 1) { if (++o->timer > BDV_LAG) bd_next(o); else bare = 0; }
        else if (o->aux == 2) { if (bd_to(&o->y, BDV_PEEP)) { m[BDM_EYE] = 2; bd_next(o); } }
        else if (o->aux == 3) { if (++o->timer > 120) bd_next(o); }
        else if (o->aux == 4) {
            const int i = m[BDM_GROUP];
            if (i < 16 && !m[BDM_DONE]) { bd_send(o, 1u << i & ~bd_away(), BDB_TH_OPEN); m[BDM_DONE] = bd_away() >> i & 1; }
            if (++o->timer <= (bd_hard() ? 8 : 16)) break;
            if (i == (m[BDM_FROM] ? 0 : 15)) { m[BDM_EYE] = 0; bd_next(o); break; }
            m[BDM_GROUP] = (uint8_t)(m[BDM_FROM] ? i - 1 : i + 1); m[BDM_DONE] = 0; o->timer = 0;
        } else if (o->aux == 5) { if (++o->timer > 120) bd_next(o); }
        else if (bd_to(&o->y, BDV_DEEP)) { m[BDM_GROUP] = m[BDM_DONE] = 0; bd_go(o, BDV_GATHER); }
    }
    /* the core */
    if (!bare) harmless(o);
    else {
        box(o, 1, 4, 18, 18);
        const int own = mm6_weapons_selected(), hp0 = o->hp, v = R(O_INBOX + 8);
        int r = en_boss_hits(o);
        if (o->hp < hp0 || r == 2) {
            const int more = v >> 4 != 0xE ? 0 : own == 62 && (v & 15) >= 4 ? 2 : own == 63 ? 1 : 0;   /* MM10's row: Thunder Wool's lightning 3, Rebound Striker 2 */
            W(0x0640, 20);
            o->hp -= r == 2 ? 0 : more;
            if (o->hp < 0) { o->hp = -1; r = 2; }
            MTRACE("hp %d\n", o->hp + 1);
        }
        if (r == 2) {                                    /* beaten ($8011897C, $8011A0A0): the blocks burst, but not those of the whole body */
            const unsigned gone = m[BDM_BUILT] ? 0 : ~bd_away() | bd_body();
            int n = 0;
            o->fate = 0; o->flash = 0;
            for (int s = FIRST_SLOT + 1; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == T_BLOCK10 && R(O_PHASE + s) >= BDV_ROW) W(O_TYPE + s, 0);
            for (int i = 0; i < 16; ++i) {
                if (!(gone >> i & 1)) continue;
                const int at = bd_body() >> i & 1 ? k_bd_n[i] : 0, s = child(o, bd_px(i, at), bd_py(i, at), 0, BDS_BOOM);
                if (s >= 0) W(O_AUX + s, n++ / 4 * 4);
            }
            bd_body_set(0); m[BDM_FLASH] = 0;
            mm6_crossover_unswitch_group(o->stage, M10_SW_BLOCKS);   /* (MM10 leaves the floor open; here he stands until he is taken out) */
            o->phase = BDV_END; o->timer = 0;
            return;
        }
    }
    o->hidden = px(o->y) >= BDV_DEEP;
    int pic = BDV_CORE;
    if (m[BDM_EYE]) {
        int dx, dy, best = 0;
        long most = -1;
        if (m[BDM_EYE] == 1) bd_aim(px(o->x), px(o->y), &dx, &dy);
        else { const int i = m[BDM_GROUP] & 15; dx = bd_px(i, 0) - px(o->x); dy = bd_py(i, 0) - px(o->y); }
        static const int16_t c16[5] = {256, 237, 181, 98, 0};
        for (int d = 0; d < 16; ++d) {
            const int q = d & 3, c = c16[q], n = c16[4 - q];
            const int ux = d < 4 ? c : d < 8 ? -n : d < 12 ? -c : n, uy = d < 4 ? n : d < 8 ? c : d < 12 ? -n : -c;
            const long v = (long)ux * dx + (long)uy * dy;
            if (v > most) { most = v; best = d; }
        }
        if (dx || dy) pic += 1 + best;
    }
    en_hold(o, pic);
}
#endif

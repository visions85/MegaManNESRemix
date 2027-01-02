/* [MM7] The Wily Machine of Wily 4 (TWMachine $4BD600, TMiniMachine $4BFC88, TWGas), and what it shares with the capsule after it (mm6_b7_capsule.h); read
 * by mm6_e7_wily4.h. The room is black: machine and capsule are drawn into its background, the colours that have no room there (its hat's orange, Wily's
 * skin) and all that flies about are sprites. Heights are the demake's + 16. */
enum { W4_PAGE = 15, W4_FLOOR = 208, W4_MACHINE = 0xA5, W4_CAPSULE = 0xA6 };
/* stage RAM of both. Places in 1/64 px of the room, 16 bits, low byte first; angles: 256 a turn */
enum { W4_WHO, W4_X, W4_Y = 3, W4_T = 5, W4_VX = 7, W4_NEXT = 9, W4_FAR = 11, W4_NEAR, W4_SUM, W4_V34, W4_V30, W4_STAND, W4_FACE, W4_STEPS, W4_PAUSE, W4_LEFT, W4_SUB, W4_QUAKE,
       W4_LIGHT, W4_HELD, W4_OPEN, W4_STEP, W4_TICK, W4_LOOPS, W4_HURT, W4_WHITE,
       W4_RING, W4_RINGX, W4_RINGY, W4_BOLT, W4_BOLTY, W4_ALARM = W4_BOLTY + 2, W4_WORDS, W4_CHARS, W4_WAIT, W4_NEXTKEY, W4_END };
_Static_assert(W4_END <= OWN7, "Wily 4's bytes");
enum { WH_FREE, WH_HELD, WH_WALK, WH_LAST, WH_CHARGE, WH_LOOK, WH_JUMP, WH_BACK, WH_ON };   /* W4_HELD: the players' pads */
#define W4TRACE(...) do { if (en_trace()) fprintf(stderr, "[wily4] " __VA_ARGS__); } while (0)
static int w4_get7(int at) { return (int16_t)(ram7()[at] | ram7()[at + 1] << 8); }
static void w4_set7(int at, int v) { ram7()[at] = (uint8_t)v; ram7()[at + 1] = (uint8_t)(v >> 8); }
static int w4_int7(int at) { return w4_get7(at) >> 6; }
static int w4_sin7(int a) { return sin256((a & 255) << 8); }
static int w4_cos7(int a) { return sin256((a + 64 & 255) << 8); }
static int w4_room7(void) { return R(0x57) == W4_PAGE && !R(0x58) && !R(0x56); }

/* ---- the players' pads in the scenes (each looks at his own) ----
 * WALK: to x 48 (the machine) or 96 (the capsule's end), where he looks to the right; HELD: he looks to the middle; CHARGE: he holds his buster; LOOK: to and
 * fro; JUMP, BACK: back out of the way; ON: closer again */
static int w4_goal7(void) { return ram7()[W4_WHO] == W4_CAPSULE ? 96 : 48; }
static void w4_pad7(int held, int pressed)               /* what he does; two players: MM6 gets it from mm6_coop.c, which writes these four again */
{
    static const uint8_t way[4] = {0, 1, 2, 2};
    W(0x40, held); W(0x42, pressed); W(0x99, way[held & 3]); W(0x9A, pressed & 0x80);
    mm6_coop_pad(held, pressed);
}
static void w4_listen7(void)
{
    const int h = ram7()[W4_HELD], x = R(O_X), t = w4_get7(W4_T), goal = w4_goal7();
    if (!h || R(O_XPAGE) != W4_PAGE || (ram7()[W4_WHO] != W4_MACHINE && ram7()[W4_WHO] != W4_CAPSULE)) return;
    const int a = mm6_coop_held() & 0x80, bit = 1 << (mm6_coop_seat() & 1), was = ram7()[W4_WAIT] & bit, charge = R(0x9E);
    if (a && !was) ram7()[W4_NEXTKEY] = 1;
    if (a) ram7()[W4_WAIT] |= bit; else ram7()[W4_WAIT] &= ~bit;
    held_input(h == WH_LAST);
    if (h != WH_CHARGE) calm7();
    if (!pl_alive()) return;
    switch (h) {
    case WH_WALK: if (abs(x - goal) > 1) w4_pad7(x < goal ? 1 : 2, 0); else face7(1); break;
    case WH_HELD: if (ram7()[W4_WHO] == W4_CAPSULE && !ram7()[W4_OPEN]) face7(x < 128); break;
    case WH_CHARGE: if (!R(0x0699)) { w4_pad7(0x40, 0); W(0x9E, charge); } break;   /* (MM6 charges while B is down; no press, so no shot) */
    case WH_LOOK: face7(t / 20 & 1); break;
    case WH_JUMP: face7(1); w4_pad7(0x80, 0x80); break;
    case WH_BACK: face7(1); if (R(0x94) == 7 && x > 24) W(O_X, x - 1 - (t % 5 < 2)); break;
    case WH_ON: face7(1); if (t % 20 == 0) W(O_X, x + 1); break;
    }
}
static int w4_there7(void)
{
    int there = 1;
    MM6_EACH_PLAYER if (pl_alive() && (abs(R(O_X) - w4_goal7()) > 1 || R(0x94) > 2)) there = 0;
    return there;
}

/* ---- drawn into the background ---- */
static uint8_t s_w4px[240 * 256];                        /* this frame's picture: NES colours, 0 nothing (made anew each time) */
static uint8_t *s_w4ex;                                  /* ... and what of it is right of the console's picture (mm6_edge.h) */
static void w4_put7(const char *sheet, int x, int y, int sx, int sy, int w, int h, int left)
{
    int W_ = 0, H_ = 0;
    const uint8_t *p = mm6_rm7_sheet(sheet, &W_, &H_);
    if (!p || sx + w > W_ || sy + h > H_) return;
    for (int j = 0; j < h; ++j) for (int i = 0; i < w; ++i) {
        const uint8_t v = p[(sy + j) * W_ + sx + (left ? w - 1 - i : i)];
        const int X = x + i, Y = y + j;
        if (v == 255 || X < 0 || X >= 256 + MM6_EDGE_W || Y < 0 || Y >= W4_FLOOR) continue;
        uint8_t *to = X < 256 ? s_w4px + Y * 256 + X : s_w4ex ? s_w4ex + Y * MM6_EDGE_W + X - 256 : NULL;
        if (to) *to = (v & 15) >= 13 ? 0x0F : (v & 0x3F) == 0x20 ? 0x30 : v & 0x3F;
    }
}
/* Its colours, with the sprites: the NMI sends both. white: as wmachine.pc has it, all but the dark blue */
static int w4_rows7(int s, uint8_t bg[3])                /* the page's three free colour rows */
{
    int n = 0;
    for (int r = 3; r >= 0 && n < 3; --r) if (!mm6x9_row_own(s, W4_PAGE, r)) bg[n++] = (uint8_t)r;
    return n == 3;
}
static uint8_t w4_white7(int c, int white) { return white && c != 0x11 && c != 0x37 ? 0x30 : (uint8_t)c; }
static void w4_colours7(int s, const uint8_t row[3][3], int white)
{
    uint8_t bg[3] = {0}, c[3];
    if (!w4_rows7(s, bg)) return;
    mm6x9_lend_rows(W4_PAGE, 1u << bg[0] | 1u << bg[1] | 1u << bg[2]);
    for (int r = 0; r < 3; ++r) { for (int i = 0; i < 3; ++i) c[i] = w4_white7(row[r][i], white); put_colours(0x0361 + 4 * bg[r], c); }
}
/* the cells, right after the NMI: each has the one of the three rows that loses the least. (In the middle of the frame, as it was, the screen had the machine of
 * a frame ago above line 62 and this one's below: it was torn there whenever it moved, F9 report 085128) */
static void w4_show7(int k, int s, const uint8_t row[3][3])
{
    static uint8_t tiles[13 * 16][4], rows[13 * 16];
    uint8_t fit[3][64], bg[3] = {0};
    int far_[3][64];
    uint64_t lent[4] = {0};
    if (!bt_begin(s, W4_PAGE * 256) || !w4_rows7(s, bg)) return;
    const int white = R(0x0362 + 4 * bg[1]) == 0x30;     /* (it has just been sent) */
    for (int r = 0; r < 3; ++r) {
        for (int q = 0; q < 64; ++q) {
            const unsigned a = mm6_select_nes_rgb(w4_white7(q, white));   /* (white already: by its own colour a dark red was nearer to black, and stood there as a black block) */
            far_[r][q] = 1 << 30;
            for (int i = 0; i < 4; ++i) {
                const unsigned b = i ? mm6_select_nes_rgb(w4_white7(row[r][i - 1], white)) : 0;
                const int d0 = (int)(a >> 16 & 255) - (int)(b >> 16 & 255), d1 = (int)(a >> 8 & 255) - (int)(b >> 8 & 255), d2 = (int)(a & 255) - (int)(b & 255);
                const int d = (d0 * d0 * 5 + d1 * d1 * 8 + d2 * d2 * 7) / 100;
                if (d < far_[r][q]) { far_[r][q] = d; fit[r][q] = (uint8_t)i; }
            }
        }
        far_[r][0] = far_[r][0x0F] = 0; fit[r][0] = 0; fit[r][0x0F] = row[r][2] == 0x0F ? 3 : 0;   /* (black of its own, while what is behind changes) */
    }
    for (int c = 0; s_w4ex && c < 13 * (MM6_EDGE_W / 16); ++c) {   /* (the part right of the console's picture: no tiles, but the same three rows) */
        uint8_t *from = s_w4ex + c / (MM6_EDGE_W / 16) * 16 * MM6_EDGE_W + c % (MM6_EDGE_W / 16) * 16;
        int best = 0, least = 1 << 30;
        for (int r = 0; r < 3; ++r) {
            int lost = 0;
            for (int i = 0; i < 256; ++i) lost += far_[r][from[(i >> 4) * MM6_EDGE_W + (i & 15)]];
            if (lost < least) { least = lost; best = r; }
        }
        for (int i = 0; i < 256; ++i) {
            uint8_t *q = from + (i >> 4) * MM6_EDGE_W + (i & 15);
            const int f = *q ? fit[best][*q] : 0, full = f ? row[best][f - 1] : 0x0F;
            if (*q) *q = (uint8_t)(f && white && full != 0x11 && full != 0x37 ? 0x30 : full);
        }
    }
    for (int near_ = 0; near_ <= 10; near_ += 2) {       /* more tiles than there are: small differences go */
        s_bt.used = s_bt.lost = 0; s_bt.near_ = near_;
        for (int c = 0; c < 13 * 16; ++c) {
            const uint8_t *from = s_w4px + (c >> 4) * 16 * 256 + (c & 15) * 16;
            int cnt[64] = {0}, best = 0, least = 1 << 30;
            uint8_t v[256];
            if (mm6x9_cell(s, W4_PAGE, c & 15, c >> 4, tiles[c], &rows[c]) < 0) return;
            for (int i = 0; i < 256; ++i) ++cnt[from[(i >> 4) * 256 + (i & 15)]];
            if (cnt[0] == 256) continue;
            for (int r = 0; r < 3; ++r) {
                int lost = 0;
                for (int q = 1; q < 64; ++q) if (cnt[q]) lost += cnt[q] * far_[r][q];
                if (lost < least) { least = lost; best = r; }
            }
            for (int i = 0; i < 256; ++i) v[i] = fit[best][from[(i >> 4) * 256 + (i & 15)]];
            for (int q = 0; near_ && q < 4; ++q) {       /* (a dot or two alone in a tile: not at all, rather than somewhere else in it) */
                int dots = 0;
                for (int i = 0; i < 64; ++i) dots += v[((q >> 1) * 8 + (i >> 3)) * 16 + (q & 1) * 8 + (i & 7)] != 0;
                for (int i = 0; dots <= 1 + near_ / 4 && i < 64; ++i) v[((q >> 1) * 8 + (i >> 3)) * 16 + (q & 1) * 8 + (i & 7)] = 0;
            }
            bt_cell(v, tiles[c]);
            rows[c] = bg[best];
            for (int i = 0; s_w4ex && i < 256; ++i) {
                const int full = v[i] ? row[best][v[i] - 1] : 0;
                mm6_edge_inside()[((c >> 4) * 16 + (i >> 4)) * 256 + (c & 15) * 16 + (i & 15)] = (uint8_t)(v[i] && white && full != 0x11 && full != 0x37 ? 0x30 : full);
            }
        }
        if (!s_bt.lost) break;
    }
    for (int i = 0; i < s_bt.free; ++i) lent[s_bt.id[i] >> 6] |= 1ull << (s_bt.id[i] & 63);
    mm6x7_lend(k, lent);                                 /* (always the same ones: all that the room has no use for) */
    for (int c = 0; c < 13 * 16; ++c) en_put_cell(W4_PAGE * 256 + (c & 15) * 16, (c >> 4) * 16, tiles[c], rows[c]);
    bt_end("MM7's Wily Machine and capsule");
}
static void w4_clear7(int k, int s)                      /* the room as it is without them */
{
    if (!mm6x7_lent()) return;
    for (int c = 0; c < 13 * 16; ++c) {
        uint8_t t[4], pal;
        if (mm6x9_cell(s, W4_PAGE, c & 15, c >> 4, t, &pal) >= 0) en_put_cell(W4_PAGE * 256 + (c & 15) * 16, (c >> 4) * 16, t, pal);
    }
    mm6x7_lend(k, NULL);
}
enum { WMS_INIT, WMS_COME, WMS_IN, WMS_OPEN, WMS_FILL, WMS_HOP, WMS_STOMP, WMS_WALK, WMS_LOSE, WMP_HAT = 0x80, WMP_TOUCH, WMP_BACK, W4P_BOOM };
/* $4BE60C: the far leg, the body, the near leg, Wily's window; all of it as if it looked to the right, then turned round */
/* (WMV_, where the capsule has its own bytes: the pose its hat is made for, which has its turn before the machine moves; and whether it is white) */
enum { WMV_ = W4_STEP, WMV_N = 9 };
static void wm_pose7(void)
{
    static const uint8_t from[WMV_N] = {W4_X, W4_X + 1, W4_Y, W4_Y + 1, W4_FAR, W4_NEAR, W4_SUM, W4_LEFT, W4_FACE};
    for (int i = 0; i < WMV_N; ++i) ram7()[WMV_ + i] = ram7()[from[i]];
    ram7()[WMV_ + WMV_N] = R(0x0640) && R(0x0640) % 5 < 3 && ram7()[W4_OPEN];
}
static int wm_put7(void)
{
    const uint8_t *m = ram7(), *v = m + WMV_;
    if (R(O_PHASE + 8) == WMS_LOSE && w4_get7(W4_T) >= 540) return 0;
    /* (the ground shakes under it: hat and face, which are sprites, do not, nor does he) */
    const int left = v[7], x = (int16_t)(v[0] | v[1] << 8) >> 6, y = ((int16_t)(v[2] | v[3] << 8) >> 6) + R(SHAKE_Y), sq = (int8_t)v[6] * 2 / 7 + 36;
    const int a = left ? 128 - v[4] : v[4], b = left ? 128 - v[5] : v[5];
#define PUT7(sheet, dx, dy, sx, w, h) w4_put7(sheet, left ? x + 96 - (dx) - (w) : x + (dx), y + (dy), sx, 0, w, h, left)
    /* Both feet down, its legs are 98 px apart. Each 1 px further in, and they are made of the same tiles: with two kinds of them it needed up to 48 more than
     * there are, and dots came and went all over it as it moved (F9 report 085128) */
    const int in = v[4] + v[5] == 21 + 107 && (v[4] == 21 || v[5] == 21);
    int jx = 66 + w4_cos7(a) / 32 - in, jy = 52 + w4_sin7(a) / 32;
    PUT7("wfoot", jx - 14, jy - sq, 0, 64, 144);
    PUT7("wjoint", jx - left, jy, 32, 32, 64);
    PUT7("wmachine", 0, 0, 0, 96, 144);
    jx = -14 + w4_cos7(b) / 32 + in; jy = 52 + w4_sin7(b) / 32;
    PUT7("wfoot", jx - 20, jy - sq, 0, 64, 144);
    PUT7("wjoint", jx, jy, 0, 32, 64);
    PUT7("wface", 42, 64, v[8] * 32, 32, 32);
#undef PUT7
    return 1;
}
static void w4_burst7(int x, int y) { uint8_t *m = ram7(); m[W4_RING] = 1; m[W4_RINGX] = (uint8_t)x; m[W4_RINGY] = (uint8_t)y; SFX7(thiun, 0x27); }
/* TThiun $48BC30: sixteen balls, eight 1.2 px a frame, eight half as fast */
static void w4_ring7(void)
{
    const uint8_t *m = ram7();
    for (int i = 0; i < 16; ++i) {
        const int d = m[W4_RING] * (i < 8 ? 307 : 154), x = m[W4_RINGX] + (w4_cos7(i * 32) * d >> 16), y = m[W4_RINGY] + (w4_sin7(i * 32) * d >> 16);
        w4_put7("thiun", x - 16, y - 16, m[W4_RING] / 5 % 3 * 32, 0, 32, 32, 0);
    }
}

/* ---- the machine -----------------------------------------------------------------
 * It walks in, opens its window, and then goes round: six hops across the room; up and out, and down where Mega Man stands (left or right half); then
 * by chance the hops again, or it lets two small ones out and walks and hops after him until he is behind it, and out it runs. Only the window can be hurt,
 * from the front; its back turns shots away. Bar's owner in slot 8: the window. WMP_ the rest. */
enum { MN_AIR, MN_LAND, MN_WAIT, MN_BREAK, MN_GAS = 0x80 };
static int wm_on7(void) { return ram7()[W4_WHO] == W4_MACHINE && en_slot_kind(8) == T_W4_MACH7; }
static void w4_boom7(Obj *o, int x, int y) { child(o, W4_PAGE * 256 + x, y < 8 ? 8 : y, 0, W4P_BOOM); SFX7(explosion, 0x27); }
static void w4_quake7(void) { uint8_t *m = ram7(); if (m[W4_QUAKE]) { if (m[W4_QUAKE] < 255) --m[W4_QUAKE]; W(SHAKE_Y, m[W4_QUAKE] >> 1 & 1 && (m[W4_QUAKE] < 255 || R(0xF3) & 2)); } }
static void wm_rest7(int left)                           /* $4BF9F0: both feet down */
{
    uint8_t *m = ram7();
    m[W4_LEFT] = (uint8_t)left; m[W4_NEAR] = left ? 21 : 107; m[W4_FAR] = left ? 107 : 21; m[W4_STAND] = 0;
}
static void wm_foot7(int angle)                          /* that foot on the floor */
{
    const int sq = (int8_t)ram7()[W4_SUM] * 2 / 7;
    w4_set7(W4_Y, (W4_FLOOR - 144 - 52 - w4_sin7(angle) / 32 + 36 + sq) * 64);
}
static int wm_landed7(void) { const uint8_t *m = ram7(); return w4_int7(W4_Y) + 52 + w4_sin7(m[W4_FAR]) / 32 - 36 - (int8_t)m[W4_SUM] * 2 / 7 + 144 >= W4_FLOOR; }
/* $4BED3C: the foot in the air turns twice u, the one on the floor u; it stays where it is and the machine moves. u 0: it stands */
static void wm_walk7(int u)
{
    uint8_t *m = ram7();
    if (!u || m[W4_PAUSE]) { wm_foot7(m[W4_FAR]); if (m[W4_PAUSE]) --m[W4_PAUSE]; return; }
    const int d = m[W4_LEFT] ? -u : u, air = m[W4_STAND] ? W4_FAR : W4_NEAR, stand = m[W4_STAND] ? W4_NEAR : W4_FAR, c = w4_cos7(m[stand]);
    m[air] = (uint8_t)(m[air] + 2 * d); m[stand] = (uint8_t)(m[stand] + d);
    const int a = (m[W4_LEFT] ? 128 - m[air] : m[air]) & 255;
    if (a >= 21 && a < 64) {
        m[air] = m[W4_LEFT] ? 107 : 21; m[stand] = m[W4_LEFT] ? 21 : 107;
        m[W4_STAND] ^= 1; ++m[W4_STEPS];
        m[W4_V34] = u > 4 ? 2 : 5; m[W4_PAUSE] = (uint8_t)(2 * m[W4_V34]); m[W4_QUAKE] = 8;
        SFX7(junkhit, 0x26);
    }
    w4_set7(W4_X, w4_get7(W4_X) + 2 * (c - w4_cos7(m[stand])));
    wm_foot7(m[stand]);
}
static void wm_go7(Obj *o, int state)                    /* $4BF780, $4BF7A4, $4BF7C8 */
{
    uint8_t *m = ram7();
    o->phase = state; w4_set7(W4_T, 0);
    m[W4_STEPS] = m[W4_PAUSE] = m[W4_SUB] = 0; m[W4_V30] = 156; m[W4_V34] = 10;
    if (state == WMS_WALK) wm_rest7(m[W4_LEFT]);
    W4TRACE("machine %d, x %d\n", state, w4_int7(W4_X));
}
static int wm_minis7(int break_)
{
    int n = 0;
    for (int i = FIRST_SLOT + 1; i <= LAST_SLOT; ++i) if (R(O_TYPE + i) && en_slot_kind(i) == T_W4_MINI7 && R(O_PHASE + i) < MN_BREAK) { ++n; if (break_) W(O_PHASE + i, MN_BREAK); }
    return n;
}
static int wm_hop7(int vx)                               /* a frame of a hop. 1: down again */
{
    uint8_t *m = ram7();
    const int v = (int8_t)m[W4_V30];
    if (v == -100) { m[W4_V30] = (uint8_t)-14; wm_walk7(0); return 0; }
    w4_set7(W4_X, w4_get7(W4_X) + (m[W4_LEFT] ? -vx : vx));
    w4_set7(W4_Y, w4_get7(W4_Y) + v * 16);
    m[W4_V30] = (uint8_t)(v + 1);
    if (v < 0 || !wm_landed7()) return 0;
    ++m[W4_STEPS]; m[W4_QUAKE] = 8; SFX7(junkhit, 0x26); wm_walk7(0);
    return 1;
}
static int wm_behind7(void) { const int x = w4_int7(W4_X), hx = player_x() - W4_PAGE * 256 - 16; return ram7()[W4_LEFT] ? x + 23 < hx : hx < x + 42; }
static void wm_after7(void)                              /* its next hop ends at him */
{
    const int x = w4_int7(W4_X), hx = player_x() - W4_PAGE * 256 - 16, v = (ram7()[W4_LEFT] ? x + 23 - hx : hx - x - 42) * 64 / 28;
    w4_set7(W4_VX, v < 13 ? 13 : v); ram7()[W4_V30] = 156; ram7()[W4_V34] = 10;
}
static void wm_let7(Obj *o)                              /* $4BF84C: two small ones */
{
    const int left = ram7()[W4_LEFT], x = w4_int7(W4_X), y = w4_int7(W4_Y), x0 = W4_PAGE * 256;
    SFX7(coil1, 0x23);
    for (int i = 0; i < 2; ++i) {
        const int s = child_as(o, T_W4_MINI7, x0 + x + (left ? 32 : 16) + 24, y - 44 + 36 < 8 ? 8 : y - 44 + 36, !left, MN_AIR);
        if (s >= 0) en_set_speed(s, (i ? 12 : 1) * (left ? -64 : 64), -16 * 64);
    }
    child_as(o, T_W4_MINI7, x0 + x + (left ? 75 : -11) + 16, y - 23 + 16 < 8 ? 8 : y - 23 + 16, !left, MN_GAS);
}
static void w4_part7(Obj *o)                             /* what goes with either of them */
{
    const uint8_t *m = ram7();
    harmless(o); o->hidden = 1;
    if (o->phase == W4P_BOOM) { o->fate = 5; return; }
    if (!wm_on7() || R(O_PHASE + 8) > WMS_WALK) { o->fate = 2; return; }
    const int left = m[W4_LEFT], x = w4_int7(W4_X), y = w4_int7(W4_Y), open = m[W4_OPEN];
    o->right = !left;
    if (o->phase == WMP_HAT) {
        o->x = (W4_PAGE * 256 + x + (left ? 43 : 53)) * 256; o->y = (y + 83 < 8 ? 8 : y + 83) * 256; en_hold(o, run7(T_W4_MACH7, "wmachine"));
        o->hidden = y + 83 < 8 || (R(0x0640) && R(0x0640) % 5 < 3 && open);   /* (white with the rest) */
        return;
    }
    const int touch = o->phase == WMP_TOUCH, at = touch ? 55 : 36, my = y + (o->aux ? 114 : 59);
    o->x = (W4_PAGE * 256 + x + (left ? 96 - at : at)) * 256; o->y = (my < 8 ? 8 : my) * 256;
    if (!open || my < 8) return;
    if (touch) shot_box(o, 4, 30, 56); else solid_box(o, CLS_DEFLECT, 23, 56);
}
static void ai_w4_mach7(Obj *o)
{
    uint8_t *m = ram7();
    if (o->phase >= WMP_HAT) { w4_part7(o); return; }
    if (m[W4_WHO] == W4_MACHINE) wm_pose7();
    o->cls = 0; o->hidden = 1; en_hold(o, m[W4_FACE]);   /* (its hit stays for the end of this) */
    if (b4w_moved_now(o)) return;
    if (o->phase == WMS_INIT || o->phase > WMS_WALK || !m[W4_OPEN]) W(O_INBOX + o->slot, 0);
    if (o->phase == WMS_INIT) {                          /* $4BD999: he is held as soon as he stands */
        if (CAM_X != W4_PAGE * 256 || R(0x58) || !b5w_player_free() || R(O_XPAGE) != W4_PAGE || R(O_YPAGE) || !pl_alive() || !b5w_player_standing()) return;
        memset(m, 0, OWN7);
        m[W4_WHO] = W4_MACHINE; w4_set7(W4_X, 280 * 64); w4_set7(WMV_, 280 * 64);
        wm_rest7(1); m[W4_V34] = (uint8_t)-100; wm_foot7(m[W4_FAR]);
        o->slot = b4w_to_slot8(o->slot); o->hp = -1;
        o->phase = WMS_COME; m[W4_HELD] = WH_WALK;
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;
    if (!mm6_coop_ready()) w4_listen7();
    const int t = w4_get7(W4_T), v34 = (int8_t)m[W4_V34];
    if (o->phase != WMS_LOSE && v34 != -100) {           /* $4BD8E0: down in its knees and up again */
        m[W4_SUM] = (uint8_t)(m[W4_SUM] + v34); --m[W4_V34];
        if ((int8_t)m[W4_SUM] <= 0) {
            m[W4_SUM] = 0; m[W4_V34] = (uint8_t)-100;
            if (o->phase == WMS_WALK && m[W4_SUB] == 3 && (m[W4_LEFT] ? w4_int7(W4_X) < -56 : w4_int7(W4_X) > 208)) { wm_walk7(0); wm_go7(o, WMS_STOMP); }
        }
    }
    const int knees = (int8_t)m[W4_V34] != -100;
    if (o->phase >= WMS_HOP && o->phase <= WMS_WALK && R(0xF3) % 10 == 0) m[W4_FACE] = R(0xF3) % 20 ? 5 : 4;
    switch (o->phase) {
    case WMS_COME:
        if (!w4_there7()) break;
        SOUND(0x0C); o->phase = WMS_IN; child(o, px(o->x), 120, 0, WMP_HAT); W4TRACE("he stands\n");
        break;
    case WMS_IN:
        if (m[W4_STEPS] < 10 || m[W4_PAUSE]) { wm_walk7(1); break; }
        o->phase = WMS_OPEN; w4_set7(W4_T, 0);
        break;
    case WMS_OPEN:
        w4_set7(W4_T, t + 1);
        if (t + 1 == 59) SFX7(shatter, 0x27);
        if (t + 1 >= 60 && t + 1 <= 75 && (t + 1) % 5 == 0) ++m[W4_FACE];
        if (t + 1 > 75) { o->phase = WMS_FILL; m[W4_HELD] = WH_FREE; }
        break;
    case WMS_FILL:
        if (!cs_fill7(o)) break;
        for (int i = 0; i < 4; ++i) { const int s = child(o, px(o->x), 120, 0, i < 2 ? WMP_TOUCH : WMP_BACK); if (s >= 0) W(O_AUX + s, i & 1); }
        m[W4_OPEN] = 1; m[W4_FACE] = 4; wm_go7(o, WMS_HOP);
        break;
    case WMS_HOP:                                        /* $4BDC63 */
        if (knees) { wm_walk7(0); break; }
        if (!wm_hop7(79)) break;                         /* (1.238 px) */
        if (m[W4_STEPS] == 6) wm_go7(o, WMS_STOMP); else { m[W4_V30] = 156; m[W4_V34] = 10; }
        break;
    case WMS_STOMP:                                      /* $4BDDB4 */
        if (!t) {
            if (knees) { wm_walk7(0); break; }
            w4_set7(W4_Y, w4_get7(W4_Y) - 6 * 64);
            if (w4_int7(W4_Y) >= -224 + 16) break;
            const int far_ = player_x() - W4_PAGE * 256 > 128;
            w4_set7(W4_T, 1); w4_set7(W4_X, far_ ? 160 * 64 : 0); wm_rest7(far_);
            break;
        }
        w4_set7(W4_Y, w4_get7(W4_Y) + 6 * 64);
        if (!wm_landed7()) break;
        SFX7(eq, 0x26); wm_walk7(0);
        wm_go7(o, chance(o) >> 3 & 1 ? WMS_HOP : WMS_WALK);
        m[W4_QUAKE] = 32; wm_minis7(1);
        break;
    case WMS_WALK:                                       /* $4BDF91 */
        switch (m[W4_SUB]) {
        case 0: if (!m[W4_V34]) wm_let7(o); else if (!knees) m[W4_SUB] = 1; wm_walk7(0); break;
        case 1:
            if (m[W4_STEPS] < 4) { wm_walk7(1); break; }
            wm_walk7(0);
            if (!wm_minis7(0) || wm_behind7()) m[W4_SUB] = 3; else { m[W4_SUB] = 2; wm_after7(); }
            break;
        case 2:
            if (knees) { wm_walk7(0); break; }
            if (!wm_hop7(w4_get7(W4_VX))) break;
            if (wm_behind7()) { m[W4_SUB] = 3; m[W4_V30] = 156; m[W4_V34] = 10; } else wm_after7();
            break;
        default: wm_walk7(knees ? 0 : 8);
        }
        break;
    case WMS_LOSE:                                       /* $4BE3EA */
        if (!pl_alive()) break;
        w4_set7(W4_T, t + 1);
        if (t < 60) { if (t >= 30 && m[W4_FACE] && t % 5 == 0) { if (m[W4_FACE] > 4) m[W4_FACE] = 4; --m[W4_FACE]; } }
        else if (t < 540) {
            if (t == w4_get7(W4_NEXT)) {
                const unsigned r = (unsigned)chance(o) ^ (unsigned)t * 0x2F1u;
                w4_boom7(o, w4_int7(W4_X) + 24 + (int)(r & 63), w4_int7(W4_Y) + 48 + (int)((r >> 6) % 96));
                w4_set7(W4_NEXT, t + (t < 450 ? 20 - t / 30 : 5));
            }
        } else if (t == 540) { m[W4_LIGHT] = 16; m[W4_QUAKE] = 0; W(SHAKE_Y, 0); }
        else if (t >= 630) {
            const int s = child_as(o, T_W4_CAPS7, W4_PAGE * 256 + 128, 24, 0, 0);
            if (s >= 0) { W4TRACE("the machine is gone\n"); o->fate = 2; W(0x0642, 0); }
        }
        break;
    }
    if (o->phase == WMS_INIT || o->phase > WMS_WALK) return;
    const int left = m[WMV_ + 7], x = w4_int7(WMV_), y = w4_int7(WMV_ + 2) + 83;   /* (the window, where all the rest is seen) */
    o->right = !left; o->x = (W4_PAGE * 256 + x + (left ? 43 : 53)) * 256; o->y = (y < 8 ? 8 : y) * 256; o->hidden = y < 8;
    en_hold(o, m[WMV_ + 8]);
    if (!m[W4_OPEN]) return;
    if (y >= 8) box(o, 1, 4, 21, 38); else W(O_INBOX + o->slot, 0);
    if (cs_hits7(o, C7_MACHINE, 60) != 2) return;
    W4TRACE("machine beaten\n");                         /* $4BEBE0 */
    harmless(o); o->phase = WMS_LOSE; o->hidden = 1; o->flash = 0;
    w4_set7(W4_T, 0); w4_set7(W4_NEXT, 60); m[W4_OPEN] = 0; m[W4_QUAKE] = 255; m[W4_FACE] = 4;
    W(0x0640, 0); SOUND(0xF0); wm_minis7(1);
}
/* The small ones ($4BFCC8): come out over it, one straight up and one ahead, turn to him, wait a second and walk at him; when he is behind, a second again. No
 * shot stops them, only its feet do. aux: frames to wait. And the puff it lets them out with */
static void ai_w4_mini7(Obj *o)
{
    const int t = o->timer++, gas = run7(T_W4_MINI7, "wgas");
    if (o->phase == MN_GAS) { harmless(o); en_hold(o, gas + t / 5); if (t >= 24) { o->fate = 2; o->hidden = t > 24; } return; }
    if (o->phase == MN_BREAK) { harmless(o); o->hidden = 1; o->fate = 5; SFX7(explosion, 0x27); return; }
    shot_box(o, 2, 21, 23);
    const int hx = player_x(), x = px(o->x);
    switch (o->phase) {
    case MN_AIR:
        en_hold(o, 0);
        o->x += o->vx; o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (o->vy < 0 || px(o->y) + 11 < W4_FLOOR) break;
        o->y = (W4_FLOOR - 11) * 256; o->vx = o->vy = 0; o->phase = MN_LAND; o->timer = 0; SFX7(etyakuti, 0x26);
        break;
    case MN_LAND: en_hold(o, 1 + t / 5); if (t >= 9) { o->right = hx >= x; o->aux = 60; o->phase = MN_WAIT; o->timer = 0; } break;
    default:
        en_hold(o, 3 + t / 4 % 7); if (o->timer >= 28) o->timer = 0;
        if (o->aux) --o->aux;
        else if (o->right ? hx < x : hx > x) { o->right = !o->right; o->aux = 60; }
        else o->x += o->right ? 307 : -307;              /* (1.2 px) */
    }
}

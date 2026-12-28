/* [MM7] Slash Man's stage: the T. rex (TKing $47FE9C; mm6_e7_slash.h takes this in). 208 x 160 px, 32 hp, 3 by touch. When the picture's left edge
 * is at its place (page 19, x 112) the sky goes black, it falls in behind Mega Man, and the left edge of the screen goes with its steps (63 px in 104
 * frames) as far as page 21, where the picture stands still: there it walks to and fro, breathes fire (king_fire) and throws three balls of energy
 * (king_at). Only its head can be hurt, and only there. Beaten it blinks for two seconds, the sky comes back, and the way on is open.
 * It is too much for sprites: king7_draw puts it into the background, in the colour row its four pages do not use and in the tiles that no column on
 * the screen has (mm6x7_used), the most alike as one where there are too few. What the background shall be is worked out anew each frame and only
 * what differs is written, so a rewind or a loaded state needs no more than ram7. Its green lamps are sprites (the head's object). */
enum { K7_STATE, K7_CELL, K7_WAY, K7_T, K7_XL, K7_XH, K7_LEFTL, K7_LEFTH, K7_SKY, K7_JAW, K7_BREATH, K7_HIT, K7_BALLS, K7_LAST, K7_QUAKE, K7_HP, K7_ATE, K7_SEEN, K7_SEENXL, K7_SEENXH, K7_SEENY, K7_SEENJ };
enum { KS_NONE, KS_FALL, KS_LAND, KS_CHASE, KS_FIGHT, KS_BALLS, KS_DYING, KS_GONE };
enum { KP_BODY = 1, KP_HEAD, KP_FIRE, KP_BALL, KP_BOOM, KP_DROP };
enum { K7_W = 208, K7_H = 160, K7_PLACE = 19 * 256 + 112, K7_LAST_LEFT = 21 * 256, K7_END = 22 * 256, K7_TOP = 32, K7_HX = 152, K7_HPS = 32 };
static const uint8_t k_king_hy7[10] = {40, 34, 33, 33, 32, 40, 34, 33, 33, 32};
static int king_x7(void) { return ram7()[K7_XL] | ram7()[K7_XH] << 8; }
static int king_left7(void) { return ram7()[K7_LEFTL] | ram7()[K7_LEFTH] << 8; }
static void king_go7(int dx, int push)
{
    uint8_t *m = ram7();
    const int x = king_x7() + dx, l = king_left7() + (push ? dx : 0), l_ = l > K7_LAST_LEFT ? K7_LAST_LEFT : l;
    m[K7_XL] = (uint8_t)x; m[K7_XH] = (uint8_t)(x >> 8); m[K7_LEFTL] = (uint8_t)l_; m[K7_LEFTH] = (uint8_t)(l_ >> 8);
}
static int king_here7(void) { const int s = ram7()[K7_STATE]; return s > KS_NONE && s < KS_GONE; }
static int king_y7(void)                                 /* its picture's top: from when the sky is black it falls, a quarter px a frame faster each frame, 7 at most */
{
    const uint8_t *m = ram7();
    const int t = m[K7_T] < 20 ? 0 : m[K7_T] - 20, y = m[K7_STATE] != KS_FALL ? K7_TOP : t < 28 ? -144 + t * (t - 1) / 8 : -50 + 7 * (t - 28);
    return y > K7_TOP ? K7_TOP : y;
}
static void king_state7(int s) { ram7()[K7_STATE] = (uint8_t)s; ram7()[K7_T] = 0; if (en_trace()) fprintf(stderr, "[king7] state %d, x %d\n", s, king_x7()); }
static void king_quake7(void) { ram7()[K7_QUAKE] = 16; SFX7(eq, 0x26); }
static int king_dice7(int n) { return (R(0xE1) * 5 ^ R(0xE3) * 3 ^ R(0xF3)) * n >> 8 & 255; }   /* 0 to n - 1 (R: read, never stepped) */
/* the next picture on its way: forwards 0-9 round, backwards the other way; what it moves by then ($4806A8) */
static void king_step7(void)
{
    static const int8_t on[10] = {2, 0, 6, 8, 4, 11, 0, 2, 26, 4}, back[10] = {-2, 0, -6, -8, -4, -11, 0, -2, -26, -4};
    uint8_t *m = ram7();
    const int c = m[K7_CELL], fwd = m[K7_WAY] == 1, to = fwd ? (c + 1) % 10 : (c + 9) % 10;
    king_go7(fwd ? on[to] : back[c], fwd && to && m[K7_STATE] == KS_CHASE);
    if (fwd ? !to || to == 5 : c == 1 || c == 6) king_quake7();
    m[K7_CELL] = (uint8_t)to; m[K7_T] = 0;
    if (!to || to == 5) m[K7_WAY] = 0;                   /* (on both feet) */
}
static void king_walk7(void)                             /* $480B88 */
{
    uint8_t *m = ram7();
    const int x = king_x7();
    if (m[K7_STATE] != KS_FIGHT) { king_state7(KS_FIGHT); m[K7_LEFTL] = K7_LAST_LEFT & 255; m[K7_LEFTH] = K7_LAST_LEFT >> 8; }
    const int fwd = m[K7_LAST] && K7_LAST_LEFT > x ? 1 : K7_END < x + K7_W + 16 ? 0 : K7_LAST_LEFT > x + 48 ? 1 : king_dice7(2);
    m[K7_LAST] = (uint8_t)fwd; m[K7_WAY] = fwd ? 1 : 2;
    king_step7();
}
static int king_child7(int k, int x, int y, int phase, int vx, int vy)
{
    const int s = en_spawn(k, T_SL_KINGX7, x, y, 0);
    if (s < 0) return s;
    W(O_PHASE + s, phase); en_set_speed(s, vx, vy);
    return s;
}
static void king_tick7(int k)
{
    uint8_t *m = ram7();
    const int cam = R(0x57) << 8 | R(0x56);
    if (mm6_coop_leading()) return;
    /* what this frame's sprites were made from; the background has to wait for them */
    m[K7_SEEN] = king_here7() && (m[K7_STATE] != KS_DYING || (m[K7_T] < 120 && (m[K7_T] & 7) >= 4)) ? m[K7_CELL] + 1 : 0;
    m[K7_SEENXL] = m[K7_XL]; m[K7_SEENXH] = m[K7_XH]; m[K7_SEENY] = (uint8_t)(king_y7() + 144); m[K7_SEENJ] = m[K7_JAW];
    if (R(0x58)) return;
    if (m[K7_QUAKE]) { --m[K7_QUAKE]; W(SHAKE_X, m[K7_QUAKE] & 2); }
    if (m[K7_STATE] == KS_NONE) {
        if (R(0x57) < 19 || R(0x57) > 20 || cam < K7_PLACE) return;
        m[K7_XL] = m[K7_LEFTL] = K7_PLACE & 255; m[K7_XH] = m[K7_LEFTH] = K7_PLACE >> 8;
        m[K7_CELL] = m[K7_WAY] = m[K7_SKY] = m[K7_JAW] = m[K7_BREATH] = m[K7_HIT] = 0; m[K7_LAST] = 1; m[K7_HP] = K7_HPS;
        king_state7(KS_FALL);
    }
    if (m[K7_STATE] == KS_GONE) { if (m[K7_SKY]) --m[K7_SKY]; return; }
    const int st = m[K7_STATE], lost = K7_HPS - (m[K7_HP] > K7_HPS ? 0 : m[K7_HP]), t = ++m[K7_T], x = king_x7(), hy = king_y7() + k_king_hy7[m[K7_CELL]];
    if (st != KS_DYING) {
        int body = -1, head = -1;
        if (m[K7_SKY] < 20) ++m[K7_SKY];
        for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_SL_KING7) { if (R(O_PHASE + i) == KP_HEAD) head = i; else body = i; }
        if (body < 0 && (body = en_spawn(k, T_SL_KING7, x + 88, 100, 0)) >= 0) W(O_PHASE + body, KP_BODY);
        if (head < 0 && (head = en_spawn(k, T_SL_KING7, x + K7_HX + 24, 100, 0)) >= 0) { W(O_PHASE + head, KP_HEAD); W(O_HP + head, m[K7_HP]); }
    }
    if (m[K7_HIT]) --m[K7_HIT];
    switch (st) {
    case KS_FALL: if (king_y7() == K7_TOP) { king_quake7(); king_state7(KS_LAND); } break;
    case KS_LAND: if (t >= 20) { king_state7(KS_CHASE); m[K7_WAY] = 1; king_step7(); } break;
    case KS_CHASE:
        if (m[K7_WAY]) { if (t >= 8) king_step7(); break; }
        if (t < 20) break;
        if (K7_END < x + K7_W + 16) king_walk7(); else { m[K7_WAY] = 1; king_step7(); }
        break;
    case KS_FIGHT:
        if (m[K7_WAY]) { if (t >= 8 - lost / 8) king_step7(); }
        else if (t >= 20 - lost / 2) {
            const int r = m[K7_BREATH] || m[K7_JAW] ? 99 : king_dice7(100);
            m[K7_T] = 0;
            if (r < 10) { king_state7(KS_BALLS); m[K7_BALLS] = 0; break; }
            if (r < 26) m[K7_BREATH] = 1; else king_walk7();
        }
        if (!m[K7_BREATH]) { if (m[K7_JAW]) --m[K7_JAW]; }
        else if (m[K7_JAW] < 16) ++m[K7_JAW];
        else {
            if (!(m[K7_JAW] & 7)) {
                const int a = (31 + king_dice7(30)) * 182;   /* (31 to 60 degrees down) */
                king_child7(k, x + K7_HX + 16, hy + 16, KP_FIRE, sin256(a + 16384) * 4, sin256(a) * 4);
                SFX7(fire, 0x2D);
                if (king_dice7(5) < (m[K7_JAW] - 16) / 8 - 2) { m[K7_BREATH] = 0; m[K7_JAW] = 24; }
            }
            ++m[K7_JAW];
        }
        break;
    case KS_BALLS:
        if (t == 45) {
            for (int i = -1; i < 2; ++i) king_child7(k, x + K7_HX - 8, hy + 72, KP_BALL, i ? 724 : 1024, 724 * i);
            SFX7(boostmini, 0x3C); ++m[K7_BALLS];
        }
        if (t >= 90) { m[K7_T] = 0; if (king_dice7(100) > 180 - 40 * m[K7_BALLS]) king_walk7(); }
        break;
    case KS_DYING:
        m[K7_HIT] = 0;
        if (t < 120 && t % 8 == 0) { king_child7(k, x + 16 + king_dice7(176), 48 + (king_dice7(128) ^ (t & 63)) % 128, KP_BOOM, 0, 0); SFX7(explosion, 0x27); }
        if (t == 120) king_child7(k, x + 104, 112, KP_DROP, 0, 0);
        if (t >= 120 && m[K7_SKY]) --m[K7_SKY];
        if (t >= 150) king_state7(KS_GONE);
    }
}
/* px to the right, -1 held, -1 - px to the left (mm6_en9x_pit_cam) */
static int slash_cam7(int s)
{
    const int l = king_left7(), cam = R(0x57) << 8 | R(0x56), d = (int8_t)(R(O_X) - R(0x9F)), end = king_here7() ? K7_LAST_LEFT : K7_END;
    (void)s;
    if (ram7()[K7_STATE] == KS_NONE || R(0x57) < 19 || R(0x57) > 22 || R(0x58)) return 0;
    if (cam < l) return l - cam < 8 ? l - cam : 8;
    return (d < 0 && cam + d < l) || (d > 0 && cam + d > end) ? -1 : 0;
}
static int slash_side7(void) { return king_here7() && R(0x57) >= 19 && R(0x57) <= 21 ? -1 : 0; }
/* for each player: the edges of the picture push and hold him */
static void king_each7(void)
{
    const int cam = R(0x57) << 8 | R(0x56), x = player_x(), to = x < cam + 12 ? cam + 12 : x > cam + 0xEC ? cam + 0xEC : x;
    if (ram7()[K7_STATE] == KS_NONE || R(0x57) < 19 || R(0x57) > 21 || R(0x58) || !pl_alive() || to == x || (x > to && !king_here7())) return;
    W(O_XPAGE, to >> 8); W(O_X, to);
}
static void ai_sl_king7(Obj *o)
{
    uint8_t *m = ram7();
    const int st = m[K7_STATE], x = king_x7(), hy = king_y7() + k_king_hy7[m[K7_CELL]];
    if (st == KS_NONE || st >= KS_DYING || !king_here7()) { harmless(o); o->hidden = 1; if (st != KS_DYING || o->phase == KP_BODY) { o->fate = 2; return; } }
    o->right = 0; o->flash = 0;
    if (o->phase == KP_BODY) {
        o->hp = 1;                                       /* (it has none) */
        o->x = (x + K7_HX - 64) * 256; o->y = (hy + 37 < 8 ? 8 : hy + 37) * 256; o->hidden = 1; en_hold(o, 0);
        if (hy < 0) harmless(o); else box(o, 6, 3, 112, 96);
        return;
    }
    o->x = (x + K7_HX + 24) * 256; o->y = (hy + 10 < 8 ? 8 : hy + 10) * 256; en_hold(o, m[K7_CELL]);
    if (st == KS_DYING) { o->hidden = m[K7_T] >= 120 || (m[K7_T] & 7) < 4; if (m[K7_T] >= 120) o->fate = 2; return; }
    o->hidden = hy < 0;
    if (hy < 0) { harmless(o); return; }
    box(o, 1, 3, 48, 48);
    const int hit = en_take_hits(o);
    if (hit) m[K7_HIT] = 8;
    if (st < KS_FIGHT) { o->hp = K7_HPS; o->fate = 0; }   /* ($47FF96: whole again as long as it comes after him) */
    else if (hit == 2) { o->fate = 0; o->hp = 1; m[K7_WAY] = m[K7_BREATH] = m[K7_JAW] = 0; king_state7(KS_DYING); harmless(o); }
    m[K7_HP] = (uint8_t)o->hp; o->flash = 0; o->hidden = 0;
}
static void ai_sl_kingx7(Obj *o)
{
    const int t = o->timer++;
    o->right = 0;
    switch (o->phase) {
    case KP_FIRE: shot_box(o, 3, 24, 20); en_hold(o, t / 4); en_move_free(o); if (t >= 35) { o->fate = 2; o->hidden = 1; } break;
    case KP_BALL: shot_box(o, 4, 16, 16); en_hold(o, 9 + t / 5 % 3); en_move_free(o); break;
    case KP_BOOM: harmless(o); o->hidden = 1; o->fate = 5; break;
    default: harmless(o); o->hidden = 1; o->fate = 1;
    }
}

/* ---- its picture in the background ---- */
enum { KM_COLS = 15, KM_ROWS = 12, KM_TILES = KM_COLS * KM_ROWS * 4 };
static struct { int key[8]; uint64_t used[4]; int n, x16; uint8_t on[KM_ROWS][KM_COLS], cell[KM_ROWS][KM_COLS][4], tile[256][16], slot[256]; uint64_t lent[4]; } s_king7;   /* (made out of the key alone) */
static const uint8_t k_king_col7[3] = {0x05, 0x26, 0x30};
/* its colour at x, y of cell c with jaw j: 1-3, 0 black, -1 nothing */
static int king_px7(int c, int j, int x, int y)
{
    static int w, h, aw, ah;
    static const uint8_t *body, *jaw;
    if (!body) { body = mm6_rm7_sheet("king", &w, &h); jaw = mm6_rm7_sheet("king_ago", &aw, &ah); }
    if (!body || !jaw || w < 5 * K7_W || h < 2 * K7_H || aw < 144 || ah < 48 || x < 0 || y < 0 || x >= K7_W || y >= K7_H) return -1;
    const int jx = x - K7_HX, jy = y - k_king_hy7[c];
    int v = jx >= 0 && jy >= 0 && jx < 48 && jy < 48 ? jaw[jy * aw + j * 48 + jx] : 255;
    if (v == 255) v = body[(c / 5 * K7_H + y) * w + c % 5 * K7_W + x];
    if (v == 255) return -1;
    v &= 0x3F;
    return v == 5 || v == 6 ? 1 : v == 0x26 ? 2 : v == 0x30 || v == 0x20 || v == 0x37 ? 3 : 0;   /* (the lamps: sprites over black) */
}
static unsigned king_far7(const uint8_t *a, const uint8_t *b)   /* how unlike two tiles are */
{
    static const uint8_t d[4][4] = {{0, 2, 5, 9}, {2, 0, 3, 7}, {5, 3, 0, 4}, {9, 7, 4, 0}};
    unsigned n = 0;
    for (int y = 0; y < 8; ++y) {
        if (a[y] == b[y] && a[y + 8] == b[y + 8]) continue;
        for (int i = 0; i < 8; ++i) n += d[(a[y] >> i & 1) | (a[y + 8] >> i & 1) << 1][(b[y] >> i & 1) | (b[y + 8] >> i & 1) << 1];
    }
    return n;
}
static void king_make7(int k, int s, int c, int j, int x, int y, int most)
{
    static uint8_t t[KM_TILES][16];
    static uint16_t of[KM_TILES], num[KM_TILES], to[KM_TILES], far_[KM_TILES][KM_TILES];
    int n = 1, left;
    memset(s_king7.on, 0, sizeof s_king7.on); memset(t[0], 0, 16); memset(num, 0, sizeof num);
    s_king7.x16 = x >> 4;
    for (int r = 1; r < KM_ROWS; ++r) for (int q = 0; q < KM_COLS; ++q) {
        const int wx = (s_king7.x16 + q) * 16, wy = r * 16;
        int any = 0;
        for (int i = 0; i < 256 && !any; ++i) any = king_px7(c, j, wx + (i & 15) - x, wy + (i >> 4) - y) >= 0;
        uint8_t tile[4], pal;
        if (!any || wx >= K7_END || mm6x9_cell(s, wx >> 8, wx >> 4 & 15, r, tile, &pal) < 0) continue;
        s_king7.on[r][q] = 1;
        for (int e = 0; e < 4; ++e) {
            const uint8_t *bg = mm6x7_tile(k, wx + (e & 1) * 8, tile[e]), *row = mm6x9_page_palette(s, wx >> 8) + pal * 4;
            uint8_t b[16] = {0};
            for (int i = 0; i < 64; ++i) {
                const int px_ = i & 7, py = i >> 3;
                int v = king_px7(c, j, wx + (e & 1) * 8 + px_ - x, wy + (e >> 1) * 8 + py - y);
                if (v < 0) {                             /* what is behind it, in its colours (the sky is black) */
                    const int g = bg ? (bg[py] >> (7 - px_) & 1) | (bg[py + 8] >> (7 - px_) & 1) << 1 : 0;
                    v = g && row[g] != 0x12 ? near_body(row[g], k_king_col7) : 0;
                }
                b[py] |= (uint8_t)((v & 1) << (7 - px_)); b[py + 8] |= (uint8_t)((v >> 1) << (7 - px_));
            }
            int i = 0;
            while (i < n && memcmp(t[i], b, 16)) ++i;
            if (i == n) memcpy(t[n++], b, 16);
            of[(r * KM_COLS + q) * 4 + e] = (uint16_t)i; ++num[i];
        }
    }
    for (int a = 0; a < n; ++a) { to[a] = (uint16_t)a; for (int b = 0; b < a; ++b) far_[a][b] = far_[b][a] = (uint16_t)king_far7(t[a], t[b]); }
    for (left = n - 1; left > most; --left) {            /* (the empty one, 0, has its own slot always) */
        unsigned least = ~0u; int from = 0, into = 0;
        for (int a = 1; a < n; ++a) for (int b = 0; to[a] == a && b < n; ++b) {
            const unsigned d = (unsigned)far_[a][b] * num[a];
            if (a != b && to[b] == b && d < least) { least = d; from = a; into = b; }
        }
        for (int a = 0; a < n; ++a) if (to[a] == from) to[a] = (uint16_t)into;
        num[into] = (uint16_t)(num[into] + num[from]);
    }
    uint8_t nr[KM_TILES];
    s_king7.n = 0;
    for (int a = 1; a < n; ++a) if (to[a] == a && s_king7.n < 255) { nr[a] = (uint8_t)++s_king7.n; memcpy(s_king7.tile[s_king7.n], t[a], 16); }
    nr[0] = 0;
    for (int r = 1; r < KM_ROWS; ++r) for (int q = 0; q < KM_COLS; ++q) for (int e = 0; s_king7.on[r][q] && e < 4; ++e) s_king7.cell[r][q][e] = nr[to[of[(r * KM_COLS + q) * 4 + e]]];
}
static int king_row7(int s)                              /* the colour row its pages do not use */
{
    int row = 3;
    while (row && (mm6x9_row_own(s, 19, row) || mm6x9_row_own(s, 20, row) || mm6x9_row_own(s, 21, row) || mm6x9_row_own(s, 22, row))) --row;
    return row;
}
static void king_colours7(int s)
{
    static const uint8_t white[3] = {0x30, 0x30, 0x30};
    const int page = R(0x57), hit = ram7()[K7_HIT];
    if (!king_here7() || R(0x58) || page < 19 || page > 22) return;
    mm6x9_lend_rows(page, 1u << king_row7(s));
    put_colours(0x0361 + 4 * king_row7(s), hit && hit < 5 ? white : k_king_col7);   /* (king_dmg.pc: the last 4 of 8 frames) */
}
/* what a cell of the map shows: him or the stage. 0: there is none */
static int king_cell7(int s, int cx, int r, int kings, int row, uint8_t t[4], uint8_t *pal)
{
    const int q = cx - s_king7.x16;
    if (cx >= 23 * 16 || mm6x9_cell(s, cx >> 4, cx & 15, r, t, pal) < 0) return 0;
    if (!kings || q < 0 || q >= KM_COLS || !s_king7.on[r][q]) return 1;
    for (int e = 0; e < 4; ++e) t[e] = s_king7.slot[s_king7.cell[r][q][e]];
    *pal = (uint8_t)row;
    return 1;
}
static int king_over7(int s, int cx, int r, uint8_t t[4], uint8_t *pal)
{
    uint8_t t_[4];
    if (!ram7()[K7_SEEN] || cx < 19 * 16 || r < 1 || r >= KM_ROWS || cx < s_king7.x16 || cx >= s_king7.x16 + KM_COLS || !s_king7.on[r][cx - s_king7.x16]) return 0;
    return king_cell7(s, cx, r, 1, king_row7(s), t ? t : t_, pal) ? 2 : 0;
}
/* after each upload of MM6's: what differs from what shall be there */
static void king_draw7(int k, int s)
{
    const uint8_t *m = ram7();
    const int here = king_here7(), page = R(0x57), cam = page << 8 | R(0x56);
    size_t len = 0, nl = 0;
    const uint8_t *chr = cyc_chr_ram(&len), *nt = cyc_ppu_ciram(&nl);
    if (R(0x58) || !chr || len < 0x1000 || !nt || nl < 0x800 || (!here && !mm6x7_lent())) return;
    if (page < 19 || page > 22) { mm6x7_lend(k, NULL); return; }
    const int row = king_row7(s), show = m[K7_SEEN], y = m[K7_SEENY] - 144, x = m[K7_SEENXL] | m[K7_SEENXH] << 8;
    if (show && y + K7_H > 16) {
        uint64_t used[4];
        mm6x7_used(k, cam - 16, cam + 256 + 24, used);
        const int key[8] = {k, show - 1, m[K7_SEENJ] < 8 ? 0 : m[K7_SEENJ] < 16 ? 1 : 2, x, y, 1};
        if (memcmp(key, s_king7.key, sizeof key) || memcmp(used, s_king7.used, sizeof used)) {
            int n = 0;
            memset(s_king7.lent, 0, sizeof s_king7.lent);
            for (int i = 1; i < 256; ++i) if (!(used[i >> 6] >> (i & 63) & 1)) s_king7.slot[++n] = (uint8_t)i;
            king_make7(k, s, key[1], key[2], x, y, n);
            s_king7.slot[0] = 0;
            for (int i = 1; i <= s_king7.n; ++i) s_king7.lent[s_king7.slot[i] >> 6] |= 1ull << (s_king7.slot[i] & 63);
            memcpy(s_king7.key, key, sizeof key); memcpy(s_king7.used, used, sizeof used);
            if (getenv("MM6_ENEMY_TRACE")) fprintf(stderr, "[king7] cell %d at %d, %d: %d tiles in %d slots\n", key[1], x, y, s_king7.n, n);
        }
        mm6x7_lend(k, s_king7.lent);
        for (int i = 1; i <= s_king7.n; ++i) {
            const unsigned at = s_king7.slot[i] * 16u;
            if (memcmp(chr + at, s_king7.tile[i], 16)) for (unsigned b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(at + b), s_king7.tile[i][b]);
        }
    }
    /* (the nametable is as wide as the picture: with the camera up to 7 px into a cell, that cell and the one at the right edge are the same,
     * with the same colour row. The part of it that is seen more keeps its row, the other, 4 px at most, is black) */
    const unsigned base = (unsigned)(R(0xFA) & 1) * 0x400u;
    const int left = cam >> 4, in = cam & 15, kings = show && y + K7_H > 16;
    for (int cx = left; cx * 16 <= cam + 255; ++cx) for (int r = 1; r < KM_ROWS; ++r) {
        uint8_t t[4], pal;
        if (!king_cell7(s, cx, r, kings, row, t, &pal)) continue;
        if (in && in < 8 && (cx == left || cx == left + 16)) {
            uint8_t u[4], pal2;
            if (king_cell7(s, cx == left ? cx + 16 : left, r, kings, row, u, &pal2) && pal != pal2 && (pal == row || pal2 == row) && (in < 4) != (cx == left)) { memset(t, 0, 4); pal = pal2; }
        }
        const unsigned at = base + (unsigned)(r * 64 + (cx & 15) * 2), c = base + 0x3C0 + (unsigned)(r >> 1) * 8 + (unsigned)((cx & 15) >> 1), sh = (unsigned)((r & 1) * 4 + (cx & 1) * 2);
        for (int h = 0; h < 2; ++h) {
            if (cx * 16 + h * 8 <= cam || cx * 16 + h * 8 > cam + 255) continue;
            if (nt[at + (unsigned)h] != t[h]) cyc_mod_ciram_upload(at + (unsigned)h, t + h, 1);
            if (nt[at + 32 + (unsigned)h] != t[h + 2]) cyc_mod_ciram_upload(at + 32 + (unsigned)h, t + h + 2, 1);
        }
        const uint8_t v = (uint8_t)((nt[c] & ~(3u << sh)) | (unsigned)pal << sh);
        if (v != nt[c]) cyc_mod_ciram_upload(c, &v, 1);
    }
    if (!here) mm6x7_lend(k, NULL);
}

/* [MM10] The Wily Machine of Wily 4; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
    T_MACHINE10,
#endif
#ifdef B10_MASTERS                                       /* k_master: the pictures' colours (stage MM6X_X9_MM10 + 11) */
    /* set $94: 1 teal, 2 skin, 3 and 7 white, 4 black, 6 orange, 13 navy, 14 blue, 15 cyan. Its sprites (machine_canvas10): row 2 blue,
     * white, teal, row 3 (the bar's) black, orange, white. The machine itself is background (machine_draw10) */
    {MM6X_X9_MM10 + 11, T_MACHINE10, 72, 0, {14, 7, 1}, {4, 6, 7}, {0, 0x23, 0x13, WH, 0x31, 0, 0x32, WH, 0, 0, 0, 0, 0, 0x23, 0x21, 0x21}, {0, 2, 2, 3}, {0}, 0, 0, {{0, 0}}},
#endif
#ifdef B10_ROWS                                          /* k_type: ids M10(0x3FFFFF61u) up, 15 of them */
    {M10(0x3FFFFF61u), T_MACHINE10, 48, 48, 0x94, "MM10 Wily Machine", 28, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef B10_GUARD                                         /* {MM6X_X9_MM10 + 11, page, T_X}: made with its room (page 16) */
    {MM6X_X9_MM10 + 11, 16, T_MACHINE10},
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 11, T_X}: kinds of their own (another set) loaded with the room */
#endif
#ifdef B10_CASES
    case T_MACHINE10: return ai_machine10;
#endif
#ifdef B10_CODE
#include "mm6_wily10.h"
/* ---- Wily 4's boss (class 1 index $13: record $80310A68, init $8011BED0, run $8011C200; sets $94, $73) ------------------------------
 * Two bars of 28. It comes in from the right and stays at x 202.
 * 1 the ship with a skull before it: it sinks 32 px and rises again, and at either end sends a torpedo along its jaw: a long one ($200) or
 *   a short one ($380 [$400]; at the top always short). Mega Man can ride them; their nose bursts on him. At the bottom two rockets follow,
 *   which turn after him. Only the skull can be hurt.
 * 2 the skull is off, Wily's cab open to shots: at the top of the room it fires four aimed balls that turn round their way, with a dash to
 *   the left and back after each of the first three; then in either order a bulb that falls, flies at Mega Man and holds him until it is
 *   shot open, and two electric balls that go to the ceiling and the floor and sweep a wall of lightning over the left half of the room.
 * Then it blows up and Wily gets away in his saucer. [ ] = Superhero Mode (MM10's Hard).
 * Machine, torpedoes, lightning and saucer are drawn into the background of the empty room (machine_draw10), the rest are sprites.
 * Kinds of object (all T_MACHINE10): the bar's owner in slot 8 (it is wherever the machine, a torpedo's nose or the lightning touches
 * Mega Man), MP_ the rest. Heights are MM10's + 16. */
enum { MS10_INIT, MS10_ENTER, MS10_FILL, MS10_BOB, MS10_LAUNCH, MS10_LOSE1, MS10_RISE, MS10_VOLLEY, MS10_BULB, MS10_ELEC, MS10_LOSE2, MS10_SAUCER, MS10_GONE,
       MP_WEAK = 0x80, MP_PLATE, MP_DECK, MP_ROCKET = 0x90, MP_SHOT, MP_BULB, MP_HALF, MP_BALL, MP_BOOM, MP_FLASH };
/* stage RAM. MW_HIT is where wm_hit has its WM_HIT. MW_TX2 .. MW_TOR2: the torpedo from above (form 1); MW_PICK .. MW_WL: form 2's */
enum { MW_ON, MW_PIC, MW_LOW, MW_XH, MW_XL, MW_YH, MW_YL, MW_TX2, MW_TX2L, MW_TOR, MW_TX, MW_TXL, MW_HIT, MW_T, MW_WX, MW_TOR2, MW_PICK = MW_TX2, MW_SHOTS, MW_WL = MW_TOR2 };
enum { MW_MAGIC = 0xA7, MW_PAGE = 16, MW_FLOOR = 208, MW_HOME = 202, MW_MIDY = 132, MW_HIGH = 86, MW_LOWY = 146 };
enum { MPIC_BARE = 1, MPIC_SAUCER = 2, MPIC_NONE = 4, MPIC_SHAKE = 8 };
enum { TOR_LONG = 1, TOR_SHORT, TOR_TYPE = 3, TOR_BURST = 0x10 };             /* MW_TOR, MW_TOR2: the kind | frames since it burst << 4 */
_Static_assert((int)MW_HIT == (int)WM_HIT, "wm_hit's");
static const uint8_t k_mw_tor[2] = {MW_TOR, MW_TOR2}, k_mw_tx[2] = {MW_TX, MW_TX2}, k_mw_ty[2] = {MW_MIDY + 16 + 39, MW_MIDY - 16 + 39};   /* the low one, the high one */
static int mw_x(void) { return wm_get(MW_XH) >> 8; }
static int mw_y(void) { return wm_get(MW_YH) >> 8; }
static int mw_phase(void) { return en_slot_kind(8) == T_MACHINE10 && R(O_PHASE + 8) < 0x80 ? R(O_PHASE + 8) : -1; }
static int mw_tx(int i) { return (wm_get(k_mw_tx[i]) >> 8) - 64; }
static int mw_count(int phase) { int n = 0; for (int s = 9; s <= LAST_SLOT; ++s) n += R(O_TYPE + s) && en_slot_kind(s) == T_MACHINE10 && R(O_PHASE + s) == phase; return n; }
/* the sprites' pictures: 0-15 the rocket (right, down right, ... in MM10's order: up first), 16-21 the bulb, 22 half of it, 23-25 the ball it fires, 26-30 the electric one */
enum { MF_ROCKET = 0, MF_BULB = 16, MF_HALF = 22, MF_SHOT = 23, MF_BALL = 26 };
static int machine_canvas10(unsigned i, uint8_t c[EB_H][EB_W])
{
    if (!layout_canvas(0x94, i < 16 ? 6 + i : i < 23 ? 28 + i - 16 : 35 + i - 23, c)) return 0;
    for (int y = 0; i >= 16 && y < EB_H; ++y) for (int x = 0; x < EB_W; ++x) if (c[y][x] == 2) c[y][x] = 7;
    return 1;
}
/* colours of the background's pictures; a 16 x 16 cell gets one of three rows of three */
enum { M_K, M_W, M_C, M_R, M_O, M_P, M_N, M_B, M_Y, M_T, M_COLOURS };         /* black, white, cream, red, orange, pink, navy, blue, cyan, teal */
static void mw_put(uint8_t *scr, unsigned set, unsigned frame, int x, int y)
{
    static const uint8_t to[2][16] = {{0, M_T, M_C, M_W, M_K, M_R, M_O, M_W, M_K, M_R, M_P, M_W, M_C, M_N, M_B, M_Y}, {0, M_K, M_N, M_W, M_K, M_K, M_W, M_C, M_K, M_C, M_O, M_R, M_K, M_W, M_Y, M_N}};
    static uint8_t c[240 * 256];
    memset(c, 0, sizeof c);
    if (!layout_put(set, frame, c, 256, 240, x, y)) return;
    for (int i = 0; i < 240 * 256; ++i) if (c[i]) scr[i] = to[set == 0x73][c[i]];
}
static void machine_draw10(int s)
{
    static uint8_t scr[240 * 256], bolt[240 * 256];
    static const uint8_t row[2][3][3] = {{{M_W, M_B, M_T}, {M_W, M_R, M_O}, {M_W, M_R, M_P}}, {{M_W, M_C, M_R}, {M_W, M_O, M_R}, {M_C, M_O, M_R}}};
    static const uint8_t from[2][3][3] = {{{7, 14, 1}, {7, 5, 6}, {7, 5, 10}}, {{6, 7, 11}, {6, 10, 11}, {7, 10, 11}}};   /* the same in the sets */
    static const uint8_t rgb[M_COLOURS][3] = {{0, 0, 0}, {255, 255, 255}, {255, 222, 172}, {172, 0, 16}, {255, 156, 57}, {255, 115, 180}, {24, 57, 90}, {0, 115, 238}, {0, 238, 222}, {0, 131, 139}};
    uint8_t *m = sram(), fit[3][M_COLOURS], bg[3], floor_ = 1, cell[4];
    int far_[3][M_COLOURS];
    if (m[MW_ON] != MW_MAGIC) return;
    if (R(0x57) != MW_PAGE) { m[MW_ON] = 0; return; }
    if (cyc_mod_isolated() || R(0x51) || R(0x0698) || (R(O_TYPE + 0x16) != 0x80 && R(O_TYPE) != 3 && R(O_TYPE) != 4) || !bt_begin(s, MW_PAGE * 256)) return;
    const int st = mw_phase(), saucer = (m[MW_PIC] & MPIC_SAUCER) != 0, bare = m[MW_PIC] & MPIC_BARE, x = mw_x(), t = ++m[MW_T];
    const int y = mw_y() + (m[MW_PIC] & MPIC_SHAKE ? (sin256(t * 0x2800) + 128) >> 8 : 0), g10 = s_g10;
    mm6x9_cell(s, MW_PAGE, 8, 13, cell, &floor_);
    s_g10 = 1;
    for (int r = 0, b = 0; r < 3; ++b) if (b != floor_) bg[r++] = (uint8_t)b;
    for (int r = 0; r < 3; ++r) {
        if (m[MW_HIT] > 12 && m[MW_HIT] & 2) { static const uint8_t white[3] = {0x30, 0x30, 0x30}; put_colours(0x0361 + 4 * bg[r], white); }
        else set_bg_row(saucer ? 0x73 : 0x94, bg[r], from[saucer][r], 0);
        for (int q = 0; q < M_COLOURS; ++q) {
            far_[r][q] = 1 << 30;
            for (int i = 0; i < 4; ++i) {
                const uint8_t *a = rgb[q], *b = rgb[i ? row[saucer][r][i - 1] : 0];
                const int d = ((a[0] - b[0]) * (a[0] - b[0]) * 5 + (a[1] - b[1]) * (a[1] - b[1]) * 8 + (a[2] - b[2]) * (a[2] - b[2]) * 7) / 100;
                if (d < far_[r][q]) { far_[r][q] = d; fit[r][q] = (uint8_t)i; }
            }
        }
    }
    memset(scr, 0, sizeof scr);
    memset(bolt, 0, sizeof bolt);
    if (saucer) mw_put(scr, 0x73, 1 + t / 10 % 2, x, y);
    else if (!(m[MW_PIC] & MPIC_NONE)) {
        for (int i = 0; i < 2 && !bare; ++i) {
            const int kind = m[k_mw_tor[i]], tx = mw_tx(i), ty = k_mw_ty[i], two = t / 3 & 1;
            if (!kind || kind >= TOR_BURST) continue;
            if (kind == TOR_SHORT) { mw_put(scr, 0x94, 25 + two, tx, ty); continue; }
            if (tx < x - 49) mw_put(scr, 0x94, 23 + two, tx, ty);
            mw_put(scr, 0x94, 22, tx, ty);
        }
        mw_put(scr, 0x94, (bare ? 3 : 2) + 2 * (t / 3 & 1), x, y);
        mw_put(scr, 0x94, bare ? t / 10 & 1 : 27, x, y);
    }
    if (st == MS10_ELEC && m[MW_WL]) for (int at = 0, h; at < m[MW_WL]; at += h) {
        const int left = m[MW_WL] - at;
        h = left > 16 ? 32 : left > 8 ? 16 : 8;
        mw_put(bolt, 0x94, (h == 32 ? 47 : h == 16 ? 45 : 43) + (t / 2 & 1), m[MW_WX], 24 + at);
    }
    s_g10 = g10;
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    int bright = 1;                                       /* the floor's lightest colour: the lightning before it */
    for (int i = 2; i < 4; ++i) if ((R(0x0360 + 4 * floor_ + i) & 0x3F) != 0x0F && (R(0x0360 + 4 * floor_ + i) & 0x30) > (R(0x0360 + 4 * floor_ + bright) & 0x30)) bright = i;
    static uint8_t tiles[15 * 16][4], rows[15 * 16];
    for (int near_ = 0; near_ <= 10; near_ += 2) {       /* more tiles than there are: small differences go */
        s_bt.used = s_bt.lost = 0; s_bt.near_ = near_;
        for (int c = 0; c < 15 * 16; ++c) {
            const int x0 = (c & 15) * 16, y0 = (c >> 4) * 16;
            uint8_t v[256];
            int cnt[M_COLOURS] = {0}, best = 0, least = 1 << 30, lit = 0;
            if (mm6x9_cell(s, MW_PAGE, c & 15, c >> 4, tiles[c], &rows[c]) < 0) return;
            for (int i = 0; i < 256; ++i) lit |= bolt[(y0 + (i >> 4)) * 256 + x0 + (i & 15)];
            if (y0 >= MW_FLOOR) {
                if (!lit) continue;
                for (int i = 0; i < 256; ++i) {
                    const uint8_t *g = chr + tiles[c][(i >> 7) * 2 + (i >> 3 & 1)] * 16 + (i >> 4 & 7);
                    v[i] = bolt[(y0 + (i >> 4)) * 256 + x0 + (i & 15)] ? (uint8_t)bright : (uint8_t)((g[0] >> (7 - (i & 7)) & 1) | (g[8] >> (7 - (i & 7)) & 1) << 1);
                }
                bt_cell(v, tiles[c]);
                continue;
            }
            for (int i = 0; i < 256 && lit; ++i) { const int at = (y0 + (i >> 4)) * 256 + x0 + (i & 15); if (bolt[at]) scr[at] = bolt[at]; }
            for (int i = 0; i < 256; ++i) ++cnt[scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]];
            if (cnt[0] == 256) continue;
            for (int r = 0; r < 3; ++r) {
                int lost = 0;
                for (int q = 1; q < M_COLOURS; ++q) lost += cnt[q] * far_[r][q];
                if (lost < least) { least = lost; best = r; }
            }
            for (int i = 0; i < 256; ++i) v[i] = fit[best][scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]];
            bt_cell(v, tiles[c]);
            rows[c] = bg[best];
        }
        if (!s_bt.lost) break;
    }
    for (int c = 0; c < 15 * 16; ++c) en_put_cell(MW_PAGE * 256 + (c & 15) * 16, (c >> 4) * 16, tiles[c], rows[c]);
    bt_end("MM10's Wily Machine");
}

static void mw_boom(Obj *o, int x, int y) { child(o, MW_PAGE * 256 + x, y < 8 ? 8 : y, 0, MP_BOOM); }
static void mw_flash(Obj *o, int x, int y) { child(o, MW_PAGE * 256 + x, y, 0, MP_FLASH); }
static int mw_over(int x, int y, int w, int h)           /* Mega Man over a box of the room */
{
    int mx, my; en_player_pos(&mx, &my);
    return abs(mx - MW_PAGE * 256 - x) < w / 2 + 8 && abs(my - y) < h / 2 + HEAD;
}
static void mw_burst(Obj *o, int i, int boom)            /* torpedo i goes up */
{
    uint8_t *m = sram();
    const int x = mw_tx(i), y = k_mw_ty[i], kind = m[k_mw_tor[i]] & TOR_TYPE;
    if (!kind || m[k_mw_tor[i]] >= TOR_BURST) return;
    MTRACE("torpedo %d bursts at %d\n", i, x);
    if (boom) for (int q = -1; q < 2; q += 2) mw_boom(o, x + (kind == TOR_SHORT ? 6 : 0) + (kind == TOR_SHORT ? 24 : 34) * q, y);
    m[k_mw_tor[i]] = (uint8_t)(boom ? TOR_BURST | kind : 0);
}
static void mw_torpedoes(Obj *o)
{
    uint8_t *m = sram();
    for (int i = 0; i < 2; ++i) {
        uint8_t *k = &m[k_mw_tor[i]];
        if (!*k) continue;
        if (*k >= TOR_BURST) { *k = *k >> 4 == 8 ? 0 : (uint8_t)(*k + TOR_BURST); continue; }
        wm_set(k_mw_tx[i], wm_get(k_mw_tx[i]) - (*k == TOR_LONG ? 0x200 : s_mode >= 2 ? 0x400 : 0x380));
        if (mw_tx(i) < (*k == TOR_LONG ? -120 : -100) || wm_get(k_mw_tx[i]) < -60 * 256) *k = 0;
    }
}
/* where it touches Mega Man the bar's owner goes (MM10's boxes: $80310B08 up) */
static void mw_touch(Obj *o, int bare)
{
    static const struct { int8_t x, y; uint8_t w, h; } k_box[2][9] = {
        {{-61, -4, 35, 21}, {-39, -38, 78, 47}, {-22, 6, 44, 42}, {-61, 16, 34, 22}, {-29, 43, 58, 33}, {-65, 57, 14, 8}, {26, -1, 53, 122}, {70, 3, 35, 83}, {0, 0, 0, 0}},
        {{-52, 11, 58, 23}, {-49, -12, 52, 24}, {2, -6, 109, 61}, {-1, 39, 117, 31}, {26, 59, 52, 8}, {63, 10, 13, 68}, {75, 14, 10, 39}, {84, 23, 8, 22}, {8, -49, 83, 24}}};
    uint8_t *m = sram();
    int hurt = 0;
    for (int i = 0; i < 9 && !hurt; ++i) if (k_box[bare][i].w && mw_over(mw_x() + k_box[bare][i].x, mw_y() + k_box[bare][i].y, k_box[bare][i].w, k_box[bare][i].h)) hurt = 4;
    for (int i = 0; i < 2 && !bare; ++i) {
        const int kind = m[k_mw_tor[i]], longer = (kind & TOR_TYPE) == TOR_LONG, x = mw_tx(i), y = k_mw_ty[i];
        if (!kind) continue;
        if (kind < TOR_BURST) { if (mw_over(x - (longer ? 59 : 35), y, 8, 16)) { hurt = 6; mw_burst(o, i, 1); } }
        else if (mw_over(x + (longer ? 0 : 6), y, longer ? 136 : 96, 32)) hurt = 6;
    }
    if (o->phase == MS10_ELEC && m[MW_WL] && mw_over(m[MW_WX], 24 + m[MW_WL] / 2, 8, m[MW_WL])) hurt = 4;
    if (hurt) { int x, y; en_player_pos(&x, &y); o->x = x * 256; o->y = y * 256; box(o, 0xD, hurt, 8, 8); }
}
/* the skull or the cab, and the armour round it */
static void mw_parts(Obj *o, int bare)
{
    child(o, MW_PAGE * 256 + 128, 120, 0, MP_WEAK);
    for (int i = 0; i < (bare ? 2 : 3); ++i) { const int s = child(o, MW_PAGE * 256 + 128, 120, 0, MP_PLATE); if (s >= 0) W(O_AUX + s, i | bare << 2); }
}
static void mw_launch(Obj *o, int i, int kind, int r)
{
    uint8_t *m = sram();
    wm_set(k_mw_tx[i], wm_get(MW_XH) + (14 - 25 * r + 64) * 256);
    m[k_mw_tor[i]] = (uint8_t)kind;
    for (int q = 0; q < (kind == TOR_LONG ? 4 : 2); ++q) { const int s = child(o, MW_PAGE * 256 + mw_x(), k_mw_ty[i], 0, MP_DECK); if (s >= 0) W(O_AUX + s, i | q << 1 | kind << 4); }
    if (kind == TOR_LONG) SFX10(SE10_EM_TORPEDO_L, SE9_SHOT, 0x23); else SFX10(SE10_EM_TORPEDO, SE9_SHOT, 0x23);
    MTRACE("torpedo %d kind %d at %d, %d\n", i, kind, mw_tx(i), k_mw_ty[i]);
}
static const int16_t k_mw_dir[8][2] = {{256, 0}, {181, 181}, {0, 256}, {-181, 181}, {-256, 0}, {-181, -181}, {0, -256}, {181, -181}};
static void mw_bulb(Obj *o);
static void mw_hold(Obj *o, int s) { o->hidden = 1; en_hold(o, s); }
static void mw_part(Obj *o)
{
    uint8_t *m = sram();
    const int st = mw_phase(), x0 = MW_PAGE * 256, t = o->timer, hard = s_mode >= 2;
    if (o->phase == MP_BOOM) { harmless(o); mw_hold(o, 0); SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = 3; return; }
    if (o->phase == MP_FLASH) { harmless(o); mw_hold(o, 0); o->fate = 5; return; }
    const int form2 = st >= MS10_VOLLEY && st <= MS10_ELEC;
    if (m[MW_ON] != MW_MAGIC || (st != MS10_BOB && st != MS10_LAUNCH && !form2)) { const int seen = o->phase >= MP_ROCKET; harmless(o); if (!seen) o->hidden = 1; o->fate = seen ? 5 : 2; return; }
    switch (o->phase) {
    case MP_WEAK: {
        static const int8_t k_at[2][2] = {{-61, -4}, {-55, -1}};
        mw_hold(o, 0);
        o->x = (x0 + mw_x() + k_at[form2][0]) * 256; o->y = (mw_y() + k_at[form2][1]) * 256;
        if (form2) box(o, 1, 4, 48, 48); else box(o, 1, 4, 36, 20);
        if (m[MW_HIT]) W(O_INBOX + o->slot, 0);          /* (20 frames without hits) */
        else if (wm_hit(o, form2 ? 59 : 65, 3) >= 0) m[MW_HIT] = 20;
        break; }
    case MP_PLATE: {                                     /* turns shots away */
        static const struct { int8_t x, y; uint8_t w, h; } k_at[2][3] = {{{-46, -31, 64, 32}, {-20, -12, 48, 68}, {-46, 38, 64, 64}}, {{-7, -12, 48, 68}, {-28, 40, 64, 32}, {0, 0, 0, 0}}};
        const int f = o->aux >> 2 & 1, i = o->aux & 3;
        mw_hold(o, 0); W(O_INBOX + o->slot, 0);
        const int y = mw_y() + k_at[f][i].y;
        o->x = (x0 + mw_x() + k_at[f][i].x) * 256; o->y = (y < 8 ? 8 : y) * 256;
        solid_box(o, CLS_DEFLECT, k_at[f][i].w, k_at[f][i].h);
        break; }
    case MP_DECK: {                                      /* aux: which torpedo | 2 the shots' | 4 the rear | its kind << 4 */
        const int i = o->aux & 1, kind = o->aux >> 4, rear = o->aux & 4, ride = en_rider(o) && R(O_CLASS + o->slot) == CLS_ONEWAY;
        const int32_t x1 = o->x, y1 = o->y;
        mw_hold(o, 0); W(O_INBOX + o->slot, 0);
        const int tx = mw_tx(i), x = tx + (kind == TOR_SHORT ? 5 : rear ? 31 : -31);
        if (m[k_mw_tor[i]] != kind || x < -36) { harmless(o); o->fate = 2; return; }
        o->x = (x0 + x) * 256; o->y = (k_mw_ty[i] + 8) * 256;
        if (rear && tx >= mw_x() - 49) { harmless(o); break; }
        solid_box(o, o->aux & 2 ? CLS_DEFLECT : CLS_ONEWAY, 64, 32);
        if (!(o->aux & 2)) en_carry(o, ride, x1, y1);
        break; }
    case MP_ROCKET: {                                    /* aux: its number << 3 | way */
        int d = o->aux & 7;
        if (!t) { o->hp = 1; o->vx = 0; }
        box(o, 1, 5, 16, 16);
        if (en_take_hits(o) == 2) { SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = 3; return; }
        if (t >= 20 && t % 10 == 0) {
            const int dx = player_x() - px(o->x), dy = player_feet() - 12 - px(o->y), cross = k_mw_dir[d][0] * dy - k_mw_dir[d][1] * dx, dot = k_mw_dir[d][0] * dx + k_mw_dir[d][1] * dy;
            if (dot <= 0 || abs(cross) > dot) d = (d + (cross >= 0 ? 1 : 7)) & 7;
            o->aux = (uint8_t)((o->aux & ~7) | d);
        }
        o->x += k_mw_dir[d][0] * 3 / 2; o->y += k_mw_dir[d][1] * 3 / 2;
        o->right = 0; en_hold(o, MF_ROCKET + 2 * ((d + 2) & 7) + (t / 3 & 1));
        o->timer = (uint8_t)(t + 1);
        if (t == 240 && hard && !o->vx) { o->vx = 1; o->timer = 180; }     /* (a byte: 270 frames) */
        if (t >= 210 && (!hard || o->vx)) { SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); harmless(o); o->fate = 3; return; }
        if (outside(o, 40)) o->fate = 2;
        break; }
    case MP_SHOT: {                                      /* aux: where it is on its circle of 16 px round the way */
        const int v = hard ? 0x3C0 : 0x300;
        if (!t) {
            /* at 24 px over his middle, every other one 36 ($8011E8C0); between straight down and nearly straight up to the left */
            const int dx = player_x() - px(o->x), dy = player_feet() - 12 - (o->aux & 1 ? 36 : 24) - px(o->y), d = (int)isqrt((uint32_t)(dx * dx + dy * dy) * 256u);
            if (dx >= 0 && dy >= 0) { o->vx = 0; o->vy = v; }
            else if (dy < 0 && dx * 971 > dy * 238) { o->vx = -v * 238 / 1000; o->vy = -v * 971 / 1000; }
            else { o->vx = dx * 16 * v / d; o->vy = dy * 16 * v / d; }
            o->aux = (uint8_t)(o->vx == 0 ? 0x40 : abs(o->vy) < -o->vx / 2 ? 0x80 : o->vy > 0 ? 0x60 : 0xA0);
        } else { o->x -= sin256((o->aux + 0x40) << 8) * 16; o->y -= sin256(o->aux << 8) * 16; o->aux = (uint8_t)(o->aux - 6 * (v >> 8)); }
        o->x += o->vx + sin256((o->aux + 0x40) << 8) * 16; o->y += o->vy + sin256(o->aux << 8) * 16;
        shot_box(o, 4, 14, 14);
        en_hold(o, MF_SHOT + (t / 2 % 3 + 2) % 3); o->timer = (uint8_t)(t % 60 + 1);
        if (outside(o, 16)) o->fate = 2;
        break; }
    case MP_BULB: mw_bulb(o); break;
    case MP_HALF:
        harmless(o); en_hold(o, MF_HALF);
        o->x += o->vx; o->y += o->vy; o->vy += 0x40;
        if (outside(o, 16)) o->fate = 2;
        break;
    case MP_BALL: {                                      /* aux: 0 to the ceiling, 1 to the floor; 2 it is there */
        static const uint8_t k_pic[5] = {2, 0, 1, 2, 3}; /* motion 19: 40, 38, 39, 40, 41, then 41, 42 again and again */
        const int step_ = st == MS10_ELEC ? R(O_AUX + 8) : 9, low = o->aux & 1, tx = m[MW_LOW] & 1 ? 6 : 112, ty = low ? 232 : 24;
        shot_box(o, 4, 14, 14);
        if (step_ >= 8) { harmless(o); en_hold(o, MF_BALL + 4); if (o->vx != 1) { o->vx = 1; o->timer = 0; break; } if (t >= 3) o->fate = 2; else ++o->timer; break; }
        en_hold(o, MF_BALL + (t < 10 ? k_pic[t / 2] : 3 + (t / 2 & 1)));
        if (t < 250) ++o->timer; else o->timer = 246;
        if (step_ == 4 && !(o->aux & 2)) {
            const int dx = (x0 + tx) * 256 - o->x, dy = ty * 256 - o->y;
            const int far10 = (int)isqrt((uint32_t)((dx >> 6) * (dx >> 6) + (dy >> 6) * (dy >> 6))) * 64;
            if (far10 <= 0x900) { o->x = (x0 + tx) * 256; o->y = ty * 256; o->aux |= 2; }
            else { o->x += (int)((int64_t)dx * 0x900 / far10); o->y += (int)((int64_t)dy * 0x900 / far10); }
        } else if (step_ > 4) { o->x = (x0 + m[MW_WX]) * 256; o->y = ty * 256; }
        break; }
    default: harmless(o); o->fate = 2;
    }
}

/* the bulb ($8011D350 makes it): aux 0 falls, 1 brakes, 2 flies at him, 3 has him (vx, vy: where he is held) */
static void mw_bulb_open(Obj *o)
{
    for (int q = -1; q < 2; q += 2) { const int s = child(o, px(o->x), px(o->y), 0, MP_HALF); if (s >= 0) en_set_speed(s, q * 0x100, -0x200); }
    SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); harmless(o); o->fate = 2;
    MTRACE("the bulb is open\n");
}
static void mw_bulb(Obj *o)
{
    const int v = s_mode >= 2 ? 0x500 : 0x400, x0 = MW_PAGE * 256;
    int mx, my; en_player_pos(&mx, &my);
    if (!o->timer && !o->aux) { o->hp = 6; o->vx = o->vy = 0; }
    o->right = 0;
    if (o->aux < 3) {
        box(o, 0xA, 0, 14, 14);                          /* (class $A: shots hit it, he goes through) */
        if (en_take_hits(o) == 2) { o->fate = 0; mw_bulb_open(o); return; }
        en_hold(o, MF_BULB + o->timer / 12 % 2);
        o->timer = (uint8_t)(o->timer % 24 + 1);
        if (!o->aux) { o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40; if (px(o->y) > mw_y() + 64) o->aux = 1; }
        else if (o->aux == 1) { o->vy = o->vy * 0xC0 / 256; if (o->vy < 0x80) { o->aux = 2; o->vx = -v; o->vy = 0; } }
        else {
            const int dx = mx - px(o->x), dy = my + HEAD - 8 - px(o->y);
            if (dx < 0 && abs(dy) <= -dx) { const int d = (int)isqrt((uint32_t)(dx * dx + dy * dy) * 256u); o->vx = dx * 16 * v / d; o->vy = dy * 16 * v / d; }
            if (touches_player(o, 8, 8) && pl_alive() && !mm6_controls_hurt()) {
                o->aux = 3; o->timer = 0; o->vx = mx - x0; o->vy = my;
                SFX10(SE10_EM_BULB_OPEN, SE9_SHOCK, 0x23);
                MTRACE("the bulb has him at %d, %d\n", mx - x0, my);
                return;
            }
        }
        o->x += o->vx; o->y += o->vy;
        if (outside(o, 16)) o->fate = 2;
        return;
    }
    box(o, 0xA, 0, 48, 48);                              /* (MM10: 40 x 39; his shots start at its edge) */
    if (en_take_hits(o) == 2) { o->fate = 0; mw_bulb_open(o); return; }
    en_hold(o, MF_BULB + (o->timer < 8 ? 2 + o->timer / 2 : 4 + o->timer / 2 % 2));
    o->timer = (uint8_t)(o->timer < 200 ? o->timer + 1 : 197);
    if (!pl_alive() || abs(mx - px(o->x)) > 30 || abs(my + 4 - px(o->y)) > 20) { mw_bulb_open(o); return; }
    o->x += (mx * 256 - o->x) / 4; o->y += ((my + 4) * 256 - o->y) / 4;
    if (mm6_controls_hurt()) return;                                 /* (hurt: he is knocked away) */
    mm6_coop_keep();
    W(O_X, o->vx); W(O_XSUB, 0); W(O_Y, o->vy); W(O_YSUB, 0); W(0x05C8, 0); W(0x05B1, 0);
    W(0x40, R(0x40) & 0x70); W(0x42, R(0x42) & 0x70);    /* he can shoot, and no more */
}
static void mw_go(Obj *o, int phase) { o->phase = phase; o->aux = 0; o->timer = 0; o->vx = o->vy = 0; MTRACE("machine %d\n", phase); }
static void mw_next(Obj *o) { ++o->aux; o->timer = 0; }
static void mw_pick(Obj *o, int second)                  /* bulb or lightning, then the other. MW_PICK: the last | how often running << 1 | the other comes << 4 */
{
    uint8_t *m = sram();
    int what = m[MW_PICK] & 1, n = m[MW_PICK] >> 1 & 7;
    const int alive = mw_count(MP_BULB) > 0;
    if (second) { mw_go(o, what ? MS10_BULB : MS10_ELEC); m[MW_PICK] &= 0x0F; return; }
    const int new_ = chance(o) >> 3 & 1;
    if (new_ != what) n = 0;
    else if (++n > 2) { what = !new_; n = 0; m[MW_PICK] = (uint8_t)what; goto set; }
    what = new_;
set:
    if (alive) what = 1;                                 /* (0 the bulb) */
    m[MW_PICK] = (uint8_t)(what | n << 1 | 0x10);
    mw_go(o, what ? MS10_ELEC : MS10_BULB);
}
static void mw_done(Obj *o) { if (sram()[MW_PICK] & 0x10) mw_pick(o, 1); else mw_go(o, MS10_VOLLEY); }
static void mw_fill(Obj *o, int t) { if (!t) b4w_start_bar(o); if (t % 4 == 0 && o->hp < 0x1B) { ++o->hp; SFX10(SE10_GAGE, 6, 0x31); } }
static int mw_rise(Obj *o)                               /* to its height in form 2, slower at the end. 1: there */
{
    const int y = wm_get(MW_YH);
    if (!o->vy) o->vy = -0x100;
    if (y < (MW_HIGH + 4) * 256) o->vy = o->vy * 0xF4 / 256;
    if (o->vy > -8) o->vy = -8;
    if (y + o->vy > MW_HIGH * 256) { wm_set(MW_YH, y + o->vy); return 0; }
    wm_set(MW_YH, MW_HIGH * 256); o->vy = 0;
    return 1;
}
static void ai_machine10(Obj *o)
{
    uint8_t *m = sram();
    const int x0 = MW_PAGE * 256, hard = s_mode >= 2;
    if (o->phase >= 0x80) { mw_part(o); return; }
    harmless(o); mw_hold(o, 0);
    if (b4w_moved_now(o)) return;
    if (o->phase == MS10_INIT) {
        if (CAM_X != x0 || !b5w_player_free() || R(O_XPAGE) != MW_PAGE) return;
        for (int i = 0; i < 16; ++i) m[i] = 0;
        m[MW_ON] = MW_MAGIC;
        wm_set(MW_XH, 336 * 256); wm_set(MW_YH, (MW_MIDY - 16) * 256);
        mw_go(o, MS10_ENTER);
        SOUND(0x0C);
        o->slot = b4w_to_slot8(o->slot);
        const char *e = getenv("MM6_WILY10_FORM");       /* QA: 2 without the skull */
        if (e && atoi(e) == 2) { wm_set(MW_XH, MW_HOME * 256); m[MW_PIC] = MPIC_BARE; mw_go(o, MS10_RISE); }
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;                    /* (the bar's byte: $FF empty) */
    if (m[MW_HIT]) --m[MW_HIT];
    const int t = o->timer++;
    if (o->timer > 250) o->timer = 250;
    if (o->phase <= MS10_FILL) b2w_lock_input(1);
    switch (o->phase) {
    case MS10_ENTER: {
        int x = wm_get(MW_XH);
        if (t == 8 && mm6_music10_ready() && mm6_music10_song() != M10_WILYMACHINE) SOUND(0x0C);
        if (o->aux == 0 || o->aux == 2) {                /* in to 184, 30 frames, back to 202 */
            const int in = !o->aux;
            if (!o->vx) o->vx = in ? -0x100 : 0x100;
            if (in ? x < 188 * 256 : x > 198 * 256) o->vx = o->vx * 0xF4 / 256;
            if (abs(o->vx) < 8) o->vx = in ? -8 : 8;
            x += o->vx;
            if (in ? x <= 184 * 256 : x >= MW_HOME * 256) { x = (in ? 184 : MW_HOME) * 256; o->vx = 0; mw_next(o); }
            wm_set(MW_XH, x);
        } else if (t >= 30) { mw_next(o); if (o->aux == 4) mw_go(o, MS10_FILL); }
        break; }
    case MS10_FILL:
        mw_fill(o, t);
        if (o->hp < 0x1B || t < 116) break;
        b2w_lock_input(0);
        mw_parts(o, 0);
        m[MW_LOW] = 0;
        mw_go(o, MS10_BOB);
        break;
    case MS10_BOB: case MS10_LAUNCH:
        if (o->hp < 0) { mw_go(o, MS10_LOSE1); m[MW_TOR] = m[MW_TOR2] = 0; return; }
        mw_torpedoes(o);
        if (o->phase == MS10_BOB) {
            wm_set(MW_YH, MW_MIDY * 256 + sin256(((m[MW_LOW] ? 0x40 : 0xC0) + 4 * (t + 1)) << 8) * 16);
            if (t >= 31) { m[MW_LOW] ^= 1; mw_go(o, MS10_LAUNCH); }
        } else {
            const int low = m[MW_LOW], i = low ? 0 : 1;
            if (o->aux == 0) {
                if (t < (low ? 30 : 0)) goto touch;
                const int r = chance(o) >> 2 & 1;
                mw_launch(o, i, low && !r ? TOR_LONG : TOR_SHORT, r);
                mw_next(o); o->vx = r; if (!low) o->aux = 3;
            } else if (o->aux < 3) {                     /* two rockets, 30 frames apart */
                const int n = o->aux - 1;
                if (t < 30 * n) goto touch;
                int is = 0;
                for (int s = 9; s <= LAST_SLOT; ++s) is |= R(O_TYPE + s) && en_slot_kind(s) == T_MACHINE10 && R(O_PHASE + s) == MP_ROCKET && R(O_AUX + s) >> 3 == n;
                if (!is) {
                    const int x = mw_x() + (n ? 39 : 27), y = mw_y() - 33, s = child(o, x0 + x, y, 0, MP_ROCKET);
                    if (s >= 0) W(O_AUX + s, n << 3 | 6);
                    mw_flash(o, x, y); MTRACE("rocket %d\n", n);
                }
                mw_next(o);
            } else if (!m[k_mw_tor[i]] || m[k_mw_tor[i]] >= TOR_BURST || mw_x() - mw_tx(i) > (o->vx ? 100 : 120)) mw_go(o, MS10_BOB);
        }
    touch:
        mw_touch(o, 0);
        break;
    case MS10_LOSE1: case MS10_LOSE2: {
        static const int8_t k_one[5][2] = {{-59, -8}, {-51, 40}, {30, 58}, {36, -19}, {-64, 0}},     /* $80310AB8 */
            k_two[7][2] = {{-25, -21}, {42, 46}, {-36, 30}, {36, -32}, {18, 24}, {-59, 20}, {-22, -43}};   /* $80310AE0 */
        const int x = mw_x(), y = mw_y(), i = t / 8;
        if (t % 8) break;
        if (o->phase == MS10_LOSE1) {
            if (i < 4) { mw_boom(o, x + k_one[i + 1][0], y + k_one[i + 1][1]); break; }
            for (int q = 0; q < 5; ++q) mw_boom(o, x + k_one[q][0], y + k_one[q][1]);
            m[MW_PIC] = MPIC_BARE; m[MW_LOW] = 0; m[MW_PICK] = m[MW_SHOTS] = m[MW_WL] = 0;
            mw_go(o, MS10_RISE);
            break;
        }
        m[MW_PIC] = MPIC_BARE | MPIC_SHAKE; m[MW_WL] = 0;
        if (i < 7) { mw_boom(o, x + k_two[i][0], y + k_two[i][1]); break; }
        mw_boom(o, x - 44, y - 4); mw_boom(o, x + 20, y); mw_boom(o, x + 50, y + 30);
        m[MW_PIC] = MPIC_SAUCER; m[MW_T] = 0; m[MW_HIT] = 0; W(0x0642, 0);
        wm_set(MW_XH, (x - 44) * 256); wm_set(MW_YH, (y - 12) * 256);
        mw_go(o, MS10_SAUCER);
        break; }
    case MS10_RISE:                                      /* 60 frames, up, another bar */
        if (o->aux == 0) { if (t >= 60) mw_next(o); break; }
        if (o->aux == 1) { if (mw_rise(o)) mw_next(o); break; }
        mw_fill(o, t);
        if (o->hp < 0x1B || t < 116) break;
        mw_parts(o, 1);
        mw_go(o, MS10_VOLLEY);
        break;
    case MS10_VOLLEY: case MS10_BULB: case MS10_ELEC:
        if (o->hp < 0) { mw_go(o, MS10_LOSE2); return; }
        if (o->phase == MS10_VOLLEY) {                   /* aux: 0, 1 a shot, then a dash: 2 off, 3 slower, 4 stop, 5 back, 6 slower, 7 stop | which << 3 */
            const int n = o->aux >> 3;
            int x = wm_get(MW_XH);
            switch (o->aux & 7) {
            case 0: if (t >= (n ? 0 : 30)) mw_next(o); break;
            case 1: {
                const int sx = mw_x() + 24, sy = mw_y() - 32, s = child(o, x0 + sx, sy, 0, MP_SHOT);
                if (s >= 0) W(O_AUX + s, m[MW_SHOTS]++ & 1);
                mw_flash(o, sx, sy); SFX10(SE10_EM_AIMBALL, SE9_SHOT, 0x23);
                if (n == 3) { mw_pick(o, 0); break; }
                mw_next(o); o->vx = 0; m[MW_WX] = (uint8_t)mw_x();
                break; }
            case 2: case 5: {
                const int dir = (o->aux & 7) == 2 ? -1 : 1;
                o->vx += 0x20 * dir;
                if (abs(o->vx) > 0x2C0) o->vx = 0x200 * dir;
                x += o->vx; wm_set(MW_XH, x);
                if (abs((x >> 8) - m[MW_WX]) >= 84) mw_next(o);
                break; }
            case 3: case 6:
                o->vx = o->vx * 0xF4 / 256;
                x += o->vx;
                if (abs(o->vx) < 0x80 || x > MW_HOME * 256) {
                    if ((o->aux & 7) == 6) x = MW_HOME * 256;
                    o->vx = 0; mw_next(o);
                }
                wm_set(MW_XH, x);
                break;
            default:
                if (t < 8) break;
                m[MW_WX] = (uint8_t)mw_x();
                mw_next(o); o->vx = 0;
            }
        } else if (o->phase == MS10_BULB) {
            if (t >= (hard ? 24 : 30)) {
                if (!mw_count(MP_BULB)) { child(o, x0 + mw_x() + 32, mw_y() + 48, 0, MP_BULB); SFX10(SE10_EM_BULB, SE9_SHOT, 0x23); }
                mw_done(o);
            }
        } else switch (o->aux) {
        case 0: if (t >= 30) { mw_next(o); o->vy = 0x100; } break;
        case 1: {
            int y = wm_get(MW_YH);
            if (y > (MW_LOWY - 4) * 256) o->vy = o->vy * 0xF0 / 256;
            if (o->vy < 8) o->vy = 8;
            y += o->vy;
            if (y >= MW_LOWY * 256) { y = MW_LOWY * 256; o->vy = 0; mw_next(o); }
            wm_set(MW_YH, y);
            break; }
        case 2: if (t >= 30) mw_next(o); break;
        case 3:
            if (!t) {
                for (int i = 0; i < 2; ++i) { const int s = child(o, x0 + mw_x() + 32 + 12 * i, mw_y() - 59, 0, MP_BALL); if (s >= 0) W(O_AUX + s, i); }
                SND10(SE10_EM_ELEC_MAKE);
            }
            if (t >= 30) { SND10(SE10_EM_ELEC_FLY); mw_next(o); }
            break;
        case 4: {
            int there = 0;
            for (int s = 9; s <= LAST_SLOT; ++s) there += R(O_TYPE + s) && en_slot_kind(s) == T_MACHINE10 && R(O_PHASE + s) == MP_BALL && R(O_AUX + s) & 2;
            if (there < mw_count(MP_BALL) && t < 90) break;
            m[MW_WX] = m[MW_LOW] & 1 ? 6 : 112; m[MW_WL] = 0;
            SFX10(SE10_EM_ELEC_WALL, SE9_THUNDER, 0x3B);
            MTRACE("lightning from %d\n", m[MW_WX]);
            mw_next(o);
            break; }
        case 5: m[MW_WL] = (uint8_t)(12 * (t + 1) > 208 ? 208 : 12 * (t + 1)); if (m[MW_WL] == 208) mw_next(o); break;
        case 6: {
            const int way = (t + 1) * (hard ? 0x280 : 0x200) >> 8;
            m[MW_WX] = (uint8_t)(way > 106 ? (m[MW_LOW] & 1 ? 112 : 6) : m[MW_LOW] & 1 ? 6 + way : 112 - way);
            if (way >= 106) mw_next(o);
            break; }
        case 7: if (t >= 30) { m[MW_WL] = 0; mw_next(o); } break;
        default: if (mw_rise(o)) { ++m[MW_LOW]; mw_done(o); return; }
        }
        mw_touch(o, 1);
        break;
    case MS10_SAUCER:                                    /* 10 frames, a dip, up and away */
        if (t < 10) { o->vy = 0x100; break; }
        wm_set(MW_YH, wm_get(MW_YH) + o->vy); o->vy -= 0x30;
        if (mw_y() > -48) break;
        m[MW_PIC] = MPIC_NONE;
        MTRACE("Wily is away\n");
        mm6_wily10_boss_down(o->stage, 60);
        mw_go(o, MS10_GONE);
        break;
    default: break;
    }
}
#endif

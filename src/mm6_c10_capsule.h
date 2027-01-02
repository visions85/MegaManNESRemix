/* [MM10] Wily's capsule of Wily 5; included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
    T_CAPSULE10,
#endif
#ifdef B10_MASTERS                                       /* k_master: the pictures' colours (stage MM6X_X9_MM10 + 12) */
    /* sprites are only the balls (green, dark blue), the pellet and Wily: capsule_canvas10's colours (1 black, 2 cream, 3 white, 4 green,
     * 5 dark blue). The bar's row: black, red, white */
    {MM6X_X9_MM10 + 12, T_CAPSULE10, 40, 0, {13, 14, 15}, {1, 11, 6}, {0, 0x11, 0x13, WH, 0x22, 0x23, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 2, 1, 0}, {0}, 0xE07FFu, 0, {{0, 0}}},
#endif
#ifdef B10_ROWS                                          /* k_type: ids M10(0x3FFFFF71u) up, 15 of them */
    {M10(0x3FFFFF74u), T_CAPSULE10, 41, 41, 0x73, "MM10 Wily Capsule", 28, 5, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef B10_GUARD                                         /* {MM6X_X9_MM10 + 12, page, T_X}: made with its room (page 18) */
    {MM6X_X9_MM10 + 12, 18, T_CAPSULE10},
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 12, T_X}: kinds of their own (another set) loaded with the room */
#endif
#ifdef B10_CASES
    case T_CAPSULE10: return ai_capsule10;
#endif
#ifdef B10_CODE
/* ---- Wily 5: Wily's capsule and its copy (class 1 index $11, record $8030C8F8: init $80110848, run $80110ACC; the capsules, record
 * $8030C9C0: run $80111820; their balls, class $1E: run $80112B68; set $73) ----------------------------------------------------------
 * The real one (28 hits, only it can be hurt) and a grey copy appear left and right, then vanish. Again and again: both appear at two
 * places, one of them attacks, both vanish; 60 frames. The attacker is the real one first, then they take turns. [ ] = MM10's Hard,
 * here Superhero Mode.
 *   VOLLEY ($80110E6C, $80111F60; two of nine places): the attacker lets five balls out in a half ring; both vanish; one after the other,
 * 20 [10] frames apart, the balls fly at Mega Man ($500) to the edge of the picture; twice [three times]. Then ($80110FB8) both appear at the
 * sides and the balls fly into the other capsule.
 *   LARGE ($80110F18, $801135B8; at the sides, opposite each other): a large ball sinks, crosses under the other capsule and rises into
 * it (from the real one 48 px over the floor, from the copy in the floor), comes out again and sweeps the room at that height 1-3 [2-4]
 * times, dropping balls at fixed columns, and at the edges.
 * Which: one or the other by chance, at most twice running ($80110C8C).
 *   Copy ($80111348): a shot does nothing to it, but it whirls round for 44 frames and shoots a pellet at Mega Man.
 *   Defeat ($80112644): the copy bursts; the real one burns for 120 frames, and Wily flies out over the top of the picture.
 * Both capsules are drawn into the background (capsule10_draw), the rest is sprites. MM10's y + 16.
 * Kinds of object (all T_CAPSULE10): the real one in slot 8, which runs the fight, too (phase = its state); $80 | state the copy; $A0 up the rest.
 * A capsule: aux = step | move 3's step << 4 | $80 can be hit, timer = MM10's $CC, vx = motion << 8 | its frame, vy = $16 << 8 | $CF (whirls). */
enum { CAPS_INTRO, CAPS_HIDDEN, CAPS_APPEAR, CAPS_MOVE, CAPS_LEAVE, CAPS_BURN, CAPS_FLEE, CAPS_INIT = 0x7F,
       CAPB_SPREAD = 0xA0, CAPB_WAIT, CAPB_SHOT, CAPB_HOME, CAPB_LARGE, CAPB_SWEEP, CAPB_DROP, CAPB_PELLET = 0xB0, CAPB_BOOM, CAPB_BIGBOOM };
enum { CAPM_ON, CAPM_STATE, CAPM_MOVE, CAPM_STEP, CAPM_TIME, CAPM_ROUND, CAPM_BALLS, CAPM_GONE, CAPM_AT, CAPM_SHOOTS = CAPM_AT + 2, CAPM_LAST, CAPM_RUN, CAPM_PIC, CAPM_HIT = CAPM_PIC + 2 };   /* stage RAM */
enum { CAPM_MAGIC = 0xA7, CAPM_PAGE = 18, CAPM_X0 = CAPM_PAGE * 256, CAPM_FLOOR = 208, CAPV_VOLLEY = 0, CAPV_LARGE, CAPV_HOME = 3 };

/* 0-20 the set's own pictures (0-10 and 17-19 are only drawn into the background), 21 the common pellet (set 0) */
enum { CAPSULE10_PICS = 22 };
static int capsule_canvas10(unsigned i, uint8_t c[EB_H][EB_W])
{
    static const uint8_t own[16] = {0, 1, 0, 3, 0, 0, 3, 2, 0, 2, 0, 0, 0, 3, 4, 5};
    if (!layout_canvas(i < 21 ? 0x73 : 0, i < 21 ? i : 26, c)) return 0;
    for (int y = 0; y < EB_H; ++y) for (int x = 0; x < EB_W; ++x) c[y][x] = i < 21 ? own[c[y][x]] : c[y][x] == 1 || c[y][x] == 5 ? 1 : c[y][x] ? 3 : 0;
    return 1;
}

/* the capsules' motions ($8030CA88): 0 rest, 1 waves, 2 appears, 3 vanishes, 4 laughs, the same 5-8 for the copy, 9 it whirls */
typedef struct { uint8_t n, pic[4], dur[4]; } CapMotion;
static const CapMotion k_cap10[10] = {{1, {0}, {1}}, {2, {1, 2}, {10, 10}}, {2, {19, 17}, {6, 6}}, {2, {17, 19}, {6, 6}}, {2, {3, 4}, {15, 1}},
                                      {1, {5}, {1}}, {2, {6, 7}, {10, 10}}, {2, {19, 18}, {6, 6}}, {2, {18, 19}, {6, 6}}, {4, {9, 8, 10, 8}, {12, 10, 12, 10}}};
static int cap_pic10(int motion, int t)                  /* | $80: its last frame is over */
{
    const CapMotion *k = &k_cap10[motion];
    int len = 0, i = 0;
    for (int j = 0; j < k->n; ++j) len += k->dur[j];
    const int over = t >= len;
    if (over) t = motion == 2 || motion == 3 || motion == 7 || motion == 8 || motion == 4 ? len - 1 : t % len;
    while (t >= k->dur[i]) t -= k->dur[i++];
    return k->pic[i] | over << 7;
}
static int copy10_slot(void)
{
    for (int s = 9; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == T_CAPSULE10 && (R(O_PHASE + s) & 0xF0) == 0x80) return s;
    return -1;
}
static int real10_there(void) { return en_slot_kind(8) == T_CAPSULE10 && R(O_PHASE + 8) < CAPS_BURN; }

/* the two capsules in the background: colours as they are, then the row of each 16 x 16 cell */
enum { QW = 1, QC, QO, QR, QG, QD, QK, QS, QN = QS + 4 };       /* (QK: its black; QS + 1-3 the Earth's colours behind it) */
static void capsule10_draw(int k)
{
    static uint8_t scr[240 * 256], c[240 * 256], tiles[13 * 16][4], rows[13 * 16];
    static const uint8_t to[16] = {0, QK, QD, QG, 0, QK, QW, QC, 0, QC, QO, QR, 0, QW, QO, QO};
    /* white, orange, red / white, cream, red / the floor's: grey (its own first colour is in none of its tiles), blue, white / the Earth's (only where that is) */
    static const uint8_t fit[4][QN] = {{0, 1, 1, 2, 3, 1, 2, 0, 0, 0, 1, 1}, {0, 1, 2, 2, 3, 1, 2, 0, 0, 0, 1, 1}, {0, 3, 3, 1, 0, 1, 1, 0, 0, 2, 2, 3}, {0, 3, 3, 0, 0, 3, 0, 0, 0, 1, 2, 3}};
    static const uint8_t lost[4][QN] = {{0, 0, 7, 0, 0, 40, 40, 0, 0, 5, 5, 3}, {0, 0, 0, 8, 0, 40, 40, 0, 0, 5, 5, 3}, {0, 0, 4, 9, 9, 0, 0, 0, 0, 1, 1, 1}, {0, 2, 5, 6, 5, 5, 2, 0, 0, 0, 0, 0}};
    static const uint8_t from[2][3] = {{6, 10, 11}, {6, 7, 11}};
    uint8_t *m = sram(), cell[4], floor_ = 1, sky = 1, bg[4];
    const int s = mm6x_x9_stage(k);
    if (s < 0 || !s_st[s].ok || m[CAPM_ON] != CAPM_MAGIC) return;
    if (R(0x57) != CAPM_PAGE) { m[CAPM_ON] = 0; return; }
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i)        /* (Ice Slasher freezes nothing here: the fight counts its balls) */
        if (en_slot_kind(i) == T_CAPSULE10 && mm6_weapons_mm1_frozen(i)) mm6_weapons_mm1_freeze(i, 0);
    if (cyc_mod_isolated() || R(0x51) || R(0x0698) || (R(O_TYPE + 0x16) != 0x80 && R(O_TYPE) != 3 && R(O_TYPE) != 4) || !bt_begin(s, CAPM_X0)) return;
    mm6x9_cell(s, CAPM_PAGE, 8, 13, cell, &floor_);
    mm6x9_cell(s, CAPM_PAGE, 8, 2, cell, &sky);
    for (int r = 0, b = 0; b < 4; ++b) if (b != floor_ && b != sky && r < 2) bg[r++] = (uint8_t)b;
    bg[2] = floor_; bg[3] = sky;
    const int g10 = s_g10, hit = m[CAPM_HIT] & 2, copy = copy10_slot();
    s_g10 = 1;
    for (int r = 0; r < 2; ++r) set_bg_row(0x73, bg[r], from[r], 0);
    { const uint8_t c3[3] = {0x10, R(0x0362 + 4 * floor_), R(0x0363 + 4 * floor_)}; put_colours(0x0361 + 4 * floor_, c3); }
    if (m[CAPM_HIT]) --m[CAPM_HIT];
    memset(scr, 0, sizeof scr);
    for (int i = 0; i < 2; ++i) {
        const int slot = i ? copy : 8;
        if (!m[CAPM_PIC + i] || slot < 0) continue;
        memset(c, 0, sizeof c);
        if (!layout_put(0x73, m[CAPM_PIC + i] - 1u, c, 256, 240, px(en_get_x(slot)) - CAPM_X0, px(en_get_y(slot)))) continue;
        for (int q = 0; q < 240 * 256; ++q) if (to[c[q]]) scr[q] = !i && hit && to[c[q]] != QK ? QW : to[c[q]];
    }
    s_g10 = g10;
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    for (int near_ = 0; near_ <= 10; near_ += 2) {       /* more tiles than there are: small differences go */
        s_bt.used = s_bt.lost = 0; s_bt.near_ = near_;
        for (int q = 0; q < 13 * 16; ++q) {              /* (the floor is below) */
            const int x0 = (q & 15) * 16, y0 = (q >> 4) * 16;
            uint8_t v[256];
            int cnt[QN] = {0}, best = 0, least = 1 << 30;
            if (mm6x9_cell(s, CAPM_PAGE, q & 15, q >> 4, tiles[q], &rows[q]) < 0) return;
            for (int i = 0; i < 256; ++i) ++cnt[scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]];
            if (cnt[0] + cnt[QK] == 256) continue;
            if (rows[q] == sky && chr)                   /* the Earth stays behind it, in the cell's colours */
                for (int i = 0; i < 256; ++i) {
                    uint8_t *at = &scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)];
                    const uint8_t *g = chr + tiles[q][(i >> 7) * 2 + (i >> 3 & 1)] * 16 + (i >> 4 & 7);
                    const int bit = 7 - (i & 7), e = (g[0] >> bit & 1) | (g[8] >> bit & 1) << 1;
                    if ((!*at || *at > QS) && e) { --cnt[*at]; *at = (uint8_t)(QS + e); ++cnt[*at]; }
                }
            for (int r = 0; r < (rows[q] == sky && y0 < 80 ? 4 : 3); ++r) {
                int l = 0;
                for (int i = 1; i < QN; ++i) l += cnt[i] * lost[r][i];
                if (l < least) { least = l; best = r; }
            }
            for (int i = 0; i < 256; ++i) v[i] = fit[best][scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]];
            bt_cell(v, tiles[q]);
            rows[q] = bg[best];
        }
        if (!s_bt.lost) break;
    }
    for (int q = 0; q < 13 * 16; ++q) en_put_cell(CAPM_X0 + (q & 15) * 16, (q >> 4) * 16, tiles[q], rows[q]);
    bt_end("MM10 Wily Capsule");
}

static void cap_go10(Obj *o, int state) { o->phase = (o->phase & 0x80) | state; o->aux &= 0x80; if (o->slot == 8) MTRACE("capsule %d\n", state); }
static void cap_motion10(Obj *o, int motion) { o->vx = motion << 8; }
static void cap_place10(Obj *o)                          /* $801111B4: where this move wants it */
{
    static const uint8_t k_x[3] = {48, 128, 208}, k_y[3] = {64, 112, 160};   /* $8030CAA8 (index: column * 3 + row) */
    const uint8_t *m = sram();
    const int copy = o->phase >> 7;
    if (m[CAPM_MOVE] == CAPV_VOLLEY) { const int at = m[CAPM_AT + copy]; o->x = (CAPM_X0 + k_x[at / 3]) * 256; o->y = k_y[at % 3] * 256; }
    else { o->x = (CAPM_X0 + ((m[CAPM_AT] ^ copy) & 1 ? 232 : 24)) * 256; o->y = 112 * 256; }   /* $8030CAF0 */
    if (o->slot != 8) return;
    MTRACE("at %d, %d\n", px(o->x) & 255, px(o->y));
}
static int cap_free10(Obj *o)                            /* the copy whirls to the end first */
{
    int n = o->vy & 255;
    if (!(o->phase & 0x80) || !n) return 1;
    o->vy = (o->vy & ~255) | --n;
    if (n) return 0;
    cap_motion10(o, 6);
    return 1;
}
static void cap_hit10(Obj *o, uint8_t v)
{
    uint8_t *m = sram();
    const int own = mm6_weapons_selected() >= 58 && mm6_weapons_selected() <= 68 && v >> 4 == 0xE;   /* MM10's own weapons */
    if (!v || v == 0x20 || v == 0x30 || v == 0x40) return;
    if ((o->phase & 15) == CAPS_INTRO) return;             /* (his energy still fills: a shot on its way that took all of it would leave the intro waiting for ever) */
    if (o->phase & 0x80) {                               /* the copy: every shot is answered */
        const int s = child(o, px(o->x), px(o->y) + 15, 0, CAPB_PELLET);
        int x, y; en_player_pos(&x, &y);
        if (s >= 0) { Obj to; aim_at(&to, px(o->x), px(o->y) + 15, x, y, 0x700); en_set_speed(s, to.vx, to.vy); }
        if (o->vx >> 8 != 9) { cap_motion10(o, 9); if ((o->vy & 255) < 0x2C) o->vy = (o->vy & ~255) | 0x2C; }
        MTRACE("copy hit $%02X\n", v);
        return;
    }
    if (m[CAPM_HIT]) return;                               /* (20 frames without hits) */
    const int w = v >> 4, dmg = own ? (mm6_weapons_selected() == 60 ? 2 : 0) : w == 1 ? ((v & 15) >= 3 ? 3 : 1) : v == 0x14 ? 2 : v & 15;
    if (!dmg) return;
    SOUND(0x35);
    m[CAPM_HIT] = 20;
    o->hp = (o->hp > 0x7F ? o->hp - 0x100 : o->hp) - mm6_cheats_dmg(dmg);
    MTRACE("capsule hit $%02X by weapon %d: hp %d\n", v, mm6_weapons_selected(), o->hp + 1);
    if (o->hp < 0) o->hp = -1;
}
static void cap_move10(Obj *o)                           /* state 3 */
{
    uint8_t *m = sram();
    const int copy = o->phase >> 7, base = copy ? 5 : 0, shoots = m[CAPM_SHOOTS] == copy, over = cap_pic10(o->vx >> 8, o->vx & 255) >> 7;
    const int x = px(o->x), y = px(o->y);
    if (m[CAPM_MOVE] == CAPV_HOME) {                         /* $801124E8: it appears again, for the balls */
        const int step3 = o->aux >> 4 & 7;
        if (!step3) { cap_place10(o); cap_motion10(o, base + 2); o->aux += 0x10; return; }
        if (step3 == 1) { if (over) o->aux += 0x10; }
        else if (step3 == 2) { cap_motion10(o, base + 1); o->aux = (o->aux + 0x10) | 0x80; }
        if (cap_free10(o) && !m[CAPM_STATE]) cap_go10(o, CAPS_LEAVE);
        return;
    }
    if (m[CAPM_MOVE] == CAPV_LARGE) {                        /* $801121E8 */
        if (!(o->aux & 15)) {
            cap_motion10(o, base + 1);
            if (shoots) { SFX10(SE10_EM_CAPSULE_LARGE, SE9_SHOT, 0x23); child(o, x, y + 15, 0, CAPB_LARGE); }
            ++o->aux;
        }
        if (cap_free10(o) && !m[CAPM_BALLS]) cap_go10(o, CAPS_LEAVE);
        return;
    }
    switch (o->aux & 15) {                               /* $80111F60 */
    case 0:
        cap_motion10(o, base + 1);
        if (shoots) {
            for (int i = 0; i < 5; ++i) { const int s = child(o, x, y + 15, 0, CAPB_SPREAD); if (s >= 0) W(O_AUX + s, i); }
            SFX10(SE10_EM_CAPSULE_BALLS, SE9_SHOT, 0x23);
        } else if (!copy) { cap_motion10(o, 4); o->vy = (o->vy & 255) | 40 << 8; }
        o->timer = 50;
        ++o->aux;
        break;
    case 1:
        if (!copy) {
            if (o->vx == (4 << 8 | 15)) SFX10(SE10_EM_CAPSULE_LAUGH, SE9_SHOT, 0x23);
            if (o->vy >> 8 & 255) { o->vy -= 0x100; break; }
            cap_motion10(o, 1);
        }
        ++o->aux;
        break;
    case 2:
        if (cap_free10(o) && m[CAPM_GONE]) ++o->aux;
        break;
    case 3:
        cap_motion10(o, base + 3); o->aux = (o->aux & ~0x80) + 1;
        break;
    case 4:
        if (over) ++o->aux;
        break;
    default: break;
    }
}
static void cap_run10(Obj *o)
{
    uint8_t *m = sram();
    const uint8_t v = R(O_INBOX + o->slot);
    const int copy = o->phase >> 7, base = copy ? 5 : 0, own = mm6_weapons_selected() >= 58 && mm6_weapons_selected() <= 68 && mm6_weapons_selected() != 60;
    W(O_INBOX + o->slot, 0);
    if (o->aux & 0x80) cap_hit10(o, v);
    if (!copy && o->hp < 0) return;
    const int motion = o->vx >> 8, over = cap_pic10(motion, o->vx & 255) >> 7;
    switch (o->phase & 15) {
    case CAPS_INTRO:                                       /* $80111A10 */
        switch (o->aux & 15) {
        case 0: cap_motion10(o, base + 2); ++o->aux; break;
        case 1: if (over) { cap_motion10(o, base + 1); o->timer = 30; ++o->aux; } break;
        case 2: if (o->timer) --o->timer; else ++o->aux; break;
        case 3:
            if (copy) { if ((R(O_PHASE + 8) & 15) != CAPS_INTRO) { cap_go10(o, CAPS_LEAVE); o->aux |= 2; } break; }
            b4w_start_bar(o); o->timer = 0; o->aux = (o->aux | 0x80) + 1;
            /* fallthrough */
        default:
            if (o->timer++ % 4 == 0 && o->hp < 0x1B) { ++o->hp; SFX10(SE10_GAGE, 6, 0x31); }
            if (o->timer < 116) break;
            MTRACE("bar full\n");
            b2w_lock_input(0);
            o->timer = 0; cap_go10(o, CAPS_LEAVE); o->aux |= 2;
        }
        break;
    case CAPS_HIDDEN:
        o->aux = 0;
        if (m[CAPM_STATE] == 2) cap_go10(o, CAPS_APPEAR);
        break;
    case CAPS_APPEAR:                                      /* $80111CB8 */
        switch (o->aux & 15) {
        case 0: cap_place10(o); cap_motion10(o, base + 2); ++o->aux; break;
        case 1: if (over) ++o->aux; break;
        case 2: cap_motion10(o, base + 1); o->timer = 40; o->aux = (o->aux | 0x80) + 1; break;
        default: if (o->timer) --o->timer; else cap_go10(o, CAPS_MOVE);
        }
        break;
    case CAPS_MOVE: cap_move10(o); break;
    case CAPS_LEAVE:                                       /* $80111DE8 */
        switch (o->aux & 15) {
        case 0: if (o->timer < 40) o->timer = 40; ++o->aux; break;
        case 1:
            if (o->timer) { --o->timer; cap_free10(o); break; }
            if (cap_free10(o)) ++o->aux;
            break;
        case 2: cap_motion10(o, base + 3); o->aux = (o->aux & ~0x80) + 1; break;
        default: if (over) cap_go10(o, CAPS_HIDDEN);
        }
        break;
    default: break;
    }
    const int hidden = (o->phase & 15) == CAPS_HIDDEN || ((o->phase & 15) == CAPS_MOVE && m[CAPM_MOVE] == CAPV_VOLLEY && (o->aux & 15) > 4) ||
                       ((o->phase & 15) == CAPS_MOVE && m[CAPM_MOVE] == CAPV_HOME && !(o->aux >> 4 & 7));
    m[CAPM_PIC + copy] = (uint8_t)(hidden ? 0 : 1 + (cap_pic10(o->vx >> 8, o->vx & 255) & 0x7F));
    if ((o->vx & 255) < 200) ++o->vx; else if (o->vx >> 8 < 2 || o->vx >> 8 == 5 || o->vx >> 8 == 6) o->vx -= 180;
    if (o->aux & 0x80) box(o, own && !copy ? 6 : 1, 5, 41, 41); else harmless(o);
}

static void ball10(Obj *o)                               /* aux: its number | $10 it knows its turn */
{
    static const int16_t k_dir[5][2] = {{0x200, 0}, {0x169, 0x169}, {0, 0x200}, {-0x169, 0x169}, {-0x200, 0}};
    uint8_t *m = sram();
    const int i = o->aux & 7, x = px(o->x) - CAPM_X0, y = px(o->y), large = o->phase >= CAPB_LARGE, hard = s_mode >= 2;
    const int other = m[CAPM_SHOOTS] ? 8 : copy10_slot();
    if (large) shot_box(o, 4, 20, 20); else shot_box(o, 3, 9, 9);
    const int t = o->hp = (o->hp + 1) % 12;              /* (the picture's clock) */
    en_hold(o, (large ? 14 : 11) + t / 4);
    if (!real10_there() || other < 0) { harmless(o); o->fate = 5; return; }
    const int ox = px(en_get_x(other)) - CAPM_X0, oy = px(en_get_y(other));
    switch (o->phase) {
    case CAPB_SPREAD:                                      /* $80112CCC */
        if (o->timer < 17) { o->x += k_dir[i][0]; o->y += k_dir[i][1]; }
        if (++o->timer < 37) break;
        o->phase = CAPB_WAIT; o->timer = 0; ++m[CAPM_BALLS];
        break;
    case CAPB_WAIT:                                        /* $801130F4 */
        if (!o->timer) {
            if (m[CAPM_MOVE] == CAPV_HOME) { o->phase = CAPB_HOME; break; }
            if (m[CAPM_BALLS]) break;
            if (!(o->aux & 0x10)) {
                const int from = m[CAPM_SHOOTS] ? copy10_slot() : 8;
                if (from >= 0 && player_x() < px(en_get_x(from))) o->aux = 4 - i;
                o->aux |= 0x10;
            }
            o->timer = 1 + ((o->aux & 7) + 1) * (hard ? 10 : 20);
        }
        if (--o->timer > 1) break;
        o->timer = 0; o->phase = CAPB_SHOT; ++m[CAPM_GONE];
        { int tx, ty; en_player_pos(&tx, &ty); aim_at(o, CAPM_X0 + x, y, tx, ty, 0x500); }
        SFX10(SE10_EM_CAPSULE_SHOT, SE9_SHOT, 0x23);
        break;
    case CAPB_SHOT:                                        /* $80112DE4 */
        o->x += o->vx; o->y += o->vy;
        if (px(o->x) - CAPM_X0 > 6 && px(o->x) - CAPM_X0 < 250 && px(o->y) > 22 && px(o->y) < 234) break;
        if (px(o->x) - CAPM_X0 < 6) o->x = (CAPM_X0 + 6) * 256; else if (px(o->x) - CAPM_X0 > 250) o->x = (CAPM_X0 + 250) * 256;
        if (px(o->y) < 22) o->y = 22 * 256; else if (px(o->y) > 234) o->y = 234 * 256;
        o->vx = o->vy = 0; o->timer = 0; o->phase = CAPB_WAIT; ++m[CAPM_BALLS];
        break;
    case CAPB_HOME:                                        /* $80113254 */
        if (o->timer < 30) { ++o->timer; break; }
        aim_at(o, x, y, ox, oy + 15, 0x500);
        o->x += o->vx; o->y += o->vy;
        if (abs(px(o->x) - CAPM_X0 - ox) >= 8 || abs(px(o->y) - oy - 15) >= 8) break;
        harmless(o); o->fate = 2;
        break;
    case CAPB_LARGE: {                                     /* $801135B8; timer: 0 down, 1 across, 2 up */
        const int v = hard ? 0x500 : 0x4C0;
        if (!o->timer) {
            o->y += v;
            if (!wall(o, px(o->x), px(o->y)) && !(other != 8 && wall(o, px(o->x), px(o->y) + 48))) break;
            o->vx = x > ox ? -v : v; o->timer = 1;
        } else if (o->timer == 1) {
            o->x += o->vx;
            if (o->vx > 0 ? px(o->x) - CAPM_X0 <= ox : px(o->x) - CAPM_X0 >= ox) break;
            o->x = (CAPM_X0 + ox) * 256; o->vx = 0; o->timer = 2;
        } else {
            o->y -= v;
            if (px(o->y) > oy + 15) break;
            child(o, px(o->x), px(o->y), 0, CAPB_BOOM);
            o->y = (oy + 5) * 256; o->timer = 0; o->phase = CAPB_SWEEP; o->hidden = 1; harmless(o);
        }
        break; }
    case CAPB_SWEEP: {                                     /* $801137BC; aux: ways left << 1 | which columns */
        static const uint8_t k_col[2][5] = {{56, 104, 152, 200, 0}, {80, 128, 176, 0, 0}};   /* $8030CB80 */
        const int v = hard ? 0x500 : 0x480;
        if (o->timer < 11) {
            o->hidden = 1; harmless(o);
            if (++o->timer < 11) break;
            const int r = chance(o) >> 3;
            o->aux = (hard ? 2 + r % 3 : 1 + r % 3) << 1 | m[CAPM_SHOOTS];
            o->vx = ox > 128 ? -v : v;
            SFX10(SE10_EM_CAPSULE_LARGE, SE9_SHOT, 0x23);
            MTRACE("sweeps %d times\n", o->aux >> 1);
            break;
        }
        o->x += o->vx;
        const int now = px(o->x) - CAPM_X0;
        for (const uint8_t *q = k_col[o->aux & 1]; *q; ++q)
            if (o->vx > 0 ? x <= *q && now > *q : x > *q && now <= *q) { SFX10(SE10_EM_CAPSULE_DROP, SE9_SHOT, 0x23); child(o, px(o->x), y, 0, CAPB_DROP); }
        if (o->vx > 0 ? now <= 241 : now >= 15) break;
        child(o, px(o->x), y, 0, CAPB_DROP);
        o->vx = -o->vx; o->aux = (o->aux ^ 1) - 2; ++m[CAPM_ROUND];
        if (o->aux >> 1) { SFX10(SE10_EM_CAPSULE_LARGE, SE9_SHOT, 0x23); break; }
        m[CAPM_BALLS] = 0; harmless(o); o->fate = 5;
        break; }
    default:                                             /* CAPB_DROP, $80113BEC */
        o->y += hard ? 0x500 : 0x480;
        if (wall(o, px(o->x), px(o->y))) { harmless(o); o->fate = 5; }
    }
}
static void cap_fight10(void)                            /* the manager */
{
    uint8_t *m = sram();
    const int copy = copy10_slot();
    if (copy < 0) return;
    if (m[CAPM_STATE] == 0) {                              /* $80110BF4 */
        if (R(O_PHASE + 8) != CAPS_HIDDEN || R(O_PHASE + copy) != (0x80 | CAPS_HIDDEN)) return;
        m[CAPM_STATE] = 1; m[CAPM_TIME] = 61;
        return;
    }
    if (m[CAPM_STATE] == 1) {
        if (--m[CAPM_TIME]) return;
        const char *e = getenv("MM6_CAP10_MOVE");        /* QA: 0 the volleys, 1 the large ball */
        int what = mm6_tanks_random() >> 5 & 1;          /* $80110C8C, table $8030C970 */
        if (what != m[CAPM_LAST]) m[CAPM_RUN] = 0;
        else if (++m[CAPM_RUN] == 2) { what = !what; m[CAPM_RUN] = 0; }
        if (e) what = atoi(e) & 1;
        m[CAPM_LAST] = m[CAPM_MOVE] = (uint8_t)what;
        m[CAPM_STATE] = 2; m[CAPM_GONE] = 0;
        if (what == CAPV_VOLLEY) {
            m[CAPM_AT] = (uint8_t)((mm6_tanks_random() >> 3) % 9u);
            m[CAPM_AT + 1] = (uint8_t)((m[CAPM_AT] + 1 + (mm6_tanks_random() >> 4) % 8u) % 9u);
            m[CAPM_ROUND] = s_mode >= 2 ? 4 : 3; m[CAPM_BALLS] = 0;
        } else { m[CAPM_AT] = mm6_tanks_random() >> 4 & 3; m[CAPM_ROUND] = 0; m[CAPM_BALLS] = 1; }
        MTRACE("move %d, %s\n", what, m[CAPM_SHOOTS] ? "the copy's" : "the real one's");
        return;
    }
    const int from = m[CAPM_SHOOTS] ? copy : 8, out = (R(O_PHASE + from) & 15) == CAPS_MOVE && (R(O_AUX + from) & 15);
    int balls = 0;                                       /* (as many as there was room for) */
    for (int s = 9; s <= LAST_SLOT; ++s) balls += en_slot_kind(s) == T_CAPSULE10 && R(O_PHASE + s) >= CAPB_SPREAD && R(O_PHASE + s) <= CAPB_SWEEP;
    if (m[CAPM_MOVE] == CAPV_VOLLEY) {
        if (!out || m[CAPM_BALLS] < balls) return;
        m[CAPM_BALLS] = 0;
        if (--m[CAPM_ROUND]) return;
        m[CAPM_MOVE] = CAPV_HOME; m[CAPM_AT] = mm6_tanks_random() >> 4 & 3; m[CAPM_BALLS] = 1;
        return;
    }
    if (m[CAPM_MOVE] == CAPV_HOME ? balls : m[CAPM_BALLS] && (balls || !out)) return;
    m[CAPM_BALLS] = 0;
    if (m[CAPM_MOVE] == CAPV_HOME || !(m[CAPM_ROUND] & 1)) m[CAPM_SHOOTS] ^= 1;
    m[CAPM_STATE] = 0;
}
static void ai_capsule10(Obj *o)
{
    uint8_t *m = sram();
    if (o->phase >= CAPB_SPREAD) {
        o->hidden = 0; o->right = 0;
        if (o->phase == CAPB_BOOM || o->phase == CAPB_BIGBOOM) { harmless(o); o->hidden = 1; en_hold(o, 0); o->fate = o->phase == CAPB_BOOM ? 5 : 3; return; }
        if (o->phase != CAPB_PELLET) { ball10(o); return; }
        shot_box(o, 2, 6, 6); en_hold(o, 21);
        o->x += o->vx; o->y += o->vy;
        if (outside(o, 8)) o->fate = 2;
        return;
    }
    if (o->slot == 8 && b4w_moved_now(o)) return;
    o->hidden = 1; en_hold(o, 0);
    if (o->phase >= 0x80) {
        if (!real10_there()) {
            m[CAPM_PIC + 1] = 0; harmless(o); o->fate = 3;
            SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27);
            return;
        }
        cap_run10(o);
        return;
    }
    if (m[CAPM_ON] != CAPM_MAGIC) {
        harmless(o);
        if (CAM_X != CAPM_X0 || !b5w_player_free() || R(O_XPAGE) != CAPM_PAGE) return;
        for (int i = 0; i < 16; ++i) m[i] = 0;
        m[CAPM_ON] = CAPM_MAGIC; m[CAPM_LAST] = 0xFF;
        SOUND(0x0C);
        o->slot = b4w_to_slot8(o->slot);
        o->x = (CAPM_X0 + 48) * 256; o->y = 144 * 256; o->phase = CAPS_INTRO; o->aux = 0; o->timer = 0; o->vx = o->vy = 0;
        child(o, CAPM_X0 + 208, 144, 0, 0x80 | CAPS_INTRO);
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;                    /* (the bar's byte: $FF empty) */
    if (o->phase < CAPS_BURN) {
        if (o->phase == CAPS_INTRO) b2w_lock_input(1);
        cap_fight10();
        cap_run10(o);
        if (o->phase == CAPS_INTRO || o->hp >= 0) return;
        MTRACE("capsule beaten\n");
        harmless(o); o->phase = CAPS_BURN; o->timer = 120; m[CAPM_HIT] = 0;
        return;
    }
    harmless(o);
    if (o->phase == CAPS_BURN) {                           /* $80112644 */
        if (o->timer) {
            if (--o->timer % 15) return;
            const int r = (int)mm6_tanks_random() >> 4;
            child(o, px(o->x) + (r & 1 ? 12 : -12), px(o->y) + (r & 2 ? 12 : -12), 0, CAPB_BOOM);
            SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27);
            return;
        }
        m[CAPM_PIC] = 0; o->phase = CAPS_FLEE; W(0x0642, 0);
    }
    if (o->aux == 0x7F) return;
    o->hidden = 0; o->right = 0; en_hold(o, 20);
    o->y -= 0x300;
    if (px(o->y) >= 0) return;
    o->hidden = 1; o->aux = 0x7F;
    MTRACE("Wily is away\n");
    mm6_wily10_boss_down(o->stage, 60);
}
#endif

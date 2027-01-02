/* [MM9] What guards Wily's castle; included by mm6_enemies9x.c after mm6_masters9x.h (its pictures are in k_master too).
 * Numbers are MM9's (DOL); conventions as there. */
/* random bits for the bosses' choices (rnd is mostly the frame count: $E1 has 4 values) */
static int chance(const Obj *o) { return (int)((mm6_tanks_random() ^ o->slot * 0x9D3u) & 0x7FFF); }

/* ---- Wily 1: the totems and their spiked balls (master class 3 $8026238C; totem, class $21, $80267AC8; ball, class $2F,
 * $80268A98) ----
 * Four lanes, a totem at the right end of each and a ball before it. Only the ball (or the buster, when the ball is not in
 * its way) hurts a totem, one hit; that takes 2 of the bar's 28. Ten more walk in through the wall, unless the last three
 * that broke were all in one lane: 4 + 10. Mega Man's shots roll a ball 8, 16, 24 or 32 px to the right by their damage, a
 * totem's small shot 8 and large shot 32 to the left. At the left wall, or when its lane gets a new totem, it goes home.
 * Touching it kills. Once a ball has been at the left wall its totem keeps to aimed shots, every 150 frames.
 * Everything that stands still is drawn into the background (pu_draw): as sprites it would be twice what an NES has.
 * Kinds of object (all T_PUSHER): the bar's owner in slot 8; $80 + lane a totem, $A0 + lane a ball, $C0.. shots.
 * Totem: aux = state | PT_RED, timer, vx = its picture. Ball: aux = state, vx = speed, vy = a shot's push to the left. */
enum { PU_INIT, PU_FILL, PU_FIGHT, PU_DEAD, PU_TOTEM = 0x80, PU_BALL = 0xA0, PU_SMALL = 0xC0, PU_LARGE, PU_AIMED, PU_AIMED_FLY };
enum { PT_SLEEP, PT_RISE, PT_OPEN, PT_WALK, PT_SHUT, PT_WAIT, PT_SHOOT, PT_FLASH, PT_FIRE, PT_AIM, PT_RED = 0x80 };
enum { PB_REST, PB_ROLL, PB_HOME, PB_PAUSE };
enum { PM_LAST = 4, PM_RUN, PM_MADE, PM_CLOCK, PM_WALL, PM_BACK, PM_BROKE, PM_GATE, PM_ON };   /* stage RAM; WALL .. BROKE: a bit per lane; GATE: 2 bits, the wall's open cells */
enum { PU_X = 224, PU_BALL_X = 128, PU_PICS = 21, PU_PW = 32, PU_PH = 33 };
static int pu_floor(int lane) { return 64 + 48 * lane; }
static int pu_find(int phase) { for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == T_PUSHER && R(O_PHASE + s) == phase) return s; return -1; }
static int pu_hit(uint8_t v) { return v && v != 0x20 && v != 0x30 && v != 0x40; }
static int pu_phase(void) { return en_slot_kind(8) == T_PUSHER && R(O_PHASE + 8) < 0x80 ? R(O_PHASE + 8) : -1; }

/* the pictures for the background: 0-19 the totem's (colours 1 blue, 2 red, 3 cream), 20 the ball (1 the bricks' red, 2 teal,
 * 3 white); black and the ball's dark blue are 0. Columns from x - 16, rows from y - 31 */
static const uint8_t *pu_pic(int i)
{
    static uint8_t p[PU_PICS][PU_PH * PU_PW], c[EB_H][EB_W], done;
    static const uint8_t totem[16] = {0, 0, 0, 0, 0, 0, 3, 3, 0, 2, 3, 1, 0, 0, 3, 0}, ball[16] = {0, 0, 0, 0, 0, 0, 3, 3, 0, 1, 3, 2, 0, 0, 3, 2};
    for (unsigned n = 0; !done && n < PU_PICS; ++n) {
        if (!layout_canvas(0x35, n, c)) return NULL;
        for (int y = 0; y < PU_PH; ++y)
            for (int x = 0; x < PU_PW; ++x) {
                int v = c[EB_Y - 31 + y][EB_X - 16 + x];
                p[n][y * PU_PW + x] = (uint8_t)(!v ? 0 : 4 | (n == 20 ? ball : totem)[v]);   /* 4: its own black, 0: what is behind */
            }
    }
    done = 1;
    return p[i];
}
/* the lanes from x 16 to the wall, every frame (as ele_body: nothing to remember) */
static void pu_draw(const Obj *o)
{
    const int s = mm6x_mm9_stage(o->stage), page = px(o->x) >> 8;
    const uint8_t *bg = mm6x9_chr(s), *pal = mm6x9_page_palette(s, page), gate = sram()[PM_GATE];
    static uint8_t t[256][16];
    uint8_t rows[2][3];
    int row[2] = {-1, -1}, used = 0, free = 0;
    uint8_t own[256] = {1}, id[256];                     /* the camera stays here: every tile the room itself does not use */
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!chr || len < 0x2000) return;
    for (int r = 3; r > 0; --r) if (mm6x9_row_free(s, page, r)) { if (row[0] < 0) row[0] = r; else if (row[1] < 0) row[1] = r; }
    if (row[1] < 0) return;
    {
        uint32_t n;
        const uint8_t *f = part(F_FNT, 0x35, &n);
        uint32_t at = f ? 20 + be16(f + 4) * 8u : 0;
        if (!f || at + 32 > n) return;
        static const uint8_t from[2][3] = {{11, 9, 7}, {0, 15, 10}};
        for (int k = 0; k < 2; ++k) for (int i = 0; i < 3; ++i) rows[k][i] = mm6_select_mm9_color(be16(f + at + 2 * from[k][i]));
        rows[1][0] = pal[4 * 2 + 2];                     /* the lighter of the bricks' reds */
        for (int k = 0; k < 2; ++k) put_colours(0x0361 + 4 * row[k], rows[k]);
    }
    for (int c = 0; c < 256; ++c) {
        uint8_t w[4], p;
        if (mm6x9_cell(s, page, c & 15, c >> 4, w, &p) >= 0) for (int q = 0; q < 4; ++q) own[w[q]] = 1;
        if (mm6x9_alt(s, page, c & 15, c >> 4, w, &p)) for (int q = 0; q < 4; ++q) own[w[q]] = 1;
    }
    for (int i = 255; i > 0; --i) if (!own[i]) id[free++] = (uint8_t)i;
    for (int lane = 0; lane < 4; ++lane) {
        const int y0 = pu_floor(lane) - 32, a = pu_find(PU_TOTEM | lane), b = pu_find(PU_BALL | lane);
        const int at = a < 0 ? 0 : R(O_AUX + a) & 15, bx = b >= 0 && R(O_AUX + b) == PB_REST ? px(en_get_x(b)) : -1;
        const uint8_t *pic[2] = {a >= 0 && (at < PT_OPEN || at > PT_WALK) ? pu_pic(R(O_VXSUB + a) % 20) : NULL, bx >= 0 && R(O_PHASE + 8) != PU_DEAD ? pu_pic(20) : NULL};
        const int x0[2] = {page * 256 + PU_X - 16, bx - 16}, up[2] = {0, 1};          /* (the ball a row higher: it fits then) */
        for (int cx = 1; cx < 16; ++cx)
            for (int r = 0; r < 2; ++r) {
                const int X0 = page * 256 + cx * 16, Y0 = r * 16;
                uint8_t tile[4], p;
                int who = -1, open = cx == 15 && (gate >> 2 * lane & 3) >= (r ? 1 : 2);
                if (mm6x9_cell(s, page, cx, (y0 >> 4) + r, tile, &p) < 0) continue;
                if (open) mm6x9_alt(s, page, cx, (y0 >> 4) + r, tile, &p);
                for (int k = 0; k < 2 && cx < 15; ++k) if (who < 0 && pic[k] && x0[k] < X0 + 16 && x0[k] + PU_PW > X0) who = k;
                for (int q = 0; who >= 0 && q < 4; ++q) {
                    uint8_t n[16] = {0}, any = 0;
                    for (int yy = 0; yy < 8; ++yy)
                        for (int xx = 0; xx < 8; ++xx) {
                            const int X = X0 + (q & 1) * 8 + xx - x0[who], Y = Y0 + (q >> 1) * 8 + yy + up[who];
                            int v = X >= 0 && X < PU_PW && Y >= 0 && Y < PU_PH ? pic[who][Y * PU_PW + X] : 0;
                            if (!v && who == 1) {        /* behind the ball: the bricks */
                                const uint8_t *g = bg + tile[q] * 16;
                                int c = (g[yy] >> (7 - xx) & 1) | (g[yy + 8] >> (7 - xx) & 1) << 1;
                                v = c ? near_body(pal[p * 4 + c], rows[1]) : 0;
                            }
                            v &= 3; any |= (uint8_t)v;
                            n[yy] |= (uint8_t)((v & 1) << (7 - xx)); n[yy + 8] |= (uint8_t)((v >> 1) << (7 - xx));
                        }
                    int j = 0;
                    if (!any) { tile[q] = 0; continue; }
                    while (j < used && memcmp(t[j], n, 16)) ++j;
                    if (j >= free) { tile[q] = 0; continue; }
                    if (j == used) memcpy(t[used++], n, 16);
                    tile[q] = id[j];
                }
                en_put_cell(X0, y0 + Y0, tile, who >= 0 ? row[who] : p);
            }
    }
    for (int j = 0; j < used; ++j) {
        unsigned at = id[j] * 16u;
        if (memcmp(chr + at, t[j], 16)) for (unsigned k = 0; k < 16; ++k) cyc_mod_chr_poke((uint16_t)(at + k), t[j][k]);
    }
}

static void pu_totem(Obj *o)
{
    static const uint8_t rise[7][2] = {{4, 6}, {5, 5}, {6, 5}, {7, 9}, {0, 6}, {7, 6}, {0, 3}}, flash[4][2] = {{12, 4}, {16, 3}, {17, 4}, {16, 3}};
    uint8_t *m = sram();
    const int lane = o->phase & 3, bit = 1 << lane, red = o->aux & PT_RED, page = px(en_get_x(8)) & ~255, fight = pu_phase() == PU_FIGHT;
    int st = o->aux & 15, t = ++o->timer, pic = red ? 12 : 0, b = pu_find(PU_BALL | lane);
    const uint8_t v = R(O_INBOX + o->slot);
    W(O_INBOX + o->slot, 0);
    if (pu_phase() < PU_FILL) { o->fate = 2; return; }
    o->hp = 1; o->right = 0;
    #define PT_GO(n) do { st = (n); t = 0; } while (0)
    switch (st) {
    case PT_SLEEP:
        pic = 1 + (t - 1) / 4 % 3;
        if (t >= 10 * lane + 12) PT_GO(PT_RISE);         /* (at least once round) */
        break;
    case PT_RISE: {
        int i = 0, at = t - 1;
        while (i < 6 && at >= rise[i][1]) at -= rise[i++][1];
        pic = rise[i][0];
        if (t > 121) { o->timer = t = 121; if (fight) PT_GO(PT_WAIT); }
        break; }
    case PT_OPEN:                                        /* the wall opens, the lower cell first; the totem stands behind it */
        m[PM_GATE] = (uint8_t)((m[PM_GATE] & ~(3 << 2 * lane)) | (t < 6 ? 1 : 2) << 2 * lane);
        if (t >= 10) PT_GO(PT_WALK);
        break;
    case PT_WALK:
        pic = (red ? 15 : 10) - (t - 1) / 4 % 3;
        if (t > 4 && (o->x -= 0x200) <= (page + PU_X) * 256) { o->x = (page + PU_X) * 256; PT_GO(PT_SHUT); }
        break;
    case PT_SHUT:
        if (t == 5) m[PM_GATE] = (uint8_t)((m[PM_GATE] & ~(3 << 2 * lane)) | 1 << 2 * lane);
        if (t == 10) { m[PM_GATE] &= (uint8_t)~(3 << 2 * lane); PT_GO(PT_WAIT); }
        break;
    case PT_WAIT:                                        /* vy: the frames it waits */
        if (t == 1) { static const uint8_t k[3] = {60, 90, 120}; o->vy = red ? 60 + chance(o) % 60 : k[chance(o) % 3]; }
        if (m[PM_WALL] & bit) { PT_GO(PT_AIM); break; }
        if (t > o->vy + 1) PT_GO(red ? PT_FLASH : PT_SHOOT);
        break;
    case PT_SHOOT:                                       /* (a shot waits for a free slot; aux, timer: none is left out) */
        if ((t - 1) % 41 == 0 && t < 84 && child(o, px(o->x) - 8, feet(o) - 7, 0, PU_SMALL) < 0) { --t; break; }
        pic = (t - 1) % 41 < 6 ? 11 : 0;
        if (t >= 89) PT_GO(PT_WAIT);
        break;
    case PT_FLASH: {
        int i = 0, at = (t - 1) % 14;
        while (at >= flash[i][1]) at -= flash[i++][1];
        pic = flash[i][0];
        if (t >= 61) PT_GO(PT_FIRE);
        break; }
    case PT_FIRE:
        if (t == 1) { if (child(o, px(o->x) - 8, feet(o) - 10, 0, PU_LARGE) < 0) { --t; break; } SFX9(0x3D, 0x27); }
        pic = t <= 6 ? 18 : 19;
        if (t >= 8) PT_GO(PT_WAIT);
        break;
    default:                                             /* PT_AIM; vy: frames left of the open mouth */
        if (t == 1) o->vy = 0;
        if (t > 92) t = 92;
        if (o->vy) { --o->vy; pic = red ? 19 : 11; }
        if (t == 92 && m[PM_CLOCK] == 30 * lane && child(o, px(o->x) - 8, feet(o) - 10, 0, PU_AIMED) >= 0) { o->vy = 5; SFX9(0x3D, 0x27); }
    }
    #undef PT_GO
    o->aux = st | red; o->timer = t; o->vx = pic;
    o->hidden = st != PT_WALK;
    if (st == PT_OPEN) { harmless(o); en_hold(o, pic); return; }
    box(o, v >> 4 == 1 ? 1 : 6, 4, 25, 28);
    o->cls = 0x14;
    en_hold(o, pic);
    if (fight && ((b >= 0 && abs(en_get_x(b) - o->x) < 25 * 256) || (pu_hit(v) && (v >> 4 == 1 || v == 0x14)))) {
        MTRACE("totem %d breaks (%s)\n", lane, pu_hit(v) ? "shot" : "ball");
        m[PM_BROKE] |= (uint8_t)bit; m[PM_GATE] &= (uint8_t)~(3 << 2 * lane);
        SFX9(SE9_EXPLOSION, 0x27); o->hidden = 0; o->fate = 5;
    } else if (pu_hit(v)) SFX9(SE9_REFLECT, 0x27);
}

static void pu_ball(Obj *o)
{
    uint8_t *m = sram();
    const int lane = o->phase & 3, bit = 1 << lane, page = px(o->x) & ~255, main = pu_phase();
    const uint8_t v = R(O_INBOX + o->slot);
    int t = ++o->timer;
    W(O_INBOX + o->slot, 0);
    if (main < PU_FILL) { o->fate = 2; return; }
    o->right = 0; o->hidden = o->aux == PB_REST; en_hold(o, 20);
    if (main == PU_DEAD) {                               /* they blow up one after the other */
        o->cls = 0; o->hidden = 0;
        if (o->aux != PB_PAUSE) { o->aux = PB_PAUSE; o->timer = t = 0; }
        if (t > 16 * lane) { SFX9(SE9_EXPLOSION, 0x27); o->fate = 5; }
        return;
    }
    box(o, 1, 0, 25, 28);
    switch (o->aux) {
    case PB_REST: {
        int n = 0;
        if (m[PM_BACK] & bit) { o->aux = PB_HOME; o->timer = 0; break; }
        if (pu_hit(v) && main == PU_FIGHT) { n = v & 15; n = n < 1 ? 1 : n > 4 ? 4 : n; }
        else if (o->vy) n = -o->vy;
        o->vy = 0;
        if (!n) break;
        static const int16_t speed[5] = {0, 0x200, 0x2D4, 0x374, 0x400};
        o->vx = n > 0 ? speed[n] : -speed[-n]; o->aux = PB_ROLL; o->timer = 0;
        MTRACE("ball %d rolls %d from %d\n", lane, n, px(o->x) & 255);
        break; }
    case PB_ROLL: {
        const int d = o->vx > 0 ? 1 : -1;
        int stop = 0;
        o->vy = 0;
        o->x += o->vx - d * 0x20; o->vx -= d * 0x40;
        if (o->vx * d <= 0) stop = 1;
        if (wall(o, px(o->x) + 24, feet(o) - 14)) { o->x = (((px(o->x) + 24) & ~15) - 24) * 256; stop = 1; }
        if (px(o->x) <= page + 40) { o->x = (page + 40) * 256; m[PM_WALL] |= (uint8_t)bit; stop = 1; }   /* (the shutter he came in by, open here, too) */
        if (stop) { o->x = ((px(o->x) + 4) & ~7) * 256; o->vx = 0; o->aux = PB_REST; }   /* (a multiple of 8 but for the roots' rounding) */
        if ((m[PM_WALL] | m[PM_BACK]) & bit) { o->aux = PB_HOME; o->timer = 0; }
        break; }
    case PB_HOME:
        o->vy = 0;
        if (t == 1) o->vx = ((page + PU_BALL_X) * 256 - o->x) / 80;
        o->x += o->vx;
        if (t >= 81) { o->x = (page + PU_BALL_X) * 256; o->vx = 0; o->aux = PB_PAUSE; o->timer = 0; }
        break;
    default:
        o->vy = 0;
        if (t >= 31) { m[PM_WALL] &= (uint8_t)~bit; m[PM_BACK] &= (uint8_t)~bit; o->aux = PB_REST; }
    }
    int x, y;                                            /* MM9: attack box 40 x 28, 8 px to the right, power $FE */
    MM6_EACH_PLAYER if (en_player_pos(&x, &y), pl_alive() && main == PU_FIGHT && abs(x - px(o->x) - 8) < 20 + 8 && abs(y - px(o->y)) < 14 + HEAD) W(O_HP, 0x80);
}

static void pu_shot(Obj *o)
{
    const int large = o->phase == PU_LARGE, small = o->phase == PU_SMALL;
    if (pu_phase() != PU_FIGHT) { o->fate = 2; return; }
    if (o->phase == PU_AIMED) {
        int dx, dy;
        aim_at(o, px(o->x), px(o->y), player_x(), player_feet() - 11, 0x400);
        dx = abs(o->vx); dy = abs(o->vy);
        o->aux = dy * 2 < dx ? 23 : dy < dx * 2 ? 25 : 27; o->phase = PU_AIMED_FLY; o->right = o->vx > 0;
    } else if (!o->vx) o->vx = small ? -0x200 : -0x300;
    const int t = o->timer;
    o->timer = (t + 1) % 6;
    en_hold(o, small ? 21 : large ? 21 + t / 3 : o->aux + t / 3);
    W(O_INBOX + o->slot, 0);
    box(o, small ? 0xD : 6, small ? 2 : large ? 4 : 3, small ? 6 : 10, small ? 6 : 10);
    en_move_free(o);
    if (outside(o, 8)) { o->fate = 2; return; }
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) {      /* a ball stops it, and rolls off unless it is rolling */
        if (en_slot_kind(s) != T_PUSHER || (R(O_PHASE + s) & 0xFC) != PU_BALL) continue;
        if (abs(px(en_get_x(s)) - px(o->x)) >= 12 + 5 || abs(px(en_get_y(s)) - px(o->y)) >= 14 + 5) continue;
        if (R(O_AUX + s) == PB_REST && (small || large)) { W(O_VY + s, 0); W(O_VYSUB + s, small ? 1 : 4); }
        o->fate = 2;
        return;
    }
}

static int pu_make(Obj *o, int phase, int x, int lane, int aux)
{
    int s = child(o, x, pu_floor(lane) + cy_of(o), 0, phase | lane);
    if (s >= 0) W(O_AUX + s, aux);
    return s;
}
static void ai_pusher(Obj *o)
{
    if (o->phase >= PU_SMALL) { pu_shot(o); return; }
    if (o->phase >= PU_BALL) { pu_ball(o); return; }
    if (o->phase >= PU_TOTEM) { pu_totem(o); return; }
    static const uint8_t k_red[10] = {1, 0, 0, 1, 1, 0, 0, 1, 0, 1};
    uint8_t *m = sram();
    const int page = px(o->x) & ~255;
    harmless(o); o->hidden = 1; en_hold(o, 20);
    if (b4w_moved_now(o)) return;
    if (o->phase == PU_INIT) {
        if (CAM_X != page || !b5w_player_free() || R(O_XPAGE) != page >> 8) return;
        for (int i = PM_LAST; i < PM_ON; ++i) m[i] = 0;
        m[PM_LAST] = 0xFF;
        for (int i = 0; i < 4; ++i) { pu_make(o, PU_TOTEM, page + PU_X, i, PT_SLEEP); pu_make(o, PU_BALL, page + PU_BALL_X, i, PB_REST); }
        o->phase = PU_FILL; o->timer = 0; o->aux = 0;
        b4w_start_bar(o);
        SOUND(0x0C);                                     /* (MM9's boss song) */
        o->slot = b4w_to_slot8(o->slot);
        MTRACE("the totems\n");
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;                    /* (the bar's byte: $FF empty) */
    pu_draw(o);
    switch (o->phase) {
    case PU_FILL:
        b2w_lock_input(1);
        if (o->timer == 8 && mm6_music9_ready() && mm6_music9_song() != M9_BOSS) SOUND(0x0C);   /* (another sound took the request) */
        if (o->timer++ % 4 == 0 && o->hp < 0x1B) { ++o->hp; SFX9(6, 0x31); }
        if (o->hp < 0x1B || o->timer < 116) break;
        b2w_lock_input(0); o->phase = PU_FIGHT; o->timer = 0;
        MTRACE("bar full\n");
        break;
    case PU_FIGHT:
        m[PM_CLOCK] = (uint8_t)((m[PM_CLOCK] + 1) % 150);
        for (int i = 0; i < 4; ++i) {
            if (!(m[PM_BROKE] >> i & 1)) continue;
            m[PM_BROKE] &= (uint8_t)~(1 << i);
            o->hp -= mm6_cheats_dmg(2);
            m[PM_RUN] = (uint8_t)(m[PM_LAST] == i ? m[PM_RUN] + 1 : 0); m[PM_LAST] = (uint8_t)i;
            MTRACE("hp %d, lane %d, %d running\n", o->hp + 1, i, m[PM_RUN]);
        }
        if (o->hp < 0) { o->hp = -1; o->phase = PU_DEAD; o->timer = 0; m[PM_GATE] = 0; break; }
        for (int i = 0; i < 4 && m[PM_RUN] < 2 && m[PM_MADE] < 10; ++i) {
            if (pu_find(PU_TOTEM | i) >= 0) continue;
            if (pu_make(o, PU_TOTEM, page + 256 + 16, i, PT_OPEN | (k_red[m[PM_MADE]] ? PT_RED : 0)) < 0) break;
            ++m[PM_MADE]; m[PM_BACK] |= (uint8_t)(1 << i);
        }
        break;
    default:                                             /* PU_DEAD */
        if (++o->timer < 61 + 48) break;
        W(0x0642, 0); o->fate = 2;
        mm6_wily9_boss_down(o->stage, 1);
    }
}

/* ---- Wily 2: the shark (master class 0, $80261E48; its parts, class $1E, $80267580) ----
 * Three rooms, three parts of it, each with its own full bar: the tail (page 25), the body (24), the head (23). A part swims up
 * and down; what it is hurt in is its torpedo launcher (28), its two hatches (14 each), its cannon (28). Beaten it goes
 * to where the next part joins on, and stays. The tail fades in, the others are there when their room comes into view.
 * All of it is drawn into the background (shark_tick); sprites are only what it lets go: torpedoes ($180, one eighth turn
 * towards Mega Man every 17 frames, gone after 240), small sharks (fall, bounce once, race along the floor), shots ($480).
 * Kinds of object (all T_SHARK): the bar's owner in slot 8, who is also where the shark touches Mega Man; $80.. its parts and what they make. */
enum { SHK_INIT, SHK_SHOW, SHK_FILL, SHK_FIGHT, SHK_DOWN, SHK_END,
       SHK_LAUNCHER = 0x80, SHK_HATCH = 0x82, SHK_CANNON = 0x84, SHK_TORPEDO = 0x90, SHK_FISH, SHK_SHELL, SHK_BOOM, SHK_BIGBOOM };
enum { SM_ON, SM_PART, SM_STATE, SM_Y, SM_YF, SM_LIT, SM_A, SM_B, SM_GO, SM_HP, SM_HP2, SM_LAST, SM_RUN, SM_HIT, SM_EYE };   /* stage RAM */
enum { SM_MAGIC = 0x5A, SS_WAITS = 0, SS_FIGHTS, SS_BEATEN, SHK_FULL = 4 };   /* SM_STATE; SM_LIT: 4 its own colours */
static const uint8_t k_sk_home[4] = {0, 104, 104, 84}, k_sk_left[4] = {0, 104, 84, 84};   /* MM9's y at the start, when beaten */
static int sk_phase(void) { return en_slot_kind(8) == T_SHARK && R(O_PHASE + 8) < 0x80 ? R(O_PHASE + 8) : -1; }
static int sk_count(int phase) { int n = 0; for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) n += en_slot_kind(s) == T_SHARK && R(O_PHASE + s) == phase; return n; }

/* colours of the shark: 1 black, 2 cyan, 3 white, 4 gold, 5 red, 6 grey; a 16 x 16 cell gets one of three rows of three */
enum { K1 = 1, KC, KW, KG, KR, KS };
static const uint8_t k_sk_row[3][3] = {{KC, KW, KS}, {KW, KG, KR}, {KC, KW, KG}};
static const uint8_t k_sk_fit[3][7] = {{0, 0, 1, 2, 3, 3, 3}, {0, 0, 1, 1, 2, 3, 0}, {0, 0, 1, 2, 3, 3, 0}};   /* a colour's place there, or the nearest one's */
static void sk_put(uint8_t *scr, unsigned set, unsigned frame, int x, int y, int white)
{
    static const uint8_t part9[16] = {0, K1, KC, KC, K1, K1, KW, KG, K1, K1, KW, KR, K1, KW, KC, KS}, body9[16] = {0, K1, K1, K1, K1, KW, KG, KR, K1, KW, KC, KS, K1, KC, KR, KS};
    static uint8_t c[240 * 256];
    memset(c, 0, sizeof c);
    if (!layout_put(set, frame, c, 256, 240, x, y)) return;
    for (int i = 0; i < 240 * 256; ++i) if (c[i]) scr[i] = white ? KW : (set == 0x2E ? body9 : part9)[c[i]];
}
static void sk_scene(uint8_t *scr, int p)
{
    const uint8_t *m = sram();
    const int now = p == m[SM_PART], y = (now ? m[SM_Y] : k_sk_left[p]) + 16, hit = now && m[SM_HIT] & 2 ? 1 + (m[SM_HIT] >> 4) : 0;
    const int a = now ? m[SM_A] : p == 1 ? 36 : 25, b = now ? m[SM_B] : p == 1 ? 39 : 25;
    memset(scr, 0, 240 * 256);
    sk_put(scr, 0x2E, (unsigned)p - 1, 128, y, 0);
    if (now && m[SM_STATE] != SS_BEATEN && m[SM_LIT] == SHK_FULL && p < 3 && sk_phase() < SHK_DOWN) sk_put(scr, 0x2D, (p == 1 ? 26u : 28u) + (R(0xF3) >> 2 & 1), 128, y, 0);
    if (p == 1) { sk_put(scr, 0x2D, a, 20, y + 16, hit); sk_put(scr, 0x2D, b, 20, y + 16, 0); }
    else if (p == 2) { sk_put(scr, 0x2D, a, 32, y + 64, hit == 1); sk_put(scr, 0x2D, b, 224, y + 64, hit == 2); }
    else {
        sk_put(scr, 0x2D, a, 160, y + 40, hit);
        sk_put(scr, 0x2D, m[SM_EYE] >= 10 || m[SM_EYE] == 0 ? 44 : m[SM_EYE] > 3 ? 46 : 45, 128, y - 40, 0);
        if (m[SM_EYE] == 0xFF) sk_put(scr, 0x2D, 46, 128, y - 40, 0);
    }
}
/* Background pictures made anew every frame: their tiles go to the ids the pages in view do not use themselves */
static struct { uint8_t t[256][16], id[256]; int used, free, lost, near_; } s_bt;   /* near_: so many different pixels do not count */
static int bt_begin(int s, int cam)
{
    uint8_t own[256] = {1};
    size_t len = 0;
    s_bt.used = s_bt.free = s_bt.lost = s_bt.near_ = 0;
    if (!cyc_chr_ram(&len) || len < 0x2000 || mm6_crossover_menu()) return 0;   /* (the pause menu has the screen and its tiles: the machine stood on it in pieces) */
    for (int page = cam >> 8; page <= (cam + 255) >> 8; ++page)
        for (int c = 0; c < 240; ++c) {
            uint8_t w[4], p;
            if (mm6x9_cell(s, page, c & 15, c >> 4, w, &p) >= 0) for (int q = 0; q < 4; ++q) own[w[q]] = 1;
        }
    for (int i = 255; i > 0; --i) if (!own[i]) s_bt.id[s_bt.free++] = (uint8_t)i;
    return 1;
}
/* the four tiles of a 16 x 16 cell (values 0-3, scr's width is 256) */
static void bt_cell(const uint8_t v[256], uint8_t tile[4])
{
    for (int q = 0; q < 4; ++q) {
        uint8_t g[16] = {0}, any = 0;
        for (int y = 0; y < 8; ++y)
            for (int x = 0; x < 8; ++x) {
                const int c = v[((q >> 1) * 8 + y) * 16 + (q & 1) * 8 + x];
                g[y] |= (uint8_t)((c & 1) << (7 - x)); g[y + 8] |= (uint8_t)((c >> 1) << (7 - x)); any |= (uint8_t)c;
            }
        int j = 0;
        tile[q] = 0;
        if (!any) continue;
        while (j < s_bt.used && memcmp(s_bt.t[j], g, 16)) ++j;
        if (j >= s_bt.free || (s_bt.near_ && j == s_bt.used)) {   /* none left: the most like it */
            const int full = j >= s_bt.free;
            int least = 1 << 30;
            for (int i = 0; i < s_bt.used; ++i) {
                int n = 0;
                for (int y = 0; y < 8; ++y)      /* (a dot on the black, or a hole, counts three) */
                    n += __builtin_popcount((unsigned)((s_bt.t[i][y] ^ g[y]) | (s_bt.t[i][y + 8] ^ g[y + 8]))) +
                         2 * __builtin_popcount((unsigned)((s_bt.t[i][y] | s_bt.t[i][y + 8]) ^ (g[y] | g[y + 8])));
                if (n < least) { least = n; j = i; }
            }
            if (full || least <= s_bt.near_) {
                if (least < 1 << 30) tile[q] = s_bt.id[j];
                s_bt.lost += full;
                continue;
            }
            j = s_bt.used;
        }
        if (j == s_bt.used) memcpy(s_bt.t[s_bt.used++], g, 16);
        tile[q] = s_bt.id[j];
    }
}
static void bt_end(const char *what)
{
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    for (int j = 0; j < s_bt.used; ++j) {
        unsigned to = s_bt.id[j] * 16u;
        if (memcmp(chr + to, s_bt.t[j], 16)) for (unsigned k = 0; k < 16; ++k) cyc_mod_chr_poke((uint16_t)(to + k), s_bt.t[j][k]);
    }
    static int most; if (getenv("MM6X_DEBUG") && s_bt.used + s_bt.lost > most) { most = s_bt.used + s_bt.lost; fprintf(stderr, "[enemies9x] %s: %d tiles of %d\n", what, most, s_bt.free); }
}
/* BG colour row `row` from three colours of a sprite set */
static void set_bg_row(unsigned set, int row, const uint8_t from[3], int dim)
{
    uint32_t n;
    const uint8_t *f = part(F_FNT, set, &n);
    const uint32_t at = f && n >= 20 ? 20 + be16(f + 4) * 8u : 0;
    uint8_t c[3];
    if (!at || at + 32 > n) return;
    for (int i = 0; i < 3; ++i) { const int v = mm6_select_mm9_color(be16(f + at + 2 * from[i])); c[i] = (uint8_t)(v < dim || v == 0x0F ? 0x0F : v - dim); }
    put_colours(0x0361 + 4 * row, c);
}
/* the parts in view, every frame (as ele_body: nothing to remember) */
static void sk_draw(int s)
{
    static uint8_t scr[240 * 256];
    static const uint8_t row[3] = {0, 2, 3};             /* the floor's colours are in row 1 */
    static const uint8_t from[3][3] = {{10, 5, 11}, {5, 6, 7}, {10, 5, 6}};   /* k_sk_row's colours in the set */
    const uint8_t *m = sram();
    const int cam = CAM_X;
    if (!bt_begin(s, cam)) return;
    for (int r = 0; r < 3; ++r) set_bg_row(0x2E, row[r], from[r], 0x10 * (SHK_FULL - m[SM_LIT]));
    for (int p = 1; p <= m[SM_PART] && p <= 3; ++p) {
        const int page = 26 - p;
        if (abs(cam - page * 256) >= 256) continue;
        sk_scene(scr, p);
        for (int c = 0; c < 14 * 16; ++c) {              /* (the last row is the floor) */
            const int x0 = (c & 15) * 16, y0 = (c >> 4) * 16;
            uint8_t tile[4], bg, v[256];
            int cnt[7] = {0}, best = 0, least = 1 << 30;
            if (mm6x9_cell(s, page, c & 15, c >> 4, tile, &bg) < 0) continue;
            for (int i = 0; i < 256; ++i) ++cnt[scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]];
            if (cnt[0] == 256) { en_put_cell(page * 256 + x0, y0, tile, bg); continue; }
            for (int r = 0; r < 3; ++r) {
                int lost = 0;
                for (int q = KC; q <= KS; ++q) if (k_sk_row[r][0] != q && k_sk_row[r][1] != q && k_sk_row[r][2] != q) lost += cnt[q];
                if (lost < least) { least = lost; best = r; }
            }
            for (int i = 0; i < 256; ++i) v[i] = k_sk_fit[best][scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]];
            bt_cell(v, tile);
            en_put_cell(page * 256 + x0, y0, tile, row[best]);
        }
    }
    bt_end("shark");
}
static int shark_on(void) { return sram()[SM_ON] == SM_MAGIC && CAM_X >= 22 * 256; }
/* once a frame in Wily 2: the shark's picture, the camera and how far Mega Man can go */
static void shark_tick(int s)
{
    uint8_t *m = sram();
    const int cam = CAM_X;
    if (cam >= 26 * 256 && cam < 28 * 256 && !R(0x71)) W(0x71, 3);   /* (he starts again in the corridor, out of reach of the scroll objects that would set it) */
    if (m[SM_ON] != SM_MAGIC) return;
    if (cam >> 8 == 9) return;                           /* the flower's room: SM_ON is its clock hand's count (PR_LO) there, which came by SM_MAGIC and went back to 0, so the hand never got round (issue 130) */
    if (cam >= 26 * 256 || cam < 22 * 256) { m[SM_ON] = m[IK_ON] = 0; return; }   /* he starts again in the corridor (IK_ON: the ink's byte again) */
    if (cyc_mod_isolated() || R(0x51) || R(0x0698) || (R(O_TYPE + 0x16) != 0x80 && R(O_TYPE) != 3 && R(O_TYPE) != 4)) return;
    if (m[SM_STATE] == SS_BEATEN && m[SM_PART] < 3 && cam < (26 - m[SM_PART]) * 256) {   /* the next part comes into view */
        const int p = ++m[SM_PART];
        m[SM_STATE] = SS_WAITS; m[SM_Y] = k_sk_home[p]; m[SM_YF] = 0; m[SM_A] = p == 2 ? 22 : 40; m[SM_B] = 22; m[SM_HIT] = m[SM_EYE] = 0;
    }
    const int page = 26 - m[SM_PART], fights = m[SM_STATE] == SS_FIGHTS;
    const int lo = fights ? page * 256 + 16 : 0, hi = fights ? page * 256 + 240 : 25 * 256 + 240;
    W(0x71, fights ? 0 : cam >= 25 * 256 ? 2 : 3);       /* bits 0 / 1: the camera may go right / left */
    if (fights && cam != page * 256) { const int to = cam + (cam > page * 256 ? -1 : 1); W(0x56, to & 255); W(0x57, to >> 8); }
    MM6_EACH_PLAYER {
        const int x = px(en_get_x(0)), to = x < lo ? lo : hi;
        if (pl_alive() && (x < lo || x > hi)) { W(O_XPAGE, to >> 8); W(O_X, to & 255); W(O_XSUB, 0); }
    }
    if (m[SM_HIT] & 15) --m[SM_HIT];
    if (m[SM_EYE] && m[SM_EYE] != 0xFF) --m[SM_EYE];
    sk_draw(s);
}

/* what the part is hurt in: 1 killed. i: its number */
static int sk_hit(Obj *o, int i)
{
    uint8_t *m = sram();
    o->hp = m[SM_HP + i];                                /* (a child starts with its kind's) */
    const int r = en_take_hits(o);
    o->flash = 0; o->fate = 0;
    if (r) { m[SM_HIT] = (uint8_t)(i << 4 | 4); if (m[SM_PART] == 3) m[SM_EYE] = 10; }   /* (it turns white: the background cannot blink) */
    m[SM_HP + i] = (uint8_t)(r == 2 || o->hp < 0 ? 0 : o->hp);
    if (r != 2) return 0;
    o->hp = 1; o->aux = 0xFF; o->timer = 0;
    return 1;
}
static void sk_at(Obj *o, int x, int y) { o->x = ((26 - sram()[SM_PART]) * 256 + x) * 256; o->y = (sram()[SM_Y] + 16 + y) * 256; }
static void sk_boom(Obj *o, int x, int y, int big) { child(o, x, y, 0, big ? SHK_BIGBOOM : SHK_BOOM); }
/* broken: three blasts, 16 frames apart */
static void sk_broken(Obj *o, int low)
{
    static const int8_t k_x[3] = {0, -8, 8};
    const int8_t k_y[3] = {0, 8, (int8_t)low};
    harmless(o);
    if (o->timer < 48 && o->timer % 16 == 0) sk_boom(o, px(o->x) + k_x[o->timer / 16], px(o->y) + k_y[o->timer / 16], 0);
    if (o->timer < 48) ++o->timer;
}
static void sk_launcher(Obj *o)                          /* aux: 0 wait, 1 until no torpedo is left, 2 open, 3 shut */
{
    uint8_t *m = sram();
    const int fight = sk_phase() == SHK_FIGHT;
    sk_at(o, 20, 16);
    if (o->aux == 0xFF) { m[SM_A] = 36; m[SM_B] = 39; sk_broken(o, -16); return; }
    box(o, fight && o->aux == 2 ? 1 : 6, 5, 24, 48);
    if (sk_hit(o, 0) || !fight) return;
    const int t = ++o->timer;
    if (o->aux == 1) { m[SM_A] = 32; m[SM_B] = 37; o->timer = 0; if (!sk_count(SHK_TORPEDO)) o->aux = 2; }
    else if (o->aux != 2) { m[SM_B] = 37; if (t >= (o->aux ? 21 : 49)) { o->aux = 1; o->timer = 0; } }
    else {
        m[SM_A] = t < 44 ? 32 : t < 87 ? 33 : t < 130 ? 34 : 35;
        m[SM_B] = t <= 3 ? 38 : t <= 184 ? 39 : t <= 187 ? 38 : 37;
        if (t == 44 || t == 87 || t == 130) { child(o, px(o->x), px(o->y) - 16 + 16 * (t / 43 - 1), 1, SHK_TORPEDO); sound9(0x5D); }
        if (t >= 189) { o->aux = 3; o->timer = 0; }
    }
}
static void sk_hatch(Obj *o)
{
    uint8_t *m = sram();
    const int i = o->phase & 1, x = i ? 224 : 32, t = o->timer;
    if (o->aux == 0xFF) { sk_at(o, x, 64); m[SM_A + i] = 25; sk_broken(o, -16); return; }
    const int wide = o->aux && t >= 7 && t <= 43;        /* (the leaves hang down) */
    sk_at(o, x, 64 + (wide ? -2 : o->aux ? 2 : 4));
    box(o, sk_phase() == SHK_FIGHT ? 1 : 6, 5, wide ? 38 : 30, wide ? 8 : o->aux ? 16 : 21);
    if (sk_hit(o, i)) return;
    m[SM_A + i] = !o->aux ? 22 : wide ? 24 : 23;
    if (!o->aux) { if (m[SM_GO] == i + 1 && sk_phase() == SHK_FIGHT) { o->aux = 1; o->timer = 1; } return; }
    if (t == 22) child(o, (px(o->x) & ~255) + x, m[SM_Y] + 16 + 64 + 8, player_x() > px(o->x), SHK_FISH);
    if (++o->timer > 49) { o->aux = 0; o->timer = 0; }
}
static void sk_cannon(Obj *o)
{
    uint8_t *m = sram();
    const int t = o->timer, open = o->aux == 1 && t >= 7 && t <= 116;
    if (o->aux == 0xFF) { sk_at(o, 160, 40); m[SM_EYE] = 0xFF; sk_broken(o, 8); return; }
    sk_at(o, 160 + (open ? -4 : -7), 40 + (open ? -1 : -9));
    box(o, open && sk_phase() == SHK_FIGHT ? 1 : 6, 5, open ? 41 : 47, open ? 26 : 12);
    if (sk_hit(o, 0)) return;
    const int n = (t - 22) % 21;
    m[SM_A] = !o->aux ? 40 : t <= 6 || t > 116 ? 41 : t >= 22 && t <= 91 && n < 6 ? 43 : 42;
    if (!o->aux) { if (m[SM_GO] == 1 && sk_phase() == SHK_FIGHT) { o->aux = 1; o->timer = 1; } return; }
    if (t >= 22 && t <= 85 && n == 0) { child(o, (px(o->x) & ~255) + 160 - 26, m[SM_Y] + 16 + 40, 0, SHK_SHELL); sound9(0x4A); }
    if (++o->timer > 122) { o->aux = 0; o->timer = 0; m[SM_GO] = 2; }
}
static void sk_thing(Obj *o)
{
    static const int16_t k_dir[8][2] = {{0x180, 0}, {0x10F, 0x10F}, {0, 0x180}, {-0x10F, 0x10F}, {-0x180, 0}, {-0x10F, -0x10F}, {0, -0x180}, {0x10F, -0x10F}};
    static const uint8_t k_pic[8] = {16, 14, 12, 10, 8, 6, 4, 18};
    if (o->phase >= SHK_BOOM) { harmless(o); o->hidden = 1; SFX9(SE9_EXPLOSION, 0x27); o->fate = o->phase == SHK_BIGBOOM ? 3 : 5; return; }
    if (sk_phase() != SHK_FIGHT) { harmless(o); o->fate = 5; return; }   /* they go with the part that made them */
    const int t = o->timer++;
    switch (o->phase) {
    case SHK_TORPEDO:                                     /* aux: the way it heads, from right by eighths, clockwise */
        if (!t) o->hp = 1;
        box(o, 1, 4, 10, 8); o->right = 0;
        if (en_take_hits(o) == 2) { o->fate = 5; return; }
        if (t && t % 17 == 0) {
            const int dx = player_x() - px(o->x), dy = player_feet() - 16 - px(o->y);
            o->aux = (o->aux + (k_dir[o->aux & 7][0] * dy - k_dir[o->aux & 7][1] * dx >= 0 ? 1 : 7)) & 7;
        }
        en_hold(o, k_pic[o->aux & 7] + (t >> 2 & 1));
        o->x += k_dir[o->aux & 7][0]; o->y += k_dir[o->aux & 7][1];
        if (t >= 239) o->fate = 5; else if (outside(o, 8)) o->fate = 2;
        break;
    case SHK_FISH:                                        /* aux: landings */
        if (!t) o->hp = 3;
        box(o, 1, 4, 28, 9);
        if (en_take_hits(o) == 2) { o->fate = 5; return; }
        o->timer = 1 + t % 12; en_hold(o, t % 12 < 6 ? 20 : 21);
        if (o->aux < 2) {
            o->y += o->vy; o->vy += 0x40;
            if (o->vy <= 0 || !wall(o, px(o->x), px(o->y) + 6)) break;
            o->y = (((px(o->y) + 6) & ~15) - 6) * 256; o->vy = o->aux ? 0 : -0x200;
            if (++o->aux == 2) o->vx = o->right ? 0x100 : -0x100;
            break;
        }
        o->x += o->vx; o->vx += o->right ? 0x12 : -0x12;
        if (abs(o->vx) > 0x580) o->vx = o->right ? 0x580 : -0x580;
        if (outside(o, 20)) o->fate = 2;
        break;
    default:                                             /* SHK_SHELL: shots bounce off it */
        W(O_INBOX + o->slot, 0); box(o, 6, 5, 23, 6); o->right = 0;
        o->timer = (t + 1) % 16; en_hold(o, t / 4);
        o->x -= 0x480;
        if (outside(o, 26)) o->fate = 2;
    }
}

/* up and down between lo and hi (1/256 px), turning `brake` before them; aux: 1 downwards */
static void sk_swim(Obj *o, int step, int most, int lo, int hi, int brake)
{
    uint8_t *m = sram();
    int y = (m[SM_Y] << 8 | m[SM_YF]) + o->vy;
    o->vy += o->aux ? step : -step;
    if (o->vy > most) o->vy = most;
    if (o->vy < -most) o->vy = -most;
    o->aux = o->aux ? y < hi - brake : y <= lo + brake;
    if (y < lo) y = lo;
    if (y > hi) y = hi;
    m[SM_Y] = (uint8_t)(y >> 8); m[SM_YF] = (uint8_t)y;
}
/* MM9 tests several boxes of the shark; MM6 has one to an object: it goes where Mega Man is while he is in one of them */
static void sk_touch(Obj *o)
{
    static const struct { int8_t x, y; uint8_t w, h; } k_box[4][5] = {{{0, 0, 0, 0}},
        {{-113, 19, 27, 65}, {-65, 17, 65, 51}, {-26, -27, 74, 36}, {-29, 51, 50, 16}}, {{0, 8, 254, 102}},
        {{105, 71, 46, 29}, {48, -2, 40, 72}, {15, 3, 28, 55}, {-16, 7, 34, 35}, {91, 2, 74, 99}}};
    const int p = sram()[SM_PART], x0 = (26 - p) * 256 + 128, y0 = sram()[SM_Y] + 16;
    int x, y; en_player_pos(&x, &y);
    for (int i = 0; i < 5 && k_box[p][i].w; ++i)
        if (abs(x - x0 - k_box[p][i].x) < k_box[p][i].w / 2 + 8 && abs(y - y0 - k_box[p][i].y) < k_box[p][i].h / 2 + HEAD) {
            o->x = x * 256; o->y = y * 256; box(o, 0xD, 5, 8, 8);
            return;
        }
}
static int sk_again(const Obj *o, int what)                  /* not three times running the same of two */
{
    uint8_t *m = sram();
    (void)o;
    if (what != m[SM_LAST]) m[SM_RUN] = 0;
    else if (++m[SM_RUN] >= 3) { what = 3 - what; m[SM_RUN] = 0; }
    return m[SM_LAST] = (uint8_t)what;
}
static void ai_shark(Obj *o)
{
    uint8_t *m = sram();
    if (o->phase >= SHK_LAUNCHER) {
        if (o->phase < SHK_TORPEDO) {
            o->hidden = 1; en_hold(o, 0);
            if (m[SM_ON] != SM_MAGIC || m[SM_STATE] != SS_FIGHTS || sk_phase() < SHK_FILL) { harmless(o); o->fate = 2; return; }
            if (o->phase == SHK_LAUNCHER) sk_launcher(o); else if (o->phase == SHK_CANNON) sk_cannon(o); else sk_hatch(o);
        } else sk_thing(o);
        return;
    }
    const int page = px(o->x) >> 8, part = 26 - page;
    harmless(o); o->hidden = 1; en_hold(o, 0);
    if (b4w_moved_now(o)) return;
    if (o->phase == SHK_INIT) {
        const int d = CAM_X - page * 256;
        if (m[SM_ON] == SM_MAGIC && (m[SM_PART] > part || (m[SM_PART] == part && m[SM_STATE] == SS_BEATEN))) { o->fate = 2; return; }
        if (abs(d) > 3 || !b5w_player_free() || R(O_XPAGE) != page || (m[SM_ON] == SM_MAGIC && m[SM_PART] != part)) return;
        if (d) { W(0x71, 0); W(0x56, d > 0 ? d - 1 : (d + 1) & 255); W(0x57, d == -1 ? page : R(0x57)); return; }   /* (the room exactly: the input lock keeps the camera where it is) */
        if (m[SM_ON] != SM_MAGIC) {                      /* the tail, or a test that starts further on */
            ink_off();
            for (int i = 0; i < 16; ++i) m[i] = 0;
            m[SM_ON] = SM_MAGIC; m[SM_PART] = (uint8_t)part; m[SM_Y] = k_sk_home[part]; m[SM_LIT] = part == 1 ? 0 : SHK_FULL;
            m[SM_A] = part == 1 ? 32 : part == 2 ? 22 : 40; m[SM_B] = part == 1 ? 37 : 22;
        }
        m[SM_STATE] = SS_FIGHTS; m[SM_GO] = m[SM_LAST] = m[SM_RUN] = 0;
        o->phase = part == 1 ? SHK_SHOW : SHK_FILL; o->timer = 0; o->aux = 0; o->vx = o->vy = 0;
        if (part == 1 || (mm6_music9_ready() && mm6_music9_song() != M9_BOSS)) SOUND(0x0C);
        o->slot = b4w_to_slot8(o->slot);
        MTRACE("the shark, part %d\n", part);
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;                    /* (the bar's byte: $FF empty) */
    switch (o->phase) {
    case SHK_SHOW:                                        /* it fades in, 120 frames pass */
        b2w_lock_input(1);
        if (o->timer == 8 && mm6_music9_ready() && mm6_music9_song() != M9_BOSS) SOUND(0x0C);
        m[SM_LIT] = (uint8_t)(o->timer >= 32 ? SHK_FULL : o->timer / 8);
        if (++o->timer >= 32 + 120) { o->phase = SHK_FILL; o->timer = 0; }
        break;
    case SHK_FILL:
        b2w_lock_input(1);
        if (!o->timer) {
            const int x = page * 256;
            b4w_start_bar(o);
            m[SM_HP] = m[SM_HP2] = 0;
            if (part == 2) for (int i = 0; i < 2; ++i) { child(o, x + 128, 120, 0, SHK_HATCH | i); m[SM_HP + i] = 14; }
            else { child(o, x + 128, 120, 0, part == 1 ? SHK_LAUNCHER : SHK_CANNON); m[SM_HP] = 28; }
        }
        if (o->timer++ % 4 == 0 && o->hp < 0x1B) { ++o->hp; SFX9(6, 0x31); }
        if (o->hp < 0x1B || o->timer < 116) break;
        b2w_lock_input(0); o->phase = SHK_FIGHT; o->timer = part == 3 ? (chance(o) & 1 ? 60 : 120) : 0; o->vy = 0; o->aux = part == 3;
        MTRACE("bar full\n");
        break;
    case SHK_FIGHT: {
        const int hp = m[SM_HP] + m[SM_HP2], y0 = k_sk_home[part] * 256;
        if (hp - 1 < o->hp) MTRACE("hp %d\n", hp);
        o->hp = hp - 1;
        if (hp <= 0) { o->phase = part == 3 ? SHK_END : SHK_DOWN; o->timer = 0; o->vx = (k_sk_left[part] * 256 - (m[SM_Y] << 8 | m[SM_YF])) / 120; m[SM_GO] = 0; break; }
        if (part == 1) sk_swim(o, 2, 0x60, y0 - 0x2801, y0 + 0x2801, 0x930);
        else if (part == 2) {
            sk_swim(o, 2, 0x40, y0 - 0x2000, y0, 0x420);
            m[SM_GO] = 0;
            if (o->timer) --o->timer;
            else { m[SM_GO] = (uint8_t)(m[SM_HP] && m[SM_HP2] ? sk_again(o, 1 + (chance(o) & 1)) : m[SM_HP] ? 1 : 2); o->timer = 80; }
        } else {
            sk_swim(o, 8, 0x80, y0, y0 + 0x3FFE, 0x440);
            if (o->timer) { --o->timer; m[SM_GO] = 0; }
            else if (!m[SM_GO]) m[SM_GO] = 1;
            else if (m[SM_GO] == 2) o->timer = sk_again(o, 1 + (chance(o) & 1)) == 1 ? 60 : 120;
        }
        sk_touch(o);
        break; }
    case SHK_DOWN: {                                      /* to where the next part joins on */
        const int y = (m[SM_Y] << 8 | m[SM_YF]) + o->vx;
        m[SM_Y] = (uint8_t)(y >> 8); m[SM_YF] = (uint8_t)y;
        if (++o->timer < 120) break;
        m[SM_Y] = k_sk_left[part]; m[SM_YF] = 0; m[SM_STATE] = SS_BEATEN;
        W(0x0642, 0); o->fate = 2;
        MTRACE("part %d beaten\n", part);
        break; }
    default: {                                           /* SHK_END: six blasts over the head, the last three while it fades */
        static const int8_t k_at[6][2] = {{20, -32}, {48, 32}, {0, -24}, {42, 0}, {0, 16}, {16, 0}};
        const int t = o->timer++;
        if (t % 16 == 0 && t < 96) sk_boom(o, page * 256 + 128 + k_at[t / 16][0], m[SM_Y] + 16 + k_at[t / 16][1], 1);
        if (t >= 48) m[SM_LIT] = (uint8_t)(t >= 80 ? 0 : SHK_FULL - (t - 40) / 8);
        if (t < 96) break;
        W(0x0642, 0); o->fate = 2;
        mm6_wily9_boss_down(o->stage, 1); }
    }
}

/* ---- Wily 3: the Twin Devil (master class 14, $80263760; its balls, class $29, $802684A0) ----
 * Two bodies of 12 pieces, the green one low at one side, the orange one high at the other. 60 frames after they stand the pieces
 * turn into balls, one by one, 48 frames apart in a fixed order, and cross the room: the green along the floor and up, the orange
 * down and across. Each takes another place in the body there. When all 24 are over the bodies go up and down past each other
 * ($160) and it starts again. Only the ball with the eye (the green body's place 4) can be hurt: 28 hits, the others turn shots away.
 * The pieces at rest are drawn into the background (twin_draw), the balls on their way and the eye's red are sprites.
 * Kinds of object (all T_TWIN): the bar's owner in slot 8 (it shows the eye), $80/$81 the body at the left / right, $90/$91 a green / orange ball. */
enum { TD_INIT, TD_ENTER, TD_FILL, TD_WAIT, TD_CROSS, TD_PASS, TD_END, TD_BODY = 0x80, TD_BALL = 0x90, TD_BOOM = 0xA0 };
/* stage RAM; byte 0 is the floating rooms'. TM_HAVE: which places are taken, a word each: green left, green right, orange left, orange right */
enum { TM_ON = 1, TM_HAVE, TM_SIDE = 10, TM_Y, TM_IN, TM_PIC, TM_TH, TM_TL, TD_MAGIC = 0xA5, TD_ALL = 0xFFF, TD_HIGH = 72, TD_LOW = 168 };
static const uint8_t k_td_pic[4][12] = {                 /* the pieces' pictures by colour, at the right / left side (there mirrored) */
    {2, 3, 4, 5, 7, 9, 10, 11, 12, 13, 14, 15}, {4, 3, 2, 9, 7, 5, 12, 11, 10, 15, 14, 13},
    {18, 19, 20, 22, 24, 25, 26, 27, 28, 29, 30, 31}, {20, 19, 18, 25, 24, 22, 28, 27, 26, 31, 30, 29}};
static const uint8_t k_td_when[4][12] = {                /* x 48 frames */
    {0, 8, 16, 2, 10, 22, 4, 14, 20, 6, 12, 18}, {16, 8, 0, 22, 10, 2, 20, 14, 4, 18, 12, 6},
    {3, 11, 19, 5, 13, 21, 7, 17, 23, 1, 9, 15}, {19, 11, 3, 21, 13, 5, 23, 17, 7, 15, 9, 1}};
static const uint8_t k_td_to[4][12] = {                  /* the place it goes to */
    {11, 10, 7, 2, 1, 6, 5, 9, 3, 8, 4, 0}, {7, 10, 9, 8, 1, 0, 5, 11, 3, 2, 4, 6},
    {5, 4, 9, 8, 10, 6, 11, 0, 3, 2, 1, 7}, {11, 4, 3, 8, 10, 6, 5, 2, 9, 7, 1, 0}};
/* a piece's three pictures follow each other in the set; the list of them has two entries twice (5 = 6, 21 = 22) */
static unsigned td_frame(int pic) { return (unsigned)(pic - (pic > 5) - (pic > 21)) * 3; }
static int td_side_x(int side) { return side ? 224 : 32; }
static int td_px(int place) { return place % 3 * 16 - 16; }
static int td_py(int place) { return place / 3 * 16 - 16; }
static unsigned td_have(int colour, int side) { const uint8_t *q = sram() + TM_HAVE + 4 * colour + 2 * side; return (unsigned)(q[0] << 8 | q[1]); }
static void td_set(int colour, int side, unsigned v) { uint8_t *q = sram() + TM_HAVE + 4 * colour + 2 * side; q[0] = (uint8_t)(v >> 8); q[1] = (uint8_t)v; }
static int td_body_y(int side) { const uint8_t *m = sram(); return m[TM_SIDE] == side ? TD_HIGH + m[TM_Y] : TD_LOW - m[TM_Y]; }   /* (the green body is at TM_SIDE, low when TM_Y is 96) */
static int td_body_x(int side) { return td_side_x(side) + (side ? sram()[TM_IN] : -sram()[TM_IN]); }
static int td_phase(void) { return en_slot_kind(8) == T_TWIN && R(O_PHASE + 8) < 0x80 ? R(O_PHASE + 8) : -1; }
static void twin_draw(int s)
{
    static uint8_t scr[240 * 256];
    static const uint8_t from[2][3] = {{9, 10, 11}, {13, 14, 15}};
    uint8_t *m = sram();
    if (m[TM_ON] != TD_MAGIC) return;
    if (R(0x57) != 28) { m[TM_ON] = 0; return; }
    if (cyc_mod_isolated() || R(0x51) || R(0x0698) || (R(O_TYPE + 0x16) != 0x80 && R(O_TYPE) != 3 && R(O_TYPE) != 4) || !bt_begin(s, 28 * 256)) return;
    if (++m[TM_PIC] >= 42) m[TM_PIC] = 0;                /* three pictures, 14 frames each */
    memset(scr, 0, sizeof scr);
    for (int colour = 0; colour < 2; ++colour) {
        set_bg_row(0x50, 2 + colour, from[colour], 0);
        for (int side = 0; side < 2; ++side)
            for (int i = 0; i < 12; ++i) {
                uint8_t c[32 * 32] = {0};
                if (!(td_have(colour, side) >> i & 1) || !layout_put(0x50, td_frame(k_td_pic[2 * colour + !side][i]) + m[TM_PIC] / 14u, c, 32, 32, 16, 16)) continue;
                const int x0 = td_body_x(side) + td_px(i), y0 = td_body_y(side) + td_py(i);
                for (int q = 0; q < 32 * 32; ++q) {
                    const int x = x0 + (side ? (q & 31) - 16 : 15 - (q & 31)), y = y0 + (q >> 5) - 16, v = c[q];
                    if (v && x >= 0 && x < 256 && y >= 0 && y < 240) scr[y * 256 + x] = (uint8_t)(v >= 13 ? v - 12 + 4 : v >= 9 && v < 12 ? v - 8 : v == 6 || v == 7 || v == 12 ? 1 : 0);   /* (the eye's red is a sprite) */
                }
            }
    }
    for (int c = 0; c < 15 * 16; ++c) {
        const int x0 = (c & 15) * 16, y0 = (c >> 4) * 16;
        uint8_t tile[4], bg, v[256];
        int n[2] = {0, 0};
        if (mm6x9_cell(s, 28, c & 15, c >> 4, tile, &bg) < 0) continue;
        for (int i = 0; i < 256; ++i) { const int q = scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]; v[i] = q & 3; if (q) ++n[q >> 2]; }
        if (n[0] + n[1]) { bt_cell(v, tile); bg = (uint8_t)(n[1] > n[0] ? 3 : 2); }
        else if (c < 16) continue;                       /* (the shutter changes by itself) */
        en_put_cell(28 * 256 + x0, y0, tile, bg);
    }
    bt_end("Twin Devil");
}

static void td_body(Obj *o)                              /* it turns shots away: one box around the pieces that are there */
{
    const int side = o->phase & 1;
    const unsigned have = td_have(0, side) | td_have(1, side);
    int x0 = 99, x1 = -99, y0 = 99, y1 = -99;
    o->hidden = 1; en_hold(o, 0);
    for (int i = 0; i < 12; ++i)
        if (have >> i & 1) { const int x = td_px(i), y = td_py(i); if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y; }
    W(O_INBOX + o->slot, 0);
    if (x1 < x0 || sram()[TM_IN]) { harmless(o); return; }
    o->x = (28 * 256 + td_body_x(side) + (x0 + x1) / 2) * 256; o->y = (td_body_y(side) + (y0 + y1) / 2) * 256;
    box(o, 6, 4, x1 - x0 + 12, y1 - y0 + 12);
}
static int td_step(int32_t *v, int to)                   /* 3 px nearer; 1 there */
{
    const int32_t d = to * 256 - *v;
    if (abs(d) <= 0x300) { *v = to * 256; return 1; }
    *v += d < 0 ? -0x300 : 0x300;
    return 0;
}
static void td_ball(Obj *o)                              /* aux: its place, +16 from the right side, +32 the way's part */
{
    const int orange = o->phase & 1, i = o->aux & 15, side = o->aux >> 4 & 1, to = k_td_to[2 * orange + !side][i], eye = !orange && i == 4, part_ = o->aux >> 5;
    const int tx = 28 * 256 + td_side_x(!side) + td_px(to), t = o->timer, first = eye ? 8 : 15;
    o->right = !side; o->hidden = 0;
    if (eye && part_ < 4) {
        box(o, 1, 4, 14, 14);
        o->hp = R(O_HP + 8) + 1;                         /* (the bar's owner keeps the count) */
        const int r = en_take_hits(o);
        o->fate = 0;
        if (r) { const int hp = r == 2 || o->hp < 0 ? 0 : o->hp; W(O_HP + 8, (uint8_t)(hp - 1)); MTRACE("hp %d\n", hp); o->hp = 1; }
    } else { W(O_INBOX + o->slot, 0); box(o, 6, 4, 12, 12); }
    if (!part_) {                                        /* it turns into a ball */
        en_hold(o, eye ? (t < 7 ? 3 : 4) : 5 * orange + (t < 14 ? t / 7 : 2));
        if (++o->timer < first) return;
        o->timer = 0; o->aux += 32;
        return;
    }
    if (part_ == 4) {                                    /* and back */
        en_hold(o, 5 * orange + (t < 1 ? 2 : t < 8 ? 1 : 0));
        if (++o->timer < 15) return;
        td_set(orange, !side, td_have(orange, !side) | 1u << to);
        o->fate = 2;
        return;
    }
    en_hold(o, eye ? 4 : 5 * orange + 2);
    int there;
    if (orange) there = part_ == 1 ? td_step(&o->y, 200 - 16 * (i / 3)) : part_ == 2 ? td_step(&o->x, tx) : td_step(&o->y, TD_LOW + td_py(to));
    else there = part_ == 1 ? td_step(&o->x, tx) : part_ == 2 ? td_step(&o->y, TD_HIGH + td_py(to)) : 1;
    if (there) o->aux += 32;
}
static void ai_twin(Obj *o)
{
    uint8_t *m = sram();
    const int page = 28 * 256;
    if (o->phase >= TD_BODY) {
        if (o->phase == TD_BOOM) { harmless(o); o->hidden = 1; SFX9(SE9_EXPLOSION, 0x27); o->fate = 3; return; }
        if (m[TM_ON] != TD_MAGIC || td_phase() < 0 || td_phase() == TD_END) { harmless(o); o->hidden = 1; o->fate = 2; return; }
        if (o->phase < TD_BALL) td_body(o); else td_ball(o);
        return;
    }
    harmless(o); o->hidden = 1; en_hold(o, 0);
    if (b4w_moved_now(o)) return;
    if (o->phase == TD_INIT) {
        if (CAM_X != page || !b5w_player_free() || R(O_XPAGE) != 28) return;
        for (int i = 1; i < 16; ++i) m[i] = 0;
        m[TM_ON] = TD_MAGIC; m[TM_Y] = TD_LOW - TD_HIGH; m[TM_IN] = 62;
        td_set(0, 0, TD_ALL); td_set(1, 1, TD_ALL);
        o->phase = TD_ENTER; o->timer = 0;
        SOUND(0x0C);
        o->slot = b4w_to_slot8(o->slot);
        MTRACE("the Twin Devil\n");
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;                    /* (the bar's byte: $FF empty) */
    const int green = m[TM_SIDE];
    switch (o->phase) {
    case TD_ENTER: {                                     /* in from both sides, $180; 60 frames */
        const int in = 62 - o->timer * 3 / 2;
        b2w_lock_input(1);
        if (o->timer == 8 && mm6_music9_ready() && mm6_music9_song() != M9_BOSS) SOUND(0x0C);
        m[TM_IN] = (uint8_t)(in < 0 ? 0 : in);
        if (!o->timer) { child(o, page + 32, TD_LOW, 0, TD_BODY); child(o, page + 224, TD_HIGH, 0, TD_BODY | 1); }
        if (++o->timer >= 42 + 60) { o->phase = TD_FILL; o->timer = 0; }
        break; }
    case TD_FILL:
        b2w_lock_input(1);
        if (!o->timer) b4w_start_bar(o);
        if (o->timer++ % 4 == 0 && o->hp < 0x1B) { ++o->hp; SFX9(6, 0x31); }
        if (o->hp < 0x1B || o->timer < 116) break;
        b2w_lock_input(0); o->phase = TD_WAIT; o->timer = 0;
        MTRACE("bar full\n");
        break;
    case TD_WAIT:
        if (++o->timer < 60) break;
        o->phase = TD_CROSS; o->timer = 0; m[TM_TH] = m[TM_TL] = 0;
        break;
    case TD_CROSS: {
        int t = m[TM_TH] << 8 | m[TM_TL];
        for (int c = 0; c < 2; ++c) {                    /* (one that finds no object free goes a frame later) */
            const int side = c ? !green : green;
            for (int i = 0; i < 12; ++i) {
                if (!(td_have(c, side) >> i & 1) || t < 48 * k_td_when[2 * c + !side][i]) continue;
                const int s = child(o, page + td_side_x(side) + td_px(i), td_body_y(side) + td_py(i), !side, TD_BALL | c);
                if (s < 0) continue;
                W(O_AUX + s, i | side << 4);
                td_set(c, side, td_have(c, side) & ~(1u << i));
            }
        }
        ++t; m[TM_TH] = (uint8_t)(t >> 8); m[TM_TL] = (uint8_t)t;
        if (td_have(0, !green) != TD_ALL || td_have(1, green) != TD_ALL) { o->timer = 0; break; }
        if (++o->timer < 30) break;
        m[TM_SIDE] = (uint8_t)!green; m[TM_Y] = 0; o->phase = TD_PASS; o->timer = 0;
        MTRACE("all over after %d frames\n", t);
        break; }
    default:                                             /* TD_PASS: the green one down, the orange one up */
        if (o->phase == TD_END) break;
        ++o->timer;
        m[TM_Y] = (uint8_t)(o->timer * 11 / 8 > 96 ? 96 : o->timer * 11 / 8);
        if (m[TM_Y] == 96) { o->phase = TD_WAIT; o->timer = 0; }
    }
    const int side = m[TM_SIDE];
    if (o->phase == TD_END) {
        if (o->timer++ == 0) return;
        W(0x0642, 0); o->fate = 4; m[TM_ON] = 0;
        mm6_wily9_boss_down(o->stage, 180);              /* (the rings are seen out) */
        return;
    }
    if (o->phase > TD_FILL && o->hp < 0) {               /* beaten: the eye's ball bursts, the others are gone, the body's own blast */
        int x = page + td_body_x(side), y = td_body_y(side);
        for (int i = 0; i < 2; ++i) if (td_have(0, i) >> 4 & 1) { x = page + td_body_x(i); y = td_body_y(i); }
        for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s)
            if (en_slot_kind(s) == T_TWIN && R(O_PHASE + s) == TD_BALL && (R(O_AUX + s) & 15) == 4) { x = px(en_get_x(s)); y = px(en_get_y(s)); }
        child(o, x, y, 0, TD_BOOM);
        o->x = (page + td_body_x(side)) * 256; o->y = (td_body_y(side) - 8) * 256;
        for (int i = 0; i < 4; ++i) td_set(i >> 1, i & 1, 0);
        o->phase = TD_END; o->timer = 0;
        return;
    }
    for (int i = 0; i < 2; ++i)                          /* the eye of the body at rest: its red */
        if (td_have(0, i) >> 4 & 1) {
            o->x = (page + td_body_x(i)) * 256; o->y = td_body_y(i) * 256; o->right = !i;
            o->hidden = m[TM_IN] > 24; en_hold(o, 9 + m[TM_PIC] / 14);
        }
}

/* ---- Wily 4: the last fight (master class 13, $802631E0, code 8001FF78-8002206C; its parts, class $28, $80268128, code
 * 8006A46C-8006CA38; sets $47 machine, $48 jaw, eggs and fire, $49 capsule, $4E Wily). Three bars of 28:
 * 1 the Wily Machine with its skull. It falls in, rises to 24 px over the floor and goes to and fro. It spits one egg at a time; only
 *   eggs hurt it. A shot sends an egg back; it bounces off the jaw twice, each time cracked more, and bursts there the third time (4).
 * 2 without the skull. Two moves: up, 180 frames after Mega Man, down with a quake, back to the right, down; or a run
 *   to the right and a charge. After both eight flames. The jaw can be hurt.
 * 3 the capsule: it fades from place to place (5 x 4, 32 px apart) and lets go three pairs of balls or a large one that splits.
 * Then Wily falls out of it and runs away to the right.
 * Machine, jaw and capsule are drawn into the background of the empty room (wily_draw); eggs, flames, balls and Wily are sprites.
 * Kinds of object (all T_WILY): the bar's owner in slot 8 (it is where the machine touches Mega Man, or the capsule), $80 up the rest. */
enum { WS_INIT, WS_DROP, WS_LANDED, WS_FILL, WS_HOVER, WS_LOSE1, WS_BARE, WS_WALK, WS_CHARGE, WS_LOSE2, WS_OUT, WS_FILL3, WS_FADE, WS_PAIRS, WS_LARGE, WS_FLED,
       WP_JAW = 0x80, WP_BODY, WP_EGG = 0x90, WP_FIRE, WP_BALL, WP_LARGE, WP_SMALL, WP_BOOM, WP_WILY };
enum { WM_ON, WM_PIC, WM_JAW, WM_XH, WM_XL, WM_YH, WM_YL, WM_LAST, WM_RUN, WM_LIT, WM_PLACE, WM_T, WM_HIT, WM_ACC, WM_COL, WM_DIR };   /* stage RAM */
enum { WM_MAGIC = 0xC3, WM_PAGE = 18, WM_MID = 128, WM_MIDY = 128, WM_FLOOR = 208, WM_GROUND = WM_FLOOR - 10, WM_LITALL = 4, WM_CAPSULE = 0x80 };   /* (WM_PIC: | the capsule's) */
static int wm_get(int at) { const uint8_t *m = sram(); return ((m[at] << 8 | m[at + 1]) - 64 * 128) * 2; }   /* 1/256 px */
static void wm_set(int at, int v) { uint8_t *m = sram(); v = v / 2 + 64 * 128; m[at] = (uint8_t)(v >> 8); m[at + 1] = (uint8_t)v; }
static int wm_phase(void) { return en_slot_kind(8) == T_WILY && R(O_PHASE + 8) < 0x80 ? R(O_PHASE + 8) : -1; }
static int wm_parts(void) { return count_parts(T_WILY, WP_EGG); }

enum { WK = 1, WW, WO, WR, WS, WG, WL, WN, WC };             /* black, white, orange, red, salmon, grey, lilac, navy, cream */
static void wily_put(uint8_t *scr, unsigned set, unsigned frame, int x, int y)
{
    static const uint8_t to[3][16] = {{0, WK, WK, WK, 0, WW, WO, WR, 0, WW, WS, WR, 0, WG, WL, WN}, {0, WK, WK, WK, 0, WK, WW, WC, 0, WW, WO, WR, 0, WK, WN, WN},
                                      {0, WK, WK, WK, 0, WK, WW, WC, 0, WC, WS, WR, 0, WW, WL, WN}};
    static uint8_t c[240 * 256];
    memset(c, 0, sizeof c);
    if (!layout_put(set, frame, c, 256, 240, x, y)) return;
    for (int i = 0; i < 240 * 256; ++i) if (c[i]) scr[i] = to[set - 0x47][c[i]];
}
static void wily_draw(int s)
{
    static uint8_t scr[240 * 256];
    static const uint8_t row[2][3][3] = {{{WW, WO, WN}, {WW, WR, WS}, {WS, WL, WN}}, {{WW, WR, WC}, {WR, WS, WL}, {WR, WS, WC}}};
    static const uint8_t from[2][3][3] = {{{5, 6, 15}, {5, 7, 10}, {10, 14, 15}}, {{6, 11, 7}, {11, 10, 14}, {11, 10, 7}}};   /* the same in the sets */
    static const uint8_t rgb[10][3] = {{0, 0, 0}, {0, 0, 0}, {255, 255, 255}, {255, 156, 57}, {172, 0, 16}, {255, 115, 98}, {189, 189, 189}, {164, 139, 255}, {32, 24, 139}, {255, 230, 164}};
    uint8_t *m = sram(), fit[3][10], bg[3], floor_ = 1, cell[4];
    int far_[3][10];
    if (m[WM_ON] != WM_MAGIC) return;
    if (R(0x57) != WM_PAGE) { m[WM_ON] = 0; return; }
    if (cyc_mod_isolated() || R(0x51) || R(0x0698) || (R(O_TYPE + 0x16) != 0x80 && R(O_TYPE) != 3 && R(O_TYPE) != 4) || !bt_begin(s, WM_PAGE * 256)) return;
    const int cap = m[WM_PIC] >= WM_CAPSULE, x = wm_get(WM_XH) >> 8, y = wm_get(WM_YH) >> 8;
    mm6x9_cell(s, WM_PAGE, 8, 13, cell, &floor_);
    for (int r = 0, b = 0; r < 3; ++b) if (b != floor_) bg[r++] = (uint8_t)b;
    for (int r = 0; r < 3; ++r) {
        if (m[WM_HIT] & 2) { static const uint8_t white[3] = {0x30, 0x30, 0x30}; put_colours(0x0361 + 4 * bg[r], white); }
        else set_bg_row(cap ? 0x49 : 0x47, bg[r], from[cap][r], 0x10 * (WM_LITALL - m[WM_LIT]));
        for (int q = 0; q < 10; ++q) {
            far_[r][q] = 1 << 30;
            for (int i = 0; i < 4; ++i) {
                const uint8_t *a = rgb[q], *b = rgb[i ? row[cap][r][i - 1] : 0];
                const int d = ((a[0] - b[0]) * (a[0] - b[0]) * 5 + (a[1] - b[1]) * (a[1] - b[1]) * 8 + (a[2] - b[2]) * (a[2] - b[2]) * 7) / 100;
                if (d < far_[r][q]) { far_[r][q] = d; fit[r][q] = (uint8_t)i; }
            }
        }
    }
    /* the sprites' rows: eggs and flames, then the balls */
    static const uint8_t spr[2][2][3] = {{{14, 10, 15}, {9, 10, 11}}, {{15, 14, 13}, {13, 10, 11}}};
    for (int r = 0; r < 2; ++r) set_bg_row(cap ? 0x49 : 0x48, 4 + 2 + r, spr[cap][r], 0);
    if (m[WM_HIT]) --m[WM_HIT];
    ++m[WM_T];
    memset(scr, 0, sizeof scr);
    if (cap) { if (m[WM_LIT]) wily_put(scr, 0x49, m[WM_PIC] & 3, x, y); }
    else {
        wily_put(scr, 0x47, m[WM_PIC], x, y);
        wily_put(scr, 0x48, m[WM_JAW], x, y + 10);
        if (m[WM_PIC] >= 2 && m[WM_T] % 8 < 4) {          /* what it floats on: orange round white, in one row's colours */
            static uint8_t glow[240 * 256];
            const int wide = m[WM_T] % 8 < 2;
            memset(glow, 0, sizeof glow);
            wily_put(glow, 0x48, wide ? 10 : 11, x, y + 12);
            for (int i = 0; i < 240 * 256; ++i)
                if (glow[i]) scr[i] = glow[i] == WW || (glow[i] == WC && !(wide && (i & 255) - x > -14)) ? WW : WS;   /* (the treads' orange) */
        }
    }
    static uint8_t tiles[13 * 16][4], rows[13 * 16];
    for (int near_ = 0; near_ <= 10; near_ += 2) {       /* more tiles than there are: small differences go */
        s_bt.used = s_bt.lost = 0; s_bt.near_ = near_;
        for (int c = 0; c < 13 * 16; ++c) {              /* (the floor is below) */
            const int x0 = (c & 15) * 16, y0 = (c >> 4) * 16;
            uint8_t v[256];
            int cnt[10] = {0}, best = 0, least = 1 << 30;
            if (mm6x9_cell(s, WM_PAGE, c & 15, c >> 4, tiles[c], &rows[c]) < 0) return;
            for (int i = 0; i < 256; ++i) ++cnt[scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]];
            if (cnt[0] == 256) continue;
            for (int r = 0; r < 3; ++r) {
                int lost = 0;
                for (int q = 1; q < 10; ++q) lost += cnt[q] * far_[r][q];
                if (lost < least) { least = lost; best = r; }
            }
            for (int i = 0; i < 256; ++i) v[i] = fit[best][scr[(y0 + (i >> 4)) * 256 + x0 + (i & 15)]];
            bt_cell(v, tiles[c]);
            rows[c] = bg[best];
        }
        if (!s_bt.lost) break;
    }
    for (int c = 0; c < 13 * 16; ++c) en_put_cell(WM_PAGE * 256 + (c & 15) * 16, (c >> 4) * 16, tiles[c], rows[c]);
    bt_end("Wily Machine");
}

/* the damage of MM9's own weapons ($80274588): Concrete Shot 4 to the machine, Plug Ball 3 to the capsule, else 1 */
static int wm_hit(Obj *o, int weapon, int power)
{
    uint8_t v = R(O_INBOX + o->slot);
    if (v >> 4 == 0xE && mm6_weapons_selected() >= 50) W(O_INBOX + o->slot, 0xE0 | (mm6_weapons_selected() == weapon ? power : 1));
    o->hp = (int8_t)R(O_HP + 8) + 1;                     /* (the bar's owner keeps the count) */
    const int r = en_take_hits(o), hp = r == 2 || o->hp < 0 ? 0 : o->hp;
    o->fate = 0; o->flash = 0;
    if (r) { sram()[WM_HIT] = 8; W(O_HP + 8, (uint8_t)(hp - 1)); MTRACE("hp %d\n", hp); }
    return r ? hp : -1;
}
static void wm_boom(Obj *o, int x, int y) { child(o, x, y < 8 ? 8 : y, 0, WP_BOOM); }
static void wily_egg(Obj *o)                             /* aux: cracks | how it lies << 2 (the pictures' four); vx > 0: on its way back */
{
    static const uint8_t k_pic[2][4] = {{2, 1, 3, 0}, {2, 3, 1, 0}};   /* high, going down, going up, at the floor; to the left / right */
    const int cracks = o->aux & 3, mx = wm_get(WM_XH) >> 8, my = wm_get(WM_YH) >> 8, x = px(o->x) & 255, y = px(o->y);
    const uint8_t v = R(O_INBOX + o->slot);
    W(O_INBOX + o->slot, 0);
    if (!o->timer) { o->timer = 1; o->vx = -0x180; o->vy = 0; }
    box(o, 1, 4, 16, 18);
    if (v && v != 0x20 && v != 0x30 && v != 0x40) {
        const int w = v >> 4 == 0xE ? mm6_weapons_selected() : 0;
        if (w == 53 || w == 54) { SFX9(SE9_EXPLOSION, 0x27); o->fate = 5; return; }   /* Black Hole Bomb and Tornado Blow take it away */
        SFX9(SE9_REFLECT, 0x27);
        if (player_x() < px(o->x)) o->vx = 0x180;
    }
    if (o->vx > 0 && abs(x - mx + 42) < 26 && abs(y - my + 54) < 23) {
        if (cracks == 2) {
            int hp = (int8_t)R(O_HP + 8) + 1 - mm6_cheats_dmg(4);
            if (hp < 0) hp = 0;
            W(O_HP + 8, (uint8_t)(hp - 1)); sram()[WM_HIT] = 16; MTRACE("hp %d\n", hp);
            wm_boom(o, px(o->x), y); o->fate = 2; harmless(o);
            return;
        }
        SFX9(SE9_REFLECT, 0x27);
        ++o->aux; o->vx = -0x180;
        MTRACE("egg bounces, %d\n", o->aux & 3);
    }
    o->x += o->vx; o->y += o->vy + 0x20; o->vy += 0x40;
    if (px(o->y) + 10 >= WM_FLOOR) { o->y = (WM_FLOOR - 10) * 256; o->vy = -0x5A8; }   /* (64 px high again) */
    const int h = WM_FLOOR - px(o->y), lies = o->vy > 0 ? (h > 61 ? 0 : h > 31 ? 1 : 3) : (h < 31 ? 3 : h < 61 ? 2 : 0);
    o->right = 0; en_hold(o, 4 * (o->aux & 3) + k_pic[o->vx > 0][lies]);
    if (outside(o, 24)) o->fate = 2;
}
static void wily_ball(Obj *o)                            /* aux: its number, 4 the lower one, 8 turned round, the way's part << 4 */
{
    uint8_t *m = sram();
    const int n = o->aux & 3, low = o->aux & 4, part_ = o->aux >> 4, x0 = WM_PAGE * 256;
    box(o, 0xD, 4, 11, 12); o->right = 0;
    en_hold(o, 25 + m[WM_T] / 5 % 2);
    switch (part_) {
    case 0: if (++o->timer > 20) { o->aux += 16; o->timer = 0; } return;
    case 1:
        o->y += low ? 0x4C0 : -0x4C0;
        if (low ? px(o->y) + 6 < WM_FLOOR : px(o->y) > 22) return;
        o->y = (low ? WM_FLOOR - 6 : 22) * 256; o->aux += 16;
        if (!n) o->vx = player_x() < px(o->x) ? -0x4C0 : 0x4C0;
        else o->vx = m[WM_DIR] == 1 ? -0x4C0 : 0x4C0;
        if (!n && !low) m[WM_DIR] = o->vx < 0 ? 1 : 2;
        if (n && m[WM_COL]) { const int way = (m[WM_COL] + x0 - px(o->x)) * (o->vx < 0 ? -1 : 1); if (way < 32 * n) { o->vx = -o->vx; o->aux |= 8; } }
        return;
    case 2: {
        o->x += o->vx;
        if (outside(o, 10)) { o->fate = 2; return; }
        if (low) return;
        const int dir = o->vx < 0 ? -1 : 1;
        int to;
        if (!n) to = player_x();
        else if (!m[WM_COL]) return;
        else to = x0 + m[WM_COL] - dir * (o->aux & 8 ? -1 : 1) * 32 * n;
        if ((px(o->x) - to) * dir < 0) return;
        o->x = to * 256; o->aux += 16;
        if (!n) m[WM_COL] = (uint8_t)(to & 255 ? to & 255 : 1);
        return; }
    default: o->y += 0x4C0; if (outside(o, 10)) o->fate = 2;
    }
}
static void wily_part(Obj *o)
{
    static const int16_t k_dir[4][2] = {{-0x500, 0}, {0x500, 0}, {0x389, 0x389}, {-0x389, 0x389}};
    uint8_t *m = sram();
    const int st = wm_phase(), t = o->timer, mx = wm_get(WM_XH) >> 8, my = wm_get(WM_YH) >> 8, x0 = WM_PAGE * 256;
    if (o->phase == WP_BOOM) { harmless(o); o->hidden = 1; SFX9(SE9_EXPLOSION, 0x27); o->fate = 3; return; }
    if (o->phase == WP_WILY) {
        harmless(o);
        if (!o->aux) {
            en_hold(o, 27);
            o->y += o->vy; o->vy += 0x40;
            if (o->y < 12 * 256) o->y = 12 * 256;                    /* (from a high capsule he jumps out of the picture, where MM6 takes objects away: no clear) */
            if (o->vy < 0 || px(o->y) < WM_FLOOR) return;
            o->y = WM_FLOOR * 256; o->aux = 1; o->timer = 0;
            return;
        }
        static const uint8_t k_run[4] = {28, 29, 28, 30};
        o->right = 1; en_hold(o, k_run[t / 10 % 4]); o->timer = (t + 1) % 40;
        o->x += 0x160;
        if (px(o->x) < x0 + 276) return;
        o->fate = 2; MTRACE("Wily is away\n");
        mm6_wily9_boss_down(o->stage, 60);
        return;
    }
    if (m[WM_ON] != WM_MAGIC || st < WS_DROP || st == WS_LOSE1 || st == WS_LOSE2 || st == WS_FLED || (o->phase < WP_EGG && st > WS_LOSE2)) { harmless(o); o->hidden = 1; o->fate = 2; return; }
    switch (o->phase) {
    case WP_JAW: {
        o->hidden = 1; en_hold(o, 0);
        const int open = m[WM_JAW] == 4 || m[WM_JAW] == 5 ? 1 : m[WM_JAW] == 6 || m[WM_JAW] == 7 ? 2 : 0;
        static const int8_t k_at[3][2] = {{-42, -54}, {-43, -55}, {-38, -50}};
        static const uint8_t k_wh[3][2] = {{35, 28}, {46, 15}, {32, 30}};
        o->x = (x0 + mx + k_at[open][0]) * 256; o->y = (my + k_at[open][1]) * 256;
        const int soft = st == WS_WALK || st == WS_CHARGE;
        if (my < 60) { harmless(o); W(O_INBOX + o->slot, 0); return; }
        box(o, soft ? 1 : 6, 5, k_wh[open][0], k_wh[open][1]);
        if (soft) wm_hit(o, 50, 4); else W(O_INBOX + o->slot, 0);
        break; }
    case WP_BODY:                                        /* turns shots away */
        o->hidden = 1; en_hold(o, 0); W(O_INBOX + o->slot, 0);
        o->x = (x0 + mx - 10) * 256; o->y = (my - 14 < 8 ? 8 : my - 14) * 256;
        box(o, 6, 5, 80, 40);
        break;
    case WP_EGG: if (st == WS_HOVER) wily_egg(o); else o->fate = 5; break;
    case WP_FIRE:                                        /* down to where he was and up again */
        box(o, 0xD, 4, 12, 12); o->right = 0;
        en_hold(o, 12 + t / 3); o->timer = (t + 1) % 12;
        o->x += o->vx; o->y += o->vy - 0x20; o->vy -= 0x40;
        if (outside(o, 24)) o->fate = 2;
        break;
    case WP_BALL: wily_ball(o); break;
    case WP_LARGE: {
        static const uint8_t k_size[3] = {8, 12, 20};
        const int i = t / 17;
        if (t < 51) { box(o, 0xD, 4, k_size[i], k_size[i]); en_hold(o, 16 + 3 * i + t / 4 % 3); ++o->timer; break; }
        for (int q = 0; q < 4; ++q) { const int s = child(o, px(o->x), px(o->y), 0, WP_SMALL); if (s >= 0) en_set_speed(s, k_dir[q][0], k_dir[q][1]); }
        sound9(0x59); o->fate = 2; harmless(o);
        break; }
    default:                                             /* WP_SMALL: apart, a stop, then at Mega Man */
        box(o, 0xD, 4, 12, 12); en_hold(o, 19 + m[WM_T] / 4 % 3);
        if (t == 17) {
            const int dx = player_x() - px(o->x), dy = player_feet() - 11 - px(o->y), d = (int)isqrt((uint32_t)(dx * dx + dy * dy) * 256u);   /* 1/16 px */
            o->vx = d ? dx * 0x5000 / d : -0x500; o->vy = d ? dy * 0x5000 / d : 0;
        }
        if (t < 17 || t >= 34) { o->x += o->vx; o->y += o->vy; }
        if (t < 34) ++o->timer;
        if (outside(o, 10)) o->fate = 2;
    }
}

/* nine boxes of the machine, the skull's other without it */
static void wm_touch(Obj *o, int bare)
{
    static const struct { int8_t x, y; uint8_t w, h; } k_box[9] = {{-39, 0, 39, 18}, {12, -1, 49, 16}, {70, 0, 51, 15}, {-39, -95, 72, 39}, {-21, -29, 47, 29}, {-17, -60, 26, 25}, {15, -75, 28, 28},
                                                                 {29, -44, 35, 25}, {38, -21, 60, 15}};
    const int x0 = WM_PAGE * 256 + (wm_get(WM_XH) >> 8), y0 = wm_get(WM_YH) >> 8;
    int x, y; en_player_pos(&x, &y);
    for (int i = 0; i < 9; ++i) {
        const int bx = bare && i == 3 ? -35 : k_box[i].x, by = k_box[i].y, w = bare && i == 3 ? 60 : k_box[i].w, h = k_box[i].h;
        if (abs(x - x0 - bx) < w / 2 + 8 && abs(y - y0 - by) < h / 2 + HEAD) { o->x = x * 256; o->y = y * 256; box(o, 0xD, 5, 8, 8); return; }
    }
}
static void wm_go(Obj *o, int phase) { o->phase = phase; o->aux = 0; o->timer = 0; o->vx = o->vy = 0; MTRACE("last fight %d\n", phase); }
static void wm_next(Obj *o) { ++o->aux; o->timer = 0; }
static void wm_pick(Obj *o)                              /* of two moves, none three times running */
{
    uint8_t *m = sram();
    int what = chance(o) & 1 ? WS_WALK : WS_CHARGE;
    if (what != m[WM_LAST]) m[WM_RUN] = 0;
    else if (++m[WM_RUN] == 2) { what = WS_WALK + WS_CHARGE - what; m[WM_RUN] = 0; }
    m[WM_LAST] = (uint8_t)what;
    wm_go(o, what);
}
static int wm_up(Obj *o, int to)                         /* 1 px a frame; 1: there */
{
    int y = wm_get(WM_YH) - 0x100;
    (void)o;
    if (y > to * 256) { wm_set(WM_YH, y); return 0; }
    wm_set(WM_YH, to * 256);
    return 1;
}
static int wm_down(Obj *o)                               /* it falls; 1: landed */
{
    const int y = wm_get(WM_YH) + o->vy;
    o->vy += 0x40;
    wm_set(WM_YH, y < WM_GROUND * 256 ? y : WM_GROUND * 256);
    if (y < WM_GROUND * 256) return 0;
    o->vy = 0;
    sound9(0x5A);
    return 1;
}
static void wm_quake(int t, int stun)                    /* t: frames since it landed. Who stands is shaken for 16 */
{
    if (t <= 8) W(SHAKE_Y, t < 8 && (t & 2) ? 2 : 0);
    int n = 0;
    if (stun && t < 17) MM6_EACH_PLAYER if (pl_alive() && R(0x94) <= 2) { n = 1; mm6_coop_stun_add(); }
    if (n) no_input(t == 16);
}
static void wm_walk(int v, int lo, int hi)
{
    const int x = wm_get(WM_XH) + v;
    wm_set(WM_XH, x < lo * 256 ? lo * 256 : x > hi * 256 ? hi * 256 : x);
}
static int wm_fire(Obj *o, int t, int aimed)             /* t: frames since the jaw went. 30 to open, then eight flames. 1: over */
{
    uint8_t *m = sram();
    m[WM_JAW] = t < 7 ? 5 : 7;
    if (t < 31 || (t - 31) % 4) return 0;
    const int i = (t - 31) / 4;
    if (i >= 9) { m[WM_JAW] = 2; return 1; }
    if (!i) {
        const int fx = wm_get(WM_XH) / 256 - 52;
        sound9(0x58);
        m[WM_COL] = (uint8_t)(aimed ? player_x() & 255 : fx - 32);
        m[WM_DIR] = (uint8_t)(aimed ? WM_FLOOR - 11 : player_feet() - 11);
        return 0;
    }
    const int x = wm_get(WM_XH) - 52 * 256, y = wm_get(WM_YH) - 60 * 256;
    int far_ = m[WM_DIR] * 256 - y;
    if (far_ < 0) far_ = -far_;
    if (far_ < 256) far_ = 256;
    const int time = (int)isqrt(8u * (uint32_t)far_) * 16, s = child(o, WM_PAGE * 256 + x / 256, y / 256, 0, WP_FIRE);   /* 1/256 frames to the turn */
    if (s >= 0) en_set_speed(s, (m[WM_COL] * 256 - x) * 256 / time, time * 0x40 / 256);
    return 0;
}
static void ai_wily(Obj *o)
{
    uint8_t *m = sram();
    const int x0 = WM_PAGE * 256;
    if (o->phase >= 0x80) { wily_part(o); return; }
    const uint8_t shot = R(O_INBOX + o->slot);           /* (what hit the capsule) */
    harmless(o); o->hidden = 1; en_hold(o, 0);
    if (b4w_moved_now(o)) return;
    if (o->phase == WS_INIT) {
        if (CAM_X != x0 || !b5w_player_free() || R(O_XPAGE) != WM_PAGE) return;
        for (int i = 0; i < 16; ++i) m[i] = 0;
        m[WM_ON] = WM_MAGIC; m[WM_LIT] = WM_LITALL;
        wm_set(WM_XH, 160 * 256); wm_set(WM_YH, -2 * 256);
        wm_go(o, WS_DROP);
        SOUND(0x0C);
        o->slot = b4w_to_slot8(o->slot);
        const char *e = getenv("MM6_WILY9_FORM");        /* QA: 2 without the skull, 3 the capsule */
        if (e && atoi(e) > 1) { wm_set(WM_YH, WM_GROUND * 256); wm_go(o, atoi(e) == 2 ? WS_BARE : WS_OUT); }
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;                    /* (the bar's byte: $FF empty) */
    const int t = o->timer++;
    if (o->timer > 250) o->timer = 250;
    const int hover = m[WM_T] % 12 < 8;
    switch (o->phase) {
    case WS_DROP:
        b2w_lock_input(1);
        if (t == 8 && mm6_music9_ready() && mm6_music9_song() != M9_LASTBOSS) SOUND(0x0C);
        if (wm_down(o)) wm_go(o, WS_LANDED);
        break;
    case WS_LANDED:
        b2w_lock_input(1);
        wm_quake(t, 0);
        if (t < 181) break;
        wm_go(o, WS_FILL);
        break;
    case WS_FILL: case WS_FILL3:
        if (o->phase == WS_FILL) b2w_lock_input(1);
        if (!t) b4w_start_bar(o);
        if (t % 4 == 0 && o->hp < 0x1B) { ++o->hp; SFX9(6, 0x31); }
        if (o->hp < 0x1B || t < 116) break;
        MTRACE("bar full\n");
        if (o->phase == WS_FILL3) { m[WM_LAST] = 0; wm_go(o, WS_FADE); break; }
        b2w_lock_input(0);
        child(o, x0 + WM_MID, 120, 0, WP_JAW); child(o, x0 + WM_MID, 120, 0, WP_BODY);
        wm_go(o, WS_HOVER);
        break;
    case WS_HOVER:
        if (o->hp < 0) { m[WM_PIC] = m[WM_JAW] = 0; wm_go(o, WS_LOSE1); return; }
        m[WM_PIC] = hover ? 2 : 0;
        if (!o->aux) { if (wm_up(o, WM_GROUND - 14)) { wm_next(o); o->vx = 0; } }   /* (24 px over the floor) */
        else if (o->aux == 1) { if (t >= 37) { wm_next(o); o->vx = 0x80; } }
        else {
            wm_walk(o->vx, 0, 255);
            const int x = wm_get(WM_XH);
            if (o->vx < 0 ? x < WM_MID * 256 : x > (WM_MID + 52) * 256) o->vx = -o->vx;
        }
        if (o->vy) {                                     /* the jaw: 1 opens, the egg, 17 frames later shut */
            m[WM_JAW] = o->vy <= 7 ? 4 : 6;
            if (o->vy == 8) { sound9(SE9_CANNON); child(o, x0 + (wm_get(WM_XH) >> 8) - 54, (wm_get(WM_YH) >> 8) - 54, 0, WP_EGG); }
            if (++o->vy > 18) o->vy = 0;
        } else { m[WM_JAW] = hover; if (o->aux && !wm_parts()) o->vy = 1; }
        wm_touch(o, 0);
        break;
    case WS_LOSE1: case WS_LOSE2: {
        static const int8_t k_one[5][2] = {{-44, -96}, {-25, -73}, {-72, -92}, {-29, -103}, {-54, -65}},
            k_two[8][2] = {{-46, -90}, {-20, -60}, {0, -50}, {-40, 0}, {44, -20}, {-35, -33}, {20, -64}, {-53, -82}};
        const int one = o->phase == WS_LOSE1, i = t / 17;
        if (t % 17) break;
        wm_boom(o, x0 + (wm_get(WM_XH) >> 8) + (one ? k_one : k_two)[i][0], (wm_get(WM_YH) >> 8) + (one ? k_one : k_two)[i][1]);
        if (i < (one ? 4 : 7)) break;
        wm_go(o, one ? WS_BARE : WS_OUT);
        break; }
    case WS_BARE:                                        /* the skull is gone; another bar */
        m[WM_PIC] = 1; m[WM_JAW] = 2;
        if (wm_get(WM_YH) < WM_GROUND * 256) wm_down(o);
        wm_touch(o, 1);
        if (t < 61) break;
        if (t == 61) { b4w_start_bar(o); child(o, x0 + WM_MID, 120, 0, WP_JAW); child(o, x0 + WM_MID, 120, 0, WP_BODY); }
        if (t % 4 == 0 && o->hp < 0x1B) { ++o->hp; SFX9(6, 0x31); }
        if (o->hp < 0x1B || t < 177) break;
        m[WM_LAST] = m[WM_RUN] = 0;
        wm_pick(o);
        break;
    case WS_WALK: case WS_CHARGE:
        if (o->hp < 0) { m[WM_PIC] = 1; m[WM_JAW] = 2; W(SHAKE_Y, 0); wm_go(o, WS_LOSE2); return; }
        wm_touch(o, 1);
        if (o->phase == WS_WALK) switch (o->aux) {
        case 0: case 6: if (wm_up(o, WM_MIDY)) wm_next(o); break;
        case 1: case 7:
            if (t < 20) break;
            wm_next(o); o->vx = 0; m[WM_ACC] = o->aux == 8 || player_x() >= x0 + (wm_get(WM_XH) >> 8);
            o->timer = 0;
            break;
        case 2: case 8: {
            const int x = wm_get(WM_XH) >> 8, v = o->vx + (m[WM_ACC] ? 0x10 : -0x10);
            wm_walk(o->vx, 0, 320);
            o->vx = v < -0x200 ? -0x200 : v > 0x200 ? 0x200 : v;
            const int now = wm_get(WM_XH), lo = (WM_MID - 58) * 256, hi = (WM_MID + 58) * 256;
            if (now < lo || now > hi) wm_set(WM_XH, now < lo ? lo : hi);
            if (o->aux == 8) { if (now >= hi) wm_next(o); break; }
            if (abs(v) > 0x200 || now < lo || now > hi) m[WM_ACC] = player_x() >= x0 + x;
            if (t >= 180) wm_next(o);
            break; }
        case 3: case 9: if (t >= 20) { wm_next(o); o->vy = 0; } break;
        case 4: case 10: if (wm_down(o)) wm_next(o); break;
        case 5: case 11:
            wm_quake(t, 1);
            if (t < 61) break;
            wm_next(o);
            if (o->aux == 6 && x0 + (wm_get(WM_XH) >> 8) > player_x()) o->aux = 12;
            break;
        default:
            if (t < 90) { if (o->vx != 1 && wm_fire(o, t, 1)) o->vx = 1; return; }
            wm_pick(o);
            return;
        } else switch (o->aux) {
        case 0: if (wm_up(o, WM_GROUND - 14)) wm_next(o); break;
        case 1: wm_walk(0x180, 0, 320); if (t >= 60) wm_next(o); break;
        case 2:
            if (t < 30) break;
            wm_walk(-0x280, WM_MID - 26, 320);
            if (wm_get(WM_XH) <= (WM_MID - 26) * 256) { wm_next(o); o->vx = 0; }
            break;
        default:
            m[WM_PIC] = hover ? 3 : 1;
            if (t < 90) { if (o->vx != 1 && wm_fire(o, t, 0)) o->vx = 1; return; }
            wm_pick(o);
            return;
        }
        {
            const int up = o->phase == WS_CHARGE || o->aux < 3 || (o->aux > 5 && o->aux < 9);
            m[WM_PIC] = up && hover ? 3 : 1; m[WM_JAW] = up && hover ? 3 : 2;
        }
        break;
    case WS_OUT: {                                       /* the capsule: up and out, 30 frames, down at the right */
        const int y = wm_get(WM_YH);
        if (!t && !o->aux) {
            m[WM_PIC] = WM_CAPSULE | 1; o->aux = 1;
            wm_set(WM_XH, wm_get(WM_XH) - 36 * 256); wm_set(WM_YH, y - 80 * 256);
            break;
        }
        m[WM_PIC] = WM_CAPSULE | (1 + m[WM_T] / 10 % 2);
        if (o->aux == 1) { if (y > -48 * 256) wm_set(WM_YH, y - 0x380); else wm_next(o); break; }
        if (o->aux == 2) { if (t >= 30) { wm_set(WM_XH, (WM_MID + 80) * 256 - 2); wm_next(o); } break; }
        wm_set(WM_YH, y + 0x380);
        if (y + 0x380 <= (WM_MIDY - 64) * 256) break;
        wm_set(WM_YH, (WM_MIDY - 64) * 256); m[WM_PLACE] = 4;
        wm_go(o, WS_FILL3);
        break; }
    case WS_FADE:                                        /* MM9's moves: 6 only another place, 7 pairs, 8 the large one */
        m[WM_PIC] = WM_CAPSULE;
        if (!o->aux) { m[WM_LIT] = (uint8_t)(t >= 20 ? 0 : WM_LITALL - t / 5); if (t >= 20) wm_next(o); if (t < 12) goto there; break; }
        if (o->aux == 1) {
            if (t < 61) break;
            int q = chance(o) % 20, c, r;                   /* (the next one that is not beside the last) */
            do { c = q % 5; r = q / 5; q = (q + 7) % 20; } while (abs(c - m[WM_PLACE] % 8) <= 1 && abs(r - m[WM_PLACE] / 8) <= 1);
            m[WM_PLACE] = (uint8_t)(r * 8 + c);
            MTRACE("place %d %d\n", c, r);
            wm_set(WM_XH, (WM_MID - 80 + 32 * c) * 256); wm_set(WM_YH, (WM_MIDY - 64 + 32 * r) * 256);
            wm_next(o);
            break;
        }
        m[WM_LIT] = (uint8_t)(t >= 15 ? WM_LITALL : 1 + t / 5);
        if (t >= 20) {
            static const uint8_t k_what[16] = {6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 8, 8, 8, 8, 8, 8};
            int q = chance(o), what;
            do what = k_what[q++ & 15]; while (what == m[WM_LAST]);
            m[WM_LAST] = (uint8_t)what; m[WM_COL] = m[WM_DIR] = 0;
            wm_go(o, what == 6 ? WS_FADE : what == 7 ? WS_PAIRS : WS_LARGE);
        }
        break;
    case WS_PAIRS: case WS_LARGE: {
        const int x = x0 + (wm_get(WM_XH) >> 8), y = (wm_get(WM_YH) >> 8) + 16;
        m[WM_PIC] = WM_CAPSULE | (1 + m[WM_T] / 10 % 2);
        if (o->phase == WS_LARGE) { if (!t) child(o, x, y, 0, WP_LARGE); }
        else if (t < 33 && t % 11 == 0) {
            for (int i = 0; i < 2; ++i) { const int s = child(o, x, y, 0, WP_BALL); if (s >= 0) W(O_AUX + s, i ? 4 : t / 11); }
            sound9(0x59);
        }
        if (t >= 93 && !wm_parts()) { wm_go(o, WS_FADE); break; }
        goto there; }
    default:                                             /* WS_FLED: Wily runs */
    out:
        if (!o->aux) { const int s = child(o, px(o->x), px(o->y), 0, WP_WILY); if (s >= 0) { en_set_speed(s, 0, -0x600); o->aux = 1; } }   /* (no slot free: the next frame) */
        break;
    there:                                               /* the capsule can be hit and hurts */
        o->x = (x0 + (wm_get(WM_XH) >> 8) + 1) * 256; o->y = ((wm_get(WM_YH) >> 8) + 6) * 256;
        box(o, 1, 4, 42, 27); W(O_INBOX + o->slot, shot);
        { const int hp = wm_hit(o, 57, 3); if (hp >= 0) o->hp = hp - 1; else o->hp = (int8_t)R(O_HP + 8); }
        if (o->hp >= 0) break;
        wm_boom(o, px(o->x), px(o->y));
        W(0x0642, 0); m[WM_LIT] = 0; harmless(o);
        wm_go(o, WS_FLED);
        goto out;
    }
}

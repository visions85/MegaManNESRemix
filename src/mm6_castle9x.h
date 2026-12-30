/* [MM9] What only Wily's castle has; included by mm6_enemies9x.c after mm6_robots9x.h. Numbers are MM9's (DOL): police robot
 * $80266FF0; the rest from the master table $80280390. "Weapon kind" below is the number MM9's attacks carry. */

/* Police robot: behind its shield (what comes from the front bounces) until it is shot at; drives 60 frames at $C0 towards
 * Mega Man, waits, and goes home at $40. With him within 40 px, or behind it, it drops the shield on him (damage 5) and
 * from then on throws a ball at him every 60 frames, turning when he is behind it. aux = its placement, vy = tick. */
enum { GU_INIT, GU_WATCH, GU_ALERT, GU_DRIVE, GU_STOP, GU_BACK, GU_HOME, GU_SHAKE, GU_DROP, GU_AIM, GU_THROW, GU_TURN, GU_BALL = 0x80, GU_FLY };
static void police(Obj *o, int phase) { o->phase = phase; o->timer = 0; }
static void ai_police(Obj *o)
{
    if (o->phase >= GU_BALL) {
        if (o->phase == GU_BALL) {                       /* comes down to its height where he is */
            int sx = px(o->x), hx = player_x(), v = (hx + (sx >= hx ? 4 : -4) - sx) * 256 * 0x60 / (2 * 0x400);
            o->vx = v > 0x400 ? 0x400 : v < -0x400 ? -0x400 : v; o->vy = -0x400; o->phase = GU_FLY;
        }
        shot_box(o, 4, 8, 8); en_hold(o, 13);
        en_move_free(o); o->vy += 0x60;
        return;
    }
    if (o->phase == GU_INIT) {
        int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = i; settle(o); en_face_player(o); police(o, GU_WATCH);
    }
    const int dir = o->right ? 1 : -1, d = (player_x() - px(o->x)) * dir, front = d > 0, shield = o->phase <= GU_SHAKE;
    const int shot = R(O_INBOX + o->slot), hit = shot && shot != 0x20 && shot != 0x30 && shot != 0x40;
    en_pierce(o);
    if (en_take_hits(o) == 2) return;
    box(o, shield && front ? 6 : 1, 5, shield ? 36 : 26, 36);
    const int t = ++o->timer;
    switch (o->phase) {
    case GU_WATCH:
        en_hold(o, (t - 1) % 120 / 60);
        if (t == 120) o->timer = 0;
        if (hit) police(o, GU_ALERT);
        break;
    case GU_ALERT:
        en_hold(o, 2);
        if (t == 30) police(o, front ? GU_DRIVE : GU_DROP);
        break;
    case GU_DRIVE: {
        int side = px(o->x) + 24 * dir;
        en_hold(o, (t - 1) / 5 & 1 ? 2 : 3);
        if (front && d <= 40) { police(o, GU_SHAKE); break; }
        if (t == 60 || wall(o, side, feet(o) - 1) || !wall(o, side, feet(o) + 1)) { police(o, GU_STOP); break; }
        o->x += 0xC0 * dir;
        break; }
    case GU_STOP:
        en_hold(o, 2);
        if (front && d <= 40) police(o, GU_SHAKE);
        else if (t == 60) police(o, GU_BACK);
        break;
    case GU_BACK: {
        const Mm2Obj *b = place_of(o, o->aux);
        int32_t home = (b->screen * 256 + b->x) * 256;
        en_hold(o, (t - 1) / 7 & 1 ? 2 : 3);
        if (t == 14) o->timer = 0;
        if (hit) { police(o, GU_ALERT); break; }
        if (abs(o->x - home) <= 0x40) { o->x = home; police(o, GU_HOME); break; }
        o->x += o->x < home ? 0x40 : -0x40;
        break; }
    case GU_HOME:
        en_hold(o, 2);
        if (t == 60) police(o, GU_WATCH);
        break;
    case GU_SHAKE:
        en_hold(o, 4 + ((t - 1) / 3 & 1));
        if (t == 30) police(o, GU_DROP);
        break;
    case GU_DROP:
        en_hold(o, t <= 9 ? 6 + (t - 1) / 3 : 9);
        if (t > 3 && t <= 6 && front) box(o, 1, 5, 96, 32);   /* the shield comes down */
        if (t == 40) police(o, GU_AIM);
        break;
    case GU_AIM:
        en_hold(o, 11);
        if (!front) police(o, GU_TURN);
        else if (t == 60) { police(o, GU_THROW); child(o, px(o->x) + 4 * dir, feet(o) - 30, o->right, GU_BALL); }
        break;
    case GU_THROW:
        en_hold(o, 12);
        if (t == 16) police(o, GU_AIM);
        break;
    default:
        en_hold(o, 14);
        if (t == 6) { o->right = !o->right; police(o, GU_AIM); }
    }
}

/* Propeller platforms (ids $01050Fnn): the Tornado Blow (weapon kind 5) lifts them, $200 a frame at most (2 more each frame), to
 * 48 + 16 nn px above their place; 300 frames after it they sink as slowly as they rose. aux = the placement, vx = frames left,
 * vy = speed, timer = the blades' clock: period << 4 | frames to the next picture; hp = the picture. */
enum { PR_INIT, PR_REST, PR_RISE, PR_SINK };
static void ai_propeller(Obj *o)
{
    if (o->phase == PR_INIT) {
        int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = i; o->phase = PR_REST; o->timer = 12 << 4 | 12; o->hp = 0; o->y += 20 * 256;
    }
    const Mm2Obj *b = place_of(o, o->aux);
    const int32_t home = (b->y + 20) * 256, top = home - (48 + 16 * param(o, o->aux)) * 256, x0 = o->x, y0 = o->y;
    const int ride = en_rider(o);
    W(O_INBOX + o->slot, 0);
    if (mm6_wpn9_tornado_age() == 8 && px(o->x) > CAM_X - 24 && px(o->x) < CAM_X + 280) {
        if (o->phase == PR_REST) o->timer = 12 << 4 | 12;
        if (o->phase != PR_RISE) o->vy = 0;
        o->phase = PR_RISE; o->vx = 300;
    }
    if (o->phase == PR_RISE) {
        if ((o->vy -= 2) < -0x200) o->vy = -0x200;
        if ((o->y += o->vy) < top) { o->y = top; }
        if (!--o->vx) { o->phase = PR_SINK; o->vy = 0; }
    } else if (o->phase == PR_SINK) {
        if ((o->vy += 2) > 0x200) o->vy = 0x200;
        if ((o->y += o->vy) >= home) { o->y = home; o->vy = 0; if (!o->hp) o->phase = PR_REST; }
    }
    if (o->phase != PR_REST) {
        int every = o->timer >> 4, left = (o->timer & 15) - 1;
        if (left <= 0) {
            o->hp = !o->hp;
            every += o->phase == PR_RISE ? -2 : 1;
            left = every = every < 1 ? 1 : every > 12 ? 12 : every;
        }
        o->timer = every << 4 | left;
    }
    solid_box(o, 0x50, 48, 24); o->hidden = 0;
    en_hold(o, o->hp != 0);
    en_carry(o, ride, x0, y0);
}

/* Blocks only the Laser Trident (kind 6) breaks: 2 x 2 cells of the map (mm6_crossover9.c), no picture of their own. */
static void ai_brick(Obj *o)
{
    harmless(o); o->hidden = 1; en_hold(o, 0);
    if (!o->phase) { int i = placed(o); if (i < 0) { o->fate = 2; return; } o->aux = i; o->phase = 1; }
    const Mm2Obj *b = place_of(o, o->aux);
    const int x = b->screen * 256 + (b->x & ~15), y = b->y & ~15;
    if (mm6_crossover_switch_at(o->stage, x, y, M9_SW_BLOCK) < 0) { o->fate = 2; return; }      /* (broken before) */
    if (mm6_wpn_shot_in(56, x, y, x + 32, y + 32) < 0) return;
    for (int i = 0; i < 4; ++i) {
        int c = mm6_crossover_switch_at(o->stage, x + 16 * (i & 1), y + 16 * (i >> 1), M9_SW_BLOCK);
        if (c >= 0) mm6_crossover_switch(o->stage, c);
    }
    o->x = (x + 16) * 256; o->y = (y + 16) * 256; o->hidden = 0;
    SFX9(SE9_EXPLOSION, 0x35);
    o->fate = 5;
}

/* Painting robots (ids $01021Dnn, Wily 2): one flies in from the left at $200, stops 90 frames over each of its places, where it
 * draws floor that is none, and leaves. aux = the placement, vx = its next place, timer = the wait. */
enum { FA_INIT, FA_FLY, FA_PAINT };
static void ai_painter(Obj *o)
{
    if (o->phase == FA_INIT) {
        int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = i; o->phase = FA_FLY; o->x = (CAM_X - 20) * 256;
    }
    const Mm2Obj *b = place_of(o, o->aux);
    const Mm9Paint *p = mm6x9_paint(param(o, o->aux), o->vx);
    o->right = 0;
    box(o, 1, 2, 29, 20);
    if (en_take_hits(o) == 2) return;
    if (o->phase == FA_FLY) {
        en_hold(o, 2);
        o->x += 0x200;
        if (p) {
            int x = b->screen * 256 + (p->x & 15) * 16, at = x + 8 * p->n;
            if (px(o->x) < at) return;
            o->x = at * 256; o->phase = FA_PAINT; o->timer = 90;
            for (int i = 0; i < p->n; ++i) {
                int c = mm6_crossover_switch_at(o->stage, x + 16 * i, (p->y % 14 + 1) * 16, M9_SW_PAINT);
                if (c >= 0) mm6_crossover_switch(o->stage, c);
            }
        } else if (px(o->x) > CAM_X + 276) o->fate = 2;
        return;
    }
    en_hold(o, (90 - o->timer) / 6 & 1);
    if (!--o->timer) { o->phase = FA_FLY; ++o->vx; }
}

/* Beams (Wily 4): from the floor under the placement straight up, 16 px more each frame, to what is solid: the map or a block of
 * the Concrete Shot, from which it grows again when that is gone. Damage 4. One object: it stands where Mega Man is beside the
 * beam; the picture is draw_beams'. aux = the placement, vx = the floor's y, vy = its length in pieces. */
enum { HOT_PIECE = 16 };
static void ai_beam(Obj *o)
{
    W(O_INBOX + o->slot, 0);
    if (!o->phase) {
        int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        int y = px(o->y) & ~15;
        while (y < 240 && !wall(o, px(o->x), y)) y += 16;
        o->aux = i; o->phase = 1; o->vx = y; o->vy = 0;
    }
    const Mm2Obj *b = place_of(o, o->aux);
    const int x = b->screen * 256 + b->x;
    int n = 0, hx, hy;
    for (; n <= o->vy && n < 15; ++n) {
        int y = o->vx - HOT_PIECE * (n + 1), stop = y < 0 || wall(o, x, y + 8);
        for (int s = FIRST_SLOT; s <= LAST_SLOT && !stop; ++s)
            stop = s != o->slot && R(O_TYPE + s) && R(O_CLASS + s) == 0x50 && abs(px(en_get_x(s)) - x) < 10 && abs(px(en_get_y(s)) - y - 8) < 15;
        if (stop) break;
    }
    o->vy = n;
    en_player_pos(&hx, &hy);
    const int top = o->vx - HOT_PIECE * n;
    o->x = x * 256; o->y = (hy < top + 8 ? top + 8 : hy > o->vx - 8 ? o->vx - 8 : hy) * 256;
    o->hidden = 1; o->right = 0; en_hold(o, 0);
    if (n) box(o, 0xD, 4, 5, 16); else o->cls = 0;
}
static void draw_beams(int s)
{
    static const uint8_t seq[4] = {0, 1, 2, 1};
    const int cam = R(0x57) << 8 | R(0x56);
    for (int slot = FIRST_SLOT; slot <= LAST_SLOT; ++slot) {
        if (en_slot_kind(slot) != T_BEAM || !R(O_PHASE + slot) || R(O_AUX + slot) >= s_st[s].def.nobj) continue;
        const Mm2Obj *b = &s_st[s].obj[R(O_AUX + slot)];
        const Mm2Frame *fr = NULL;
        for (int i = 0; i < s_st[s].def.nkinds && !fr; ++i) {
            const Mm2Kind *kd = &s_kind[s_st[s].kind[i] - MM6_EN9X_KBASE];
            if (kd->type == T_BEAM) fr = &s_frame[kd->frame - MM6_EN9X_FBASE + seq[R(0xF3) / 3 & 3]];
        }
        const int n = R(O_VYSUB + slot), y0 = R(O_VXSUB + slot);
        for (int i = 0; fr && i < n; ++i)
            for (unsigned q = 0; q < fr->n; ++q) {
                const Mm2Spr *p = &s_spr[fr->spr - MM6_EN9X_SBASE + q];
                int x = b->screen * 256 + b->x + p->x - cam, y = y0 - HOT_PIECE * i + p->y - 1, o = R(0x8C);
                if (x < 0 || x > 255 || y < 0 || y >= 240) continue;
                if (o >= 0xFC) return;
                W(0x0200 + o, (uint8_t)y); W(0x0201 + o, p->chr); W(0x0202 + o, p->attr); W(0x0203 + o, (uint8_t)x);
                W(0x8C, o + 4);
            }
    }
}

/* Lava across a room (ids $010506xx, Wily 1): the fall's times (32 frames of warning, 120 of lava, 60 of rest; $4C0 a frame), 32
 * px high, from one wall to the other; touching it kills. The first time after 40 frames, 150 ($0A) or 210 ($0B). The Concrete
 * Shot (kind 8) turns it to stone for 180 frames, its time standing still: floor; the Laser Trident breaks the stone. Drawn into
 * the background where that is empty (mm6x9_flow). aux = the placement, vx = the time, timer = frames of stone left,
 * phase 2 = cells to put back, 3 = broken. Stone: the object is the piece of floor Mega Man is over. */
enum { FL_BANG = 0x80 };
static void draw_flow(const Obj *o, int top, int a, int b, int left, int tail, int row)
{
    const Mm9Flow *f = mm6x9_flow();
    const int s = mm6x_x9_stage(o->stage), page = a >> 8;
    a &= ~7; b &= ~7;
    for (int r = top >> 4; r <= (top + 31) >> 4; ++r)
        for (int c = 0; c < 16; ++c) {
            uint8_t t[4], pal;
            int any = 0;
            if (mm6x9_cell(s, page, c, r, t, &pal) < 0 || t[0] | t[1] | t[2] | t[3]) continue;
            for (int q = 0; q < 4; ++q) {
                int x = page * 256 + c * 16 + 8 * (q & 1), k = (r * 16 + 8 * (q >> 1) - top) / 8;
                if (r * 16 + 8 * (q >> 1) < top || k > 3 || x < a || x >= b) continue;
                int first = x == a, last = x == b - 8, head = left ? first : last, end = tail && (left ? last : first);
                t[q] = head ? f->front[left][k] : end ? f->back[left][k] : f->body[k]; any = 1;
            }
            en_put_cell(page * 256 + c * 16, r * 16, t, any ? row : pal);
        }
}
static void ai_flow(Obj *o)
{
    W(O_INBOX + o->slot, 0);
    if (o->phase == FL_BANG) { harmless(o); o->hidden = 1; en_hold(o, 0); o->fate = 5; return; }
    if (!o->phase) {
        int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        int n = param(o, i) & 15;
        o->aux = i; o->phase = 1; o->vx = n == 10 ? -150 : n == 11 ? -210 : -40;
    }
    const Mm2Obj *b = place_of(o, o->aux);
    const int left = b->x >= 128, page = b->screen * 256, top = b->y - 16;
    const int from = page + (left ? b->x - 16 : b->x + 8), way = left ? from - page - 16 : page + 240 - from;
    int x0 = 0, x1 = 0, t = o->vx;
    if (!o->timer && ++o->vx == LV_WARN + LV_POUR + LV_WAIT) o->vx = 0;
    if (t >= LV_WARN) {
        const int pour = t < LV_WARN + LV_POUR;
        int went = (pour ? t - LV_WARN + 1 : t - LV_WARN - LV_POUR) * LV_SPEED >> 8;
        if (went > way) went = way;
        if (pour) x1 = went; else { x0 = went; x1 = way; }
        if (t == LV_WARN && !o->timer) SFX9(SE9_LAVA, 0x3B);
    }
    if (o->phase == 3) {                                 /* broken: its time goes on unseen, the rest of the stone's 180 frames too */
        if (o->timer) --o->timer;
        if (o->vx == 0) o->phase = 1;
        x0 = x1 = 0;
    }
    o->cls = 0; o->right = 0;
    o->hidden = t < 0 || t >= LV_WARN || o->timer;
    o->x = (page + b->x + (left ? -4 : 4)) * 256; o->y = b->y * 256;
    en_hold(o, t >> 2 & 1);
    if (x1 - x0 < 8) {
        if (o->phase == 2) { draw_flow(o, top, page, page, left, 0, 0); o->phase = 1; }
        if (o->phase != 3) o->timer = 0;
        return;
    }
    const int a = left ? from - x1 : from + x0, e = left ? from - x0 : from + x1;
    int hx, hy;
    if (!o->timer) {
        int shot = mm6_wpn_shot_in(50, a, top, e, top + 32);
        if (shot >= 0) { mm6_wpn_shot_end(shot); SFX9(SE9_CONGEAL, 0x3B); o->timer = 181; }
        else MM6_EACH_PLAYER if (en_player_pos(&hx, &hy), pl_alive() && hx + 8 > a + 4 && hx - 8 < e - 4 && hy + HEAD > top + 4 && hy - HEAD < top + 28) W(O_HP, 0x80);   /* MM6 runs his death */
    } else if (mm6_wpn_shot_in(56, a, top, e, top + 32) >= 0) {
        SFX9(SE9_EXPLOSION, 0x35);
        draw_flow(o, top, page, page, left, 0, 0);
        for (int x = a + 24; x < e; x += 48) child(o, x, top + 16, 0, FL_BANG);
        o->phase = 3;
        return;
    }
    int stone = 0;
    if (o->timer) {
        --o->timer;
        stone = o->timer > 60 || o->timer / 3 & 1;
        if (e - a >= 32) {
            en_player_pos(&hx, &hy);
            o->x = (hx < a + 16 ? a + 16 : hx > e - 16 ? e - 16 : hx) * 256; o->y = (top + 16) * 256;
            solid_box(o, 0x50, 32, 32);
        }
    }
    draw_flow(o, top, a, e, left, x0 > 0, stone ? 0 : MM9_FLOW_ROW);
    o->phase = 2;
}

/* The teleporters' lights (Wily 4, $800D3B44): 40 px above the floor, 4 frames out, 5 on. Who may go where: mm6_wily9h.c */
static void ai_gate(Obj *o)
{
    W(O_INBOX + o->slot, 0);
    if (!o->phase) { o->phase = 1; o->vx = px(o->x) & 0xF0; o->vy = (px(o->y) - 16) & 0xF0; o->timer = 0; }
    o->cls = 0; o->right = 0;
    o->x = ((px(o->x) & ~255) + o->vx) * 256; o->y = (o->vy + 16 - 40) * 256;
    o->timer = o->timer >= 8 ? 0 : o->timer + 1;
    o->hidden = o->timer < 4 || !mm6_wily9h_gate(o->vx, o->vy);
    en_hold(o, 0);
}

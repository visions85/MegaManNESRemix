/* [MM10] Sheep Man's stage: its enemies and gimmicks (read five times by mm6_enemies9x.c: mm6_e10_all.h). */
#ifdef E10_ENUM
       T_BOONE10, T_RUN10, T_STAND10, T_STAND10L, T_RIDE10, T_HEAD10, T_PARTS10, T_MOUSE10,
#endif
#ifdef E10_MAPS
    {T_BOONE10, 0, {0, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 14, 15}},   /* (1, its black outline: EXTRA COLOURS') */
#endif
#ifdef E10_ROWS
    /* Sheep Man's stage (mm6_e10_sheep.h) */
    {M10(0x01050800u), T_BOONE10, 16, 16, 0x20, "MM10 appearing block", 0x7F, 0, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},   /* (01050800-3: type_of) */
    {M10(0x01051603u), T_RUN10, 64, 14, 0x68, "MM10 treadmill", 0x7F, 0, 7, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x01051604u), T_RUN10, 64, 14, 0x68, "MM10 treadmill", 0x7F, 0, 7, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x01051605u), T_RUN10, 64, 14, 0x68, "MM10 treadmill", 0x7F, 0, 7, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x01051600u), T_STAND10, 26, 8, 0x68, "MM10 fold-out step (right)", 0x7F, 0, 5, {1, 0, 0, 1}, 0, 0, -1, 0},
    {M10(0x01051601u), T_STAND10L, 26, 8, 0x68, "MM10 fold-out step (left)", 0x7F, 0, 5, {1, 0, 0, 1}, 0, 0, -1, 0},
    {M10(0x01021800u), T_RIDE10, 18, 14, 0x36, "MM10 segment tower", 4, 2, -4, {0, 0, 0, 2 | OWN}, 0xC0, 0, -1, 0},   /* (01021800-3: type_of) */
    {M10(0x01022200u), T_HEAD10, 22, 24, 0x45, "MM10 joining head", 3, 2, -23, {0, 0, 1, 2 | OWN}, 0x13F807E3, 0, 0, 26},   /* (01022200 / 1) */
    {M10(0x01041300u), T_PARTS10, 16, 8, 0x45, "MM10 parts on the floor", 0x7F, 0, 0, {0, 0, 1, 2 | OWN}, 0, 0, -1, 0},   /* (01041300 A / 1 B) */
    {M10(0x01022100u), T_MOUSE10, 14, 26, 0x42, "MM10 mouse pointer", 3, 2, 0, {1, 0, 0, 2 | OWN}, 0, 0, -1, 0},   /* (01022100-2) */
#endif
#ifdef E10_CASES
    case T_BOONE10: return ai_boone10;
    case T_RUN10: return ai_run10;
    case T_STAND10: case T_STAND10L: return ai_stand10;
    case T_RIDE10: return ai_ride10;
    case T_HEAD10: return ai_head10;
    case T_PARTS10: return ai_parts10;
    case T_MOUSE10: return ai_mouse10;
#endif
#ifdef E10_TICK
    case 4: tick_sheep(k); break;
#endif
#ifdef E10_CODE
/* The blocks that vanish (CYBER_SPEACE_SET 01050D00-3D; class $802F9880, init $800D932C). 33 sets, each a group of coloured blocks of
 * the map (and the hazards among them) with one to five trigger boxes on their tops ($803005D8; the cells: k_cyber in
 * mm6_crossover9.c). Mega Man standing on one ($800D9264: on the ground, his feet within 4 px of the box) starts it, for good, with
 * sound $B9. 90 frames ($8067ACA8, the same on every difficulty), n left: the whole set blinks white every d frames (n % d == 0), d =
 * n / 10 - 1 but at least 3, and all the last 5 ($800D974C); then it is gone, all at once, and the wall behind shows. It stays gone,
 * whatever scrolls, until he dies ($800D9668). MM10 has an object a set; here their cells are switch cells of the terrain and this
 * runs them from the stage's tick.
 * Stage RAM: CY_N sets that are on their way: the set + 1, the frames left; then the treadmills' bytes. */
enum { CY_FRAMES = 90, CY_N = 6, CY_GONE = 0xFF };       /* CY_GONE: gone the frame before */
static int cyber_lit(int n) { const int d = n / 10 - 1 > 3 ? n / 10 - 1 : 3; return n < 5 || n % d == 0; }
/* the set's cells in the two pages that can be in view: op 0 as they are, 1 white, 2 gone, 3 are any still there? */
static int cyber_cells(int k, int set, int op)
{
    const int s = mm6x_x9_stage(k), page = R(0x57);
    int any = 0;
    for (int p = page; p < page + 2 && p < mm6_crossover_pages(k); ++p)
        for (int i = 16; i < 240; ++i) {
            const int x = p * 256 + (i & 15) * 16, y = i & 0xF0;
            int on = 0;
            const int c = mm6_crossover_cell_at(k, x, y, M10_SW_CYBER + set, &on);
            if (c < 0 || on) continue;
            uint8_t t[4], pal;
            const int a = mm6x9_cell(s, p, i & 15, i >> 4, t, &pal);
            any = 1;
            if (op == 2) mm6_crossover_switch(k, c);
            else if (op < 2 && a & 1) en_put_cell(x, y, op ? mm6x10_cyber_flash(s, a == M9_SPIKE) : t, pal);   /* (not the shadow under it) */
        }
    return any;
}
/* The frame after a set has gone its cells' wall once more: a column that came into the picture in that very frame had been made before. */
static void cyber_behind(int k, int set)
{
    const int s = mm6x_x9_stage(k), page = R(0x57);
    for (int p = page; p < page + 2 && p < mm6_crossover_pages(k); ++p)
        for (int i = 16; i < 240; ++i) {
            const int x = p * 256 + (i & 15) * 16, y = i & 0xF0;
            int on = 0;
            uint8_t t[4], pal;
            if (mm6_crossover_cell_at(k, x, y, M10_SW_CYBER + set, &on) >= 0 && on && mm6x9_alt(s, p, i & 15, i >> 4, t, &pal)) en_put_cell(x, y, t, pal);
        }
}
/* For the sides of a wide picture, which come from the stage's data (mm6_world.c): the cell is white now, *pal its colours; page -1: is any? */
int mm6_en9x_lit(int k, int page, int x16, int y16, uint8_t t[4], uint8_t *pal)
{
    const int s = mm6x_x9_stage(k);
    if ((s != MM6X_X9_MM10 + 4 && s != MM6X_X9_MM10 + 8) || !s_st[s].ok || !pl_alive() || (s == MM6X_X9_MM10 + 4 && master_alive(T_SHEEP10))) return 0;
    const uint8_t *m = sram();
    const int g = page < 0 ? 0 : mm6x9_switch(s, page, x16, y16) - M10_SW_CYBER + 1;
    for (int i = 0; i < CY_N && g >= 0; ++i) {
        const int n = m[2 * i + 1] == CY_GONE ? 0 : m[2 * i + 1] + 1;       /* (the console's 256 px show the frame before) */
        if (!m[2 * i] || (page >= 0 && m[2 * i] != g) || n >= CY_FRAMES || !cyber_lit(n)) continue;
        if (page < 0) return 1;
        const int a = mm6x9_cell(s, page, x16, y16, t, pal);
        if (!(a & 1)) return 0;                          /* (the shadow under it) */
        memcpy(t, mm6x10_cyber_flash(s, a == M9_SPIKE), 4);
        return 1;
    }
    return 0;
}
static void cyber_tick(int k)
{
    uint8_t *m = sram();
    const int s = mm6x_x9_stage(k);
    if (!pl_alive()) {                                   /* all of them back: their $0340 bits, not drawn before the restart */
        for (int i = 0; i < 2 * CY_N; ++i) m[i] = 0;
        for (int p = 0; p < mm6_crossover_pages(k); ++p)
            for (int i = 16; i < 240; ++i) {
                if (mm6x9_switch(s, p, i & 15, i >> 4) < M10_SW_CYBER) continue;
                const int id = mm6_crossover_switch_id(k, p, i & 15, i >> 4);
                if (id >= 0) W(0x340 + (id >> 3), R(0x340 + (id >> 3)) & ~(1 << (id & 7)));
            }
        return;
    }
    for (int i = 0; i < CY_N; ++i) {
        uint8_t *e = &m[2 * i];
        if (!e[0]) continue;
        const int set = e[0] - 1, was = e[1] < CY_FRAMES && cyber_lit(e[1]);
        if (e[1] == CY_GONE) { cyber_behind(k, set); e[0] = e[1] = 0; continue; }
        if (!e[1]) { cyber_cells(k, set, 0); cyber_cells(k, set, 2); mm6_crossover_switch_group(k, M10_SW_CYBER + set); e[1] = CY_GONE; continue; }
        const int lit = cyber_lit(--e[1]);
        if (lit != was) cyber_cells(k, set, lit);
    }
    if (R(O_TYPE) == 3 || R(0x94) > 2 || R(O_YPAGE) || R(0x58)) return;   /* (the beam;) not on the ground; a room change */
    int x, y; en_player_pos(&x, &y);
    for (int i = 0; mm6x10_cyber(s, i); ++i) {
        const Mm10Cyber *c = mm6x10_cyber(s, i);
        const int p = mm6x9_page_of(s, c->x0 >> 4, c->y / 14), x0 = p * 256 + (c->x0 & 15) * 16, x1 = x0 + (c->x1 - c->x0) * 16;
        if (p < 0 || abs(y + HEAD - (c->y % 14 + 1) * 16) > 4 || x + 8 <= x0 + 4 || x - 8 >= x1 - 4) continue;
        int f = -1, busy = 0;
        for (int q = 0; q < CY_N; ++q) { if (m[2 * q] == c->set + 1) busy = 1; else if (!m[2 * q]) f = q; }
        if (busy || f < 0 || mm6x_group_on(k, M10_SW_CYBER + c->set)) continue;
        m[2 * f] = (uint8_t)(c->set + 1); m[2 * f + 1] = CY_FRAMES;
        SND10(SE10_CYBER);
        if (en_trace()) fprintf(stderr, "[sheep] set %02X stepped on\n", c->set);
    }
}
/* the treadmills and their steps (ai_run10, below): the area's power left, 1 = one runs / 2 = it has given power, frames since the last did */
enum { RN_POWER = 12, RN_ON, RN_AGE };
static void run_tick(void)
{
    uint8_t *m = sram();
    if (!pl_alive()) { m[RN_POWER] = m[RN_ON] = m[RN_AGE] = 0; return; }
    if (m[RN_AGE]) --m[RN_AGE]; else m[RN_ON] = 0;
    if (!(m[RN_ON] & 2) && m[RN_POWER]) --m[RN_POWER];
}
static void tick_sheep(int k)
{
    if (!s_st[mm6x_x9_stage(k)].ok) return;
    if (pl_alive() && master_alive(T_SHEEP10)) return;    /* the stage RAM is Sheep Man's (mm6_b10_sheep.h) */
    cyber_tick(k);
    run_tick();
}

/* Blocks that come and go (BOONE_BLOCK 01050800-3; class $802F6160, set $20). Block n is there for 128 frames from frame 64 n of every
 * 256 ($800BE374), with sound $AF; it comes with motion 1 (frames 1 0 2 3 4, 5 8 3 6 3 ticks), then frame 0. */
static void bulb_step(Obj *o);                            /* mm6_e10_mini.h: four of them are the light bulb's */
static void ai_boone10(Obj *o)
{
    if (o->phase >= 0x80) { bulb_step(o); return; }
    if (!o->phase) { const int i = placed(o); if (i < 0) { o->fate = 2; return; } o->aux = param(o, i) % 5; o->phase = 1; }
    const int t = (R(0xF3) - 64 * o->aux) & 255;
    W(O_INBOX + o->slot, 0);
    o->hidden = t >= 128;
    if (o->hidden) { o->cls = 0; return; }
    if (!t && px(o->x) > CAM_X - 8 && px(o->x) < CAM_X + 264) SFX10(SE10_BOONE, SE9_APPEAR_BLOCK, 0x3B);
    solid_box(o, 0x50, 16, 16);
    en_hold(o, t < 5 ? 1 : t < 13 ? 0 : t < 16 ? 2 : t < 22 ? 3 : t < 25 ? 4 : 0);
}

/* A belt he runs on carries him back as fast as he runs, so that he stays where he is. MM10 has $160 for both; MM6's Mega Man (Proto Man
 * and Bass too) runs at $14C, and with $160 he slid off the belt's end behind him, 5 px a second. */
enum { BELT_SPEED = 0x14C };
/* Treadmill (RUNNER_1-3 01051603-5; class $8030ABE0, set $68) and its fold-out steps (01051600 out to the right, 01 to the left).
 * Mega Man walking on it (within 32 px across, 8 px up or down; $801083A4) runs it: it carries him back at $100, then $160 a frame,
 * from the 6th frame on (at once if he slid onto it; $801085BC), and its picture steps (frames 0-2) every 10 frames, then one
 * frame sooner at each step, down to 3. After 60 / 90 / 120 frames the area has power for $40 / $70 / $A0 frames (Normal,
 * $8067B308). He stops or turns: it runs down ($80108AFC), each step pushing $300 / its frames, a frame longer at each picture.
 * The area's steps ($80108CE8) hang down (frame 3); while one runs they blink (frame 4, 10 frames each); with power they fold out,
 * solid ($80108D78, sound $BE), and their light shows it: frame $F - 10 * power / $A0, blinking (frame $10) from $C on, and at 0 they
 * hang again. MM10 keeps the power for each area ($8030ABA0); only one is ever near, so here it is one set of bytes.
 * The belt is in the map as well, of solid blocks: he stands on those, and this is their picture, right over them: RUN_DOWN px lower than
 * its row in the table above puts it (which is in the cartridge image: another number there, and no older F7 state loads).
 * Treadmill: phase 1 + state; timer the frames; aux the picture | the step's length << 2; hp the step's frames; vx the way he runs; vy the push. */
enum { RUN_DOWN = 6 };
static void ai_run10(Obj *o)
{
    uint8_t *m = sram();
    int x, y; en_player_pos(&x, &y);
    if (!o->phase) o->y += RUN_DOWN * 256;
    const int st = R(0x94), dir = R(O_FLAGS) & 0x40 ? 1 : -1, top = px(o->y) - RUN_DOWN;
    const int on = pl_alive() && st != 7 && abs(x - px(o->x)) < 32 && abs(y + HEAD - top) <= 3, walk = on && (st == 1 || st == 2);
    harmless(o); o->hidden = 0;
    if (!o->phase) { o->phase = 1; o->aux = 10 << 2; o->timer = 0; }
    int f = o->aux & 3, len = o->aux >> 2 & 15, n = o->hp & 15;
    if (o->phase == 1 && walk) { o->phase = 2; o->vx = dir; o->vy = 0; o->timer = 0; len = 10; n = 0; }
    else if (o->phase == 2 && (!walk || dir != o->vx)) { o->phase = 3; n = 0; m[RN_ON] = 0; }
    else if (o->phase == 3 && walk && dir == o->vx) { o->phase = 2; o->vy = 0; o->timer = 0; len = 10; n = 0; }
    if (o->phase == 2) {
        if (o->timer > 5) { o->vy -= 0x100 * o->vx; if (abs(o->vy) > BELT_SPEED) o->vy = -BELT_SPEED * o->vx; }
        if (o->vy) en_push_player(o->stage, o->vy);
        if (++n > len) { n = 0; f = (f + 3 + o->vx) % 3; if (len > 3) --len; }
        if (o->timer < 255) ++o->timer;
        const int p = o->timer > 120 ? 0xA0 : o->timer > 90 ? 0x70 : o->timer > 60 ? 0x40 : 0;
        if (p) { m[RN_POWER] = (uint8_t)p; m[RN_ON] |= 2; }
        m[RN_ON] |= 1; m[RN_AGE] = 2;
    } else if (o->phase == 3) {
        if (on) en_push_player(o->stage, -o->vx * (0x300 / len));
        if (++n > len) { n = 0; f = (f + 3 + o->vx) % 3; ++len; }
        if (len >= 10) { len = 10; o->phase = 1; }
    }
    o->aux = f | len << 2; o->hp = 0x40 | n;
    o->hidden = o->phase == 1;                           /* at rest the map's own will do: with these 16 sprites he and the belt took turns, a frame each */
    en_hold(o, f);
}
/* phase 1 hangs, 2 blinks, 3 is out; aux the picture; timer the blinking */
static void ai_stand10(Obj *o)
{
    const uint8_t *m = sram();
    const int left = o->kd->type == T_STAND10L;
    W(O_INBOX + o->slot, 0);
    if (!o->phase) { set_feet(o, ((px(o->y) + 1) & ~15) - 1);   /* ($801080D4: of its own y, where its picture begins) */
        o->x += left ? -12 * 256 : 12 * 256; o->phase = m[RN_POWER] ? 3 : 1; o->aux = 15; }
    o->hidden = 0; o->cls = 0;
    int f = 3;
    if (o->phase == 1 && m[RN_ON]) { o->phase = 2; o->timer = 0; }
    if (o->phase == 2) {
        f = o->timer / 10 & 1 ? 3 : 4; o->timer = (o->timer + 1) % 20;
        if (m[RN_ON] & 2) { o->phase = 3; o->aux = 15; o->timer = 0; SND10(SE10_RUNNER); }
        else if (!m[RN_ON]) o->phase = 1;
    } else if (o->phase == 3) {
        if (!m[RN_POWER]) o->phase = 1;
        else {
            const int want = 15 - m[RN_POWER] * 10 / 0xA0;
            o->aux = (m[RN_ON] & 2) && want < o->aux ? o->aux - 1 : want;
            f = o->aux >= 12 && o->timer >= 5 ? 16 : o->aux;
            o->timer = (o->timer + 1) % 10;
            solid_box(o, CLS_ONEWAY, 26, 8);
        }
    }
    o->right = left;
    en_hold(o, f);
}

/* Segment tower (RIDE_ZAKO 01021800 one, 01 two, 02 three, 03 six segments; class $802F96F0, set $36). A head (4 hp) on a stack of
 * segments (2 hp each), 12 px apart, built when it is placed ($800D73B8, $800D7644). Every 160 frames ($800D7AC0) the head throws two sound
 * waves the way it faces (Mega Man's), $1C0 a frame, 22 degrees up and down (sound $61); its mouth is open (frame 1) 8 frames before.
 * He can stand on its cap; then ($800D7F9C) the lowest segment goes after 64 frames (frames 4, 5; 8 each; sound $62), and so on;
 * without him a new one comes every 24 frames (frames 5, 4; 5 each) until all are there, not while he stands where it would.
 * What stands on a segment that was shot falls 8 frames later ($800D8414: + $40 up to $700).
 * Head: phase RZ_*; vx the slot below; aux the segments there | those it should have << 4; timer the waves; vy its fall (or, without a segment, the frames to the next).
 * A segment: phase RS_*, vx the same, aux the head's slot. A wave: RW_*. */
enum { RZ_INIT, RZ_ON, RZ_RIDDEN, RZ_LOOSE, RZ_FALL, RS_NEW = 0x80, RS_WAIT, RS_SHRINK, RS_LOOSE, RS_FALL, RS_GO, RW_NEW = 0xC0, RW_FLY, RW_FADE };
static int ride_slot(int s, int type) { return s >= FIRST_SLOT && s <= LAST_SLOT && en_slot_kind(s) == T_RIDE10 && R(O_TYPE + s) == type && R(O_PHASE + s) && R(O_PHASE + s) < RW_NEW; }
static int ride_segment(Obj *o, int root, int phase)
{
    int left = 0, keep = 2;                              /* two of MM6's places stay free for its waves */
    if (mm6x_x9_stage(o->stage) == MM6X_X9_MM10 + 4 && px(o->x) >> 8 == 15) keep = 6;   /* and one for each of the four steps over the pit to come */
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) {
        left += !R(O_TYPE + s);
        if (keep > 2 && (en_slot_kind(s) == T_STAND10 || en_slot_kind(s) == T_STAND10L)) --keep;
    }
    if (left <= keep) return 0xFF;
    const int c = child(o, px(o->x), px(o->y), 0, phase);
    if (c < 0) return 0xFF;
    W(O_AUX + c, root); en_set_speed(c, 0xFF, 0); W(O_TIMER + c, phase == RS_NEW ? 0 : 24);
    W(O_AUX + root, R(O_AUX + root) + 1);
    return c;
}
static void ride_unlink(const Obj *o, int below, int shot)   /* what stood on o stands on `below` now; shot: it falls */
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s)
        if (s != o->slot && ride_slot(s, R(O_TYPE + o->slot)) && R(O_VXSUB + s) == o->slot && (R(O_PHASE + s) < RS_NEW ? s : R(O_AUX + s)) == o->aux) {
            W(O_VXSUB + s, below);
            if (shot) W(O_PHASE + s, R(O_PHASE + s) < RS_NEW ? RZ_LOOSE : RS_LOOSE);
        }
}
/* onto what is below: 1 = loose */
static int ride_on(Obj *o)
{
    if (!ride_slot(o->vx, R(O_TYPE + o->slot)) || R(O_PHASE + o->vx) < RS_NEW) o->vx = 0xFF;
    if (o->vx == 0xFF) {
        int f = feet(o);
        while (f < feet(o) + 4 && !wall(o, px(o->x), f)) ++f;
        if (!wall(o, px(o->x), f)) return 1;
        set_feet(o, f & ~15);
        return 0;
    }
    const int p = R(O_PHASE + o->vx), t = R(O_TIMER + o->vx);
    const int h = p == RS_NEW ? (t < 5 ? 3 : 7) : p == RS_GO ? (t < 8 ? 7 : 3) : 12;
    const int y = (int)(en_get_y(o->vx) >> 8) - h;
    if (abs(y - px(o->y)) > 24) return 1;
    o->y = (int32_t)y * 256;
    return 0;
}
static int ride_fall(Obj *o)                             /* 1 = it stands again */
{
    if (o->timer) { --o->timer; o->vy = 0; return 0; }
    if (o->vy < 0x700) o->vy += 0x40;
    o->y += o->vy;
    if (o->vx != 0xFF && ride_slot(o->vx, R(O_TYPE + o->slot))) {
        const int32_t t = en_get_y(o->vx) - 12 * 256;
        if (o->y >= t) { o->y = t; o->vy = 0; return 1; }
        return 0;
    }
    if (!wall(o, px(o->x), feet(o))) return 0;
    set_feet(o, feet(o) & ~15); o->vy = 0;
    return 1;
}
static void ride_wave(Obj *o)
{
    if (o->phase == RW_NEW) { o->hp = 1; o->phase = RW_FLY; o->timer = 0; }
    en_hold(o, 6 + (o->timer++ / 3 & 1));
    if (o->timer >= 12 && o->phase == RW_FLY) o->timer = 0;
    o->up = o->vy > 0; o->x += o->vx; o->y += o->vy;     /* (drawn for the one that goes up; $800D8C7C turns the other) */
    if (o->phase == RW_FADE) { o->cls = 0; o->hidden = o->timer & 1; if (o->timer >= 30) o->fate = 2; return; }
    shot_box(o, 3, 9, 10);                                /* ($802F9828: weapons pass through it; F9 report ab2cd5) */
    if (en_offscreen(o)) o->fate = 2;
    else if (px(o->y) > 8 && wall(o, px(o->x) + (o->vx > 0 ? 8 : -8), px(o->y))) { o->phase = RW_FADE; o->timer = 0; }
}
static void ride_seg(Obj *o)
{
    const int root = o->aux;
    if (!ride_slot(root, R(O_TYPE + o->slot)) || R(O_PHASE + root) >= RS_NEW) { o->fate = en_offscreen(o) ? 2 : 5; return; }
    if (o->hp > 2) o->hp = 2;
    box(o, 1, 2, 11, 12);
    if (en_take_hits(o) == 2) { ride_unlink(o, o->vx, 1); W(O_AUX + root, R(O_AUX + root) - 1); return; }
    const int ridden = R(O_PHASE + root) == RZ_RIDDEN;
    int x, y; en_player_pos(&x, &y);
    switch (o->phase) {
    case RS_NEW:
        if (!o->timer) SFX10(SE10_EM_RIDE, SE9_BLOCK_UP, 0);
        box(o, 1, 2, 11, 8);
        en_hold(o, o->timer < 5 ? 5 : 4);
        if (++o->timer >= 10) { o->phase = RS_WAIT; o->timer = 24; }
        break;
    case RS_LOOSE: o->timer = 8; o->phase = RS_FALL;     /* fall through */
    case RS_FALL: en_hold(o, 3); if (ride_fall(o)) { o->phase = RS_WAIT; o->timer = 24; } break;
    case RS_GO:
        if (!o->timer) SFX10(SE10_EM_RIDE, SE9_BLOCK_DOWN, 0);
        en_hold(o, o->timer < 8 ? 4 : 5);
        if (++o->timer >= 16) { ride_unlink(o, 0xFF, 0); W(O_AUX + root, R(O_AUX + root) - 1); o->fate = 2; }
        break;
    default:
        en_hold(o, 3);
        if (ride_on(o)) { o->phase = RS_LOOSE; break; }
        if (o->vx != 0xFF) break;
        if (ridden) {
            if (o->phase == RS_WAIT) { o->phase = RS_SHRINK; o->timer = 64; }
            if (o->timer) --o->timer; else o->phase = RS_GO;
        } else {
            const int have = R(O_AUX + root) & 15, want = R(O_AUX + root) >> 4;
            if (o->phase == RS_SHRINK) { o->phase = RS_WAIT; o->timer = 24; }
            if (have >= want) break;
            if (o->timer) --o->timer;
            else if (abs(x - px(o->x)) >= 16 || abs(y + HEAD - (feet(o) - 16)) >= 20 || R(0x94) == 7) { o->vx = ride_segment(o, root, RS_NEW); o->timer = 24; }
        }
        break;
    }
}
static void ai_ride10(Obj *o)
{
    if (o->phase >= RW_NEW) { ride_wave(o); return; }
    if (o->phase >= RS_NEW) { ride_seg(o); return; }
    int x, y; en_player_pos(&x, &y);
    if (o->phase == RZ_INIT) {
        const int i = placed(o), n = i < 0 ? 1 : (param(o, i) & 3) == 3 ? 6 : (param(o, i) & 3) + 1;
        settle(o);
        o->aux = n << 4; W(O_AUX + o->slot, o->aux);
        const int32_t floor = o->y;
        int c = 0xFF;
        for (int k = 0; k < n; ++k) {                    /* from the floor up; each knows the one below */
            const int below = c;
            o->y = floor - k * 12 * 256;
            const int d = ride_segment(o, o->slot, RS_WAIT);
            if (d == 0xFF) break;
            en_set_speed(d, below, 0); c = d;
        }
        o->aux = R(O_AUX + o->slot); o->vx = c; o->vy = 0;
        o->y = floor - (o->aux & 15) * 12 * 256;
        o->timer = 160; o->phase = RZ_ON;
    }
    const int32_t x0 = o->x, y0 = o->y;
    const int ride = en_rider(o) && R(O_CLASS + o->slot) == CLS_ONEWAY;
    if (o->phase == RZ_LOOSE) { o->phase = RZ_FALL; o->timer = 8; }
    else if (o->phase == RZ_FALL) { if (ride_fall(o)) o->phase = RZ_ON; }
    else if (ride_on(o)) { o->phase = RZ_FALL; o->timer = 8; }
    else if (ride != (o->phase == RZ_RIDDEN)) { o->phase = ride ? RZ_RIDDEN : RZ_ON; o->timer = 160; }
    if (o->phase == RZ_ON && o->vx == 0xFF) {            /* none left: the first comes back after 24 frames ($800D7D2C) */
        if (++o->vy > 24) { W(O_AUX + o->slot, o->aux); o->vx = ride_segment(o, o->slot, RS_NEW); o->aux = R(O_AUX + o->slot); o->vy = 0; }
    } else if (o->phase == RZ_ON) o->vy = 0;
    o->right = x > px(o->x);
    if (y + HEAD <= feet(o) - 12 && y + HEAD > feet(o) - 18 - 24 && abs(x - px(o->x)) < 32) {   /* he is close over it: its cap is a platform, 26 px
                                                          * wide, 18 px over its feet (from further up his shots hit it, as in MM10: F9 report 062649) */
        const int right = o->right;
        W(O_INBOX + o->slot, 0);
        solid_box(o, CLS_ONEWAY, 26, 28); o->right = right;
    } else {
        box(o, 1, 2, 18, 14);
        if (en_take_hits(o) == 2) return;
    }
    en_hold(o, o->phase == RZ_RIDDEN ? 2 : o->phase == RZ_ON && (o->timer < 8 || o->timer > 152) ? 1 : 0);
    if (o->phase == RZ_ON && !o->timer--) {
        o->timer = 160;
        SND10(SE10_EM_WAVE);
        for (int k = 0; k < 2; ++k) {
            const int c = child(o, px(o->x) + (o->right ? 10 : -10), px(o->y) + 2, o->right, RW_NEW);
            if (c >= 0) en_set_speed(c, o->right ? 0x19E : -0x19E, k ? -0xAB : 0xAB);
        }
    }
    if (ride) en_carry(o, 1, x0, y0);
}

/* Parts lying on the floor (PARTS_TYPE 01041300 A: frame 26, 01041301 B: frame 27; class $80306980, set $45) wait, harmless, for a head
 * (PARTS_HEAD 01022200 / 01; class $803036F8). phase 1 + kind; aux: the slot of the head that comes; right: Mega Man's side. */
static void ai_parts10(Obj *o)
{
    W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = 0;
    if (o->phase == 9) { o->hidden = 1; o->fate = 2; return; }   /* (joined) */
    if (!o->phase) {
        if (!en_player_placed()) { o->hidden = 1; return; }
        const int i = placed(o);
        int x, y; en_player_pos(&x, &y);
        settle(o); o->right = x > px(o->x); o->aux = 0; o->phase = 1 + (i < 0 ? 0 : param(o, i) & 1);
    }
    if (o->aux && (en_slot_kind(o->aux) != T_HEAD10 || !R(O_PHASE + o->aux) || R(O_PHASE + o->aux) >= 0x80)) o->aux = 0;
    en_hold(o, o->phase == 2 ? 27 : 26);
}
/* The head (3 hp, 2 damage; $800E69B8) flies the way its variant says (01022200 left, 01 right): $80 a frame and $40 down, swinging 32 px
 * to both sides (3 of 256 of a turn a frame, $800E6D1C). It looks every 10 frames for free parts within 64 px, 16 px or more
 * below, ahead of it ($800E7B30); over them it stops, waits 10 frames and dives ($700, x $E8/256 within 80 px, at least $100;
 * $800E6F2C), and joins them ($800E70C8, sound $5C), with new hp and 3 damage:
 * A, a turret (4 hp, frames 11-18; $800E7360): after 30, then every 60 frames four shots at $380, 20 frames apart, from 25 and 16 px up.
 * B, a flier behind a shield (3 hp, frames 19-25, 8 / 9; $800E74F4): it hops up ($300 less $40 a frame), waits 10 frames, rises to 68 px, then
 * flies on in waves: arcs of 3 of 256 of a turn a frame ($180 up / $280 down x $100 across) at 48 +- 30 px, with a bomb ($800EEC24:
 * + $40 a frame up to $700, bursts on the floor, 3 damage) at the top of each.
 * phase HD_*; aux: the parts' slot, then the height or the shots; timer: the angle or frames; vx, vy its speed. */
enum { HD_INIT, HD_FLY, HD_OVER, HD_DIVE, HD_JOIN_A, HD_JOIN_B, HD_GUN, HD_HOP, HD_HOLD, HD_RISE, HD_WAVE, HD_WAVED, HD_SHOT = 0x80, HD_BOMB, HD_FALL, HD_BURST };
static int head_parts(const Obj *o)                      /* free parts it can take, their slot or 0 */
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) {
        if (en_slot_kind(s) != T_PARTS10 || !R(O_PHASE + s) || R(O_AUX + s)) continue;
        const int dx = (int)((en_get_x(s) - o->x) >> 8), dy = (int)((en_get_y(s) - o->y) >> 8);
        if (abs(dx) < 64 && dy > 16 && (dx > 0) == o->right) { W(O_AUX + s, o->slot); return s; }
    }
    return 0;
}
static void head_missile(Obj *o)
{
    if (o->phase == HD_SHOT) {
        shot_box(o, 2, 6, 6);                             /* (MM10's common bullet) */
        en_hold(o, 28);
        o->x += o->right ? 0x380 : -0x380;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    if (o->phase == HD_BURST) {
        W(O_INBOX + o->slot, 0); box(o, 0xD, 3, 32, 32);
        if (!--o->timer) o->fate = 2;
        return;
    }
    box(o, 1, 3, 8, 11);
    if (o->phase == HD_BOMB) { o->hp = 1; o->right = 0; o->vy = 0; o->timer = wall(o, px(o->x), px(o->y) + 8); o->phase = HD_FALL; }
    if (en_take_hits(o)) { o->fate = 5; return; }
    en_hold(o, 10);
    if (o->vy < 0x700) o->vy += 0x40;
    o->y += o->vy;
    if (!wall(o, px(o->x), px(o->y) + 8)) o->timer = 0;
    else if (!o->timer) {                                /* (thrown in a wall: not before it is out) */
        o->phase = HD_BURST; o->timer = 8; box(o, 0xD, 3, 32, 32);
        SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); en_show_burst(o);
    }
    if (en_offscreen(o)) o->fate = 2;
}
/* A shot that comes at its front, near it: its shield takes it. (MM6's class 3 bounced shots from both sides in the test runs.) */
static int shot_in_front(const Obj *o)
{
    for (int s = 1; s <= 7; ++s) {
        if (!R(O_TYPE + s) || !R(O_CLASS + s)) continue;
        const int dx = px(en_get_x(s)) - px(o->x), dy = px(en_get_y(s)) - px(o->y);
        if (abs(dx) < 40 && abs(dy) < 32 && (dx > 0) == o->right && !(R(O_FLAGS + s) & 0x40) == o->right) return 1;
    }
    return 0;
}
static void ai_head10(Obj *o)
{
    if (o->phase >= HD_SHOT) { head_missile(o); return; }
    const int d = o->right ? 1 : -1;
    if (o->phase == HD_INIT) {
        const int i = placed(o);
        o->y += 23 * 256;                                /* (frames 2-4 and 11-18 are drawn 23 px down, the rest from here) */
        o->right = i >= 0 && (param(o, i) & 1);
        o->vx = o->right ? 0x80 : -0x80; o->timer = 0; o->aux = head_parts(o); o->phase = HD_FLY;
    }
    if (o->phase == HD_GUN) box(o, 1, 3, 22, 46);
    else if (o->phase == HD_JOIN_A) box(o, 1, 3, 22, 40);
    else if (o->phase == HD_JOIN_B) box(o, 1, 3, 22, 32);
    else if (o->phase >= HD_HOP) { box(o, 1, 3, 18, 28); if (shot_in_front(o)) en_shield(o); en_pierce(o); }
    else box(o, 1, 2, 21, 23);
    if (en_take_hits(o) == 2) return;
    if (o->phase <= HD_DIVE) {
        if (o->aux && (en_slot_kind(o->aux) != T_PARTS10 || R(O_AUX + o->aux) != o->slot)) {
            o->aux = 0;
            if (o->phase != HD_FLY) { o->fate = 2; return; }
        }
        en_hold(o, R(0xF3) / 10 & 1);
    }
    switch (o->phase) {
    case HD_FLY: {
        const int a = o->timer;
        o->timer = (a + d * 3) & 255;
        o->x += o->vx + (sin256(o->timer << 8) - sin256(a << 8)) * 32; o->y += 0x40;
        if (!o->aux) { if (!(R(0xF3) % 10)) o->aux = head_parts(o); if (en_offscreen(o)) o->fate = 2; break; }
        const int32_t bx = en_get_x(o->aux);
        if (abs((int)((bx - o->x) >> 8)) < 16) o->vx = o->vx * 0xEC / 256;
        if (o->right ? o->x > bx : o->x < bx) { o->x = bx; o->right = (R(O_FLAGS + o->aux) & 0x40) != 0; o->vy = 0x700; o->timer = 10; o->phase = HD_OVER; }
        break;
    }
    case HD_OVER: if (!--o->timer) o->phase = HD_DIVE; break;
    case HD_DIVE: {
        const int32_t by = en_get_y(o->aux);
        if (by - o->y < 0x5000) { o->vy = o->vy * 0xE8 / 256; if (o->vy < 0x100) o->vy = 0x100; }
        o->y += o->vy;
        if (by - o->y >= 0x1100) break;
        const int b = R(O_PHASE + o->aux) == 2;
        o->phase = b ? HD_JOIN_B : HD_JOIN_A; o->hp = b ? 3 : 4; o->timer = 0;
        o->y = by - (b ? 0 : 23 * 256);
        W(O_PHASE + o->aux, 9);                          /* the parts are its own now */
        o->aux = 0;
        break;
    }
    case HD_JOIN_A: case HD_JOIN_B: {
        const int b = o->phase == HD_JOIN_B, t = o->timer++;
        static const uint8_t ta[] = {5, 10, 18, 21, 24, 27, 30, 33, 35}, fa[] = {11, 12, 13, 14, 15, 16, 18, 17, 18};
        static const uint8_t tb[] = {5, 10, 19, 24, 28, 30, 35}, fb[] = {19, 20, 21, 22, 23, 24, 25};
        const uint8_t *tt = b ? tb : ta, *ff = b ? fb : fa;
        const int n = b ? 7 : 9;
        int i = 0;
        while (i < n - 1 && t >= tt[i]) ++i;
        en_hold(o, ff[i]);
        if (t == 10) SND10(SE10_EM_PARTS);
        if (t + 1 < tt[n - 1]) break;
        if (b) { o->phase = HD_HOP; o->y -= 18 * 256; o->vy = -0x300; }
        else { o->phase = HD_GUN; o->timer = 30; o->aux = 0; }
        break;
    }
    case HD_GUN:
        en_hold(o, 2);
        if (o->timer) { --o->timer; break; }
        en_hold(o, o->aux & 1 ? 3 : 4);
        child(o, px(o->x) + d * 13, feet(o) - (o->aux & 1 ? 25 : 16), o->right, HD_SHOT);
        SFX10(SE10_EM_SHOT, SE9_CANNON, 0x27);
        o->timer = 20;
        if (++o->aux == 4) { o->aux = 0; o->timer = 60; }
        break;
    case HD_HOP:
        en_hold(o, 8 + (R(0xF3) / 3 & 1));
        o->vy += 0x40; o->y += o->vy;
        if (o->vy <= 0) o->y += o->vy; else { o->phase = HD_HOLD; o->timer = 10; }
        break;
    case HD_HOLD:
        en_hold(o, 8 + (R(0xF3) / 3 & 1));
        if (--o->timer) break;
        o->phase = HD_RISE; o->vy = -0x200; o->aux = px(o->y) > 48 ? px(o->y) - 48 : 0;
        break;
    case HD_RISE:
        en_hold(o, 8 + (R(0xF3) / 3 & 1));
        o->y += o->vy;
        if (px(o->y) <= o->aux - 20) { o->phase = HD_WAVE; o->vx = 0; o->vy = -0x180; o->timer = 0xC0; }
        break;
    case HD_WAVE: case HD_WAVED: {
        en_hold(o, 8 + (R(0xF3) / 3 & 1));
        const int y = px(o->y);
        o->vx = 0;
        if (y < o->aux - 30 || y > o->aux + 30) {
            const int top = y < o->aux;
            o->timer = (o->timer + 3) & 255;
            o->vy = sin256(o->timer << 8) * (top ? 0x180 : 0x280) / 256;
            o->vx = sin256((o->timer + 64) << 8) * (top ? d : -d);
            if (!top) o->phase = HD_WAVE;
            else if (o->vy >= 0 && o->phase == HD_WAVE) { o->phase = HD_WAVED; child(o, px(o->x), y + 13, 0, HD_BOMB); }
        } else if (o->vy > 0) { o->vy += 0x40; if (o->vy > 0x280) o->vy = 0x280; }
        else { o->vy = o->vy * 0xFC / 256; if (o->vy > -0x180) o->vy = -0x180; }
        o->x += o->vx; o->y += o->vy;
        if (en_offscreen(o)) o->fate = 2;
        break;
    }
    default: break;
    }
}

/* Mouse pointer (MOUSE_POINTER 01022100-2; class $80303470, set $42; 3 hp, 2 damage). It waits 60 frames, then drags a window open away
 * from Mega Man's side and to his height ($800E5EB8, sound $5F): 64 x 16, 32 x 32 or 16 x 64 px in turn (the variant says which first),
 * from $200 a frame, x $110/256 a frame. 10 frames later the window's four squares are there ($800E5594, sound $60), an outline for 8
 * frames; they leave 30, 60, 90 and 120 frames later ($800E6218), spinning, at $2C0 a frame: those of the wide window down, of the high
 * one across, against the way it was dragged, of the square one by turns; 150 frames, through walls. A square (4 hp, 3 damage) is gone when it touches
 * Mega Man. After three windows it waits 60 frames and goes back to its place at $480.
 * Mouse: phase MP_* | windows done << 3 | the window's shape << 5; aux its placement; timer; vx, vy. The window: phase MP_WINDOW / MP_FULL + shape,
 * aux the mouse's slot | dragged right << 6 | down << 7, timer. A square: phase MP_SQUARE + its number, aux the window's slot, timer the frames to its leaving, vx, vy its speed then. */
enum { MP_INIT, MP_WAIT, MP_DRAG, MP_REST, MP_STAY, MP_HOME, MP_WINDOW = 0x80, MP_FULL = 0x84, MP_SQUARE = 0x90, MP_FLY = 0x94, MP_GONE };
static const uint8_t k_window10[3][2] = {{16, 64}, {64, 16}, {32, 32}};
static int mouse_kin(int s, int from, int to) { return s >= FIRST_SLOT && s <= LAST_SLOT && en_slot_kind(s) == T_MOUSE10 && R(O_PHASE + s) >= from && R(O_PHASE + s) < to; }
static int mouse_window_of(const Obj *o)                 /* the window it drags, its slot or -1 */
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) if (mouse_kin(s, MP_WINDOW, MP_SQUARE) && (R(O_AUX + s) & 0x1F) == o->slot) return s;
    return -1;
}
static void mouse_window(Obj *o)
{
    const int m = o->aux & 0x1F, shape = o->phase & 3, left = !(o->aux & 0x40), up = !(o->aux & 0x80);
    W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = 1;
    if (!mouse_kin(m, 1, MP_WINDOW)) { o->fate = 2; return; }
    if (o->phase < MP_FULL) {                            /* it grows with the pointer's way: frames 5-1, 10-6, 15-11 */
        static const uint8_t far10[2][5] = {{16, 19, 35, 48, 64}, {11, 16, 22, 33, 45}};
        const int dx = (int)((en_get_x(m) - o->x) >> 8) - 7, dy = (int)((en_get_y(m) - o->y) >> 8) - 13;
        const int dist = (int)isqrt((uint32_t)(dx * dx + dy * dy));
        if (o->timer < 5 && dist >= far10[shape == 2][o->timer]) ++o->timer;
        if (!o->timer) return;
        o->hidden = 0; o->right = left; o->up = up; en_hold(o, 5 * shape + 6 - o->timer);
        if (o->timer == 5) { o->phase += MP_FULL - MP_WINDOW; o->timer = 0; }
        return;
    }
    if (o->timer < 10) { o->hidden = 0; o->right = left; o->up = up; en_hold(o, 5 * shape + 1); ++o->timer; return; }
    if (o->timer == 10) {
        static const uint8_t at[3][4][2] = {{{8, 56}, {8, 40}, {8, 24}, {8, 8}}, {{56, 8}, {40, 8}, {24, 8}, {8, 8}}, {{8, 8}, {24, 24}, {8, 24}, {24, 8}}};
        SND10(SE10_EM_WINDOW);
        for (int i = 0; i < 4; ++i) {
            const int across = shape == 0 || (shape == 2 && (i & 1));
            const int c = child(o, px(o->x) + (left ? -1 : 1) * at[shape][i][0], px(o->y) + (up ? -1 : 1) * at[shape][i][1], across && left, MP_SQUARE + i);
            if (c < 0) continue;
            W(O_AUX + c, o->slot); W(O_TIMER + c, 30 * (i + 1) + 8);
            en_set_speed(c, across ? (left ? 0x2C0 : -0x2C0) : 0, across ? 0 : 0x2C0);
        }
        o->timer = 11;
        return;
    }
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) if (mouse_kin(s, MP_SQUARE, MP_FLY) && R(O_AUX + s) == o->slot) return;
    o->fate = 2;                                         /* its last square has left */
}
static void mouse_square(Obj *o)
{
    if (o->phase == MP_GONE) { o->cls = 0; o->hidden = 1; o->fate = 2; return; }
    const int age = o->phase < MP_FLY ? 30 * (o->phase - MP_SQUARE + 1) + 8 - o->timer : 8;
    if (age < 8) { o->hp = 4; W(O_INBOX + o->slot, 0); o->cls = 0; en_hold(o, age < 4 ? 26 : 25); --o->timer; return; }
    box(o, 1, 3, 15, 15);
    if (en_take_hits(o) == 2) { o->fate = 5; return; }
    if (pl_alive() && touches_player(o, 13, 13)) { o->phase = MP_GONE; return; }   /* (after MM6 has seen the touch) */
    if (o->phase < MP_FLY) {
        en_hold(o, 16);
        if (!--o->timer) { o->phase = MP_FLY; o->timer = 0; }
        return;
    }
    static const uint8_t across[5] = {17, 18, 19, 20, 16}, down[5] = {24, 23, 22, 21, 16};
    en_hold(o, (o->vx ? across : down)[o->timer / 5 % 5]);
    o->x += o->vx; o->y += o->vy;
    if (++o->timer >= 150 || en_offscreen(o)) o->fate = 2;
}
static void mouse_to(Obj *o, int dx, int dy, int speed)  /* its speed that way */
{
    const int len = (int)isqrt((uint32_t)(dx * dx + dy * dy));
    o->vx = len ? dx * speed / len : 0; o->vy = len ? dy * speed / len : 0;
}
static void ai_mouse10(Obj *o)
{
    if (o->phase >= MP_SQUARE) { mouse_square(o); return; }
    if (o->phase >= MP_WINDOW) { mouse_window(o); return; }
    if (o->phase == MP_INIT) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = i; o->timer = 60; o->phase = MP_WAIT | (param(o, i) & 3) << 5;
        o->x -= 2 * 256; o->y += 4 * 256;                /* (its picture's point) */
    }
    o->right = 0;
    box(o, 1, 2, 14, 26);
    if (en_take_hits(o) == 2) return;
    en_hold(o, 0);
    int st = o->phase & 7, done = o->phase >> 3 & 3, shape = o->phase >> 5 & 3;
    const int w = st == MP_DRAG || st == MP_REST ? mouse_window_of(o) : -1;
    int x, y; en_player_pos(&x, &y);
    switch (st) {
    case MP_WAIT:
        if (o->timer) { --o->timer; break; }
        shape = (shape + 1) % 3;
        mouse_to(o, x > px(o->x) ? -k_window10[shape][0] : k_window10[shape][0], y < px(o->y) ? -k_window10[shape][1] : k_window10[shape][1], 0x200);
        SND10(SE10_EM_POINTER);
        {
            const int c = child(o, px(o->x) - 7, px(o->y) - 13, 0, MP_WINDOW + shape);
            if (c < 0) { o->timer = 60; break; }
            W(O_AUX + c, o->slot | (o->vx > 0 ? 0x40 : 0) | (o->vy > 0 ? 0x80 : 0));
        }
        st = MP_DRAG;
        break;
    case MP_DRAG: {
        if (w < 0) { st = MP_REST; break; }
        const int32_t x0 = en_get_x(w) + 7 * 256, y0 = en_get_y(w) + 13 * 256;
        const int32_t tx = x0 + (o->vx > 0 ? 256 : -256) * k_window10[shape][0], ty = y0 + (o->vy > 0 ? 256 : -256) * k_window10[shape][1];
        o->x += o->vx; o->y += o->vy;
        o->vx = o->vx * 0x110 / 256; o->vy = o->vy * 0x110 / 256;
        const int ax = o->vx > 0 ? o->x >= tx : o->x <= tx, ay = o->vy > 0 ? o->y >= ty : o->y <= ty;
        if (ax) o->x = tx;
        if (ay) o->y = ty;
        if (ax && ay) st = MP_REST;
        break;
    }
    case MP_REST:
        if (w >= 0) break;
        o->timer = 60; ++done; st = done < 3 ? MP_WAIT : MP_STAY;
        break;
    case MP_STAY: case MP_HOME: {
        if (st == MP_STAY && o->timer) { --o->timer; break; }
        const Mm2Obj *b = place_of(o, o->aux);
        const int dx = b->screen * 256 + b->x - 2 - px(o->x), dy = b->y + 4 - px(o->y);
        st = MP_HOME;
        if (abs(dx) <= 4 && abs(dy) <= 4) { o->x += dx * 256; o->y += dy * 256; done = 0; st = MP_WAIT; o->timer = 60; break; }
        mouse_to(o, dx, dy, 0x480);
        o->x += o->vx; o->y += o->vy;
        break;
    }
    default: break;
    }
    o->phase = st | done << 3 | shape << 5;
}
#endif

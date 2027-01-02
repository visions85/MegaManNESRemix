/* [MM10] Wily's castle (st09-st0d): each stage's frame, and its enemies and gimmicks that no Robot Master's stage has (read like the
 * other mm6_e10_*.h: mm6_e10_all.h). */
#ifdef E10_ENUM
       T_LIFT10, T_LAMP10, T_MALL10, T_SENSOR10, T_PRESS10,
#endif
#ifdef E10_MAPS
    {T_MALL10, 10, {0, 0, 14, 0, 15}, 0},                 /* (its dust: MM6's white and skin) */
    {T_SENSOR10, 0, {0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14, 15}, 0},
#endif
#ifdef E10_ROWS
    {M10(0x10051100u), T_LIFT10, 96, 32, 0x48, "MM10 Wily 3 lift", 0x7F, 0, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},   /* (its black is left out: the shaft is black) */
    {M10(0x01051700u), T_LAMP10, 8, 8, 0x69, "MM10 teleporter lamp", 0x7F, 0, 0, {2 | OWN, 0, 0, 0}, 0, 0, -1, 0},   /* (01051700-1: type_of; so the two below) */
    {M10(0x01020700u), T_MALL10, 10, 24, 0x0B, "MM10 drill mole", 4, 4, -4, {2 | OWN, 0, 0, 1}, 0x1C00, 0, -1, 0},
    {M10(0x01022500u), T_SENSOR10, 16, 24, 0x67, "MM10 belt sensor", 1, 3, -1, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {M10(0x01051000u), T_PRESS10, 52, 16, 0, "MM10 press", 0x7F, 26, 0, {0, 0, 0, 0}, 0, 0, -1, 0},   /* (drawn by tick_wily2) */
#endif
#ifdef E10_CASES
    case T_LIFT10: return ai_lift10;
    case T_LAMP10: return ai_lamp10;
    case T_MALL10: return ai_mall10;
    case T_SENSOR10: return ai_sensor10;
    case T_PRESS10: return ai_press10;
#endif
#ifdef E10_TICK
    case 8: if (!tick_archive10(k)) cyber_tick(k); break; /* Wily 1: the Weapons Archives; Sheep Man's vanishing blocks */
    case 9: if (crab_tick10(k)) break;               /* Wily 2: its boss (mm6_c10_crab.h); presses and belts, Chill Man's ice */
        tick_wily2(k); tick_chill(k); break;
    case 10: tick_wily3(k); break;                       /* Wily 3: the lift */
    case 11: machine_draw10(mm6x_x9_stage(k)); break;    /* Wily 4: the Wily Machine (mm6_c10_machine.h) */
    case 12: low_gravity10(); capsule10_draw(k); break;                   /* Wily 5: the capsule and its copy (mm6_c10_capsule.h) */
#endif
#ifdef E10_CODE
/* Wily 3's lift (class 5 index $11, $80305960: init $800EDCD0, run $800EDEE0, states $80305978; set $48), 96 x 32 px. It waits 240 frames
 * ($800EE4D0), then goes up at $100 (every difficulty) and the floor it stood on is gone. Mega Man more than 16 px beside its middle makes it go
 * that way: 4 / 256 a frame against its way, 2 up to $100, 2 less with nobody at a side and 0 under $20 ($800EE338); its middle stays 48 px
 * inside the view. In the shaft's last room it stops with its middle on the lowest cells' line, and a block of the way out appears every 5 frames
 * ($800EE738). The camera goes up with it, pixel by pixel (mm6_tall.c); with two players MM6 changes rooms, as for Splash Woman's bubbles (on_up9),
 * the lift with him. Who falls off is lost: these rooms have no way down.
 * The lift is made by the stage's frame; its state is in the stage RAM, the object's own is lost with every room change. */
enum { LT_STEP = 0, LT_PAGE, LT_X, LT_XF, LT_VX, LT_VXF, LT_Y, LT_TIME, LT_CELL, LT_SIDE };
enum { LS_NONE, LS_WAIT, LS_UP, LS_BUILD, LS_DONE };
enum { LT_LOW = 224 };                                   /* its middle in the picture (MM10's 208): where it waits, and where it stays on its way up */
static void ai_lift10(Obj *o)
{
    uint8_t *m = sram();
    const int ride = en_rider(o);
    const int32_t x0 = o->x, y0 = o->y;
    W(O_INBOX + o->slot, 0);
    if (o->phase != 0x80 || !m[LT_STEP]) { o->hidden = 1; o->cls = 0; o->fate = 2; return; }
    o->hidden = 0;
    int vx = (int16_t)(m[LT_VX] << 8 | m[LT_VXF]), side = 0;
    if (m[LT_STEP] >= LS_UP) {
        const int d = ride ? px(en_get_x(0)) - px(o->x) : 0;
        side = d > 16 ? 1 : d < -16 ? -1 : 0;
        if (!side) { vx += vx > 0 ? -2 : vx < 0 ? 2 : 0; if (abs(vx) < 0x20) vx = 0; }
        else { if (vx * side < 0) vx += 4 * side; if (abs(vx) < 0x100) vx += 2 * side; }
        int32_t lx = (o->x & 0xFFFF) + vx;
        if (lx < 48 * 256) { lx = 48 * 256; vx = 0; }
        if (lx > (256 - 47) * 256) { lx = (256 - 47) * 256; vx = 0; }
        o->x = (o->x & ~0xFFFF) + lx;
    }
    if (side && side != (int8_t)m[LT_SIDE]) { SFX10(0xBD, SE9_BLOCK_UP, 0); o->timer = 0; }
    if (!side != !m[LT_SIDE]) o->timer = 0;
    m[LT_SIDE] = (uint8_t)side;
    if (m[LT_STEP] == LS_WAIT) {
        if (!--m[LT_TIME]) { m[LT_STEP] = LS_UP; mm6_crossover_switch_group(o->stage, M10_SW_LIFTFLOOR); }
    } else if (m[LT_STEP] == LS_UP) {
        int last = 0;
        mm6x10_lift(MM6X_X9_MM10 + 10, m[LT_PAGE], NULL, &last);
        if (mm6_tall_on() ? px(o->y) > LT_LOW || !mm6_tall_end(1) : px(o->y) > (m[LT_PAGE] == last ? LT_LOW : 34)) o->y -= 0x100;   /* (34: he is on his way to the next room) */
        else if (m[LT_PAGE] == last) { m[LT_STEP] = LS_BUILD; m[LT_TIME] = 5; m[LT_CELL] = 0; }
    } else if (m[LT_STEP] == LS_BUILD && !--m[LT_TIME]) {
        int x, y;
        m[LT_TIME] = 5;
        if (!mm6x10_bridge(m[LT_PAGE] > 20, m[LT_CELL]++, &x, &y)) m[LT_STEP] = LS_DONE;
        else { const int c = mm6_crossover_switch_at(o->stage, m[LT_PAGE] * 256 + x, y, M10_SW_BRIDGE); if (c >= 0) mm6_crossover_switch(o->stage, c); }
    }
    o->vx = 0; o->vy = 0;
    m[LT_X] = (uint8_t)(o->x >> 8); m[LT_XF] = (uint8_t)o->x; m[LT_Y] = (uint8_t)px(o->y); m[LT_VX] = (uint8_t)(vx >> 8); m[LT_VXF] = (uint8_t)vx;
    /* motions 1 (idle), 0 (going up), 2 and 4 (a jet at its left, right: the last steps of 3 and 5 go on) */
    static const uint8_t jet[2][4] = {{3, 2, 4, 5}, {7, 6, 8, 9}};
    int pic = 10;
    if (m[LT_STEP] == LS_WAIT && m[LT_TIME] > 20) { o->timer = (o->timer + 1) % 36; pic = o->timer >= 16; }
    else if (side) { pic = jet[side > 0][o->timer < 24 ? o->timer / 8 : 3]; if (o->timer < 54) ++o->timer; else o->timer = 0; }
    en_hold(o, pic + (R(0xF3) & 1 ? 12 : 0));             /* (every other frame from the other end: it has 12 sprites on a line, 8 show) */
    solid_box(o, CLS_ONEWAY, 96, 32);
    en_carry(o, ride, x0, y0);
}
static int lift10_slot(void)
{
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_LIFT10 && R(O_PHASE + i) == 0x80) return i;
    return -1;
}
/* it is there: 1, and its y in *y (mm6_tall.c: the camera goes with it) */
int mm6_lift10_ride(int *y)
{
    const int i = sram()[LT_STEP] ? lift10_slot() : -1;
    if (i < 0) return 0;
    *y = px(en_get_y(i));
    return 1;
}
/* MM6's test "does he climb out at the top": yes, on the lift or jumping on it (two players) */
static int lift10_up(int s)
{
    int last;
    if (mm6_tall_on() || mm6x10_lift(s, R(O_XPAGE), NULL, &last) < 0 || R(O_XPAGE) == last || R(0x94) == 4 || R(O_YPAGE) || R(O_Y) >= 8 || !pl_alive()) return 0;
    const int i = lift10_slot();
    return i >= 0 && !R(O_YPAGE + i) && abs(px(en_get_x(i)) - px(en_get_x(0))) <= 56 && R(O_Y + i) - R(O_Y) <= 64;
}
/* Wily 5, all of it: 40 % of gravity for Mega Man (the stage's own handler $8010A69C, $80074E40 with $28; $80072540 in the air, $8007265C falling):
 * $19 a frame, not $40, with the same start and the same $700 at most. MM6 has added its $40 when this runs. */
static void low_gravity_1(void)
{
    const int v = (int16_t)(R(O_VX) << 8 | R(O_VXSUB));  /* (his y speed is there) */
    /* $27 a frame as $20 or $30: a fraction of 0 is standing to MM6 (38:8441; it never saw him land here), and its low digit says that letting go
     * of A cuts the jump short (38:845F) */
    if (!pl_alive() || R(0x94) != 7 || R(0x58) || v >= 0x700 || !R(O_VXSUB)) return;
    const int to = v - ((R(0xF3) * 7 & 15) < 7 ? 0x30 : 0x20);
    W(O_VX, (uint8_t)(to >> 8)); W(O_VXSUB, (uint8_t)to);
}
static void low_gravity10(void) { MM6_EACH_PLAYER low_gravity_1(); }
static void block_tick10(int k);                         /* mm6_c10_block.h */
static void tick_wily3(int k)
{
    uint8_t *m = sram();
    const int p = R(O_XPAGE);
    block_tick10(k);
    int first, last;
    if (!pl_alive() || mm6x10_lift(MM6X_X9_MM10 + 10, p, &first, &last) < 0) {
        m[LT_STEP] = LS_NONE;
        if (pl_alive() && !R(0x58)) { mm6_crossover_unswitch_group(k, M10_SW_LIFTFLOOR); mm6_crossover_unswitch_group(k, M10_SW_BRIDGE); }
        return;
    }
    if (R(O_TYPE) == 3 && !m[LT_STEP]) { mm6_crossover_unswitch_group(k, M10_SW_LIFTFLOOR); mm6_crossover_unswitch_group(k, M10_SW_BRIDGE); }
    if (R(0x58) || R(O_YPAGE) || R(O_TYPE) == 3) return;  /* (a room change runs; the beam) */
    if (!m[LT_STEP]) {
        mm6_crossover_unswitch_group(k, M10_SW_LIFTFLOOR); mm6_crossover_unswitch_group(k, M10_SW_BRIDGE);
        memset(m, 0, LT_SIDE + 1);
        m[LT_STEP] = p == first ? LS_WAIT : LS_UP; m[LT_TIME] = 240; m[LT_PAGE] = (uint8_t)p; m[LT_X] = 128; m[LT_Y] = LT_LOW;
    }
    if (mm6_tall_on()) { m[LT_PAGE] = (uint8_t)p; m[LT_Y] = (uint8_t)(LT_LOW + (m[LT_Y] & 15)); }   /* (the window has gone on with it) */
    if (p != m[LT_PAGE]) {
        if (R(O_Y) < 0xB0) return;                        /* (still changing) */
        m[LT_PAGE] = (uint8_t)p; m[LT_Y] = (uint8_t)(R(O_Y) + 28 > 238 ? 238 : R(O_Y) + 28);
    }
    if (lift10_slot() >= 0) return;
    const int s = en_spawn(k, T_LIFT10, p * 256 + m[LT_X], m[LT_Y], 0);
    if (s >= 0) { W(O_PHASE + s, 0x80); W(O_XSUB + s, m[LT_XF]); }
}

/* The teleporters' lamps (Wily 4: 01051700-1, class 5 index $17, $8030D8E0, run $8011A6FC; set $69 frame 0): a small light over each, 4 frames on,
 * 4 off, for as long as the teleporter works (mm6_wily10h_gate; its place is the placement's 16 px cell, in the room's own px) */
static void ai_lamp10(Obj *o)
{
    harmless(o); o->right = 0;
    if (!o->phase) { o->phase = 1; o->timer = 7; o->x &= ~0xFFF; o->y = (((px(o->y) - 16) & ~15) + 16) * 256; }
    o->timer = (o->timer + 1) & 7;
    o->hidden = o->timer >= 4 || !mm6_wily10h_gate(px(o->x) >> 8, px(o->x) & 255, px(o->y) - 16);
    en_hold(o, 0);
}

/* Drill moles (Wily 5: MALL 01020700, class 2 index 7, $802F1180: spawner $8009941C, drill $8009959C; set $B). An unseen spawner in the middle of
 * the room, first after 10 frames, then every 96 (Normal, $802F1228) while Mega Man is within 128 px beside it, sends two: one from below, one from above, at
 * his x + one of three pairs of offsets ($802F1210). They dig through whatever is there at $300, the two so that both arrive at once; at a surface 20
 * frames of dust, then the drill comes out at $40, speeds up by $20 a frame to $100 in the air, bores into the next surface (down to $40 by $C0 a
 * frame), and once in it goes on at $200 to the next opening. 112 px from the room's middle it is gone. HP 8.
 * Here the way inside a wall is a wait at the next surface. aux: 1 goes down; the dust's aux: its drill's slot, vx that one's phase. */
enum { ML_INIT, ML_SPAWN, ML_WAIT = 0x80, ML_TIP, ML_OUT, ML_AIR, ML_DIG, ML_DUST = 0x90 };
enum { ML_MID = 16 + 112, ML_REACH = 112 };
static int mall_wall(const Obj *o, int x, int y) { return wall(o, x, y < 16 ? 16 : y > 239 ? 239 : y); }
/* from y on (down: +) the first free px, -1 none before the drill is gone */
static int mall_free(const Obj *o, int x, int y, int down)
{
    for (; abs(y - ML_MID) <= ML_REACH + 8; y += down ? 1 : -1) if (!mall_wall(o, x, y)) return y;
    return -1;
}
static void mall_dust(const Obj *o, int y, int phase, int delay)
{
    int n = 0;
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) n += !R(O_TYPE + i);
    const int s = n > 2 ? child(o, px(o->x), y, 0, ML_DUST) : -1;   /* (the drills come first: 14 objects) */
    if (s >= 0) { W(O_AUX + s, o->slot); W(O_TIMER + s, delay); en_set_speed(s, phase, 0); }
}
static void ai_mall10(Obj *o)
{
    static const uint8_t off[3][2] = {{0x58, 0x18}, {0x22, 0x4E}, {0x64, 0x2A}};
    const int down = o->aux & 1, d = down ? 1 : -1;
    o->right = 0;
    if (o->phase == ML_DUST) {                            /* (motion 6: frames 10-12, 2 ticks each) */
        const int here = en_slot_kind(o->aux) == T_MALL10, same = here && R(O_PHASE + o->aux) == o->vx;
        harmless(o);
        en_hold(o, 10 + R(0xF3) / 2 % 3);
        if (!here || (!same && !(o->timer && --o->timer))) o->fate = 2;
        return;
    }
    if (o->phase < ML_WAIT) {
        harmless(o); o->hidden = 1; en_hold(o, 0);
        if (o->phase == ML_INIT) { o->phase = ML_SPAWN; o->timer = 10; o->aux = 0; o->y = ML_MID * 256; }
        const int x = player_x();
        if (!pl_alive() || abs(x - px(o->x)) >= 128) return;
        if (o->timer) { --o->timer; return; }
        int at[2], far[2], n = 0x7FFF;
        for (int q = 0; q < 2; ++q) {
            const int y0 = ML_MID + (q ? -120 : 120);
            at[q] = mall_free(o, x + off[o->aux][q], y0, q);
            far[q] = at[q] < 0 ? 0x7FFF : abs(at[q] - y0);
            if (far[q] < n) n = far[q];
        }
        for (int q = 0; q < 2; ++q) {
            const int s = at[q] < 0 ? -1 : child(o, x + off[o->aux][q], at[q] + (q ? -16 : 16), 0, ML_WAIT);
            if (s >= 0) { W(O_AUX + s, q); W(O_TIMER + s, n > 16 ? (n - 16) / 3 + 1 : 1); }
        }
        o->aux = (o->aux + 1) % 3; o->timer = 96;
        return;
    }
    o->up = down;
    const int t = R(0xF3) / 3 & 1;
    switch (o->phase) {
    case ML_WAIT:                                         /* (spawned at MM10's y) */
        harmless(o); o->hidden = 1; en_hold(o, 0);
        if (o->timer && --o->timer) return;
        o->y += d * 4 * 256; o->phase = ML_TIP; o->timer = 20;
        mall_dust(o, px(o->y) + d * 8, ML_TIP, 0);
        return;
    case ML_TIP:
        harmless(o); o->hidden = 1; en_hold(o, 0);
        if (--o->timer) return;
        o->vx = 0; o->vy = d * 0x40; o->phase = ML_OUT; o->timer = 0;
        mall_dust(o, px(o->y) + d * 8, ML_OUT, 0);
        return;
    default: break;
    }
    o->hidden = 0;
    box(o, 1, 4, 10, 24);
    if (en_take_hits(o) == 2) return;
    o->y += o->vy;
    const int y = px(o->y) - d * 4;                       /* MM10's y; the object's is the box's middle, 4 px towards its nose */
    if (o->phase == ML_OUT) {
        const int out = ++o->timer / 4;                   /* px it has come out ($40 a frame) */
        en_hold(o, out > 16 ? t : out > 8 ? 5 - t : 3 - t);
        if (!mall_wall(o, px(o->x), y + d * 16) && !mall_wall(o, px(o->x), y - d * 4)) o->phase = ML_AIR;
    } else if (o->phase == ML_AIR) {
        en_hold(o, t);
        if (mall_wall(o, px(o->x), y + d * 16) || mall_wall(o, px(o->x), y - d * 4)) { o->phase = ML_DIG; o->timer = 0; mall_dust(o, y + d * 20, ML_DIG, 10); }
        else if (abs(o->vy) < 0x100) o->vy += d * 0x20;
    } else {
        int in = 0;                                       /* px of it that are in the wall */
        while (in < 24 && mall_wall(o, px(o->x), y + d * (15 - in))) ++in;
        if (abs(o->vy) > 0x40) o->vy -= d * 0xC0;
        en_hold(o, in > 14 ? 7 - t : in > 8 ? 9 - t : t);
        if (in >= 23) {
            const int f = mall_free(o, px(o->x), y, down);
            if (f < 0) { o->fate = 2; return; }
            o->timer = abs(f - y) > 16 ? (abs(f - y) - 16) / 2 + 1 : 1;
            o->y = (f - d * 16) * 256; o->phase = ML_WAIT; o->vy = 0; o->hidden = 1; harmless(o);
            return;
        }
    }
    if ((y - ML_MID) * d > ML_REACH) o->fate = 2;
}

/* ---- Wily 2: the presses and the belts ----
 * State: MM4's random number bytes, which this stage's ice does not use (it has 27 blocks): W2_ONCE a bit per sensor that has been here,
 * W2_CLOCK the presses' clock (mod 400), both from the start of a life on. That the belts are turned is in their cells' $0340 bits. */
enum { W2_ONCE = EN_RNG4_E4, W2_CLOCK = EN_RNG4_E5, W2_CLOCK2 = EN_RNG4_E6, PS10_CYCLE = 400 };

/* Sensor (SENSOR_RIGHT 01022500-2, class 2 index $25, $8030A54C: init $80101D58, flying $80102290, signal $80102390; set $67). Once a life each: it comes in at
 * the right edge at $100, faster by an eighth a frame up to $1C0 (Normal). Its beam (class $1C, $8030A648), 14 x 35 px under it, does no harm: when it
 * touches Mega Man the sensor stops in 30 frames, signals 8 frames, and every green belt of the stage runs the other way ($80101A90); 20 frames later
 * it flies off at up to $3C0. HP 2. */
enum { SN_INIT, SN_FLY, SN_STOP, SN_SIGNAL, SN_HOLD, SN_AWAY, SN_BEAM = 0x80 };
static void ai_sensor10(Obj *o)
{
    o->right = 0;
    if (o->phase == SN_BEAM) {                            /* aux: the sensor's slot */
        harmless(o);
        if (en_slot_kind(o->aux) != T_SENSOR10 || R(O_PHASE + o->aux) != SN_FLY) { mm6_music10_sfx_stop(0xA4); o->fate = 2; return; }
        o->x = en_get_x(o->aux); o->y = en_get_y(o->aux);
        en_hold(o, R(0xF3) & 2 ? 11 : 10);
        if (!mm6_music10_sfx_on(0xA4)) mm6_music10_sfx(0xA4);
        return;
    }
    if (o->phase == SN_INIT) {
        const int i = placed(o), bit = 1 << (i < 0 ? 0 : param(o, i) & 3);
        harmless(o); o->hidden = 1;
        if (i < 0 || R(W2_ONCE) & bit) { o->fate = 2; return; }
        W(W2_ONCE, R(W2_ONCE) | bit);
        o->x = (CAM_X + 256 + 8) * 256; o->y -= 256; o->vx = -0x100; o->phase = SN_FLY; o->timer = 0;
        const int s = child(o, px(o->x), px(o->y), 0, SN_BEAM);
        if (s >= 0) W(O_AUX + s, o->slot);
    }
    o->hidden = 0;
    box(o, 1, 3, 16, 24);
    if (en_take_hits(o) == 2) return;
    ++o->timer;
    switch (o->phase) {
    case SN_FLY: {
        int x, y; en_player_pos(&x, &y);
        en_hold(o, o->timer / 10 & 3);
        if (o->timer == 40) o->timer = 0;
        o->x += o->vx;
        if (o->vx > -0x1C0) o->vx = o->vx * 0x120 / 256;
        if (pl_alive() && abs(x - px(o->x)) < 7 + 8 && abs(y - (px(o->y) + 1 + 31)) < 17 + HEAD) { o->phase = SN_STOP; o->timer = 0; o->vy = o->vx / 30; }
        break; }
    case SN_STOP:
        en_hold(o, 0);
        o->x += o->vx;
        if (abs(o->vx) < 0x40) o->vx = 0; else o->vx -= o->vy;
        if (o->timer >= 32) { o->phase = SN_SIGNAL; o->timer = 0; o->vx = o->vy = 0; }
        break;
    case SN_SIGNAL:                                       /* (motion 2: frames 4 5, 4 ticks each) */
        en_hold(o, o->timer <= 4 ? 4 : 5);
        if (o->timer < 8) break;
        SFX10(0x5E, SE9_SWITCH, 0x23);
        if (mm6x_group_on(o->stage, M10_SW_BELT)) mm6_crossover_unswitch_group(o->stage, M10_SW_BELT); else mm6_crossover_switch_group(o->stage, M10_SW_BELT);
        o->phase = SN_HOLD; o->timer = 0;
        break;
    case SN_HOLD:
        en_hold(o, 5);
        if (o->timer >= 20) { o->phase = SN_AWAY; o->timer = 0; o->vx = -0x100; }
        break;
    default:                                              /* (motion 5: frames 6-9, 3 ticks each) */
        en_hold(o, 6 + (o->timer / 3 & 3));
        if (o->timer == 12) o->timer = 0;
        o->x += o->vx;
        if (o->vx > -0x3C0) o->vx = o->vx * 0x120 / 256;
    }
}

/* Presses (PRESS 01051000-2, class 5 index $10, $80304DF8: wait $800ECCE0, fall $800ECD94, up $800ECFC8, crushing $800ED2BC; set $47): a pillar 48 px wide
 * and 192 high, its foot 32 px under the room's top. One clock for all: every 400 frames, 130 later per variant down, it falls at $400 onto the
 * floor (sound $BC), and goes up again so that 158 frames after the start it is back. Its foot hurts for 26 while it falls; Mega Man under it with less than 24 px
 * left is dead. Shots do nothing. It is 72 sprites big: drawn into the background here (press_draw), by the clock alone; the objects only touch. */
enum { PS10_REST = 32, PS10_W = 48, PS10_H = 192, PS10_DOWN = 56 + 102 };
/* the floor under it: 3 px columns, as MM10 looks */
static int press_floor(int k, int x)
{
    for (int y = 16 + PS10_REST + 16; y < 240; y += 16)
        for (int q = 0; q < 3; ++q) if (en_solid(en_tile(k, x - 20 + 10 * q, y))) return y & ~15;
    return 256;
}
/* its foot (our px) at the clock; *st 0 up, 1 falls, 2 stands or rises, 3 it lands now */
static int press_foot(int k, int x, int variant, int *st)
{
    const int t = ((R(W2_CLOCK) << 8 | R(W2_CLOCK2)) + (2 - variant) * 130) % PS10_CYCLE, n = (press_floor(k, x) - 16 - PS10_REST) / 4;
    int off = 0;
    *st = 0;
    if (t < n) { *st = t == n - 1 ? 3 : 1; off = 4 * (t + 1); }
    else if (t < PS10_DOWN - n) { *st = 2; off = 4 * n; }
    else if (t < PS10_DOWN) { *st = 2; off = 4 * (PS10_DOWN - 1 - t); }
    return 16 + PS10_REST + off;
}
static void ai_press10(Obj *o)
{
    o->right = 0; o->hidden = 1; en_hold(o, 0);
    W(O_INBOX + o->slot, 0);
    if (!o->phase) { o->aux = placed(o); if (o->aux < 0) { o->fate = 2; return; } o->phase = 1; }
    int st, x, y; en_player_pos(&x, &y);
    const int foot = press_foot(o->stage, px(o->x), param(o, o->aux) & 3, &st), dx = abs(x - px(o->x));
    if (st == 3) { SFX10(0xBC, SE9_QUAKE, 0x3B); }
    if (st & 1) {
        if (pl_alive() && dx <= 24 && y > foot - 24) {
            int fy = y + 4;
            while (fy < 240 && !wall(o, x - 6, fy) && !wall(o, x + 6, fy)) ++fy;
            if (fy < 240 && fy - foot < 24) { W(O_HP, 0x80); o->cls = 0; return; }   /* MM6 runs his death */
        }
        o->y = (foot - 2) * 256;
        o->cls = 0xDF; o->hitbox = (uint8_t)en_hitbox(PS10_W + 4, 16);
        return;
    }
    solid_box(o, 0x50, PS10_W, 68);                         /* (MM6 has no box as high: the part beside him) */
    int cy = y < foot - 34 ? y : foot - 34;
    if (cy < 8) cy = 8;
    o->y = cy * 256;
}
static uint8_t s_prpic[PS10_H][PS10_W];                        /* set $47 frame 0: 0 nothing, 1 black, 2-4 the pillar's greys, 5 6 the foot's browns */
static uint8_t s_prnes[7];
static int press_picture(void)
{
    static int made;
    if (made) return made > 0;
    const int g10 = s_g10;
    s_g10 = 1;
    memset(s_prpic, 0, sizeof s_prpic);
    s_prnes[1] = 0x0F;
    int ok = layout_put(0x47, 0, s_prpic[0], PS10_W, PS10_H, PS10_W / 2, PS10_H / 2) && set_nes(0x47, 10, &s_prnes[2]) && set_nes(0x47, 11, &s_prnes[3]) && set_nes(0x47, 12, &s_prnes[4])
             && set_nes(0x47, 14, &s_prnes[5]) && set_nes(0x47, 15, &s_prnes[6]);
    s_g10 = g10;
    for (int i = 0; ok && i < PS10_H * PS10_W; ++i) { uint8_t *v = (uint8_t *)s_prpic + i; *v = *v == 0 ? 0 : *v >= 10 && *v <= 12 ? *v - 8 : *v >= 14 ? *v - 9 : 1; }
    made = ok ? 1 : -1;
    return ok;
}
/* the BG row the pillar's greys go into: one that nothing in the picture uses; -1 none */
static int press_row(int s)
{
    unsigned used = 1;
    const int cam = CAM_X;
    for (int c = cam >> 4; c <= (cam + 255) >> 4; ++c)
        for (int r = 0; r < 15; ++r) {
            uint8_t t[4], pal;
            if (mm6x9_cell(s, c >> 4, c & 15, r, t, &pal) >= 0 && (t[0] | t[1] | t[2] | t[3])) used |= 1u << pal;
        }
    for (int r = 3; r > 0; --r) if (!(used >> r & 1)) return r;
    return -1;
}
static void press_draw(int k)
{
    const int s = mm6x_x9_stage(k), cam = CAM_X, page = R(0x57);
    const Mm2Stage *g = &s_st[s].def;
    static uint8_t t[256][16];
    int used = 0, grey = -2;
    const int first = mm6x9_ntiles(s);
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!chr || len < 0x2000) return;
    for (int i = 0; i < g->nobj; ++i) {
        const Mm2Obj *b = &s_st[s].obj[i];
        const int x = b->screen * 256 + b->x;
        if (b->type != T_PRESS10 || x + 24 <= cam || x - 24 >= cam + 256 || !press_picture()) continue;
        if (grey == -2) {
            grey = press_row(s);
            if (grey > 0) { mm6x9_lend_rows(page, 1u << grey); put_colours(0x0361 + 4 * grey, &s_prnes[2]); }
        }
        const uint8_t *pp = mm6x9_page_palette(s, page);
        int st, brown = 1;
        long bd = 0;
        for (int r = 1; r < 4; ++r) {                     /* the foot: the room's row with colours like its two */
            long d = 0;
            for (int v = 5; r != grey && v < 7; ++v) { long m = 1L << 30; for (int c = 1; c < 4; ++c) { const long e = nes_d(s_prnes[v], pp[4 * r + c]); if (e < m) m = e; } d += m; }
            if (r != grey && (!bd || d < bd)) { bd = d + 1; brown = r; }
        }
        const int foot = press_foot(k, x, s_st[s].par[i] & 3, &st);
        for (int cy = 0; cy < 15; ++cy)                   /* (below its foot: the room again) */
            for (int cx = (x - 24) >> 4; cx < (x + 24) >> 4; ++cx) {
                uint8_t tile[4], p;
                if (cx * 16 + 16 <= cam || cx * 16 >= cam + 256 || mm6x9_cell(s, cx >> 4, cx & 15, cy, tile, &p) < 0) continue;
                if (cy * 16 < foot) {
                    const int head = foot - 16 < cy * 16 + 8 || grey < 0;   /* mostly the foot's */
                    const uint8_t *c3 = head ? pp + 4 * brown + 1 : &s_prnes[2];
                    uint8_t near[7] = {0};
                    p = (uint8_t)(head ? brown : grey);
                    for (int v = 2; v < 7; ++v) { long m = nes_d(s_prnes[v], 0x0F); for (int c = 0; c < 3; ++c) { const long e = nes_d(s_prnes[v], c3[c]); if (e < m) { m = e; near[v] = (uint8_t)(c + 1); } } }
                    for (int q = 0; q < 4; ++q) {
                        uint8_t n[16] = {0};
                        int j = 0;
                        for (int yy = 0; yy < 8; ++yy)
                            for (int xx = 0; xx < 8; ++xx) {
                                const int Y = cy * 16 + (q >> 1) * 8 + yy - (foot - PS10_H), X = cx * 16 + (q & 1) * 8 + xx - (x - 24);
                                const int v = Y >= 0 && Y < PS10_H ? near[s_prpic[Y][X]] : 0;
                                n[yy] |= (uint8_t)((v & 1) << (7 - xx)); n[yy + 8] |= (uint8_t)((v >> 1) << (7 - xx));
                            }
                        while (j < used && memcmp(t[j], n, 16)) ++j;
                        if (first + j > 255) { tile[q] = 0; continue; }
                        if (j == used) memcpy(t[used++], n, 16);
                        tile[q] = (uint8_t)(first + j);
                    }
                }
                if (!ice_shown10(cx * 16, cy * 16, tile) || cy * 16 < foot + 16) en_put_cell(cx * 16, cy * 16, tile, p);
            }
    }
    for (int j = 0; j < used; ++j)
        if (memcmp(chr + (first + j) * 16, t[j], 16)) for (int b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)((first + j) * 16 + b), t[j][b]);
}
static void tick_wily2(int k)
{
    if (!sram()[ICE_MARK] || !pl_alive()) {               /* a new start (tick_chill sets the mark) */
        W(W2_ONCE, 0); W(W2_CLOCK, 0); W(W2_CLOCK2, 0);
        if (mm6x_group_on(k, M10_SW_BELT))                /* (the bits alone: the picture stays until the restart draws it) */
            for (int p = 0; p < mm6_crossover_pages(k); ++p)
                for (int i = 16; i < 240; ++i)
                    if (mm6x9_switch(mm6x_x9_stage(k), p, i & 15, i >> 4) == M10_SW_BELT) mm6_crossover_switch_set(k, p * 256 + (i & 15) * 16, i & 0xF0, M10_SW_BELT, 0);
        if (!pl_alive()) return;
    }
    const int c = ((R(W2_CLOCK) << 8 | R(W2_CLOCK2)) + 1) % PS10_CYCLE;
    W(W2_CLOCK, c >> 8); W(W2_CLOCK2, c & 255);
    press_draw(k);
}
#endif

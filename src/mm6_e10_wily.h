/* [MM10] Wily's castle (st09-st0d): each stage's frame, and its enemies and gimmicks that no Robot Master's stage has (read like the
 * other mm6_e10_*.h: mm6_e10_all.h). */
#ifdef E10_ENUM
       T_LIFT10,
#endif
#ifdef E10_ROWS
    {M10(0x10051100u), T_LIFT10, 96, 32, 0x48, "MM10 Wily 3 lift", 0x7F, 0, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},   /* (its black is left out: the shaft is black) */
#endif
#ifdef E10_CASES
    case T_LIFT10: return ai_lift10;
#endif
#ifdef E10_TICK
    case 8: if (!tick_archive10(k)) cyber_tick(k); break; /* Wily 1: the Weapons Archives; Sheep Man's vanishing blocks */
    case 9: if (!crab_tick10(k)) tick_chill(k); break;   /* Wily 2: its boss (mm6_c10_crab.h) or Chill Man's ice */
    case 10: tick_wily3(k); break;                       /* Wily 3: the lift */
    case 11: machine_draw10(mm6x_x9_stage(k)); break;    /* Wily 4: the Wily Machine (mm6_c10_machine.h) */
    case 12: low_gravity10(); capsule10_draw(k); break;                   /* Wily 5: the capsule and its copy (mm6_c10_capsule.h) */
#endif
#ifdef E10_CODE
/* Wily 3's lift (class 5 index $11, $80305960: init $800EDCD0, run $800EDEE0, states $80305978; set $48), 96 x 32 px. It waits 240 frames
 * ($800EE4D0), then goes up at $100 (every difficulty) and the floor it stood on is gone. Mega Man more than 16 px beside its middle makes it go
 * that way: 4 / 256 a frame against its way, 2 up to $100, 2 less with nobody at a side and 0 under $20 ($800EE338); its middle stays 48 px
 * inside the view. In the shaft's last room it stops with its middle on the lowest cells' line, and a block of the way out appears every 5 frames
 * ($800EE738). MM10's camera goes up with it, pixel by pixel; MM6 changes rooms, as for Splash Woman's bubbles (on_up9), the lift with him.
 * Who falls off is lost: these rooms have no way down.
 * The lift is made by the stage's frame; its state is in the stage RAM, the object's own is lost with every room change. */
enum { LT_STEP = 0, LT_PAGE, LT_X, LT_XF, LT_VX, LT_VXF, LT_Y, LT_TIME, LT_CELL, LT_SIDE };
enum { LS_NONE, LS_WAIT, LS_UP, LS_BUILD, LS_DONE };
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
        if (px(o->y) > (m[LT_PAGE] == last ? 224 : 34)) o->y -= 0x100;      /* (34: he is on his way to the next room) */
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
/* MM6's test "does he climb out at the top": yes, on the lift or jumping on it */
static int lift10_up(int s)
{
    int last;
    if (mm6x10_lift(s, R(O_XPAGE), NULL, &last) < 0 || R(O_XPAGE) == last || R(0x94) == 4 || R(O_YPAGE) || R(O_Y) >= 8 || !pl_alive()) return 0;
    const int i = lift10_slot();
    return i >= 0 && !R(O_YPAGE + i) && abs(px(en_get_x(i)) - px(en_get_x(0))) <= 56 && R(O_Y + i) - R(O_Y) <= 64;
}
/* Wily 5, all of it: 40 % of gravity for Mega Man (the stage's own handler $8010A69C, $80074E40 with $28; $80072540 in the air, $8007265C falling):
 * $19 a frame, not $40, with the same start and the same $700 at most. MM6 has added its $40 when this runs. */
static void low_gravity10(void)
{
    const int v = (int16_t)(R(O_VX) << 8 | R(O_VXSUB));  /* (his y speed is there) */
    if (!pl_alive() || R(0x94) != 7 || R(0x58) || v >= 0x700) return;
    W(O_VX, (uint8_t)((v - 0x27) >> 8)); W(O_VXSUB, (uint8_t)(v - 0x27));
}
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
        m[LT_STEP] = p == first ? LS_WAIT : LS_UP; m[LT_TIME] = 240; m[LT_PAGE] = (uint8_t)p; m[LT_X] = 128; m[LT_Y] = 224;
    }
    if (p != m[LT_PAGE]) {
        if (R(O_Y) < 0xB0) return;                        /* (still changing) */
        m[LT_PAGE] = (uint8_t)p; m[LT_Y] = (uint8_t)(R(O_Y) + 28 > 238 ? 238 : R(O_Y) + 28);
    }
    if (lift10_slot() >= 0) return;
    const int s = en_spawn(k, T_LIFT10, p * 256 + m[LT_X], m[LT_Y], 0);
    if (s >= 0) { W(O_PHASE + s, 0x80); W(O_XSUB + s, m[LT_XF]); }
}
#endif

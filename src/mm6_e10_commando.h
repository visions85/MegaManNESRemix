/* [MM10] Commando Man's stage: its enemies and gimmicks (read five times by mm6_enemies9x.c: mm6_e10_all.h). */
#ifdef E10_ENUM
    T_MET10, T_MINE10, T_COPTER10, T_ANT10, T_ANT10B, T_PARA10, T_STORM10L, T_STORM10R,
#endif
#ifdef E10_MAPS
    {T_COMBOMB10, 0, {0, 13, 14, 3, 0, 0, 14, 15}, 0},       /* the Robot Master's bombs (mm6_b10_commando.h): red his row 3, the rest row 1 */
#endif
#ifdef E10_ROWS
    {M10(0x01020d00u), T_MET10, 17, 18, 0x17, "MM10 Met", 1, 2, -8, {0, 0, 0, 2 | OWN}, 0, 0, 0, 26},
    {M10(0x01020900u), T_MINE10, 16, 6, 0x0E, "MM10 ground mine", 1, 3, -3, {0, 0, 0, 3}, 0, 0, -1, 0},
    {M10(0x01021101u), T_COPTER10, 20, 23, 0x1E, "MM10 mine breaker", 1, 3, -2, {1, 0, 0, 2 | OWN}, 0x7C00, 0, -1, 0},
    {M10(0x01021f00u), T_ANT10, 19, 14, 0x41, "MM10 ant lion (buried)", 4, 3, -7, {0, 0, 0, 3 | OWN}, 8, 0, -1, 0},
    {M10(0x01021f01u), T_ANT10B, 19, 14, 0x41, "MM10 ant lion", 4, 3, -7, {0, 0, 0, 3 | OWN}, 8, 0, -1, 0},
    {M10(0x01022000u), T_PARA10, 12, 12, 0x3A, "MM10 parachute bomb", 1, 4, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x01050e00u), T_STORM10L, 16, 16, 0x3D, "MM10 sandstorm (left)", 0x7F, 0, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x01050e01u), T_STORM10R, 16, 16, 0x3D, "MM10 sandstorm (right)", 0x7F, 0, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef E10_CASES
    case T_MET10: return ai_met10;
    case T_MINE10: return ai_mine10;
    case T_COPTER10: return ai_copter10;
    case T_ANT10: case T_ANT10B: return ai_ant10;
    case T_PARA10: return ai_para10;
    case T_STORM10L: case T_STORM10R: return ai_storm10;
#endif
#ifdef E10_TICK
    case 3: tick_commando(k); break;
#endif
#ifdef E10_CODE
/* Stage RAM. Sand: $F3 of the last frame he sank in it, 1 once he did. Storm: 1 / 2 while it blows here, to the left /
 * right (set by its object, cleared by the tick, so it ends with the object). */
enum { CM_SAND_F, CM_SAND_ON, CM_STORM, CM_TINT, CM_GUSTS, CM_ROW, CM_ROW1, CM_ROW2, CM_ROW3 };   /* .., gusts are out, the room's sprite row 3 is put away in the next three */
static int storm10(void) { const int d = sram()[CM_STORM] & 3; return d == 1 ? -1 : d == 2 ? 1 : 0; }
static void commando_fall10(Obj *o) { o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40; }

/* Met (MET 01020D00; class $802F3480, set $17). Under its helmet ($800A34D8) for $14 frames, later $78, counted only
 * while Mega Man is within 64 px across; then ($800A37E0) it turns to him and gets up (frames 2, 3, 4: 2, 7, 7 ticks),
 * fires three pellets ($200, level and $20 / 256 of a turn up and down, from 8 px up), waits $1E frames, walks at $1C0
 * ($800A3604; frames 3, 4, 7 ticks) for 56 px or to a wall, and hides again (4 ticks of frame 1 first). It falls at +$40
 * a frame. Shots bounce off the closed helmet. The sandstorm keeps it closed. The pellet: our frame 5.
 * phase M10_*; vx: px walked (8.8), a pellet's speed. */
enum { M10_INIT, M10_HIDE, M10_OPEN, M10_WAIT, M10_WALK, M10_SHUT, M10_SHOT = 0x80, M10_FLY = 0x84 };
static void ai_met10(Obj *o)
{
    if (o->phase >= M10_SHOT) {
        if (o->phase < M10_FLY) {
            static const uint8_t ang[3] = {0x00, 0x20, 0xE0};
            const int a = ang[o->phase & 3] << 8;
            o->vx = (o->right ? 2 : -2) * sin256(a + 0x4000); o->vy = 2 * sin256(a); o->phase = M10_FLY;
        }
        shot_box(o, 2, 6, 6);
        en_hold(o, 5);
        o->x += o->vx; o->y += o->vy;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    int x, y; en_player_pos(&x, &y);
    if (o->phase == M10_INIT) { settle(o); o->right = x > px(o->x); o->phase = M10_HIDE; o->timer = 0x14; }
    const int shut = o->phase == M10_HIDE || o->phase == M10_SHUT || (o->phase == M10_OPEN && o->timer < 9);
    box(o, shut ? 6 : 1, 2, shut ? 16 : 17, shut ? 14 : 18);
    if (en_take_hits(o) == 2) return;
    int ground = wall(o, px(o->x) - 6, feet(o)) || wall(o, px(o->x) + 6, feet(o));
    if (!ground) {
        o->y += o->vy; commando_fall10(o);
        if (o->vy > 0 && (wall(o, px(o->x) - 6, feet(o)) || wall(o, px(o->x) + 6, feet(o)))) { set_feet(o, feet(o) & ~15); o->vy = 0; ground = 1; }
    } else o->vy = 0;
    switch (o->phase) {
    case M10_HIDE:
        en_hold(o, 0);
        if (storm10()) { o->timer = 0x78; break; }
        if (abs(x - px(o->x)) >= 64 || !ground) break;
        if (--o->timer) break;
        o->right = x > px(o->x); o->phase = M10_OPEN; o->timer = 0;
        break;
    case M10_OPEN:
        en_hold(o, o->timer < 2 ? 2 : o->timer < 9 ? 3 : 4);
        if (++o->timer < 16) break;
        for (int i = 0; i < 3; ++i) child(o, px(o->x), feet(o) - 8, o->right, M10_SHOT | i);
        SFX10(SE10_EM_SHOT, SE9_SHOT, 0x23);
        o->phase = M10_WAIT; o->timer = 0x1E;
        break;
    case M10_WAIT: en_hold(o, 4); if (!--o->timer) { o->phase = M10_WALK; o->vx = 0; } break;
    case M10_WALK:
        en_hold(o, 3 + (o->timer++ / 7 & 1));
        o->x += o->right ? 0x1C0 : -0x1C0; o->vx += 0x1C0;
        if (wall(o, px(o->x) + (o->right ? 7 : -7), feet(o) - 8)) { o->x -= o->right ? 0x1C0 : -0x1C0; o->vx = 56 * 256; }
        if (o->vx >= 56 * 256) { o->phase = M10_SHUT; o->timer = 4; }
        break;
    case M10_SHUT: en_hold(o, 1); if (!--o->timer) { o->phase = M10_HIDE; o->timer = 0x78; } break;
    }
}

/* Ground mine (MINE_GROUND 01020900; class $802F1350, set $E): blinks (frames 0, 1; 9 ticks), a row of cells above the
 * sand. Shot, touched ($8009B1A4) or hit by the breaker's bomb it blows a pit ($8009B944) of 3 x 3 cells, a row every 5
 * frames, the middle cell first, a small explosion in each; two rows under it are drawn again as the sand's new top. The
 * cells are the terrain's (M9_SW_PIT). It is not there again once its pit is.
 * phase MN_*; timer; aux the row; vx, vy the mine's own cell (px). */
enum { MN_INIT, MN_ON, MN_DIG, MN_POP = 0x80 };
static int pit10(const Obj *o, int x, int y)             /* the cell of a pit, still whole */
{
    return mm6_crossover_switch_at(o->stage, x, y, M9_SW_PIT);
}
static void ai_mine10(Obj *o)
{
    if (o->phase == MN_POP) { harmless(o); o->hidden = 1; o->fate = 5; return; }
    if (o->phase == MN_INIT) {
        if (!en_player_placed()) { harmless(o); o->hidden = 1; return; }   /* (a restart: tick_commando fills the pits first) */
        if (pit10(o, px(o->x), px(o->y)) < 0) { harmless(o); o->fate = 2; return; }
        o->vx = px(o->x) & ~15; o->vy = px(o->y) & ~15;
        o->y -= 3 * 256;
        o->phase = MN_ON;
    }
    if (o->phase == MN_ON) {
        const int touched = touches_player(o, 16, 6);
        box(o, 1, 3, 16, 6);
        en_hold(o, o->timer / 9 & 1);
        o->timer = (o->timer + 1) % 18;
        if (en_take_hits(o) || (touched && pl_alive())) { o->fate = 0; o->hp = 1; o->flash = 0; o->phase = MN_DIG; o->timer = o->aux = 0; SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); }
        return;
    }
    harmless(o); o->hidden = 1; o->flash = 0; o->fate = 0;
    if (o->timer) { --o->timer; return; }
    o->timer = 4;
    for (int q = 0; q < 3; ++q) {                        /* the middle of row aux, the sides of the row over it */
        const int r = q ? o->aux - 1 : o->aux, x = o->vx + 8 + (q == 1 ? -16 : q == 2 ? 16 : 0), y = o->vy + 16 * r + 8;
        if (r < 0 || r > 4) continue;
        const int c = pit10(o, x, y);
        if (c < 0) continue;
        mm6_crossover_switch(o->stage, c);
        if (r < 3) child(o, x, y, 0, MN_POP);
    }
    if (o->aux && o->aux < 3) SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27);
    if (++o->aux > 5) o->fate = 2;
}

/* Ant lion (ANT_LION 01021F00, 01021F01; class $80303100, set $41). 00 is under the sand, unseen, until a mine has dug it
 * out; then it falls onto the floor. It sits (frame 0) for 90 frames ($8067ADC8), then throws four times, 20 frames apart
 * ($8067ADCC): frame 2 for 3 ticks, a ball from 14 px up; the four speeds (table at $800E2DD4's r4) in turn, from a chance one.
 * The ball falls at +$40 a frame, up to $700, and bursts on terrain; it can be shot.
 * phase AL_*; timer; aux: throws done | the next speed << 4. */
enum { AL_INIT, AL_FALL, AL_IDLE, AL_THROW, AL_BALL = 0x80, AL_FLY = 0x84 };
static void ai_ant10(Obj *o)
{
    if (o->phase >= AL_BALL) {
        if (o->phase < AL_FLY) {
            static const int16_t v[4][2] = {{0x140, -0x700}, {-0x110, -0x500}, {0x110, -0x500}, {-0x140, -0x700}};
            o->vx = v[o->phase & 3][0]; o->vy = v[o->phase & 3][1]; o->phase = AL_FLY; o->hp = 1;
        }
        box(o, 1, 3, 8, 8);
        if (en_take_hits(o)) { o->fate = 5; return; }
        en_hold(o, 3);
        o->x += o->vx; o->y += o->vy; commando_fall10(o);
        if (px(o->y) >= 0 && (wall(o, px(o->x), px(o->y) + (o->vy > 0 ? 4 : -4)) || wall(o, px(o->x) + (o->vx > 0 ? 4 : -4), px(o->y)))) o->fate = 5;
        return;
    }
    if (o->phase == AL_INIT) {
        if (!en_player_placed() || wall(o, px(o->x), px(o->y))) { harmless(o); o->hidden = 1; return; }
        o->phase = AL_FALL; o->vy = 0;
    }
    o->right = 0;
    box(o, 1, 3, 19, 14);
    if (en_take_hits(o) == 2) return;
    if (!wall(o, px(o->x), feet(o))) {
        o->y += o->vy; commando_fall10(o);
        if (!wall(o, px(o->x), feet(o))) { en_hold(o, 0); return; }
        set_feet(o, feet(o) & ~15); o->vy = 0;
    }
    switch (o->phase) {
    case AL_FALL: o->phase = AL_IDLE; o->timer = 90; o->aux = 0; /* fall through */
    case AL_IDLE:
        en_hold(o, o->timer > 60 && o->timer <= 76 ? o->timer / 4 & 1 : 0);   /* (motion 2: its claws) */
        if (!--o->timer) { o->phase = AL_THROW; o->timer = 20; o->aux = (rnd(o) & 3) << 4; }
        break;
    case AL_THROW:
        en_hold(o, (o->aux & 15) && o->timer > 17 ? 2 : (o->aux & 15) ? 1 : 0);
        if (--o->timer) break;
        if ((o->aux & 15) == 4) { o->phase = AL_IDLE; o->timer = 90; o->aux = 0; break; }
        child(o, px(o->x), feet(o) - 14, 0, AL_BALL | (o->aux >> 4 & 3));
        SFX10(SE10_EM_CANNON, SE9_CANNON, 0x27);
        o->aux = ((o->aux & 15) + 1) | ((o->aux >> 4) + 1 & 3) << 4;
        o->timer = 20;
        break;
    }
}

/* Mine breaker (MINE_BREAK_ENEMY 01021101; class $802F5DA8, set $1E): a helicopter that looks for mines. It waits over the
 * picture until Mega Man is past it, comes down at $600 and stops at its placement's height ($800BA9BC: it brakes over the
 * last 48 px), then flies right ($800BAC40) from $40, +$40 a frame up to $280 (frames 0, 1; 4 ticks). It brakes to stop over
 * a mine 42 px ahead of it (its beam: 150 px down) at full speed, or 80 px ahead of Mega Man when it is 48 px past him; still, 8
 * frames later it drops a bomb (frames 2, 3), waits 8 and flies on ($800BAE34).
 * The bomb ($802F6018, frame 10) falls from $40, +$40 a frame up to $700; it blows up mines. On a floor ($800BD284) it
 * bursts and sends a row of three spikes to each side, one every 5 frames, 8 px apart ($800BD0C0: frames 11-14, 4 ticks
 * each), as far as the floor goes. Shot in the air it just bursts.
 * phase CP_*; timer; aux: 1 = it has bombed Mega Man (until he is ahead again), a spike's number; vy: the height it stops at (px). */
enum { CP_INIT, CP_LOOK, CP_DOWN, CP_FLY, CP_BRAKE, CP_BOMB, CP_LEAVE, CP_DROP = 0x80, CP_SPIKE = 0x90 };
static void ai_copter10(Obj *o)
{
    if (o->phase >= CP_SPIKE) {
        harmless(o);
        box(o, 0xD, 3, 8, 36);
        o->vx = o->vy = 0;
        en_hold(o, 11 + o->timer / 4);
        if (++o->timer == 6 && o->aux < 3) {
            const int x = px(o->x) + (o->right ? 8 : -8), f = px(o->y);
            if (wall(o, x, f) && !wall(o, x, f - 8)) { const int s = child(o, x, f, o->right, CP_SPIKE); if (s >= 0) W(O_AUX + s, o->aux + 1); }
        }
        if (o->timer >= 16) o->fate = 2;
        return;
    }
    if (o->phase == CP_DROP) {
        o->hp = 1;
        box(o, 1, 3, 12, 8);
        if (en_take_hits(o)) { o->fate = 5; return; }
        en_hold(o, 10);
        if (o->vy < 0x40) o->vy = 0x40;
        o->y += o->vy; commando_fall10(o);
        for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i)
            if (en_slot_kind(i) == T_MINE10 && R(O_PHASE + i) == MN_ON && abs(px(en_get_x(i)) - px(o->x)) < 14 && abs(px(en_get_y(i)) - px(o->y)) < 10) {
                W(O_PHASE + i, MN_DIG); W(O_TIMER + i, 0); W(O_AUX + i, 0);
                SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = 5; return;
            }
        if (wall(o, px(o->x), px(o->y) + 4)) {
            const int f = (px(o->y) + 4) & ~15;
            for (int d = 0; d < 2; ++d)
                if (wall(o, px(o->x) + (d ? 8 : -8), f) && !wall(o, px(o->x) + (d ? 8 : -8), f - 8)) { const int s = child(o, px(o->x) + (d ? 8 : -8), f, d, CP_SPIKE); if (s >= 0) W(O_AUX + s, 1); }
            SFX10(SE10_EM_BOMB_LAND, SE9_EXPLOSION, 0x27);
            o->fate = 5;
        }
        return;
    }
    int x, y; en_player_pos(&x, &y);
    if (o->phase == CP_INIT) { o->vy = px(o->y) - 2; o->y = 4 * 256; o->phase = CP_LOOK; }
    o->right = 1;
    if (o->phase == CP_LOOK) {
        harmless(o); o->hidden = 1;
        if (x - px(o->x) <= 1) return;
        o->phase = CP_DOWN; o->vx = 0;
    }
    box(o, 1, 3, 20, 23);
    if (en_take_hits(o) == 2) return;
    en_hold(o, (o->phase == CP_BOMB || o->phase == CP_LEAVE ? 2 : 0) + (R(0xF3) >> 2 & 1));
    switch (o->phase) {
    case CP_DOWN: {
        const int left = o->vy * 256 - o->y;             /* v = sqrt(2 a d): $600 at 48 px */
        const int v = left >= 48 * 256 ? 0x600 : (int)isqrt((uint32_t)left * 192u);
        o->y += v < 0x40 ? 0x40 : v;
        if (o->y >= o->vy * 256) { o->y = o->vy * 256; o->phase = CP_FLY; o->vx = 0; }
        break;
    }
    case CP_FLY: {
        o->vx = o->vx + 0x40 > 0x280 ? 0x280 : o->vx + 0x40;
        o->x += o->vx;
        if (x > px(o->x)) o->aux = 0;
        if (o->vx < 0x280 || wall(o, px(o->x), px(o->y))) break;
        int to = -1;
        for (int i = FIRST_SLOT; i <= LAST_SLOT && to < 0; ++i) {
            const int mx = px(en_get_x(i)), my = px(en_get_y(i));
            if (en_slot_kind(i) == T_MINE10 && R(O_PHASE + i) == MN_ON && mx - px(o->x) >= 36 && mx - px(o->x) <= 52 && my > px(o->y) + 4 && my < px(o->y) + 158) to = mx;
        }
        if (to < 0 && !o->aux && px(o->x) - x > 48) { to = x + 80; o->aux = 1; if (to < px(o->x) + 8) to = px(o->x) + 8; }
        if (to >= 0) { o->phase = CP_BRAKE; o->timer = to - px(o->x) > 255 ? 255 : to - px(o->x); o->vx = 0x280; }
        break;
    }
    case CP_BRAKE: {                                     /* timer: px left when it began; it slows evenly over them */
        const int a = 0x280 * 0x280 / (2 * 256 * (o->timer ? o->timer : 1));
        o->vx -= a ? a : 1;
        if (o->vx <= 0) { o->vx = 0; o->phase = CP_BOMB; o->timer = 8; break; }
        o->x += o->vx;
        break;
    }
    case CP_BOMB:
        if (--o->timer) break;
        if (!wall(o, px(o->x), px(o->y))) child(o, px(o->x), px(o->y) + 10, 1, CP_DROP);
        o->phase = CP_LEAVE; o->timer = 8;
        break;
    case CP_LEAVE: if (!--o->timer) { o->phase = CP_FLY; o->vx = 0; } break;
    }
}

/* Parachute bomb (PARACHUTE 01022000; class $80303220, set $3A). Its place, in a pit, sends one up while Mega Man is within 48
 * px across, another every $96 frames. It rises from under the picture at $400 (frames 0, 1; 2 ticks); more than 80 px up and
 * 24 px over Mega Man it slows down over 48 px, its parachute comes out (frames 4, 2, 3, 5: 6, 10, 6, 4 ticks) and it sinks ($800E4810)
 * at $100, swinging: 30 frames a side, each swing slowing to nothing, the first (20 frames, half as wide) towards Mega Man (frames
 * 6, 7 / 8: 10, 20 ticks). Bomb and parachute are hit apart: without the parachute the bomb falls (frame 3; +$40 a frame up to
 * $700). Terrain, Mega Man or a shot sets it off: a blast of 32 x 32 px for 12 frames, damage 4. The sandstorm carries it
 * off, 8 / 256 px a frame a frame, up to $100.
 * Swinging, two objects: the parachute (PC_CHUTE, the picture; vx the swing's speed, aux its frames, | $80 to the right) and the
 * bomb (PC_BODY, unseen; aux the parachute's slot). The swing's width is ours (32 px): MM10's comes from a table filled at run time.
 * phase PC_*. */
enum { PC_SPAWN, PC_RISE = 0x80, PC_SLOW, PC_OPEN, PC_CHUTE, PC_BODY, PC_FALL, PC_BLAST, PC_GONE };
enum { PC_WIDTH = 32 };
static void para_blast(Obj *o)
{
    o->phase = PC_BLAST; o->timer = 12; o->vx = o->vy = 0; o->hidden = 0; o->fate = 0; o->hp = 1; o->flash = 0;
    W(O_INBOX + o->slot, 0); box(o, 0xD, 4, 32, 32);
    SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); en_show_burst(o);
}
static int chute_frame(const Obj *o) { const int t = o->aux & 0x7F; return t < 10 ? 0 : o->aux & 0x80 ? 1 : 2; }
static void ai_para10(Obj *o)
{
    int x, y; en_player_pos(&x, &y);
    if (o->phase < PC_RISE) {
        harmless(o); o->hidden = 1;
        if (o->timer) --o->timer;
        if (o->timer || abs(x - px(o->x)) >= 48 || !pl_alive()) return;
        child(o, px(o->x), 238, 0, PC_RISE); o->timer = 0x96;
        return;
    }
    if (o->phase == PC_GONE) { harmless(o); o->hidden = 1; o->fate = 2; return; }
    if (o->phase == PC_BLAST) {
        W(O_INBOX + o->slot, 0); box(o, 0xD, 4, 32, 32); o->fs = -1;
        if (!--o->timer) o->fate = 2;
        return;
    }
    const int wind = storm10();
    if (o->phase == PC_CHUTE) {
        box(o, 1, 0, 16, 13);
        if (en_take_hits(o)) { o->fate = 5; return; }
        const int half = (o->timer & 0x80) != 0;         /* past the first, half swing */
        const int n = half ? 30 : 20, v = (half ? 2 * PC_WIDTH : PC_WIDTH) * 256 / n, t = o->aux & 0x7F;
        const int step = v - v * t / n;
        o->x += o->aux & 0x80 ? step : -step;
        o->x += o->vx;
        o->vx += wind * 8; if (o->vx > 0x100) o->vx = 0x100; if (o->vx < -0x100) o->vx = -0x100;
        o->y += 0x100;
        if (t + 1 >= n) { o->aux = (o->aux & 0x80) ^ 0x80; o->timer |= 0x80; } else ++o->aux;
        en_hold(o, 6 + chute_frame(o));
        if (px(o->y) > 236) o->fate = 2;
        return;
    }
    if (o->phase == PC_BODY) {
        const int c = o->aux;
        if (en_slot_kind(c) != T_PARA10 || R(O_PHASE + c) != PC_CHUTE) { o->phase = PC_FALL; o->vy = 0; o->vx = 0; }
        else {
            const int t = R(O_AUX + c) & 0x7F, side = t < 10 ? 0 : R(O_AUX + c) & 0x80 ? -10 : 10;
            o->x = en_get_x(c) + side * 256; o->y = en_get_y(c) + (side ? 11 : 15) * 256;
            o->hidden = 1;
        }
    }
    box(o, 1, 4, 12, 12);
    if (en_take_hits(o) || touches_player(o, 12, 12)
        || (o->phase >= PC_BODY && px(o->y) < 240 && (wall(o, px(o->x), px(o->y) + 6) || wall(o, px(o->x) - 6, px(o->y)) || wall(o, px(o->x) + 6, px(o->y))))) {
        if (o->phase == PC_BODY) W(O_PHASE + o->aux, PC_GONE);
        para_blast(o);
        return;
    }
    switch (o->phase) {
    case PC_RISE:
        en_hold(o, o->timer++ >> 1 & 1);
        o->y -= 0x400; o->vy = -0x400;
        if (px(o->y) < 239 - 80 && px(o->y) < y - 24) o->phase = PC_SLOW;
        if (px(o->y) < 8) o->phase = PC_SLOW;
        break;
    case PC_SLOW:                                        /* $400 to nothing in 48 px: $2B a frame */
        en_hold(o, o->timer++ >> 1 & 1);
        o->y += o->vy; o->vy += 0x2B;
        if (o->vy >= 0) { o->phase = PC_OPEN; o->timer = 0; }
        break;
    case PC_OPEN: {
        const int t = o->timer++;
        en_hold(o, t < 6 ? 4 : t < 16 ? 2 : t < 22 ? 3 : 5);
        o->y += o->vy; o->vy = o->vy + 0x2B > 0x300 ? 0x300 : o->vy + 0x2B;
        if (t < 25) break;
        const int s = child(o, px(o->x), px(o->y) - 16, 0, PC_CHUTE);
        if (s < 0) { o->phase = PC_FALL; break; }
        W(O_AUX + s, x > px(o->x) ? 0x80 : 0); W(O_TIMER + s, 0);
        o->phase = PC_BODY; o->aux = s; o->vx = o->vy = 0;
        break;
    }
    case PC_FALL:
        en_hold(o, 3);
        o->hidden = 0;
        o->y += o->vy; commando_fall10(o);
        break;
    }
}

/* Sandstorm (SAND_STROM 01050E00 to the left, 01 to the right; class $80300DA8, set $3D). From its place on it goes with Mega Man
 * ($800DFCB8), blows for 180 frames ($8067AD58), and again 240 frames after its end ($8067AD60). MM10 draws a curtain of sand over the
 * whole picture that comes in from the side the wind blows from, 16 px every 6 frames, and leaves the same way; while it is over
 * Mega Man it pushes him $100 a frame. Here, what an NES could show: gusts, made of the curtain's grained edges, across
 * the picture at the curtain's speed, and the background in sand colours while the curtain would cover it.
 * phase SAND_*; timer, aux: the storm's frame (low, high); vx: the placement's x. A gust: its frame (timer). */
enum { SAND_INIT, SAND_BLOW, SAND_REST, SAND_GUST = 0x80 };
enum { SAND_BLOWS = 180, SAND_CROSS = 96, SAND_PAUSE = 240, SAND_SPEED = 0x2AB };
static int make_storm10(int s, int t, uint16_t ids[MAXID], int *nid)
{
    /* the curtain's grained edges (8 x 32 px, tiles $C0, $C4, $C8, $CC): one beside another mirrored, three such pieces leaning */
    static const uint8_t edge[2][3][2] = {{{0xC8, 0xCC}, {0xCC, 0xC0}, {0xC4, 0xC8}}, {{0xC4, 0xC0}, {0xC8, 0xC4}, {0xC0, 0xCC}}};
    uint32_t nf;
    const uint8_t *f = part(F_FNT, k_type[t].set, &nf);
    if (!f || nf < 20 + 0xD0 * 32 || s_nf + 2 > MAXF || !new_kind(s, t, 2)) return 0;
    for (int i = 0; i < 2; ++i) {
        Mm2Frame *fr = &s_frame[s_nf++];
        fr->spr = MM6_EN9X_SBASE + s_ns; fr->n = 0; fr->dur = 8;
        for (int q = 0; q < 24; ++q) {
            const int p = q / 8, c = q & 1, y = (q & 7) / 2, id = add_tile(f + 20 + (edge[i][p][c] + y) * 32, k_type[t].row, 3);
            int j = 0;
            if (id == -1) continue;
            if (id < 0 || s_ns == MAXS) return 0;
            while (j < *nid && ids[j] != id) ++j;
            if (j == MAXID) return 0;
            if (j == *nid) ids[(*nid)++] = (uint16_t)id;
            Mm2Spr *o = &s_spr[s_ns++];
            o->x = (int8_t)((p - 1) * 14 - 8 + 8 * c); o->y = (int8_t)(p * 32 - 48 + y * 8);
            o->chr = (uint8_t)j; o->attr = (uint8_t)(3 | (c ? 0x40 : 0));
            fr->n++;
        }
    }
    return 1;
}
/* Its sounds ($800E0488; $800205B8 stops one, $800206A4 asks if it plays): $B7 from the front's 96th px before the picture on, which goes round;
 * $BF in its place when another effect has cut it and no charge is heard ($30, $32, $34, $39, $3B); $B8 once the tail is 40 px from the far
 * edge. All three stop with the storm, and when the room is left. */
enum { SAND_AHEAD = 36 };
static void storm_quiet10(void) { mm6_music10_sfx_stop(SE10_STORM); mm6_music10_sfx_stop(SE10_STORM_LOOP); mm6_music10_sfx_stop(SE10_STORM_END); }
static void storm_sound10(void)
{
    static const uint8_t held[] = {SE10_STORM, SE10_STORM_LOOP, 0x30, 0x32, 0x34, 0x39, 0x3B};
    for (unsigned i = 0; i < sizeof held; ++i) if (mm6_music10_sfx_on(held[i])) return;
    (void)mm6_music10_sfx(SE10_STORM_LOOP);
}
static void ai_storm10(Obj *o)
{
    const int dir = o->kd->type == T_STORM10R ? 1 : -1;
    harmless(o);
    o->right = dir > 0;
    if (o->phase == SAND_GUST) {
        o->x += dir * SAND_SPEED;
        en_hold(o, R(0xF3) >> 2 & 1);
        const int at = px(o->x) - CAM_X;
        if (dir > 0 ? at > 244 : at < 12) o->fate = 2;
        return;
    }
    o->hidden = 1;
    int x, y; en_player_pos(&x, &y);
    if (o->phase == SAND_INIT) {
        for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) {
            const int t = en_slot_kind(i);
            if (i == o->slot || R(O_PHASE + i) == SAND_GUST || !R(O_PHASE + i)) continue;
            if (t == o->kd->type) { o->fate = 2; return; }    /* it is here already */
            if (t == T_STORM10L || t == T_STORM10R) W(O_PHASE + i, SAND_REST), W(O_TYPE + i, 0);   /* the wind turns */
        }
        o->vx = px(o->x); o->phase = SAND_BLOW; o->timer = o->aux = 0;
        SND10(SE10_STORM);
    }
    if (R(0x58) || abs(CAM_X + 128 - px(o->x)) > 400) { o->fate = 2; storm_quiet10(); return; }
    o->x = (x > o->vx ? x : o->vx) * 256; o->y = 120 * 256;
    if (px(o->x) > CAM_X + 256 + 40) { o->fate = 2; storm_quiet10(); return; }
    int t = o->timer | o->aux << 8;
    if (o->phase == SAND_REST) {
        if (++t == SAND_PAUSE - SAND_AHEAD) SND10(SE10_STORM);
        else if (t > SAND_PAUSE - SAND_AHEAD) storm_sound10();
        if (t >= SAND_PAUSE) { t = 0; o->phase = SAND_BLOW; }
    } else {
        sram()[CM_GUSTS] = 1;
        const int front = t * 8 / 3, tail = (t - SAND_BLOWS) * 8 / 3, me = dir > 0 ? x - CAM_X : CAM_X + 256 - x;
        if (front >= me && tail < me) sram()[CM_STORM] = (uint8_t)(dir > 0 ? 2 : 1);
        if (front >= 128 && tail < 128) sram()[CM_TINT] = 1;
        enum { OUT = SAND_BLOWS + (256 - 40) * 3 / 8 };     /* the tail is 40 px from the far edge */
        if (t < OUT) storm_sound10();
        else if (t == OUT) { storm_quiet10(); SND10(SE10_STORM_END); }
        if (t < SAND_BLOWS && !(t % 40)) {
            static const uint8_t at[4] = {72, 168, 120, 188};
            child(o, dir > 0 ? CAM_X + 12 : CAM_X + 244, at[t / 40 & 3], dir > 0, SAND_GUST);
        }
        if (++t >= SAND_BLOWS + SAND_CROSS) { t = 0; o->phase = SAND_REST; storm_quiet10(); }
    }
    o->timer = t & 255; o->aux = t >> 8;
}

/* The sand (map attribute $604: solid, in front of him, and $400): he stands on it as on a floor, but it does not hold him up:
 * $80071724 moves him $20 / 256 px down in every frame on the ground, and the floor probe ($800770F4) and the wall probe
 * ($800772D4) leave a $400 cell out when they push him back. So he sinks, walks and jumps as ever, and drowns under
 * the picture after about 500 frames. All else has it as a floor. Five hooks in MM6's player physics, as Pharaoh Man's
 * quicksand (mm6_enemies4_pharaoh.c, which tells what each is). */
static int cm_probe(int *px_)                            /* the cell MM6 probes is sand */
{
    const int k = mm6_crossover_current();
    if (cyc_mod_isolated() || R(0x8F) || R(0x51) || mm6x_x9_stage(k) != MM6X_X9_MM10 + 3) return 0;
    int x, y; en_player_pos(&x, &y);
    int p = (x & ~0xFF) | R(0x4D);
    if (p - x > 0x80) p -= 0x100; else if (x - p > 0x80) p += 0x100;
    *px_ = p; y = R(0x4E);
    if (p < 0 || y >= 240) return 0;
    const int a = mm6x9_cell(mm6x_x9_stage(k), p >> 8, p >> 4 & 15, y >> 4, NULL, NULL);
    return a >= 0 && (a & 0x400) && en_solid(en_tile(k, p, y));
}
static int cm_land(uint16_t addr)
{
    (void)addr;
    int p;
    CycModRegs r; cyc_mod_regs(&r);
    if (r.a != 1 || !cm_probe(&p)) return 0;
    if ((int8_t)R(0xEE) < 0) return 1;                   /* rising: no ceiling */
    uint8_t *m = sram(), f = R(0xF3);
    if ((m[CM_SAND_ON] && m[CM_SAND_F] == f) || R(0xAD)) return 1;
    int32_t y = en_get_y(0);
    if (m[CM_SAND_ON] && m[CM_SAND_F] == (uint8_t)(f - 1)) y -= (int16_t)(R(0xEE) << 8 | R(0xEC));   /* (the frame's fall) */
    y += 0x20 - 0x100;                                   /* (38:87FE adds 1 px) */
    W(O_YPAGE, (uint8_t)(y >> 16)); W(O_Y, (uint8_t)(y >> 8)); W(O_YSUB, (uint8_t)y);
    W(0x05B1, 0); W(0x05C8, 0);
    W(0xAD, R(0xAD) + 1);
    m[CM_SAND_F] = f; m[CM_SAND_ON] = 1;
    return 1;
}
static int cm_wall(uint16_t addr)
{
    (void)addr;
    int p;
    CycModRegs r; cyc_mod_regs(&r);
    if (r.a != 1 || !cm_probe(&p)) return 0;
    W(0x11, 0);
    return 1;
}
static int cm_room(uint16_t addr) { int p; (void)addr; if (R(0x11) == 1 && cm_probe(&p)) W(0x11, 0); return 0; }   /* a slide's end (issue 83) */
static int cm_crush(uint16_t addr)
{
    (void)addr;
    int p, x, y; en_player_pos(&x, &y);
    if (!(R(0x11) & 1) || (R(0x03E5) & 0x80) || !cm_probe(&p)) return 0;
    return p == x && R(0x4E) >= y - 6 && R(0x4E) <= y - 3;
}
__attribute__((constructor)) static void commando_register(void)
{
    static const struct { const char *id; uint16_t addr; NESModFunctionEntryCallback cb; } h[] = {
        {"mm6.mm10.sand-land", 0x887E, cm_land}, {"mm6.mm10.sand-wall", 0x8A96, cm_wall}, {"mm6.mm10.sand-crush", 0x8E62, cm_crush},
        {"mm6.mm10.sand-room", 0x8312, cm_room}, {"mm6.mm10.sand-room2", 0x8329, cm_room}};
    for (int i = 0; i < 5; ++i)
        if (!nes_mod_register_function_entry_plugin(h[i].id, h[i].addr, h[i].cb) || !nes_mod_set_function_hook_enabled(h[i].id, 1))
            fprintf(stderr, "[mm10] hook %s not registered\n", h[i].id);
}

/* The storm, after the objects: its push and its colours (the hue of every background colour but black, its brightness kept). The rows
 * are lent (mm6x9_frame then leaves them) for as long as it lasts. The gusts have sprite row 3, whose colours elsewhere on these
 * pages are the parachutes': they are sand-coloured as long as it blows. */
static void tick_commando(int k)
{
    uint8_t *m = sram();
    const int dir = storm10();
    if (!en_player_placed()) mm6_crossover_unswitch_group(k, M9_SW_PIT);   /* a restart: MM10 loads its map again */
    if (dir && pl_alive() && !en_room_scroll()) MM6_EACH_PLAYER en_push_player(k, dir * 0x100);
    if (m[CM_TINT]) {
        int change = 0;
        const int hue = 7;
        mm6x9_lend_rows(R(0x57), 15);
        for (int i = 1; i < 16; ++i) {
            const int a = 0x0360 + i, c = R(a) & 0x3F;
            if (!(i & 3) || (c & 15) > 12) continue;
            const int to = (c & 0x30) | hue;
            if (c != to && !R(0x84)) { W(a, to); change = 1; }
        }
        if (change) W(0x46, 1);
    }
    static const uint8_t sand[3] = {0x17, 0x27, 0x38};
    const int is = R(0x037D) == sand[0] && R(0x037E) == sand[1] && R(0x037F) == sand[2];
    if (m[CM_GUSTS] && !is && !R(0x58)) {
        for (int i = 0; i < 3; ++i) m[CM_ROW1 + i] = R(0x037D + i);
        m[CM_ROW] = 1; put_colours(0x037D, sand);
    } else if (!m[CM_GUSTS] && m[CM_ROW]) {
        if (is) put_colours(0x037D, m + CM_ROW1);        /* (else a room change has loaded others) */
        m[CM_ROW] = 0;
    }
    /* its sound goes on by itself: a room change takes the storm away before its AI can stop it (F9 report 093636) */
    int storm = 0;
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) storm |= (en_slot_kind(i) == T_STORM10L || en_slot_kind(i) == T_STORM10R) && R(O_PHASE + i) < SAND_GUST;
    if (!storm) storm_quiet10();
    m[CM_STORM] = 0; m[CM_TINT] = 0; m[CM_GUSTS] = 0;
}
#endif

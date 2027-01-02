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
    {M10(0x01050e00u), T_STORM10L, 16, 16, 0x3D, "MM10 sandstorm (left)", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
    {M10(0x01050e01u), T_STORM10R, 16, 16, 0x3D, "MM10 sandstorm (right)", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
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
enum { CM_SAND_F, CM_SAND_ON, CM_STORM };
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
 * ($800DFCB8), blows for 180 frames ($8067AD58), and again 240 frames after its end ($8067AD60); while it is over Mega Man it pushes him $100
 * a frame.
 * The curtain of sand (mm6x_storm10_paint, which mm6_view.c calls: no NES could draw it, so it is no sprites here): three kinds of objects one
 * behind another, a front, middles and a tail ($800DFE84 they grow, $800E00E0 go, $800E0250 shrink), 16 px every 6 frames. Front: frames $41 and $52
 * in turn, 4 ticks each, middle $0B, tail $1F and $30; the other frames are these cut off at the ends of the storm's way (128 px
 * before its place to 896 after it). The sand is one pattern, 16 x 64 px, that lies still in the stage: both edges lean (16 px for every 32 lines, the top is first) and it is
 * opaque. What moves in it are its three colours, which change places every 8 ticks (the set's own colour list, $80094468).
 * Order: priority $12 in layer 2 ($800DF9A0; $80093860 sorts by $1F less it, $80021EA0 draws each layer's background and then its sprites, later
 * ones on top). So it hides the stage and its background; Mega Man ($10, $8007910C), enemies, shots and items ($10) and the meters are
 * in front of it, all but who is in the sand of a pit: he is in layer 3 ($800717E8), behind the ground.
 * phase SAND_*, SAND_FIRST: its first blow; timer, aux: the storm's frame (low, high); vx: the placement's x. */
enum { SAND_INIT, SAND_BLOW, SAND_REST, SAND_FIRST, SAND_GUST = 0x80 };   /* (SAND_GUST: an older state's) */
enum { SAND_BLOWS = 180, SAND_CROSS = 96, SAND_PAUSE = 240 };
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
    if (o->phase >= SAND_GUST) { o->fate = 2; return; }
    o->hidden = 1;
    int x, y; en_player_pos(&x, &y);
    if (o->phase == SAND_INIT) {
        for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) {
            const int t = en_slot_kind(i);
            if (i == o->slot || !R(O_PHASE + i)) continue;
            if (t == o->kd->type) { o->fate = 2; return; }    /* it is here already */
            if (t == T_STORM10L || t == T_STORM10R) W(O_PHASE + i, SAND_REST), W(O_TYPE + i, 0);   /* the wind turns */
        }
        o->vx = px(o->x); o->phase = SAND_FIRST; o->timer = o->aux = 0;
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
        const int front = t * 8 / 3, tail = (t - SAND_BLOWS) * 8 / 3, me = dir > 0 ? x - CAM_X : CAM_X + 256 - x;
        if (front >= me && tail < me) sram()[CM_STORM] = (uint8_t)(dir > 0 ? 2 : 1);
        enum { OUT = SAND_BLOWS + (256 - 40) * 3 / 8 };     /* the tail is 40 px from the far edge */
        if (t < OUT) storm_sound10();
        else if (t == OUT) { storm_quiet10(); SND10(SE10_STORM_END); }
        if (++t >= SAND_BLOWS + SAND_CROSS) { t = 0; o->phase = SAND_REST; storm_quiet10(); }
    }
    o->timer = t & 255; o->aux = t >> 8;
}

/* The curtain in the presented picture, over the stage and under the sprites. out NULL: is there any? The storm's frame says where it is, and so how
 * it is pushed: by the edges as they are at SAND_AT lines, which is where he mostly stands. left: the stage's column at out's column 0, -1 where the
 * console's lines are; origin: where the console's picture begins in out; opaque: what hides the sprites that are behind the stage.
 * A wide picture sees the sand sooner and longer. Where a storm begins at once it comes in from the picture's edge at twice its speed until it is
 * where it should be. */
enum { SAND_FX = 120, SAND_FW = 136, SAND_TX = 16, SAND_AT = 4 };   /* px of a front's frame left of its origin, its width; of a tail's; the 32 lines that count */
static uint8_t s_sand[4][224][SAND_FW];                  /* front, front, tail, tail: colours 1-3, 0 none */
static int sand_frame(const uint8_t *d, uint32_t nd, const uint8_t *f, uint32_t nf, int frame, int left, uint8_t to[224][SAND_FW])
{
    if (nd < 8 || nf < 20) return 0;
    const uint32_t lay = be32(d) + 4, tiles = be16(f + 4) * 8u;
    if (lay + 4u * (unsigned)(frame + 1) > nd || 20 + tiles > nf) return 0;
    const uint8_t *e = d + lay + 4 * frame;
    const uint32_t at = lay + be16(e);
    if (at + 6u * e[2] > nd) return 0;
    for (int q = e[2] - 1; q >= 0; --q) {
        const uint8_t *sp = d + at + 6 * q;
        const int w = 8 << (sp[2] >> 3 & 3), h = 8 << (sp[2] & 3);
        if ((be16(sp) + (unsigned)(w * h / 64)) * 32u > tiles) return 0;
        for (int i = 0; i < w * h; ++i) {
            const int x = i % w, y = i / w, c = f[20 + (be16(sp) + (unsigned)(y / 8 * (w / 8) + x / 8)) * 32u + (unsigned)((y & 7) * 4 + (x & 7) / 2)] >> (x & 1) * 4 & 15;
            const int tx = (int8_t)sp[4] + (sp[2] & 0x80 ? w - 1 - x : x) + left, ty = (int8_t)sp[5] + (sp[2] & 0x40 ? h - 1 - y : y) + 112;
            if (c > 12 && tx >= 0 && tx < SAND_FW && ty >= 0 && ty < 224) to[ty][tx] = (uint8_t)(c - 12);
        }
    }
    return 1;
}
static int sand_ready(void)
{
    static const uint8_t *of;
    static const struct { uint8_t frame, left; } k[4] = {{0x41, SAND_FX}, {0x52, SAND_FX}, {0x1F, SAND_TX}, {0x30, SAND_TX}};
    uint32_t nd, nf;
    const uint8_t *d = mm6_en9x_part(0, MM6_EN9X_SET10 | 0x3D, &nd), *f = mm6_en9x_part(1, MM6_EN9X_SET10 | 0x3D, &nf);
    if (!d || !f) return 0;
    if (of == d) return 1;
    memset(s_sand, 0, sizeof s_sand); of = NULL;
    for (int i = 0; i < 4; ++i) if (!sand_frame(d, nd, f, nf, k[i].frame, k[i].left, s_sand[i])) return 0;
    of = d;
    return 1;
}
static uint32_t sand_mix(uint32_t a, uint32_t b)         /* two fifths of the way from a to b */
{
    uint32_t c = 0xFF000000u;
    for (int i = 0; i < 24; i += 8) c |= ((a >> i & 255) * 3 + (b >> i & 255) * 2) / 5 << i;
    return c;
}
/* the sand of one blow, t frames after its beginning (below 0: before it) */
static void sand_paint(uint32_t *out, int width, int origin, int world, int edge, uint8_t *opaque, int dir, int t, int late, const uint32_t hue[3])
{
    const int lean = SAND_FX - 16 * SAND_AT, wide = 24 + 16 * SAND_AT, tail = (t - SAND_BLOWS) * 8 / 3, step = (t & 1023) >> 2 & 1, turn = ((t & 1023) >> 3) % 3;
    int front = t * 8 / 3, hold = late ? (dir > 0 ? origin : width - origin - 256) + 16 * SAND_AT + 8 - front : 0;
    if (hold > 0) front -= hold;
    /* the origins of MM10's objects, on the stage's 16 px: in the console's columns */
    int f = dir > 0 ? front - lean : 256 - front + lean, b = dir > 0 ? tail + wide : 256 - tail - wide;
    if (dir > 0) { f -= (f + world) & 15; b -= (b + world) & 15; } else { f += -(f + world) & 15; b += -(b + world) & 15; }
    for (int y = 0; y < 240; ++y) {
        int row = y - 16, more = 0;                      /* (MM10's picture has 224 lines: ours from 16 on) */
        if (row < 0) { row += 64; more = 32; }
        for (int x = edge && !(cyc_render_line_mask(y) & 2) ? 8 : 0; x < width; ++x) {
            const int n = x - origin, df = (dir > 0 ? f - n - 1 : n - f) + more, db = (dir > 0 ? b - n - 1 : n - b) + more;
            if (df < -SAND_FX || db >= SAND_FW - SAND_TX) continue;
            int c = df < 16 ? s_sand[step][row][SAND_FX + df] : s_sand[step][row][SAND_FX + (df & 15)];
            if (c && db >= -SAND_TX) c = s_sand[2 + step][row][SAND_TX + db];
            if (!c) continue;
            out[y * width + x] = hue[(c - 1 + turn) % 3];
            if (opaque) opaque[y * width + x] = 1;
        }
    }
}
int mm6x_storm10_paint(uint32_t *out, int width, int origin, int left, uint8_t *opaque)
{
    const int k = mm6_crossover_current();
    if (k < 0 || mm6x_x9_stage(k) != MM6X_X9_MM10 + 3 || cyc_mod_isolated() || mm6_weapons_menu_open()) return 0;
    int s = FIRST_SLOT, phase = 0, kind = -1;
    for (; s <= LAST_SLOT; ++s) {
        kind = en_slot_kind(s); phase = R(O_PHASE + s);
        if ((kind == T_STORM10L || kind == T_STORM10R) && phase > SAND_INIT && phase < SAND_GUST) break;
    }
    if (s > LAST_SLOT || !sand_ready()) return 0;
    if (!out) return 1;
    const int dir = kind == T_STORM10R ? 1 : -1, t = R(O_TIMER + s) | R(O_AUX + s) << 8;
    const int world = left < 0 ? cyc_render_line_scroll_x(120) : left + origin, edge = left < 0 && width == 256;   /* edge: the console's own picture, whose left 8 px it leaves black */
    uint32_t to[4], hue[3];                              /* MM10's are $D3C6, $F5CE, $FED6; the first and the last lie between $F5CE and NES colours ($17, $38) */
    for (int i = 0; i < 3; ++i) {
        const int c = (i == 0 ? 0x17 : i == 1 ? mm6_select_mm9_color(0xF5CE) : 0x38) - R(0x48);
        to[i] = cyc_render_color_value((uint8_t)(c < 0 ? 0x0F : c));
    }
    hue[0] = sand_mix(to[0], to[1]); hue[1] = to[1]; hue[2] = sand_mix(to[1], to[2]);
    if (phase != SAND_REST) sand_paint(out, width, origin, world, edge, opaque, dir, t, phase == SAND_FIRST, hue);
    else {
        sand_paint(out, width, origin, world, edge, opaque, dir, SAND_BLOWS + SAND_CROSS + t, 0, hue);   /* the last one's end */
        sand_paint(out, width, origin, world, edge, opaque, dir, t - SAND_PAUSE, 0, hue);                /* and the next one, which a wide picture sees already */
    }
    return 1;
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

/* The storm's push, after the objects. */
static void tick_commando(int k)
{
    uint8_t *m = sram();
    const int dir = storm10();
    if (!en_player_placed()) mm6_crossover_unswitch_group(k, M9_SW_PIT);   /* a restart: MM10 loads its map again */
    if (dir && pl_alive() && !en_room_scroll()) MM6_EACH_PLAYER en_push_player(k, dir * 0x100);
    /* its sound goes on by itself: a room change takes the storm away before its AI can stop it (F9 report 093636) */
    int storm = 0;
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) storm |= (en_slot_kind(i) == T_STORM10L || en_slot_kind(i) == T_STORM10R) && R(O_PHASE + i) < SAND_GUST;
    if (!storm) storm_quiet10();
    m[CM_STORM] = 0;
}
#endif

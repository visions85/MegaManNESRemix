/* [MM7] Spring Man (TSpringMan $4AE1F4; mm6_e7_spring.h's E7_CODE_OWN takes this in). 28 bars, 4 by touch. He is in slot 8, phase = move; what he throws
 * is T_SP_THING7. The demake's own step lists are used as they are (k_sp_frames7, k_sp_ticks7: number of the step as there, from 24). His place is the
 * middle of his box, 19 over the floor: there ix = x - 24, iy = y - 28. Speeds of a jump in 1/4 px a frame, one more each frame, 28 at most.
 * A hit: 60 frames nothing else hits him, 3 each himself, a white burst, nothing.
 *   approach ($4AF41C) looks to the room's middle, crouches and jumps there (26/4 up, 52 frames); from there straight up, and at the top
 *   arms ($4AF498)     he hangs in the air and throws a fist at Mega Man, twice: 8 px a frame for 20 frames, 20 there, 20 back; it hurts 3. Down, and
 *   coils ($4AF4C8)    two wild coils, one each way (not while one is left), then three jumps to Mega Man, then the approach again
 *   grab ($4AF4F8)     Mega Man right before him while he does the latter: up to the ceiling with him, 6 bars, and he is thrown behind him
 *   charged ($4AF6E0)  what electricity does (the Thunder Bolt; not while he throws his arms): for 300 frames nothing hurts him, he draws Mega Man to
 *                      him, 2 px a frame, and grabs him
 * ram7 from SPR_BOSS: his step, its frames, how often the list went round (the grab: frames the room still shakes), whom he holds + 1, the entrance. */
enum { SPM_START, SPM_NEAR, SPM_ARMS, SPM_COILS, SPM_GRAB, SPM_CHARGED };
enum { SPT_COIL = 1, SPT_FIST, SPT_RING, SPT_BLOW };
enum { SPB_STEP = SPR_BOSS, SPB_TICK, SPB_LOOPS, SPB_HELD, SPB_IN, SPB_DOWN, SPB_END };
_Static_assert(SPB_END <= OWN7, "Spring Man's state");
static const int8_t k_sp_frames7[62] = {0, 1, 2, 1, -25, 0, 0, 19, 11, 3, 11, 19, 20, 21, 22, 19, 11, 3, 11, 19, 27, 28, 29, 30, -45, 31, 22, 0, 0, 24, 25, 26, 25, 24, 0, 0,
    34, 34, 33, 32, 33, 34, 35, 36, 34, 33, 32, 33, 37, 38, 0, 0, 11, 3, 11, 8, 16, 9, 17, 10, 18, -80};
static const uint8_t k_sp_ticks7[62] = {10, 10, 10, 10, 0, 0, 0, 3, 3, 3, 3, 3, 0, 5, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 10, 0, 0, 5, 5, 5, 5, 5, 0, 0,
    0, 10, 10, 10, 10, 10, 0, 0, 5, 5, 5, 30, 5, 0, 0, 0, 3, 3, 3, 5, 5, 5, 5, 5, 5, 0};
static void sp_step7(int step) { uint8_t *m = ram7(); m[SPB_STEP] = (uint8_t)step; m[SPB_TICK] = m[SPB_LOOPS] = 0; }
static int sp_last7(int step) { const uint8_t *m = ram7(); return m[SPB_STEP] == step && m[SPB_TICK] == k_sp_ticks7[step - 24] - 1; }   /* the last frame of that step */
static void sp_anim7(void)                               /* the picture is drawn: on to the next frame of the list */
{
    uint8_t *m = ram7();
    const int s = m[SPB_STEP] - 24;
    if (!k_sp_ticks7[s] || ++m[SPB_TICK] < k_sp_ticks7[s]) return;
    m[SPB_TICK] = 0; ++m[SPB_STEP];
    if (k_sp_frames7[s + 1] < 0) { m[SPB_STEP] = (uint8_t)(-k_sp_frames7[s + 1] - 1); ++m[SPB_LOOPS]; }
}
static void sp_move7(Obj *o, int move)
{
    static const uint8_t first[6] = {24, 24, 44, 24, 61, 24};
    o->phase = move; o->timer = 0; o->aux = 0; if (move != SPM_GRAB) o->vx = 0;
    if (move == SPM_NEAR) o->right = (px(o->x) & 255) <= 128;
    if (move != SPM_GRAB || ram7()[SPB_STEP] < 36 || ram7()[SPB_STEP] > 38) sp_step7(first[move]); else sp_step7(60);   /* (grabbed in the air: down first) */
    if (en_trace()) fprintf(stderr, "[spring7] move %d\n", move);
}
static void sp_fall7(Obj *o) { o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64; }
static int sp_down7(Obj *o)                              /* is he down? */
{
    if (o->vy <= 0 || !floor_at(o, px(o->x))) return 0;
    SFX7(etyakuti, 0x26);
    return 1;
}
static int sp_things7(int phase) { int n = 0; for (int i = 9; i <= LAST_SLOT; ++i) n += en_slot_kind(i) == T_SP_THING7 && R(O_PHASE + i) == phase; return n; }
/* Mega Man before him, near enough to be taken: 14 to 30 px, standing as high as he does or a little higher ($4AEA2D, $4AF1BE) */
static int sp_near7(const Obj *o, int high)
{
    int who = 0;
    MM6_EACH_PLAYER {
        int x, y;
        if (who || !pl_alive() || R(O_TYPE) == 3 || R(0xA2) || mm6_controls_hurt() || R(O_YPAGE)) continue;
        en_player_pos(&x, &y);
        const int dx = (x - px(o->x)) * (o->right ? 1 : -1), dy = y - px(o->y) + 9;
        if (dx >= 14 && dx <= 30 && dy >= (high ? 0 : 5) && dy <= 17) who = mm6_coop_seat() + 1;
    }
    return who;
}
static void sp_grab7(Obj *o, int who) { ram7()[SPB_HELD] = (uint8_t)who; o->vy = ram7()[SPB_STEP] >= 36 && ram7()[SPB_STEP] <= 38 ? o->vy : 0; o->vx = 0; sp_move7(o, SPM_GRAB); }
static void sp_jump7(Obj *o, int vx) { SFX7(byon, 0x3B); o->vy = -26 * 64; o->vx = vx; }
static void sp_throw7(Obj *o)                            /* a fist ($4AF600) */
{
    int x, y;
    en_face_player(o);
    en_player_pos(&x, &y);
    const int fx = px(o->x) + (o->right ? -5 : 4), fy = px(o->y) - 9, dx = x - fx, dy = y - HIS7 + 16 - fy;
    const int d = (int)isqrt((uint32_t)(dx * dx + dy * dy)), s = child_as(o, T_SP_THING7, fx, fy, o->right, SPT_FIST);
    SFX7(dwrap, 0x3B);
    if (s < 0) return;
    en_set_speed(s, d ? 2048 * dx / d : 0, d ? 2048 * dy / d : 2048);
    W(O_AUX + s, dy > 0 && abs(dx) * 100 <= dy * 73);     /* (within 36 degrees of straight down: the other picture) */
    for (int i = 0; i < 6; ++i) { const int r = child_as(o, T_SP_THING7, fx, fy, 0, SPT_RING); if (r >= 0) W(O_AUX + r, s << 3 | i); }
}
static void sp_boss7(Obj *o)
{
    uint8_t *m = ram7();
    const int step = m[SPB_STEP], mid = (px(o->x) & ~255) + 128;
    int who;
    switch (o->phase) {
    case SPM_NEAR:
        if (step < 28) { if (m[SPB_LOOPS] == 1) sp_step7(31); break; }
        if (sp_last7(35)) { sp_jump7(o, o->timer ? 0 : (mid * 256 - o->x) / 52); break; }
        if (step < 36) break;
        o->x += o->vx; sp_fall7(o);
        if (o->vy == -5 * 64) { ++m[SPB_STEP]; break; }
        if (!o->vy && o->timer == 1) { sp_move7(o, SPM_ARMS); break; }
        if (sp_down7(o)) { sp_step7(31); ++o->timer; }
        break;
    case SPM_ARMS:                                        /* (aux: 2 a fist) */
        if (step == 38) { sp_fall7(o); if (sp_down7(o)) sp_step7(31); }
        else if (step < 44) { if (sp_last7(35)) { sp_move7(o, SPM_COILS); if (sp_things7(SPT_COIL)) o->aux = 1; } }
        else if (step < 49) { if (m[SPB_LOOPS] == 2) { sp_throw7(o); ++o->aux; o->timer = 0; sp_step7(49); } }
        else if (++o->timer == 60) ++m[SPB_STEP];
        else if (sp_last7(50)) { if (++o->aux >= 3) { sp_step7(38); o->vy = 0; } else sp_step7(44); }
        break;
    case SPM_COILS:                                       /* (aux: 0 the coils, 1-3 the jumps) */
        if (!o->aux) {
            if (step == 24 && m[SPB_LOOPS] == 1) sp_step7(53);
            else if (step == 57 && m[SPB_TICK] == 1) {
                for (int i = 0; i < 2; ++i) child_as(o, T_SP_THING7, px(o->x) + (o->right ? 8 : -8), px(o->y) + 4, !i, SPT_COIL);
                SFX7(dwrap, 0x3B);
            } else if (sp_last7(57)) { sp_step7(24); ++o->aux; }
            break;
        }
        if (o->aux >= 4) { if (step == 24 && m[SPB_LOOPS] == 1) sp_move7(o, SPM_NEAR); break; }
        if ((who = sp_near7(o, 0)) != 0) { sp_grab7(o, who); break; }
        if (step == 24 && m[SPB_LOOPS] == 1) { sp_step7(31); break; }
        if (step == 32 && m[SPB_TICK] == 1) en_face_player(o);
        if (sp_last7(35)) { sp_jump7(o, ((player_x() - px(o->x)) + (o->right ? -16 : 16)) * 256 / 52); break; }
        if (step < 36 || step > 38) break;
        o->x += o->vx;
        for (int w = o->right ? 14 : -14; solid7(o, w, -4); ) o->x -= w > 0 ? 256 : -256;
        sp_fall7(o);
        if (o->vy == -5 * 64) ++m[SPB_STEP];
        if (sp_down7(o)) { sp_step7(24); ++o->aux; }
        break;
    case SPM_GRAB:                                        /* (aux: 0 up, 1 at the ceiling and down, 2 down, 3 he has thrown him) */
        if (m[SPB_LOOPS]) { --m[SPB_LOOPS]; W(SHAKE_Y, m[SPB_LOOPS] & 2 ? 2 : 0); }
        if (step == 60) { sp_fall7(o); if (o->vy <= 0) o->vy = 64; if (sp_down7(o)) { o->vy = 0; sp_step7(62); } break; }
        if (sp_last7(65)) { SFX7(byon, 0x3B); o->vy = -39 * 64; break; }
        if (step < 66) break;
        if (step < 68) {
            if (!o->aux) {
                sp_fall7(o);
                if (!solid7(o, 0, -30) && o->vy < 0) break;
                o->vy = 0; o->aux = 1; o->timer = 0; sp_step7(67); m[SPB_LOOPS] = 60; SFX7(eq, 0x26);
                MM6_EACH_PLAYER if (mm6_coop_seat() + 1 == m[SPB_HELD]) { W(0xA2, 0); child_as(o, T_SP_THING7, px(en_get_x(0)), px(en_get_y(0)), 0, SPT_BLOW); }
            } else if (o->timer < 10) ++o->timer;
            else { sp_fall7(o); if (sp_down7(o)) { const int l = m[SPB_LOOPS]; o->vy = 0; o->aux = 2; sp_step7(68); m[SPB_LOOPS] = (uint8_t)l; } }
            break;
        }
        if (o->aux == 2) {
            if (!sp_last7(72)) break;
            SP_EACH7 if (mm6_coop_seat() + 1 == m[SPB_HELD] && pl_alive()) {   /* ($4AF056) */
                ram7()[SPO_PUSH] = (uint8_t)(o->right ? -45 : 45); sp_launch7(-60); W(0xA2, 90);
            }
            m[SPB_HELD] = 0; o->aux = 3; o->timer = 0;
        } else if (++o->timer >= 30) sp_move7(o, SPM_NEAR);
        break;
    case SPM_CHARGED:                                     /* (aux: every 60 frames) */
        o->right = player_x() >= px(o->x);
        if ((who = sp_near7(o, 1)) != 0) { W(SHAKE_Y, 0); sp_grab7(o, who); break; }
        if (step < 30) { sp_fall7(o); if (sp_down7(o)) sp_step7(76); break; }
        if (step < 79) break;
        if ((step == 79 || step == 81 || step == 83) && m[SPB_TICK] == 1) SFX7(tstrike, 0x35);
        if (++o->timer >= 60) { o->timer = 0; if (++o->aux >= 5) sp_move7(o, SPM_NEAR); }
        break;
    default: settle(o); m[SPB_HELD] = 0; sp_move7(o, SPM_NEAR); break;
    }
}
static void sp_ai_boss7(Obj *o)
{
    uint8_t *m = ram7();
    const int v = R(O_INBOX + o->slot), charged = o->phase == SPM_CHARGED;
    if (v && !charged && o->phase != SPM_GRAB && !R(0x0640)) {
        if (hit7(v, 4)) {                                 /* ($4AF728) */
            W(O_INBOX + o->slot, 0); SFX7(athit, 0x35);
            if (o->phase == SPM_NEAR || o->phase == SPM_COILS) { sp_move7(o, SPM_CHARGED); o->vy = 0; }
        } else if (hit7(v, 1)) { W(O_INBOX + o->slot, 0); SFX7(atreflect, 0x27); }   /* (his own weapon does nothing to him) */
    }
    if (o->phase == SPM_GRAB) harmless(o); else if (o->phase == SPM_CHARGED) box(o, 6, 4, 18, 38); else box(o, 1, 4, 18, 38);
    if (o->phase == SPM_CHARGED) W(O_INBOX + o->slot, 0);
    if (en_boss_hits(o) == 2) { m[SPB_HELD] = 0; W(SHAKE_Y, 0); return; }
    if (o->phase && m[SPB_STEP] < 24) sp_step7(24);       /* (a state from before: never outside the list) */
    sp_boss7(o);
    if (m[SPB_HELD]) MM6_EACH_PLAYER if (mm6_coop_seat() + 1 == m[SPB_HELD]) { if (pl_alive()) held_input(0); else m[SPB_HELD] = 0; }
    en_hold(o, k_sp_frames7[m[SPB_STEP] - 24]);
    sp_anim7();
    const int hurt = R(0x0640);
    o->flash = 0; o->hidden = 0;
    if (hurt) { const int f = (60 - hurt) / 3 % 3; if (f == 1) en_hold(o, 39); else if (f == 2) o->hidden = 1; }
}
/* what he throws. Coil ($4AFCB8): 1 1/2 px a frame, turns at walls, hops 16/4 high on the floor; 2 hits, hurts 2. Fist ($4AF9D4) with six rings between it
 * and his shoulder. SPT_BLOW: the ceiling, for him who is held. */
static void sp_ai_thing7(Obj *o)
{
    o->fate = 0;
    if (!master_alive(T_SP_SPRING7)) { o->fate = 2; o->hidden = 1; return; }
    switch (o->phase) {
    case SPT_COIL: {
        box(o, 1, 2, 8, 18);
        if (!o->aux) { o->aux = 1; o->hp = 2; }
        if (en_take_hits(o) == 2) return;
        o->x += o->right ? 384 : -384;
        if (solid7(o, o->right ? 3 : -4, 1)) o->right = !o->right;
        sp_fall7(o);
        if (o->aux == 1 && o->vy > 0 && solid7(o, 0, 9)) { o->y = (((px(o->y) + 9) & ~15) - 9) * 256; o->vy = -16 * 64; o->aux = 2; o->timer = 0; }
        en_hold(o, o->aux == 1 ? 2 : o->timer / 5 == 1 ? 0 : 1);
        if (o->aux == 2) { if (o->timer == 1) SFX7(coil1, 0x3B); if (++o->timer >= 15) o->aux = 1; }
        if (px(o->y) > 240) { o->fate = 2; o->hidden = 1; }
        return;
    }
    case SPT_FIST:                                        /* (aux: the picture) */
        box(o, 6, 3, 22, 14); W(O_INBOX + o->slot, 0);
        en_hold(o, 4 + (o->aux & 1));
        if (o->timer < 20) { o->x += o->vx; o->y += o->vy; } else if (o->timer >= 40 && o->timer < 60) { o->x -= o->vx; o->y -= o->vy; }
        if (++o->timer > 60) { o->fate = 2; o->hidden = 1; }
        return;
    case SPT_RING: {                                      /* (aux: the fist's slot << 3 | its place in the row; the shoulder is there where he hangs) */
        const int s = o->aux >> 3, i = o->aux & 7, X = px(en_get_x(8)) + (R(O_FLAGS + 8) & 0x40 ? -5 : 4), Y = px(en_get_y(8)) - 9, n = R(O_TIMER + s) > 40 ? 7 : 6;
        harmless(o); en_hold(o, 3); o->right = 0;
        if (en_slot_kind(s) != T_SP_THING7 || R(O_PHASE + s) != SPT_FIST) { o->fate = 2; o->hidden = 1; return; }
        o->x = (X * n + (px(en_get_x(s)) - X) * i) * 256 / n; o->y = (Y * n + (px(en_get_y(s)) - Y) * i) * 256 / n;
        return;
    }
    default: {
        const uint8_t who = ram7()[SPB_HELD];
        shot_box(o, 6, 16, 16); o->hidden = 1; en_hold(o, 3);
        MM6_EACH_PLAYER if (mm6_coop_seat() + 1 == who) { o->x = en_get_x(0); o->y = en_get_y(0); if (R(0xA2)) o->fate = 2; }
        if (!who || ++o->timer > 5) o->fate = 2;
    }
    }
}
/* A player's frame in his room, after MM6 has moved him: held ($4AED59), or drawn to him while he is charged ($4AF32D). 1: held */
static int sp_held7(int k)
{
    static const int8_t up[5] = {15, 8, 3, -6, -1};
    uint8_t *m = ram7();
    if (!master_alive(T_SP_SPRING7) || !pl_alive() || R(O_TYPE) == 3) return 0;
    const int x = px(en_get_x(8)), y = px(en_get_y(8)), right = (R(O_FLAGS + 8) & 0x40) != 0;
    if (R(O_PHASE + 8) == SPM_CHARGED && m[SPB_STEP] >= 79 && !mm6_controls_hurt()) {
        const int d = x - px(en_get_x(0));
        if (d) en_push_player(k, abs(d) < 2 ? d * 256 : d > 0 ? 512 : -512);
    }
    if (R(O_PHASE + 8) != SPM_GRAB || m[SPB_HELD] != mm6_coop_seat() + 1) return 0;
    const int f = k_sp_frames7[m[SPB_STEP] - 24], X = x + (right ? 17 : -17);
    W(O_XPAGE, X >> 8); W(O_X, X); W(O_XSUB, 0); W(O_Y, y - 9 + (f >= 32 && f <= 36 ? up[f - 32] : -1)); W(O_YSUB, 0);
    W(O_VX, 0); W(O_VXSUB, 0x40); if (!mm6_controls_hurt()) W(0x94, 7);
    return 1;
}
/* His entrance ($4AE22A), before MM6's falling: down in the room's middle, and in two hops (26/4 and 12/4 up, 1 px a frame) to where he fights; the last
 * drop is MM6's. SPB_IN: 0 not yet, then the hops he has begun + 1, 255 done; SPB_TICK his speed. */
static int sp_intro7(int k, int *pic)
{
    uint8_t *m = ram7();
    int v = (int8_t)m[SPB_TICK], y = R(O_Y + 8), at = m[SPB_LOOPS];
    if (m[SPB_IN] == 255) return 0;
    if (!m[SPB_IN]) { W(O_X + 8, 128); W(O_Y + 8, 20); W(O_YSUB + 8, 0); m[SPB_IN] = 1; m[SPB_TICK] = 0; m[SPB_STEP] = 38; m[SPB_LOOPS] = 0; m[SPB_DOWN] = 0; *pic = 22; return 1; }
    if (at) {                                             /* the crouch: 15 frames */
        static const uint8_t f[5] = {19, 11, 3, 11, 19};
        *pic = f[(at - 1) / 3];
        if (++at > 15) { at = 0; m[SPB_TICK] = (uint8_t)(m[SPB_IN] == 1 ? -26 : -12); ++m[SPB_IN]; SFX7(byon, 0x3B); }
        m[SPB_LOOPS] = (uint8_t)at;
        return 1;
    }
    const int x = R(O_XPAGE + 8) << 8 | R(O_X + 8);
    y = (y << 2 | R(O_YSUB + 8) >> 6) + v; if (v < 28) ++v;
    if (m[SPB_IN] > 1) W(O_X + 8, x + 1);
    m[SPB_TICK] = (uint8_t)v;
    *pic = v < -5 ? 20 : v < 0 ? 21 : 22;
    if (v > 0 && sp_solid7(k, x, (y >> 2) + 19)) {
        y = (((y >> 2) + 19) & ~15) - 19;
        if (m[SPB_IN] == 3) { W(O_Y + 8, y - 6); W(O_YSUB + 8, 0); m[SPB_IN] = 255; return 0; }
        SFX7(etyakuti, 0x26); m[SPB_LOOPS] = 1; y <<= 2;
    }
    W(O_Y + 8, y >> 2); W(O_YSUB + 8, (y & 3) << 6);
    return 1;
}
/* MM6's fall without its lightning, with his landing's sound (as Burst Man's: burst_draw7) */
static void sp_draw7(int k, int s)
{
    uint8_t *m = ram7();
    (void)k; (void)s;
    if (R(O_TYPE + 8) != 0x93 || m[SPB_IN] != 255 || m[SPB_DOWN]) return;
    if (R(0xDC) == 0x61) { W(0xDC, 0xFF); W(0x0370, 0x0F); }
    if (R(0x11) & 1) { m[SPB_DOWN] = 1; SFX7(etyakuti, 0x26); }
}

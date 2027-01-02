/* [MM7] Freeze Man (TFreezeMan $4A5338; mm6_e7_freeze.h's E7_CODE_OWN takes this in). 28 bars, 4 by touch. He is in slot 8 (phase = move << 4 | step),
 * his ice is T_FZSHOT7 in the others. A hit: 60 frames nothing else hits him, 3 each himself, a white burst, nothing.
 *   wait ($4A5500) only at the start: until Mega Man fires (the side ice) or moves (the run)
 *   run ($4A5557) 1.9 px a frame, a jump over a shot; at the wall he turns, then the next of: side ice, falling ice, rising ice
 *   side ice ($4A572B) a leap on the spot, landed one ball at 4 px a frame, six splinters at the wall; then the run or (1 in 2) the falling ice
 *   falling ice ($4A58CE) a leap ahead, on the way one ball straight down: the floor freezes both ways from there; then the run or (3 in 10) the rising ice
 *   rising ice ($4A5A7B) a ball to the ceiling, and from there out icicles every 32 px that fall and break the frozen floor
 * What his ice does ($490114): one bar, and Mega Man is frozen for 180 frames (by the ice on the floor just his feet), 5 less for each press of a
 * button; another hit breaks it, and that one hurts as any. The Freeze Cracker gives him 4 bars ($4A5D60). */
enum { FM7_INIT, FM7_WAIT, FM7_RUN, FM7_SIDE, FM7_DOWN, FM7_UP };
enum { FS7_SIDE = 0x90, FS7_FLASH, FS7_CRACK, FS7_DOWN, FS7_FLOOR, FS7_RISE, FS7_ROOF, FS7_ICICLE, FS7_PIECE, FS7_HELD, FS7_FEET };
enum { WP7_1 = 0, WP7_2 = 12, WP7_3 = 15, WP7_ICE = 17, WP7_FOOT = 19 };   /* its pictures (T_FZSHOT7 in E7_PICS) */
static void fm_go7(Obj *o, int move) { o->phase = (uint8_t)(move << 4); o->timer = 0; o->vx = o->vy = 0; if (en_trace()) fprintf(stderr, "[freeze7] move %d\n", move); }
static int fm_make7(const Obj *o, int x, int y, int vx, int phase)
{
    const int s = child_as(o, T_FZSHOT7, px(o->x) + x, px(o->y) + y, o->right, phase);
    if (s >= 0) en_set_speed(s, vx, 0);
    return s;
}
static int fm_step7(Obj *o, int v)                       /* v / 256 px ahead; 1: the wall ($4A564E: 36 or 9 px in his picture) */
{
    o->x += o->right ? v : -v;
    if (!solid7(o, o->right ? 16 : -19, -8)) return 0;
    for (int i = 0; i < 16 && solid7(o, o->right ? 15 : -18, -8); ++i) o->x += o->right ? -256 : 256;
    return 1;
}
static int fm_air7(Obj *o)                               /* a frame in the air; 1: he landed */
{
    o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
    if (o->vy < 0) while (solid7(o, 0, -20)) o->y += 256;
    if (o->vy <= 0 || !floor_at(o, px(o->x))) return 0;
    SFX7(etyakuti, 0x26); o->vy = 0;
    return 1;
}
static void fm_next7(Obj *o) { const int was = o->aux & 7; fm_go7(o, was == FM7_SIDE ? FM7_DOWN : was == FM7_DOWN ? FM7_UP : FM7_SIDE); }
static void freeze_man7(Obj *o)
{
    const uint8_t *m = ram7();
    const int t = ++o->timer, sub = o->phase & 15, r = o->right ? 1 : -1;
    switch (o->phase >> 4) {
    case FM7_INIT: settle(o); en_hold(o, 6); o->right = 0; o->aux = 0; fm_go7(o, FM7_WAIT); break;
    case FM7_WAIT: {
        int pad = 0;
        en_hold(o, 6);
        MM6_EACH_PLAYER if (fz_alive7()) pad |= mm6_coop_held() & 0x43;   /* (fire, left, right) */
        if (m[FZ7_FIRED]) fm_next7(o); else if (pad) fm_go7(o, FM7_RUN);
        break;
    }
    case FM7_RUN:
        if (!sub && m[FZ7_FIRED] && his_y7() > px(o->y) - 32) { o->phase |= 1; o->timer = 0; en_hold(o, 9); break; }
        if (sub == 1) { en_hold(o, 9); if (t >= 3) { ++o->phase; o->vy = -20 * 64; } break; }
        en_hold(o, sub ? 20 : 17 + (const uint8_t[]){0, 1, 2, 1}[t / 7 & 3]);
        if (sub && fm_air7(o)) { fm_go7(o, FM7_RUN); break; }
        if (fm_step7(o, 486) && !sub) { o->right = !o->right; fm_next7(o); }
        break;
    case FM7_SIDE:
        if (!sub) { o->aux = FM7_SIDE; en_hold(o, 9); if (t >= 3) { ++o->phase; o->vy = -27 * 64; } break; }
        if (sub == 1) {
            en_hold(o, o->vy < 0 ? 20 : 24);
            if (!fm_air7(o)) break;
            ++o->phase; o->timer = 0; en_hold(o, 25);
            fm_make7(o, 14 * r, 1, 0x400 * r, FS7_SIDE); fm_make7(o, 14 * r, 1, 0, FS7_FLASH);
            break;
        }
        en_hold(o, 25);
        if (t >= 10) fm_go7(o, rnd(o) & 1 ? FM7_RUN : FM7_DOWN);
        break;
    case FM7_DOWN:                                        /* step 1 up, 2 the ball is ready, 3 it is off, 4 landed */
        if (!sub) { o->aux = FM7_DOWN; en_hold(o, 9); if (t >= 3) { ++o->phase; o->vy = -27 * 64; o->vx = (10 + (rnd(o) & 3)) * 256 / 10; } break; }
        if (sub == 4) { en_hold(o, 16); if (t >= 15) fm_go7(o, FM7_RUN); break; }
        if (sub == 1 && (o->vy == 14 * 64 || (o->vy > -14 * 64 && rnd(o) % 28 == 0))) { ++o->phase; o->timer = 0; }
        else if (sub == 2 && t >= 7) { ++o->phase; fm_make7(o, 12 * r, 8, 0, FS7_DOWN); }
        en_hold(o, 19 + (o->phase & 15));
        fm_step7(o, o->vx);
        if (!fm_air7(o)) break;
        if (rnd(o) % 10 < 3) fm_go7(o, FM7_UP); else { o->phase = FM7_DOWN << 4 | 4; o->timer = 0; en_hold(o, 16); }
        break;
    default: {
        static const uint8_t f[6] = {26, 27, 26, 27, 28, 29};
        if (t == 1) { o->aux = FM7_UP; en_face_player(o); }
        en_hold(o, t <= 15 ? 16 : t <= 45 ? f[(t - 16) / 5] : 30);
        if (t == 46) fm_make7(o, 4 * r, -20, 0, FS7_RISE);
        if (t >= 105) { en_face_player(o); fm_go7(o, FM7_RUN); }
    }
    }
}
/* his weapon table in bars ($4A503E-$4A50BA), hit7's order; the Freeze Cracker (2) heals */
static const uint8_t k_fmhit7[8] = {1, 1, 0, 1, 1, 4, 3, 1};
static void ai_freeze7(Obj *o)
{
    const int v = R(O_INBOX + o->slot), hp = o->hp;
    int w = -1;
    box(o, 1, 4, 20, 28);
    for (int i = 0; i < 8; ++i) if (hit7(v, i)) w = i;
    if (w == 2 && !R(0x0640)) {
        o->hp = hp + 4 > 27 ? 27 : hp + 4; W(O_INBOX + o->slot, 0); W(0x0640, 60);
        SFX7(gage, 0x24);
    }
    int hit = en_boss_hits(o);
    if (hit && w >= 0 && w != 2) {
        o->hp = hp - mm6_cheats_dmg(k_fmhit7[w]); o->fate = 0; hit = 1;
        if (o->hp < 0) { o->hp = -1; o->fate = 4; hit = 2; }
    }
    if (hit == 2) return;
    freeze_man7(o);
    const int hurt = R(0x0640);
    o->flash = 0; o->hidden = 0;
    if (hurt && w != 2) { const int f = (60 - hurt) / 3 % 3; if (f == 1) en_hold(o, 31); else if (f == 2) o->hidden = 1; }
}

/* ---- his ice ---- */
static int fm_plain7(void) { return !mm6_coop_enabled() && !mm6_bass_guest(); }   /* Mega Man alone: the demake's picture of him in ice */
static int fm_frozen7(int seat)                          /* that player (-1: anyone) is */
{
    for (int i = 9; i <= LAST_SLOT; ++i)
        if (en_slot_kind(i) == T_FZSHOT7 && (R(O_PHASE + i) == FS7_HELD || R(O_PHASE + i) == FS7_FEET) && (seat < 0 || R(O_AUX + i) == seat)) return 1;
    return 0;
}
/* A charge breaks off: $22 has his colours change places; back to black first */
static void calm7(void)
{
    if (!R(0x22) || R(0x22) & 0x80 || R(0x0699)) return;
    W(0x22, 0); W(0x9E, 0);
    for (int n = 0; n < 2 && (R(0x0371) & 0x3F) != 0x0F; ++n) { const uint8_t c = R(0x0371); W(0x0371, R(0x0372)); W(0x0372, R(0x0373)); W(0x0373, c); }
    W(0x46, 1);
}
/* The ice o, w x h, meets a player: 1 one is frozen now. While one is, it hurts as a shot does (and that frees him) */
static int fm_cold7(Obj *o, int w, int h, int phase)
{
    int got = 0;
    if (fm_frozen7(-1)) shot_box(o, 1, w, h); else harmless(o);
    MM6_EACH_PLAYER if (!got && fz_alive7() && R(O_TYPE) != 3 && !R(0xA2) && !R(0x58) && touches_player(o, w, h) && !fm_frozen7(mm6_coop_seat())) {
        const int s = child_as(o, T_FZSHOT7, px(en_get_x(0)), px(en_get_y(0)), (R(O_FLAGS) & 0x40) != 0, phase);
        if (s >= 0) {
            W(O_AUX + s, mm6_coop_seat()); W(O_TIMER + s, 180); calm7();
            W(O_HP, R(O_HP) ? R(O_HP) - 1 : 0x80);       /* (MM6 runs his death) */
            SFX7(icemake, 0x3B); got = 1; harmless(o);
            if (en_trace()) fprintf(stderr, "[freeze7] player %d frozen%s, energy %d\n", mm6_coop_seat() + 1, phase == FS7_FEET ? " by his feet" : "", R(O_HP));
        }
    }
    return got;
}
/* A player in ice. vx, vy: his colours, while the ice has none of its own picture (Proto Man, Bass, two players) */
static void fm_colours7(Obj *o, int on)
{
    static const uint8_t ice[3] = {MM6_SEIZED | 0x0F, MM6_SEIZED | 0x30, MM6_SEIZED | 0x21};   /* (the bit, which the PPU leaves out, tells mm6_view.c: his own art hardly asks for these) */
    const int is = R(0x0371) == ice[0] && R(0x0372) == ice[1] && R(0x0373) == ice[2];
    if (is == on) return;
    if (on) { o->vx = R(0x0371) | R(0x0372) << 8; o->vy = R(0x0373); }
    const uint8_t his[3] = {(uint8_t)(o->vx & 63), (uint8_t)(o->vx >> 8 & 63), (uint8_t)(o->vy & 63)};
    for (int i = 0; i < 3; ++i) W(0x0371 + i, on ? ice[i] : his[i]);
    W(0x46, 1);
}
static void fm_player7(Obj *o)
{
    const int feet = o->phase == FS7_FEET, own = !feet && !fm_plain7();
    int left = o->timer, there = 0;
    harmless(o); en_hold(o, feet ? WP7_FOOT : WP7_ICE + (left <= 175)); o->hidden = own;
    MM6_EACH_PLAYER if (mm6_coop_seat() == o->aux) {
        const int pad = mm6_coop_held() & 0xCF;
        there = fz_alive7() && R(O_TYPE) != 3;
        if (left == 180) o->hp = pad;
        for (int b = pad & ~o->hp; b; b &= b - 1) left -= 5;
        o->hp = pad; --left;
        if (!there || (!master_alive(T_FREEZE7) && en_slot_kind(8) != T_W4_CAPS7) || R(0xA2) > 0x38) left = 0;   /* (or the Wily Capsule's ball: mm6_b7_capsule.h) */
        if (left > 0) held_input(0); else held_input(1);
        if (own) fm_colours7(o, left > 0);
        o->x = en_get_x(0); o->y = en_get_y(0);
    }
    if (left > 0) { o->timer = left; return; }
    if (there) { SFX7(icebreak, 0x3B); fz_pieces7(o, T_FZSHOT7, 0, -3, FS7_PIECE); }
    if (en_trace()) fprintf(stderr, "[freeze7] player %d free\n", o->aux + 1);
    o->fate = 2; o->hidden = 1;
}
/* ---- a player on fire ($48EA86): Turbo Man's wheel, the fires of Wily 2's turtle and the Wily Capsule's red balls do that (their f_4A0 is 1). He cannot move, each press takes 5
 * frames off the 180; a bar at once and each 36th frame, and nothing else hurts him. His picture is the demake's for Mega Man alone, else his own as he is hit, in its three pictures'
 * colours. An object of the kind that set him on fire has it, in the phase FIRE7 (aux: whose) ---- */
enum { FIRE7 = 0x60 };
static int burning7(int seat)                            /* that player (-1: anyone) is */
{
    for (int i = 9; i <= LAST_SLOT; ++i) {
        const int t = R(O_TYPE + i) && R(O_PHASE + i) == FIRE7 ? en_slot_kind(i) : -1;
        if ((t == T_TB_BWHEEL7 || t == T_W2_KPART7 || t == T_W4_SHOT7) && (seat < 0 || R(O_AUX + i) == seat)) return 1;
    }
    return 0;
}
static int seized7(int seat) { return fm_frozen7(seat) || burning7(seat); }
/* That player (his state is in RAM) is in ice, or burns: 1. Who has no picture of the demake's for it shows himself as he is hit (mm6_bass.c, mm6_proto.c) */
int mm6_en7x_seized(void)
{
    const int seat = mm6_coop_seat();
    if (burning7(seat)) return 1;
    for (int i = 9; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_FZSHOT7 && R(O_TYPE + i) && R(O_PHASE + i) == FS7_HELD && R(O_AUX + i) == seat) return 1;
    return 0;
}
static void hurts7(int n) { const int e = R(O_HP) & 0x7F; W(O_HP, e >= n ? e - n : 0x80); }   /* (0 is his last bar; MM6 runs his death) */
/* the fire o, w x h, meets a player: 1 one burns now, and n bars are gone */
static int fire_on7(Obj *o, int n, int w, int h)
{
    int got = 0;
    harmless(o);
    MM6_EACH_PLAYER if (!got && fz_alive7() && R(O_TYPE) != 3 && !R(0xA2) && !R(0x58) && touches_player(o, w, h) && !seized7(mm6_coop_seat())) {
        const int s = child_as(o, o->kd->type, px(en_get_x(0)), px(en_get_y(0)), (R(O_FLAGS) & 0x40) != 0, FIRE7);
        got = 1;
        hurts7(n); calm7();
        if (s >= 0) { W(O_AUX + s, mm6_coop_seat()); W(O_TIMER + s, 180); } else W(0xA2, 0x38);
        SFX7(damage, 0x33);
        if (en_trace()) fprintf(stderr, "[fire7] player %d burns, energy %d\n", mm6_coop_seat() + 1, R(O_HP));
    }
    return got;
}
static void fire_player7(Obj *o, int cell, int on)       /* cell: where its pictures begin; on: what set him on fire is there still */
{
    static const uint8_t hot[3][3] = {{0x4F, 0x4F, 0x4F}, {0x4F, 0x67, 0x56}, {0x56, 0x67, 0x4F}};   /* (each with MM6_SEIZED) */
    int left = o->timer;
    const int own = !fm_plain7(), look = left % 18 / 6;
    harmless(o); en_hold(o, cell + look); o->hidden = own;
    MM6_EACH_PLAYER if (mm6_coop_seat() == o->aux) {
        const int pad = mm6_coop_held() & 0xCF;
        const int there = fz_alive7() && R(O_TYPE) != 3;
        if (left == 180) o->hp = pad;
        if (there && on && left % 36 == 0) hurts7(1);
        for (int b = pad & ~o->hp; b; b &= b - 1) left -= left % 36 && left % 36 <= 5 ? left % 36 - (left > 5) : 5;   /* (no step over a bar's frame) */
        o->hp = pad; --left;
        if (!there || !on) left = 0;
        held_input(left <= 0);
        W(0xA2, left > 0 ? own ? 0x22 : 0x20 : there ? 0x38 : 0);   /* (nothing else hurts him, and 90 frames after. MM6 counts it down and shows him without its bit 1: at $20 he was not to be seen) */
        if (own) {
            int is = 0;
            for (int c = 0; c < 3; ++c) is |= R(0x0371) == hot[c][0] && R(0x0372) == hot[c][1] && R(0x0373) == hot[c][2];
            if (!is && left > 0) { o->vx = R(0x0371) | R(0x0372) << 8; o->vy = R(0x0373); }
            const uint8_t his[3] = {(uint8_t)(o->vx & 63), (uint8_t)(o->vx >> 8 & 63), (uint8_t)(o->vy & 63)}, *to = left > 0 ? hot[look] : his;
            if (is || left > 0) { for (int i = 0; i < 3; ++i) W(0x0371 + i, to[i]); W(0x46, 1); }
        }
        o->x = en_get_x(0); o->y = en_get_y(0);
    }
    if (left > 0) { o->timer = left; return; }
    if (en_trace()) fprintf(stderr, "[fire7] player %d free\n", o->aux + 1);
    o->fate = 2; o->hidden = 1;
}
/* in the ice, or on fire: Mega Man is in its picture */
static void seized_draw7(void)
{
    if (fm_plain7() && mm6_en7x_seized() && !(R(O_FLAGS) & 1)) W(O_FLAGS, R(O_FLAGS) | 1);
}
static void fm_break7(Obj *o) { SFX7(icebreak, 0x3B); fz_pieces7(o, T_FZSHOT7, 0, 0, FS7_PIECE); o->fate = 2; o->hidden = 1; }
static void fm_floor7(const Obj *o, int x, int freeze)   /* the floor's cell at x: ice, or itself again */
{
    int on = 0;
    const int k = duel7() ? mm6_crossover_current() : o->stage, i = mm6_crossover_cell_at(k, x, duel7() ? 216 : 200, FZ7_FLOOR, &on);   /* (a row lower in Wily 4) */
    if (i < 0 || on == freeze) return;
    if (freeze) mm6_crossover_switch(k, i); else mm6_crossover_unswitch(k, i);
}
static void ai_fzshot7(Obj *o)
{
    const int t = o->timer, x = px(o->x);
    if (o->phase == FS7_HELD || o->phase == FS7_FEET) { fm_player7(o); return; }
    if (!master_alive(T_FREEZE7) && o->phase != FS7_PIECE) { o->fate = 2; o->hidden = 1; return; }
    switch (o->phase) {
    case FS7_SIDE:
        en_hold(o, WP7_1 + 4);
        if (fm_cold7(o, 16, 16, FS7_HELD)) { o->fate = 2; o->hidden = 1; return; }
        o->x += o->vx;
        if (!solid7(o, -4, 0) && !solid7(o, 3, 0)) return;
        for (int i = 0; i < 6; ++i) {
            const int s = child(o, x, px(o->y), 0, FS7_CRACK);
            if (s >= 0) en_set_speed(s, 3 * mm6_cos7(60 * i), 3 * mm6_cos7(60 * i - 90));
        }
        SFX7(icebreak, 0x3B); o->fate = 2; o->hidden = 1;
        break;
    case FS7_FLASH: harmless(o); en_hold(o, WP7_1 + (t < 5 ? 5 : t < 10 ? 1 : 0)); if (++o->timer > 15) { o->fate = 2; o->hidden = 1; } break;
    case FS7_CRACK:                                       /* (aux: it has frozen him, and does no more) */
        en_hold(o, WP7_1 + 1);
        if (o->aux) harmless(o); else o->aux = fm_cold7(o, 16, 16, FS7_HELD);
        en_move_free(o); if (++o->timer >= 20) { o->fate = 2; o->hidden = 1; }
        break;
    case FS7_DOWN:
        en_hold(o, WP7_1 + (t >= 5 && t < 10 ? 5 : 4)); if (t < 10) ++o->timer;
        if (fm_cold7(o, 16, 16, FS7_HELD)) { o->fate = 2; o->hidden = 1; return; }
        o->y += 6 * 256;
        if (!solid7(o, 0, 0)) return;
        SFX7(floorfreeze, 0x3B);
        for (int i = 0; i < 2; ++i) {                    /* (their pictures begin 2 px over the floor) */
            const int s = child(o, x, (px(o->y) & ~15) + 6, !i, FS7_FLOOR);
            if (s >= 0) en_set_speed(s, i ? -0x300 : 0x300, 0);
        }
        fm_break7(o);
        break;
    case FS7_FLOOR: {
        const int back = o->vx > 0 ? -8 : 7;
        en_hold(o, WP7_3 + t / 10); o->timer = (t + 1) % 20;
        if (o->aux) harmless(o); else o->aux = fm_cold7(o, 16, 16, FS7_FEET);
        o->x += o->vx;
        if (solid7(o, back, -9)) { o->fate = 2; o->hidden = 1; return; }
        fm_floor7(o, px(o->x) + back, 1);
        break;
    }
    case FS7_RISE:
        harmless(o); en_hold(o, WP7_1 + (t < 10 ? 5 : 4)); if (t < 10) ++o->timer;
        o->y -= 6 * 256;
        if (!solid7(o, 0, 0)) return;
        o->y = ((px(o->y) & ~15) + 16) * 256; o->phase = FS7_ROOF; o->timer = 0; o->aux = 3; o->hidden = 1;
        SFX7(icebreak, 0x3B); fz_pieces7(o, T_FZSHOT7, 0, 8, FS7_PIECE);
        break;
    case FS7_ROOF: {                                      /* (its y: the ceiling's lower edge; aux: the ways that go on) */
        harmless(o); o->hidden = 1; en_hold(o, WP7_1); ++o->timer;
        for (int way = 0; way < 2; ++way) {
            const int at = x - 8 + (way ? o->timer : -o->timer);   /* (a picture's left edge) */
            if (!(o->aux >> way & 1) || (at + 16) & 31) continue;
            if (at < (x & ~255) || at >= (x | 255) || solid7(o, at - x, 8)) { o->aux &= ~(1 << way); continue; }
            SFX7(icemake, 0x3B);
            child(o, at + 8, px(o->y) + 9, 0, FS7_ICICLE);
        }
        if (!o->aux || o->timer > 240) o->fate = 2;
        break;
    }
    case FS7_ICICLE:
        shot_box(o, 3, 10, 17); en_hold(o, WP7_2 + (t < 10 ? 0 : t < 20 ? 1 : 2));
        if (t < 40) { ++o->timer; return; }
        o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (!solid7(o, 0, 7)) return;
        fm_floor7(o, x, 0); fm_floor7(o, x + 16, 0);
        fm_break7(o);
        break;
    case FS7_PIECE: fz_piece7(o, WP7_1 + 8 + (o->aux & 3)); break;
    default: o->fate = 2; o->hidden = 1;
    }
}

/* His entrance ($4A536F; the frames $4A50D2-$4A5108): he stands there in a block of ice, shakes it off and strikes his pose, 324 frames; only then MM6's
 * intro goes on, with a fall of nothing, and fills his bar. 1: not yet, his picture in *pic. */
enum { FM7_X = 220, FM7_Y = 177 };
static int fz_intro7(int k, int *pic)
{
    static const uint8_t f[][2] = {{0, 90}, {1, 5}, {2, 5}, {3, 5}, {1, 5}, {2, 5}, {3, 5}, {0, 60}, {4, 5}, {5, 5}, {6, 90}, {8, 10}, {7, 10}, {9, 4}, {10, 4}, {11, 4}, {12, 4}, {13, 4}, {14, 4}};
    uint8_t *m = ram7(); (void)k;
    int t = m[FZ7_IN] | m[FZ7_INH] << 8, i = 0;
    if (t == 0xFFFF) return 0;
    const int x7 = FM7_X - (duel7() ? 16 : 0), y7 = FM7_Y + (duel7() ? 16 : 0);   /* (his places: scenedata.txt 27, 65; at home 348, 50) */
    W(O_X + 8, x7); W(O_XSUB + 8, 0); W(O_Y + 8, y7);
    int left = t++;
    while (i < (int)(sizeof f / sizeof f[0]) && left >= f[i][1]) left -= f[i++][1];
    if (i == sizeof f / sizeof f[0]) { m[FZ7_IN] = m[FZ7_INH] = 0xFF; m[FZ7_DOWN] = 0; W(O_Y + 8, y7 - 1); return 0; }
    *pic = f[i][0];
    if (f[i][0] == 5 && !left) {
        SFX7(icebreak, 0x3B);
        Obj o; memset(&o, 0, sizeof o);
        o.stage = k; o.slot = 8; o.x = (R(O_XPAGE + 8) * 256 + x7) * 256; o.y = (y7 - 8) * 256;
        fz_pieces7(&o, T_FZSHOT7, 0, 0, FS7_PIECE);
    }
    m[FZ7_IN] = (uint8_t)t; m[FZ7_INH] = (uint8_t)(t >> 8);
    return 1;
}
static void fz_draw7(int k, int s)
{
    uint8_t *m = ram7(); (void)k; (void)s;
    if (R(O_TYPE + 8) == 0x93 && m[FZ7_INH] == 0xFF && !m[FZ7_DOWN]) {   /* MM6's fall: none of its thunder and lightning (burst_draw7) */
        if (R(0xDC) == 0x61) { W(0xDC, 0xFF); W(0x0370, 0x0F); }
        if (R(0x11) & 1) m[FZ7_DOWN] = 1;
    }
}

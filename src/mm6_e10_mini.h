/* [MM10] The mini-bosses of Strike Man's, Sheep Man's and Solar Man's stages, and the shutters of their rooms (read by mm6_enemies9x.c, a
 * section at a time: mm6_e10_all.h; Blade Man's fort: mm6_blade10x.h). MM10 makes them from its table of boss rooms, not from the stage's
 * list: k_mini10 (E10_MINI) places them. Offsets and numbers are MM10's (US DOL); Normal's where they depend on the difficulty; HP is
 * half of MM10's, as everywhere here. y is the screen's: MM10's room y + 16. */
#ifdef E10_ENUM
       T_GOAL10, T_FIRE10, T_BULB10,
#endif
#ifdef E10_MINI                                          /* {stage, page, kind, x, y} */
    {MM6X_X9_MM10 + 5, 5, T_GOAL10, 128, 80}, {MM6X_X9_MM10 + 5, 16, T_GOAL10, 128, 80}, {MM6X_X9_MM10 + 7, 9, T_FIRE10, 128, 120},
    {MM6X_X9_MM10 + 4, 12, T_BULB10, 128, 76},
    {MM6X_X9_MM10 + 9, 8, T_FIRE10, 128, 120}, {MM6X_X9_MM10 + 9, 13, T_BULB10, 128, 76},   /* Wily 2's */
#endif
#ifdef E10_MAPS
    {T_GOAL10, 0, {0, 0, 14, 15, 1, 13}}, {T_GOAL10, 1, {0, 0, 0, 0, 0, 13, 13, 15, 15}}, {T_GOAL10, 3, {0, 0, 14, 15, 1, 13}},
    {T_GOAL10, 11, {0, 0, 0, 0, 13, 13, 13, 15, 15}}, {T_GOAL10, 13, {0, 0, 14, 15, 1, 13}},
    {T_GOAL10, 15, {0, 11, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10}}, {T_GOAL10, 17, {0, 11, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10}, -4},
    {T_GOAL10, 19, {0, 11, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10}}, {T_GOAL10, 21, {0, 0, 10, 0, 9, 9}},
    {T_FIRE10, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14, 14, 0, 13, 14, 15}},   /* (its pale yellow as white: one sprite a tile) */
    {T_FIRE10P, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14, 14, 0, 13, 14, 15}},
    {T_BULB10, 0, {0, 1, 0, 3, 0, 2, 4}},                /* (the machine itself and its belts are in the background; 6, the jellyfish's black outline: EXTRA COLOURS') */
    {T_BULB10, 9, {0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 5}}, {T_BULB10, 11, {0, 1, 0, 3, 0, 2, 4}},
#endif
#ifdef E10_ROWS
    {M10(0x01010500u), T_GOAL10, 26, 32, 0x26, "MM10 goalkeeper", 15, 4, 0, {2 | OWN, 0, 1, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x01010A00u), T_FIRE10, 36, 24, 0x3E, "MM10 fire birds", 20, 4, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x01010A01u), T_FIRE10P, 36, 24, 0x3E, "MM10 fire birds (purple)", 20, 4, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0, 1},
    {M10(0x01010900u), T_BULB10, 44, 58, 0x34, "MM10 light bulb", 20, 4, -28, {2 | OWN, 1, 0, 0}, 0x1FFFE0, 0, -1, 0},
#endif
#ifdef E10_CASES
    case T_GOAL10: return ai_goal10;
    case T_FIRE10: case T_FIRE10P: return ai_fire10;
    case T_BULB10: return ai_bulb10;
#endif
#ifdef E10_CODE
/* ---- their rooms ------------------------------------------------------------------------------------------------ */
enum { MINI_DONE = 15 };                                 /* stage RAM: Solar Man's birds are beaten */
/* Mega Man is in the room `page`, down from its shutter, and nothing scrolls */
static int mini_in(int page)
{
    return pl_alive() && en_player_placed() && R(0x57) == page && !R(0x56) && !R(0x58) && !R(0xF9) && R(O_XPAGE) == page && !R(O_YPAGE) && R(O_Y) >= 0x40 &&
           R(O_X) >= 0x20 && R(O_X) < 0xE8;
}
static int mini_slot(uint8_t type)                       /* the living mini-boss (a child's phase is $80 on), -1 none */
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == type && R(O_PHASE + s) < 0x80) return s;
    return -1;
}
static int fbird(int kind) { return kind == T_FIRE10 || kind == T_FIRE10P; }   /* (the first bird, the second) */
static int mini_count(uint8_t type, int lo, int hi)      /* its children in phases lo .. hi */
{
    int n = 0;
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) n += (en_slot_kind(s) == type || (type == T_FIRE10 && fbird(en_slot_kind(s)))) && R(O_PHASE + s) >= lo && R(O_PHASE + s) <= hi;
    return n;
}
static int mini_cell(int k, int x, int y, int group, int on)   /* 1: it was the other way */
{
    int was = 0;
    const int i = mm6_crossover_cell_at(k, x, y, group, &was);
    if (i < 0 || !was == !on) return 0;
    if (on) mm6_crossover_switch(k, i); else mm6_crossover_unswitch(k, i);
    return 1;
}
/* A shutter between page p and to (the next, but for Wily 1's second archive): 4 cells wide in p's floor from column at on (vert), or 4 high in its right edge from row at on.
 * One step every 4 frames; all: at once. */
static void mini_gate(int k, int p, int to, int vert, int at, int open, int all)
{
    if (!all && R(0xF3) & 3) return;
    for (int c = 0; c < 4; ++c) {
        const int i = at + (vert || !open ? c : 3 - c), a = p * 256 + 16 * i + 8, a2 = to * 256 + 16 * i + 8, b = 16 * i + 8;   /* (one in a wall opens from below) */
        int n;
        if (vert) n = mini_cell(k, a, 0xE8, M9_SW_SHUT, open) | mini_cell(k, a, 0xF0 - 1, M9_SW_SHUT, open) | mini_cell(k, a2, 8, M9_SW_SHUT, open) | mini_cell(k, a2, 24, M9_SW_SHUT, open);
        else n = mini_cell(k, p * 256 + 0xF8, b, M9_SW_SHUT, open) | mini_cell(k, to * 256 + 8, b, M9_SW_SHUT, open);
        if (!n) continue;
        if (!c) SFX10(SE10_EM_SHUTTER, SE9_SHUTTER, 0x30);
        if (!all) return;
    }
}
/* room: the page of the pair with a boss who keeps him in (0 none) */
static const struct { uint8_t st, page, to, vert, at, room; } k_gate10[] = {
    {0, 9, 10, 0, 9, 0},                                 /* Blade Man: into the fort's room */
    {4, 11, 12, 1, 1, 0}, {5, 4, 5, 1, 6, 0}, {5, 15, 16, 1, 6, 0}, {7, 8, 9, 0, 9, 9}, {7, 9, 10, 0, 9, 9},
    {8, 3, 4, 0, 9, 4}, {8, 4, 5, 0, 9, 4}, {8, 26, 30, 1, 6, 0}, {8, 43, 44, 0, 9, 0}, {8, 44, 45, 0, 9, 45},   /* Wily's castle */
    {9, 7, 8, 0, 9, 8}, {9, 8, 9, 0, 9, 8}, {9, 12, 13, 1, 1, 0}, {9, 28, 29, 0, 9, 0}, {9, 29, 30, 1, 6, 0},
    {10, 2, 3, 0, 9, 0}, {10, 9, 10, 0, 6, 0}, {10, 21, 22, 0, 9, 0}, {10, 29, 30, 0, 3, 0}, {10, 33, 34, 0, 9, 0}, {10, 34, 35, 1, 6, 0},
    {12, 13, 14, 1, 6, 0}, {12, 14, 15, 1, 6, 0},
    {13, 28, 29, 1, 10, 0}, {13, 29, 30, 1, 2, 0},      /* the first special stage */
};
static void mini_tick(int k, int st)
{
    if (st && st != 4 && st != 5 && (st < 7 || st > 13 || st == 11)) return;
    if (!en_player_placed()) {                           /* a restart: MM10 loads its map again */
        mm6_crossover_unswitch_group(k, M10_SW_EXIT); mm6_crossover_unswitch_group(k, M10_SW_GOAL); mm6_crossover_unswitch_group(k, M9_SW_SHUT);
        if (st == 5) mm6_crossover_unswitch_group(k, M9_SW_BLOCK);   /* (Strike Man's lockers) */
        if (st == 7 || st == 9) sram()[MINI_DONE] = 0;
        return;
    }
    if (!pl_alive() || R(O_YPAGE) || R(0x58) || R(0xF9)) return;
    const int p = R(O_XPAGE), x = R(O_X), y = R(O_Y), archive = st == 8 && sram()[13] == 1;   /* (mm6_c10_archive.h: ARM_ON) */
    /* Strike Man's two goals have the same crossbar, so its cells share their ids: out of the first room it opens again, or the second goal
     * is shut before he is in, and he stands on it for ever */
    if (st == 5 && p != 5 && p != 16 && mm6x_group_on(k, M10_SW_GOAL)) mm6_crossover_unswitch_group(k, M10_SW_GOAL);
    for (unsigned i = 0; i < sizeof k_gate10 / sizeof k_gate10[0]; ++i) {
        const int a = k_gate10[i].page, b = k_gate10[i].to, at = k_gate10[i].at, room = k_gate10[i].room;
        if (k_gate10[i].st != st || (p != a && p != b)) continue;
        if (!mm6_tall_end(1) && !mm6_tall_end(0)) continue;   /* (who flies ahead of Wily 3's lift waits at the shutter for it: a room is left from its own picture) */
        if (k_gate10[i].vert) {
            const int c = 16 * at + 32, near = p == a && y >= 0xB8 && abs(x - c) <= 40;
            int on = 0;                                  /* MM10's opens once and lets him through ($8008C5B0): a jump over it does not shut it again (F9 report faa60e) */
            if (p == a) mm6_crossover_cell_at(k, a * 256 + 16 * at + 8, 0xE8, M9_SW_SHUT, &on);
            if (p == a) mini_gate(k, a, b, 1, at, near || on, near && y > 0xD8);   /* (falling: the rest at once, a closed cell below would crush him) */
            else if (y >= 0x38 && y < 0xE0) mini_gate(k, a, b, 1, at, 0, 0);
        } else {
            const int near = (p == a ? x >= 0xD0 : x < 0x20) && abs(y - 16 * at - 40) <= 56;   /* (not from the floor above) */
            const int held = p == room && room && (archive || (st != 8 && !sram()[MINI_DONE] && mini_slot(T_FIRE10) >= 0 && (a == room || x >= 0x20)));
            mini_gate(k, a, b, 0, at, near && !held, 0);
        }
    }
}
/* what an explosion is made of: a child in this phase */
enum { MINI_BOOM = 0xFE };
static void mini_boom(const Obj *o, int x, int y) { child(o, x, y, 0, MINI_BOOM); SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); }

/* ---- The goalkeeper (Strike Man's pages 5 and 16; class 1 index 5: record $802F5898, init $800B5A80, run $800B5C98; its parts class 2
 * index $A, $802F5B48; set $26). HP 30. The head is where the goal's crossbar has its gap, 128 px over the floor: Mega Man reaches it
 * from a fist's back. It fades in, the bar closes round it (mm6_crossover9.c: M10_SW_GOAL, two cells every 8 frames, $800B5EEC), then
 * again and again: one fist and, once it and the ball are gone and 20 frames later, the other, each with a ball from its side
 * ($800B6324); 15 frames; both ($800B671C; in the second goal one of them strikes only where it lands); 30 frames.
 * A fist fades in 84 px beside and 40 px below the head, comes in at $300, 18 px at least, until he is no longer before it or it has come
 * 64 px (one) / 32 px (both), waits 10 frames and falls (from $200 up, + $40 a frame, $700 at most): two shock waves, the ground
 * shakes 10 frames, 25 frames' rest. Both: they slide at each other (from $200 the other way, + $40, $300 at most) until they meet
 * under the head, 20 frames. Then up at $280, out at $140 to the wall, 20 frames, gone. It carries him; it hurts from the side and
 * from below while it falls, lies, slides and leaves. Who it hits makes it go ($800B7A..).
 * phase GH_*; aux: bit 0 the side it looks at (1 left), bit 1 the second of the two; hp. The second goal has sparks on its posts.
 * Fist: phase GF_*; aux: bit 0 the left one, bit 1 one of both, bit 2 it slides, bit 3 it hit him. */
enum { GH_INIT, GH_FADE, GH_BAR, GH_LOOK, GH_ONE, GH_PAUSE, GH_BOTH, GH_PAUSE2, GH_DIE,
       GF_IN = 0x80, GF_CROSS, GF_STOP, GF_FALL, GF_LAND, GF_SLIDE, GF_MET, GF_UP, GF_OUT, GF_WAIT, GF_GONE, GF_DELAY, GF_LAST = 0x8F,
       GW_INIT = 0x90, GW_RUN, GS_INIT = 0xA0, GS_ON, GB_INIT = 0xB0, GB_FLY, GB_LAST = 0xBF };
static void goal_fist(const Obj *o, int left, int more)
{
    const int c = child(o, (px(o->x) & ~255) + (left ? 44 : 212), px(o->y) + 40, left, more & 4 || !(more & 2) || (px(o->x) >> 8) == 5 ? GF_IN : GF_DELAY);
    if (c >= 0) W(O_AUX + c, (uint8_t)(left | more));
}
/* a fist that is solid now, with the point (x, y) in it; 0 none */
static int fist_at(int x, int y)
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s)
        if (en_slot_kind(s) == T_GOAL10 && R(O_PHASE + s) >= GF_CROSS && R(O_PHASE + s) <= GF_WAIT && abs(x - px(en_get_x(s))) < 13 && abs(y - px(en_get_y(s))) < 13) return s;
    return 0;
}
static void goal_part(Obj *o)
{
    const int page = px(o->x) >> 8, x0 = page * 256, head = mini_slot(T_GOAL10);
    int x, y; en_player_pos(&x, &y);
    if (o->phase == MINI_BOOM) { harmless(o); o->hidden = 1; o->fate = 5; return; }
    if (head < 0 || R(O_PHASE + head) == GH_DIE) { o->fate = 5; return; }
    if (o->phase >= GB_INIT) {                            /* the ball: aux: bit 0 it met a wall, bits 1-2 its bounces off the floor */
        if (o->phase == GB_INIT) { o->hp = 1; o->phase = GB_FLY; o->timer = 30; o->vx = o->right ? 0x440 : -0x440; o->vy = 0; }
        box(o, 1, 3, 15, 15);
        if (en_take_hits(o) == 2) { o->fate = 5; return; }
        en_hold(o, 21);
        if (o->timer) --o->timer;
        o->x += o->vx; o->y += o->vy;
        o->vy = o->vy + 0x30 > 0x700 ? 0x700 : o->vy + 0x30;
        const int bx = px(o->x), to = o->vx > 0 ? bx + 8 : bx - 8;
        if (o->timer < 10 && px(o->y) < 208 && (to < x0 + 32 || to >= x0 + 224)) {
            o->x = (o->vx > 0 ? x0 + 215 : x0 + 40) * 256;
            o->vx = o->aux & 1 ? -o->vx : -2 * o->vx; o->aux |= 1;
            SND10(SE10_EM_BOUNCE);
        }
        /* MM10 asks for solid objects with the walls ($8005D7E8, $8005DAC4) and the floor ($8005D208): the fists */
        const int fist = o->timer < 10 ? fist_at(to, px(o->y)) : 0, top = o->vy > 0 ? fist_at(px(o->x), px(o->y) + 8) : 0;
        if (fist && (px(en_get_x(fist)) > px(o->x)) == (o->vx > 0)) {
            o->vx = o->aux & 1 ? -o->vx : -2 * o->vx; o->aux |= 1;
            SND10(SE10_EM_BOUNCE);
        }
        const int floor = top && px(en_get_y(top)) > px(o->y) ? px(en_get_y(top)) - 13 : 208;
        if (o->vy > 0 && (o->aux >> 1) < 2 && px(o->y) + 8 >= floor) {
            o->y = (floor - 8) * 256; o->vy = -o->vy * 0xF4 / 256; o->vx = o->vx * 0x9C / 256; o->aux += 2;
            SND10(SE10_EM_BOUNCE);
        }
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    if (o->phase >= GS_INIT) {                            /* a spark: aux 1 a standing one */
        o->phase = GS_ON;
        shot_box(o, 6, o->aux ? 12 : 32, o->aux ? 47 : 8);
        en_hold(o, (o->aux ? 17 : 19) + (R(0xF3) / 3 & 1));
        return;
    }
    if (o->phase >= GW_INIT) {                            /* a shock wave */
        if (o->phase == GW_INIT) { o->phase = GW_RUN; o->vx = 0x140; o->timer = 0; }
        shot_box(o, 4, 8, 24);
        en_hold(o, o->timer < 4 ? 15 : 16);
        ++o->timer;
        o->x += o->right ? o->vx : -o->vx;
        o->hidden = o->vx < 0xC0 && o->timer & 2;
        if ((o->vx = o->vx * 0xF6 / 256) < 0x40 || wall(o, px(o->x) + (o->right ? 4 : -4), px(o->y))) o->fate = 2;
        return;
    }
    /* a fist */
    const int32_t fx = o->x, fy = o->y;
    const int ride = en_rider(o), two = o->aux >> 1 & 1, left = o->aux & 1, came = abs(px(o->x) - (x0 + (left ? 44 : 212)));
    W(O_INBOX + o->slot, 0);
    int hurts = 0, f = 10, solid = 1;
    if (o->aux & 8) { o->phase = GF_GONE; o->timer = 0; o->aux &= ~8; }
    o->right = left;
    switch (o->phase) {
    case GF_DELAY: solid = 0; o->hidden = 1; if (++o->timer > 20) { o->phase = GF_IN; o->timer = 0; } break;
    case GF_IN:
        solid = 0; f = o->timer < 16 ? 12 : 11;
        if (++o->timer >= 32) { o->phase = GF_CROSS; o->timer = 0; }
        break;
    case GF_CROSS:
        o->x += left ? 0x300 : -0x300;
        if (came >= 18 && ((left ? x <= px(o->x) : x >= px(o->x)) || came > (two ? 32 : 64))) { o->phase = GF_STOP; o->timer = 10; }
        break;
    case GF_STOP: if (!--o->timer) { o->phase = GF_FALL; o->vy = -0x200; } break;
    case GF_FALL:
        hurts = 1;
        o->y += o->vy;
        o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
        if (o->vy <= 0 || !wall(o, px(o->x), px(o->y) + 12)) break;
        o->y = (((px(o->y) + 12) & ~15) - 12) * 256;
        o->phase = GF_LAND; o->timer = 25 + (two && !(o->aux & 4) ? 20 : 0);
        child(o, px(o->x) - 13, 208 - 12, 0, GW_INIT); child(o, px(o->x) + 13, 208 - 12, 1, GW_INIT);
        SFX10(SE10_COM_LAND, SE9_EXPLOSION, 0x27);
        break;
    case GF_LAND: {
        const int t = 25 + (two && !(o->aux & 4) ? 20 : 0) - o->timer;
        hurts = 1;
        if (t <= 10) W(SHAKE_Y, t < 10 && t & 2 ? 2 : 0);
        if (--o->timer) break;
        o->phase = o->aux & 4 ? GF_SLIDE : GF_UP; o->vx = left ? -0x200 : 0x200; o->timer = 180;
        break;
    }
    case GF_SLIDE: {
        const int page5 = page == 5;                      /* (the second goal's goes on to the wall) */
        hurts = 1;
        o->vx += left ? 0x40 : -0x40;
        if (o->vx > 0x300) o->vx = 0x300; else if (o->vx < -0x300) o->vx = -0x300;
        if (!(o->vx > 0 ? wall(o, px(o->x) + 13, px(o->y)) : wall(o, px(o->x) - 13, px(o->y)))) o->x += o->vx;
        else if ((o->vx > 0) == left) o->timer = 1;
        if (page5 && abs(px(o->x) - (x0 + 128)) < 14) { o->x = (x0 + 128 + (left ? -13 : 13)) * 256; o->timer = 1; if (left) SFX10(0x6D, SE9_EXPLOSION, 0x27); }
        if (!--o->timer) { o->phase = GF_MET; o->timer = 20; }
        break;
    }
    case GF_MET: hurts = 1; if (!--o->timer) o->phase = GF_UP; break;
    case GF_UP:
        o->y -= 0x280;
        if (px(o->y) <= 80 + 40) { o->y = (80 + 40) * 256; o->phase = GF_OUT; }
        break;
    case GF_OUT: {                                        /* (from the far side it goes to the wall there) */
        const int way = px(o->x) < x0 + 128 ? -1 : 1;
        hurts = 1;
        o->x += way * 0x140;
        if (px(o->x) + way * 13 < x0 + 32 || px(o->x) + way * 13 >= x0 + 224) { o->phase = GF_WAIT; o->timer = 20; }
        break;
    }
    case GF_WAIT: if (!--o->timer) { o->phase = GF_GONE; o->timer = 0; } break;
    case GF_GONE:
        solid = 0; f = o->timer < 16 ? 11 : 12;
        if (++o->timer >= 32) { o->fate = 2; return; }
        break;
    }
    en_hold(o, f);
    if (!solid) { o->cls = 0; return; }
    const int right = o->right;
    solid_box(o, 0x50, 20, 20); o->right = right;
    if (hurts && !ride && y + HEAD > px(o->y) - 4 && touches_player(o, 21, 18) && pl_alive()) { box(o, 6, 4, 22, 20); o->aux |= 8; }   /* (his feet are not on it) */
    en_carry(o, ride && !(o->aux & 8), fx, fy);
}
static void goal_bar(int k, int page, int step)          /* the crossbar, from outside; then what lies on it */
{
    static const uint8_t c[3][3] = {{9, 6, 4}, {8, 7, 4}, {7, 8, 3}};
    for (int i = 0; i < 2; ++i) mini_cell(k, page * 256 + c[step][i] * 16 + 8, c[step][2] * 16 + 8, M10_SW_GOAL, 1);
}
static void goal_open(int k, int page)
{
    if (page == 5) { for (int x = 2; x < 6; ++x) for (int y = 13; y < 15; ++y) { mini_cell(k, page * 256 + x * 16 + 8, y * 16 + 8, M10_SW_EXIT, 1); mini_cell(k, 6 * 256 + x * 16 + 8, 8, M10_SW_EXIT, 1); } }
    else for (int y = 10; y < 13; ++y) for (int x = 14; x < 17; ++x) mini_cell(k, page * 256 + x * 16 + 8, y * 16 + 8, M10_SW_EXIT, 1);
}
static void ai_goal10(Obj *o)
{
    if (o->phase >= 0x80) { goal_part(o); return; }
    const int page = px(o->x) >> 8;
    if (o->phase == GH_INIT) {
        int on = 0;
        harmless(o); o->hidden = 1;
        mm6_crossover_cell_at(o->stage, page * 256 + (page == 5 ? 0x28 : 0xE8), page == 5 ? 0xD8 : 0xA8, M10_SW_EXIT, &on);
        if (on) { o->fate = 2; return; }                 /* (beaten before) */
        if (!mini_in(page)) return;
        o->phase = GH_FADE; o->timer = 0; o->hp = o->kd->hp;
        return;
    }
    if (o->phase < GH_LOOK) {
        harmless(o); o->hidden = 0;
        ++o->timer;
        if (o->phase == GH_FADE) {
            en_hold(o, o->timer <= 16 ? 2 : o->timer <= 32 ? 1 : 0);
            if (o->timer > 40) { o->phase = GH_BAR; o->timer = 0; }
            return;
        }
        en_hold(o, 0);
        if (o->timer % 8 == 1 && o->timer < 24) goal_bar(o->stage, page, o->timer / 8);
        if (o->timer < 32) return;
        for (int i = 0; page == 16 && i < 4; ++i) {
            static const uint8_t at[4][3] = {{48, 80, 0}, {208, 80, 0}, {24, 184, 1}, {232, 184, 1}};
            const int c = child(o, page * 256 + at[i][0], at[i][1], 0, GS_INIT);
            if (c >= 0) W(O_AUX + c, at[i][2]);
        }
        o->aux = rnd(o) & 1; o->phase = GH_LOOK; o->timer = 20;
        return;
    }
    if (o->phase == GH_DIE) {                             /* three explosions, 8 frames apart, then the way opens */
        static const int8_t at[3][2] = {{-8, -16}, {8, 16}, {0, 0}};
        harmless(o); en_hold(o, 5); o->hidden = o->timer & 1;
        if (o->timer % 8 == 0) mini_boom(o, px(o->x) + at[o->timer / 8][0], px(o->y) + at[o->timer / 8][1]);
        if (++o->timer <= 16) return;
        W(SHAKE_Y, 0);
        goal_open(o->stage, page);
        if (page == 5) { mini_boom(o, page * 256 + 48, 224); mini_boom(o, page * 256 + 80, 216); } else { mini_boom(o, page * 256 + 236, 176); mini_boom(o, page * 256 + 244, 196); }
        o->fate = 2; en_screw(page * 256 + 128, 128);
        return;
    }
    o->hidden = 0;
    box(o, 1, 4, 26, 32);
    if (en_take_hits(o) == 2) { o->fate = 0; o->hp = 1; o->phase = GH_DIE; o->timer = 0; harmless(o); return; }
    const int left = o->aux & 1, fists = mini_count(T_GOAL10, GF_IN, GF_LAST), balls = mini_count(T_GOAL10, GB_INIT, GB_LAST);
    en_hold(o, o->phase == GH_LOOK || balls ? (left ? 3 : 4) : 5);
    switch (o->phase) {
    case GH_LOOK:
        if (--o->timer > 0) break;
        goal_fist(o, left, 0);
        child(o, page * 256 + (left ? 2 : 254), 96, left, GB_INIT);
        o->phase = GH_ONE;
        break;
    case GH_ONE:
        if (fists || balls) break;
        if (o->aux & 2) { o->aux &= 1; o->phase = GH_PAUSE; o->timer = 15; } else { o->aux = 2 | (left ^ 1); o->phase = GH_LOOK; o->timer = 20; }
        break;
    case GH_PAUSE:
        if (--o->timer) break;
        if (page == 5) { goal_fist(o, 0, 6); goal_fist(o, 1, 6); }
        else { const int w = rnd(o) & 1; goal_fist(o, w, 6); goal_fist(o, w ^ 1, 2); }
        o->phase = GH_BOTH;
        break;
    case GH_BOTH: if (!fists) { o->phase = GH_PAUSE2; o->timer = 30; } break;
    case GH_PAUSE2: if (!--o->timer) { o->aux = rnd(o) & 1; o->phase = GH_LOOK; o->timer = 20; } break;
    }
}

/* ---- The fire birds (Solar Man's page 9; class 1 index $A: record $80300D60, init $800DEE14, run $800DEF2C; a bird class index $1C, init
 * $800DDD44, run $800DDEFC; the embers $802E9678 index $12; set $3E). HP 40 each. They fall in from above, the first to the right and
 * low (32 px over the floor), the other to the left and high (128 px); there they hover (8 px up and down, 128 frames). Then in turn,
 * each when both are still: they change heights ($1C0) or both dash across, by chance, no more than twice running ($800DF0..); and a high
 * one, or the last one, throws three embers at Mega Man (48 px apart, 50 frames' flight, 60 when he is over 128 px away; gravity $40), which burn 30 frames on the floor.
 * A dash waits until the low one is at the bottom of its hover (a lone high one: the top); the bird turns into fire (motions 2, 5),
 * flies $400 with two flames behind it, and turns round at the far side. The second has its set's second colours, and its flames too ($2F of an object
 * is added to its colour row: $80093FE0; the init puts the bird's number there, $800DDDB8, and a flame its bird's, $800DDB3C); the embers are all orange.
 * phase BQ_* (no picture; aux: the last choice, bit 2 it was twice). A bird: phase BF_*; aux: bit 0 right, bit 1 high, bits 2-3 what it is to do BO_*,
 * bit 4 done with it; timer; vx the hover's angle; an ember: BM_*. */
enum { BQ_INIT, BQ_IN, BQ_MOVE, BQ_MOVED, BQ_THROWN, BQ_LAST,
       BF_IN = 0x80, BF_LAND, BF_POSE, BF_HOVER, BF_SWAP, BF_CROUCH, BF_BURN, BF_FLY, BF_BACK, BF_THROW0, BF_THROW, BF_DIE, BF_END = 0x8F, BM_INIT = 0x90, BM_FLY, BM_BURN, BFT_INIT = 0xA0 };
enum { BO_SWAP = 1, BO_DASH, BO_THROW };
static int fbird_step(int t, const uint8_t *m)            /* frame at tick t of a motion {frame, ticks, .., 255}; -1 over */
{
    for (; *m != 255; m += 2) { if (t < m[1]) return m[0]; t -= m[1]; }
    return -1;
}
static const uint8_t k_fbird2[] = {0, 4, 19, 3, 20, 3, 19, 3, 0, 3, 19, 3, 255}, k_fbird3[] = {7, 8, 4, 14, 5, 11, 6, 7, 255},
                     k_fbird5[] = {2, 3, 11, 8, 12, 8, 13, 3, 14, 3, 15, 3, 255}, k_fbird7[] = {15, 3, 14, 3, 13, 3, 255};
static int fbird_y(int high) { return high ? 80 : 176; }
static void fbird_part(Obj *o)
{
    const int x0 = px(o->x) & ~255;
    int x, y; en_player_pos(&x, &y);
    if (o->phase == MINI_BOOM) { harmless(o); o->hidden = 1; o->fate = 5; return; }
    if (o->phase >= BFT_INIT) {                            /* a flame behind a dashing one (aux its slot, timer its place) */
        if (!fbird(en_slot_kind(o->aux)) || R(O_PHASE + o->aux) != BF_FLY) { o->fate = 2; return; }
        shot_box(o, 4, 24, 12);
        o->x += o->right ? 0x400 : -0x400;
        en_hold(o, 8 + (R(0xF3) / 4 + o->timer) % 3);
        return;
    }
    if (o->phase >= BM_INIT) {                            /* an ember; vx, vy are set */
        if (o->phase == BM_INIT) { o->phase = BM_FLY; o->hp = 0; o->timer = 0; }
        shot_box(o, 3, 8, 8);                             /* ($803009D8: weapons pass through it) */
        en_hold(o, 16 + R(0xF3) / 4 % 3);
        if (o->phase == BM_BURN) { if (!--o->timer) o->fate = 2; return; }
        o->x += o->vx; o->y += o->vy;
        o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
        if (o->vy > 0 && wall(o, px(o->x), px(o->y) + 4)) { o->y = (((px(o->y) + 4) & ~15) - 4) * 256; o->phase = BM_BURN; o->timer = 30; }
        else if (en_offscreen(o)) o->fate = 2;
        return;
    }
    const int high = o->aux >> 1 & 1, todo = o->aux >> 2 & 3;
    if (o->phase == BF_DIE) {
        harmless(o); en_hold(o, 0); o->hidden = o->timer & 1;
        if (++o->timer < 16) return;
        o->fate = 5; SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27);
        en_screw(px(o->x), px(o->y));
        return;
    }
    if (o->phase == BF_IN && !o->timer) { o->hp = o->kd->hp; o->vy = high ? 0x360 : 0x640; }
    const int fire = o->phase == BF_FLY || (o->phase == BF_BURN && o->timer >= 19);
    if (fire) box(o, 1, 4, 44, 12); else box(o, 1, 4, 34, 28);
    if (en_take_hits(o) == 2) { o->fate = 0; o->hp = 1; o->phase = BF_DIE; o->timer = 0; harmless(o); mini_boom(o, px(o->x), px(o->y) - 8); return; }
    int f = 0;
    ++o->timer;
    switch (o->phase) {
    case BF_IN:                                           /* down, slower and slower, a little up again */
        f = o->timer / 7 & 3;
        o->y += o->vy;
        if ((o->vy -= 0x20) < -0x80) { o->phase = BF_LAND; o->vy = 0xC0; }
        break;
    case BF_LAND:
        f = o->timer / 7 & 3;
        o->y += o->vy;
        if (px(o->y) >= fbird_y(high)) { o->y = fbird_y(high) * 256; o->phase = BF_POSE; o->timer = 0; }
        break;
    case BF_POSE:
        f = fbird_step(o->timer, k_fbird3);
        if (f < 0) { f = 0; o->phase = BF_HOVER; o->timer = 0; o->vx = 0; }
        break;
    case BF_HOVER: {
        f = o->timer / 7 & 3; if (o->timer >= 28) o->timer = 0;
        o->vx = (o->vx + 2) & 255;
        o->y = fbird_y(high) * 256 + sin256(o->vx << 8) * 8;
        if (!todo) break;
        const int lone = mini_count(T_FIRE10, BF_IN, BF_END) < 2;
        if (todo == BO_SWAP) { o->phase = BF_SWAP; o->aux ^= 2; o->timer = 0; }
        else if (todo == BO_THROW) { o->phase = BF_THROW0; o->timer = 0; }
        else {
            int go = high ? lone && o->vx > 184 && o->vx < 200 : o->vx > 56 && o->vx < 72;   /* a high one goes with the low one */
            for (int s = FIRST_SLOT; high && !lone && s <= LAST_SLOT; ++s) go |= s != o->slot && fbird(en_slot_kind(s)) && (R(O_PHASE + s) == BF_CROUCH || (R(O_PHASE + s) == BF_HOVER && R(O_AUX + s) & 2));
            if (go) { o->phase = BF_CROUCH; o->timer = 0; }
        }
        break;
    }
    case BF_SWAP: {                                       /* (aux: already the new height) */
        static const uint8_t m4[4] = {0, 19, 20, 19};
        f = m4[o->timer / 3 & 3]; if (o->timer >= 12) o->timer = 0;
        const int to = fbird_y(high) * 256;
        o->y += high ? -0x1C0 : 0x1C0;
        if (high ? o->y > to : o->y < to) break;
        o->y = to; o->phase = BF_HOVER; o->timer = 0; o->vx = 0; o->aux &= 3;
        break;
    }
    case BF_CROUCH:
        f = fbird_step(o->timer, k_fbird2);
        if (f >= 0) break;
        f = 2; o->phase = BF_BURN; o->timer = 0; SFX10(0x71, SE9_LAVA, 0x27);
        break;
    case BF_BURN:
        f = fbird_step(o->timer, k_fbird5);
        if (f >= 0) break;
        f = 8; o->phase = BF_FLY; o->timer = 0; o->x += (o->right ? 27 : -27) * 256;
        for (int i = 1; i < 3; ++i) {
            const int c = child(o, px(o->x) + (o->right ? -19 : 19) * i, px(o->y), o->right, BFT_INIT);
            if (c >= 0) { W(O_AUX + c, o->slot); W(O_TIMER + c, (uint8_t)i); }
        }
        break;
    case BF_FLY:
        f = 8 + o->timer / 4 % 3;
        if (o->timer >= 120) o->timer = 0;
        o->x += o->right ? 0x400 : -0x400;
        if (o->right ? px(o->x) < x0 + 244 : px(o->x) > x0 + 12) break;
        o->x = (o->right ? x0 + 224 : x0 + 32) * 256; o->phase = BF_BACK; o->timer = 0;
        break;
    case BF_BACK:
        f = fbird_step(o->timer, k_fbird7);
        if (f >= 0) break;
        f = 0; o->phase = BF_HOVER; o->timer = 0; o->right ^= 1; o->aux = (o->aux & 3) ^ 1;   /* (vx is where it was) */
        break;
    case BF_THROW0:
        f = fbird_step(o->timer, k_fbird2);
        if (f < 0) { f = 7; o->phase = BF_THROW; o->timer = 0; }
        break;
    case BF_THROW:
        f = fbird_step(o->timer, k_fbird3);
        if (o->timer == 22) {
            const int ex = px(o->x) + (o->right ? 10 : -10), ey = px(o->y), far = abs(x - ex) > 128, t = far ? 60 : 50;
            for (int i = -1; i < 2; ++i) {
                int d = x + 48 * i - ex;
                if (d > 200) d = 200; else if (d < -200) d = -200;
                const int c = child_as(o, T_FIRE10, ex, ey, o->right, BM_INIT);   /* (orange from either bird) */
                if (c >= 0) en_set_speed(c, d * 256 / t, (208 - 4 - ey) * 256 / t - 0x40 * t / 2);
            }
            SFX10(0x70, SE9_LAVA, 0x27);
        }
        if (f < 0) { f = 0; o->phase = BF_HOVER; o->timer = 0; o->aux &= 3; }
        break;
    }
    en_hold(o, f);
}
static void ai_fire10(Obj *o)
{
    if (o->phase >= 0x80) { fbird_part(o); return; }
    const int page = px(o->x) >> 8;
    harmless(o); o->hidden = 1; en_hold(o, 0);
    if (o->phase == BQ_INIT) {
        if (sram()[MINI_DONE]) { o->fate = 2; return; }
        if (!mini_in(page)) return;
        for (int i = 0; i < 2; ++i) {
            const int c = child_as(o, i ? T_FIRE10P : T_FIRE10, page * 256 + (i ? 32 : 224), 8, i, BF_IN);
            if (c >= 0) W(O_AUX + c, i ? 2 : 1);
        }
        o->phase = BQ_IN; o->aux = 0;
        return;
    }
    int slot[2], n = 0, still = 1;
    for (int s = FIRST_SLOT; s <= LAST_SLOT && n < 2; ++s)
        if (fbird(en_slot_kind(s)) && R(O_PHASE + s) >= BF_IN && R(O_PHASE + s) <= BF_END) {
            if (R(O_PHASE + s) != BF_HOVER || R(O_AUX + s) >> 2) still = 0;
            slot[n++] = s;
        }
    if (!n) { sram()[MINI_DONE] = 1; o->fate = 2; return; }
    if (!still) return;
    if (o->phase == BQ_IN || o->phase == BQ_MOVE) {
        int d = rnd(o) & 1;
        if (o->aux & 4 && d == (o->aux & 1)) d ^= 1;
        o->aux = d | (o->aux & 8 && d == (o->aux & 1) ? 4 : 0) | 8;   /* (bit 3: there was one) */
        for (int i = 0; i < n; ++i) W(O_AUX + slot[i], R(O_AUX + slot[i]) | (d ? BO_DASH : BO_SWAP) << 2);
        o->phase = BQ_MOVED;
    } else {
        for (int i = 0; i < n; ++i) if (n == 1 || R(O_AUX + slot[i]) & 2) W(O_AUX + slot[i], R(O_AUX + slot[i]) | BO_THROW << 2);
        o->phase = BQ_MOVE;
    }
}

/* ---- The light bulb (Sheep Man's page 12; class 1 index 9: record $802F93B8, init $800D40F8, run $800D42E4; its parts class 2 index $17,
 * $802F9200, init $800D2144; set $34). HP 40. A bulb on pipes over two conveyor belts; dark, it cannot be hurt. Mega Man walking on a belt
 * turns it (it carries him back, $160 at most); after 60 frames and every 20 more it sends a charge up its pipes, the three in turn,
 * at $300 (path $802D1010). The first to arrive wakes the bulb: dim for 30 frames, then lit for 90 (10 more for every frame that a charge
 * touches it now, some 60 a charge; each belt sends at most two meanwhile, $80679C58) and flashing for 30, and as long as that lasts four of the stage's blocks are there, two steps up at either side
 * ($802D10A0; class $802F6160, their state 1 $800BE57C): from the upper ones he can hit it. Then two bolts run out of it along
 * the floor and through the pipes back into it at $380 (path $802D1040), and it is dark again. Every 210 frames, when none is left, four
 * rocks in it part for 64 frames and are two jellyfish (HP 6): off at $1C0, slower by $F8 / 256 a frame until $40, 60 frames' rest, then
 * at Mega Man in one of 8 directions. Beaten: explosions, only its socket is left, and the floor under it opens.
 * It is too big for sprites: bulb_draw puts it and the belts into the background, in the room's two greens (rows 0, 3) and the belts' row 1,
 * whose free colour is the bulb's pale yellow; its four sets of colours ($34's palettes) are BL_*. Not here: a second spark behind each charge.
 * phase BH_*; aux: bits 0-1 BL_*, bits 2-4 what is there (BP_*); vx: how long it is lit; vy: the charges each belt has sent since. A part: BR_*. */
enum { BH_INIT, BH_ENTER, BH_WAIT, BH_LIT, BH_BOLTS, BH_DIE, BH_BROKEN,
       BR_BELTS = 0x80, BR_CHARGE = 0x90, BR_ACROSS, BR_CHARGE_L = 0x9F, BR_ROCK = 0xA0, BR_JELLY = 0xB0, BR_JFLY, BR_JREST, BR_JELLY_L = 0xBF, BR_BOLT = 0xC0, BR_BRUN };
enum { BULB_LIT = 90, BULB_MORE = 2 };                    /* Normal's (Easy 100 and 3, Hard 80 and 1) */
enum { BL_DARK, BL_DIM, BL_FULL, BP_EYES = 4, BP_BODY = 8, BP_BROKEN = 16 };
enum { BP_W = 224, BP_H = 192, BP_X = 16, BP_Y = 32, BP_BELT = 16 };   /* the picture's left top on the page; codes from BP_BELT on: the belts' */
static int bulb_page(int s) { return s == MM6X_X9_MM10 + 9 ? 13 : 12; }   /* (Sheep Man's stage; Wily 2) */
static uint8_t s_bpart[8][BP_H][BP_W], s_bpic[BP_H][BP_W], s_bnes[3][BP_BELT + 6];   /* frames 0-4, 17-19; as it is now; the codes' colours by BL_* */
static int s_bmade, s_bkey = -1, s_bwant;                /* as s_fmade; the picture in s_bpic; the one to draw: aux | the belts' frames << 8, << 10 */
static int bulb_pictures(void)
{
    if (s_bmade) return s_bmade > 0;
    const int g10 = s_g10;
    uint32_t n;
    int ok = 1;
    s_g10 = 1; s_bmade = -1;
    for (int i = 0; i < 8; ++i)
        ok &= layout_put(0x34, i < 5 ? (unsigned)i : 12u + (unsigned)i, s_bpart[i][0], BP_W, BP_H, 128 - BP_X, i == 0 ? 208 - BP_Y : i < 5 ? 104 - BP_Y : 208 - BP_Y);
    /* its colours 7-15 by set: $34's palette, the others are in its layout file (part 3: sets of 9 after 4 bytes) */
    const uint8_t *d = part(F_DAT, 0x34, &n);
    const uint32_t at = d && n > 16 ? be32(d + 8) + 4 : 0;
    ok = ok && at && at + 54 <= n;
    for (int l = 0; ok && l < 3; ++l) {
        for (int v = 7; v < 16; ++v) s_bnes[l][v] = mm6_select_mm9_color(be16(d + at + 18u * (unsigned)(2 - l) + 2u * (unsigned)(v - 7)));
        s_bnes[l][BP_BELT] = 0x0F;
        ok &= set_nes(0x34, 2, &s_bnes[l][BP_BELT + 2]) && set_nes(0x34, 5, &s_bnes[l][BP_BELT + 5]);
    }
    s_g10 = g10;
    s_bmade = ok ? 1 : -1;
    if (!ok) fprintf(stderr, "[enemies9x] MM10 light bulb: no pictures\n");
    return ok;
}
static void bulb_compose(int want)
{
    if (want == s_bkey) return;
    s_bkey = want;
    memcpy(s_bpic, s_bpart[0], sizeof s_bpic);
    const int over[2] = {want & BP_BODY ? 1 : want & BP_BROKEN ? 4 : -1, !(want & BP_EYES) || (want & 3) == BL_FULL ? -1 : (want & 3) == BL_DIM ? 2 : 3};
    for (int i = 0; i < 2; ++i)
        for (int y = 0; over[i] >= 0 && y < BP_H; ++y)
            for (int x = 0; x < BP_W; ++x) if (s_bpart[over[i]][y][x]) s_bpic[y][x] = s_bpart[over[i]][y][x];
    memset(s_bpic[208 - BP_Y], 0, BP_W * (BP_H - 208 + BP_Y));
    for (int side = 0; side < 2; ++side) {               /* the belts: 80 px each, black too */
        const uint8_t *p = s_bpart[5 + (want >> (8 + 2 * side) & 3) % 3][208 - BP_Y];
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 80; ++x) {
                const int v = p[y * BP_W + 128 - BP_X - 40 + x];
                s_bpic[208 - BP_Y + y][(side ? 160 : 16) - BP_X + x] = (uint8_t)(BP_BELT + (v == 2 || v == 5 ? v : 0));
            }
    }
}
static void bulb_clear(int s, int page)                  /* the room as it was */
{
    for (int y = BP_Y / 16; y < (BP_Y + BP_H) / 16; ++y)
        for (int x = BP_X / 16; x < (BP_X + BP_W) / 16; ++x) {
            uint8_t t[4], p;
            if (y == 13 && x > 5 && x < 10) continue;    /* (the floor that opens) */
            if (mm6x9_cell(s, page, x, y, t, &p) >= 0) en_put_cell(page * 256 + x * 16, y * 16, t, p);
        }
    fort_restore(s);
}
static void bulb_draw(int s, int page)
{
    if (page != bulb_page(s) || mini_slot(T_BULB10) < 0) { bulb_clear(s, page); return; }
    if (R(0x56) || !bulb_pictures()) return;
    bulb_compose(s_bwant);
    const uint8_t *pal = mm6x9_page_palette(s, page);
    static const int k_rr1[3] = {1, 3, 0}, k_rr2[3] = {2, 1, 3};
    const int *rr = k_rr1;
    uint8_t c3[3][3];
    for (int i = 0; i < 3; ++i) for (int k = 0; k < 3; ++k) c3[i][k] = pal[4 * rr[i] + 1 + k];
    if (page == 13) {                                    /* (Wily 2: the belts are row 2; the room leaves 1 and 3 free: the greens; pale yellow, white and green) */
        rr = k_rr2;
        for (int k = 0; k < 3; ++k) { c3[0][k] = pal[9 + k]; c3[2][k] = s_bnes[BL_FULL][7 + k]; }
        c3[1][0] = 0x09; c3[1][1] = 0x0B; c3[1][2] = 0x1B;
        mm6x9_lend_rows(page, 1u << 1 | 1u << 3);
        put_colours(0x0365, c3[1]); put_colours(0x036D, c3[2]);
    } else {
        c3[0][0] = s_bnes[BL_FULL][7];
        mm6x9_lend_rows(page, 1u << 1);
        put_colours(0x0365, c3[0]);
    }
    const BgPic b = {s_bpic[0], s_bnes[s_bwant & 3], BP_W, BP_H, BP_BELT + 6, 1};
    bg_pic(s, page, page * 256 + BP_X, BP_Y, &b, 3, rr, (const uint8_t (*)[3])c3);
}
static int bulb_lit(void)                                /* the steps are there */
{
    const int m = mini_slot(T_BULB10);
    return m >= 0 && R(O_PHASE + m) == BH_LIT;
}
static void bulb_step(Obj *o)                            /* one of them (T_BOONE10, phase $80) */
{
    W(O_INBOX + o->slot, 0);
    if (!bulb_lit()) { o->fate = 2; return; }
    const int t = o->timer;
    if (o->timer < 25) ++o->timer;
    solid_box(o, 0x50, 16, 16);
    en_hold(o, t < 5 ? 1 : t < 13 ? 0 : t < 16 ? 2 : t < 22 ? 3 : t < 25 ? 4 : 0);
}
/* the belt he stands on: 0 left, 1 right, -1 none */
static int bulb_belt_of(int x0)
{
    int x, y; en_player_pos(&x, &y);
    x -= x0;
    return pl_alive() && !mm6_controls_hurt() && abs(y + HEAD - 208) <= 3 ? x > 16 && x < 96 ? 0 : x > 160 && x < 240 ? 1 : -1 : -1;
}
/* both belts: vx the way he runs (0 not), vy its push, timer the frames, hp the picture's, aux: bits 0-1 / 2-3 the pictures, 4-5 the next pipe, 6 the belt */
static void bulb_belts(Obj *o, int x0)
{
    int n = o->hp & 15, was = o->aux >> 6 & 1, len = 6, walk = 0, dir = 0, side = -1;
    MM6_EACH_PLAYER {                                    /* (the object itself sees who is nearer to the middle; if both run, the belt that goes) */
        const int b = bulb_belt_of(x0), st = R(0x94);
        if (b >= 0 && (st == 1 || st == 2) && (!walk || b == was)) { walk = 1; side = b; dir = R(O_FLAGS) & 0x40 ? 1 : -1; }
    }
    harmless(o); o->hidden = 1; en_hold(o, 0);
    if (o->vx && (!walk || dir != o->vx || side != was)) { o->vx = 0; o->timer = 0; }
    if (walk) {
        if (!o->vx) { o->vx = dir; o->timer = 0; if (side != was) o->vy = 0; o->aux = (o->aux & 0x3F) | side << 6; was = side; }
        if (++o->timer > 5) { o->vy -= 0x100 * dir; if (abs(o->vy) > BELT_SPEED) o->vy = -BELT_SPEED * dir; }   /* (as the treadmills': mm6_e10_sheep.h) */
        len = o->timer < 56 ? 10 - o->timer / 8 : 3;
        if (o->timer == 60 || o->timer == 80) {
            const int i = o->aux >> 4 & 3;
            static const uint8_t from[3] = {106, 74, 42};
            const int m = mini_slot(T_BULB10), sent = (side ? O_VY : O_VYSUB) + m;
            o->timer = 60;
            if (m < 0 || R(O_PHASE + m) != BH_LIT || R(sent) < BULB_MORE) {   /* (while it is lit no more than these; $800D3C4C) */
                if (m >= 0 && R(O_PHASE + m) == BH_LIT) W(sent, R(sent) + 1);
                const int c = mini_count(T_BULB10, BR_CHARGE, BR_CHARGE_L) < 4 ? child(o, x0 + 128 + (side ? from[i] : -from[i]), 207, !side, BR_CHARGE) : -1;
                if (c >= 0) W(O_AUX + c, (uint8_t)i);
                o->aux = (o->aux & 0x4F) | (i + 1) % 3 << 4;
                SND10(0x6E);
            }
        }
    } else if (o->vy) o->vy = abs(o->vy) <= 0x10 ? 0 : o->vy + (o->vy > 0 ? -0x10 : 0x10);
    if (o->vy) {
        MM6_EACH_PLAYER if (bulb_belt_of(x0) == was) en_push_player(o->stage, o->vy);
        if (++n > len) { const int sh = 2 * was, f = ((o->aux >> sh & 3) + (o->vy < 0 ? 1 : 2)) % 3; n = 0; o->aux = (o->aux & ~(3 << sh)) | f << sh; }
    }
    o->hp = 0x40 | n;
}
static void bulb_part(Obj *o)
{
    const int x0 = px(o->x) & ~255, m = mini_slot(T_BULB10);
    if (o->phase == MINI_BOOM) { harmless(o); o->hidden = 1; o->fate = 5; return; }
    if (m < 0 || R(O_PHASE + m) >= BH_DIE) { o->fate = o->phase >= BR_ROCK ? 5 : 2; return; }
    if (o->phase == BR_BELTS) { bulb_belts(o, x0); return; }
    if (o->phase >= BR_BOLT) {                            /* aux: where on its path; timer: the px left there */
        static const struct { int8_t x, y; uint8_t n; } path[12] = {{0, 1, 80}, {-1, 0, 32}, {0, -1, 80}, {-1, 0, 32}, {0, 1, 80}, {-1, 0, 32}, {0, -1, 56}, {1, 0, 32}, {0, 1, 56}, {1, 0, 32}, {0, -1, 96}, {1, 0, 40}};
        static const uint8_t m9[4] = {13, 14, 16, 15};
        if (o->phase == BR_BOLT) { o->phase = BR_BRUN; o->aux = 0; o->vx = path[0].n * 256; SND10(0x6F); }
        shot_box(o, 3, 13, 12);
        en_hold(o, m9[R(0xF3) / 3 & 3]);
        int go = o->vx < 0x380 ? o->vx : 0x380;
        o->x += path[o->aux].x * (o->right ? -go : go); o->y += path[o->aux].y * go;
        if ((o->vx -= go) > 0) return;
        if (++o->aux == 12) { o->fate = 2; return; }
        o->vx = path[o->aux].n * 256;
        return;
    }
    if (o->phase >= BR_JELLY) {                           /* aux: its angle */
        if (o->phase == BR_JELLY) { o->hp = 3; o->phase = BR_JFLY; o->timer = 0; o->vx = o->aux ? -0x1C0 : 0x1C0; o->vy = 0; }
        box(o, 1, 3, 14, 20);
        if (en_take_hits(o) == 2) return;
        if (++o->timer >= 60 && o->phase == BR_JREST) {
            int x, y, best = 0; en_player_pos(&x, &y);
            long d0 = -0x7FFFFFFF;
            for (int a = 0; a < 256; a += 4) {
                const long d = (long)(x - px(o->x)) * sin256((a + 64 & 255) << 8) + (long)(y - px(o->y)) * sin256(a << 8);
                if (d > d0) { d0 = d; best = a; }
            }
            for (int d; d = (best - o->aux) & 255, d > 32 && d < 224;) o->aux = (o->aux + (d < 128 ? 32 : -32)) & 255;
            o->vx = sin256((o->aux + 64 & 255) << 8) * 0x1C0 / 256; o->vy = sin256(o->aux << 8) * 0x1C0 / 256;
            o->phase = BR_JFLY; o->timer = 0;
        }
        if (o->phase == BR_JFLY) {
            o->x += o->vx; o->y += o->vy;
            o->vx = o->vx * 0xF8 / 256; o->vy = o->vy * 0xF8 / 256;
            if (abs(o->vx) < 0x40 && abs(o->vy) < 0x40) { o->phase = BR_JREST; o->timer = 0; }
        }
        en_hold(o, (o->phase == BR_JREST ? 5 : 6) + (R(0xF3) >> 3 & 1) * 2);
        return;
    }
    harmless(o);
    if (o->phase == BR_ROCK) {                            /* aux: which way */
        o->x += o->aux & 1 ? 0x20 : -0x20; o->y += o->aux & 2 ? 0x20 : -0x20;
        en_hold(o, 9 + o->timer / 12 % 2);
        if (++o->timer < 64) return;
        if (o->aux < 2) { const int c = child(o, x0 + 128, 96, o->aux, BR_JELLY); if (c >= 0) W(O_AUX + c, o->aux ? 0 : 0x80); }
        o->fate = 2;
        return;
    }
    static const uint8_t up[3] = {54, 77, 94}, in[3] = {74, 42, 11};   /* a charge; aux: the pipe */
    en_hold(o, 11 + R(0xF3) / 3 % 2);
    if (o->phase == BR_CHARGE) {
        o->y -= 0x300;
        if (px(o->y) <= 208 - up[o->aux]) { o->y = (208 - up[o->aux]) * 256; o->phase = BR_ACROSS; }
        return;
    }
    o->x += o->right ? 0x300 : -0x300;
    const int to = x0 + 128 + (o->right ? -in[o->aux] : in[o->aux]);
    if (o->aux == 2 && abs(px(o->x) - (x0 + 128)) < 30) {   /* it touches the bulb, for some 6 frames ($800D4028), and each counts */
        const int p = R(O_PHASE + m), left = R(O_VX + m) << 8 | R(O_VXSUB + m);
        if (p == BH_WAIT || p == BH_BOLTS) { W(O_PHASE + m, BH_LIT); W(O_TIMER + m, 0); en_set_speed(m, BULB_LIT, 0); }
        else if (p == BH_LIT && R(O_TIMER + m) == 30) { const int n = left ? left + 10 : BULB_LIT; W(O_VX + m, n >> 8); W(O_VXSUB + m, n); }
    }
    if (o->right ? px(o->x) < to : px(o->x) > to) return;
    o->x = to * 256; o->phase = BR_CHARGE;
    if (++o->aux == 3) o->fate = 2;
}
static void bulb_open(int k)
{
    const int page = bulb_page(mm6x_x9_stage(k));
    for (int x = 6; x < 10; ++x) {
        for (int y = 13; y < 16; ++y) mini_cell(k, page * 256 + x * 16 + 8, y * 16 + 8 - (y == 15), M10_SW_EXIT, 1);
        mini_cell(k, (page + 1) * 256 + x * 16 + 8, 8, M10_SW_EXIT, 1);
    }
}
static void ai_bulb10(Obj *o)
{
    if (o->phase >= 0x80) { bulb_part(o); return; }
    const int page = px(o->x) >> 8, x0 = page * 256;
    int on = 0, belts = 0;
    if (o->phase == BH_INIT) {
        harmless(o); o->hidden = 1;
        mm6_crossover_cell_at(o->stage, x0 + 0x68, 0xD8, M10_SW_EXIT, &on);
        if (on) { o->fate = 2; return; }                 /* (beaten before) */
        if (!mini_in(page)) return;
        o->phase = BH_ENTER; o->timer = 0; o->aux = BL_DARK; o->hp = o->kd->hp;
        const int c = child(o, x0 + 128, 200, 0, BR_BELTS);
        if (c >= 0) W(O_HP + c, 0x40);
    }
    o->hidden = 1; en_hold(o, 0);                         /* (bulb_draw shows it) */
    if (o->phase == BH_WAIT || o->phase == BH_BOLTS || (o->phase == BH_LIT && o->timer < 30)) shot_box(o, 4, 44, 58);
    else if (o->phase != BH_LIT) harmless(o);
    switch (o->phase) {
    case BH_ENTER:                                        /* first its eyes, then the bulb */
        if (++o->timer == 20) o->aux |= BP_EYES;
        if (o->timer == 60) o->aux |= BP_BODY;
        if (o->timer >= 100) { o->phase = BH_WAIT; o->timer = 210; }
        break;
    case BH_WAIT:
        o->aux = BP_EYES | BP_BODY | BL_DARK;
        if (++o->timer < 210) break;
        o->timer = 0;
        if (mini_count(T_BULB10, BR_ROCK, BR_JELLY_L)) break;
        for (int i = 0; i < 4; ++i) { const int c = child(o, x0 + 128, 96, 0, BR_ROCK); if (c >= 0) W(O_AUX + c, (uint8_t)i); }
        break;
    case BH_LIT:                                          /* (timer stops at 30 while vx runs down, then 30 frames' flashing) */
        o->aux = (o->aux & ~3) | (o->timer < 30 || (o->timer > 30 && o->timer & 4) ? BL_DIM : BL_FULL);
        if (o->timer < 30) {
            if (++o->timer < 30) break;
            static const int8_t at[4][2] = {{56, -40}, {96, -88}, {-56, -40}, {-96, -88}};
            for (int i = 0; i < 4; ++i) child_as(o, T_BOONE10, x0 + 128 + at[i][0], 208 + at[i][1], 0, 0x80);
            harmless(o);                                  /* (they come without the stage's blocks' sound: $800BE57C) */
            break;
        }
        box(o, 1, 4, 44, 58);
        if (en_take_hits(o) == 2) { o->fate = 0; o->hp = 1; o->phase = BH_DIE; o->timer = 0; o->vx = 0; harmless(o); break; }
        if (o->vx > 0) --o->vx;
        else if (++o->timer >= 60) { o->phase = BH_BOLTS; o->timer = 0; o->vx = 0; }
        break;
    case BH_BOLTS:
        o->aux = BP_EYES | BP_BODY | BL_DIM;
        if (!o->timer) { child(o, x0 + 128 - 11, 128, 0, BR_BOLT); child(o, x0 + 128 + 11, 128, 1, BR_BOLT); }
        if (++o->timer >= 30) { o->phase = BH_WAIT; o->timer = 0; }
        break;
    case BH_DIE: case BH_BROKEN: {                        /* (it blinks) */
        static const int16_t at[5][2] = {{0, -112}, {-20, -110}, {20, -150}, {20, -110}, {-20, -150}};
        o->aux = BL_DIM | (o->timer & 2 ? 0 : o->phase == BH_DIE ? BP_BODY : BP_BROKEN);
        if (o->phase == BH_DIE ? !o->timer : o->timer % 15 == 0 && o->timer < 60) { const int i = o->phase == BH_DIE ? 0 : 1 + o->timer / 15; mini_boom(o, x0 + 128 + at[i][0], 208 + at[i][1]); }
        ++o->timer;
        if (o->phase == BH_DIE) { if (o->timer > 16) { o->phase = BH_BROKEN; o->timer = 0; } break; }
        if (o->timer < 70) break;
        bulb_clear(mm6x_x9_stage(o->stage), page);
        bulb_open(o->stage);
        mini_boom(o, x0 + 112, 216); mini_boom(o, x0 + 144, 220);
        o->fate = 2; en_screw(x0 + 80, 128);              /* (beside the way down) */
        return;
    }
    }
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_BULB10 && R(O_PHASE + i) == BR_BELTS) belts = R(O_AUX + i) & 15;
    s_fpage = page; s_fbulb = 1; s_fk = o->stage; s_bwant = o->aux | belts << 8;   /* (drawn by fort_tick) */
}
#endif

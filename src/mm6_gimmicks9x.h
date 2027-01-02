/* [MM9] The stages' gimmicks; included by mm6_enemies9x.c, whose tables and helpers it uses. Numbers are MM9's (DOL,
 * classes from the master table $80280390): appearing blocks $8027FB38, warp holes $8027FB08, swings $8027F8A0, wall
 * blocks $8027FAE8, rope platforms $80280080, bubbles $80280010. An MM9 "frame counter" of theirs is MM6's $F3: all
 * their periods divide 256. */

/* the placement this object came from (its id's and its record's parameters): index in s_st[].obj, -1 none */
static int placed(const Obj *o)
{
    const int s = mm6x_x9_stage(o->stage);
    for (int i = 0; i < s_st[s].def.nobj; ++i) {
        const Mm2Obj *b = &s_st[s].obj[i];
        int x = b->screen << 8 | b->x, y = b->y;
        if (b->type != o->kd->type) continue;
        mm6_tall_from(&x, &y);                           /* ([MM7] in a room higher than the picture) */
        if (x == px(o->x) && abs(y - px(o->y)) < 2) return i;
    }
    return -1;
}
static const Mm2Obj *place_of(const Obj *o, int i) { return &s_st[mm6x_x9_stage(o->stage)].obj[i]; }
static int param(const Obj *o, int i) { return s_st[mm6x_x9_stage(o->stage)].par[i]; }
static int param2(const Obj *o, int i) { return s_st[mm6x_x9_stage(o->stage)].par2[i]; }
static void solid_box(Obj *o, int cls, int w, int h) { o->cls = (uint8_t)cls; o->hitbox = (uint8_t)en_hitbox(w, h); o->right = 0; }

/* Appearing blocks (Plug Man): kind n is there for 128 frames from frame 64 n of every 256. */
static void ai_buwn(Obj *o)
{
    int t = (R(0xF3) - 64 * (o->kd->type - T_BUWN0)) & 255;
    W(O_INBOX + o->slot, 0);
    o->hidden = t >= 128;
    if (o->hidden) { o->cls = 0; return; }
    if (!t && px(o->x) > CAM_X - 8 && px(o->x) < CAM_X + 264) mm6_music9_sfx(SE9_APPEAR_BLOCK);
    solid_box(o, 0x50, 16, 16);
    en_hold(o, t < 35 ? t / 7 : 1);
}

/* Warp holes (Galaxy Man): n and n ^ 1 are a pair. Touched (20 x 8 px), a hole takes Mega Man, unseen, to the other in
 * 32 frames on a straight line; he comes out 16 px above it, upwards at $700. The flight is in the stage RAM and run
 * by mm6_en9x_tick: the hole he entered can scroll out of the picture. */
enum { WR_TIME = 8, WR_TO, WR_XS, WR_YS, WR_XF, WR_YF };   /* stage RAM: frames left, the placement he flies to, speeds (1/256 px: hi, lo) */
enum { WARP_FRAMES = 32 };
/* where a flight can be: Galaxy Man's stage and Wily 1's swing (page 18). Not all of Wily 1: its boss has WR_TIME as PM_WALL. */
static int warps(int s) { return s == 2 || (s == 8 && R(O_XPAGE) == 18); }
static void ai_warp(Obj *o)
{
    W(O_INBOX + o->slot, 0);
    if (!o->phase) { int i = placed(o); if (i < 0) { o->fate = 2; return; } o->aux = i; o->phase = 1; }
    o->cls = 0; o->right = 0; o->hidden = 0;
    uint8_t *m = sram();
    const int s = mm6x_x9_stage(o->stage);
    if (m[WR_TIME]) {                                        /* white while he flies; the pad is off before he moves (co-op: mm6_en9x_tick) */
        if (!mm6_coop_ready()) held_input(0);
        en_hold(o, 3 + o->timer / 3 % 3); o->timer = (o->timer + 1) % 9;
        return;
    }
    o->timer = (o->timer + 1) & 15;
    en_hold(o, o->timer >> 3);
    /* below the picture MM6 has already taken his life (38:8EFC, y >= $F0): he would fly, land and die there (found 2026-12-24) */
    if (!pl_alive() || R(O_YPAGE) || R(O_Y) >= 0xF0 || !touches_player(o, 20, 8)) return;
    for (int i = 0; i < s_st[s].def.nobj; ++i) {
        const Mm2Obj *b = &s_st[s].obj[i];
        if (b->type != T_WARP || s_st[s].par[i] != (param(o, o->aux) ^ 1)) continue;
        int vx = (b->screen * 256 + b->x - px(o->x)) * 256 / WARP_FRAMES, vy = (b->y - 16 - px(o->y)) * 256 / WARP_FRAMES;
        mm6_music9_sfx(SE9_WARP);
        m[WR_TIME] = WARP_FRAMES; m[WR_TO] = (uint8_t)i;
        m[WR_XS] = (uint8_t)(vx >> 8); m[WR_XF] = (uint8_t)vx; m[WR_YS] = (uint8_t)(vy >> 8); m[WR_YF] = (uint8_t)vy;
        W(O_XPAGE, (uint8_t)(o->x >> 16)); W(O_X, (uint8_t)(o->x >> 8)); W(O_XSUB, 0);
        W(O_YPAGE, 0); W(O_Y, px(o->y) - HEAD); W(O_YSUB, 0);
        mm6_coop_lead();                                 /* co-op: he leads (the flight is moved at the frame's end) */
        o->timer = 0;
        return;
    }
}
/* MM6 crushes him where the line goes through a wall (Wily 1: 32 px of it between the holes; found 2026-12-26). 38:8E62: he dies */
static int on_warp_crush(uint16_t addr)
{
    (void)addr;
    const int k = mm6_crossover_current();
    if (cyc_mod_isolated() || k < 0 || !mm6x_is_x9(k) || !warps(mm6x_x9_stage(k)) || !sram()[WR_TIME] || !pl_alive()) return 0;
    return 1;
}
/* The octopus' ink (80076CD8 -> 800B6534, effect $0E): Mega Man is black with a grey outline and a dark face until he takes
 * another weapon (800B5FBC) or starts again. IK_ON = the weapon in hand + 1, IK_SKIN = the colour of his face before. MM6 puts
 * the weapon's colours back by itself (menu, charging), so they are looked at every frame. (The
 * bytes are ones that Splash Woman leaves alone: MS_F, MS_G.) */
enum { IK_ON = 11 /* and the skin after it */, IK_SKIN, IK_GREY = 0x00, IK_BLACK = 0x0F };
/* (co-op: each has his own ink. It is an object's code that hits: the weapon in $0699 is still the leader's there) */
static uint8_t *ink_of(int seat) { return mm6_coop_bytes_of(seat, sram() + IK_ON); }
static void ink_hit(void)
{
    const int seat = mm6_coop_seat();
    uint8_t *m = ink_of(seat);
    if (!pl_alive()) return;
    if (!m[0]) m[1] = R(0x0377);
    m[0] = (uint8_t)(mm6_coop_read(seat, 0x0699) + 1);
}
static int shark_on(void);                               /* Wily 2 (its octopuses are on page 5): from page 26 the bytes are the shark's */
static void ink_off_1(void) { uint8_t *m = ink_of(mm6_coop_seat()); if (m[0]) { m[0] = 0; W(0x0377, m[1]); W(0x46, 1); } }
static void ink_off(void) { MM6_EACH_PLAYER ink_off_1(); }
static void ink_1(void)
{
    const int seat = mm6_coop_seat();
    uint8_t *m = ink_of(seat);
    if (!m[0]) return;
    if (!pl_alive() || mm6_coop_read(seat, 0x0699) + 1 != m[0]) { ink_off_1(); return; }
    if (R(0x0371) == IK_GREY && R(0x0372) == IK_BLACK && R(0x0373) == IK_BLACK && R(0x0377) == IK_BLACK) return;
    W(0x0371, IK_GREY); W(0x0372, IK_BLACK); W(0x0373, IK_BLACK); W(0x0377, IK_BLACK); W(0x46, 1);
}
static void ink(void)
{
    if (mm6_coop_ready()) for (int seat = 0; seat < 2; ++seat) if (!mm6_coop_live(seat)) ink_of(seat)[0] = 0;   /* he comes back clean */
    MM6_EACH_PLAYER ink_1();
}
/* Jewel Man's mini-boss room (and the special stage's): a shutter opens from below, a cell every 4 frames, when he stands before it
 * (not while the mini-boss lives) */
static void shutters(int k)
{
    uint8_t *t = &sram()[mm6x_is_spec9(k) ? 12 : 0];     /* (Jewel Man's only use of the stage's bytes; in the special stage others have the first ones) */
    const int p = R(O_XPAGE), y = R(O_Y);
    if (*t) { --*t; return; }
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == T_STONE) return;   /* (the mini-boss lives) */
    if (!pl_alive() || R(O_X) < 0xE0 || R(0x57) != p || R(0xF9) || y < 0xA0) return;
    for (int c = 0xD8; c >= 0xA8; c -= 16) {
        int i = mm6_crossover_switch_at(k, p * 256 + 0xF8, c, M9_SW_SHUT);
        if (i < 0) continue;
        if (c == 0xD8) SFX9(SE9_SHUTTER, 0x30);
        mm6_crossover_switch(k, i); *t = 3;
        return;
    }
}
static void bubble_lift(int k);
/* Wily 3's two shafts (objects 01051000 / 01051001, DOL 800D2E8C): no ladder, he floats. $48 up against gravity's $40, so 8 a
 * frame, up to $80; he cannot walk, only turn, and each shot pushes him $80 the other way until a wall stops him. (That the push
 * is the shot's: read from how it is used, flag 1 of the player's +$124, not traced to the place that sets it.)
 * Stage RAM: his two speeds, his x after the last frame, the shots there were, 1 = floating. */
enum { FA_ON = 0, FA_VX, FA_VXF, FA_VY, FA_VYF, FA_PAGE, FA_X, FA_XF, FA_SHOTS };
static int float_page(int s, int p) { return s == 10 && ((p >= 3 && p <= 6) || (p >= 15 && p <= 18)); }
static void float_area1(int s)
{
    uint8_t *m = sram();
    const int st = R(0x94);
    if (!pl_alive() || !float_page(s, R(O_XPAGE)) || R(O_TYPE) == 3 || st == 4) { m[FA_ON] = 0; return; }   /* (3: the beam; 4: a ladder) */
    if (R(0x58) || R(O_YPAGE)) return;                  /* a room change runs */
    int vx = (int16_t)(m[FA_VX] << 8 | m[FA_VXF]), vy = (int16_t)(m[FA_VY] << 8 | m[FA_VYF]);
    uint8_t shots = 0;
    for (int i = 1; i <= 7; ++i) if (R(O_TYPE + i)) shots |= (uint8_t)(1u << i);
    if (!m[FA_ON]) {
        m[FA_ON] = 1; m[FA_SHOTS] = shots; vx = 0;
        vy = (int16_t)(R(O_VX) << 8 | R(O_VXSUB));       /* (his y speed is there) */
        if (st <= 2) { vy = 0; W(O_Y, R(O_Y) - 1); }      /* off the floor */
    } else {
        const int32_t at = (int32_t)((uint32_t)m[FA_PAGE] << 16 | (uint32_t)m[FA_X] << 8 | m[FA_XF]);
        if (abs(en_get_x(0) - at) < 0x400) { W(O_XPAGE, m[FA_PAGE]); W(O_X, m[FA_X]); W(O_XSUB, m[FA_XF]); }   /* no walking */
    }
    if (shots & ~m[FA_SHOTS]) vx += R(O_FLAGS) & 0x40 ? -0x80 : 0x80;
    m[FA_SHOTS] = shots;
    const int32_t x0 = en_get_x(0);
    if (vx) { en_push_player(MM6X_WILY9_FIRST + 2, vx); if (en_get_x(0) == x0) vx = 0; }
    vy -= 8; if (vy < -0x80) vy = -0x80;
    W(O_VX, (uint8_t)(vy >> 8)); W(O_VXSUB, (uint8_t)vy);
    m[FA_VX] = (uint8_t)(vx >> 8); m[FA_VXF] = (uint8_t)vx; m[FA_VY] = (uint8_t)(vy >> 8); m[FA_VYF] = (uint8_t)vy;
    m[FA_PAGE] = R(O_XPAGE); m[FA_X] = R(O_X); m[FA_XF] = R(O_XSUB);
}
static void float_area(int s) { MM6_EACH_PLAYER (mm6_coop_bytes(sram(), FA_SHOTS + 1), float_area1(s), mm6_coop_bytes(sram(), FA_SHOTS + 1)); }   /* his speeds are his own */
static void shark_tick(int s);
static void fort_tick(int k);                            /* [MM10] mm6_blade10x.h */
static void e10_tick(int k, int st);                     /* [MM10] stage st (1 Pump .. 7 Solar), once a frame: E10_TICK in mm6_e10_*.h */
static void e7_tick(int k, int s);                       /* [MM7] mm6_e7.h */
static int up7(int s), up7_left(int s);
static int how7(int type);                               /* [MM7] mm6_e7.h (FAR7, HERE7) */
static int own_cam7(int s, int p);
static void twin_draw(int s);
static void wily_draw(int s);
/* Wily 3's two, in the floor: one opens under him, a cell every 4 frames, and is closed again when he is in the room below.
 * Once he falls the rest opens at once: a closed cell at the top of the room below would crush him */
static void shutters_down(int k)
{
    if (!pl_alive() || R(0xF3) & 3 || R(O_YPAGE) || R(0x58) || R(0xF9)) return;
    const int p = R(O_XPAGE), x = R(O_X), y = R(O_Y);
    for (int d = 26; d < 28; ++d) {
        const int open = p == d && y >= 0xC0 && x >= 0x58 && x <= 0xA8, shut = p == d + 1 && y >= 0x30 && y < 0xE0, all = open && y > 0xD8;   /* ($E0 on: still scrolling) */
        for (int c = 0; (open || shut) && c < 4; ++c) {
            const int at = d * 256 + 0x68 + 16 * c;
            int n = 0;
            for (int q = 0; q < 3; ++q) {
                int on = 0, i = mm6_crossover_cell_at(k, at + (q ? 256 : 0), q ? 16 * q - 8 : 0xE8, M9_SW_SHUT, &on);
                if (i < 0 || on == open) continue;
                if (open) mm6_crossover_switch(k, i); else mm6_crossover_unswitch(k, i);
                ++n;
            }
            if (!n || all) continue;
            if (!c) SFX9(SE9_SHUTTER, 0x30);
            return;
        }
    }
}
/* Wily 2's corridor to the shark: its shutters open from below as he comes to them (from the right) and close behind him, a cell every 4 frames */
static void shutters_left(int k)
{
    if (!pl_alive() || R(0xF3) & 3 || R(O_YPAGE)) return;
    const int x = px(en_get_x(0));
    for (int d = 0; d < 2; ++d) {
        const int edge = (27 - d) * 256, open = x >= edge && x < edge + 0x24, shut = x < edge - 0x18 && x > edge - 0x100;
        for (int c = 0; (open || shut) && c < 4; ++c) {
            const int y = (open ? 0xB8 - 16 * c : 0x88 + 16 * c);
            int on[2] = {0, 0}, i[2] = {mm6_crossover_cell_at(k, edge + 8, y, M9_SW_SHUT, &on[0]), mm6_crossover_cell_at(k, edge - 8, y, M9_SW_SHUT, &on[1])}, n = 0;
            for (int q = 0; q < 2; ++q) {
                if (i[q] < 0 || on[q] == open) continue;
                if (open) mm6_crossover_switch(k, i[q]); else mm6_crossover_unswitch(k, i[q]);
                ++n;
            }
            if (!n) continue;
            if (!c) SFX9(SE9_SHUTTER, 0x30);
            return;
        }
    }
}
static int has_kind(int s, int type)
{
    for (int i = 0; i < s_st[s].def.nkinds; ++i) if (s_kind[s_st[s].kind[i] - MM6_EN9X_KBASE].type == type) return 1;
    return 0;
}
/* once a frame in an MM9 stage */
/* MM9's and MM10's water ($800B4B24 / $80072540: gravity $40 x 35 / 100 = $16 a frame while any of him is in it, $800B9458 / $80078568).
 * MM6 ($064B, the cell at his head: 38:86D7) has $18, and $40 as soon as his head is out, so he came 15 px short of the way out of the pool in
 * Endless Attack's segment 18. $16 as $18 $18 $18 $10: a fraction of 0 is standing (38:8441), its low digit 4 or C says when A may cut the jump
 * short (38:845F). */
static void water_1(int k)
{
    const int v = (int16_t)(R(O_VX) << 8 | R(O_VXSUB)), y = R(O_Y) + HEAD - 1;   /* (his y speed is there) */
    if (!pl_alive() || R(0x94) != 7 || R(0x58) || R(O_YPAGE) || v >= 0x6C0 || !R(O_VXSUB)) return;
    const int in = R(0x64B) == 8;
    if (!in && (y >= 240 || en_tile(k, R(O_XPAGE) << 8 | R(O_X), y) != 8)) return;
    const int to = v - (in ? 0 : 0x28) - (R(0xF3) & 3 ? 0 : 8);
    W(O_VX, (uint8_t)(to >> 8)); W(O_VXSUB, (uint8_t)to);
}
static void water_gravity(int k) { MM6_EACH_PLAYER water_1(k); }
/* A ladder that hangs from a ceiling (Endless Attack's segments 13, 25 and 33 of MM9's; MM10's Wily 4 and 5): MM9 tries his whole body against the
 * walls after each step up ($800ADB54) and he stops with his head at it; MM6 only looks for the ladder's end, put him into the ceiling and
 * crushed him (found 2026-12-26) */
static void ladder_top_1(int k)
{
    const int x = R(O_XPAGE) << 8 | R(O_X), y = R(O_Y), top = y - HEAD, at = en_tile(k, x, y);   /* (3, 4: a ladder's top, a ladder) */
    if (!pl_alive() || R(0x94) != 4 || R(0x58) || R(O_YPAGE) || top < 0 || en_tile(k, x, top) != 1 || (at != 3 && at != 4)) return;
    W(O_Y, (uint8_t)((top | 15) + 1 + HEAD)); W(O_YSUB, 0);
}
static void ladder_top(int k) { MM6_EACH_PLAYER ladder_top_1(k); }
/* Two places need the reach MM9 gives him ($160 a frame in the air, $800B50B4, against MM6's $14C; a fall from a ladder that starts at rest,
 * against $CC): Endless Attack's segment 13 (ladders over spikes: he came 2 px short) and Wily 2's page 8 (the spikes before the shaft: 2 px;
 * found 2026-12-26). Only there: everywhere else his own speed is enough. (Segment 20's pits need Rush in MM9 too) */
static void reach_1(int k, int e)
{
    if (!pl_alive() || R(0x94) != 7 || mm6_controls_hurt() || R(0x58) || R(O_YPAGE)) return;
    const int pad = mm6_coop_held() & 3, t = en_tile(k, R(O_XPAGE) << 8 | R(O_X), R(O_Y));   /* (1 right, 2 left) */
    const int more = e >= 0 ? 0x14 : 0x40;               /* (the shaft: the wall over it holds him at x 88, and with $160 he is still .4 px short) */
    if (pad == 1 || pad == 2) en_push_player(k, pad == 1 ? more : -more);
    if (e == 13 && R(O_VX) == 1 && R(O_VXSUB) == 0x0C && (t == 3 || t == 4)) { W(O_VX, 0); W(O_VXSUB, 0x48); }   /* his first frame off it (not $4C: $10C would come again) */
}
static void reach(int k, int s)
{
    const int e = s - SPECIAL - 1;
    if (e == 13 || (s == 9 && R(0x57) == 8)) MM6_EACH_PLAYER reach_1(k, e);
}
/* A pit in the left half of a page that leads down, with the picture still on its way there (Endless Attack's segment 1): MM6 goes to the page
 * after the camera's (3E:D5AA, D7B2), so he came out in the page he had left, half a picture off. The camera runs on to the page's edge at MM6's
 * most, 8 px a frame, as soon as he is in the pit, and he waits at the bottom for it. The px to scroll now, or 0 (38:8C09, mm6_jetski5.c). */
static int e7_cam(int s);                                /* [MM7] mm6_e7.h */
int mm6_en9x_pit_cam(void)
{
    const int k = mm6_crossover_current(), s = k < 0 ? -1 : mm6x_x9_stage(k), p = R(O_XPAGE), c7 = e7_cam(s);
    if (c7 > 0 || c7 < -1) return c7;                        /* ([MM7] -2 to -9: 1 to 8 px to the left) */
    if (s < 0 || !R(0x56) || R(0x57) + 1 != p || R(0x94) != 7 || R(0x58) || R(O_YPAGE) || R(O_Y) < 144 || R(O_VX) & 0x80 || !pl_alive() || !mm6x9_down(s, p) || own_cam7(s, p)) return 0;
    const int x = p << 8 | R(O_X);
    for (int y = R(O_Y) + HEAD; y < 240; y += 8) if (en_solid(en_tile(k, x - 7, y)) || en_solid(en_tile(k, x + 7, y))) return 0;
    if (R(O_Y) > 0xDC) W(O_Y, 0xDC);                        /* (the way out is at $E3) */
    const int left = 256 - R(0x56);
    return left < 8 ? left : 8;
}

/* Wily 2's page 20: its way on goes left over the ceiling into page 19, so both scroll as one room, but the ladder down to page 18 is on the
 * floor below, at x 40. The picture followed him to it, up to 30 px into page 19, and stayed that far off in the rooms after it. Under the
 * ceiling (rows 5-14) it stays where the ladders let him in, at the page's edge (38:8C09, mm6_jetski5.c; found 2026-12-26). */
int mm6_en9x_cam_held(void)
{
    const int k = mm6_crossover_current(), s = k < 0 ? -1 : mm6x_x9_stage(k);
    if (e7_cam(s) == -1) return 1;
    return s == 9 && R(O_XPAGE) == 20 && R(0x57) == 20 && !R(0x56) && !R(O_YPAGE) && R(O_Y) >= 72;
}

/* A placed item of mark 2 has weight in MM9 and MM10: it stands on its floor (item_floor), and when that goes (Sheep Man's blocks) it falls,
 * + $40 a frame up to $700, to the next one (F9 report bd2b51: a W-tank stayed in the air). */
static void items_fall(int k, int s)
{
    if (!s_st[s].ok || R(0x58) || !en_player_placed()) return;
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) {
        const int t = R(O_TYPE + i), x = px(en_get_x(i));
        if ((t != 0x1D && (t < 0x37 || t > 0x4A)) || R(0x3FC + i) >= 0x80 || R(O_YPAGE + i)) continue;
        int j = 0;
        while (j < s_st[s].def.nobj && !(s_st[s].obj[j].type >= T_ITEM && s_st[s].obj[j].type < T_ITEM + 16 && mm6_en9x_item(s_st[s].obj[j].type) == t &&
                                         s_st[s].obj[j].screen == x >> 8 && s_st[s].obj[j].x == (x & 255))) ++j;
        if (j == s_st[s].def.nobj || s_st[s].par2[j] != 2) continue;
        const int n = s_st[s].obj[j].type - T_ITEM, h = n == 0 || n == 2 ? 4 : n == 3 ? 6 : 8, y = px(en_get_y(i));
        int v = R(O_VY + i) << 8 | R(O_VYSUB + i);
        if (y < s_st[s].obj[j].y - 1) continue;          /* (not there yet) */
        if (y + h >= 240) { W(O_TYPE + i, 0); continue; }
        const int f = en_tile(k, x, y + h);
        if (f && f != 4 && f != 8) {                     /* (4 a ladder, 8 water) */
            if (v) { W(O_Y + i, ((y + h) & ~15) - h); W(O_YSUB + i, 0); W(O_VY + i, 0); W(O_VYSUB + i, 0); }
            continue;
        }
        v = v + 0x40 > 0x700 ? 0x700 : v + 0x40;
        const int32_t ny = en_get_y(i) + v;
        W(O_Y + i, px(ny)); W(O_YSUB + i, ny); W(O_VY + i, v >> 8); W(O_VYSUB + i, v);
    }
}
void mm6_en9x_tick(int k)
{
    const int s = mm6x_x9_stage(k);
    if (mm6_wget_game() || mm6_post_open()) return;      /* no stage on these screens, but $57 can be a page with a gimmick: Nitro Man's traffic drove through his weapon-get screen (F9 report 166736) */
    /* nor on the select screen after it, where the stage is still the chosen one (F9 report 2165e5), nor in the pause menu: the
     * cars drove on over both, and each left its boxes there until no object was free, for Rush or for the next car's */
    if ((R(O_TYPE + 22) != 0x80 && R(O_TYPE) != 3 && R(O_TYPE) != 4) || mm6_crossover_menu()) return;   /* (as mm6x9_frame) */
    if (s >= 0) { water_gravity(k); ladder_top(k); }
    if (s >= 0 && s < MM6X_X9_MM10) reach(k, s);
    if (s == 4 || s == SPECIAL) shutters(k);
    for (int i = FIRST_SLOT; (s == 0 || s == 8 || s == SPECIAL) && i <= LAST_SLOT; ++i)  /* the dragon's room: MM9's gate does not react while it lives */
        if (en_slot_kind(i) == T_DRAGON) MM6_EACH_PLAYER if (R(O_XPAGE) == R(0x57) && R(O_X) > 0xE8) W(O_X, 0xE8);
    if (s == 3 && !en_room_scroll()) MM6_EACH_PLAYER if (pl_alive() && !R(0xAD) && R(0x94) > 2 && R(0x94) != 4 && !R(O_YPAGE)) {
        /* Tornado Man's wind (zone map 802775F8, handlers 800A0C4C / 800A0DA0 / 800A0E8C): $80 to the left in the upper rooms and to
         * the right in the lower ones, and only while Mega Man is in the air (his states on the ground leave it out) */
        int p = R(O_XPAGE);
        if (p >= 16 && p <= 25) en_push_player(k, p <= 20 ? -0x80 : 0x80);
    }
    if (s == 5 && s_st[s].ok) { bubble_lift(k); ink(); }
    if (s > SPECIAL && s < MM6X_X9_MM10 && s_st[s].ok && has_kind(s, T_OCTOPUS)) ink();   /* Endless */
    if (s == 9) shutters_left(k);
    if (s == 9 && s_st[s].ok) { if (!shark_on()) ink(); shark_tick(s); }
    if (s == 10) { float_area(s); shutters_down(k); if (s_st[s].ok) twin_draw(s); }
    if (s == 11 && s_st[s].ok) wily_draw(s);
    if (s >= MM6X_X9_MM10 && s < MM6X_X9_MM7) { fort_tick(k); e10_tick(k, s - MM6X_X9_MM10); }
    if (s >= 0 && s < MM6X_X9_MM7 && !mm6_coop_leading()) items_fall(k, s);
    if (s >= MM6X_X9_MM7) e7_tick(k, s);
    if (!warps(s) || !s_st[s].ok) return;
    uint8_t *m = sram();
    if (!m[WR_TIME] || mm6_coop_leading()) return;
    if (!pl_alive()) { m[WR_TIME] = 0; return; }
    /* the place by the time left, not from where he is: the frame's own move (a jump held through the hole: 5 px a frame) took him
     * out of the picture at Wily 1's upper hole (found 2026-12-26) */
    const Mm2Obj *b = &s_st[s].obj[m[WR_TO]];
    const int left = --m[WR_TIME], vy = left ? 0 : -0x6FF;
    int32_t x = (b->screen * 256 + b->x) * 256 - (int16_t)(m[WR_XS] << 8 | m[WR_XF]) * left;
    int32_t y = (b->y - 16 - HEAD) * 256 - (int16_t)(m[WR_YS] << 8 | m[WR_YF]) * left;
    if (!left) for (int i = WR_TO; i <= WR_YF; ++i) m[i] = 0;    /* (Wily 1's boss finds its own bytes clear) */
    W(O_XPAGE, (uint8_t)(x >> 16)); W(O_X, (uint8_t)(x >> 8)); W(O_XSUB, (uint8_t)x);
    W(O_YPAGE, (uint8_t)(y >> 16)); W(O_Y, (uint8_t)(y >> 8)); W(O_YSUB, (uint8_t)y);
    /* his y speed is $05C8.$05B1; a rise whose fraction is not $xC is not cut short when A is not held (38:8456), and a fraction of 0
     * is standing to MM6 (38:8441): from $F9.00 he landed in the air four frames on and rose 48 px, not 98; its own springs have .01 */
    W(O_VX, (uint8_t)(vy >> 8)); W(O_VXSUB, (uint8_t)vy);
    held_input(!m[WR_TIME]);
}
/* Swings (Jewel Man): a platform (78 x 14) on a pendulum of 78 px from a hub under the ceiling; weight to one side
 * pushes it off at $120, it is pulled back by 8 a frame, loses 1/256 a frame and stays within $1C0; with Mega Man
 * walking on it, $10 or 2 more each frame he moves. Near rest (|speed| < $20, last turn within $800, now within $100 of
 * straight down) it stops. MM9 makes it of 5 objects; here it is one, and mm6_en9x_draw adds the four rings of its rope.
 * aux = its placement, vx = speed, vy = the angle from straight down, hp = 128 + (swing - Mega Man) / 2 when last looked at,
 * timer: the bits below. Frames: the platform in SW_TURNS orders (it is 10 sprites wide and a line holds 8, so another two
 * are left out each frame), then a ring. */
enum { SW_L = 78, SW_TURNS = 3, SW_MOVED = 1, SW_RIDE = 2, SW_PULL = 4, SW_DIR = 8, SW_HASDIR = 16, SW_SMALL = 32 };
/* 256 sin(a), a = 0-$FFFF a turn */
static int sin256(int a)
{
    static const uint16_t q[17] = {0, 25, 50, 74, 98, 121, 142, 162, 181, 198, 213, 226, 237, 245, 251, 255, 256};
    a &= 0xFFFF;
    int neg = a >= 0x8000; a &= 0x7FFF;
    if (a > 0x4000) a = 0x8000 - a;
    int i = a >> 10, v = q[i] + (i < 16 ? (q[i + 1] - q[i]) * (a & 0x3FF) / 0x400 : 0);
    return neg ? -v : v;
}
/* Hornet Man's mini-boss (class $80262090): a flower that grows on one of the eight platforms around a clock hand of six
 * balls (23 px apart, a turn in 512 frames), throws its four petals at Mega Man, 32 frames apart, and withers; a hit
 * makes it wither sooner. 15 hp. Beaten: the balls burst one by one, and after 74 frames the hatch to the page below opens.
 * Frames: 0-2 it grows, 39-41 / 27-38 / 15-26 / 3-14 / 42-44 it turns with 4 .. 0 petals, 45-46 it withers, 48-51 the
 * petal (up, up left, left, down left), 52 a ball, 53 the petal down. Its vx is the platform, vy the petals left. */
enum { PI_INIT, PI_HIDE, PI_GROW, PI_TURN, PI_THROW, PI_WAIT, PI_WITHER, PI_DEAD, PI_PETAL, PI_FLY, PI_BOOM, PI_BALL };
enum { PR_LO, PR_HI, PR_STATE };                        /* stage RAM: the clock hand's frames; 1 the fight is on, 2 won */
enum { PIF_PETAL = 48, PIF_BALL = 52, PI_HUBY = 144 };
static const int8_t k_spot[8][2] = {{0, -80}, {64, -48}, {96, 0}, {64, 48}, {0, 64}, {-64, 48}, {-96, 0}, {-64, -48}};
static int hand(void) { const uint8_t *m = sram(); return ((m[PR_HI] << 8 | m[PR_LO]) >> 1) & 0xF8; }   /* 256 = a turn, 0 = right */
static void piero_spot(Obj *o, int cam)
{
    int x, y, a = (hand() + 0x30) & 255; en_player_pos(&x, &y);
    uint32_t r = R(0xF3) * 0x10001u + (uint32_t)x * 0x101u + (uint32_t)y;
    for (int i = 0; i < 64; ++i) {
        r = r * 0x343FDu + 0x269EC3u;
        int n = r >> 16 & 7, f = y + HEAD - (146 + k_spot[n][1]);
        if (n == o->vx || (f >= -28 && f <= 8)) continue;   /* not twice, not at his height, */
        if (a < n * 32 && a + 0x40 > n * 32) continue;      /* not where the hand comes by */
        o->vx = n;
        break;
    }
    if (o->vx < 0) o->vx = 0;
    o->x = (cam + 128 + k_spot[o->vx][0]) * 256; o->y = (133 + k_spot[o->vx][1]) * 256;
}
static void ai_piero(Obj *o)
{
    uint8_t *m = sram();
    const int page = px(o->x) >> 8, cam = page << 8;
    int x, y; en_player_pos(&x, &y);
    if (o->phase == PI_BOOM) { W(O_INBOX + o->slot, 0); SFX9(SE9_EXPLOSION, 0x27); o->fate = 5; return; }
    if (o->phase >= PI_BALL) {
        int i = o->phase - PI_BALL, a = hand() << 8;
        W(O_INBOX + o->slot, 0);
        o->hidden = 0; o->right = 0; o->cls = 0xD3; o->hitbox = (uint8_t)en_hitbox(12, 12);
        en_hold(o, PIF_BALL);
        if (m[PR_STATE] == 2) { o->cls = 0; if (++o->timer > 21 + 8 * i) { SFX9(SE9_EXPLOSION, 0x27); o->fate = 5; } return; }
        o->x = (cam + 128) * 256 + sin256(a + 0x4000) * 23 * i; o->y = PI_HUBY * 256 + sin256(a) * 23 * i;
        return;
    }
    if (o->phase == PI_PETAL || o->phase == PI_FLY) {
        if (o->phase == PI_PETAL) {
            /* thrown at him at $300; one of eight pictures by the way it flies (0 right, 2 down, 4 left, 6 up) */
            static const uint8_t pic[8] = {2, 3, 5, 3, 2, 1, 0, 1}, flip[8] = {1, 1, 0, 0, 0, 0, 0, 1};
            int dx = x - px(o->x), dy = y - px(o->y), d = (int)isqrt((uint32_t)(dx * dx + dy * dy));
            if (!d) d = 1;
            o->vx = dx * 0x300 / d; o->vy = dy * 0x300 / d; o->phase = PI_FLY;
            int ax = abs(dx), ay = abs(dy), e = ay * 2 < ax ? (dx > 0 ? 0 : 4) : ax * 2 < ay ? (dy > 0 ? 2 : 6) : dy > 0 ? (dx > 0 ? 1 : 3) : dx > 0 ? 7 : 5;
            o->aux = pic[e] | flip[e] << 4;
        }
        o->x += o->vx; o->y += o->vy;
        /* shots fly through it (record $80262148: no class, its mask turns every weapon away) */
        W(O_INBOX + o->slot, 0); box(o, 0xD, 3, 8, 8); o->hidden = 0; o->right = o->aux >> 4;
        en_hold(o, PIF_PETAL + (o->aux & 15));
        if (px(o->x) < cam || px(o->x) > cam + 255 || px(o->y) < 8 || px(o->y) > 240) o->fate = 2;
        return;
    }
    if (o->phase == PI_INIT) {
        W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = 1;
        if (mm6_crossover_switch_at(o->stage, cam + 40, 13 * 16 + 8, M9_SW_HATCH) < 0) { o->fate = 2; return; }   /* (beaten before) */
        if (R(0x57) != page || R(0xF9)) return;
        m[PR_LO] = 0x10; m[PR_HI] = 0; m[PR_STATE] = 1;
        for (int i = 0; i < 6; ++i) child(o, cam + 128 + 23 * i, PI_HUBY, 0, PI_BALL + i);
        o->phase = PI_HIDE; o->timer = 30; o->vx = -1; o->vy = 4; o->aux = 0;
    }
    if (o->phase == PI_DEAD) {
        W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = 1;
        if (--o->timer) return;
        child(o, cam + 40, 228, 0, PI_BOOM);
        mm6_crossover_switch_group(o->stage, M9_SW_HATCH);
        o->fate = 2;
        en_screw(px(o->x), px(o->y));
        return;
    }
    if (!++m[PR_LO]) ++m[PR_HI];
    if (o->phase == PI_HIDE || o->phase == PI_WITHER || o->phase == PI_GROW) {
        W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = o->phase == PI_HIDE;
        if (o->phase == PI_WITHER) en_hold(o, o->timer > 5 ? 45 : 46);
        if (o->phase == PI_GROW) en_hold(o, o->timer > 12 ? 0 : o->timer > 6 ? 1 : 2);
        if (--o->timer) return;
        if (o->phase == PI_HIDE) { piero_spot(o, cam); o->phase = PI_GROW; o->timer = 16; o->right = x > px(o->x); o->vy = 4; }
        else if (o->phase == PI_GROW) { o->phase = PI_TURN; o->timer = 30; o->aux = 0; }
        else { o->phase = PI_HIDE; o->timer = 140; }
        return;
    }
    static const uint8_t turn[5][2] = {{42, 3}, {3, 12}, {15, 12}, {27, 12}, {39, 3}};   /* by the petals left: first frame, frames */
    o->hidden = 0; box(o, 1, 4, 10, 20);
    int hit = en_take_hits(o);
    if (hit == 2) {
        o->fate = 0; o->hp = 1; o->phase = PI_DEAD; o->timer = 74; o->hidden = 1; o->cls = 0; m[PR_STATE] = 2;
        child(o, px(o->x), px(o->y), 0, PI_BOOM);
        return;
    }
    if (hit == 1 && o->phase != PI_WAIT) { o->phase = PI_WAIT; o->timer = 30; }
    switch (o->phase) {
    case PI_TURN:
        if (!--o->timer) { o->phase = PI_THROW; o->timer = 1; o->right = x > px(o->x); }
        break;
    case PI_THROW:
        if (--o->timer) break;
        if (!o->vy) { o->phase = PI_WAIT; o->timer = 30; break; }
        child(o, px(o->x), px(o->y) - 3, 0, PI_PETAL);
        o->timer = --o->vy ? 32 : 16;
        break;
    default:
        if (!--o->timer) { o->phase = PI_WITHER; o->timer = 10; }
    }
    o->aux = (o->aux + 1) % 72;
    en_hold(o, turn[o->vy][0] + o->aux / 6 % turn[o->vy][1]);
}

/* its frames, from layouts 0 (ring) and 1 (platform); 0 = no room */
static int make_swing(int s, int t, uint16_t ids[MAXID], int *nid)
{
    if (s_nk == MAXK || s_nf + 3 + SW_TURNS > MAXF) return 0;
    const unsigned f0 = s_nf;
    if (!make_frame(k_type[t].set, 1, 0, k_type[t].row, ids, nid)) return 0;
    const Mm2Frame plat = s_frame[f0];
    Mm2Kind *kd = &s_kind[s_nk];
    memset(kd, 0, sizeof *kd);
    kd->type = k_type[t].type; kd->game = 9; kd->name = k_type[t].name; kd->hp = k_type[t].hp; kd->buster = 1;
    kd->hit_w = k_type[t].w; kd->hit_h = k_type[t].h;
    /* the source frame stays out of the kind: build() moves the tile numbers of its frames only */
    kd->frame = (uint16_t)(MM6_EN9X_FBASE + s_nf); kd->frames = SW_TURNS + 1; kd->anim = (uint16_t)(MM6_EN9X_ABASE + s_na); kd->nanims = 1;
    for (int n = 0; n < SW_TURNS; ++n) {
        Mm2Frame *fr = &s_frame[s_nf++];
        fr->spr = MM6_EN9X_SBASE + s_ns; fr->n = 0; fr->dur = 8;
        if (s_ns + plat.n > MAXS) return 0;
        for (int c = 0; c < 10; ++c)                     /* (column by column, from a third way on each time) */
            for (unsigned q = 0; q < plat.n; ++q) {
                const Mm2Spr *p = &s_spr[plat.spr - MM6_EN9X_SBASE + q];
                if ((p->x + 40) / 8 != (c + n * 4) % 10) continue;
                s_spr[s_ns] = *p; s_spr[s_ns].y = (int8_t)(p->y - 8); ++s_ns; ++fr->n;
            }
    }
    if (!make_frame(k_type[t].set, 0, 0, k_type[t].row, ids, nid)) return 0;
    Mm2Anim *a = &s_anim[s_na++];
    a->id = 0; a->first = 0; a->n = kd->frames;
    s_kt[s_nk] = (uint16_t)t;
    s_st[s].kind[s_st[s].def.nkinds++] = (uint16_t)(MM6_EN9X_KBASE + s_nk++);
    return 1;
}
/* the hub under the ceiling above a swing's place */
static void swing_hub(int stage, const Mm2Obj *b, int *hx, int *hy)
{
    int x = b->screen * 256 + b->x, y = b->y - 6;
    while (y > 16 && !en_solid(en_tile(stage, x, y))) --y;
    *hx = x; *hy = y + 13;                               /* MM9: 12 px under the ceiling */
}
/* the sprite pass: the rings, 0, 21, 42 and 63 px from the hub */
static void draw_swings(int k, int s)
{
    for (int slot = 8; slot < 22; ++slot) {
        if (en_slot_kind(slot) != T_SWING || R(O_PHASE + slot) != 2) continue;
        const Mm2Frame *fr = NULL;
        for (int i = 0; i < s_st[s].def.nkinds && !fr; ++i) {
            const Mm2Kind *kd = &s_kind[s_st[s].kind[i] - MM6_EN9X_KBASE];
            if (kd->type == T_SWING) fr = &s_frame[kd->frame - MM6_EN9X_FBASE + SW_TURNS];
        }
        int a = (int16_t)(R(O_VY + slot) << 8 | R(O_VYSUB + slot)), hx, hy, cam = R(0x57) << 8 | R(0x56);
        if (!fr || R(O_AUX + slot) >= s_st[s].def.nobj) continue;
        swing_hub(k, &s_st[s].obj[R(O_AUX + slot)], &hx, &hy);
        for (int d = 0; d < 84; d += 21)
            for (unsigned q = 0; q < fr->n; ++q) {
                const Mm2Spr *p = &s_spr[fr->spr - MM6_EN9X_SBASE + q];
                int x = hx - sin256(a) * d / 256 + p->x - cam, y = hy + sin256(a + 0x4000) * d / 256 + p->y, o = R(0x8C);
                if (x < 0 || x > 255 || y < 0 || y >= 240) continue;
                if (o >= 0xFC) return;
                W(0x0200 + o, (uint8_t)y); W(0x0201 + o, p->chr); W(0x0202 + o, p->attr); W(0x0203 + o, (uint8_t)x);
                W(0x8C, o + 4);
            }
    }
}
static void ai_swing(Obj *o)
{
    if (!o->phase) {
        int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = i; o->phase = 1; o->vx = o->vy = 0; o->timer = 0; o->hp = 128;
    }
    const Mm2Obj *b = place_of(o, o->aux);
    int hx, hy, ride = en_rider(o), walked = 0, f = o->timer, v = o->vx, a = o->vy;
    int32_t x0 = o->x, y0 = o->y;
    swing_hub(o->stage, b, &hx, &hy);
    W(O_INBOX + o->slot, 0);
    int pull = a > 0 ? -8 : 8;
    if (ride) {
        int rel = px(o->x - en_get_x(0)) / 2 + 128;
        if (!(f & SW_RIDE)) {
            if (!v && !a) { mm6_music9_sfx(SE9_SWING); f = (f & ~SW_DIR) | SW_MOVED | SW_HASDIR; if (rel < 128) v = 0x120; else { v = -0x120; f |= SW_DIR; } }
            o->hp = rel;
        }
        f |= SW_RIDE | SW_PULL;
        if (rel != o->hp) {
            int right = rel < o->hp;
            f |= SW_MOVED; walked = 1;
            if (!v) { if (!a) { v = right ? -0x120 : 0x120; f = (f & ~SW_DIR) | SW_HASDIR | (right ? SW_DIR : 0); } }
            else if (right) v -= a > 0 ? 0x10 : 2;
            else v += a > 0 ? 2 : 0x10;
            o->hp = rel;
        }
    } else f &= ~SW_RIDE;
    if (f & SW_MOVED) v = (v + (f & SW_PULL ? pull : 0)) * 255 / 256;
    if (v < -0x1C0) v = -0x1C0;
    if (v > 0x1C0) v = 0x1C0;
    /* a turn: where it was, and the way it goes now */
    int dir = v > 0 ? 0 : SW_DIR;
    if ((f & SW_HASDIR) && v && dir != (f & SW_DIR)) f = (f & ~(SW_DIR | SW_SMALL)) | dir | (abs(a) <= 0x800 ? SW_SMALL : 0);
    if ((f & SW_SMALL) && abs(v) < 0x20 && !walked && abs(a) <= 0x100) { v = a = 0; f &= SW_RIDE; }
    a += v;
    o->vx = v; o->vy = a; o->timer = f;
    o->x = hx * 256 - sin256(a) * SW_L; o->y = hy * 256 + sin256(a + 0x4000) * SW_L + 8 * 256;   /* (+ 8: the box's centre) */
    solid_box(o, CLS_ONEWAY, 120, 40); o->hidden = 0;     /* (its real box: mm6_en9x_platform) */
    en_hold(o, R(0xF3) % SW_TURNS);
    if (f & SW_MOVED || o->phase == 2) en_carry(o, ride, x0, y0);
    o->phase = 2;
}

/* Wall blocks (Splash Woman; ids $010507vd): every 512 frames one comes half out of the wall (its place), shakes for 32
 * frames and slides d x 16 px across the room at v x $80. First after 16 frames times the record's parameter.
 * aux = its placement, vx = frames to the next time, vy = the shake's speed / the way gone (px), timer = shaking. */
enum { MV_INIT, MV_WAIT, MV_SHAKE, MV_SLIDE };
static void ai_move(Obj *o)
{
    if (o->phase == MV_INIT) {
        int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = i; o->phase = MV_WAIT; o->vx = 16 * param2(o, i);
    }
    const Mm2Obj *b = place_of(o, o->aux);
    int right = b->x < 128, v = (param(o, o->aux) >> 4) * 0x80, d = (param(o, o->aux) & 15) * 16, ride = en_rider(o);
    int32_t home = (b->screen * 256 + (b->x & 0xF0) + (right ? 0 : 16)) * 256, x0 = o->x, y0 = o->y;
    W(O_INBOX + o->slot, 0);
    if (o->vx > 0) --o->vx;
    if (o->phase == MV_WAIT) {
        o->x = home; o->y = b->y * 256; o->hidden = 1; o->cls = 0;
        if (o->vx > 0) return;
        o->vx = 0x200; o->phase = MV_SHAKE; o->timer = 32; o->vy = 0x80;
        return;
    }
    o->hidden = 0; solid_box(o, 0x50, 32, 16);
    if (o->phase == MV_SHAKE) {
        o->y += o->vy;
        if (o->y <= (b->y - 1) * 256 || o->y >= (b->y + 1) * 256) o->vy = -o->vy;
        en_hold(o, right ? 7 : 6);
        if (!--o->timer) o->phase = MV_SLIDE;
    } else {
        o->x += right ? v : -v;
        int way = abs(px(o->x - home)), n = d ? (way - 32) / (d / 6 ? d / 6 : 1) : 0;
        if (way >= d) { o->phase = MV_WAIT; o->hidden = 1; o->cls = 0; return; }
        en_hold(o, way < 32 ? (right ? 7 : 6) : n > 5 ? 5 : n);
    }
    en_carry(o, ride, x0, y0);
}

/* Rope platforms (Tornado Man; ids $04050B80-83): 64 px to either side of their place and back in 256 frames, all of
 * them by one clock. 0 / 1 start at the right / left end, 2 / 3 in the middle going right / left. aux = its placement.
 * Who stands on one goes round the rope, once in 64 frames ($800AF550, $800D0580): vx = the angle, $400 a frame. MM6's Mega Man
 * stays standing on the top for everything that touches him; a second object (phase RO_TURN, timer = the angle's high byte,
 * aux = 1 as long as the platform writes it) shows MM9's pictures of him in his place, below the rope in the lower half.
 * A jump there lets go: he drops from below the platform. */
enum { RO_TURN = 0x80 };
static int turner(const Obj *o)
{
    for (int s = 8; s <= 0x15; ++s) if (en_slot_kind(s) == T_ROLL && R(O_PHASE + s) == RO_TURN) return s;
    return child(o, px(en_get_x(0)), px(o->y), 0, RO_TURN);
}
static int turn_picture(int angle)                       /* its high byte; -1: upright, his own */
{
    const int a = angle << 8;
    return a < 0x1600 ? 0 : a < 0x4000 ? 1 : a < 0x6A00 ? 2 : a < 0x9600 ? 3 : a < 0xC000 ? 4 : a < 0xEA00 ? -1 : 0;
}
enum { TURN_ABOVE = 11, TURN_BELOW = 29 };               /* his feet's line from his middle; below the rope 9 px under the platform's middle */
static void ai_turner(Obj *o)
{
    const int i = turn_picture(o->timer);
    if (!o->aux || !pl_alive()) { o->fate = 2; return; }
    o->aux = 0; o->cls = 0; W(O_INBOX + o->slot, 0);
    o->hidden = i < 0;                                       /* upright again: his own picture */
    o->right = (R(O_FLAGS) & 0x40) != 0;
    o->x = en_get_x(0);
    o->y = en_get_y(0) + (i >= 2 ? TURN_BELOW : TURN_ABOVE) * 256;
    if (i >= 0) { o->vy = i; en_hold(o, o->kd->frames - TURNS + i); }   /* (vy: for mm6_en9x_turning) */
}
/* How he goes round the rope now, for mm6_turn.c: the picture (0-4, -1 none), and where: the object's slot if it is to be seen; with two
 * players there is none (one object cannot be both), *y px below the middle of the one in RAM, and behind all sprites. */
int mm6_en9x_turning(int *slot, int *y)
{
    const int k = mm6_crossover_current();
    *slot = *y = 0;
    if (mm6x_x9_stage(k) != 3 || !mm6_en9x_ready(k)) return -1;
    for (int s = 8; s <= 0x15; ++s) {
        if (en_slot_kind(s) != T_ROLL) continue;
        if (mm6_coop_enabled()) {
            if (R(O_PHASE + s) != 2 || !(R(O_VX + s) | R(O_VXSUB + s)) || !mm6_coop_rides(mm6_coop_seat(), s)) continue;
            const int i = turn_picture(R(O_VX + s));
            *y = i >= 2 ? TURN_BELOW : TURN_ABOVE;
            return i;
        }
        if (R(O_PHASE + s) != RO_TURN || R(O_AUX + s) > 1 || R(O_FLAGS + s) & 1 || R(O_VYSUB + s) >= TURNS) continue;
        *slot = s;
        return R(O_VYSUB + s);
    }
    return -1;
}
/* Going round he can only jump: MM9 has a state of its own for it (12, $800AF4D0; the way out $800AC9D0), in which he neither walks nor shoots (the
 * weapons run in the states 0-3, $800ABBE8). F9 report 075921. A charge waits until he is off it. */
static int roll_charge(void) { return R(0x9E) >= 0x24 || (R(0x9E) && (R(0x40) & 0x40)) ? 0x40 : 0; }   /* (a mere press leaves 1-8 in $9E) */
static void roll_pad(int s)
{
    if (!mm6_coop_enabled()) {
        W(0x40, (R(0x40) & 0xB0) | roll_charge()); W(0x42, R(0x42) & 0xB0); W(0x99, 0);
        return;
    }
    MM6_EACH_PLAYER if (mm6_coop_rides(mm6_coop_seat(), s)) mm6_coop_filter(0xB0, roll_charge(), 0);
}
static void ai_roll(Obj *o)
{
    if (o->phase == RO_TURN) { ai_turner(o); return; }
    if (!o->phase) { int i = placed(o); if (i < 0) { o->fate = 2; return; } o->aux = i; o->phase = 1; }
    const Mm2Obj *b = place_of(o, o->aux);
    int t = R(0xF3), up = t > 128 ? 256 - t : t, mid = t > 128 ? t - 128 : t, dx, ride = en_rider(o);
    int32_t x0 = o->x, y0 = o->y;
    if (mid > 64) mid = 128 - mid;
    if (t > 128) mid = -mid;
    switch (param(o, o->aux) & 3) { case 0: dx = 64 - up; break; case 1: dx = up - 64; break; case 2: dx = mid; break; default: dx = -mid; break; }
    o->x = (b->screen * 256 + b->x + dx) * 256; o->y = b->y * 256;
    solid_box(o, CLS_ONEWAY, 32, 16); o->hidden = 0;
    W(O_INBOX + o->slot, 0);
    o->timer = (o->timer + 1) & 31;
    en_hold(o, o->timer / 11);
    if (o->phase == 2) en_carry(o, ride, x0, y0);
    o->phase = 2;
    uint16_t a = ride && pl_alive() ? (uint16_t)(o->vx + 0x400) : 0;
    o->vx = (int16_t)a;
    if (!a) return;
    roll_pad(o->slot);
    if (a >= 0x4000 && a < 0xC000 && (R(0x42) & 0x80)) {     /* he lets go */
        W(0x9A, 0); W(0x42, R(0x42) & 0x7F);
        W(O_Y, px(o->y) + 21); W(O_YSUB, 0); W(O_VY, 0); W(O_VYSUB, 0);
        o->vx = 0;
        return;
    }
    int s = turner(o);
    if (s >= 0) { W(O_TIMER + s, a >> 8); W(O_AUX + s, 1); }
}

/* Bubbles (Splash Woman): an unseen place lets one out every 80 frames, in five columns by turns: small ones (up at $100,
 * gone 30 frames after Mega Man stood on one) and big ones ($80; they last). They carry him, and burst at a wall and at the
 * water's surface. Kind G: out of the floor, the big ones growing first. Place: aux = its turn, timer. Bubble: phase. */
enum { BU_INIT, BU_PLACE, BU_SMALL = 0x80, BU_BIG, BU_GROW, BU_POP = 0x90, BU_POPBIG };
static void ai_bubble(Obj *o)
{
    int ride = en_rider(o);
    int32_t x0 = o->x, y0 = o->y;
    if (o->phase == BU_INIT) { o->phase = BU_PLACE; o->aux = 0; o->timer = 80; }
    if (o->phase == BU_PLACE) {
        static const int8_t dx[5] = {104, 56, 8, -40, -88};
        static const uint8_t big[5] = {0, 1, 0, 0, 1};
        W(O_INBOX + o->slot, 0);
        o->cls = 0; o->hidden = 1;
        if (o->timer) { --o->timer; return; }
        int i = (o->aux + (o->kd->type == T_BUB_B ? 2 : 0)) % 5, x = px(o->x) + dx[i], y = 238, floor = o->kd->type == T_BUB_G;
        if (floor) for (y = px(o->y); y < 240 && !wall(o, x, y); ++y) {}
        child(o, x, floor ? y + (big[i] ? 0 : -4) : y, 0, big[i] ? (floor ? BU_GROW : BU_BIG) : BU_SMALL);
        o->aux = (o->aux + 1) % 5; o->timer = 80;
        return;
    }
    W(O_INBOX + o->slot, 0);
    o->right = 0; o->hidden = 0;
    if (o->phase >= BU_POP) {
        o->cls = 0;
        en_hold(o, o->phase == BU_POP ? 3 : 11);
        if (++o->timer > 3) o->fate = 2;
        return;
    }
    if (o->phase == BU_GROW) {
        static const uint8_t f[4] = {11, 24, 37, 51};
        int i = 0; while (i < 3 && o->timer >= f[i]) ++i;
        o->cls = 0; en_hold(o, 4 + i);
        if (++o->timer > 51) { o->phase = BU_BIG; o->timer = 0; o->y -= 18 * 256; }
        return;
    }
    int big = o->phase == BU_BIG, top = px(o->y) - (big ? 11 : 4);
    o->y -= big ? 0x80 : 0x100;
    o->timer = (o->timer + 1) % 36;
    if (big) { static const uint8_t f[4] = {8, 9, 8, 10}; en_hold(o, ride ? 12 : f[o->timer / 9]); }
    else { static const uint8_t f[4] = {0, 2, 0, 1}; en_hold(o, f[o->timer / 9]); }
    if (big) solid_box(o, CLS_ONEWAY, 22, 20); else solid_box(o, CLS_ONEWAY, 16, 8);
    if (!big && (ride || o->aux)) ++o->aux;
    if (top < 0 || en_tile(o->stage, px(o->x), top) != 8 || o->aux > 30) { o->phase = big ? BU_POPBIG : BU_POP; o->timer = 0; o->cls = 0; return; }
    en_carry(o, ride, x0, y0);
}
/* Up Splash Woman's shaft (pages 13-16) there is no ladder: the bubbles carry him. MM6 changes rooms upwards only while he
 * climbs ($94 = 4, y < $0B; 3E:D60E), so with a bubble under him above y 8 that one test sees $94 = 4 (as mm6_jetski5.c does
 * for Wave Man's). The change deletes every object; when it is over a bubble of the same size is put back under him.
 * Stage RAM: LF_PHASE the bubble's phase (0 none), its x from his, its y below his. */
enum { LF_PHASE = 0, LF_DX, LF_DY, LF_PAGE };
static int lift10_up(int s);                             /* [MM10] mm6_e10_wily.h: Wily 3's lift takes him up */
static uint8_t s_up94;                                  /* inside one such test: the real $94, + 1 */
static int is_bubble(int slot)
{
    const int t = en_slot_kind(slot), ph = R(O_PHASE + slot);
    return t >= T_BUB_A && t <= T_BUB_G && (ph == BU_SMALL || ph == BU_BIG);
}
static int on_up9(uint16_t a)
{
    (void)a;
    if (s_up94) { W(0x94, s_up94 - 1); s_up94 = 0; }
    const int s = mm6x_x9_stage(mm6_crossover_current());
    if (!cyc_mod_isolated() && s == 10 && float_page(s, R(O_XPAGE)) && float_page(s, R(O_XPAGE) + 1) && R(0x94) != 4 && !R(O_YPAGE) && R(O_Y) < 8 && pl_alive()) {
        s_up94 = (uint8_t)(R(0x94) + 1); W(0x94, 4);     /* Wily 3's shafts: up into the next room as from a ladder */
        return 0;
    }
    if (!cyc_mod_isolated() && up7(s)) { s_up94 = (uint8_t)(R(0x94) + 1); W(0x94, 4); return 0; }   /* [MM7] the liquid takes him up */
    if (!cyc_mod_isolated() && lift10_up(s)) { s_up94 = (uint8_t)(R(0x94) + 1); W(0x94, 4); return 0; }
    if (cyc_mod_isolated() || s != 5 || R(0x94) == 4 || R(O_YPAGE) || R(O_Y) >= 8 || !pl_alive()) return 0;
    for (int i = 8; i <= 0x15; ++i) {
        if (!is_bubble(i) || R(O_YPAGE + i)) continue;
        const int dx = (px(en_get_x(i)) - px(en_get_x(0))), dy = R(O_Y + i) - R(O_Y);
        if (abs(dx) > 18 || dy < 8 || dy > 28) continue;
        uint8_t *m = sram();
        m[LF_PHASE] = R(O_PHASE + i); m[LF_DX] = (uint8_t)dx; m[LF_DY] = (uint8_t)dy; m[LF_PAGE] = R(O_XPAGE);
        s_up94 = (uint8_t)(R(0x94) + 1); W(0x94, 4);
        return 0;
    }
    return 0;
}
/* the same test for a way up to an earlier page (3E:D5CD): only [MM7]'s rooms that are open at the top */
static int on_up7_left(uint16_t a)
{
    (void)a;
    if (s_up94) { W(0x94, s_up94 - 1); s_up94 = 0; }
    const int s = mm6x_x9_stage(mm6_crossover_current());
    if (!cyc_mod_isolated() && up7_left(s)) { s_up94 = (uint8_t)(R(0x94) + 1); W(0x94, 4); }
    return 0;
}
static int on_up9_end(uint16_t a) { (void)a; if (s_up94) { W(0x94, s_up94 - 1); s_up94 = 0; } return 0; }
/* co-op (mm6_coop.c): would the test at 3E:D60E / D5CD take the player in RAM up, though he climbs no ladder? */
int mm6_enemies_rises(uint16_t a)
{
    if (a == 0xD5CD) on_up7_left(a); else on_up9(a);
    const int up = s_up94 != 0;
    on_up9_end(a);
    return up;
}
static void bubble_lift(int k)
{
    uint8_t *m = sram();
    if (!m[LF_PHASE]) return;
    if (!pl_alive()) { m[LF_PHASE] = 0; return; }
    if (R(O_XPAGE) == m[LF_PAGE] || R(0x58) || R(O_YPAGE) || R(O_Y) < 0xB0) return;   /* (the change still runs) */
    const M4Layout *L = mm6x9_layout(5);
    for (int i = 0; L && i < s_st[5].def.nobj; ++i) {
        const Mm2Obj *b = &s_st[5].obj[i];
        if (b->screen != R(O_XPAGE) || b->type < T_BUB_A || b->type > T_BUB_G) continue;
        int y = R(O_Y) + m[LF_DY], s = en_spawn(k, b->type, px(en_get_x(0)) + (int8_t)m[LF_DX], y > 238 ? 238 : y, 0);
        if (s >= 0) W(O_PHASE + s, m[LF_PHASE]);
        break;
    }
    m[LF_PHASE] = 0;
}
__attribute__((constructor)) static void up9_register(void)
{
    static const struct { const char *id; uint16_t addr; NESModFunctionEntryCallback cb; } h[] = {
        {"mm6.mm9.up", 0xD60E, on_up9}, {"mm6.mm9.up-end", 0xD614, on_up9_end}, {"mm6.mm9.warp-crush", 0x8E62, on_warp_crush},
        {"mm6.mm7.up-left", 0xD5CD, on_up7_left}, {"mm6.mm7.up-left-end", 0xD5D3, on_up9_end}, {"mm6.mm9.sky", 0x8EF7, on_sky}};
    for (int i = 0; i < 6; ++i)
        if (!nes_mod_register_function_entry_plugin(h[i].id, h[i].addr, h[i].cb) || !nes_mod_set_function_hook_enabled(h[i].id, 1))
            fprintf(stderr, "[mm9] hook %s not registered\n", h[i].id);
}
/* Lava falls (Magma Man): 32 frames of drops from the hole, then lava for 120 frames, $4C0 a frame down to the bottom of the
 * picture, then its end falls the same way; again after 60. The first time after 40. Touching it kills. The column (32 px
 * wide) is background: mm6x9_lava has its cells, drawn in steps of 8 px. Its edges are MM9's pink as the stage's $27.
 * vx = the time (from -40), phase 2 = cells to put back. */
enum { LV_WARN = 32, LV_POUR = 120, LV_WAIT = 60, LV_SPEED = 0x4C0 };
/* only frames 3 and 4 of the set are sprites here: the drops */
static int make_drip(int s, int t, uint16_t ids[MAXID], int *nid)
{
    if (s_nk == MAXK) return 0;
    Mm2Kind *kd = &s_kind[s_nk];
    memset(kd, 0, sizeof *kd);
    kd->type = k_type[t].type; kd->game = 9; kd->name = k_type[t].name; kd->hp = k_type[t].hp; kd->buster = 1;
    kd->hit_w = k_type[t].w; kd->hit_h = k_type[t].h;
    kd->frame = (uint16_t)(MM6_EN9X_FBASE + s_nf); kd->frames = 2; kd->anim = (uint16_t)(MM6_EN9X_ABASE + s_na); kd->nanims = 1;
    if (!make_frame(k_type[t].set, 3, 0, k_type[t].row, ids, nid) || !make_frame(k_type[t].set, 4, 0, k_type[t].row, ids, nid)) return 0;
    Mm2Anim *a = &s_anim[s_na++];
    a->id = 0; a->first = 0; a->n = 2;
    s_kt[s_nk] = (uint16_t)t;
    s_st[s].kind[s_st[s].def.nkinds++] = (uint16_t)(MM6_EN9X_KBASE + s_nk++);
    return 1;
}
/* the column at x from y0 to y1, the stage's own cells elsewhere */
static void draw_lava(const Obj *o, int y0, int y1)
{
    const int s = mm6x_x9_stage(o->stage), x = px(o->x), a = y0 >> 3, b = y1 >> 3;
    for (int c = (x - 16) >> 4; c <= (x + 15) >> 4; ++c)
        for (int r = 0; r < 15; ++r) {
            const Mm9Lava *l = mm6x9_lava(c >> 4, c & 15, r);
            uint8_t t[4], pal;
            if (!l || mm6x9_cell(s, c >> 4, c & 15, r, t, &pal) < 0) continue;
            int top = 2 * r >= a && 2 * r < b, low = 2 * r + 1 >= a && 2 * r + 1 < b;
            if (top || low) { memcpy(t, top ? l->lava : l->self, 2); memcpy(t + 2, (low ? l->lava : l->self) + 2, 2); pal = MM9_LAVA_ROW; }
            en_put_cell(c * 16, r * 16, t, pal);
        }
}
static void ai_lava(Obj *o)
{
    W(O_INBOX + o->slot, 0);
    if (!o->phase) { o->phase = 1; o->vx = -40; }
    o->cls = 0; o->right = 0;
    const int src = (px(o->y) & ~15) + 16;
    int t = o->vx, y0 = 0, y1 = 0;
    if (++o->vx == LV_WARN + LV_POUR + LV_WAIT) o->vx = 0;
    o->hidden = t < 0 || t >= LV_WARN;
    en_hold(o, t >> 2 & 1);
    if (t == LV_WARN && px(o->x) > CAM_X - 16 && px(o->x) < CAM_X + 272) mm6_music9_sfx(SE9_LAVA);
    if (t >= LV_WARN) {
        int fell = (t < LV_WARN + LV_POUR ? t - LV_WARN + 1 : t - LV_WARN - LV_POUR) * LV_SPEED >> 8;
        if (t < LV_WARN + LV_POUR) { y0 = src; y1 = src + fell; } else { y0 = src + fell; y1 = 240; }
        if (y1 > 240) y1 = 240;
    }
    if (y0 < y1) {
        draw_lava(o, y0, y1); o->phase = 2;
        int x, y; en_player_pos(&x, &y);
        if (pl_alive() && abs(x - px(o->x)) < 8 + 12 && y + 12 > y0 && y - 12 < y1) W(O_HP, 0x80);   /* MM6 runs his death */
    } else if (o->phase == 2) { draw_lava(o, 0, 0); o->phase = 1; }
}

/* Party horns (Hornet Man; "BLOW_BACK_FOOTING", ids $04050Cwd, d 0 = to the left, 1 = to the right; class $80280098, states $802800AC). The coil stands at the far
 * end of three cells of floor, 32 px out (DR_REST). A shot from behind blows it out, away from him: at $500 (- $20 a frame, at least $80) to 124 px, the floor growing
 * behind it; it stays 70 frames (w: 24), rolls in at $400 (- $10, at least $100) past its place to 0, the floor going with it but for the first cell (d 0: that one too),
 * waits 90 and comes out again to 32, a px a frame. It is solid all the time and hurts nobody. way = vy (8.8), vx = speed, aux = its placement. Until 2027-01-01 (issue
 * 141) it was the wrong way round here: at the near end, blown out by a shot from the front, and its touch threw him back.
 * The first three cells are the stage's (switch group M9_SW_HORN: gone); the floor beyond them is a second object (DR_FLOOR: aux = the coil's slot, timer =
 * half its width), its picture the stage's own cell. */
enum { DR_INIT, DR_IN, DR_OUT, DR_STAY, DR_BACK, DR_STAY2, DR_CLOSE, DR_FLOOR = 0x80, DR_REST = 32 * 256, DR_WAY = DR_REST + 92 * 256 };
/* the cells that are floor now: rolling out, up to the one 10 px behind it ($800D124C); rolling in, up to the one before that 4 px ahead ($800D13A8) */
static int horn_cells(int phase, int way, int left)
{
    if (phase <= DR_IN) return 3;
    const int n = phase == DR_BACK || phase == DR_STAY2 ? (way + 16 * 256 - left) >> 12 : ((way + 2 * 256) >> 12) + 1;
    return n > 8 ? 8 : n;
}
/* a shot of his in the coil, its middle at x: 1 from behind, -1 from the front (nothing comes of it), 0 none. MM6's own are used up */
static int horn_shot(const Obj *o, int x, int side)
{
    int hit = 0;
    for (int s = 1; s <= 7; ++s) {
        const int t = R(O_TYPE + s), own = t >= 0x09 && t <= 0x0F, sx = px(en_get_x(s));
        if ((!own && (t < 0x81 || t > 0x8E)) || R(O_YPAGE + s) || abs(sx - px(o->x)) >= 14 || abs(px(en_get_y(s)) - px(o->y)) >= 15) continue;
        int shot = R(O_CLASS + s) != 0;                   /* (Rush and the Items have no damage) */
        for (int k = 45; !shot && t == 0x81 && k < 77; k = k == 45 ? 69 : k + 1) shot = mm6_wpn_shot_in(k, px(o->x) - 14, px(o->y) - 15, px(o->x) + 14, px(o->y) + 15) == s;   /* Ice Slasher, MM7's: always 0 there */
        if (!shot) continue;
        if (hit < 1) hit = (sx - x) * side < 0 ? 1 : -1;
        if (own) { W(O_TYPE + s, 0); W(O_INDEX + s, 0xFF); W(O_HP + s, 0xFF); }
    }
    return hit;
}
static void ai_horn(Obj *o)
{
    const int s = mm6x_x9_stage(o->stage), coil = o->phase >= DR_FLOOR ? o->aux : o->slot, first = o->phase == DR_INIT;
    W(O_INBOX + o->slot, 0);
    if (first) { int i = placed(o); if (i < 0) { o->fate = 2; return; } o->aux = i; o->phase = DR_IN; }
    if (o->phase >= DR_FLOOR && (en_slot_kind(coil) != T_HORN || R(O_PHASE + coil) <= DR_IN || R(O_PHASE + coil) >= DR_FLOOR)) { o->fate = 2; return; }
    const int i = o->phase >= DR_FLOOR ? R(O_AUX + coil) : o->aux;
    const Mm2Obj *b = place_of(o, i);
    const int left = !(param(o, i) & 15), side = left ? -1 : 1, bx = b->screen * 256 + b->x, x0 = bx + 4 * side, cell0 = bx & ~15, row = (b->y + 8) >> 4;
    if (o->phase >= DR_FLOOR) {
        const int q8 = horn_cells(R(O_PHASE + coil), R(O_VY + coil) << 8 | R(O_VYSUB + coil), left), n = q8 < 3 ? 3 : q8, w = 16 * (n - 3);
        o->timer = w / 2; o->hidden = 1; o->right = 0;
        o->x = (left ? cell0 - 32 - w / 2 : cell0 + 48 + w / 2) * 256; o->y = (row * 16 + 7) * 256;
        if (w) solid_box(o, CLS_ONEWAY, 120, 40); else o->cls = 0;
        uint8_t in[4], pin;
        int c1 = (cell0 >> 4) + side;
        if (mm6x9_cell(s, c1 >> 4, c1 & 15, row, in, &pin) < 0) return;
        for (int q = 3; q < 8; ++q) {
            int c = (cell0 >> 4) + side * q;
            uint8_t t[4], p;
            if (mm6x9_cell(s, c >> 4, c & 15, row, t, &p) < 0) continue;
            en_put_cell(c * 16, row * 16, q < n ? in : t, q < n ? pin : p);
        }
        return;
    }
    int way = o->vy;
    switch (o->phase) {
    case DR_IN:
        way = DR_REST;
        if (horn_shot(o, x0 + 32 * side, side) > 0) {
            mm6_music9_sfx(SE9_EXTEND); o->phase = DR_OUT; o->vx = 0x500;
            int q = child(o, x0, b->y, 0, DR_FLOOR);
            if (q >= 0) W(O_AUX + q, o->slot);
        }
        break;
    case DR_OUT:
        way += o->vx; o->vx -= 0x20; if (o->vx < 0x80) o->vx = 0x80;
        if (way >= DR_WAY) { way = DR_WAY; o->phase = DR_STAY; o->timer = param(o, i) >> 4 ? 24 : 70; }
        break;
    case DR_STAY: if (!--o->timer) { o->phase = DR_BACK; o->vx = 0x400; } break;
    case DR_BACK:
        way -= o->vx; o->vx -= 0x10; if (o->vx < 0x100) o->vx = 0x100;
        if (way <= 0) { way = 0; o->phase = DR_STAY2; o->timer = 90; }
        break;
    case DR_STAY2: if (!--o->timer) o->phase = DR_CLOSE; break;
    default: way += 0x100; if (way >= DR_REST) { way = DR_REST; o->phase = DR_IN; } break;
    }
    const int n = horn_cells(o->phase, way, left), off = abs(way - DR_REST) >> 8;
    for (int q = 0; q < 3; ++q) {                         /* (all three are there when it comes into view) */
        int gone = 0;
        const int c = mm6_crossover_cell_at(o->stage, ((cell0 >> 4) + side * q) * 16 + 8, row * 16 + 8, M9_SW_HORN, &gone);
        if (c < 0) continue;
        if (q >= n && !gone) mm6_crossover_switch(o->stage, c);
        if (q < n && gone) mm6_crossover_unswitch(o->stage, c);
    }
    /* its box, 20 x 22, is 4 px behind its picture's middle ($804ED0B8): the picture is drawn 4 px ahead of the object (make_kind) */
    o->vy = way; o->x = x0 * 256 + side * (way - 4 * 256); o->y = (b->y + 4) * 256;
    solid_box(o, 0x50, 20, 22);
    o->hidden = 0; o->right = !left;                      /* (drawn rolling out to the left; $800D07DC) */
    en_hold(o, o->phase == DR_STAY ? 3 : (o->phase == DR_OUT && off >= 84) || (o->phase == DR_BACK && way > DR_REST && off >= 88) ? 2 : off >> 3 & 1);
}

/* Pitcher plants (Hornet Man; enemy class $80267DC0): 28 hits, no contact damage. Every time after 32 frames three drops, each
 * 8 frames after it leans back and 30 before the next: up 32 px and down again to where Mega Man is (gravity $40), damage 4.
 * A drop goes through the terrain, but breaks the first of the placed blocks it meets: the only way down the shafts. (That the first 32 frames are its
 * idle animation once through is inferred.) aux = drops left, timer. Drop: phase PL_DROP / PL_FALL,
 * aux = px it is above the picture (MM6 deletes what is there: it waits at the edge, unseen). */
enum { PL_INIT, PL_IDLE, PL_LEAN, PL_SPIT, PL_DROP = 0x80, PL_FALL };
static void ai_plant(Obj *o)
{
    int x, y; en_player_pos(&x, &y);
    if (o->phase >= PL_DROP) {
        W(O_INBOX + o->slot, 0);
        if (o->phase == PL_DROP) {
            /* frames: 16 up (32 px at $40), then down to his level */
            int down = y + HEAD - (px(o->y) - 32), t = 16 + (down > 0 ? (int)isqrt((uint32_t)down * 8) : 0);
            o->vy = -16 * 0x40; o->vx = (x - px(o->x)) * 256 / t; o->phase = PL_FALL;
        }
        o->hitbox = (uint8_t)en_hitbox(13, 13);
        int32_t ty = o->y - o->aux * 256 + o->vy + 0x20;
        o->x += o->vx; o->vy += 0x40;
        o->aux = ty < 0 ? (int)((-ty + 255) >> 8) : 0; o->y = ty + o->aux * 256;
        o->hidden = o->aux > 0; o->cls = o->hidden ? 0 : 0xD4;
        en_hold(o, 0);
        for (int i = 0; i < 4 && !o->hidden; ++i) {
            int cx = px(o->x) + (i & 1 ? 5 : -5), cy = px(o->y) + (i & 2 ? 5 : -5), c = mm6_crossover_switch_at(o->stage, cx, cy, 2);
            if (c >= 0) { mm6_crossover_switch(o->stage, c); o->fate = 5; return; }
        }
        if (px(o->y) > 240) o->fate = 2;
        return;
    }
    if (o->phase == PL_INIT) { o->phase = PL_IDLE; o->timer = 0; o->y += 8 * 256; }
    o->cls = 0x10; o->hitbox = (uint8_t)en_hitbox(20, 41); o->hidden = 0;
    o->right = px(o->x) < CAM_X + 128;
    if (en_take_hits(o) == 2) return;
    switch (o->phase) {
    case PL_IDLE:
        en_hold(o, o->timer < 16 ? 1 : 5);
        if (++o->timer == 32) { o->phase = PL_LEAN; o->timer = 0; o->aux = 3; }
        break;
    case PL_LEAN:
        en_hold(o, 4);
        if (++o->timer == 9) { o->phase = PL_SPIT; o->timer = 0; child(o, px(o->x), px(o->y) + 4 - 20, 0, PL_DROP); }
        break;
    default:
        en_hold(o, o->timer < 8 ? 2 : 3);
        if (++o->timer < 31) break;
        o->timer = 0; o->phase = --o->aux ? PL_LEAN : PL_IDLE;
    }
}

/* a platform of a size MM6 has no hit box for (it has one around it): its half width and height */
int mm6_en9x_platform(unsigned type, int slot, int *hw, int *hh)
{
    if (type == T_LIFT10) { *hw = 48; *hh = 16; return 1; }   /* [MM10] Wily 3's lift */
    if (type == T_SEESAW10 && R(O_PHASE + slot) >= 0x80) { *hw = 12; *hh = 4; return 1; }   /* [MM10] */
    if (type == T_SH_LIFT7) { *hw = 60; *hh = 16; return 1; }   /* [MM7] Shade Man's lift */
    if (type == T_CAR10) { *hw = R(O_PHASE + slot) == 0x82 ? 10 : sram()[0] > 2 ? 35 : 28; *hh = 4; return 1; }   /* [MM10] a car's cab, its roof */
    if (type != T_SWING && !(type == T_HORN && R(O_PHASE + slot) == DR_FLOOR)) return 0;
    *hw = type == T_SWING ? 39 : R(O_TIMER + slot); *hh = 7;
    return 1;
}
/* the sprite pass: Mega Man is not drawn while he flies; the swings' rings */
static void draw_beams(int s);
static void view_colours(int k, int s);
static void e7_draw(int k, int s);                       /* [MM7] mm6_e7.h */
static void wish_colours(int s, int room);
void mm6_en9x_draw(int k, int room)
{
    if (mm6_crossover_menu()) return;                    /* (the pause menu has the screen, its tiles and its colours: bosses drawn into the background stood on it, F9 report 18ff65) */
    if (mm6x_is_mm7(k) && mm6_en9x_ready(k)) e7_draw(k, mm6x_x9_stage(k));
    if (mm6x_x9_stage(k) >= 0 && mm6_en9x_ready(k)) wish_colours(mm6x_x9_stage(k), room);
    if (mm6x_x9_stage(k) >= 11 && mm6x_x9_stage(k) < MM6X_X9_MM10 && mm6_en9x_ready(k)) draw_beams(mm6x_x9_stage(k));   /* (Wily 4, the special stage, Endless) */
    if (mm6x_x9_stage(k) >= 8 && mm6_en9x_ready(k)) view_colours(k, mm6x_x9_stage(k));
    if ((mm6x_x9_stage(k) == 4 || mm6x_x9_stage(k) == 8) && mm6_en9x_ready(k)) draw_swings(k, mm6x_x9_stage(k));   /* (Wily 1 has one) */
    if (mm6x_x9_stage(k) == 3 && mm6_en9x_ready(k))         /* on a rope platform: MM9's pictures of him in his place (ai_turner) */
        for (int s = 8; s <= 0x15; ++s)
            if (en_slot_kind(s) == T_ROLL && R(O_PHASE + s) == RO_TURN && R(O_AUX + s) <= 1 && !(R(O_FLAGS + s) & 1)) {
                if (R(O_FLAGS) & 1 || mm6_coop_enabled()) W(O_FLAGS + s, R(O_FLAGS + s) | 1);   /* (his blink; two players: mm6_turn.c draws them) */
                if (!mm6_coop_enabled()) W(O_FLAGS, R(O_FLAGS) | 1);
            }
    if (warps(mm6x_x9_stage(k)) && mm6_en9x_ready(k) && sram()[WR_TIME]) W(O_FLAGS, R(O_FLAGS) | 1);
}
/* [WIDE] may come into play in a wide picture's sides (side_kind, mm6_enemies.c): the enemies and platforms */
int mm6_en9x_proof(int type, int child)
{
    switch (type) {
    case T_ELE: case T_ELE_B: case T_SH_COFFIN7: case T_SH_PRESS7: case T_SP_PBLOCK7: return 1;   /* (the elephant: its ball, MM9's own mark) */
    case T_SH_RAGGER7: return child;                          /* its blade */
    default: return 0;
    }
}
int mm6_en9x_side(unsigned type)
{
    switch (type) {
    case T_CONC: case T_MAGMA: case T_HORNET: case T_GALAXY: case T_TORNADO: case T_JEWEL: case T_SPLASH: case T_PLUG: case T_FAKE: case T_BLADE10:
    case T_ELE: case T_ELE_B: case T_DRAGON: case T_STONE: case T_SHARK: case T_TWIN: case T_GATE: case T_WILY: case T_PUSHER: case T_WARP:
    case T_BUWN0: case T_BUWN1: case T_BUWN2: case T_BUWN3: case T_LAVA: case T_FLOW: case T_BEAM:
    case T_FORT10: case T_WFALL10: case T_STORM10L: case T_STORM10R: case T_BOONE10: case T_BULB10: case T_GOAL10:
    case T_CAR10: case T_FIRE10: case T_FIRE10P: case T_ARC10: case T_CRAB10: case T_BLOCK10: case T_MACHINE10: case T_CAPSULE10: case T_ENKER10: case T_PUNK10:
    case T_BBLOCK7: case T_FX7: case T_CRAB7: case T_PUCRUSH10: case T_LIFT10: case T_LAMP10: case T_COUNT10: case T_COUNTS10: case T_SENSOR10: case T_PRESS10: return 0;
    }
    return type < T_ITEM || (type >= T_FIRST7 && !(how7((int)type) & 16));
}
static int far7(int type);                               /* [MM7] mm6_e7.h */
/* a part that goes only with its owner (a seesaw's platforms with the pod, ai_seesaw10; the head of Slash Man's stegosaur, 27 px before it, which
 * alone can be hurt): not at the picture's edge by itself */
static int owned7(int type, int phase);                  /* [MM7] mm6_e7.h */
int mm6_en9x_owned(unsigned type, int slot)
{
    if (type >= T_FIRST7) return far7((int)type) == 255 || owned7((int)type, R(O_PHASE + slot));
    return type == T_SEESAW10 && R(O_PHASE + slot) >= 0x80;   /* [MM10] */
}
/* MM9 and MM10 take an object away only when its place in the list is 24 px outside the picture too ($80095010). Needed by what flies out of
 * it at once: the shield attackers that go to the right (F9 report 062647: gone in the frame they came, and back at 256 px) */
/* it goes because another one took it (the parts on the floor): back only when its place has been out of the picture, in a wide one too (F9 report 062657) */
int mm6_en9x_used(unsigned type, int phase) { return type == T_PARTS10 && phase == 9; }
int mm6_en9x_placed(unsigned type) { return type == T_SHIELD10 || type == T_SHIELD10W; }
/* how far outside the picture (px) a kind is kept */
int mm6_en9x_no_hurt(unsigned type) { return type == T_JET; }
int mm6_en9x_lands(unsigned type) { return type == T_UP || type == T_DOWN; }
int mm6_en9x_over(unsigned type) { return type == T_WAVE10 || type == T_WAVE10L; }
/* A boss's bar is in two colours of his own in MM9 and MM10: his setup hands them over (MM9 $8000F134, MM10 $80023444; colours 2, the light middle, and 3, the
 * sides, as MM6's bar has them). Here the bar has one of his sprites' rows (mm6_boss4w_bar_row), whose light colour is often the third: Sheep Man's was white
 * at the sides and orange in the middle (F9 report e5f198). NES colours by mm6_select_mm9_color. MM9's Wily Machine (two forms, two pairs) is not in it. */
int mm6_en9x_bar(uint8_t c[2])
{
    static const struct { int16_t type; uint8_t mid, side; } k[] = {
        {T_MAGMA, 0x27, 0x16}, {T_TORNADO, 0x27, 0x19}, {T_PLUG, 0x24, 0x14}, {T_GALAXY, 0x20, 0x2B}, {T_CONC, 0x20, 0x27}, {T_JEWEL, 0x20, 0x25}, {T_HORNET, 0x27, 0x17},
        {T_SPLASH, 0x20, 0x21}, {T_TWIN, 0x2A, 0x19}, {T_FAKE, 0x21, 0x12},
        {T_BLADE10, 0x27, 0x14}, {T_PUMP10, 0x32, 0x12}, {T_CHILL10, 0x20, 0x2C}, {T_COMMANDO10, 0x27, 0x19}, {T_STRIKE10, 0x27, 0x16}, {T_SOLAR10, 0x27, 0x17}, {T_SHEEP10, 0x32, 0x27},
        {T_NITRO10, 0x00, 0x15}, {T_PUNK10, 0x36, 0x16}, {T_ENKER10, 0x27, 0x12}, {T_BALLADE10, 0x27, 0x13},
        {T_CRAB10, 0x24, 0x05}, {T_ARC10, 0x20, 0x26}, {T_CAPSULE10, 0x26, 0x05}, {T_BLOCK10, 0x22, 0x15}, {T_MACHINE10, 0x20, 0x26}};
    const int type = R(0x0642) ? mm6_enemies_kind9(8) : -1;
    for (unsigned i = 0; type >= 0 && i < sizeof k / sizeof k[0]; ++i) if (k[i].type == type) { c[0] = k[i].mid; c[1] = k[i].side; return 1; }
    return 0;
}
int mm6_en9x_alone(unsigned type) { return type == T_WAVE10 || type == T_WAVE10L; }   /* (makes no shots; a spike only when he is near) */
int mm6_en9x_margin(unsigned type) { return type >= T_FIRST7 ? (far7((int)type) ? far7((int)type) : -1) : type == T_STAND10 || type == T_STAND10L ? 40 : pump10(type) ? 64 : type == T_DRAGON ? 255 : type == T_BIRD10 ? 64 : type == T_SENSOR10 || type == T_PRESS10 ? 40 : type == T_VENT10 ? 96 : type == T_SWING || type == T_ROLL || type == T_MOVE || type == T_HORN || type == T_SEESAW10 ? 72 : type == T_SAUCER || type == T_CAR10 ? 72 : type == T_LAVA || type == T_FLOW || type == T_BRICK || type == T_CBLOCK10 || type == T_LOCKER10 || type == T_LOCKERW10 || type == T_PAINTER || type == T_PROP || type == T_PUSHER || type == T_SHARK || type == T_TWIN || type == T_WILY ? 40 : type == T_UMBRELLA || type == T_FISH ? 32 : type == T_WARP || type == T_SCISSORS || type == T_BALLOON || type == T_WHEEL ? 24 : type == T_MACHINE10 ? 40 : type == T_BLOCK10 ? 40 : type == T_CAPSULE10 ? 40 : type == T_CRAB10 ? 128 : -1; }

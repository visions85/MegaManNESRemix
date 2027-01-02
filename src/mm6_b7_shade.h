/* [MM7] What happens in Shade Man's stage (mm6_e7_shade.h; read in mm6_e7.h's E7_CODE). Numbers are Rockman 7 FC's: 60 frames a second, y speeds in quarters
 * of a px. ram7(): the stage's own memory. */
enum { SH_BEGAN, SH_ROOM, SH_DARK, SH_ARMOR, SH_SHAKE, SH_SIDEWAYS,       /* 1 it has started; its room + 1; 16 less its light; the armours went black; a quake */
       SH_MOON, SH_MOONT, SH_MOONTH, SH_CLOUDS,                          /* the moon's step, its time; the clouds go */
       SH_SPOT, SH_SETT,                                                  /* the zombies' last place + 1, their clock */
       SH_EYES, SH_FLASH, SH_HALL, SH_SHUT,                               /* the pumpkin: its eyes' strength; it is hit (frames, bit 7: all of it); 1 it is beaten: the floor breaks, 2 the wall; the shutter keeps him in */
       SH_LIFT, SH_LT, SH_LY, SH_LF, SH_LP, SH_LW,                      /* the lift: SL_*; its time; its line's y, px and 1/256; its page; the zombies' round */
       SH_FLY, SH_CELL, SH_WAY, SH_DIVES, SH_BACK, SH_SEAT, SH_HELD, SH_SUCK, SH_TURN,
       /* Shade Man: his entrance; the cell he shows; 1 to the left; dives; armoured; whom he has + 1, how long yet, the time of the next bar; who has just been turned to stone (a bit each) */
       SH_SCENE, SH_NEXT, SH_TEXT, SH_CHARS, SH_TT, SH_MET,              /* a scene (SSC_*), what was pressed in it, its words; whom he has met: 1 Proto Man, 2 Forte */
       SH_GIFT, SH_GIFTT, SH_BSTEP, SH_BTICK, SH_BLOOPS, SH_BLOAD, SH_BHURT,   /* Proto Man: the tank's slot + 1, its time; his step, its time, rounds of steps, load, frames he is safe */
       SH_GO = SH_GIFT,                                                   /* Forte: what Gospel does */
       SH_HOLD = SH_BHURT + 1, SH_PAD,                                    /* one player's input is held: 1, the last time 2; what he presses meanwhile (sh_hold7) */
       SH_COMMON_END, SH_STONE = OWN7, SH_KEYS, SH_HUE, SH_HUE_END = SH_HUE + 3 };   /* a player's own: stone (frames), his buttons, his colours */
_Static_assert(SH_COMMON_END <= OWN7 && SH_HUE_END <= RAM7, "Shade Man's stage: memory");
enum { SHADE7 = MM6X_X9_MM7 + 7 };
#define SH(n) (ram7()[n])
/* He cannot move. The tick comes after he has moved: two players' input is shut there for their next frame, one player's by an object, which comes before him
 * (sh_held7: the moon, the lift, Shade Man) */
static void sh_hold7(int last) { SH(SH_HOLD) = last ? 2 : 1; if (mm6_coop_ready()) held_input(last); }
static void sh_held7(void)
{
    if (mm6_coop_ready() || !SH(SH_HOLD)) return;
    SH(SH_PAD) = R(0x40); held_input(SH(SH_HOLD) == 2); SH(SH_HOLD) = 0;
}
/* dir: to the right 1, to the left -1 */
static int sh_dir7(const Obj *o) { return o->right ? 1 : -1; }
static int sh_foe_x7(void) { return player_x(); }        /* (his middle: his picture's x + 16) */
/* cell of a row of {cell, frames} at time t, -1 past its end */
static int sh_seq7(const uint8_t (*f)[2], int n, int t)
{
    for (int i = 0; i < n; ++i) { if (t < f[i][1]) return f[i][0]; t -= f[i][1]; }
    return -1;
}
#define SEQ7(f, t) sh_seq7(f, (int)(sizeof f / sizeof f[0]), t)
/* gravity: vy in 1/256 px, a quarter px more each frame up to 7 */
static void sh_fall7(Obj *o) { o->y += o->vy; if (o->vy < 0x700) o->vy += 0x40; }
/* onto the floor's line, foot: the picture's last line under the object's place */
static void sh_land7(Obj *o, int foot) { o->y = (((px(o->y) + foot) & ~15) - foot) * 256; o->vy = 0; }
static void sh_quake7(int frames, int sideways) { SH(SH_SHAKE) = (uint8_t)frames; SH(SH_SIDEWAYS) = (uint8_t)sideways; }
/* a speed of v towards (dx, dy) */
static void sh_aim7(int dx, int dy, int v, int *vx, int *vy)
{
    int d = (int)isqrt((uint32_t)(dx * dx + dy * dy));
    if (!d) { dx = 0; dy = d = 1; }
    *vx = v * dx / d; *vy = v * dy / d;
}
static int sh_near7(const Obj *o, int d) { return pl_alive() && R(O_TYPE) != 3 && abs(sh_foe_x7() - px(o->x)) <= d; }

/* ---- the light ($4582D0: fb_7DE, 0 dark to 16) ---------------------------------- */
static int sh_dark7(int s, int page)
{
    (void)s;
    const int d = SH(SH_BEGAN) ? SH(SH_DARK) : page ? 0 : 9;
    return (d + 3) >> 2;
}
/* the colours of a sprite row that go dark with the background (the were-knights') */
static void sh_dim7(int at, const uint8_t c[3])
{
    uint8_t v[3];
    for (int i = 0; i < 3; ++i) { int n = c[i]; for (int d = sh_dark7(SHADE7, 1); d > 0; --d) n = n < 0x10 ? 0x0F : n - 0x10; v[i] = (uint8_t)n; }
    put_colours(at, v);
}

/* The laughing crow (TKyoron $46DFC4): stands there, faces him, and every 158 frames spits at him, no more than 45 degrees up or down; when that hits
 * him it laughs. */
enum { SKY_STAND, SKY_LAUGH, SKY_SHOT = C7_SHOT };
static void ai_sh_kyoron7(Obj *o)
{
    static const uint8_t f[][2] = {{0, 60}, {1, 5}, {0, 30}, {1, 5}, {0, 5}, {1, 5}, {0, 10}, {2, 5}, {3, 30}, {2, 3}};
    static const uint8_t ha[][2] = {{0, 20}, {6, 5}, {7, 5}, {8, 5}, {7, 5}, {8, 5}, {7, 5}, {6, 5}, {0, 20}, {4, 5}, {5, 10}, {0, 10}, {9, 5}, {10, 10}, {0, 20},
                                    {12, 5}, {13, 5}, {14, 5}, {15, 5}, {16, 5}, {17, 5}, {16, 5}, {17, 5}, {16, 5}, {17, 5}};
    if (o->phase == SKY_SHOT) {                           /* (timer: whose, + 1) */
        const int up = o->timer - 1;
        if (up >= 0 && pl_alive() && !R(0xA2) && touches_player(o, 8, 8) && en_slot_kind(up) == T_SH_KYORON7 && R(O_PHASE + up) == SKY_STAND) { W(O_PHASE + up, SKY_LAUGH); W(O_TIMER + up, 0); o->timer = 0; }
        child7(o);
        return;
    }
    box(o, 1, 4, 20, 22);
    if (en_take_hits(o) == 2) return;
    int c = o->phase == SKY_LAUGH ? SEQ7(ha, o->timer) : SEQ7(f, o->timer);
    if (c < 0) { o->phase = SKY_STAND; o->timer = 0; c = 0; }
    en_hold(o, c);
    if (o->phase == SKY_STAND && o->timer < 120) en_face_player(o);
    if (o->phase == SKY_STAND && o->timer == 125) {
        int vx, vy, dx = sh_foe_x7() - px(o->x) - 16 * sh_dir7(o), dy = his_y7() + 16 - (px(o->y) - 1);   /* (from x + 28 or - 4, y + 16) */
        if (!pl_alive()) dy = 0;
        if (dx * sh_dir7(o) < 1) dx = sh_dir7(o);
        if (abs(dy) > abs(dx)) dy = dy < 0 ? -abs(dx) : abs(dx);
        sh_aim7(dx, dy, 0x300, &vx, &vy);
        const int s = shoot7(o, 16 * sh_dir7(o), -1, vx, vy, 2);
        if (s >= 0) W(O_TIMER + s, o->slot + 1);
    }
    ++o->timer;
}

/* A candle (TCandle $474544) is lit by fire that touches it: Scorch Wheel there, here the other games' fire too; it goes out half a second after it has left
 * the picture. While one burns the cellar is light (sh_cellar7). phase 1: it burns */
static int sh_fire7(void)
{
    static int qa = -1;
    if (qa < 0) { const char *e = getenv("MM6_E7_HIT"); qa = e && atoi(e) == 6; }
    const int w = mm6_weapons_selected();
    /* (the weapons that melt MM6's ice, mm6_weapons.c fire_weapon, and MM6's Flame Blast) */
    return qa || w == MM6_WEAPONS_MM7_FIRST + 6 || w == 1 || w == 26 || w == 39 || w == 47 || w == 51 || w == 65 || (!w && R(0x0699) == 4);
}
static void ai_sh_candle7(Obj *o)
{
    harmless(o); o->right = 0;
    if (!o->phase && sh_fire7())
        for (int i = 1; i < FIRST_SLOT && !o->phase; ++i)
            if (R(O_TYPE + i) && R(O_CLASS + i) && !R(O_YPAGE + i) && abs(px(en_get_x(i)) - px(o->x)) <= 16 && abs(px(en_get_y(i)) - px(o->y)) <= 20) { o->phase = 1; o->timer = 0; }
    if (o->phase) {
        int l, r; en_sides(&l, &r);
        const int x = px(o->x) - CAM_X;
        if (x >= -8 - l && x < 264 + r) o->timer = 0;
        else if (++o->timer >= 30) o->phase = 0;
    }
    en_hold(o, o->phase ? 1 + R(0xF3) / 10 % 4 : 0);
}

/* The bat (TBatton $4713C0): hangs under the ceiling, wrapped up, nothing hurts it; after 2 seconds, with him within 48 px, it opens, flutters after him at 0.8 px a frame,
 * and when it has bitten him goes back up. */
enum { SBA_INIT, SBA_HANG, SBA_WAKE, SBA_FLY, SBA_BACK, SBA_WRAP };
static void ai_sh_batton7(Obj *o)
{
    if (o->phase == SBA_INIT) { while (px(o->y) > 32 && open7(o, 0, -15)) o->y -= 256; o->phase = SBA_HANG; o->timer = 0; }
    o->right = 0;
    if (o->phase == SBA_FLY || o->phase == SBA_BACK) { box(o, 1, 2, 18, 18); if (en_take_hits(o) == 2) return; }
    else box(o, 6, 2, 18, 18), W(O_INBOX + o->slot, 0);
    switch (o->phase) {
    case SBA_HANG:
        en_hold(o, 0);
        if (o->timer < 120) ++o->timer; else if (sh_near7(o, 48)) { o->phase = SBA_WAKE; o->timer = 0; }
        break;
    case SBA_WAKE:
        en_hold(o, 1 + o->timer / 10);
        if (o->timer >= 10) o->y += o->timer < 30 ? 256 : -256;
        if (++o->timer >= 40) { o->phase = SBA_FLY; o->timer = 0; }
        break;
    case SBA_FLY:
        en_hold(o, 3 + (R(0xF3) % 17 >= 10));
        if (o->timer % 10 == 0) sh_aim7(sh_foe_x7() - px(o->x), his_y7() - (px(o->y) - 17), 205, &o->vx, &o->vy);
        if (++o->timer >= 250) o->timer = 0;
        en_move_free(o);
        if (pl_alive() && touches_player(o, 16, 16)) { o->phase = SBA_BACK; o->timer = 0; }
        break;
    case SBA_BACK:
        en_hold(o, 3 + (R(0xF3) % 9 >= 5)); o->y -= 614;
        if (px(o->y) < 24 || solid7(o, -8, -15) || solid7(o, 7, -15)) { if (px(o->y) >= 24) o->y = (((px(o->y) - 15) & ~15) + 14 + 17) * 256; o->phase = SBA_WRAP; o->timer = 0; }
        break;
    default:
        en_hold(o, 2 - o->timer / 10);
        if (++o->timer >= 20) { o->phase = SBA_HANG; o->timer = 0; }
    }
}

/* The coffin (TZombie $46ED50, its steps 0-9): comes out of the ground (aux 1, sh_setter7) or stands there until he is within 48 px; nothing hurts it; it
 * opens, the zombie jumps out, and it is gone. */
enum { SCO_INIT, SCO_RISE, SCO_SHUT, SCO_OPEN, SCO_EMPTY };
enum { SZO_BEHIND = 1, SZO_JUMP, SZO_LAND, SZO_WALK, SZO_SINK };
enum { SZP_SMOKE = 1, SZP_FLY, SZP_HEAD, SZP_HAND };
enum { SZA_NOHEAD = 1, SZA_NOHAND = 2, SZA_OLD = 4, SZA_FAST = 8, SZA_LIFT = 16, SZA_WAY = 0x60 };   /* a zombie's aux; SZA_WAY: which window of the lift's shaft, * 32 */
static void ai_sh_coffin7(Obj *o)
{
    static const uint8_t f[][2] = {{5, 10}, {6, 10}, {7, 30}, {8, 10}, {9, 10}};
    if (!o->phase) { o->phase = SCO_SHUT; o->timer = 0; o->aux = 0; }
    if (!o->timer && o->phase <= SCO_SHUT && !o->vx) { while (open7(o, 0, 15) && px(o->y) < 224) o->y += 256; en_face_player(o); o->vx = 1; }
    const int t = o->timer;
    if (o->phase == SCO_RISE || o->phase == SCO_EMPTY) harmless(o); else { box(o, 6, 2, 22, 31); W(O_INBOX + o->slot, 0); }
    switch (o->phase) {
    case SCO_RISE:
        en_hold(o, t / 10); o->hidden = (R(0xF3) & 3) < 2;
        if (t == 1) SFX7(dcrasher, 0x27);
        if (R(0xF3) % 3 == 0) child_as(o, T_SH_PART7, px(o->x) - 16 + (rnd(o) & 31), px(o->y) + 19, 0, SZP_SMOKE);
        if (t >= 39) { o->phase = SCO_SHUT; o->timer = 0; o->hidden = 0; mm6_music7_sfx_stop(SE7_dcrasher); return; }
        break;
    case SCO_SHUT:
        en_hold(o, 4);
        if (o->aux ? t < 10 : !sh_near7(o, 48)) { if (!o->aux) o->timer = 0; break; }
        o->phase = SCO_OPEN; o->timer = 0;
        return;
    case SCO_OPEN: {
        const int c = SEQ7(f, t);
        en_hold(o, c < 0 ? 9 : c);
        if (t == 20) SFX7(armreturn, 0x27);
        if (t < 69) break;
        const int s = child_as(o, T_SH_ZOMBIE7, px(o->x), px(o->y), o->right, SZO_JUMP);
        if (s >= 0) en_set_speed(s, 0, -0x300);
        o->phase = SCO_EMPTY; o->timer = 0;
        return;
    }
    default: en_hold(o, 10); o->hidden = (t & 3) >= 2; if (t >= 30) o->fate = 2;
    }
    ++o->timer;
}
static int sh_lift_top7(const Obj *o, int dx);           /* mm6_b7_shade.h's end: the lift's line under it, 0 none */
static int sh_under7(const Obj *o, int dx, int dy)       /* something to stand on there */
{
    if (solid7(o, dx, dy)) return 1;
    const int top = sh_lift_top7(o, dx), y = px(o->y) + dy;
    return top && y >= top && y < top + 16;
}
/* The zombie: jumps out, walks at him at 0.7 or 1.1 px a frame, falls over edges; at a wall, or after 4 seconds, it sinks and is gone. Its head and its hand may fall
 * off; with half its strength gone its head flies away. Out of a window of the lift's shaft (SZA_LIFT) or behind the stones it comes up first. */
static void sh_zland7(Obj *o)
{
    const int top = sh_lift_top7(o, 0);
    if (top && !solid7(o, 0, 15) && !solid7(o, -8, 15) && !solid7(o, 8, 15)) { o->y = (top - 15) * 256; o->vy = 0; } else sh_land7(o, 15);
}
static void ai_sh_zombie7(Obj *o)
{
    static const uint8_t sink[][2] = {{3, 20}, {4, 5}, {5, 5}, {6, 5}, {7, 5}, {8, 10}};
    const int look = 5 + (o->aux & SZA_NOHEAD ? o->aux & SZA_NOHAND ? 30 : 10 : o->aux & SZA_NOHAND ? 20 : 0), t = o->timer;
    if (!o->phase) { o->fate = 2; return; }
    if (o->phase == SZO_BEHIND || o->phase == SZO_SINK) harmless(o);
    else {
        box(o, 1, 2, 22, 31);
        const int r = en_take_hits(o);
        if (r == 2) return;
        if (r && o->hp <= 2 && !(o->aux & SZA_NOHEAD)) {
            if (o->phase == SZO_WALK) { const int s = child_as(o, T_SH_PART7, px(o->x), px(o->y), o->right, SZP_FLY); if (s >= 0) en_set_speed(s, sh_foe_x7() > px(o->x) ? -0x280 : 0x280, 0); }
            o->aux |= SZA_NOHEAD;
        }
    }
    switch (o->phase) {
    case SZO_BEHIND: {                                    /* 16 px up in 16 frames, and a wait: what is over the sill (32 px under its place's top) is seen */
        const int way = o->aux >> 5 & 3;
        if (t < 16) o->y -= 256;
        en_hold(o, t < 8 ? 0 : t < 15 ? 1 : 2);
        o->hidden = (o->aux & SZA_LIFT) && way == 1;      /* (behind the shut window) */
        if (t < 39) break;
        o->hidden = 0;
        if ((o->aux & SZA_LIFT) && way == 1) { mm6_crossover_switch_group(o->stage, M10_SW_ARCHIVE); SFX7(chargeshot, 0x27); }
        o->phase = SZO_JUMP; o->timer = 0; o->vy = -0x300;
        o->vx = o->aux & SZA_LIFT ? way == 0 ? 102 : way == 2 ? -102 : 0 : 0;
        return;
    }
    case SZO_JUMP:
        en_hold(o, 4); o->x += o->vx; sh_fall7(o);
        if (px(o->y) > 224) { o->fate = 2; return; }
        if (o->vy > 0 && sh_under7(o, 0, 15)) { sh_zland7(o); o->phase = SZO_LAND; o->timer = 0; o->vx = 0; return; }
        break;
    case SZO_LAND:
        en_hold(o, 3);
        if (t >= 10) { en_face_player(o); o->aux = (o->aux & ~(SZA_FAST | SZA_OLD)) | (rnd(o) & 1 ? SZA_FAST : 0); o->phase = SZO_WALK; o->timer = 0; return; }
        break;
    case SZO_WALK: {
        const int d = sh_dir7(o), c = t / 10 % 4;
        en_hold(o, look + (c == 3 ? 1 : c));
        if ((o->aux & SZA_OLD || t > 100) && rnd(o) == 7 && !(o->aux & SZA_NOHEAD)) { o->aux |= SZA_NOHEAD; child_as(o, T_SH_PART7, px(o->x), px(o->y), o->right, SZP_HEAD); }
        if ((o->aux & SZA_OLD || t > 100) && rnd(o) == 9 && (t & 1) && !(o->aux & SZA_NOHAND)) { o->aux |= SZA_NOHAND; child_as(o, T_SH_PART7, px(o->x), px(o->y), o->right, SZP_HAND); }
        o->x += (o->aux & SZA_FAST ? 282 : 179) * d;
        if (o->right ? solid7(o, 8, -5) || solid7(o, 8, 11) : solid7(o, -9, -5) || solid7(o, -9, 11)) {
            o->x -= (o->aux & SZA_FAST ? 282 : 179) * d;
            if ((sh_foe_x7() - px(o->x)) * d > 0) { o->phase = SZO_SINK; o->timer = 0; return; }   /* (he is beyond it) */
            o->right = !o->right;
        }
        if (!sh_under7(o, -8, 15) && !sh_under7(o, 8, 15)) {
            sh_fall7(o);
            if (px(o->y) > 224) { o->fate = 2; return; }
            if (o->vy > 0 && (sh_under7(o, -8, 15) || sh_under7(o, 8, 15))) sh_zland7(o);
        } else if (o->aux & SZA_OLD && rnd(o) % 15 == 0) { o->phase = SZO_SINK; o->timer = 0; return; }
        if (t >= 239) { o->aux |= SZA_OLD; o->timer = 200; return; }
        break;
    }
    default: {
        const int c = SEQ7(sink, t);
        en_hold(o, look + (c < 0 ? 9 : c)); o->hidden = c < 0 && (t & 3) < 2;
        if (t >= 140) { o->fate = 2; return; }
    }
    }
    ++o->timer;
}
/* smoke (46FF00); its head flying off (470278): one leap, then it bursts; its head, its hand falling (4700F4) */
static void ai_sh_part7(Obj *o)
{
    harmless(o);
    if (o->phase == SZP_SMOKE) { en_hold(o, 3 + o->timer / 3); if (++o->timer >= 12) { o->fate = 2; o->hidden = 1; } return; }
    const int dx = o->phase == SZP_HAND ? o->right ? -3 : 3 : o->right ? 9 : -9, foot = o->phase == SZP_HAND ? 10 : 2;
    en_hold(o, o->phase == SZP_FLY ? 0 : o->phase == SZP_HEAD ? 1 : 2);
    o->hidden = (o->timer & 3) >= 2;
    if (o->phase == SZP_FLY) {
        o->x += o->vx;
        if (solid7(o, dx + (o->vx > 0 ? 8 : -8), -6) || solid7(o, dx + (o->vx > 0 ? 8 : -8), 0)) { o->x += dx * 256; o->y -= 8 * 256; SFX7(explosion, 0x27); o->fate = 5; return; }
    }
    sh_fall7(o);
    if (px(o->y) > 232) { o->fate = 2; return; }
    if (o->vy > 0 && solid7(o, dx, foot)) {
        sh_land7(o, foot);
        if (o->phase == SZP_FLY) {
            if (o->aux++) { o->x += dx * 256; o->y -= 8 * 256; SFX7(explosion, 0x27); o->fate = 5; return; }
            o->vy = -0x300;
        }
    }
    if (++o->timer > 90 && o->phase != SZP_FLY) o->fate = 2;
    if (o->timer > 250) o->timer = 0;
}
/* The graveyard (TZombieSetter $46FC48): every second, with fewer than two zombies about, one more out of the ground, or from behind the stones, at the place he is by or
 * at one beside that, not twice the same. The laughing crow at the way in and the coffins have four rows of colours, MM6 has two for them: here the dead wait
 * until the crow is out of the picture. */
static void sh_setter7(int k)
{
    static const uint8_t bone[2][3] = {{0x0F, 0x1A, 0x27}, {0x0F, 0x00, 0x30}};
    static const struct { uint8_t x, y, stones; } at[9] = {{55, 65, 0}, {59, 61, 1}, {61, 63, 0}, {65, 61, 0}, {71, 61, 0}, {76, 63, 0}, {77, 61, 1}, {84, 63, 0}, {87, 63, 0}};
    const int p = R(O_XPAGE);
    if (p < 1 || p > 3 || CAM_X < 256 || !pl_alive() || R(O_TYPE) == 3) { SH(SH_SETT) = 0; return; }
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) if (en_slot_kind(s) == T_SH_KYORON7) { SH(SH_SETT) = 0; return; }
    put_colours(0x0379, bone[0]); put_colours(0x037D, bone[1]);
    if (++SH(SH_SETT) < 61) return;
    SH(SH_SETT) = 1;
    int n = 0, i = 0;
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) n += en_slot_kind(s) == T_SH_ZOMBIE7 || (en_slot_kind(s) == T_SH_COFFIN7 && R(O_PHASE + s) != SCO_EMPTY);
    if (n >= 2) return;
    const int x = (p - 1) * 256 + R(O_X) - 16 + 48 * 16;   /* (his picture's, in the map) */
    for (int q = 0; q < 8; ++q) if (x >= at[q].x * 16 && x <= at[q + 1].x * 16 + 48) i = q;
    if (x > at[8].x * 16) i = 8;
    i += (R(0xE1) ^ R(0xE3) ^ R(0xF3)) % 3 - 1;
    if (i < 0) i = 0; else if (i > 8) i = 8;
    if (SH(SH_SPOT) == i + 1) return;
    const int zx = 256 + at[i].x * 16 - 48 * 16 + 24, zy = at[i].y * 16 - 56 * 16 + 16 + 29 + 16 * at[i].stones;
    const int s = en_spawn(k, at[i].stones ? T_SH_ZOMBIE7 : T_SH_COFFIN7, zx, zy, sh_foe_x7() > zx);
    if (s < 0) return;
    W(O_PHASE + s, at[i].stones ? SZO_BEHIND : SCO_RISE); W(O_AUX + s, !at[i].stones);
    SH(SH_SPOT) = (uint8_t)(i + 1);
}

/* The moon (TMoon $47109C) over the gate and over the wall walk: its picture is its step. It runs in the stage's tick (sh_moon7), the object only shows it. */
static void ai_sh_moon7(Obj *o)
{
    sh_held7();
    const int p = px(o->x) >> 8, step = SH(SH_MOON);
    harmless(o); o->right = 0;
    if (p && (R(O_XPAGE) < 34 || R(O_XPAGE) > 36)) { o->fate = 2; o->hidden = 1; return; }
    o->hidden = !step; en_hold(o, step > 9 ? 9 : step);
    if (!p) { o->x = 186 * 256; o->y = 60 * 256; return; }
    const int at = CAM_X - 34 * 256;                     /* ($4711C5: it stays behind, from the picture's right to its left) */
    o->x = (CAM_X + 208 - at * 160 / 512) * 256; o->y = 60 * 256;
}
static void sh_moon7(int k)
{
    const int p = R(O_XPAGE);
    int t = SH(SH_MOONT) | SH(SH_MOONTH) << 8;
    if (p && (p < 34 || p > 36)) return;
    int there = 0;
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) there |= en_slot_kind(s) == T_SH_MOON7;
    if (!there && !R(0x58)) en_spawn(k, T_SH_MOON7, p ? CAM_X + 128 : 186, 60, 0);
    if (!p) {                                            /* its light grows as it comes out; he waits */
        if (SH(SH_MOON) >= 10 || !pl_alive() || R(O_TYPE) == 3) return;
        if (!SH(SH_MOON)) { SH(SH_MOON) = 1; t = 0; }
        else if (SH(SH_MOON) < 9) { if (++t >= 8) { t = 0; ++SH(SH_MOON); if (SH(SH_DARK)) --SH(SH_DARK); } }
        else { if (SH(SH_DARK) && t % 8 == 7) --SH(SH_DARK); if (++t >= 30) SH(SH_MOON) = 10; }   /* ($471147: one more with every picture until all is light, the last one too) */
        MM6_EACH_PLAYER if (pl_alive()) sh_hold7(SH(SH_MOON) == 10);
    } else if (SH(SH_CLOUDS)) {                          /* 960 frames bright, over in 64, 480 dark, back in 64 */
        if (SH(SH_MOON) == 9) { if (++t >= 960) { t = 0; SH(SH_MOON) = 8; } }
        else if (++t >= 8) { t = 0; if (SH(SH_DARK) < 16) ++SH(SH_DARK); if (!--SH(SH_MOON)) SH(SH_CLOUDS) = 0; }
    } else if (!SH(SH_MOON)) { if (++t >= 480) { t = 0; SH(SH_MOON) = 1; } }
    else if (++t >= 8) { t = 0; if (SH(SH_DARK)) --SH(SH_DARK); if (++SH(SH_MOON) >= 9) { SH(SH_MOON) = 9; SH(SH_CLOUDS) = 1; } }
    SH(SH_MOONT) = (uint8_t)t; SH(SH_MOONTH) = (uint8_t)(t >> 8);
}

/* The were-knight (TGiriamu $4738F0), on one wheel: goes 85 px to either side of its place; sees him within 85 px and as high as itself, and rides at him, hops over what is in
 * its way, and turns when he is behind it. Those on the wall walk (SGI_MOON) are wolves while the moon is out: 24 hits, leaps at him; when the clouds come
 * they change back. aux: GI_*; its home's distance needs its place: placed at the start. */
enum { SGW_WALK, SGW_HOP, SGW_AIR, SGW_DOWN, SGW_SEE, SGW_CHANGE, SGW_WOLF, SGW_CROUCH, SGW_LEAP, SGW_PAUSE, SGW_BACK, SGW_NOTE = C7_SHOT };
enum { SGI_MODE = 3, SGI_MOON = 4, SGI_SEEN = 8, SGI_ROUND = 0x70, SGI_SLOW = 0x80 };   /* SGI_MODE: 0 its round, 1 back to it, 2 after him, 3 wolf */
static void sh_gturn7(Obj *o) { o->right = !o->right; o->x += 7 * 256 * sh_dir7(o); }
static int sh_ghome7(const Obj *o)                       /* its place's x: the nearest of its kind in the list */
{
    const int s = mm6x_x9_stage(o->stage);
    int best = px(o->x), d = 1 << 20;
    for (int i = 0; i < s_st[s].def.nobj; ++i) {
        const Mm2Obj *b = &s_st[s].obj[i];
        const int x = b->screen * 256 + b->x;
        if (b->type == T_SH_GIRIAMU7 && abs(x - px(o->x)) < d && abs(b->y - px(o->y)) < 100) { best = x; d = abs(x - best); d = abs(x - px(o->x)); }
    }
    return best;
}
static void ai_sh_giriamu7(Obj *o)
{
    static const uint8_t ride[3] = {0x0F, 0x30, 0x26};
    static const uint8_t change[][2] = {{4, 60}, {2, 5}, {0, 5}, {5, 5}, {6, 5}, {7, 5}}, back[][2] = {{8, 60}, {7, 5}, {6, 5}, {5, 5}, {4, 60}};
    static const uint8_t prowl[][2] = {{8, 40}, {9, 7}, {10, 7}, {9, 7}};
    if (o->phase == SGW_NOTE) { harmless(o); en_hold(o, 12 + o->timer / 4); if (++o->timer >= 8) { o->fate = 2; o->hidden = 1; } return; }
    const int light = 16 - SH(SH_DARK), first = !o->phase && !o->timer && !o->vx;
    if (first) {
        const int i = placed(o), par = i < 0 ? 0 : param(o, i);
        o->aux = par & 4 ? SGI_MOON : 0;
        o->right = sh_foe_x7() >= px(o->x) - 16;
        o->x += (o->right ? -3 : 2) * 256;
        while (open7(o, 0, 19) && px(o->y) < 224) o->y += 256;
        o->vx = 1;
        if (o->aux & SGI_MOON && light == 16) { o->aux |= 3; o->phase = SGW_WOLF; o->timer = 0; o->hp = 24; }
    }
    if (o->phase == SGW_CHANGE || o->phase == SGW_BACK) harmless(o); else if (o->phase >= SGW_WOLF) box(o, 1, 2, 36, 23); else box(o, 1, 2, 23, 40);
    if (o->phase != SGW_CHANGE && o->phase != SGW_BACK && en_take_hits(o) == 2) return;
    if (px(o->x) >> 8 >= 34) sh_dim7(0x0379, ride);
    const int d = sh_dir7(o), t = o->timer, floor_ = solid7(o, -4 * d, 19) || solid7(o, 4 * d, 19);
    if ((o->aux & SGI_MODE) == 3) {                       /* the wolf */
        if (light < 16 && o->phase != SGW_LEAP && o->phase != SGW_BACK) { o->phase = SGW_BACK; o->timer = 0; }
        switch (o->phase) {
        case SGW_WOLF: {
            const int c = SEQ7(prowl, t);
            en_hold(o, c < 0 ? 9 : c);
            if (t == 1) {                                /* (from the second round on one time in three, at the fifth for sure) */
                const int n = (o->aux & SGI_ROUND) >> 4;
                if (n >= 5 || (n >= 1 && rnd(o) % 3 == 0)) { o->phase = SGW_CROUCH; o->timer = 0; o->aux &= ~SGI_ROUND; o->right = sh_foe_x7() > px(o->x); return; }
                o->timer += rnd(o) % 5;
            }
            if (t >= 60) { o->timer = 1; o->aux = (o->aux & ~SGI_ROUND) | (((o->aux >> 4 & 7) + 1) & 7) << 4; return; }
            break;
        }
        case SGW_CROUCH: en_hold(o, 7); if (t >= 3) { o->phase = SGW_LEAP; o->timer = 0; o->vy = -0x500; return; } break;
        case SGW_LEAP:
            en_hold(o, 11);
            o->x += 358 * d;
            if (o->right ? solid7(o, 19, 2) || solid7(o, 19, 18) : solid7(o, -20, 2) || solid7(o, -20, 18)) o->x -= 358 * d;
            sh_fall7(o);
            if (px(o->y) > 230) { o->fate = 2; return; }
            if (o->vy > 0 && (solid7(o, -12, 19) || solid7(o, 2, 19) || solid7(o, 14, 19))) { sh_land7(o, 19); o->phase = SGW_PAUSE; o->timer = 0; return; }
            break;
        case SGW_PAUSE:
            en_hold(o, t < 4 ? 7 : 8);
            if (t == 5) o->right = sh_foe_x7() > px(o->x);
            if (t < 24) break;
            if (abs(sh_foe_x7() - px(o->x)) >= 80) { o->phase = SGW_CROUCH; o->timer = 4; } else { o->phase = SGW_WOLF; o->timer = 1; }
            return;
        default: {
            const int c = SEQ7(back, t);
            en_hold(o, c < 0 ? 4 : c);
            if (c < 0) { o->phase = SGW_WALK; o->timer = 0; o->hp = 2; o->aux = SGI_MOON | 1; return; }
        }
        }
        ++o->timer;
        return;
    }
    if (o->phase == SGW_CHANGE) {
        const int c = SEQ7(change, t);
        en_hold(o, c < 0 ? 7 : c);
        if (c < 0) { o->phase = SGW_WOLF; o->timer = 0; o->hp = 24; o->aux = SGI_MOON | 3; return; }
        ++o->timer;
        return;
    }
    if (o->aux & SGI_MOON && light > 12 && o->phase == SGW_WALK && floor_) {
        const int s = child(o, px(o->x) + 11 * d, px(o->y) - 20, o->right, SGW_NOTE); (void)s;
        o->phase = SGW_CHANGE; o->timer = 0; harmless(o);
        return;
    }
    int hit = 0, mode = o->aux & SGI_MODE;
    const int fast = mode == 2 && abs(sh_foe_x7() - px(o->x)) <= 48 && o->phase == SGW_WALK, v = o->phase == SGW_HOP || o->phase == SGW_DOWN || o->phase == SGW_SEE ? 0 : mode != 2 ? 256 : fast ? 435 : 333;
    if (v) {
        o->x += v * d;
        if (solid7(o, 6 * d, -12) || solid7(o, 6 * d, 4)) { o->x -= v * d; hit = 1; }
    }
    if (o->phase == SGW_AIR || !floor_) {
        sh_fall7(o);
        if (px(o->y) > 230) { o->fate = 2; return; }
        if (o->vy > 0 && (solid7(o, -8 * d, 19) || solid7(o, 0, 19))) { sh_land7(o, 19); if (o->phase == SGW_AIR) { o->phase = SGW_DOWN; o->timer = 0; } }
    }
    switch (o->phase) {
    case SGW_WALK: en_hold(o, o->timer / 6 & 1); o->timer = (o->timer + (v > 256 ? 2 : 1)) % 12; break;
    case SGW_HOP: en_hold(o, 2); if (t >= 4) { o->phase = SGW_AIR; o->timer = 0; o->vy = -0x500; return; } ++o->timer; return;
    case SGW_AIR: en_hold(o, 2); return;
    case SGW_DOWN: en_hold(o, 2); if (t >= 4) { o->phase = SGW_WALK; o->timer = 0; return; } ++o->timer; return;
    default: en_hold(o, 4); if (t >= 29) { o->phase = SGW_WALK; o->timer = 0; return; } ++o->timer; return;
    }
    const int home = sh_ghome7(o), off = px(o->x) - home, edge = !solid7(o, 5 * d, 19) && floor_, he = (sh_foe_x7() - px(o->x)) * d;
    if (mode == 0) {
        if (abs(off) >= 85 || edge || hit) { if (off * d > 0) sh_gturn7(o); mode = 1; }
        else if (!(o->aux & SGI_SEEN) && sh_near7(o, 85) && abs(his_y7() - (px(o->y) - 28)) <= 48) {
            mode = 2; o->aux |= SGI_SEEN; o->phase = SGW_SEE; o->timer = 0;
            child(o, px(o->x) + 11 * d, px(o->y) - 20, o->right, SGW_NOTE);
        }
    } else if (mode == 2) {
        if (he < 0) { sh_gturn7(o); mode = 1; }
        else if (hit) { o->phase = SGW_HOP; o->timer = 0; }
    } else {
        if (off * d >= 16) { if (he < 0 && !R(0xA2)) sh_gturn7(o); mode = o->aux & SGI_SEEN ? 2 : 0; }
        else if (hit) { o->phase = SGW_HOP; o->timer = 0; }
    }
    o->aux = (o->aux & ~SGI_MODE) | mode;
}

/* The blade thrower (TRagger $4705AC): up in a dark window until he is under it; falls down, throws its blade round him, catches it, leaps to one side, the
 * next time to the other. Its colours are dark while none in the picture is awake. aux: bit 0 which way it leapt */
enum { SRA_SLEEP, SRA_FALL, SRA_RISE, SRA_THROW, SRA_WAIT, SRA_CAUGHT, SRA_UP, SRA_LEAP, SRA_OUT = C7_SHOT, SRA_IN };
static void ai_sh_ragger7(Obj *o)
{
    static const uint8_t rise[][2] = {{2, 60}, {3, 5}, {4, 5}, {5, 13}, {6, 5}}, thr[][2] = {{7, 30}, {8, 5}, {9, 5}, {10, 5}};
    static const uint8_t light[2][3] = {{0x0F, 0x30, 0x2B}, {0x0F, 0x30, 0x27}}, dark[2][3] = {{0x0F, 0x00, 0x09}, {0x0F, 0x00, 0x07}};
    const int d = sh_dir7(o), t = o->timer;
    if (o->phase >= SRA_OUT) {                            /* its blade ($470CB4): 64 px straight out, turns in the air and comes back; nothing stops it. vx: eighths, vy: fortieths of a px; aux: where it began */
        const int up = o->timer;
        box(o, 6, 2, 22, 22); W(O_INBOX + o->slot, 0);
        en_hold(o, 12 + (R(0xF3) >> 1 & 3));
        if (en_slot_kind(up) != T_SH_RAGGER7 || R(O_PHASE + up) != SRA_WAIT) { o->fate = 2; return; }
        if (o->phase == SRA_OUT) {
            if (!o->vx) { o->right = !o->right; o->phase = SRA_IN; }
            else if (abs((int8_t)(px(o->x) - o->aux)) >= 64) { --o->vx; ++o->vy; }
        } else { if (o->vx < 20) ++o->vx; if (o->vy < 20) ++o->vy; }
        o->x += o->vx * 32 * sh_dir7(o); o->y += o->vy * 256 / 40;
        return;
    }
    int awake = o->phase != SRA_SLEEP;
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) awake |= en_slot_kind(i) == T_SH_RAGGER7 && R(O_PHASE + i) != SRA_SLEEP;
    put_colours(0x0379, (awake ? light : dark)[0]); put_colours(0x037D, (awake ? light : dark)[1]);
    if (o->phase == SRA_SLEEP) { harmless(o); o->right = 0; en_hold(o, 0); if (sh_near7(o, 32)) { o->phase = SRA_FALL; o->timer = 0; o->vy = 0; } return; }
    box(o, o->phase < SRA_RISE || (o->phase == SRA_RISE && t < 60) ? 6 : 1, 1, 20, 26);
    if (en_take_hits(o) == 2) return;
    switch (o->phase) {
    case SRA_FALL:
        en_hold(o, 2); sh_fall7(o);
        if (px(o->y) > 230) { o->fate = 2; return; }
        if (solid7(o, 0, 12)) { sh_land7(o, 12); o->phase = SRA_RISE; o->timer = 0; return; }
        break;
    case SRA_RISE: { const int c = SEQ7(rise, t); en_hold(o, c < 0 ? 6 : c); if (c < 0) { o->phase = SRA_THROW; o->timer = 0; return; } break; }
    case SRA_THROW: {
        const int c = SEQ7(thr, t);
        en_hold(o, c < 0 ? 10 : c);
        if (t == 29) en_face_player(o);
        if (t < 40) break;
        const int s = child(o, px(o->x) + (o->right ? 8 : -16), px(o->y) - 3, o->right, SRA_OUT);
        if (s >= 0) { en_set_speed(s, 15, -15); W(O_AUX + s, (px(o->x) + (o->right ? 8 : -16)) & 255); W(O_TIMER + s, o->slot); }
        SFX7(spin, 0x23);
        o->phase = SRA_WAIT; o->timer = 0;
        return;
    }
    case SRA_WAIT: {
        int there = 0;
        en_hold(o, t < 5 ? 10 : 11);
        for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) {
            if (en_slot_kind(i) != T_SH_RAGGER7 || R(O_PHASE + i) < SRA_OUT || R(O_TIMER + i) != o->slot) continue;
            there = 1;
            if (R(O_PHASE + i) == SRA_IN && abs(px(en_get_x(i)) - px(o->x)) <= 8) { W(O_TYPE + i, 0); W(O_INDEX + i, 0xFF); there = 2; }
        }
        if (there != 1 && t > 5) { if (there) { SFX7(armreturn, 0x27); } o->phase = SRA_CAUGHT; o->timer = 0; return; }   /* (or it was lost) */
        if (t > 200) o->timer = 199;
        break;
    }
    case SRA_CAUGHT: en_hold(o, 9); if (t >= 29) { o->phase = SRA_UP; o->timer = 0; return; } break;
    case SRA_UP: en_hold(o, 4); if (t >= 4) { o->phase = SRA_LEAP; o->timer = 0; o->vy = -0x400; o->right = o->aux & 1; o->aux ^= 1; return; } break;
    default:
        en_hold(o, o->vy < 0 ? 5 : 6);
        o->x += 435 * d;
        if (o->right ? solid7(o, 8, -11) || solid7(o, 8, 5) : solid7(o, -9, -11) || solid7(o, -9, 5)) o->x -= 435 * d;
        sh_fall7(o);
        if (px(o->y) > 230) { o->fate = 2; return; }
        if (o->vy > 0 && solid7(o, 0, 7)) { o->y += 5 * 256; sh_land7(o, 12); SFX7(etyakuti, 0x26); o->phase = SRA_THROW; o->timer = 0; return; }
    }
    ++o->timer;
}

/* The press (TPress $4717D0) with the bats' sign: with him within 56 px it shakes for half a second and falls; who stands under it is hurt (4) and pushed out; it lies a
 * second, then goes up at a px a frame, and he can ride on it. aux: the height of its place. */
enum { SPR_UP = 1, SPR_SHAKE, SPR_FALL, SPR_LIE, SPR_RISE };
static void ai_sh_press7(Obj *o)
{
    if (!o->phase) { o->phase = SPR_UP; o->aux = px(o->y); o->timer = 0; o->vy = 0; }
    const int ride = en_rider(o), t = o->timer;
    const int32_t x0 = o->x, y0 = o->y;
    int in = 0;
    MM6_EACH_PLAYER {                                    /* he is where it comes down: hurt and pushed out, and it is not solid (MM6 would push him into the floor) */
        int x, y;
        en_player_pos(&x, &y);
        if (!pl_alive() || o->phase < SPR_FALL || o->phase > SPR_RISE || abs(x - px(o->x)) >= 32 + 8 || y <= px(o->y) - 8 || (o->phase != SPR_FALL && y - HEAD >= px(o->y) + 13)) continue;
        in = 1; if (y - HEAD < px(o->y) + 13) en_push_player(o->stage, x < px(o->x) ? -0x400 : 0x400);
    }
    W(O_INBOX + o->slot, 0); en_hold(o, R(0xF3) & 1);
    if (in) box(o, 6, 4, 64, 23); else solid_box(o, 0x50, 64, 23);
    switch (o->phase) {
    case SPR_UP: if (sh_near7(o, 56)) { o->phase = SPR_SHAKE; o->timer = 0; } return;
    case SPR_SHAKE: o->x += (t & 3) < 2 ? 256 : -256; if (t >= 29) { o->phase = SPR_FALL; o->timer = 0; o->x = (px(o->x) & ~15) * 256; o->vy = 0; return; } break;
    case SPR_FALL:
        sh_fall7(o);
        if (solid7(o, 0, 11)) { sh_land7(o, 11); o->phase = SPR_LIE; o->timer = 0; sh_quake7(60, 0); SFX7(eq, 0x26); return; }
        break;
    case SPR_LIE: if (t >= 60) { o->phase = SPR_RISE; return; } break;
    default:
        SFX7(lift, 0x31); o->y -= 256;
        if (px(o->y) <= o->aux) { o->y = o->aux * 256; o->phase = SPR_UP; o->timer = 0; }
    }
    en_carry(o, ride, x0, y0);
    ++o->timer;
}
/* ---- the pumpkin (TVan $471F58) ------------------------------------------------ */
/* In the hall: comes down as he is in, hops twice and leaps at him, opens its mouth and spits three seeds, or rises on its flame and lets seeds rain. Two things
 * can be hurt, each with 24 hits: its eyes (an open mouth has none), and the inside of its mouth. Without eyes it rushes into the right wall and breaks it: the way
 * on; without a mouth it falls through the floor's left half: the way to the cellar. phase: SVN_*, aux: hops. The seeds and its flame: TVanAt $473394, TVanAtRandom $4736AC. */
enum { SVN_INIT, SVN_IN, SVN_GLOW, SVN_HOP, SVN_REST, SVN_OPEN, SVN_SPIT, SVN_FLY, SVN_DROP, SVN_CLOSE, SVN_LOST, SVN_FALL, SVN_SHUT, SVN_TURN, SVN_LEAVE, SVN_SINK, SVN_END, SVN_RUSH, SVN_STUCK };
enum { SVA_FLAME = 1, SVA_SEED, SVA_RAIN, SVA_BOUNCE, SVA_BOOM };
enum { HALL7 = 14 };
static void sh_boom7(const Obj *o, int x, int y) { child_as(o, T_SH_VANAT7, x, y, 0, SVA_BOOM); SFX7(explosion, 0x27); }
static void sh_vbooms7(Obj *o, int every) { if (R(0xF3) % every == 0) sh_boom7(o, px(o->x) - 16 + (R(0xE3) * 48 >> 8), px(o->y) - 28 + (R(0xE4) * 64 >> 8)); }
/* a shot of his in the box x0-x1, y0-y1 about it, or going to be in this frame */
static int sh_shot_in7(const Obj *o, int x0, int x1, int y0, int y1)
{
    for (int i = 1; i < FIRST_SLOT; ++i) {
        if (!R(O_TYPE + i) || !R(O_CLASS + i) || R(O_YPAGE + i)) continue;
        const int x = px(en_get_x(i)) - px(o->x), y = px(en_get_y(i)) - px(o->y);
        if (x >= x0 && x <= x1 && y >= y0 - 5 && y <= y1 + 5) return 1;
    }
    return 0;
}
/* one fired so close that it met the shell in its first frame (class 6 has just turned it away at the edge, $90D6): in that box all the same? It counts as a hit then */
static int sh_met7(Obj *o, int x0, int x1, int y0, int y1)
{
    if (!R(O_INBOX + o->slot) || R(O_CLASS + o->slot) >> 4 != 6) return 0;
    for (int i = 1; i < FIRST_SLOT; ++i) {
        if (!R(O_TYPE + i) || R(O_CLASS + i) || R(O_YPAGE + i)) continue;
        const int x = px(en_get_x(i)) - px(o->x), y = px(en_get_y(i)) - px(o->y);
        if (x < x0 || x > x1 || y < y0 - 5 || y > y1 + 5 || abs(x) < 38) continue;
        W(O_TYPE + i, 0); W(0x03FC + i, 0xFF); W(O_CLASS + o->slot, 0x14);
        return 1;
    }
    return 0;
}
static void sh_vcell7(Obj *o, int c) { const int f = c < 5 ? c : c - 2; en_hold(o, f + (R(0xF3) & 1) * 14); }
static int sh_vland7(Obj *o)                             /* down; 1: it has landed, the hall shakes */
{
    sh_fall7(o);
    if (o->vy < 0 || !solid7(o, 0, 32)) return 0;
    sh_land7(o, 32); sh_quake7(20, 0); SFX7(eq, 0x26);
    return 1;
}
static void sh_vhop7(Obj *o, int n)                      /* its nth leap: 0, 1 half a hop, 2 at him */
{
    static const int16_t up[3] = {-0x500, -0x500, -0x680};
    if (n != 1) o->right = sh_foe_x7() > px(o->x);
    o->vx = n < 2 ? 179 * sh_dir7(o) : (sh_foe_x7() - px(o->x)) * 256 / 52;
    o->vy = up[n]; o->aux = n;
}
static void sh_vwalls7(Obj *o)
{
    o->x += o->vx;
    if (solid7(o, 40, -2)) { o->x = (((px(o->x) + 40) & ~15) - 40) * 256; o->vx = -abs(o->vx); }
    else if (solid7(o, -41, -2)) { o->x = (((px(o->x) - 41) & ~15) + 16 + 41) * 256; o->vx = 0; }
}
static void ai_sh_van7(Obj *o)
{
    static const uint8_t open_[][2] = {{1, 7}, {2, 7}, {3, 20}, {4, 7}}, spit[][2] = {{14, 30}, {15, 15}, {14, 2}, {15, 15}, {14, 2}, {15, 30}};
    static const uint8_t close_[][2] = {{4, 7}, {3, 20}, {2, 7}, {1, 7}, {0, 60}}, shut[][2] = {{7, 30}, {4, 7}, {3, 20}, {2, 7}, {1, 7}};
    static const uint8_t hue[2][3] = {{0x05, 0x15, 0x27}, {0x1A, 0x2A, 0x30}}, eyes[3] = {0x32, 0x15, 0x27}, all[3] = {0x32, 0x32, 0x32};
    const int x0 = HALL7 * 256, t = o->timer;
    int cell = 0;
    if (SH(SH_HALL)) { o->fate = 2; o->hidden = 1; return; }
    if (o->phase == SVN_INIT) {
        harmless(o); o->hidden = 1; o->timer = 0;
        if (R(0x57) != HALL7 || R(0x56) || R(0x58) || R(O_XPAGE) != HALL7 || R(O_X) < 0x28 || !pl_alive() || R(O_TYPE) == 3) return;
        SH(SH_EYES) = 24; SH(SH_FLASH) = 0;
        o->phase = SVN_IN; o->x = (x0 + 192) * 256; o->y = 4 * 256; o->vy = 0; o->right = 0;
        child_as(o, T_SH_VANAT7, px(o->x), px(o->y), 0, SVA_FLAME);
        return;
    }
    /* what is hit: the eyes while it is shut (cells 0-3), from the front; the open mouth */
    if (o->phase >= SVN_LOST) harmless(o);
    else {
        const int shut_ = (o->phase == SVN_OPEN && t < 34) || (o->phase == SVN_CLOSE && t >= 7) || o->phase < SVN_OPEN, open = !shut_;
        const int x1 = shut_ && !o->right ? 8 : 64, x2 = shut_ && o->right ? -9 : -64, y1 = shut_ ? -19 : -26, y2 = shut_ ? -6 : 0;
        sh_met7(o, x2, x1, y1, y2);
        const int at = sh_shot_in7(o, x2, x1, y1, y2);
        box(o, at ? 1 : 6, 4, 80, 64);
        const int hp = o->hp;
        if (!open) o->hp = SH(SH_EYES);
        const int r = en_take_hits(o);
        if (!open) { SH(SH_EYES) = r == 2 ? 0 : o->hp; o->hp = hp; }
        if (r) SH(SH_FLASH) = open ? 0x87 : 7;
        if (r == 2) { o->fate = 0; if (open) o->hp = 1; o->phase = SVN_LOST; o->timer = 0; o->aux = open; o->vx = o->vy = 0; harmless(o); return; }
        o->hidden = 0;
    }
    const int f = SH(SH_FLASH) & 0x7F, whole = SH(SH_FLASH) & 0x80;
    put_colours(0x0379, !f ? hue[0] : whole ? all : eyes); put_colours(0x037D, f && whole ? all : hue[1]);
    if (f) --SH(SH_FLASH);
    switch (o->phase) {
    case SVN_IN: if (sh_vland7(o)) { if (!o->aux) { o->aux = 1; o->vy = -0x500; } else { o->phase = SVN_GLOW; o->timer = 0; } } break;
    case SVN_GLOW:
        if (t == 30) SH(SH_FLASH) = 7;
        if (t >= 60) { o->phase = SVN_HOP; o->timer = 0; sh_vhop7(o, 0); return; }
        break;
    case SVN_HOP: sh_vwalls7(o); if (sh_vland7(o)) { if (o->aux < 2) sh_vhop7(o, o->aux + 1); else { o->phase = SVN_REST; o->timer = 0; o->vx = 0; return; } } break;
    case SVN_REST:
        if (t == 27) o->right = sh_foe_x7() > px(o->x);
        if (t >= 57) { o->phase = SVN_OPEN; o->timer = 0; return; }
        break;
    case SVN_OPEN:
        cell = SEQ7(open_, t); if (cell < 0) cell = 7;
        if (t >= 41 + 57) { o->phase = rnd(o) & 1 ? SVN_SPIT : SVN_FLY; o->timer = 0; }
        break;
    case SVN_SPIT: {
        cell = SEQ7(spit, t); if (cell < 0) cell = 7;
        if (t == 30 || t == 47 || t == 64) {
            const int n = (t - 30) / 17, s = child_as(o, T_SH_VANAT7, px(o->x) + 7 * sh_dir7(o) + 8, px(o->y) - 7, 0, SVA_SEED);
            if (s >= 0) en_set_speed(s, (n == 1 ? 768 : 756) * sh_dir7(o), (n - 1) * 133);
            SFX7(generalea, 0x23);
        }
        if (t >= 94 + 30) { o->phase = SVN_CLOSE; o->timer = 0; return; }
        break;
    }
    case SVN_FLY:
        cell = 7 + t / 6 % 7; o->y -= 77;
        if (R(0xF3) % 14 == 0) child_as(o, T_SH_VANAT7, px(o->x) - 28 + (R(0xE3) * 60 >> 8), px(o->y) - 28, R(0xE4) & 1, SVA_RAIN);
        if (t >= 126) { o->phase = SVN_DROP; o->timer = 0; o->vy = 0; o->aux = 0; return; }
        break;
    case SVN_DROP:
        cell = 7;
        if (!o->aux) { if (sh_vland7(o)) { o->aux = 1; o->timer = 0; } return; }
        if (t >= 30) { o->phase = SVN_CLOSE; o->timer = 0; return; }
        break;
    case SVN_CLOSE: cell = SEQ7(close_, t); if (cell < 0) { cell = 0; o->phase = SVN_HOP; o->timer = 0; sh_vhop7(o, 0); } break;
    /* it has lost its eyes (aux 0) or its mouth (aux 1) */
    case SVN_LOST: cell = o->aux ? 7 : 0; sh_vbooms7(o, 9); if (t >= 180) { o->phase = SVN_FALL; o->timer = 0; o->vy = 0; return; } break;
    case SVN_FALL: cell = o->aux ? 7 : 0; sh_vbooms7(o, 9); if (sh_vland7(o)) { o->phase = o->aux ? SVN_SHUT : SVN_TURN; o->timer = 0; return; } break;
    case SVN_SHUT:
        cell = SEQ7(shut, t); if (cell < 0) cell = 0;
        sh_vbooms7(o, t < 100 ? 9 : 12);
        if (t >= 71 + 30) { o->phase = SVN_LEAVE; o->timer = 0; o->right = px(o->x) < x0 + 88; o->vx = (x0 + 64 - px(o->x)) * 256 / 60; return; }
        break;
    case SVN_LEAVE:                                      /* over to the left end, shaking, and down through the floor */
        o->x += o->vx; o->y -= 256;
        if (R(0xF3) % 12 == 0) { sh_vbooms7(o, 12); o->y += 512; }
        if (R(0xF3) % 15 == 0) SH(SH_FLASH) = 7;
        if (t >= 59) { o->phase = SVN_SINK; o->timer = 0; o->vy = 0; return; }
        break;
    case SVN_SINK: sh_vbooms7(o, 12); if (sh_vland7(o)) { o->phase = SVN_END; o->timer = 0; return; } break;
    case SVN_END:
        sh_vbooms7(o, t < 30 ? 12 : 18); o->hidden = t >= 30 && (R(0xF3) & 3) >= 2;
        if (t >= 60) {
            for (int i = 0; i < 4; ++i) for (int q = 0; q < 2; ++q) sh_boom7(o, x0 + 40 + 16 * i, 208 + 16 * q);
            SFX7(d6s2, 0x27); SH(SH_HALL) = 1; sram()[MINI_DONE] = 1; o->fate = 1;
            return;
        }
        break;
    case SVN_TURN: sh_vbooms7(o, 9); if (t >= 30) { o->phase = SVN_RUSH; o->timer = 0; o->vx = 0; o->right = 1; return; } break;
    case SVN_RUSH:                                       /* into the right wall */
        sh_vbooms7(o, 9); o->x += o->vx; if (o->vx < 0x500) o->vx += 0x40;
        if (R(0xF3) % 15 == 0) SH(SH_FLASH) = 7;
        if (solid7(o, 40, -2)) { o->x = (((px(o->x) + 40) & ~15) - 40) * 256; o->phase = SVN_STUCK; o->timer = 0; sh_quake7(20, 1); SFX7(eq, 0x26); return; }
        break;
    default:
        sh_vbooms7(o, t < 30 ? 9 : 18); o->hidden = t >= 30 && (R(0xF3) & 3) >= 2;
        if (t >= 90) {
            for (int i = 0; i < 4; ++i) sh_boom7(o, x0 + 248, 152 + 16 * i);
            SFX7(d6s2, 0x27); SH(SH_HALL) = 2; sram()[MINI_DONE] = 1; o->fate = 1;
            return;
        }
    }
    sh_vcell7(o, cell);
    ++o->timer;
}
static void ai_sh_vanat7(Obj *o)
{
    if (o->phase == SVA_BOOM) { harmless(o); o->hidden = 1; o->fate = 5; return; }
    if (o->phase == SVA_FLAME) {                         /* its flame: with it as long as it is there, seen when it flies ($471E7C) */
        harmless(o); o->hidden = 1;
        int up = -1;
        for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_SH_VAN7) up = i;
        if (up < 0) { o->fate = 2; return; }
        o->x = en_get_x(up); o->y = en_get_y(up); o->right = (R(O_FLAGS + up) & 0x40) != 0;
        if (R(O_PHASE + up) == SVN_FLY || R(O_PHASE + up) == SVN_LEAVE) { o->hidden = 0; en_hold(o, R(0xF3) % 20 / 5); }
        return;
    }
    shot_box(o, 4, 10, 8); en_hold(o, 4);
    if (o->phase == SVA_SEED) { en_move_free(o); if (solid7(o, 0, 0)) o->fate = 2; return; }
    if (o->phase == SVA_RAIN) {                          /* down, and where it lands it leaps to one side */
        o->y += o->vy; if (o->vy < 0x380) o->vy += 0x40;
        if (!solid7(o, 0, 4)) return;
        o->phase = SVA_BOUNCE; o->vy = -0x400; o->vx = (384 + (rnd(o) % 6) * 64) * sh_dir7(o); o->y -= 256;
        return;
    }
    o->x += o->vx; sh_fall7(o);
    if (px(o->y) > 236 || solid7(o, 0, 0)) o->fate = 2;
}
/* the hall's shutter, and what breaks when it is beaten; 1: he is there */
static void sh_hall7(int k, int s)
{
    const int p = R(O_XPAGE), x = R(O_X), y = R(O_Y);
    if (SH(SH_HALL) && !mm6x_group_on(k, SH(SH_HALL) == 1 ? M10_SW_EXIT : M10_SW_GOAL)) mm6_crossover_switch_group(k, SH(SH_HALL) == 1 ? M10_SW_EXIT : M10_SW_GOAL);
    if (!pl_alive() || R(O_YPAGE) || R(0x58) || R(0xF9) || (p != HALL7 && p != HALL7 - 1)) return;
    if (!s_st[s].ok && p == HALL7 && x > 0x60) SH(SH_HALL) = 2;   /* (no enemies: nothing to beat) */
    if (p == HALL7 && x >= 0x20) SH(SH_SHUT) = 1;
    const int near = (p < HALL7 ? x >= 0xD0 : x < 0x20 && !SH(SH_SHUT)) && abs(y - 184) <= 56;
    mini_gate(k, HALL7 - 1, HALL7, 0, 9, near && !(p == HALL7 && x >= 0x20), 0);
}

/* ---- the lift in the shaft (TEvShade $474998, pages 24-27) ---------------------- */
/* He steps on it between two ledges; it quakes, the ledges fall, and it goes up, 0.5 px a frame at first and at the end of each floor, 1 px between. At the two
 * floors with windows it stops until the zombies that climb in are gone. The demake's picture goes up with it; here the rooms change (sh_up7), the lift with him,
 * as MM10's (mm6_e10_wily.h). Its state is the stage's: the objects are lost with every room change. The line he stands on is its picture's top. */
enum { SL_NONE, SL_WAIT, SL_HELD, SL_UP, SL_STOP, SL_DONE };
enum { SLP_LIFT = 1, SLP_PART };
enum { LIFT7 = 24, LIFT_Y7 = 208 };
static int sh_lift_top7(const Obj *o, int dx)
{
    const int p = px(o->x) >> 8;
    if (p < LIFT7 || p > LIFT7 + 3 || !SH(SH_LIFT) || SH(SH_LP) != p || abs((px(o->x) & 255) + dx - 128) > 64) return 0;
    return SH(SH_LY);
}
static void ai_sh_lift7(Obj *o)
{
    sh_held7();
    if (o->phase == SLP_PART) {                          /* a ledge (TEvAsiba $475680) */
        harmless(o); o->right = 0; o->hidden = 0; en_hold(o, 3 + (R(0xF3) & 1) * 4);
        if (o->timer < 3) { ++o->timer; return; }
        sh_fall7(o);
        if (px(o->y) > 236) o->fate = 2;
        return;
    }
    const int ride = en_rider(o);
    const int32_t x0 = o->x, y0 = o->y;
    W(O_INBOX + o->slot, 0);
    if (o->phase != SLP_LIFT || !SH(SH_LIFT)) { o->hidden = 1; o->cls = 0; o->fate = 2; return; }
    o->hidden = 0; o->vx = o->vy = 0;
    o->y = (SH(SH_LY) + 16) * 256 + SH(SH_LF);
    en_hold(o, (SH(SH_LIFT) == SL_UP ? 1 + R(0xF3) / 5 % 2 : 0) + (R(0xF3) & 1) * 4);
    solid_box(o, CLS_ONEWAY, 120, 40);
    en_carry(o, ride, x0, y0);
}
static int sh_lift_slot7(void)
{
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_SH_LIFT7 && R(O_PHASE + i) == SLP_LIFT) return i;
    return -1;
}
/* out at the top, on it or jumping on it */
static int sh_up7(int s)
{
    const int p = R(O_XPAGE);
    (void)s;
    if (p == 8) return R(0x94) == 7 && R(O_X) >= 184 && (int8_t)R(O_VX) <= -2;   /* the ladder in the room above (x 192) hangs over this ledge: he jumps to it (his y speed is there). Not from the ledge's left end: who hops up there fell back at once (issue 48) */
    return p >= LIFT7 && p < LIFT7 + 3 && SH(SH_LIFT) == SL_UP && SH(SH_LP) == p && abs(R(O_X) - 128) <= 72 && SH(SH_LY) - R(O_Y) <= 80;
}
static int sh_dead7(void) { int n = 0; for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) n += en_slot_kind(i) == T_SH_ZOMBIE7; return n; }
/* the zombies that climb in, by floor and round: which windows (0 left, 1 the shut one, 2 right, 3 the broken one; 9 none), when the second comes, what the round's start and
 * end wait for (0 nothing, 1 all dead, 2 room for one more; at most two are about), and how long it lasts at least */
typedef struct { uint8_t a, b, later, from, to, least; } Wave7;
static const Wave7 k_wave7[2][8] = {
    {{0, 9, 0, 0, 0, 0}, {2, 9, 0, 0, 0, 0}, {2, 0, 28, 1, 1, 60}, {0, 2, 0, 0, 2, 60}, {2, 0, 0, 2, 1, 60}, {9}},
    {{2, 9, 0, 0, 0, 0}, {0, 9, 0, 0, 0, 0}, {0, 2, 0, 1, 2, 60}, {1, 9, 0, 2, 1, 0}, {2, 3, 0, 0, 1, 0}, {0, 2, 0, 0, 1, 0}, {0, 3, 0, 0, 1, 60}, {9}}};
static void sh_climb7(int k, int way)
{
    static const uint8_t x[4] = {64, 128, 192, 128};
    if (way > 3) return;
    const int s = en_spawn(k, T_SH_ZOMBIE7, R(O_XPAGE) * 256 + x[way], 173, sh_foe_x7() > R(O_XPAGE) * 256 + x[way]);
    if (s >= 0) { W(O_PHASE + s, SZO_BEHIND); W(O_AUX + s, SZA_LIFT | way << 5); }
}
/* one step of the rounds; 1: they are all over. SH_LT: 0 not begun; 1 .. the round's time */
static int sh_waves7(int k, int floor_, int stopped)
{
    const Wave7 *w = &k_wave7[floor_][SH(SH_LW)];
    if (w->a == 9) return 1;
    if (SH(SH_LW) && !stopped) return 0;
    const int n = sh_dead7();
    if (!SH(SH_LT)) {
        if ((w->from == 1 && n) || n >= 2) return 0;
        sh_climb7(k, w->a); SH(SH_LT) = 1;
        return 0;
    }
    if (SH(SH_LT) == 1 + w->later && w->b != 9) { if (n >= 2) return 0; sh_climb7(k, w->b); ++SH(SH_LT); return 0; }
    if (SH(SH_LT) < 200) ++SH(SH_LT);
    if (SH(SH_LT) <= w->least || SH(SH_LT) <= 1 + w->later || (w->to == 1 && n) || (w->to == 2 && n >= 2)) return 0;
    if (w[1].a == 9 && SH(SH_LF) < 60) { ++SH(SH_LF); return 0; }   /* (a second's rest; the lift stands: its fraction is free) */
    SH(SH_LF) = 0; ++SH(SH_LW); SH(SH_LT) = 0;
    return 0;
}
static void sh_shaft7(int k)
{
    static const uint8_t bone[3] = {0x0F, 0x1A, 0x27};
    const int p = R(O_XPAGE);
    if (p < LIFT7 || p > LIFT7 + 3 || !pl_alive()) { if (pl_alive() && SH(SH_LIFT) && !R(0x58)) { SH(SH_LIFT) = SL_NONE; mm6_crossover_unswitch_group(k, M10_SW_LIFTFLOOR); mm6_crossover_unswitch_group(k, M10_SW_ARCHIVE); } return; }
    if (R(0x58) || R(O_YPAGE) || R(O_TYPE) == 3) return;  /* (a room change runs; the beam) */
    if (!SH(SH_LIFT)) {
        mm6_crossover_unswitch_group(k, M10_SW_LIFTFLOOR); mm6_crossover_unswitch_group(k, M10_SW_ARCHIVE);
        SH(SH_LIFT) = p == LIFT7 ? SL_WAIT : SL_UP; SH(SH_LP) = (uint8_t)p; SH(SH_LY) = LIFT_Y7; SH(SH_LF) = SH(SH_LT) = SH(SH_LW) = 0;
    }
    if (p != SH(SH_LP)) {
        if (R(O_Y) < 0xB0) return;                       /* (still changing) */
        SH(SH_LP) = (uint8_t)p; SH(SH_LY) = (uint8_t)(R(O_Y) + 12 > 230 ? 230 : R(O_Y) + 12 < 218 ? 218 : R(O_Y) + 12); SH(SH_LF) = SH(SH_LW) = SH(SH_LT) = 0;
    }
    if (p > LIFT7) put_colours(0x0379, bone);
    int y = SH(SH_LY) << 8 | SH(SH_LF);
    switch (SH(SH_LIFT)) {
    case SL_WAIT: if (R(0x57) == p && !R(0x56) && R(O_X) > 112 && R(O_Y) > LIFT_Y7 - 24) { SH(SH_LIFT) = SL_HELD; SH(SH_LT) = 0; } break;
    case SL_HELD:
        ++SH(SH_LT);
        MM6_EACH_PLAYER if (pl_alive()) { sh_hold7(SH(SH_LT) == 180); if (R(O_X) < 96) W(O_X, 96); if (R(O_X) > 160) W(O_X, 160); }
        if (SH(SH_LT) == 60) { sh_quake7(120, 0); SFX7(eq, 0x26); }
        if (SH(SH_LT) == 120) for (int i = 0; i < 2; ++i) { const int s = en_spawn(k, T_SH_LIFT7, p * 256 + (i ? 224 : 32), LIFT_Y7 + 8, 0); if (s >= 0) W(O_PHASE + s, SLP_PART); }
        if (SH(SH_LT) == 121) mm6_crossover_switch_group(k, M10_SW_LIFTFLOOR);
        if (SH(SH_LT) >= 180) { SH(SH_LIFT) = SL_UP; SH(SH_LT) = 0; }
        break;
    case SL_UP: {
        const int d = abs(SH(SH_LY) - LIFT_Y7), v = d < 24 ? 128 : d < 48 ? 192 : 256, below = y > LIFT_Y7 << 8;
        if (R(0xF3) % 8 == 0) sh_quake7(8, 0);
        if (p > LIFT7 && p < LIFT7 + 3 && below) sh_waves7(k, p - LIFT7 - 1, 0);
        if (SH(SH_LY) > 18) y -= v;
        if (p > LIFT7 && below && y <= LIFT_Y7 << 8) { y = LIFT_Y7 << 8; SH(SH_LIFT) = p == LIFT7 + 3 ? SL_DONE : SL_STOP; }
        SH(SH_LY) = (uint8_t)(y >> 8); SH(SH_LF) = (uint8_t)y;
        break;
    }
    case SL_STOP: if (sh_waves7(k, p - LIFT7 - 1, 1)) { SH(SH_LIFT) = SL_UP; SH(SH_LF) = 0; SH(SH_LT) = 0; } break;
    default: break;
    }
    if (sh_lift_slot7() >= 0) return;
    const int s = en_spawn(k, T_SH_LIFT7, p * 256 + 128, SH(SH_LY) + 16, 0);
    if (s >= 0) W(O_PHASE + s, SLP_LIFT);
}

#include "mm6_b7_shademan.h"
#include "mm6_b7_shblues.h"

/* ---- the stage's rules --------------------------------------------------------- */
static int sh_glow7(int s, int n, int page, unsigned t) { (void)s; (void)n; (void)t; return page >= 5 && page <= 7 && SH(SH_ARMOR) ? 1 : 0; }
static void sh_shake7(void)
{
    if (!SH(SH_SHAKE)) return;
    const int on = --SH(SH_SHAKE) & 2 ? 1 : 0;
    W(SH(SH_SIDEWAYS) ? SHAKE_X : SHAKE_Y, on && SH(SH_SHAKE) ? 1 : 0);
}
static void sh_duel7(int k, int s) { (void)k; (void)s; sh_shake7(); }
static void sh_duel1_7(int k, int s) { (void)k; (void)s; sh_boss_each7(); }
static void sh_each7(int k, int s) { (void)k; (void)s; sh_boss_each7(); if (mm6_coop_ready()) sh_scene_each7(); }
/* the green shutter of Proto Man's room: open for who comes to it, shut from the scene until he is gone */
static void sh_green7(int k)
{
    const int p = R(O_XPAGE), x = R(O_X);
    int on = SH(SH_SCENE);
    if (!pl_alive() || R(O_YPAGE) || R(0x58) || R(0xF9) || (p != BLP7 && p != BLP7 - 1)) return;
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) on |= en_slot_kind(i) == T_SH_BLUES7 && R(O_PHASE + i) != SBL_COME;
    mini_gate(k, BLP7 - 1, BLP7, 0, 9, !on && (p < BLP7 ? x >= 0xD0 : x < 0x38) && abs(R(O_Y) - 184) <= 56, 0);
}
/* the cellar with the candles (TCandleMaster $4746C0): light while one burns; a full charge lights it as it is let go; else dark within 16 frames */
static void sh_cellar7(void)
{
    int on = 0;
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) on |= en_slot_kind(i) == T_SH_CANDLE7 && R(O_PHASE + i) == 1;
    MM6_EACH_PLAYER for (int i = 1; i < FIRST_SLOT; ++i) on |= R(O_TYPE + i) && R(O_CLASS + i) == 0x13 && abs(px(en_get_x(i)) - px(en_get_x(0))) < 28;
    if (on) SH(SH_DARK) = 0; else if (SH(SH_DARK) < 16) ++SH(SH_DARK);
}
static void sh_tick7(int k, int s)
{
    const M4Layout *L = mm6x9_layout(s);
    int p = R(O_XPAGE), first = p;
    if (mm6_coop_leading() || !L || p >= L->pages) return;
    while (first && L->section[first - 1] == L->section[p]) --first;
    if (!SH(SH_BEGAN)) {
        SH(SH_BEGAN) = 1; SH(SH_DARK) = p ? 0 : 9;
        mm6_crossover_unswitch_group(k, M10_SW_GOAL); mm6_crossover_unswitch_group(k, M10_SW_LIFTFLOOR); mm6_crossover_unswitch_group(k, M10_SW_ARCHIVE);
        sh_hush7();
    }
    if (SH(SH_SCENE) && p != BLP7 && p != FTP7) { SH(SH_SCENE) = 0; sh_hush7(); }
    if (SH(SH_ROOM) != first + 1) {                      /* another room ($4D164A) */
        SH(SH_ROOM) = (uint8_t)(first + 1);
        if (first == 5 || first == 8) SH(SH_ARMOR) = 0;
        if (first == 10) SH(SH_DARK) = 0;
        if (first == 34) { SH(SH_MOON) = 9; SH(SH_CLOUDS) = 1; SH(SH_MOONT) = SH(SH_MOONTH) = 0; SH(SH_DARK) = 0; }
    }
    if (first == 5 && p > 5) SH(SH_ARMOR) = 1;           /* ($4D947B: past its first 256 px, once) */
    sh_shake7();
    if (first == 21) sh_cellar7();
    else if (first > 10 && first != 34 && SH(SH_DARK) && R(0xF3) % 8 == 0) --SH(SH_DARK);   /* ($4D8FA2) */
    sh_moon7(k);
    sh_setter7(k);
    sh_hall7(k, s);
    sh_green7(k);
    sh_shaft7(k);
}

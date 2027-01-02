/* [MM10] Blade Man's stage: its enemies (included by mm6_enemies9x.c; kinds in its k_type, ids M10(...)).
 * MM10 (Wii, USA) class records: master table by the type's second byte ($80095374 switch), then its third byte:
 * 0102xxxx $802E9258, 0101xxxx $802E7D58, 0105xxxx $802EFB00. A record is {init, run, end, base init, ...}; the init's
 * `li r4, SET; bl $80093DEC` names the sprite set (object +$24). */
/* [MM10] sounds: MM10's own (its effect ids, table $802E77E0) when rockman10.brsar is there, else MM9's stand-in, else MM6's.
 * Each enemy's are the ones its MM10 code plays (`li r3, ID; bl $80020354`). */
#define SFX10(id10, id9, mm6) do { if (!mm6_music10_sfx(id10) && !mm6_music9_sfx(id9)) SOUND(mm6); } while (0)
#define SND10(id10) ((void)mm6_music10_sfx(id10))       /* (nothing without MM10's: MM9 has no such sound) */
static void ai_stub10(Obj *o)
{
    if (!o->phase) { o->phase = 1; }
    box(o, 1, o->kd->contact, o->kd->hit_w, o->kd->hit_h);
    if (en_take_hits(o) == 2) return;
    en_hold(o, 0);
}

/* Flying axe (BUKIZAKO 01020200; class $802E90E0, set 5; Normal's numbers). It starts 14 px above the floor below its
 * placement, facing Mega Man, and flies up at about 59 degrees ($83 / -$DB), its speed x $190/256 a frame up to 3 px/f
 * ($8003C470), until it is 38 px up; then it slows (x $E0/256 a frame) until 64 px up or nearly still ($20). It falls 8
 * frames (+$40 a frame), then dives (+$200, then +$40 a frame up to $700) into the floor; 9 frames there, then it rises
 * 8 px and flies again, towards its placement when it is more than 160 px from it ($8003C288). A wall ends a rise.
 * Motions: 0 flying (frames 0, 1; 2 ticks each), 1 diving (3, 2).
 * phase: AX_*; aux: the y it rose from (px); timer: frames. */
enum { AX_INIT, AX_REST, AX_UP, AX_SLOW, AX_DROP, AX_DIVE };
static int axe_hit(const Obj *o)                         /* a wall ahead or a ceiling */
{
    const int x = px(o->x), y = px(o->y);
    return (o->vx && wall(o, x + (o->vx > 0 ? 10 : -10), y)) || (o->vy < 0 && wall(o, x, y - 10));
}
static void axe_dive(Obj *o) { o->phase = AX_DIVE; o->vy = 0x200; }
static void ai_axe10(Obj *o)
{
    box(o, 1, 3, 20, 20);
    if (en_take_hits(o) == 2) return;
    int x, y; en_player_pos(&x, &y);
    if (o->phase == AX_INIT || o->phase == AX_REST) {
        if (o->phase == AX_INIT) {
            int f = px(o->y);
            while (f < 239 && !wall(o, px(o->x), f)) ++f;
            o->y = (int32_t)(f - 14) * 256;
            o->right = x > px(o->x);
        } else {
            en_hold(o, 3);
            if (o->timer) { --o->timer; return; }
            const int i = placed(o), home = i < 0 ? px(o->x) : place_of(o, i)->screen << 8 | place_of(o, i)->x;
            o->right = home - px(o->x) > 160 ? 1 : home - px(o->x) < -160 ? 0 : x > px(o->x);
            o->y -= 8 * 256;
        }
        o->aux = px(o->y) & 255;
        o->vx = o->right ? 0x83 : -0x83; o->vy = -0xDB;
        o->phase = AX_UP; o->timer = 0;
    }
    if (o->phase == AX_UP || o->phase == AX_SLOW) {
        en_hold(o, (o->timer++ >> 1) & 1);
        o->x += o->vx; o->y += o->vy;
        if (axe_hit(o)) { axe_dive(o); return; }
        const int rise = o->aux - px(o->y);
        if (o->phase == AX_UP) {
            if (o->vx * o->vx + o->vy * o->vy < 0x300 * 0x300) { o->vx = o->vx * 0x190 / 256; o->vy = o->vy * 0x190 / 256; }
            if (rise > 38) o->phase = AX_SLOW;
        } else {
            o->vx = o->vx * 0xE0 / 256; o->vy = o->vy * 0xE0 / 256;
            if (rise > 64 || (abs(o->vy) <= 0x20 && abs(o->vx) <= 0x20)) { o->phase = AX_DROP; o->vy = 0; o->timer = 8; }
        }
        return;
    }
    en_hold(o, o->phase == AX_DROP ? 0 : 3 - (o->timer++ >> 1 & 1));
    o->y += o->vy;
    o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
    if (wall(o, px(o->x), px(o->y) + 10)) {              /* in the floor */
        if (o->phase == AX_DROP) { axe_dive(o); return; }
        o->y = (int32_t)(((px(o->y) + 10) & ~15) - 10) * 256;
        o->phase = AX_REST; o->timer = 9; o->vy = 0;
        SND10(SE10_EM_AXE);                               /* (into the floor: $8003C7E0) */
        return;
    }
    if (o->phase == AX_DROP && !--o->timer) axe_dive(o);
}

/* Cannon (CANNON 01020B00; class $802F3350, set $14). Its barrel has 9 angles a (0 level left, 4 up, 8 level right;
 * frame a, firing frame 9 + a / 8 + a). It starts up (4); aims ($800A1E34) at 0-3 by Mega Man's distance (more than 64 /
 * 96 / 128 px: 1 / 2 / 3; mirrored when he is to the right), turns one step every 8 frames (the first after 16),
 * holds $28 frames, fires (none straight up) and shows the firing frame 3 frames, then waits $78 frames. The shell
 * ($800A1304; class $802F3298) leaves the muzzle at $400 in the barrel's direction ($1A0/256 faster at angles 3 and 5),
 * +$40 a frame down up to $700, and bursts on terrain or Mega Man.
 * phase C10_*; aux the angle, vx the target angle (shell: its speed), timer. */
enum { C10_INIT, C10_AIM, C10_TURN, C10_HOLD, C10_FIRE, C10_WAIT, C10_SHOT = 0x80, C10_FLY = 0x90, C10_BURST };
static const int8_t k_muzzle10[9][2] = {{-20, -11}, {-18, -19}, {-14, -23}, {-9, -27}, {0, -30}, {9, -27}, {14, -23}, {18, -19}, {20, -11}};
static void ai_cannon10(Obj *o)
{
    o->right = 0;
    if (o->phase >= C10_SHOT) {
        if (o->phase < C10_FLY) {
            const int a = o->phase & 15, sp = a == 3 || a == 5 ? 0x400 * 0x1A0 / 256 : 0x400;
            o->vx = -sp * sin256(a << 12 | 0x4000) / 256; o->vy = -sp * sin256(a << 12) / 256;   /* (mm6_gimmicks9x.h: a turn is $10000) */ o->hp = 1; o->phase = C10_FLY;
        }
        if (o->phase == C10_BURST) {
            W(O_INBOX + o->slot, 0); box(o, 0xD, 4, 32, 32);
            if (!--o->timer) o->fate = 2;
            return;
        }
        box(o, 1, 4, 10, 10);
        if (en_take_hits(o)) { o->fate = 5; return; }
        en_hold(o, 17);
        o->x += o->vx; o->y += o->vy;
        o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
        if (px(o->y) >= 0 && (wall(o, px(o->x), px(o->y) + (o->vy > 0 ? 5 : -5)) || touches_player(o, 10, 10))) {
            o->phase = C10_BURST; o->timer = 12; o->vx = o->vy = 0; box(o, 0xD, 4, 32, 32);
            SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); en_show_burst(o);
        }
        return;
    }
    if (o->phase == C10_INIT) { settle(o); o->phase = C10_AIM; o->aux = 4; }
    box(o, 1, 3, 32, 19);
    if (en_take_hits(o) == 2) return;
    const int a = o->aux;
    en_hold(o, o->phase == C10_FIRE && a != 4 ? (a < 4 ? 9 + a : 8 + a) : a);
    switch (o->phase) {
    case C10_AIM: {
        int x, y; en_player_pos(&x, &y);
        const int d = abs(x - px(o->x)), t = d > 128 ? 3 : d > 96 ? 2 : d > 64 ? 1 : 0;
        o->vx = x > px(o->x) ? 8 - t : t; o->timer = 16; o->phase = C10_TURN;
    }   /* fall through */
    case C10_TURN:
        if (!--o->timer) { o->aux += o->vx > a ? 1 : o->vx < a ? -1 : 0; o->timer = 8; }
        if (o->aux == o->vx) { o->phase = C10_HOLD; o->timer = 0x28; }
        break;
    case C10_HOLD:
        if (--o->timer) break;
        o->phase = C10_FIRE; o->timer = 3;
        if (a != 4) {
            child(o, px(o->x) + k_muzzle10[a][0], feet(o) + k_muzzle10[a][1], 0, C10_SHOT | a);
            SFX10(SE10_EM_CANNON, SE9_CANNON, 0x27);          /* ($800A20CC) */
        }
        break;
    case C10_FIRE: if (!--o->timer) { o->phase = C10_WAIT; o->timer = 0x78; } break;
    case C10_WAIT: if (!--o->timer) o->phase = C10_AIM; break;
    }
}

/* Propeller gunner (AIRSHOTEM 01020300; class $802F0ED0, set 6). It flies on in the direction it first faced (Mega Man's)
 * at $100 a frame, bobbing 16 px up and down (a sine, 128 frames a period; $80097034). When Mega Man is ahead of it and
 * within 32 px up or down, and 45 frames have passed since its last shot (22 for the first), it fires ($800973BC): motion
 * 2 (frames 2, 3), a bullet from 11 px in front at $300 straight ahead, 8 frames more, then on. Flying: motion 1 (frames
 * 0, 1; 4 ticks each). The bullet is frame 4.
 * phase PG_*; timer: frames to the next shot; aux: the bob's angle (0-255); vy: the y it bobs about (px). */
enum { PG_INIT, PG_FLY, PG_SHOOT, PG_BULLET = 0x80 };
static void ai_prop10(Obj *o)
{
    if (o->phase == PG_BULLET) {
        shot_box(o, 2, 6, 6);                             /* (MM10's common bullet: weapons pass through it) */
        en_hold(o, 4);
        o->x += o->right ? 0x300 : -0x300;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    int x, y; en_player_pos(&x, &y);
    if (o->phase == PG_INIT) { o->right = x > px(o->x); o->timer = 45 / 2; o->aux = 0; o->vy = px(o->y); o->phase = PG_FLY; }
    box(o, 1, 3, 20, 16);
    if (en_take_hits(o) == 2) return;
    o->aux = (o->aux + 2) & 255;
    o->x += o->right ? 0x100 : -0x100;
    o->y = (int32_t)o->vy * 256 + sin256(o->aux << 8) * 16;
    if (o->phase == PG_FLY) {
        en_hold(o, (o->aux >> 2) & 1);
        if ((x > px(o->x)) == o->right && abs(y - px(o->y)) < 32 && (int8_t)o->timer <= 0) { o->phase = PG_SHOOT; o->timer = 0; }
        else --o->timer;
        return;
    }
    en_hold(o, 2 + ((o->timer >> 2) & 1));
    if (o->timer == 0) {
        child(o, px(o->x) + (o->right ? 11 : -11), px(o->y), o->right, PG_BULLET);
        SFX10(SE10_EM_CANNON, SE9_CANNON, 0x27);              /* ($80097490) */
    }
    if (++o->timer > 8) { o->phase = PG_FLY; o->timer = 45; }
}

/* Springer (SPRINGER 01020100; class $802E8EC0, set 4). It walks on its floor at $C0 a frame ($8003B504); while Mega
 * Man is ahead of it within 32 px up or down it speeds up by $40 a frame to $300, else slows by $30 a frame to $C0. A
 * wall, the floor's end or 256 px from its placement turn it, and it waits 15 frames. Touched or shot, it springs
 * ($8003B810): its head bounces (motion 1: frames 4 5 4 3 0 2 0 1, 3 5 3 7 3 5 3 7 ticks) and at steps 1, 5, 1, 5 it
 * throws a pellet from 33 px up, 18 px to alternate sides (the first side by chance): up-right / up-left at $400
 * (angles $D8 / $AA of 256), then $300 ($E0 / $A0), +$40 a frame down; after the fourth, at step 4, it waits 30
 * frames and walks on. Walking: frame 3. The pellet is the common one (set 0 frame 26, our frame 6). Shots bounce off its
 * shell ($802E8EC0's mask $FFFFFE9F), but for weapons 5, 6 (Chill Spike) and 8 (Commando Bomb's blast); it springs all the same.
 * Its picture is never mirrored: the head leans to the side the pellet comes from (F9 report e9ac3c).
 * phase SG_*, | SG_RIGHT: it goes right; timer: wait / the step's ticks; aux: step | throws << 3 | side << 6; vx speed; vy the placement's x. */
enum { SG_INIT, SG_WAIT, SG_WALK, SG_SPRING, SG_RIGHT = 0x40, SG_PELLET = 0x80 };
static const uint8_t k_spring_f[8] = {4, 5, 4, 3, 0, 2, 0, 1}, k_spring_t[8] = {3, 5, 3, 7, 3, 5, 3, 7};
/* the weapon in hand gets through the shell: MM10's two, and by the same rule the other games' ice (Ice Slasher, Freeze Cracker,
 * Blizzard Attack) and explosives (Crash Bomber, Drill Bomb, Dive Missile, Napalm Bomb, Hyper Bomb, Black Hole Bomb, Danger Wrap) */
static int shell10(int unused)
{
    const int k = mm6_weapons_selected();
    (void)unused;
    return k == 60 || k == 61 || k == 45 || k == 71 || (!k && R(0x0699) == 3) || k == 8 || k == 25 || k == 29 || k == 39 || k == 46 || k == 53 || k == 69;
}
static void spring10(Obj *o)
{
    if (o->phase >= SG_PELLET) {
        if (o->phase < SG_PELLET + 4) {
            static const uint8_t ang[4] = {0xD8, 0xAA, 0xE0, 0xA0};
            const int a = ang[o->phase & 3] << 8, sp = (o->phase & 2) ? 0x300 : 0x400;
            o->vx = sp * sin256(a + 0x4000) / 256; o->vy = sp * sin256(a) / 256; o->phase = SG_PELLET + 4;
        }
        shot_box(o, 2, 6, 6);                             /* (weapons pass through it) */
        en_hold(o, 6);
        o->x += o->vx; o->y += o->vy;
        if (abs(o->vy) < 0x700) o->vy += 0x40;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    int x, y; en_player_pos(&x, &y);
    if (o->phase == SG_INIT) { settle(o); o->right = x > px(o->x); o->vy = px(o->x); o->phase = SG_WALK; o->vx = 0; }
    const uint8_t in = R(O_INBOX + o->slot);
    const int shot = in && in != 0x20 && in != 0x30 && in != 0x40;
    if (shot && (in >> 4 == 1 || !shell10(0))) W(O_INBOX + o->slot, 0);
    box(o, mm6_coop_any(shell10, 0) ? 1 : 6, 3, 17, 13);
    if (en_take_hits(o) == 2) return;
    if (o->phase != SG_SPRING && (shot || touches_player(o, 17, 13))) {
        o->phase = SG_SPRING; o->aux = (rnd(o) & 1) << 7; o->timer = k_spring_t[0];
        SND10(SE10_EM_SPRINGER);                          /* ($8003B8C0) */
    }
    if (o->phase == SG_SPRING) {
        int step = o->aux & 7, n = o->aux >> 3 & 7, side = o->aux >> 6 & 3;
        en_hold(o, k_spring_f[step]);
        if (n < 4 && o->timer == k_spring_t[step] && step == (n & 1 ? 5 : 1)) {
            child(o, px(o->x) + (side & 1 ? -18 : 18), feet(o) - 33, 0, SG_PELLET | side);
            side = (side + (o->right ? 1 : -1)) & 3; ++n;
        }
        if (!--o->timer) { step = (step + 1) & 7; o->timer = k_spring_t[step]; }
        o->aux = step | n << 3 | side << 6;
        if (n >= 4 && step == 4) { o->phase = SG_WAIT; o->timer = 30; o->vx = 0; }
        return;
    }
    en_hold(o, 3);
    if (o->phase == SG_WAIT) { if (!--o->timer) { o->phase = SG_WALK; o->vx = 0; } return; }
    if (!o->vx) o->vx = o->right ? 0xC0 : -0xC0;
    const int sp = abs(o->vx), ahead = (x > px(o->x)) == o->right;
    if (abs(y - feet(o) + HEAD) < 32 && ahead) { if (sp < 0x300) o->vx += o->right ? 0x40 : -0x40; }
    else if (sp > 0xC0) o->vx += o->right ? -0x30 : 0x30;
    o->x += o->vx;
    const int fx = px(o->x) + (o->right ? 8 : -8);
    if (wall(o, fx, feet(o) - 8) || !wall(o, fx, feet(o) + 8) || abs(px(o->x) + o->vx / 256 - o->vy) > 256) {
        if (wall(o, fx, feet(o) - 8)) o->x = (int32_t)(o->right ? (fx & ~15) - 9 : (fx & ~15) + 16 + 8) * 256;
        o->right = !o->right; o->phase = SG_WAIT; o->timer = 15; o->vx = 0;
    }
}
static void ai_spring10(Obj *o)
{
    if (o->phase >= SG_PELLET) { spring10(o); return; }
    o->right = (o->phase & SG_RIGHT) != 0; o->phase &= ~SG_RIGHT;
    spring10(o);
    if (o->right) o->phase |= SG_RIGHT;
    o->right = 0;
}

/* Jumping spider (JUMP-SPIDER 01020400 on the ceiling, 01020401 on the floor; class $802F1238, set $C). On the ceiling
 * ($8009A7CC) it crawls away from Mega Man at $180 (motion 1: frames 1, 2; 6 ticks), turning after 10 frames' rest at
 * 50 px from its placement, at a wall or where the ceiling ends. When Mega Man is within 32 px across ($8009A744) it
 * drops (frame 6; +$40 a frame up to $700) and lands (frames 4, 0). On the floor it waits 10 frames (frame 0), then
 * jumps ($8009AB04; frames 5, 3): up at $500, +$40 a frame, 40 frames in the air; across at 64 px / 40 frames towards
 * Mega Man when he is more than 64 px away (then it jumps again at once), else onto him (then the 10 frames' wait).
 * Its body ($8009A044, offsets $802D0F28): 6 px over its origin to 5 under it on the ceiling, 12 over it on the floor (the boxes' centres,
 * our y: 1 under, 6 over), floor and ceiling tested 5 px to either side, walls at 11. A ceiling ends the jump, both speeds 0 ($8009AC70); a
 * wall only holds it, and over the wall's edge it goes on.
 * Not here: MM10's thread behind the falling spider.
 * phase SJ_*; timer; aux: 1 = the last jump was a short one; vx: the placement's x while crawling. */
enum { SJ_INIT, SJ_CRAWL, SJ_TURN, SJ_DROP, SJ_LAND, SJ_WAIT, SJ_JUMP };
/* over the page's top: the room above it, whose last row but one is the next one up (the page's first row is its last) */
static int spider_wall(const Obj *o, int x, int y)
{
    int gx, gy;
    if (y >= 0) return wall(o, x, y);
    const int s = mm6x_x9_stage(o->stage), up = mm6x9_grid(s, x >> 8, &gx, &gy) ? mm6x9_page_of(s, gx, gy - 1) : -1;
    return up >= 0 && wall(o, up * 256 + (x & 255), y + 224);
}
static int spider_at(const Obj *o, int y) { return spider_wall(o, px(o->x) - 6, y) || spider_wall(o, px(o->x) + 5, y); }
/* on the floor if row y under its body is one */
static int spider_floor(Obj *o, int y)
{
    if (y < 0 || !spider_at(o, y)) return 0;
    o->y = (int32_t)((y & ~15) - 6) * 256; o->phase = SJ_LAND; o->timer = 4;
    return 1;
}
static void ai_spider10(Obj *o)
{
    box(o, 1, 3, 20, 12);
    if (en_take_hits(o) == 2) return;
    int x, y; en_player_pos(&x, &y);
    switch (o->phase) {
    case SJ_INIT:
        if (o->kd->type == T_SPIDER10) {
            int c = px(o->y);
            while (c > 0 && !wall(o, px(o->x), c)) --c;
            o->y = (int32_t)(c + 7) * 256;
            o->right = x <= px(o->x); o->vx = px(o->x); o->phase = SJ_CRAWL;
        } else {
            int f = px(o->y);
            while (f < 239 && !wall(o, px(o->x), f)) ++f;
            o->y = (int32_t)(f - 6) * 256; o->phase = SJ_WAIT; o->timer = 10;
        }
        break;
    case SJ_CRAWL: {
        en_hold(o, 1 + (++o->timer / 6 & 1));
        if (abs(x - px(o->x)) < 32) { o->phase = SJ_DROP; o->vy = 0; o->aux = 1; break; }
        o->x += o->right ? 0x180 : -0x180;
        const int ax = px(o->x) + (o->right ? 11 : -11);
        if (abs(px(o->x) - o->vx) >= 50 || wall(o, ax, px(o->y)) || !wall(o, ax, px(o->y) - 8)) { o->phase = SJ_TURN; o->timer = 10; }
        break;
    }
    case SJ_TURN:
        en_hold(o, 1);
        if (!--o->timer) { o->right = !o->right; o->phase = SJ_CRAWL; o->x += o->right ? 0x180 : -0x180; }
        break;
    case SJ_DROP:
        en_hold(o, 6);
        o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
        o->y += o->vy;
        spider_floor(o, px(o->y) + 4);
        break;
    case SJ_JUMP:
        en_hold(o, o->timer < 4 ? 5 : 3);
        if (o->timer < 4) ++o->timer;
        o->x += o->vx; o->y += o->vy;
        if (o->vy > 0 && spider_floor(o, px(o->y) + 6)) break;
        if (o->vy < 0 && spider_at(o, px(o->y) - 6)) { o->y = (int32_t)(((px(o->y) - 6) | 15) + 7) * 256; o->vx = o->vy = 0; }
        if (o->vx) {
            const int side = px(o->x) + (o->vx > 0 ? 10 : -11);
            if (spider_wall(o, side, px(o->y) - 6) || spider_wall(o, side, px(o->y) + 5)) o->x -= o->vx;
        }
        if (o->vy < 0x700) o->vy += 0x40;
        break;
    case SJ_LAND:
        en_hold(o, o->timer > 1 ? 4 : 0);
        if (!--o->timer) { o->phase = SJ_WAIT; o->timer = o->aux & 1 ? 10 : 1; }
        break;
    case SJ_WAIT:
        en_hold(o, 0);
        if (--o->timer) break;
        o->phase = SJ_JUMP; o->vy = -0x500; o->timer = 0;
        if (abs(x - px(o->x)) > 64) { o->vx = x > px(o->x) ? 0x199 : -0x199; o->aux = 0; }
        else { o->vx = (x - px(o->x)) * 256 / 40; o->aux = 1; }
        o->right = x > px(o->x);
        break;
    }
}

/* Seesaw (SEESAW 04050600; class $802F47E0, set $1C): a pod 11 px over the floor, 32 px right of its place, with two
 * platforms on arms of 32 px, tilted 27 degrees (angle $ED00 / $6D00 of $10000; MM10 also draws six links of the arms).
 * Landing on the raised platform ($800AA8B8) turns the arms over: after 4 frames at $100 a frame, + $40 up to $400,
 * to the mirror tilt ($800AABE8); and the pod rolls on the floor ($800AAA28): $100 to the right (04050601: to the left),
 * x 253/256 a frame until below $80 (frames 2, 3; 3 ticks each: the arrow). Away from its place for 240 frames
 * ($800AA7EC) it blinks its other arrow (frames 4 / 6, 8 frames each) for 60 frames and goes back at $1C0 ($800AAE20).
 * The pod: phase SS_*; vy the angle; vx its speed; aux its placement; hp: 1 = turn over (set by a platform), 2-6 below.
 * A platform: phase SS_PLAT | 1 = the arm at the angle, 0 = the other; aux the pod's slot; hp 1 = ridden last frame;
 * The pod's timer: frames to wait, or while it turns the arms their speed / $40. */
enum { SS_INIT, SS_IDLE, SS_ROLL, SS_BLINK, SS_BACK, SS_PLAT = 0x80 };
enum { SS_TILT = 0x1300, SS_ARM = 32 };
/* its ground: spikes too (their cells are solid in MM10, $0801; Punk's stage has it roll over their points) */
static int ss_ground(const Obj *o, int x, int y) { const int c = y < 0 ? 0 : en_tile(o->stage, x, y); return en_solid(c) || c == 15; }
static void ai_seesaw10(Obj *o)
{
    if (o->phase >= SS_PLAT) {
        const int ps = o->aux;
        if (R(O_TYPE + ps) != R(O_TYPE + o->slot) || R(O_PHASE + ps) >= SS_PLAT || !R(O_PHASE + ps)) { o->fate = 2; return; }
        const int a = (int16_t)(R(O_VY + ps) << 8 | R(O_VYSUB + ps)) + (o->phase & 1 ? 0 : 0x8000);
        const int32_t x0 = o->x, y0 = o->y;
        const int ride = en_rider(o);
        W(O_INBOX + o->slot, 0);
        if (ride && !o->hp && R(O_HP + ps) == 0) {
            const int up = (int16_t)(R(O_VY + ps) << 8 | R(O_VYSUB + ps));
            if (o->phase & 1 ? up == -SS_TILT : up == SS_TILT) W(O_HP + ps, 1);
        }
        o->hp = ride;
        o->x = en_get_x(ps) + sin256(a + 0x4000) * SS_ARM;
        o->y = en_get_y(ps) - 10 * 256 + sin256(a) * SS_ARM;
        solid_box(o, CLS_ONEWAY, 24, 8); o->hidden = 0;
        en_hold(o, 0);
        en_carry(o, ride, x0, y0);
        return;
    }
    const int left = 0;                     /* (04050601 rolls left: not in Blade Man's stage) */
    if (o->phase == SS_INIT) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = i;
        int fy = feet(o);
        if (ss_ground(o, px(o->x), fy - 1)) fy = (fy - 1) & ~15; else while (fy < 240 && !ss_ground(o, px(o->x), fy)) ++fy;
        o->y = (int32_t)(fy - 11) * 256; o->x += 32 * 256;
        o->vy = -SS_TILT; o->vx = 0; o->hp = 0; o->phase = SS_IDLE; o->timer = 240;
        for (int k = 0; k < 2; ++k) {
            const int c = child(o, px(o->x), px(o->y), 0, SS_PLAT | k);
            if (c >= 0) W(O_AUX + c, o->slot);
        }
    }
    const Mm2Obj *b = place_of(o, o->aux);
    const int32_t home = ((b->screen * 256 + b->x) + 32) * 256;
    o->cls = 0; o->hidden = 0;
    W(O_INBOX + o->slot, 0);
    /* the arms: hp 1 = told to turn over; 2-5 the 4 frames' wait; 6 / 7 turning (down / up), at timer x $40 */
    if (o->hp == 1) { o->hp = 2; o->phase = SS_ROLL; o->vx = left ? -0x100 : 0x100; SND10(SE10_SEESAW); }   /* ($800AA974) */
    else if (o->hp >= 2 && o->hp < 6) { if (++o->hp == 6) { o->timer = 4; if (o->vy > 0) o->hp = 7; } }
    else if (o->hp >= 6) {                                /* (the way is chosen once: past level the angle's sign turns too) */
        const int to = o->hp == 6 ? SS_TILT : -SS_TILT;
        o->vy += (to > 0 ? 0x40 : -0x40) * o->timer;
        if (o->timer < 16) ++o->timer;
        if (to > 0 ? o->vy >= to : o->vy <= to) { o->vy = to; o->hp = 0; }
    }
    switch (o->phase) {
    case SS_IDLE:
        en_hold(o, left ? 4 : 2);
        if (o->timer > 0) --o->timer;
        else if (o->x != home) { o->phase = SS_BLINK; o->timer = 60; }
        break;
    case SS_ROLL: {
        en_hold(o, left ? 4 + (R(0xF3) / 3 & 1) : 2 + (R(0xF3) / 3 & 1));
        o->x += o->vx;
        const int e = px(o->x) + (o->vx > 0 ? 44 : -44);
        if (ss_ground(o, e, px(o->y))) { o->x -= o->vx; o->vx = 0; }
        o->vx = o->vx * 253 / 256;
        if (abs(o->vx) < 0x80 && !o->hp) { o->vx = 0; o->phase = SS_IDLE; o->timer = 240; }
        break;
    }
    case SS_BLINK:
        if (o->hp) { o->phase = SS_ROLL; break; }
        en_hold(o, (o->timer >> 3) & 1 ? 6 : left ? 2 : 4);
        if (!(--o->timer & 15)) SND10(o->timer ? SE10_SIGNAL : SE10_SEESAW_BACK);   /* (each time its arrow lights, $800AAF38; then back, $800AAFA8) */
        if (!o->timer) o->phase = SS_BACK;
        break;
    case SS_BACK:
        if (o->hp) { o->phase = SS_ROLL; o->vx = left ? -0x100 : 0x100; break; }
        en_hold(o, left ? 2 + (R(0xF3) / 3 & 1) : 4 + (R(0xF3) / 3 & 1));
        o->x += left ? 0x1C0 : -0x1C0;
        if (left ? o->x >= home : o->x <= home) { o->x = home; o->phase = SS_IDLE; o->timer = 240; }
        break;
    }
}

/* Rocket balls (Strike Man: WAVE_NEEDLE 01050500, a spike on top; WAVE_LAND 01050501, a lift; class $802F47B0, set $16;
 * Normal's numbers, $802F46B0-$802F4794). Solid, 24 x 24, on the floor until one of his shots hits it (contacts $800A9580, flag 1; his touch does
 * nothing: issues 104, 105). In the air shots bounce off. Then it rises
 * ($800A9A14): from $40 / $10, x $140 / $120 of 256 a frame up to $1C0 / $280, until 44 / 30 px up; then x $F0 / $F4 a frame down to
 * $80, until 60 px up as well; 10 / 5 frames there; a ceiling 29 px over it ends the rise. It falls ($800A9D58) from $100, + $40 up
 * to $500, or at $180. Falling it has a second attack box, 24 x 24, 14 px under the body (5 / 3 damage, $802F4620 / $802F4680): it hits him
 * on the head and rises again at full speed: once MM6 has hurt him ($30: its box for this reaches 6 px less far), or while he blinks.
 * The spike: 8 x 8, 23 px up, 5 damage. It is an object only while he is near: seven balls in view, each with its own, took all 14
 * slots, and what came after them was missing until he had passed (F9 reports 478434, a8e5b9, 41d848).
 * phase WV_*; vy; aux the floor's y; timer the frames up there, and the animation's; hp counts them. A spike: aux its ball. */
enum { WV_INIT, WV_REST, WV_RISE, WV_SLOW, WV_TOP, WV_FALL, WV_SPIKE = 0x80 };
static int wave_near10(int b, int d)                     /* he (two players: one of them) is within d px across of the ball in slot b */
{
    const int bx = px(en_get_x(b));
    int x, y; en_player_pos(&x, &y);
    if (abs(x - bx) < d) return 1;
    if (mm6_coop_ready()) for (int seat = 0; seat < 2; ++seat)
        if (mm6_coop_live(seat) && abs((mm6_coop_read(seat, O_XPAGE) << 8 | mm6_coop_read(seat, O_X)) - bx) < d) return 1;
    return 0;
}
static void ai_wave10(Obj *o)
{
    const int lift = o->kd->type == T_WAVE10L;
    if (o->phase == WV_SPIKE) {
        const int b = o->aux;
        if (R(O_TYPE + b) != R(O_TYPE + o->slot) || !R(O_PHASE + b) || R(O_PHASE + b) >= WV_SPIKE || !wave_near10(b, 48)) { o->fate = 2; return; }
        o->x = en_get_x(b); o->y = en_get_y(b) - 13 * 256;
        W(O_INBOX + o->slot, 0);
        box(o, 1, 5, 8, 8); o->hidden = 1;
        en_hold(o, 0);
        return;
    }
    if (o->phase == WV_INIT) {
        settle(o);
        o->aux = px(o->y) & 255; o->vy = 0; o->timer = 0; o->phase = WV_REST;
    }
    if (!lift && wave_near10(o->slot, 40)) {
        int s = FIRST_SLOT;
        while (s <= LAST_SLOT && !(R(O_TYPE + s) == R(O_TYPE + o->slot) && R(O_PHASE + s) == WV_SPIKE && R(O_AUX + s) == o->slot)) ++s;
        if (s > LAST_SLOT) { const int c = child(o, px(o->x), px(o->y) - 13, 0, WV_SPIKE); if (c >= 0) W(O_AUX + c, o->slot); }
    }
    const int32_t x0 = o->x, y0 = o->y;
    const int ride = en_rider(o), in = R(O_INBOX + o->slot), shot = in && in != 0x20 && in != 0x30 && in != 0x40;
    int x, y; en_player_pos(&x, &y);
    const int under = pl_alive() && !ride && y > px(o->y);
    W(O_INBOX + o->slot, 0);
    if (o->phase == WV_REST && shot) { o->phase = WV_RISE; o->vy = lift ? -0x10 : -0x40; o->timer = 0; SND10(SE10_WAVE); }
    else if (o->phase == WV_FALL && under && (in == 0x30 || touches_player(o, 24, R(0xA2) ? 52 : 30))) { o->phase = WV_RISE; o->vy = lift ? -0x280 : -0x1C0; o->timer = 0; }
    if (o->phase == WV_RISE || o->phase == WV_SLOW) {
        o->y += o->vy;
        if (o->phase == WV_RISE) {
            o->vy = o->vy * (lift ? 0x120 : 0x140) / 256;
            if (o->vy < (lift ? -0x280 : -0x1C0)) o->vy = lift ? -0x280 : -0x1C0;
            if (o->aux - px(o->y) > (lift ? 30 : 44)) o->phase = WV_SLOW;
        } else {
            o->vy = o->vy * (lift ? 0xF4 : 0xF0) / 256;
            if (o->vy > -0x80) o->vy = -0x80;
            if (o->vy == -0x80 && o->aux - px(o->y) > 60) { o->phase = WV_TOP; o->timer = lift ? 5 : 10; }
        }
        if (wall(o, px(o->x), px(o->y) - 19)) { o->phase = WV_FALL; o->vy = lift ? 0x180 : 0x100; }
    } else if (o->phase == WV_TOP) {
        if (!--o->timer) { o->phase = WV_FALL; o->vy = lift ? 0x180 : 0x100; }
    } else if (o->phase == WV_FALL) {
        o->y += o->vy;
        if (!lift && (o->vy += 0x40) > 0x500) o->vy = 0x500;
        if (px(o->y) >= o->aux) { o->y = (int32_t)o->aux * 256; o->vy = 0; o->phase = WV_REST; }
    }
    /* motions 0-2, the lift's 3-5: still; a flame; the flame small */
    const int f = lift ? 5 : 0, t = R(0xF3);
    en_hold(o, o->phase == WV_REST ? f : o->phase == WV_FALL ? f + 3 + (t / 5 & 1) : f + 1 + (t / 3 & 3));
    if (o->phase == WV_FALL && under) box(o, 6, lift ? 3 : 5, 24, 52);
    else solid_box(o, o->phase == WV_REST ? 0x90 : 0x20, 24, 24);   /* (9: solid, and shots hit it; 2: they bounce) */
    o->hidden = 0;
    en_carry(o, ride, x0, y0);
}

/* ---- The fort (FORT 01010400, Blade Man's mini-boss; class $802F5C50: init $800B9460, run $800B9698; its parts $802F5E88,
 * class 2 index $12, per-state tables at +$18 / +$40, offsets at +$F8; Normal's numbers from the r13 tables).
 * Its body (set $24 frame 0, 130 x 104, standing on the floor below the placement) is more than sprites can show: it is drawn
 * into the background (fort_bg), with the shutter of its gate (set $25 frames 0-4) over it, in BG rows the room lends it;
 * the tiles come from those its room and the next do not use, and go back when the camera has left (fort_tick).
 * Parts (sprites, set $25): the centre window 52 px up (24 hits), two tower windows +-48 px across, 84 up (14 hits each),
 * cannons on the towers (104 up) and what comes out of them. Round: 30 frames, then the window looks down (28 frames)
 * and the gate opens (frames 1-4, 6 ticks each): two tanks, 40 frames apart, on two lanes (the floor $200, 16 px up $2C0,
 * the first random), then it closes. Then each living tower in turn (the first random): the centre blinks and looks
 * at it 30 frames, the tower blinks, looks at the centre 30 frames, then at Mega Man; its cannon turns (a step every
 * 8 frames) to one of 5 angles by his distance (over 96 / 48 px: 2 / 1 steps from straight up), 20 frames, fires a shell
 * that falls where he is ($800BD70C: up at $400 but level, across his distance over the time it takes, at least $200,
 * straight up at most $200; +$40 a frame down up to $700), 20 frames, turns back. The centre beaten: explosions round it
 * (15 frames apart, 60 frames), the gate stays open and lets out two tanks every 160 frames; once both towers are beaten
 * too, 60 frames, then a white flag rises (16 px), 120 frames, and the way on opens. Until then Mega Man is kept in the room.
 * Stage RAM: FS_*. phase FM_* (the centre) or FP_* (a part). */
enum { FB_W = 144, FB_H = 112, FB_OPEN = 4, FB_NONE = 5, FB_PICS = 6 };
enum { FC_BROWN = 1, FC_OLIVE, FC_GREY, FC_DARK, FC_GREEN, FC_MAGENTA, FC_BLACK, FC_N };
enum { FS_ON, FS_PAGE, FS_X, FS_Y, FS_GATE, FS_FIRE, FS_TOWER, FS_TOWER_R, FS_DEAD, FS_LANE };
enum { FM_INIT, FM_WAIT, FM_LOOK, FM_GATE, FM_VOLLEY, FM_DIE, FM_DONE,
       FP_TOWER = 0x80, FP_CANNON = 0x90, FP_TANK = 0xA0, FP_SHELL = 0xB0, FP_FLAG = 0xC0, FP_BOOM = 0xD0, FP_EYE = 0xE0 };
enum { FT_INIT = FP_TOWER, FT_IDLE, FT_BLINK, FT_SEE, FT_AIM, FT_BACK, FT_DEAD };
enum { FN_INIT = FP_CANNON, FN_IDLE, FN_TURN, FN_HOLD, FN_FIRE, FN_HOME };
static uint8_t s_fpic[FB_PICS][FB_H][FB_W];               /* FC_*, 0 nothing; [y + FB_H][x + FB_W / 2] from the floor's centre */
static uint8_t s_fnes[FC_N];
static int s_fmade;                                       /* 1 made, -1 not possible */
static uint8_t s_fslot[256], s_fdirty[32];
static int s_fnslot, s_fslot_at = -1;                    /* the free tiles of stage * 256 + page */
static int s_fpage = -1, s_fk, s_fx, s_fy, s_fg;          /* the fort being drawn: page (-1 none), crossover stage, floor centre, gate picture */
static int s_fbulb;                                       /* 1: it is Sheep Man's light bulb (mm6_e10_mini.h: bulb_draw) */
static void bulb_draw(int s, int page);
static const uint8_t k_ftri[3][3] = {{FC_BROWN, FC_OLIVE, FC_GREY}, {FC_BROWN, FC_DARK, FC_GREEN}, {FC_MAGENTA, FC_BROWN, FC_OLIVE}};
static const uint8_t k_fone[3] = {FC_BROWN, FC_OLIVE, FC_GREEN};   /* (one row only: while the next room scrolls in) */
static int set_nes(unsigned set, int i, uint8_t *out)
{
    uint32_t n;
    const uint8_t *f = part(F_FNT, set, &n);
    const uint32_t pal = f && n >= 20 ? 20 + be16(f + 4) * 8u : 0;
    if (!pal || pal + 32 > n) return 0;
    *out = mm6_select_mm9_color(be16(f + pal + 2 * (unsigned)i));
    return 1;
}
static int fort_pictures(void)
{
    if (s_fmade) return s_fmade > 0;
    static uint8_t c[FB_H][FB_W];
    static const uint8_t c24[16] = {0, FC_BROWN, FC_OLIVE, FC_GREY, FC_BLACK, 0, 0, 0, 0, 0, 0, 0, 0, FC_BLACK, FC_DARK, FC_GREEN};
    const int g10 = s_g10;
    int ok = 1;
    s_g10 = 1;
    s_fmade = -1;
    memset(c, 0, sizeof c);
    ok &= layout_put(0x24, 0, c[0], FB_W, FB_H, FB_W / 2, FB_H);
    const uint8_t *cc = (const uint8_t *)c;
    for (int g = 0; g < FB_PICS; ++g)
        for (int i = 0; i < FB_W * FB_H; ++i) ((uint8_t *)s_fpic[g])[i] = c24[cc[i] & 15];
    for (int g = 0; ok && g < FB_NONE; ++g) {
        memset(c, 0, sizeof c);
        ok &= layout_put(0x25, (unsigned)g, c[0], FB_W, FB_H, FB_W / 2, FB_H);
        for (int i = 0; i < FB_W * FB_H; ++i) if (cc[i]) ((uint8_t *)s_fpic[g])[i] = cc[i] == 5 ? FC_MAGENTA : FC_BLACK;
    }
    s_fnes[FC_BLACK] = 0x0F;
    ok = ok && set_nes(0x24, 1, &s_fnes[FC_BROWN]) && set_nes(0x24, 2, &s_fnes[FC_OLIVE]) && set_nes(0x24, 3, &s_fnes[FC_GREY]) &&
         set_nes(0x24, 14, &s_fnes[FC_DARK]) && set_nes(0x24, 15, &s_fnes[FC_GREEN]) && set_nes(0x25, 5, &s_fnes[FC_MAGENTA]);
    s_g10 = g10;
    s_fmade = ok ? 1 : -1;
    return ok;
}
/* the tiles neither the page nor the next shows (nor switch cells there); the light bulb is gone when the next comes, and it draws the belts itself */
static void fort_slots(int s, int page)
{
    if (s_fslot_at == s * 256 + page) return;
    uint8_t used[256] = {1};
    for (int p = page; p <= page + !s_fbulb; ++p)
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                uint8_t t[4], pal;
                if (s_fbulb && y == 13 && ((x > 0 && x < 6) || (x > 9 && x < 15))) continue;
                if (mm6x9_cell(s, p, x, y, t, &pal) >= 0) for (int q = 0; q < 4; ++q) used[t[q]] = 1;
                if (mm6x9_alt(s, p, x, y, t, &pal) > 0) for (int q = 0; q < 4; ++q) used[t[q]] = 1;
            }
    s_fnslot = 0;
    for (int i = 1; i < 256; ++i) if (!used[i]) s_fslot[s_fnslot++] = (uint8_t)i;
    s_fslot_at = s * 256 + page;
}
static void fort_restore(int s)
{
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len), *bg = mm6x9_chr(s);
    s_fpage = -1;
    if (!chr || len < 0x2000) return;
    for (unsigned i = 0; i < 256; ++i)
        if (s_fdirty[i >> 3] >> (i & 7) & 1)
            for (unsigned k = 0; k < 16; ++k) if (chr[i * 16 + k] != bg[i * 16 + k]) cyc_mod_chr_poke((uint16_t)(i * 16 + k), bg[i * 16 + k]);
    memset(s_fdirty, 0, sizeof s_fdirty);
}
static long nes_d(uint8_t a, uint8_t b)
{
    const uint32_t p = a == 0x0F ? 0 : mm6_select_nes_rgb(a), q = b == 0x0F ? 0 : mm6_select_nes_rgb(b);
    long d = 0;
    for (int k = 0; k < 24; k += 8) { const long e = (long)(p >> k & 255) - (long)(q >> k & 255); d += e * e; }
    return d;
}
/* a picture (w x h, its left top at world x, y; codes 1 .. nc - 1, 0 nothing) into the page's cells over what is there: each in the one of the
 * nr BG rows rr[] with the colours c3[] nearest to its own (nes[]) */
enum { BGP_N = 24 };
typedef struct { const uint8_t *pic, *nes; int w, h, nc, solid; } BgPic;   /* solid: only black becomes black */
static void bg_pic(int s, int page, int x, int y, const BgPic *b, int nr, const int rr[], const uint8_t (*c3)[3])
{
    const uint8_t *bg = mm6x9_chr(s), *pal = mm6x9_page_palette(s, page);
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!chr || len < 0x2000) return;
    uint8_t near[BGP_N][3];                               /* the code's colour in each set: 0 black, 1-3 */
    long err[BGP_N][3];
    for (int i = 0; i < nr; ++i)
        for (int v = 1; v < b->nc; ++v) {
            near[v][i] = 0; err[v][i] = b->solid && b->nes[v] != 0x0F ? 0x7FFFFFFF : nes_d(b->nes[v], 0x0F);
            for (int k = 0; k < 3; ++k) { const long d = nes_d(b->nes[v], c3[i][k]); if (d < err[v][i]) { err[v][i] = d; near[v][i] = (uint8_t)(k + 1); } }
        }
    fort_slots(s, page);
    const int cam = R(0x57) << 8 | R(0x56);
    static uint8_t t[256][16];
    int used = 0;
    #define FPIC(X, Y) ((X) - x >= 0 && (X) - x < b->w && (Y) - y >= 0 && (Y) - y < b->h ? b->pic[((Y) - y) * b->w + (X) - x] : 0)
    for (int cy = y >> 4; cy <= (y + b->h - 1) >> 4; ++cy)
        for (int cx = x >> 4; cx <= (x + b->w - 1) >> 4; ++cx) {
            uint8_t tile[4], p;
            if (cy < 0 || cx < 16 * page || cx >= 16 * (page + 1) || mm6x9_cell(s, page, cx & 15, cy, tile, &p) < 0) continue;
            long e[3] = {0, 0, 0};
            int any = 0;
            for (int i = 0; i < 256; ++i) {
                const int v = FPIC(cx * 16 + (i & 15), cy * 16 + (i >> 4));
                if (!v) continue;
                any = 1;
                for (int k = 0; k < nr; ++k) e[k] += err[v][k];
            }
            if (!any) {                                   /* (it may have been there a frame ago) */
                if (b->solid && cy != 13) en_put_cell(cx * 16, cy * 16, tile, p);
                continue;
            }
            int k = 0;
            for (int j = 1; j < nr; ++j) if (e[j] < e[k]) k = j;
            for (int q = 0; q < 4; ++q) {
                uint8_t n[16] = {0}, blank = 0;
                for (int yy = 0; yy < 8; ++yy)
                    for (int xx = 0; xx < 8; ++xx) {
                        const int v0 = FPIC(cx * 16 + (q & 1) * 8 + xx, cy * 16 + (q >> 1) * 8 + yy);
                        int v = v0 ? near[v0][k] : 0;
                        if (!v0) {                        /* the room's own picture there, in these colours */
                            const uint8_t *r = bg + tile[q] * 16;
                            const int c = (r[yy] >> (7 - xx) & 1) | (r[yy + 8] >> (7 - xx) & 1) << 1;
                            v = c ? near_body(pal[p * 4 + c], c3[k]) : 0;
                        }
                        n[yy] |= (uint8_t)((v & 1) << (7 - xx)); n[yy + 8] |= (uint8_t)((v >> 1) << (7 - xx));
                        blank |= (uint8_t)v;
                    }
                if (!blank) { tile[q] = 0; continue; }
                int j = 0;
                while (j < used && memcmp(t[j], n, 16)) ++j;
                if (j >= s_fnslot) { tile[q] = 0; continue; }   /* (none left) */
                if (j == used) memcpy(t[used++], n, 16);
                tile[q] = s_fslot[j];
            }
            if (cx * 16 >= cam + 16) en_put_cell(cx * 16, cy * 16, tile, rr[k]);   /* (scrolling: only what is well on the screen; the tiles stay put) */
        }
    #undef FPIC
    for (int j = 0; j < used; ++j) {
        const unsigned at = s_fslot[j] * 16u;
        s_fdirty[s_fslot[j] >> 3] |= (uint8_t)(1u << (s_fslot[j] & 7));
        if (memcmp(chr + at, t[j], 16)) for (unsigned i = 0; i < 16; ++i) cyc_mod_chr_poke((uint16_t)(at + i), t[j][i]);
    }
}
/* the body with gate picture g, its floor's centre at world x, y, into the BG rows `rows` (bits 1-3), a set of colours each */
static void fort_bg(int stage, int page, int x, int y, int g, unsigned rows)
{
    int nr = 0, rr[3];
    uint8_t c3[3][3];
    if (!fort_pictures()) return;
    for (int r = 1; r < 4; ++r) if (rows >> r & 1) rr[nr++] = r;
    if (!nr) return;
    for (int i = 0; i < nr; ++i) {
        const uint8_t *tri = nr == 1 ? k_fone : k_ftri[i];
        for (int k = 0; k < 3; ++k) c3[i][k] = s_fnes[tri[k]];
        put_colours(0x0361 + 4 * rr[i], c3[i]);
    }
    const BgPic b = {s_fpic[g][0], s_fnes, FB_W, FB_H, FC_N, 0};
    bg_pic(mm6x_x9_stage(stage), page, x - FB_W / 2, y - FB_H, &b, nr, rr, (const uint8_t (*)[3])c3);
}
/* once a frame in an MM10 stage (MM6 clears the objects when a room changes, so the body is drawn here): while the camera is
 * on the fort's room, in the rows the room does not use; while the next scrolls in, in the row neither does. The tiles go
 * back once the camera has left. */
static void fort_tick(int k)
{
    if (s_fpage < 0) return;
    if (k != s_fk) { s_fpage = -1; memset(s_fdirty, 0, sizeof s_fdirty); return; }   /* (another stage: its own tiles) */
    const int s = mm6x_x9_stage(k), page = s_fpage;
    if (R(0x57) != page) { fort_restore(s); return; }
    if (s_fbulb) { bulb_draw(s, page); return; }
    const int still = !R(0x56);
    unsigned rows = 0;
    for (int r = 1; r < 4; ++r) if (still ? !mm6x9_row_own(s, page, r) : mm6x9_row_free(s, page, r)) rows |= 1u << r;
    if (still) mm6x9_lend_rows(page, rows);
    fort_bg(k, page, s_fx, s_fy, s_fg, rows);
}
/* m16: the window blinks (frames 20:16 21:4 20:12 21:6 20), t frames in */
static int fort_blink(int t) { return t < 16 ? 20 : t < 20 ? 21 : t < 32 ? 20 : t < 38 ? 21 : 20; }
static const int8_t k_fmuzzle[5][2] = {{-20, -8}, {-15, -16}, {0, -23}, {15, -16}, {20, -8}};   /* $802F6130 */
static const int8_t k_fboom[5][2] = {{0, 0}, {-40, -32}, {40, -32}, {-40, 32}, {40, 32}};       /* $802F5CB8 (from the centre window) */
static int fort_alive(int slot) { return slot && en_slot_kind(slot) == T_FORT10 && R(O_PHASE + slot) >= FT_INIT && R(O_PHASE + slot) < FT_DEAD; }
static void fort_part(Obj *o)
{
    uint8_t *m = sram();
    int x, y; en_player_pos(&x, &y);
    if (o->phase == FP_BOOM) { harmless(o); o->hidden = 1; o->fate = 5; return; }
    if (!m[FS_ON]) { o->fate = 2; return; }
    if (o->phase == FP_EYE) {                             /* below a tower window: its hits are the window's (aux) */
        const uint8_t v = R(O_INBOX + o->slot);
        W(O_INBOX + o->slot, 0);
        if (!fort_alive(o->aux)) { o->fate = 2; return; }
        if (v && !R(O_INBOX + o->aux)) W(O_INBOX + o->aux, v);
        box(o, 1, 0, 24, 20); o->hidden = 1; en_hold(o, 20);
        return;
    }
    if (o->phase >= FP_FLAG) {                            /* the flag: rises 16 px, waves (m23: frames 28-31, 8 ticks each) */
        harmless(o);
        if (o->timer < 16) { ++o->timer; o->y -= 256; }
        en_hold(o, 28 + (R(0xF3) >> 3 & 3));
        return;
    }
    if (o->phase >= FP_SHELL) {
        if (o->phase < (FP_SHELL | 8)) {                  /* aimed: up at $400 (level: 0), across in the time it falls to him */
            const int d0 = o->phase & 7, dx = abs(x - px(o->x));
            int h = y + 12 - px(o->y); if (h < 16) h = 16;
            o->vy = d0 == 0 || d0 == 4 ? 0 : -0x400;
            const int t = (int)isqrt((uint32_t)(8 * h)) + -o->vy / 64;
            int vx = dx * 256 / (t > 0 ? t : 1);
            if (d0 == 2) { if (vx > 0x200) vx = 0x200; } else if (vx < 0x200) vx = 0x200;
            o->vx = d0 < 2 || (d0 == 2 && x < px(o->x)) ? -vx : vx;
            o->hp = 1; o->phase = FP_SHELL | 8;
        }
        box(o, 1, 3, 10, 10);
        if (en_take_hits(o)) { o->fate = 5; return; }
        en_hold(o, 19);
        o->x += o->vx; o->y += o->vy;
        o->vy = o->vy + 0x40 > 0x700 ? 0x700 : o->vy + 0x40;
        if (o->vy > 0 && wall(o, px(o->x), px(o->y) + 6)) { SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = 5; return; }
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    if (o->phase >= FP_TANK) {                            /* comes out of the gate (frame 5, 30 frames), then drives at him (wheels: m4) */
        const int lane = o->phase & 1;
        if (m[FS_ON] == 2 || (m[FS_DEAD] & 7) == 7) { SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); o->fate = 5; return; }
        if (!(o->phase & 8)) { o->hp = 1; o->timer = 30; o->phase = FP_TANK | 8 | lane; }
        if (o->phase & 4) {                               /* (its box only once it drives: $800BC498, the hit data at $802F5F20) */
            box(o, 1, 4, 30, 14);
            if (en_take_hits(o) == 2) return;
            o->x += o->vx;
            en_hold(o, 6 + (o->timer = (uint8_t)((o->timer + 1) % 18)) / 6);
            if (en_offscreen(o) || wall(o, px(o->x) + (o->vx > 0 ? 16 : -16), px(o->y))) o->fate = 2;
            return;
        }
        harmless(o);
        en_hold(o, 5);
        if (--o->timer) return;
        o->vx = (x > px(o->x) ? 1 : -1) * (lane ? 0x2C0 : 0x200); o->phase |= 4; o->timer = 0;
        return;
    }
    if (o->phase >= FP_CANNON) {                          /* aux: the angle (0 left .. 2 up .. 4 right) | its tower's slot << 3 */
        const int d0 = o->aux & 7, tw = o->aux >> 3;
        harmless(o);
        if (o->phase == FN_INIT) o->phase = FN_IDLE;
        if (o->phase != FN_IDLE && !fort_alive(tw)) { o->phase = FN_IDLE; }
        en_hold(o, o->phase == FN_FIRE && o->timer > 16 ? 10 + 2 * d0 : 9 + 2 * d0);
        switch (o->phase) {
        case FN_TURN:                                     /* vx: the angle it turns to */
            if (o->timer && --o->timer) break;
            if (d0 == o->vx) { o->phase = FN_HOLD; o->timer = 20; break; }
            o->aux = (o->aux & ~7) | (d0 + (o->vx > d0 ? 1 : -1)); o->timer = 8;
            break;
        case FN_HOLD:
            if (--o->timer) break;
            child(o, px(o->x) + k_fmuzzle[d0][0], px(o->y) + k_fmuzzle[d0][1], 0, FP_SHELL | d0);
            SFX10(SE10_EM_CANNON, SE9_CANNON, 0x27);
            o->phase = FN_FIRE; o->timer = 20;
            break;
        case FN_FIRE: if (!--o->timer) { o->phase = FN_HOME; o->timer = 8; } break;   /* (Normal: one shell) */
        case FN_HOME:
            if (--o->timer) break;
            if (d0 == 2) { o->phase = FN_IDLE; break; }
            o->aux = (o->aux & ~7) | (d0 + (d0 < 2 ? 1 : -1)); o->timer = 8;
            break;
        }
        return;
    }
    /* a tower window. aux: its side | its cannon's slot << 1; timer: frames */
    const int side = o->aux & 1, cn = o->aux >> 1;
    if (o->phase == FT_INIT) { o->hp = 7; o->phase = FT_IDLE; }
    if (o->phase == FT_DEAD) { harmless(o); en_hold(o, 27); return; }
    box(o, 1, 0, 24, 12);
    if (en_take_hits(o) == 2) {
        o->fate = 0; o->hp = 1; o->phase = FT_DEAD; harmless(o);
        m[FS_DEAD] |= (uint8_t)(2 << side);
        if (m[FS_FIRE] == side + 1) m[FS_FIRE] = 0;
        child(o, px(o->x), px(o->y), 0, FP_BOOM);
        if (cn && en_slot_kind(cn) == T_FORT10 && (R(O_PHASE + cn) & 0xF0) == FP_CANNON) W(O_PHASE + cn, FP_BOOM);
        SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27);
        return;
    }
    switch (o->phase) {
    case FT_IDLE:
        en_hold(o, 20);
        if (m[FS_FIRE] == side + 1) { o->phase = FT_BLINK; o->timer = 0; }
        break;
    case FT_BLINK:
        en_hold(o, fort_blink(o->timer));
        if (++o->timer >= 39) { o->phase = FT_SEE; o->timer = 30; }
        break;
    case FT_SEE:                                          /* at the centre ($7270), then at him; its cannon fires */
        en_hold(o, side ? 24 : 25);
        if (--o->timer) break;
        o->phase = FT_AIM;
        if (cn && en_slot_kind(cn) == T_FORT10 && R(O_PHASE + cn) == FN_IDLE) {
            const int dx = x - px(o->x), a = abs(dx) > 96 ? 2 : abs(dx) > 48 ? 1 : 0;
            W(O_PHASE + cn, FN_TURN); W(O_TIMER + cn, 1);
            W(O_VX + cn, 0); W(O_VXSUB + cn, (uint8_t)(dx < 0 ? 2 - a : 2 + a));
        }
        break;
    case FT_AIM:
        en_hold(o, abs(x - px(o->x)) > 32 ? (x > px(o->x) ? 25 : 24) : 26);
        if (cn && en_slot_kind(cn) == T_FORT10 && R(O_PHASE + cn) != FN_IDLE && (R(O_PHASE + cn) & 0xF0) == FP_CANNON) break;
        o->phase = FT_BACK; o->timer = 0;
        break;
    case FT_BACK:
        en_hold(o, fort_blink(o->timer));
        if (++o->timer >= 39) { o->phase = FT_IDLE; if (m[FS_FIRE] == side + 1) m[FS_FIRE] = 0; }
        break;
    }
}
static void fort_tank(Obj *o, int x0, int f)
{
    uint8_t *m = sram();
    child(o, x0, f - 8 - 16 * m[FS_LANE], 0, FP_TANK | m[FS_LANE]);
    m[FS_LANE] ^= 1;
}
static void ai_fort10(Obj *o)
{
    if (o->phase >= FP_TOWER) { fort_part(o); return; }
    uint8_t *m = sram();
    if (o->phase == FM_INIT) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        const Mm2Obj *b = place_of(o, i);
        const int x = b->screen * 256 + b->x, f = b->y + 52;
        memset(m, 0, EN_STAGE_RAM);
        m[FS_ON] = 1; m[FS_PAGE] = b->screen; m[FS_X] = b->x; m[FS_Y] = (uint8_t)f; m[FS_LANE] = (uint8_t)(rnd(o) & 1);
        for (int side = 0; side < 2; ++side) {
            const int cx = x + (side ? 48 : -48), tw = child(o, cx, f - 84, 0, FT_INIT), cn = child(o, cx, f - 104, 0, FN_INIT);
            if (tw >= 0) {
                W(O_AUX + tw, (uint8_t)(side | (cn >= 0 ? cn : 0) << 1)); m[FS_TOWER + side] = (uint8_t)tw;
                const int eye = child(o, cx, f - 66, 0, FP_EYE);  /* (MM6's jump-shot reaches 65 px up: the window, 76-88, gets 20 px more below it) */
                if (eye >= 0) W(O_AUX + eye, (uint8_t)tw);
            }
            if (cn >= 0) W(O_AUX + cn, (uint8_t)(2 | (tw >= 0 ? tw : 0) << 3));
            if (tw < 0) m[FS_DEAD] |= (uint8_t)(2 << side);
        }
        o->phase = FM_WAIT; o->timer = 30;
    }
    const int page = m[FS_PAGE], x0 = page * 256 + m[FS_X], f = m[FS_Y];
    s_fpage = page; s_fbulb = 0; s_fk = o->stage; s_fx = x0; s_fy = f; s_fg = m[FS_GATE];   /* (drawn by fort_tick) */
    if (m[FS_ON] == 1) MM6_EACH_PLAYER if (R(O_XPAGE) == page && R(O_X) > 0xE8) W(O_X, 0xE8);   /* (kept in the room) */
    if (o->phase < FM_DIE) {
        box(o, 1, 0, 24, 12);
        if (en_take_hits(o) == 2) {
            o->fate = 0; o->hp = 1; o->phase = FM_DIE; o->aux = 0; o->timer = 0; o->vx = 0;
            m[FS_DEAD] |= 1; m[FS_FIRE] = 0; m[FS_GATE] = FB_NONE;
            SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27);
        }
    } else harmless(o);
    switch (o->phase) {
    case FM_WAIT:
        en_hold(o, fort_blink(30 - o->timer));
        if (!--o->timer) { o->phase = FM_LOOK; o->timer = 28; }
        break;
    case FM_LOOK:
        en_hold(o, 26);
        if (!--o->timer) { o->phase = FM_GATE; o->aux = 0; o->timer = 24; SFX10(SE10_EM_SHUTTER, SE9_SHUTTER, 0x30); }
        break;
    case FM_GATE:                                         /* aux: opening, two tanks, closing, a rest */
        en_hold(o, fort_blink(R(0xF3) & 63));
        if (o->aux == 0) m[FS_GATE] = (uint8_t)(1 + (24 - o->timer) / 6 > FB_OPEN ? FB_OPEN : 1 + (24 - o->timer) / 6);
        if (o->aux == 4) m[FS_GATE] = (uint8_t)(o->timer > 0 ? FB_OPEN - (24 - o->timer) / 6 : 0);
        if (--o->timer > 0) break;
        switch (o->aux++) {
        case 0: o->timer = 40; break;
        case 1: fort_tank(o, x0, f); o->timer = 40; break;
        case 2: fort_tank(o, x0, f); o->timer = 10; break;
        case 3: o->timer = 24; SFX10(SE10_EM_SHUTTER, SE9_SHUTTER, 0x30); break;
        case 4: m[FS_GATE] = 0; o->timer = 5; break;
        default: o->phase = FM_VOLLEY; o->aux = 0; break;
        }
        break;
    case FM_VOLLEY: {                                     /* vx: turns left; vy: the tower */
        const int live = fort_alive(m[FS_TOWER]) | fort_alive(m[FS_TOWER_R]) << 1;
        if (o->aux == 0) {
            if (!live) { o->phase = FM_WAIT; o->timer = 30; break; }
            o->vx = live == 3 ? 2 : 1; o->vy = live == 3 ? rnd(o) & 1 : live >> 1;
            o->aux = 1; o->timer = 0;
        }
        if (o->aux == 1) {
            en_hold(o, fort_blink(o->timer));
            if (++o->timer >= 39) { o->aux = 2; o->timer = 30; m[FS_FIRE] = (uint8_t)(o->vy + 1); }
        } else if (o->aux == 2) {
            en_hold(o, o->vy ? 23 : 22);
            if (!--o->timer) o->aux = 3;
        } else {
            en_hold(o, 20);
            if (m[FS_FIRE]) break;
            if (--o->vx > 0 && (live >> (o->vy ^ 1) & 1)) { o->vy ^= 1; o->aux = 1; o->timer = 0; }
            else { o->phase = FM_WAIT; o->timer = 30; }
        }
        break;
    }
    case FM_DIE:                                          /* aux: the explosions, the towers, 60 frames, the flag, 120 frames */
        en_hold(o, 27);
        if (o->aux < 3 && (++o->vx == 40 || o->vx == 80)) fort_tank(o, x0, f);
        if (o->vx >= 200) o->vx = 0;
        if (o->aux == 0) {
            if (o->timer % 15 == 0 && o->timer < 60) { const int k = o->timer / 15 % 5; child(o, px(o->x) + k_fboom[k][0], px(o->y) + k_fboom[k][1], 0, FP_BOOM); SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x27); }
            if (++o->timer >= 60) { o->aux = 1; SND10(SE10_EM_COLLAPSE); }   /* (MM10's shaking step, $800BA254) */
        } else if (o->aux == 1) {
            if ((m[FS_DEAD] & 6) == 6) { o->aux = 2; o->timer = 60; }
        } else if (o->aux == 2) {
            if (!--o->timer) { o->aux = 3; o->timer = 120; child(o, x0 + 7, f - 60, 0, FP_FLAG); }
        } else if (!--o->timer) { o->phase = FM_DONE; m[FS_ON] = 2; en_screw(x0 + 84, 160); }   /* beside it */
        break;
    default: en_hold(o, 27); break;
    }
}

/* ---- Blade Man (class 1 index 0: record $802F2650, init $8009D748, run $8009D8F8; set $13) -------------------------
 * 28 hits, 20 frames without hits after one; no flinch, nothing changes with his hp, nothing is random. He goes round four
 * points of his room: the floor (0), the right wall (1), the ceiling (2), the left wall (3); DC 0 that way round, DC 1 the
 * other. From the floor he leaps (vy -$59D, gravity $40, vx |dx| / 30) away from Mega Man to the wall behind him; between
 * walls and the ceiling he flies straight ($700, x $F8/256 a frame down to $500) until a probe 6 px ahead / 24 px up meets
 * terrain. At a point (travel $8009DC8C, perch $8009E118) he clings 40 frames; shot meanwhile, he turns back (at most twice
 * running); then on the ceiling, or on a wall before the ceiling, a fan ($8009E3B8): 3 blades (5 in Superhero Mode, MM10's
 * Hard) 10 angle steps apart at Mega Man, kept to the lower half, $500 straight on, 30 frames' rest; on a wall before the
 * floor the dive ($8009E73C): the fan, 70 frames, then at $700 to Mega Man's x on the floor (54 to 200 px across, the side
 * his way round), a slide from $100 (x $F0/256 a frame), and he leaps again at once; on Hard he first dashes along the floor at
 * $500 (difficulty 3: MM10's Easy, Normal and Hard are 0, 1 and 3, $8067B6F0) and slides again. Blades (class $802F3420, $800A2530): 8 x
 * 8, 4 damage, can't be shot, gone off the screen or when he dies; a frame for each 7 angle steps ($802F340C / $802F33F8).
 * His air and dive pictures are drawn from their own origin (k_type free), which is his middle there, as MM10's is.
 * m: BM_*. phase = move << 4 | step; blades BL_SHOT | (his facing), aux = their angle (0 right, $40 down). */
enum { BL_INIT, BL_TRAVEL, BL_PERCH, BL_DIVE, BL_SHOT = 0x80 };
enum { BM_DC = MS_A, BM_POINT, BM_NEXT, BM_HIT, BM_REV, BM_L, BM_R, BM_C, BM_FLOOR, BM_FLAG };
static const uint8_t k_bl_to[4][2][2] = {{{0, 0}, {0, 0}}, {{228, 80}, {228, 88}}, {{144, 0}, {80, 0}}, {{1, 88}, {1, 80}}};   /* +$40 */
static const int8_t k_bl_probe[4][2] = {{0, 9}, {6, 0}, {0, -24}, {-6, 0}};                                                   /* +$20 */
static const uint8_t k_bl_mo_a[19] = {17, 17, 16, 16, 15, 15, 14, 14, 13, 13, 13, 14, 14, 15, 15, 16, 16, 17, 17};   /* $802F340C */
static const uint8_t k_bl_mo_b[19] = {9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 13, 12, 12, 11, 11, 10, 10, 9, 9};          /* $802F33F8 */
static int bl_angle(int dx, int dy)                                 /* atan2 as a byte */
{
    int best = 0; long most = -(1L << 40);
    for (int a = 0; a < 256; ++a) { long d = (long)dx * sin256((a << 8) + 0x4000) + (long)dy * sin256(a << 8); if (d > most) { most = d; best = a; } }
    return best;
}
static void bl_blade(Obj *o)
{
    if (!master_alive(T_BLADE10) || outside(o, 8)) { o->fate = 2; return; }
    const int a = o->aux & 255;
    if (!o->timer) { o->vx = 0x500 * sin256((a << 8) + 0x4000) / 256; o->vy = 0x500 * sin256(a << 8) / 256; o->timer = 1; }
    shot_box(o, 4, 8, 8);
    int i = a / 7 > 18 ? 18 : a / 7, his = o->phase & 1;
    if (his == (o->vx <= 0)) { o->right = o->vx <= 0; en_hold(o, k_bl_mo_a[i] + 4); }   /* (motions 9-17 are frames 13-21) */
    else { o->right = o->vx > 0; en_hold(o, k_bl_mo_b[i] + 4); }
    en_move_free(o);
}
static void bl_fan(Obj *o)
{
    uint8_t *m = sram();
    const int p = m[BM_POINT], x = px(o->x), y = px(o->y), n = s_mode >= 2 ? 5 : 3;
    int ox = p == 1 ? x - 24 : p == 3 ? x + 24 : x, oy = p == 2 ? y + 10 : y, st = p == 1 ? 10 : p == 3 ? -10 : m[BM_DC] ? -10 : 10;
    int mx, my; en_player_pos(&mx, &my);
    int first = bl_angle(mx - ox, my + HEAD - 8 - (y + 10)), last = (first + (n - 1) * st) & 255;
    if (p != 2) {
        if (last > 0x80 || first > 0x80) { first = o->right ? 0 : 0x80; st = o->right ? 10 : -10; }
    } else {
        if (last > 0x80) { if (last < 0xC0) { first = 0x80; st = -10; } else { first = 0; st = 10; } }
        if (first > 0x80) { if (first < 0xC0) { first = 0x80; st = -10; } else { first = 0; st = 10; } }
    }
    SFX10(SE10_EM_T_BLADE, SE9_SHOT, 0x23);               /* (Normal's: $802F2720 has $98 / $3F / $99 by difficulty) */
    for (int k = 0; k < n; ++k) { int s = child(o, ox, oy, o->right, BL_SHOT | o->right); if (s >= 0) W(O_AUX + s, (first + k * st) & 255); }
    MTRACE("fan at %d: %d + %d x %d\n", p, first, n, st);
}
static void bl_walls(Obj *o, int d, int dy)                           /* pushed out of walls d px to the sides */
{
    for (int i = 0; i < 16 && wall(o, px(o->x) + d, px(o->y) + dy); ++i) o->x -= 256;
    for (int i = 0; i < 16 && wall(o, px(o->x) - d, px(o->y) + dy); ++i) o->x += 256;
}
static void ai_blade10(Obj *o)
{
    if (o->phase >= BL_SHOT) { bl_blade(o); return; }
    uint8_t *m = sram();
    const int mv = o->phase >> 4, x0 = page_x(o);
    if (mv == BL_DIVE && (o->phase & 1)) box(o, 1, 5, 22, 22);
    else if (mv == BL_INIT || (mv == BL_DIVE && (o->phase & 15) >= 2)) box(o, 1, 5, 15, 24);
    else box(o, 1, 5, 15, 25);
    int r = en_boss_hits(o);
    if (r == 2) return;
    if (r == 1 && m[BM_HIT] == 0) m[BM_HIT] = 1;
    int t = ++o->timer;
    if (o->timer > 250) o->timer = 250;
    switch (o->phase) {
    case BL_INIT << 4: {
        for (int i = MS_LAST; i <= MS_J; ++i) m[i] = 0;
        settle(o); en_face_player(o);
        const int x = px(o->x), y = feet(o) - 8;
        int l = x, rr = x, c = y;
        while (l > x0 && !wall(o, l - 1, y)) --l;
        while (rr < x0 + 255 && !wall(o, rr, y)) ++rr;
        while (c > 0 && !wall(o, x, c - 1)) --c;
        if (l < x0 + 16) l = x0 + 16;                               /* (the border columns are walls, the door's too: Concrete Man's room) */
        if (rr > x0 + 240) rr = x0 + 240;
        m[BM_L] = (uint8_t)(l - x0); m[BM_R] = (uint8_t)(rr - x0); m[BM_C] = (uint8_t)c; m[BM_FLOOR] = (uint8_t)feet(o);
        m[BM_DC] = (uint8_t)o->right; m[BM_HIT] = 0xFF;                 /* (MM10: DC 0, Mega Man on his left) */
        MTRACE("room %d-%d, ceiling %d, floor %d\n", m[BM_L], m[BM_R], c, m[BM_FLOOR]);
        go(o, BL_TRAVEL);
        break; }
    case BL_TRAVEL << 4: {                                           /* set off */
        const int p = m[BM_POINT], dc = m[BM_DC] & 1, next = (p + (dc ? 3 : 1)) & 3;
        const int tx = x0 + m[BM_L] + k_bl_to[next][dc][0], ty = m[BM_C] + k_bl_to[next][dc][1];
        m[BM_NEXT] = (uint8_t)next; m[BM_FLAG] = 0;
        en_hold(o, 2);
        if (p == 0) {
            o->y = (int32_t)(m[BM_FLOOR] - 16) * 256;
            o->vy = -0x59D; o->vx = abs(tx * 256 - o->x) / 30;
            if (o->right) o->vx = -o->vx;
            o->phase = BL_TRAVEL << 4 | 1;
        } else {
            int dx = tx - px(o->x), dy = ty - px(o->y), d = (int)isqrt((uint32_t)(dx * dx + dy * dy));
            if (!d) d = 1;
            o->vx = 0x700 * dx / d; o->vy = 0x700 * dy / d;
            o->phase = BL_TRAVEL << 4 | 2;
        }
        MTRACE("travel %d -> %d (DC %d)\n", p, next, dc);
        break; }
    case BL_TRAVEL << 4 | 1: {                                       /* the leap from the floor */
        en_hold(o, 2);
        o->vy += 0x40; o->x += o->vx; o->y += o->vy;
        bl_walls(o, 11, 0);
        int below = floor_below(o, px(o->x), px(o->y)) - px(o->y);
        if (below > 72) m[BM_FLAG] = 1;
        else if (m[BM_FLAG] && o->vy > 0) goto arrive;
        if (t > 120) goto arrive;
        break; }
    case BL_TRAVEL << 4 | 2: {                                       /* a flight */
        const int next = m[BM_NEXT];
        en_hold(o, 2);
        if (t >= 2) {
            int vx = o->vx * 0xF8 / 256, vy = o->vy * 0xF8 / 256, d = (int)isqrt((uint32_t)(vx * vx + vy * vy)), low = s_mode >= 2 ? 0x580 : 0x500;   /* ($802F2850) */
            if (d < low && d) { vx = o->vx * low / (int)isqrt((uint32_t)(o->vx * o->vx + o->vy * o->vy)); vy = o->vy * low / (int)isqrt((uint32_t)(o->vx * o->vx + o->vy * o->vy)); }
            o->vx = vx; o->vy = vy;
        }
        o->x += o->vx; o->y += o->vy;
        if (wall(o, px(o->x) + k_bl_probe[next][0], px(o->y) + k_bl_probe[next][1]) || t > 150) goto arrive;
        break; }
    arrive:
        SFX10(SE10_EM_WALLLAND, SE9_LANDING, 0x23);       /* ($8009E024, $8009E0C4) */
        m[BM_POINT] = m[BM_NEXT]; o->vx = o->vy = 0;
        go(o, BL_PERCH);
        /* fall through: the perch starts this frame */
    case BL_PERCH << 4: {
        const int p = m[BM_POINT];
        if (p == 1) { o->x = (x0 + m[BM_R] - 5) * 256; o->right = 0; }
        if (p == 3) { o->x = (x0 + m[BM_L] + 5) * 256; o->right = 1; }
        if (p == 2) o->y = (m[BM_C] + 24) * 256;
        en_hold(o, p == 0 ? 0 : p == 2 ? 9 : 6);
        m[BM_HIT] = 0;
        o->phase = BL_PERCH << 4 | 1; o->timer = 0;
        break; }
    case BL_PERCH << 4 | 1: {                                        /* 40 frames: shot now, he turns back */
        const int p = m[BM_POINT];
        en_hold(o, p == 0 ? 0 : p == 2 ? 9 : 6);
        if (t < 40) break;
        if (m[BM_HIT] == 1) { if (m[BM_REV] < 2) { m[BM_DC] ^= 1; ++m[BM_REV]; MTRACE("turns back\n"); } else m[BM_REV] = 0; }
        else m[BM_REV] = 0;
        m[BM_HIT] = 0xFF;
        const int dc = m[BM_DC] & 1;
        if (p == 0) { en_face_player(o); m[BM_DC] = (uint8_t)o->right; go(o, BL_TRAVEL); break; }
        bl_fan(o);
        if (p == 2 || (p == 1 && !dc) || (p == 3 && dc)) step(o); else go(o, BL_DIVE);
        break; }
    case BL_PERCH << 4 | 2: {                                        /* 30 frames' rest after the fan */
        const int ceil = m[BM_POINT] == 2;
        en_hold(o, (ceil ? 10 : 7) + (t > 2));
        if (t >= 30) go(o, BL_TRAVEL);
        break; }
    case BL_DIVE << 4: {                                             /* 70 frames after the fan, then at Mega Man's x */
        en_hold(o, 7 + (t > 2));
        if (t < 70) break;
        const int dc = m[BM_DC] & 1;
        int mx, my; en_player_pos(&mx, &my);
        int dx = mx - px(o->x), dy = m[BM_FLOOR] - 10 - px(o->y);
        if (abs(dx) < 54) dx = dc ? -54 : 54;
        if (abs(dx) > 200) dx = dc ? -200 : 200;
        int d = (int)isqrt((uint32_t)(dx * dx + dy * dy));
        if (!d) d = 1;
        o->vx = 0x700 * dx / d; o->vy = 0x700 * dy / d;
        step(o);
        break; }
    case BL_DIVE << 4 | 1:
        en_hold(o, 12);
        o->x += o->vx; o->y += o->vy;
        if (wall(o, px(o->x), px(o->y) + 8) || t > 120) {
            const int dc = m[BM_DC] & 1;
            set_feet(o, m[BM_FLOOR]);
            o->x += dc ? 17 * 256 : -17 * 256;
            o->vx = dc ? -0x100 : 0x100; o->vy = 0;
            en_hold(o, 1);
            step(o);
            break;
        }
        bl_walls(o, 12, 8);
        break;
    case BL_DIVE << 4 | 2:                                           /* the slide */
        o->vx = o->vx * 0xF0 / 256;
        o->x += o->vx;
        if (o->vx < 0x20) { en_face_player(o); en_hold(o, 0); } else en_hold(o, 1);
        if (o->vx > 0 ? wall(o, px(o->x) + 12, feet(o) - 8) : o->vx < 0 && wall(o, px(o->x) - 12, feet(o) - 8)) o->vx = 0;
        if (!o->vx && s_mode >= 2 && !m[BM_FLAG]) {                  /* Hard ($8009EB4C): a dash along the floor first */
            en_face_player(o); en_hold(o, 0);
            m[BM_FLAG] = 1; o->vx = o->right ? 0x500 : -0x500; o->y = (int32_t)(m[BM_FLOOR] - 12) * 256;
            step(o);
            MTRACE("dash\n");
            break;
        }
        if (!o->vx) {
            en_face_player(o); en_hold(o, 0);
            m[BM_DC] = (uint8_t)o->right; m[BM_POINT] = 0;
            go(o, BL_TRAVEL);
        }
        break;
    case BL_DIVE << 4 | 3: {                                         /* 20 frames at least, to a wall or 32 px past Mega Man; then a slide */
        en_hold(o, 12);
        o->x += o->vx;
        const int d = o->right ? 12 : -12;
        int mx, my, hit = 0; en_player_pos(&mx, &my);
        for (int i = 0; i < 16 && wall(o, px(o->x) + d, px(o->y)); ++i) { o->x += o->right ? -256 : 256; hit = 1; }
        if (t < 20 || (!hit && (o->right ? mx > px(o->x) - 32 : mx <= px(o->x) + 32) && t < 90)) break;
        set_feet(o, m[BM_FLOOR]);
        o->vx = o->right ? 0x100 : -0x100;
        en_hold(o, 1);
        o->phase = BL_DIVE << 4 | 2; o->timer = 0;
        break; }
    default:
        go(o, BL_TRAVEL);
    }
}

/* Blocks the Commando Bomb's blast breaks (class 2 index $0F: init $800E65C8, run $800E67E4). The cells are the map's
 * (mm6_crossover9.c, cblock10: solid switch cells), and any explosive breaks them (mm6_crossover_crash_blast); this object, with no
 * picture of its own, waits for that and shows MM10's explosion and its sound ($1F). */
static void ai_cblock10(Obj *o)
{
    harmless(o); o->hidden = 1; en_hold(o, 0);
    const int i = placed(o), first = !o->phase;
    if (i < 0) { o->fate = 2; return; }
    const Mm2Obj *b = place_of(o, i);
    const int x = b->screen * 256 + (b->x & ~15), y = b->y & ~15;
    o->phase = 1;
    if (mm6_crossover_switch_at(o->stage, x, y, 0) >= 0) return;
    if (first) { o->fate = 2; return; }                   /* (broken before) */
    o->x = (x + (param(o, i) == 0 || param(o, i) == 3 || param(o, i) == 5 ? 16 : 8)) * 256; o->y = (y + 16) * 256; o->hidden = 0;
    SFX10(SE10_EXPLOSION, SE9_EXPLOSION, 0x35);
    o->fate = 5;
}

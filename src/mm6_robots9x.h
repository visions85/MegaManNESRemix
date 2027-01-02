/* [MM9] The enemies of the seven other stages; included by mm6_enemies9x.c after its helpers. Numbers are MM9's (DOL, enemy
 * classes from the master table $80268B00); conventions as for Concrete Man's enemies there. "t" in a state counts its
 * frames from 1, as the tables of the classes do. */

static int player_x(void) { int x, y; en_player_pos(&x, &y); return x; }
static int player_feet(void) { int x, y; en_player_pos(&x, &y); return y + HEAD; }
/* MM9's sound n (its table's number); silent without MM9's sound file */
static void sound9(int n)                                /* MM9's effect, or (no rockman9.brsar) an MM6 one: a rumble for the heavy ones, a shot */
{
    if (!mm6_music9_sfx(n)) SOUND(n == 0x42 || n == 0x47 || n == 0x4F || n == 0x50 || n == 0x51 || n == 0x54 ? 0x3B : 0x23);
}
/* from (x0, y0) to (x, y) at speed v */
static void aim_at(Obj *o, int x0, int y0, int x, int y, int v)
{
    int dx = x - x0, dy = y - y0, d = (int)isqrt((uint32_t)(dx * dx + dy * dy) * 256);
    if (!d) { d = 16; dx = 1; }
    o->vx = dx * v * 16 / d; o->vy = dy * v * 16 / d;
}
static void harmless(Obj *o) { W(O_INBOX + o->slot, 0); o->cls = 0; }
/* a shot nothing stops: w x h, damage */
static void shot_box(Obj *o, int damage, int w, int h) { W(O_INBOX + o->slot, 0); box(o, 0xD, damage, w, h); }

/* Met: under its helmet 64 frames, then opens when Mega Man is within 64 px; three pellets ($150, 0 and +-45 degrees) on
 * frame 17, shut again after 48. */
enum { ME_INIT, ME_HIDE, ME_OPEN, ME_SHOT = 0x80, ME_FLY = 0x84 };
static void ai_met(Obj *o)                               /* (T_MET_UP: a 1-UP for a helmet; opens within 64 px up and down too) */
{
    const int up = o->kd->type == T_MET_UP;
    if (o->phase >= ME_SHOT) {
        if (o->phase < ME_FLY) {
            int a = o->phase & 3;
            o->vx = a ? 0xED : 0x150; o->vy = a == 1 ? 0xED : a == 2 ? -0xED : 0;
            if (!o->right) o->vx = -o->vx;
            o->phase = ME_FLY;
        }
        shot_box(o, 2, 6, 6); en_hold(o, up ? 2 : 4); en_move_free(o);
        if (touches_player(o, 6, 6)) o->aux = 1; else if (o->aux) o->fate = 2;   /* (used up by him) */
        return;
    }
    int d = player_x() - px(o->x);
    if (o->phase == ME_INIT) { settle(o); en_face_player(o); o->phase = ME_HIDE; o->timer = 64; }
    if (o->phase == ME_HIDE) {
        box(o, 6, 2, 16, 8); en_hold(o, 0);
        if (en_take_hits(o) == 2) return;
        if (o->timer && --o->timer) return;
        if (d >= -64 && d < 64 && (!up || abs(player_feet() - feet(o)) < 64)) { en_face_player(o); o->phase = ME_OPEN; o->timer = 0; }
        return;
    }
    box(o, 1, 2, 16, 14);
    if (en_take_hits(o) == 2) return;
    ++o->timer;
    en_hold(o, o->timer < 48);
    if (o->timer == 17) {
        for (int i = 0; i < 3; ++i) child(o, px(o->x) + (o->right ? 8 : -8), feet(o) - 8, o->right, ME_SHOT | i);
        sound9(0x3D);
    }
    if (o->timer == 48) { o->phase = ME_HIDE; o->timer = 64; }
}

/* Shield attacker: to and fro over 128 px at $200 from where it is placed towards where Mega Man was; its front stops
 * shots but for the 26 frames it takes to turn. vy = the middle of its way. */
enum { SA_INIT, SA_FLY, SA_TURN };
static void ai_shield(Obj *o)
{
    if (o->phase == SA_INIT) {
        if (!en_player_placed()) { harmless(o); o->hidden = 1; return; }   /* (a restart: he is not there yet) */
        o->y += 8 * 256; en_face_player(o);
        o->vy = px(o->x) + (player_x() >= px(o->x) ? 64 : -64); o->phase = SA_FLY; o->timer = 0;
    }
    if (o->phase == SA_FLY) {
        box(o, 3, 3, 14, 30);
        if (en_take_hits(o) == 2) return;
        en_hold(o, o->timer < 3); o->timer = (o->timer + 1) % 6;
        o->x += o->right ? 0x200 : -0x200;
        int x = px(o->x), end = o->vy + (o->right ? 64 : -64), side = x + (o->right ? 8 : -8), turn = 0;
        if (o->right ? x > end : x < end) { o->x = end * 256; turn = 1; }
        else for (int dy = -15; dy <= 15; dy += 15)
            if (wall(o, side, px(o->y) + dy)) { o->x = (o->right ? (side & ~15) - 9 : (side | 15) + 9) * 256; turn = 1; break; }
        if (turn) { o->phase = SA_TURN; o->timer = 0; }
        return;
    }
    box(o, 1, 3, 14, 30);
    if (en_take_hits(o) == 2) return;
    int t = ++o->timer;
    if (t == 15) o->right = !o->right;
    en_hold(o, t < 5 ? 2 : t < 10 ? 3 : t < 15 ? 4 : t < 20 ? 3 : 2);
    if (t == 26) { o->phase = SA_FLY; o->timer = 0; }
}

/* Telly: its place (unseen) lets one out every 120 frames, at most three in all; every 10 frames it takes the longer way
 * to Mega Man at $50 (both ways when a distance is a whole number of pixels: MM9's own slip). Goes through walls. */
enum { TE_PLACE, TE_NEW = 0x80, TE_FLOAT };
static void ai_telly(Obj *o)
{
    if (o->phase == TE_PLACE) {
        harmless(o); o->hidden = 1; en_hold(o, 0);
        if (o->timer) { --o->timer; return; }
        int n = 0;
        for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) n += en_slot_kind(s) == T_TELLY && R(O_PHASE + s) >= TE_NEW;
        if (n < 3) child(o, px(o->x), px(o->y), 0, TE_NEW);
        o->timer = 119;
        return;
    }
    if (o->phase == TE_NEW) { o->phase = TE_FLOAT; o->timer = 10; o->vx = o->vy = 0; }
    box(o, 1, 2, 15, 15); o->right = 0;
    if (en_take_hits(o) == 2) return;
    en_hold(o, o->aux / 7); o->aux = (o->aux + 1) % 42;
    if (!--o->timer) {
        int32_t dx = en_get_x(0) - o->x, dy = en_get_y(0) - o->y;
        int both = !(dx & 255) || !(dy & 255), h = labs((long)dx) > labs((long)dy);
        o->vx = both || h ? dx > 0 ? 0x50 : -0x50 : 0; o->vy = both || !h ? dy > 0 ? 0x50 : -0x50 : 0;
        o->timer = 10;
    }
    en_move_free(o);
}

/* Disc: falls like a leaf from above the picture (36 frames a swing, 58 px each way), opens its spikes on the ground, waits 40
 * frames and skims along it: $80 to $300 in 10 frames, a hop at $80 away from a wall, off edges. Falling: aux = DI_*. */
enum { DI_INIT, DI_FALL, DI_LAND, DI_SKIM, DI_HOP };
enum { DI_SLOW = 1, DI_LEVEL = 2, DI_RIGHT = 4 };
static void ai_disc(Obj *o)
{
    if (o->phase == DI_INIT) { o->y = 4 * 256; o->vy = 0; o->aux = player_x() >= px(o->x) ? DI_RIGHT : 0; o->phase = DI_FALL; }
    if (o->phase == DI_FALL) {
        int a = o->aux; o->right = 0;
        o->y += o->vy; o->vy += a & DI_SLOW ? -0x30 : 0x30;
        if (!(a & DI_SLOW) && o->vy > 0x340) { o->vy = 0x340; a |= DI_SLOW | DI_LEVEL; }
        else if ((a & DI_SLOW) && o->vy < 0) { o->vy = 0; a = (a & ~DI_SLOW) ^ DI_RIGHT; }
        o->x += a & DI_RIGHT ? o->vy : -o->vy;
        int level = o->vy < 0x180 && (a & DI_LEVEL);
        box(o, 1, 3, 15, 9); en_hold(o, level ? 1 : a & DI_RIGHT ? 2 : 3);
        if (en_take_hits(o) == 2) return;
        if (!o->vy) a &= ~DI_LEVEL;
        o->aux = a;
        int y = px(o->y) + 4, side = px(o->x) + (a & DI_RIGHT ? 8 : -8), land = wall(o, px(o->x), y);
        if (land) y = (y & ~15) - 1;
        if (land || wall(o, side, y)) {
            set_feet(o, y + 1); en_face_player(o);
            o->vx = o->right ? 0x80 : -0x80; o->vy = 0; o->aux = 0; o->timer = 40; o->phase = DI_LAND;
        } else if (y > 240) o->fate = 2;
        return;
    }
    box(o, 1, 3, 17, 8);
    if (en_take_hits(o) == 2) return;
    en_hold(o, o->aux < 3 ? 8 : 4 + (o->aux - 3) / 3); if (++o->aux == 15) o->aux = 3;
    if (o->phase != DI_LAND) o->x += o->vx;
    if (o->phase == DI_SKIM) { o->vx += o->right ? 0x40 : -0x40; if (o->vx > 0x300) o->vx = 0x300; if (o->vx < -0x300) o->vx = -0x300; }
    o->y += o->vy; o->vy += 0x40;
    int down = o->vy > 0 && floor_at(o, px(o->x));
    if (down) o->vy = 0;
    if (feet(o) > 244) { o->fate = 2; return; }
    if (o->phase == DI_LAND) { if (!--o->timer) o->phase = DI_SKIM; return; }
    int r = o->vx >= 0, side = px(o->x) + (r ? 8 : -8);
    if (wall(o, side, feet(o) - 1)) {
        o->x = (r ? (side & ~15) - 9 : (side | 15) + 9) * 256;
        if (o->phase == DI_SKIM) {
            o->vx = -o->vx; o->right = !o->right;
            if (wall(o, px(o->x), feet(o))) { o->vx = o->right ? 0x80 : -0x80; o->vy = -0x200; o->phase = DI_HOP; return; }
        }
    }
    if (o->phase == DI_HOP && down) o->phase = DI_SKIM;
}

/* Welder: flies 95 px across and 43 down to Mega Man's side, pours 20 flames forward in 120 frames and leaves upwards. Its
 * front stops shots. A flame goes 34 px and out; all go out with the welder (aux = its slot). */
enum { WE_INIT, WE_IN, WE_SLOW, WE_WELD, WE_LEAVE, WE_FLAME = 0x80, WE_BURN, WE_OUT };
static void ai_welder(Obj *o)
{
    if (o->phase >= WE_FLAME) {
        if (o->phase == WE_FLAME) { o->phase = WE_BURN; o->timer = 17; o->vy = rnd(o) % 3; }
        if (o->phase == WE_BURN && (en_slot_kind(o->aux) != T_WELDER || R(O_PHASE + o->aux) >= WE_FLAME)) { o->phase = WE_OUT; o->timer = 7; }
        if (o->phase == WE_BURN) {
            shot_box(o, 4, 8, 8); en_hold(o, 2 + (o->vy + o->timer / 3) % 3);
            o->x += o->right ? 0x200 : -0x200;
            if (!--o->timer) { o->phase = WE_OUT; o->timer = 7; }
            return;
        }
        harmless(o); en_hold(o, o->timer > 4 ? 5 : 6);
        if (!--o->timer) o->fate = 2;
        return;
    }
    int go = o->aux ? 1 : -1;                             /* (the way it flies in) */
    if (o->phase == WE_INIT) {
        if (!en_player_placed()) { harmless(o); o->hidden = 1; return; }
        en_face_player(o); o->aux = player_x() >= px(o->x); go = o->aux ? 1 : -1;
        o->vx = 0; o->phase = WE_IN; o->timer = 35;
    }
    box(o, 3, 3, 18, 18); en_hold(o, R(0xF3) / 3 & 1);
    if (en_take_hits(o) == 2) return;
    switch (o->phase) {
    case WE_IN:
        o->x += o->vx + go * 14; o->vx += go * 0x1C; o->y += 0x13A;
        if (!--o->timer) { o->phase = WE_SLOW; o->timer = 15; }
        break;
    case WE_SLOW:
        if (o->timer > 1) { o->x += o->vx; o->vx -= go * 0x48; }
        if (!--o->timer) { o->phase = WE_WELD; o->timer = 120; sound9(0x43); }
        break;
    case WE_WELD:
        if (o->timer % 6 == 0) { int s = child(o, px(o->x) + (o->right ? 6 : -6), px(o->y) + 9, o->right, WE_FLAME); if (s >= 0) W(O_AUX + s, o->slot); }
        if (!--o->timer) { o->phase = WE_LEAVE; o->vy = 0; }
        break;
    default:
        o->y += o->vy; o->vy -= 0x10;
        if (px(o->y) < 2) o->fate = 2;
    }
}

/* Machine gun soldier: shield up he turns with Mega Man; 7 bullets in 88 frames, 8 apart, without it; after two bursts, or when
 * Mega Man is above him (80 % near, 20 % from 32 px), a jump. aux: bits 0-1 bursts, 2-3 jumps in a row, 4 = has rolled. */
enum { JO_INIT, JO_IDLE, JO_SHOOT, JO_JUMP, JO_BULLET = 0x80 };
static void ai_joe(Obj *o)
{
    if (o->phase == JO_BULLET) { shot_box(o, 2, 12, 5); en_hold(o, 4); o->x += o->right ? 0x300 : -0x300; return; }
    if (o->phase == JO_INIT) { settle(o); en_face_player(o); o->phase = JO_IDLE; o->timer = 40; o->aux = 0; }
    int bursts = o->aux & 3, jumps = o->aux >> 2 & 3, jump = 0;
    box(o, o->phase == JO_SHOOT ? 1 : 3, 3, o->phase == JO_JUMP ? 14 : 22, 24);
    if (en_take_hits(o) == 2) return;
    switch (o->phase) {
    case JO_IDLE:
        en_hold(o, 0); en_face_player(o);
        if (feet(o) - player_feet() <= 16) o->aux &= ~16;
        else if (!(o->aux & 16)) {
            int r = rnd(o) % 10;
            if (abs(player_x() - px(o->x)) < 32 ? r > 7 : r < 8) o->aux |= 16;
            else if (jumps < 3) jump = 1;
            else return;
        }
        if (!jump) {
            if (--o->timer) return;
            if (bursts < 2) { o->phase = JO_SHOOT; o->timer = 0; o->aux = bursts + 1; return; }
        }
        o->phase = JO_JUMP; o->vy = -0x480; o->aux = (jumps < 3 ? jumps + 1 : 3) << 2;
        break;
    case JO_SHOOT: {
        int t = ++o->timer;
        en_hold(o, t < 8 ? 1 : 2);
        if (t >= 32 && t <= 80 && t % 8 == 0) child(o, px(o->x) + (o->right ? 15 : -15), feet(o) - 10, o->right, JO_BULLET);
        if (t == 88) { o->phase = JO_IDLE; o->timer = 120; }
        break; }
    default:
        en_hold(o, 3);
        o->y += o->vy; o->vy += 0x40;
        if (feet(o) >= 30 && wall(o, px(o->x), feet(o) - 30)) { set_feet(o, ((feet(o) - 30) | 15) + 31); if (o->vy < 0) o->vy = 0; }
        if (o->vy > 0 && floor_at(o, px(o->x))) { o->phase = JO_IDLE; o->timer = 30; o->aux &= ~16; }
    }
}

/* Wall cannon: up and down its wall, at most 32 px from its place (aux), a ball every 146 frames. The ball slows down, flashes
 * and bursts into six on frame 43, or when shot. vx = the wheels' tick. */
enum { WC_INIT, WC_SLIDE, WC_FIRE, WC_BALL = 0x80, WC_ROLL, WC_SMALL = 0x90, WC_FLY = 0x98 };
static void ai_wallcannon(Obj *o)
{
    if (o->phase >= WC_SMALL) {
        static const int16_t v[6][2] = {{-0x350, -0x238}, {0, -0x400}, {0x350, -0x238}, {0x350, 0x238}, {0, 0x400}, {-0x350, 0x238}};
        if (o->phase < WC_FLY) { o->vx = v[o->phase & 7][0]; o->vy = v[o->phase & 7][1]; o->phase = WC_FLY; }
        shot_box(o, 2, 6, 6); en_hold(o, 5); en_move_free(o);
        return;
    }
    if (o->phase >= WC_BALL) {
        if (o->phase == WC_BALL) { o->phase = WC_ROLL; o->vx = 0x3DE; o->hp = 1; o->timer = 0; }
        box(o, 1, 2, 12, 10);
        int hit = en_take_hits(o), t = ++o->timer;
        o->fate = 0;
        if (hit || t == 43) {
            for (int i = 1; i < 6; ++i) child(o, px(o->x), px(o->y), 0, WC_SMALL | i);
            o->phase = WC_SMALL; o->right = 0; shot_box(o, 2, 6, 6); en_hold(o, 5);
            return;
        }
        o->x += o->right ? o->vx - 12 : 12 - o->vx; o->vx -= 24;
        en_hold(o, t > 13 && !((t - 14) / 3 & 1) ? 6 : 4);
        return;
    }
    int back = o->right ? -1 : 1;                         /* the side its wall is on */
    if (o->phase == WC_INIT) {
        int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->right = param(o, i) & 1; back = o->right ? -1 : 1;
        int x = px(o->x);
        if (wall(o, x + back * 7, px(o->y))) while (wall(o, x + back * 7, px(o->y))) x -= back;
        else for (int n = 0; n < 48 && !wall(o, x + back * 8, px(o->y)); ++n) x += back;
        o->x = x * 256; o->aux = px(o->y); o->vy = 0x100; o->vx = 0; o->phase = WC_SLIDE; o->timer = 96;
    }
    box(o, 1, 3, 18, 28);
    if (en_take_hits(o) == 2) return;
    if (o->phase == WC_SLIDE) {
        en_hold(o, 2 + o->vx / 3); o->vx = (o->vx + 1) % 6;
        o->y += o->vy;
        int d = o->vy > 0 ? 1 : -1, x = px(o->x), e = px(o->y) + d * 14;
        if (wall(o, x + back * 7, e)) { o->y = (d > 0 ? (e & ~15) - 15 : (e | 15) + 15) * 256; o->vy = -o->vy; }
        else if (!wall(o, x + back * 8, e)) o->vy = -o->vy;
        else if ((px(o->y) - o->aux) * d > 32) { o->y = (o->aux + d * 32) * 256; o->vy = -o->vy; }
        if (!--o->timer) { o->phase = WC_FIRE; o->timer = 0; }
        return;
    }
    int t = ++o->timer;
    en_hold(o, (t > 12 && t < 21 ? 0 : 2) + o->vx / 3);
    if (t == 13) child(o, px(o->x) - back * 24, px(o->y), o->right, WC_BALL);
    if (t == 50) { o->phase = WC_SLIDE; o->timer = 96; }
}

/* Shadow of Mega Man (Plug Man): unseen until he walks over it, blinks in, and runs at him at $1C0: turns 30 px past him, runs off
 * edges, paces before a wall it has pressed against for 32 frames and, half the time, jumps there, straight up; then it paces on. Dies on spikes.
 * aux: frames at the wall, SH_WALL pressed against one last frame, SH_PACE pacing from the wall at x = vy (vx in a jump), SH_SIDE he was right of it;
 * timer = turned while pacing. */
enum { SH_INIT, SH_TRAP, SH_WAIT, SH_BLINK, SH_RUN, SH_AIR };
enum { SH_WALL = 0x20, SH_SIDE = 0x40, SH_PACE = 0x80 };
static void shadow_turn(Obj *o) { o->vx = -o->vx; o->right = !o->right; }
/* on the floor at x: its feet are the first row below it, and that row is floor. (floor_at wants them a whole pixel in the floor: gravity takes three
 * frames for that, in which it ran along the ground in its jumping pose and forgot the wall: F9 185856) */
static int shadow_down(Obj *o, int x)
{
    if (!wall(o, x, feet(o))) return 0;
    set_feet(o, feet(o) & ~15);
    return 1;
}
static void ai_shadow(Obj *o)
{
    if (o->phase == SH_INIT) { settle(o); o->phase = SH_TRAP; }
    if (o->phase <= SH_WAIT) {
        harmless(o); o->hidden = 1; en_hold(o, 0);
        if (o->phase == SH_TRAP) { if (abs(player_x() - px(o->x)) <= 8 && abs(player_feet() - feet(o)) < 48) { o->phase = SH_WAIT; o->timer = 18; } }
        else if (!--o->timer) { o->phase = SH_BLINK; o->timer = 18; }
        return;
    }
    if (o->phase == SH_BLINK) {
        harmless(o); en_hold(o, 0); en_face_player(o);
        --o->timer; o->hidden = o->timer >> 1 & 1;
        if (o->timer) return;
        o->phase = SH_RUN; o->aux = 0; o->vx = o->right ? 0x1C0 : -0x1C0; o->vy = 0; o->hidden = 0;
    }
    box(o, 1, 3, 14, 24);
    if (en_take_hits(o) == 2) return;
    const int hx = player_x();
    if (o->phase == SH_AIR) {
        en_face_player(o); en_hold(o, 11);
        o->vy += 0x40; o->y += o->vy;
        if (o->vy > 0 && (shadow_down(o, px(o->x) - 8) | shadow_down(o, px(o->x) + 8))) { o->phase = SH_RUN; o->aux &= SH_PACE | SH_SIDE; o->timer = 0; o->vy = o->vx; o->vx = o->right ? 0x1C0 : -0x1C0; }
        return;
    }
    int x = px(o->x), pace = o->aux & SH_PACE, at = pace ? o->vy : 0, pressed = 0;
    if (!pace) {
        if (o->aux & SH_WALL) { o->right = hx > x; o->vx = o->right ? 0x1C0 : -0x1C0; }
        else if (o->vx < 0 ? x - hx < -30 : x - hx > 30) shadow_turn(o);
        o->timer = 0;
    } else {
        int side = o->aux & SH_SIDE;
        if (side ? o->vx > 0 && x >= at : o->vx < 0 && x <= at) { shadow_turn(o); pressed = 1; o->timer = 1; }
        else if (side ? o->vx < 0 && x - at < -30 : o->vx > 0 && x - at > 30) { shadow_turn(o); o->timer = 1; }
        if (side ? hx <= at : hx >= at) { o->aux = 0; pace = 0; o->timer = 0; }
        o->vy = 0;
    }
    o->x += o->vx;
    for (int d = -8; d <= 8; d += 16)
        for (int y = feet(o) - 1; y >= feet(o) - 17; y -= 16) {
            int c = px(o->x) + d;
            if (y >= 0 && en_tile(o->stage, c, y) == 15) { o->fate = 1; return; }
            if (!wall(o, c, y)) continue;
            o->x = (d > 0 ? (c & ~15) - 9 : (c | 15) + 9) * 256; pressed = 1;
        }
    int held = o->aux & 31;
    if (!pressed) o->aux &= SH_PACE | SH_SIDE;
    else if (held == 31 && !pace) { at = px(o->x); pace = SH_PACE; o->aux = SH_PACE | SH_WALL | (hx > at ? SH_SIDE : 0); shadow_turn(o); }
    else o->aux = (o->aux & ~31) | SH_WALL | (held < 31 ? held + 1 : held);
    o->vy += 0x40; o->y += o->vy;
    int f = feet(o);
    if (en_tile(o->stage, px(o->x) - 8, f) == 15 || en_tile(o->stage, px(o->x) + 8, f) == 15) { o->fate = 1; return; }
    if (o->vy > 0 && (shadow_down(o, px(o->x) - 8) | shadow_down(o, px(o->x) + 8))) o->vy = 0;
    if (o->vy) { en_hold(o, 11); o->aux &= ~(SH_PACE | SH_SIDE); o->timer = 0; if (f > 244) o->fate = 2; return; }
    static const uint8_t run[4] = {8, 9, 10, 9};
    en_hold(o, run[R(0xF3) / 7 & 3]);
    if (pressed && o->timer && (rnd(o) & 1)) { en_face_player(o); o->phase = SH_AIR; o->vx = at; o->vy = -0x400; return; }
    if (pace) o->vy = at;
}

/* Ninja: a closed diamond (shots bounce off) darts 50 px towards a point over Mega Man, then opens: frames 6-53 of 109 it can be
 * hurt; aims on frame 23, fires on 34. */
enum { NI_MOVE, NI_DART, NI_ATTACK, NI_SHOT = 0x80 };
static void ai_ninja(Obj *o)
{
    if (o->phase == NI_SHOT) { shot_box(o, 2, 6, 6); en_hold(o, 12); en_move_free(o); return; }
    int x = player_x(), y = player_feet(), t;
    if (o->phase == NI_MOVE) {
        if (!o->hp) o->hp = 1;
        static const int8_t side[3] = {0, -32, 32};
        en_face_player(o);
        aim_at(o, px(o->x), px(o->y), x + side[rnd(o) % 3], y - 56, 0x200);
        o->phase = NI_DART; o->timer = 25;
    }
    if (o->phase == NI_DART) {
        int struck = R(O_INBOX + o->slot);
        box(o, 6, 3, 14, 16);
        if (en_take_hits(o) == 2) return;
        if (o->aux) --o->aux; else if (struck && struck != 0x20) o->aux = 16;
        en_hold(o, o->aux ? 1 + (16 - o->aux) / 4 % 4 : 0);
        if (!o->timer--) { o->phase = NI_ATTACK; o->timer = 0; o->aux = 0; return; }
        en_move_free(o);
        return;
    }
    t = ++o->timer;
    if (t == 1) en_face_player(o);
    if (t >= 6 && t < 54) box(o, 1, 3, 13, 22); else box(o, 6, 3, 14, 16);
    if (en_take_hits(o) == 2) return;
    en_hold(o, t < 6 ? 5 : t < 18 ? 7 + (t - 6) / 4 : t < 23 ? 10 : t < 34 ? 6 : t < 42 ? 11 : t < 54 ? 6 : t < 59 ? 5 : 0);
    if (t == 23) aim_at(o, px(o->x), px(o->y) + 3, x, y - 11, 0x300);
    if (t == 34) { int s = child(o, px(o->x), px(o->y) + 3, 0, NI_SHOT); if (s >= 0) en_set_speed(s, o->vx, o->vy); sound9(0x3D); }
    if (t == 109) o->phase = NI_MOVE;
}

/* Octopus in its pot: 60 frames shut, comes up when Mega Man is within 80 px or its pot is shot, spits an ink ball on frame 41 of 89. Only
 * its head, out on frames 11-80, can be hurt: a second, unseen object (aux = the pot's slot). Never mirrored: the pictures of the
 * right side are its own. The ink blackens Mega Man (ink_hit). */
enum { TK_INIT, TK_SHUT, TK_UP, TK_DEAD, TK_HEAD = 0x80, TK_HEADED, TK_BALL = 0x90, TK_FLY };
static void ai_octopus(Obj *o)
{
    if (o->phase >= TK_BALL) {
        if (o->phase == TK_BALL) { o->vx = o->right ? 0x21A : -0x21A; o->vy = -0x18F; o->hp = 1; o->right = 0; o->phase = TK_FLY; }
        box(o, 1, 2, 12, 12); en_hold(o, 7);
        if (en_take_hits(o)) { o->fate = 5; return; }
        en_move_free(o); o->vy += 0x20;
        if (touches_player(o, 8, 8)) { o->fate = 5; ink_hit(); }
        else if (wall(o, px(o->x), px(o->y))) o->fate = 5;
        return;
    }
    if (o->phase >= TK_HEAD) {
        int pot = o->aux;
        o->hidden = 1; en_hold(o, 0);
        if (en_slot_kind(pot) != T_OCTOPUS || R(O_PHASE + pot) != TK_UP || R(O_TIMER + pot) >= 80) { harmless(o); o->fate = 2; return; }
        if (o->phase == TK_HEAD) { o->hp = R(O_HP + pot); o->phase = TK_HEADED; }
        box(o, 1, 3, 20, 14);
        int hit = en_take_hits(o);
        if (hit == 2) { W(O_PHASE + pot, TK_DEAD); o->fate = 2; }
        else if (hit) W(O_HP + pot, o->hp);
        return;
    }
    if (o->phase == TK_INIT) { settle(o); o->phase = TK_SHUT; o->timer = 60; }
    o->right = 0;
    if (o->phase == TK_DEAD) { harmless(o); o->y -= 12 * 256; o->fate = 1; return; }
    int struck = R(O_INBOX + o->slot), d = player_x() - px(o->x);
    box(o, 6, 3, 24, 16); en_take_hits(o); o->fate = 0;
    if (o->phase == TK_SHUT) {
        en_hold(o, 0);
        if (!struck || struck == 0x20) { if (o->timer) { --o->timer; return; } if (abs(d) > 80) return; }
        o->phase = TK_UP; o->timer = 0; o->aux = d > 0;
        return;
    }
    static const uint8_t end[10] = {6, 10, 14, 31, 40, 48, 76, 80, 84, 88}, pic[11] = {1, 2, 3, 4, 3, 6, 4, 3, 2, 1, 0};
    int t = ++o->timer, i = 0;
    while (i < 10 && t > end[i]) ++i;
    int f = pic[i];
    if (f == 4) f += (t - end[i - 1] - 1) / 10 & 1;
    en_hold(o, f > 1 && o->aux ? f + 6 : f);
    if (t == 11) { int s = child(o, px(o->x), feet(o) - 21, 0, TK_HEAD); if (s >= 0) W(O_AUX + s, o->slot); }
    if (t == 41) child(o, px(o->x) + (o->aux ? 8 : -8), feet(o) - 16, o->aux, TK_BALL);
    if (t == 89) { o->phase = TK_SHUT; o->timer = 60; }
}

/* ---- shared by the next ones ---- */
static int hard(const Obj *o, int x, int y) { return y >= 0 && (en_tile(o->stage, x, y) == 15 || wall(o, x, y)); }   /* (lava carries these) */
static int hard_at(Obj *o, int x) { int y = feet(o) - 1; if (!hard(o, x, y)) return 0; set_feet(o, y & ~15); return 1; }
static int16_t toward(int d, int v) { return (int16_t)(d >= 0 ? v : -v); }
static int32_t step_to(int32_t v, int32_t a, int32_t cap) { v += a; return a < 0 && v < cap ? cap : a > 0 && v > cap ? cap : v; }

/* A part of its own that can be hurt (the octopus' head is the model): unseen, moved by the object in slot aux, shares its hp;
 * shot to death it puts that object into phase `dead`. 0 = its owner is gone. */
static int weak_part(Obj *o, int type, int dead, int w, int h, int damage)
{
    int p = o->aux;
    o->hidden = 1; en_hold(o, 0);
    if (en_slot_kind(p) != type || R(O_PHASE + p) >= 0x80) { harmless(o); o->fate = 2; return 0; }
    o->hp = R(O_HP + p);
    box(o, 1, damage, w, h);
    int hit = en_take_hits(o);
    if (hit == 2) { W(O_PHASE + p, dead); o->fate = 2; }
    else if (hit) W(O_HP + p, o->hp);
    return 1;
}

/* Mine: sleeps on an 8 px wave in the water; Mega Man within 32 px or a shot (none harms it) wakes it: 8 frames later it
 * follows him for 180 frames ($10 a frame, at most $180) and goes off (32x32, 5 damage, 12 frames). aux = its place. */
enum { MI_INIT, MI_SLEEP, MI_WAKE, MI_CHASE, MI_BLAST };
static int in_water(const Obj *o, int32_t x, int32_t y) { return en_tile(o->stage, px(x), px(y)) == 8; }
/* the others of o's list entry (Wily 2 in Superhero Mode); once, as it comes in */
static void stack(Obj *o, int phase)
{
    const int s = mm6x_x9_stage(o->stage), i = s_st[s].nmate ? placed(o) : -1;
    for (int m = 0; i >= 0 && m < s_st[s].nmate; ++m) {
        if (s_st[s].mate[m].lead != i) continue;
        const int n = o->kd->type == T_SAUCER ? s_st[s].mate[m].par & 3 : 0;
        for (int q = 0; q <= n; ++q) child(o, px(o->x) - (o->right ? 24 : -24) * q, s_st[s].mate[m].y, o->right, (uint8_t)(phase | q));
    }
}
static void ai_mine(Obj *o)
{
    int dx = player_x() - px(o->x), dy = player_feet() - 16 - px(o->y), struck = R(O_INBOX + o->slot);
    if (o->phase == MI_BLAST) { shot_box(o, 5, 32, 32); if (!--o->timer) o->fate = 2; return; }
    if (o->phase == MI_INIT) { stack(o, MI_INIT); o->aux = px(o->y); o->timer = 0; o->phase = MI_SLEEP; }
    box(o, 6, 3, 14, 14); en_take_hits(o); o->fate = 0; o->right = 0;
    if (o->phase == MI_SLEEP) {
        int32_t y = o->aux * 256 + sin256(o->timer << 8) * 8;
        en_hold(o, 0);
        if (in_water(o, o->x, y)) { o->y = y; o->timer = (o->timer + 1) & 255; } else o->timer = 0;
        if ((abs(dx) < 32 && abs(dy) < 32) || (struck && struck != 0x20)) { o->phase = MI_WAKE; o->timer = 8; }
        return;
    }
    if (o->phase == MI_WAKE) {
        en_hold(o, 3 + (o->timer > 4));
        if (!--o->timer) { o->phase = MI_CHASE; o->timer = 180; o->vx = o->vy = 0; }
        return;
    }
    static const uint8_t fuse[4] = {1, 4, 2, 3};
    --o->timer;
    en_hold(o, o->timer < 60 ? fuse[o->timer / 2 & 3] : 3 + (o->timer >> 3 & 1));
    if (!o->timer) { o->phase = MI_BLAST; o->timer = 12; shot_box(o, 5, 32, 32); SFX9(SE9_EXPLOSION, 0x27); en_show_burst(o); return; }
    if (in_water(o, o->x + o->vx, o->y)) o->x += o->vx; else o->vx = 0;
    if (in_water(o, o->x, o->y + o->vy)) o->y += o->vy; else o->vy = 0;
    o->vx += toward(dx, 0x10); o->vy += toward(dy, 0x10);
    if (abs(o->vx) > 0x180) o->vx = toward(dx, 0x180);
    if (abs(o->vy) > 0x180) o->vy = toward(dy, 0x180);
}

/* Scissors: two halves come in 32 px above and below their place, open, and close on each other; joined (3 hp) they leave the
 * picture ahead and come back snipping. A half whose other one is shot flies on. The upper half makes the lower; aux = the other's slot. */
enum { SC2_INIT, SC2_IN, SC2_OPEN, SC2_MEET, SC2_WAIT, SC2_OUT, SC2_BACK, SC2_LOWER = 0x80 };
static void ai_scissors(Obj *o)
{
    int low = o->phase & SC2_LOWER, st = o->phase & 15;
    if (st == SC2_INIT) {
        en_face_player(o);
        if (!low) {
            int s = child(o, px(o->x), px(o->y) + 32, 0, SC2_LOWER);
            if (s >= 0) W(O_AUX + s, o->slot);
            o->aux = s >= 0 ? s : 0; o->y -= 32 * 256;
        }
        st = SC2_IN; o->timer = 22;
    }
    if (st >= SC2_WAIT) box(o, 1, 4, 28, 18); else box(o, 1, 4, 28, 14);
    if (en_take_hits(o) == 2) return;
    int d = o->right ? 1 : -1;
    switch (st) {
    case SC2_IN:
        en_hold(o, low ? 3 : 4); o->x += d * 0x300;
        if (!--o->timer) { st = SC2_OPEN; o->timer = 18; }
        break;
    case SC2_OPEN:
        en_hold(o, (o->timer > 10 ? 5 : 7) + !low);
        if (!--o->timer) { st = SC2_MEET; o->timer = 0; }
        break;
    case SC2_MEET: {
        int mate = en_slot_kind(o->aux) == T_SCISSORS ? R(O_PHASE + o->aux) : 0;
        if (low && mate >= SC2_WAIT && mate < SC2_LOWER) { o->fate = 2; return; }
        en_hold(o, low ? 7 : 8); o->x += d * 0x380; o->y += low ? -0x380 : 0x380;
        if (o->timer < 11) ++o->timer;
        if (!low && o->timer == 10 && mate == (SC2_LOWER | SC2_MEET)) { o->y -= 0x300; o->hp = 3; st = SC2_WAIT; o->timer = 16; en_hold(o, 0); sound9(0x40); }
        break; }
    case SC2_WAIT:
        en_hold(o, 0);
        if (!--o->timer) st = SC2_OUT;
        break;
    case SC2_OUT: {
        en_hold(o, 0); o->x += d * 0x500;
        int sx = px(o->x) - CAM_X;
        if (sx < -20 || sx > 276) { o->right = !o->right; st = SC2_BACK; }
        break; }
    default:
        en_hold(o, R(0xF3) / 5 % 3); o->x += d * 0x500;
    }
    o->phase = low | st;
}

/* Big Eye: hops at Mega Man, low and long (its light turns slowly) or high and short (fast), never the same more than three times in a
 * row; the way is fixed as it gets ready. aux: 1 = high, 2-4 how often in a row. */
enum { BE_INIT, BE_WAIT, BE_DOWN, BE_SQUAT, BE_STRETCH, BE_LEAP, BE_AIR, BE_LAND1, BE_LAND2, BE_LAND3 };
static void bigeye_choose(Obj *o)
{
    int high = (rnd(o) & 15) >= 7, n = o->aux >> 1 & 3;
    if (high == (o->aux & 1)) { if (++n == 3) { n = 0; high = !high; } } else n = 0;
    o->aux = high | n << 1; o->vx = toward(player_x() - px(o->x), high ? 0xC0 : 0x140); o->vy = 0;
    o->phase = BE_WAIT; o->timer = 11;
}
static void ai_bigeye(Obj *o)
{
    if (o->phase == BE_INIT) { settle(o); bigeye_choose(o); }
    int st = o->phase, high = o->aux & 1, f = R(0xF3), fast = f / 2 % 3, siren = high ? fast : f / 6 % 3;
    o->right = 0;
    box(o, 1, 8, 20, st == BE_SQUAT || st == BE_LAND1 || st == BE_LAND2 ? 30 : 44);
    if (en_take_hits(o) == 2) return;
    switch (st) {
    case BE_WAIT: en_hold(o, 12 + siren); if (!--o->timer) { o->phase = BE_DOWN; o->timer = 5; } return;
    case BE_DOWN: en_hold(o, 9 + siren); if (!--o->timer) { o->phase = BE_SQUAT; o->timer = 7; } return;
    case BE_SQUAT: en_hold(o, 3 + siren); if (!--o->timer) { o->phase = BE_STRETCH; o->timer = 5; o->y += 8 * 256; } return;
    case BE_STRETCH: en_hold(o, 6 + siren); if (!--o->timer) { o->phase = BE_LEAP; o->y -= 8 * 256; o->vy = high ? -0x400 : -0x300; } return;
    case BE_LAND1: en_hold(o, 3 + f / 6 % 3); if (!--o->timer) { o->phase = BE_LAND2; o->timer = 6; } return;
    case BE_LAND2: en_hold(o, 3 + fast); if (!--o->timer) { o->phase = BE_LAND3; o->timer = 7; } return;
    case BE_LAND3: en_hold(o, 9 + fast); if (!--o->timer) bigeye_choose(o); return;
    }
    if (st == BE_LEAP && o->vy > 0) st = o->phase = BE_AIR;
    int up = st == BE_AIR ? 8 : 0, r = o->vx > 0;         /* (its foot is pulled up) */
    en_hold(o, (up ? 6 : 12) + siren);
    o->x += o->vx;
    static const uint8_t at[4] = {1, 15, 30, 45};
    for (int i = 0; i < 4; ++i) {
        int c = px(o->x) + (r ? 10 : -10), y = feet(o) - at[i] - (i ? 0 : up);
        if (wall(o, c, y)) o->x = (r ? (c & ~15) - 11 : (c | 15) + 11) * 256;
    }
    o->y += o->vy; o->vy += 0x30;
    if (o->vy > 0xF00) o->vy = 0xF00;
    for (int d = -10; d <= 10; d += 10) {
        int y = feet(o) - 46;
        if (y >= 0 && wall(o, px(o->x) + d, y)) { set_feet(o, (y | 15) + 47); if (o->vy < 0) o->vy = 0; }
    }
    for (int d = -10; d <= 10 && o->vy > 0; d += 10) {
        int y = feet(o) - 1 - up;
        if (!wall(o, px(o->x) + d, y)) continue;
        set_feet(o, y & ~15); o->phase = BE_LAND1; o->timer = 5; o->vy = 0; SFX9(SE9_LANDING, 0x3B);
        break;
    }
    if (feet(o) > 252) o->fate = 2;
}

/* Jet: waits over the picture, drops when Mega Man is within 32 px, and carries him off sideways, up to 180 frames and $300; he can only
 * shoot and jump then (MM9 $8004B274 shuts off walking, turning, sliding and ladders: $800B63C4 with 1, 2, 4, 8). Its touch does nothing
 * (mm6_en9x_no_hurt: MM6 would show him hurt, even at 0 damage; not class $A, or Top Spin would miss it). One shot destroys it. */
enum { JE_INIT, JE_WAIT, JE_DROP, JE_CARRY, JE_LEAVE };
static void ai_jet(Obj *o)
{
    if (o->phase == JE_INIT) { int i = placed(o); o->right = i >= 0 ? !(param(o, i) & 1) : 1; o->y = 2 * 256; o->phase = JE_WAIT; }
    if (o->phase == JE_WAIT) {
        harmless(o); en_hold(o, 2);
        if (abs(player_x() - px(o->x)) < 32) o->phase = JE_DROP;
        return;
    }
    box(o, 1, 0, 20, 22);
    if (en_take_hits(o) == 2) return;
    if (o->phase == JE_DROP) {
        en_hold(o, 2); o->y += 0x580;
        if (pl_alive() && abs(player_x() - px(o->x)) < 17 && abs(player_feet() - 12 - (px(o->y) + 7)) < 16) { o->phase = JE_CARRY; o->timer = 180; o->vx = 0; sound9(0x42); }
        else if (px(o->y) > 244) o->fate = 2;
        if (o->phase == JE_DROP) return;
    }
    if (o->phase == JE_CARRY) {
        int other = 0;
        for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) other |= s != o->slot && en_slot_kind(s) == T_JET && R(O_PHASE + s) == JE_CARRY && R(O_TIMER + s) > o->timer;
        if (!--o->timer || other || !pl_alive()) { o->phase = JE_LEAVE; o->vy = 0; return; }
        mm6_coop_keep();
        o->vx += o->right ? 0x20 : -0x20;
        if (o->vx > 0x300) o->vx = 0x300;
        if (o->vx < -0x300) o->vx = -0x300;
        W(0x40, R(0x40) & 0xF0); W(0x42, R(0x42) & 0xF0); W(0x43, 0); W(0x99, 0); mm6_coop_filter(0xF0, 0, 0);
        if (R(0x94) != 4) en_push_player(o->stage, o->vx);    /* (on a ladder he stays, as in MM9) */
        o->x = en_get_x(0); o->y = (player_feet() - 24) * 256;
        en_hold(o, o->timer >> 1 & 1);
        return;
    }
    en_hold(o, 2 + R(0xF3) / 5 % 2);
    o->y += o->vy; o->vy -= 0x20;
    if (px(o->y) < 2) o->fate = 2;
}

/* One-eyed ball: swings 24 px up and down or sideways; shot dead (2 hp) it throws 3 (green) or 4 (yellow) small ones towards Mega Man that
 * hover where they come to rest. Big: aux = its middle (y, or x: phase bit 0), timer = the swing. Small: aux = its y. */
enum { EY_INIT, EY_BIG, EY_PIECE = 0x80, EY_FLY = 0xA0, EY_REST, EY_HOVER };
static void ai_eye(Obj *o)
{
    /* by kind: speeds, x towards him */
    static const int16_t v[4][4][2] = {
        {{0x700, -0x700}, {0x900, 0x500}, {0x500, 0x900}}, {{0x500, -0x900}, {0xB00, 0x500}, {0x700, 0x700}},
        {{0xB00, -0xB00}, {0x500, -0x500}, {0x500, -0x900}, {0x900, -0x700}}, {{0x500, -0xB00}, {0x900, -0x900}, {0xB00, -0x500}, {0xB00, 0}}};
    int x = player_x();
    if (o->phase >= EY_PIECE) {
        if (o->phase < EY_FLY) {
            int k = o->phase >> 2 & 3, i = o->phase & 3;
            o->vx = o->right ? v[k][i][0] : -v[k][i][0]; o->vy = v[k][i][1]; o->hp = 1; o->phase = EY_FLY; o->timer = 61;
        }
        int t = R(0xF3) + o->slot * 24 & 255;
        o->right = x > px(o->x); en_hold(o, t < 3 ? 3 : t < 6 ? 4 : t < 36 ? 5 : t < 39 ? 3 : t < 42 ? 4 : 5);
        if (o->phase == EY_FLY && o->timer > 56) harmless(o);
        else { box(o, 1, 3, 15, 11); if (en_take_hits(o) == 2) return; }
        if (o->phase == EY_FLY) {
            int a = -o->vx / 6, b = -o->vy / 6;
            o->vx += a; o->x += o->vx + a / 2; o->vy += b; o->y += o->vy + b / 2;
            if (!--o->timer) { o->phase = EY_REST; o->timer = 8; }
        } else if (o->phase == EY_REST) { if (!--o->timer) { o->phase = EY_HOVER; o->aux = px(o->y); } }
        else { o->y = o->aux * 256 + sin256(o->timer << 8) * 4; o->timer = (o->timer + 1) & 255; }
        return;
    }
    if (o->phase == EY_INIT) {
        int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->vx = param(o, i) & 3; o->aux = o->vx & 1 ? px(o->x) & 255 : px(o->y); o->vy = px(o->x) >> 8; o->timer = 0; o->phase = EY_BIG;
    }
    int t = R(0xF3) % 162, k = o->vx;
    o->right = x > px(o->x); en_hold(o, t < 3 ? 0 : t < 6 ? 1 : t < 36 ? 2 : t < 39 ? 0 : t < 42 ? 1 : 2);
    box(o, 1, 3, 22, 22);
    if (en_take_hits(o) == 2) {
        for (int i = 0; i < 3 + (k > 1); ++i) child(o, px(o->x), px(o->y), o->right, EY_PIECE | k << 2 | i);
        o->fate = 5;
        return;
    }
    int s = sin256(o->timer << 8) * 24; o->timer = (o->timer + 1) & 255;
    if (k & 1) o->x = (o->vy << 8 | o->aux) * 256 + s; else o->y = o->aux * 256 + s;
}

/* Saucer, alone or with one or two behind it: straight on at $160 over a 36 px wave of 256 frames. aux = the middle, timer = the wave. */
enum { SK_INIT, SK_FLY, SK_NEXT = 0x80 };
static void ai_saucer(Obj *o)
{
    if (o->phase != SK_FLY) {
        int n = 0, d;
        en_face_player(o); d = o->right ? 1 : -1;
        if (o->phase == SK_INIT) { int i = placed(o); if (i >= 0) n = param(o, i) & 3; o->timer = 0x1C; stack(o, SK_NEXT); }
        else o->timer = (0x1C - 0x18 * (o->phase & 3)) & 255;
        for (int i = n; i; --i) child(o, px(o->x) - d * 24 * i, px(o->y), o->right, SK_NEXT | i);
        o->aux = px(o->y); o->phase = SK_FLY;
    }
    box(o, 1, 2, 14, 12);
    if (en_take_hits(o) == 2) { mm6_music9_sfx_stop(0x48); return; }   /* ($8005431C; another one in the air starts it again) */
    if (!mm6_music9_sfx_on(0x48)) (void)mm6_music9_sfx(0x48);          /* SE_EM_UFO, over and over while it flies ($80054758; F9 report 561cfa) */
    en_hold(o, 4 + R(0xF3) / 6 % 4);
    o->x += o->right ? 0x160 : -0x160;
    o->y = o->aux * 256 + sin256(o->timer << 8) * 36; o->timer = (o->timer + 1) & 255;
}

/* Balloon robot: bobs 30 px, shoots down at Mega Man just past each end. Its balloon is an object of its own (unseen): shot, the robot (3 hp)
 * swoops three times over him; left without its robot it rises. Hovering: aux = the middle, vy = the wave (16 bits).
 * Flying: aux, timer = what its speed gains each frame (8 bits signed), 32 of which make its full speed, $500. */
enum { BR_INIT, BR_UP, BR_DOWN, BR_SHOOT, BR_SHOOT2, BR_BURST, BR_ARC, BR_AIM, BR_SWOOP, BR_BRAKE, BR_BRAKED, BR_AIM2, BR_SWOOP2, BR_BRAKE2, BR_BRAKED2, BR_AIM3, BR_SWOOP3,
       BR_BALLOON = 0x80, BR_LOST, BR_SHOT = 0x90, BR_SHOT2 };
static void balloon_aim(Obj *o, int x, int y)
{
    int vx = o->vx, vy = o->vy;
    aim_at(o, px(o->x), px(o->y) - 7, x, y, 0x500);
    o->aux = (uint8_t)(o->vx / 32); o->timer = (uint8_t)(o->vy / 32); o->vx = vx; o->vy = vy;
}
static void balloon_fly(Obj *o, int twice)
{
    int ax = (int8_t)o->aux, ay = (int8_t)o->timer;
    o->x += o->vx; o->vx = step_to(o->vx, ax, ax * 32); o->y += o->vy; o->vy = step_to(o->vy, ay * (1 + twice), ay * 32);
}
static void ai_balloon(Obj *o)
{
    const int hx = player_x(), hy = player_feet();
    if (o->phase >= BR_SHOT) {
        if (o->phase == BR_SHOT) { o->vx = toward(hx - px(o->x) - 1, 0x16A); o->vy = 0x16A; o->phase = BR_SHOT2; }
        shot_box(o, 2, 6, 6); en_hold(o, 11); en_move_free(o);
        if (touches_player(o, 6, 6)) o->aux = 1; else if (o->aux) o->fate = 2;
        return;
    }
    if (o->phase == BR_BALLOON) {
        int p = o->aux;
        o->hidden = 1; en_hold(o, 2);
        if (en_slot_kind(p) != T_BALLOON || R(O_PHASE + p) >= BR_BURST) { o->phase = BR_LOST; o->hp = 1; o->vy = 0; }
        else {
            o->x = en_get_x(p); o->y = en_get_y(p) - 19 * 256; o->hp = 1;
            box(o, 1, 3, 18, 24);
            if (en_take_hits(o)) { W(O_PHASE + p, BR_BURST); o->fate = 2; }
            return;
        }
    }
    if (o->phase == BR_LOST) {
        box(o, 1, 3, 18, 24); o->hidden = 0;
        if (en_take_hits(o)) { o->fate = 5; return; }
        en_hold(o, 2 + (R(0xF3) >> 3 & 1)); o->y += o->vy; o->vy -= 8;
        if (px(o->y) < 2) o->fate = 2;
        return;
    }
    if (o->phase == BR_INIT) {
        int s = child(o, px(o->x), px(o->y) - 12, 0, BR_BALLOON);
        if (s >= 0) W(O_AUX + s, o->slot);
        o->aux = feet(o); o->vy = 0; o->phase = BR_UP;
    }
    box(o, 1, 3, 12, 11);
    if (en_take_hits(o) == 2) return;
    if (o->phase <= BR_DOWN) {
        en_hold(o, 0);
        set_feet(o, o->aux + sin256(o->vy & 0xFFFF) * 30 / 256);
        int p = (o->vy - 0x140) & 0xFFFF;
        o->vy = (int16_t)p;
        if (o->phase == BR_UP ? p > 0x8000 && p < 0xC000 : p > 0 && p < 0x4000) { o->phase += 2; o->timer = 0; }
        return;
    }
    if (o->phase <= BR_SHOOT2) {
        int t = ++o->timer;
        en_hold(o, t <= 8);
        if (t == 9) { child(o, px(o->x), feet(o) + 13, 0, BR_SHOT); sound9(0x3D); }
        if (t == 18) o->phase = o->phase == BR_SHOOT ? BR_DOWN : BR_UP;
        return;
    }
    en_hold(o, 4 + R(0xF3) / 4 % 6);
    int dx = hx - px(o->x), ax = (int8_t)o->aux, past;
    switch (o->phase) {
    case BR_BURST: o->vx = -toward(dx, 0x400); o->aux = (uint8_t)toward(dx, 0x20); o->vy = -0x200; o->timer = 0x20; o->phase = BR_ARC; sound9(0x47); /* fall through */
    case BR_ARC: {
        int v = o->vx;
        o->x += o->vx; o->vx += (int8_t)o->aux; o->y += o->vy; o->vy += 0x20;
        if (!o->vx || (v ^ o->vx) < 0) o->phase = BR_AIM;
        break; }
    case BR_AIM: case BR_AIM3: balloon_aim(o, hx, hy - 20); ++o->phase; balloon_fly(o, o->phase == BR_SWOOP); break;
    case BR_AIM2: balloon_aim(o, hx, feet(o) > 16 ? 112 : -112); ++o->phase; balloon_fly(o, 0); break;
    case BR_SWOOP: case BR_SWOOP2:
        if (o->phase == BR_SWOOP2) { if ((int8_t)o->timer < 0 && feet(o) <= 112) o->timer = 0x20; }
        balloon_fly(o, o->phase == BR_SWOOP);
        past = ax < 0 ? px(o->x) < hx : px(o->x) > hx;
        if (past) ++o->phase;
        break;
    case BR_BRAKE: case BR_BRAKE2:
        o->timer = o->phase == BR_BRAKE ? (uint8_t)-toward((int8_t)o->timer, 0x20) : (uint8_t)toward(hy - 20 - feet(o), 0x20);
        o->aux = (uint8_t)toward(dx, 0x20); ++o->phase; /* fall through */
    case BR_BRAKED: case BR_BRAKED2:
        ax = (int8_t)o->aux;
        o->x += o->vx; o->vx += ax; o->y += o->vy; o->vy += (int8_t)o->timer;
        if (ax < 0 ? o->vx <= 0 : o->vx >= 0) ++o->phase;
        break;
    default: balloon_fly(o, 0);
    }
    o->right = o->vx < 0;
}

/* Bomb pot: to and fro about its place (33 px each way, up to $180); hit, it stops 42 frames and throws a bomb at Mega Man, near and far by
 * turns; destroyed, four fly out. A bomb breaks on a wall or at its third bounce, those four at the first.
 * aux = its place (low byte), vy = what its speed gains; bomb: timer = bounces, aux = how many it stands. */
enum { PO_INIT, PO_ROLL, PO_HIT, PO_FAR = 0x10, PO_BOMB = 0x80, PO_FLY = 0x90 };
static const int16_t k_bomb[2][4] = {{10, -16, 0x103, -0x356}, {6, -22, 0x9D, -0x433}};
static void ai_bombpot(Obj *o)
{
    if (o->phase >= PO_BOMB) {
        if (o->phase < PO_FLY) {
            const int16_t *b = k_bomb[o->phase & 1];
            o->vx = o->right ? b[2] : -b[2]; o->vy = b[3]; o->aux = o->phase & 2 ? 1 : 3; o->timer = 0; o->phase = PO_FLY; o->right = 0;
        }
        shot_box(o, 4, 8, 8); en_hold(o, 4);
        o->y += o->vy; o->vy += 0x40;
        int x = px(o->x), y = px(o->y) + (o->vy < 0 ? -2 : 2), broke = 0;
        if (wall(o, x, y)) {
            if (o->vy < 0) { o->y = ((y | 15) + 3) * 256; o->vy = 0; }
            else { o->y = ((y & ~15) - 3) * 256; o->vy = o->timer ? -o->vy * 2 / 3 : -o->vy * 4 / 5; }
            broke = ++o->timer >= o->aux;
        }
        o->x += o->vx;
        if (wall(o, px(o->x) + (o->vx < 0 ? -2 : 2), px(o->y))) broke = 1;
        if (broke) o->fate = 5;
        return;
    }
    if (o->phase == PO_INIT) {
        int i = placed(o);
        settle(o); o->aux = px(o->x) & 255; o->vx = 0; o->vy = i >= 0 && (param(o, i) & 1) ? 0x20 : -0x20; o->phase = PO_ROLL;
    }
    box(o, 1, 3, 24, 28);
    int hit = en_take_hits(o), x = px(o->x), y = feet(o);
    if (hit == 2) {
        for (int i = 0; i < 4; ++i) { const int16_t *b = k_bomb[i >> 1]; child(o, i & 1 ? x - b[0] : x + b[0], y + b[1], !(i & 1), PO_BOMB | 2 | i >> 1); }
        return;
    }
    if (hit && (o->phase & 15) == PO_ROLL) {
        int far = o->phase & PO_FAR, r = player_x() > x;
        const int16_t *b = k_bomb[far != 0];
        child(o, r ? x + b[0] : x - b[0], y + b[1], r, PO_BOMB | (far != 0));
        o->phase = PO_HIT | (far ^ PO_FAR); o->timer = 42; o->vx = 0;
    }
    if ((o->phase & 15) == PO_HIT) {
        en_hold(o, 2 + ((42 - o->timer) / 7 % 2 == 0));
        if (!--o->timer) o->phase = (o->phase & PO_FAR) | PO_ROLL;
        return;
    }
    en_hold(o, R(0xF3) / 5 % 2);
    o->x += o->vx; o->vx += o->vy;
    if (o->vx > 0x180) o->vx = 0x180;
    if (o->vx < -0x180) o->vx = -0x180;
    o->right = o->vx > 0;
    int d = (int8_t)(px(o->x) - o->aux);
    if (o->vy < 0) { if (d > 26 && o->vx <= 0) o->vy = -0x20; if (d < -26) o->vy = 0x40; }
    else { if (d < -26 && o->vx >= 0) o->vy = 0x20; if (d > 26) o->vy = -0x40; }
}

/* Umbrella: its place lets one sink from the top of the picture 32 or 80 frames after the last is gone, at most three in all. It sinks at $A0 and
 * the wind takes it $80 to the left (rooms up to page 20) or right. Place: aux = the slot of its umbrella. */
enum { UM_PLACE, UM_WAIT, UM_OUT, UM_NEW = 0x80, UM_SINK };
static void ai_umbrella(Obj *o)
{
    if (o->phase < UM_NEW) {
        harmless(o); o->hidden = 1; en_hold(o, 0);
        if (o->phase == UM_PLACE) { o->timer = (rnd(o) & 15) < 10 ? 32 : 80; o->phase = UM_WAIT; }
        if (o->phase == UM_OUT) { if (en_slot_kind(o->aux) != T_UMBRELLA || R(O_PHASE + o->aux) < UM_NEW) o->phase = UM_PLACE; return; }
        if (o->timer) { --o->timer; return; }
        int n = 0;
        for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) n += en_slot_kind(s) == T_UMBRELLA && R(O_PHASE + s) >= UM_NEW;
        if (n >= 3) return;
        int s = child(o, px(o->x), 1, 0, UM_NEW);
        if (s >= 0) { o->aux = s; o->phase = UM_OUT; }
        return;
    }
    if (o->phase == UM_NEW) { o->vx = px(o->x) >> 8 <= 20 ? -0x80 : 0x80; o->vy = 0xA0; o->phase = UM_SINK; }
    box(o, 1, 4, 24, 26); o->right = 0;
    if (en_take_hits(o) == 2) return;
    en_hold(o, o->aux / 10); o->aux = (o->aux + 1) % 80;
    en_move_free(o);
}

/* Plant: with Mega Man within 96 px (and fewer than three about) its flower takes off as a rocket that goes up and turns by 45 degrees towards
 * him every 17 frames, for 128; after 60 frames the pot shuts for another 60 and has a new one. Pictures by kind: sunflower, tulip,
 * cactus. Pot: vx = the kind. Rocket: aux = its way (0 right, 2 down, 4 left, 6 up) | kind << 4, vx / vy its speed. */
enum { RK_INIT, RK_IDLE, RK_OPEN, RK_EMPTY, RK_SHUT, RK_ROCKET = 0x80, RK_RISE = 0x90, RK_FLYING };
static void ai_rocketplant(Obj *o)
{
    if (o->phase >= RK_ROCKET) {
        if (o->phase < RK_RISE) { o->aux = 6 | (o->phase & 3) << 4; o->phase = RK_RISE; o->timer = 0; }
        if (o->phase == RK_RISE) { harmless(o); o->hidden = 1; en_hold(o, 0); if (++o->timer < 6) return; o->phase = RK_FLYING; o->timer = 0; o->hp = 1; o->hidden = 0; o->vx = 0; o->vy = -0x180; }
        box(o, 1, 3, 14, 14);
        if (en_take_hits(o) == 2) return;
        static const uint8_t pic[8] = {10, 12, 14, 12, 10, 8, 6, 8};
        int way = o->aux & 7, t = ++o->timer;
        o->right = way == 0 || way == 1 || way == 7;
        en_hold(o, pic[way] + 14 * (o->aux >> 4) + (t >> 2 & 1));
        en_move_free(o);
        if (t % 17 == 0) {
            static const int16_t c[8] = {0x180, 0x10F, 0, -0x10F, -0x180, -0x10F, 0, 0x10F};
            int dx = player_x() - px(o->x), dy = player_feet() - 16 - px(o->y);
            int side = c[way] * dy - c[(way + 6) & 7] * dx;   /* > 0: he is clockwise of its way */
            int ahead = c[way] * dx + c[(way + 6) & 7] * dy;
            way = side > 0 || (!side && (ahead >= 0 || way != 4)) ? way + 1 : way - 1;
            way &= 7; o->aux = way | (o->aux & 0xF0); o->vx = c[way]; o->vy = c[(way + 6) & 7];
        }
        if (t == 128) o->fate = 5;
        return;
    }
    if (o->phase == RK_INIT) { int i = placed(o); if (i < 0) { o->fate = 2; return; } o->vx = param(o, i) & 3; settle(o); o->phase = RK_IDLE; }
    int k = o->vx, f0 = k == 0 ? 0 : k == 1 ? 16 : 30, t;
    o->right = 0;
    if (o->phase == RK_EMPTY || (o->phase == RK_SHUT && o->timer > 52)) box(o, 1, 3, 13, 13); else box(o, 1, 3, 11, 25);
    if (en_take_hits(o) == 2) return;
    switch (o->phase) {
    case RK_IDLE: {
        int n = 0;
        en_hold(o, f0);
        if (abs(player_x() - px(o->x)) > 96) break;
        for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) n += (en_slot_kind(s) == T_PLANT || en_slot_kind(s) == T_PLANTC) && R(O_PHASE + s) >= RK_ROCKET;
        if (n < 3) { o->phase = RK_OPEN; o->timer = 0; }
        break; }
    case RK_OPEN:
        t = ++o->timer;
        en_hold(o, t < 3 ? f0 + 1 : t < 5 ? f0 + 2 : 3);
        if (t == 5) { child(o, px(o->x), feet(o) - 20, 0, RK_ROCKET | k); o->phase = RK_EMPTY; o->timer = 60; }
        break;
    case RK_EMPTY: en_hold(o, 3); if (!--o->timer) { o->phase = RK_SHUT; o->timer = 60; } break;
    default:
        t = 61 - o->timer;
        en_hold(o, t < 4 ? 4 : t < 8 ? (k == 0 ? 5 : f0 + 3) : f0);
        if (!--o->timer) o->phase = RK_IDLE;
    }
}

/* Fish: when Mega Man comes within 32 px of the height of its place it darts in from the side farther from him, $200 to $480, on a 2 px wave.
 * aux = its height. */
enum { FI_WAIT, FI_DART };
static void ai_fish(Obj *o)
{
    if (o->phase == FI_WAIT) {
        if (!o->timer) { o->timer = 1; stack(o, FI_WAIT); }
        harmless(o); o->hidden = 1; en_hold(o, 0);
        if (abs(player_feet() - px(o->y)) > 32) return;
        int left = (player_x() & 255) < 128;
        o->aux = px(o->y); o->x = (CAM_X + (left ? 273 : -18)) * 256; o->right = !left; o->vx = left ? -0x200 : 0x200; o->vy = 0; o->phase = FI_DART; o->hidden = 0;
    }
    box(o, 1, 3, 25, 12);
    if (en_take_hits(o) == 2) return;
    en_hold(o, R(0xF3) / 5 % 2);
    o->x += o->vx; o->vx = step_to(o->vx, o->right ? 0x14 : -0x14, o->right ? 0x480 : -0x480);
    o->y = o->aux * 256 + sin256(o->vy & 0xFFFF) * 2; o->vy = (int16_t)(o->vy + 2 * o->vx);
}

/* Plasma ball: crawls along walls, floors and ceilings 5 px off them, round every corner, at $80, $100 or $200; shots bounce off (only the Black
 * Hole harms it). aux: way (0 right, 1 left, 2 up, 3 down) | side the wall is on << 2; vx = speed. */
enum { PB_INIT, PB_CRAWL };
static void ai_plasma(Obj *o)
{
    int dir, side, x, y;
    if (o->phase == PB_INIT) {
        int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        int p = param(o, i), up = p >> 1 & 1;
        o->vx = 0x80 << (p >> 4 & 3); o->aux = (p & 1) | (up ? 2 : 3) << 2; o->right = (p & 3) == 0 || (p & 3) == 3;
        x = px(o->x); y = px(o->y);
        if (up) { while (y > 0 && !hard(o, x, y)) --y; o->y = ((y | 15) + 1 + 5) * 256; }
        else { while (y < 240 && !hard(o, x, y)) ++y; o->y = ((y & ~15) - 5) * 256; }
        o->phase = PB_CRAWL;
    }
    box(o, 6, 6, 14, 14); en_take_hits(o); o->fate = 0;
    dir = o->aux & 3; side = o->aux >> 2 & 3;
    static const int8_t dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, -1, 1};
    o->x += dx[dir] * o->vx; o->y += dy[dir] * o->vx;
    x = px(o->x); y = px(o->y);
    int ax = x + 5 * dx[dir], ay = y + 5 * dy[dir];
    if (hard(o, ax, ay)) {                                /* a wall ahead: along it, away from the old one */
        if (dir == 0) o->x = ((ax & ~15) - 5) * 256; else if (dir == 1) o->x = ((ax | 15) + 6) * 256;
        else if (dir == 2) o->y = ((ay | 15) + 6) * 256; else o->y = ((ay & ~15) - 5) * 256;
        int was = side;
        side = dir; dir = was ^ 1;
    } else {
        int wx = x + 7 * dx[side], wy = y + 7 * dy[side];
        if (!hard(o, wx - 5 * abs(dx[dir]), wy - 5 * abs(dy[dir])) && !hard(o, wx + 5 * abs(dx[dir]), wy + 5 * abs(dy[dir]))) {   /* the wall has ended: round its edge */
            x += 2 * dx[side]; y += 2 * dy[side];
            int bx = x - 10 * dx[dir] + 5 * dx[side], by = y - 10 * dy[dir] + 5 * dy[side];
            if (hard(o, bx, by)) {
                if (dir == 0) x = (bx | 15) + 6; else if (dir == 1) x = (bx & ~15) - 5; else if (dir == 2) y = (by & ~15) - 5; else y = (by | 15) + 6;
            }
            o->x = x * 256; o->y = y * 256;
            int was = dir;
            dir = side; side = was ^ 1;
        }
    }
    o->aux = dir | side << 2;
    static const uint8_t pic[12] = {7, 3, 3, 6, 2, 2, 5, 1, 1, 4, 0, 0};
    o->timer = (o->timer + 1) % 12; en_hold(o, pic[o->timer]);
    if (px(o->y) > 250 || px(o->y) < 2) o->fate = 2;
}

/* Wheel: rolls at $180, off edges, turns at walls; hops over Mega Man as it reaches him and comes back. On lava it throws up flames, 32 and 8
 * frames apart by turns. It comes from the left or right edge of the picture or starts at its place. aux = frames on lava | 0x40 = the short gap. */
enum { WH_INIT, WH_ROLL, WH_FALL, WH_LAND, WH_CROUCH, WH_HOP, WH_LANDED, WH_FLAME = 0x80, WH_FLARE, WH_DIE };
static void ai_wheel(Obj *o)
{
    if (o->phase >= WH_FLAME) {
        if (o->phase == WH_FLAME) { o->vy = -0x240; o->vx = px(o->x) & 255; o->aux = rnd(o) & 15; o->timer = 22; o->phase = WH_FLARE; }
        shot_box(o, 2, 8, 8); o->right = 0;
        o->y += o->phase == WH_FLARE ? -0x240 : -0x120;
        o->aux = (o->aux + 1) & 15; o->x = ((px(o->x) & ~255) | o->vx) * 256 - sin256(o->aux << 12) * 2;
        en_hold(o, o->phase == WH_DIE ? 9 : 7 + o->timer / 3 % 2);
        if (!--o->timer) { if (o->phase == WH_DIE) o->fate = 2; else { o->phase = WH_DIE; o->timer = 4; } }
        return;
    }
    if (o->phase == WH_INIT) {
        int i = placed(o), y = feet(o);
        if (i < 0) { o->fate = 2; return; }
        int p = param(o, i) & 3, x = px(o->x);
        while (y < 240 && !hard(o, x, y)) ++y;
        set_feet(o, y);
        if (p == 2) en_face_player(o); else { o->x = (CAM_X + (p ? 263 : -8)) * 256; o->right = !p; }
        o->phase = WH_ROLL; o->aux = 0; o->vy = 0;
    }
    box(o, 1, 2, 10, 12);
    if (en_take_hits(o) == 2) return;
    int d = o->right ? 1 : -1, c, turn = 0;
    static const uint8_t roll[12] = {0, 1, 2, 3, 2, 3, 0, 1, 4, 5, 4, 5};
    int v = o->phase == WH_ROLL || o->phase == WH_FALL ? 0x180 : o->phase == WH_HOP ? 0x140 : 0;
    o->x += d * v; c = px(o->x) + d * 5;
    if (v && px(o->x) >= CAM_X && hard(o, c, feet(o) - 6)) { o->x = (d > 0 ? (c & ~15) - 6 : (c | 15) + 6) * 256; turn = 1; }
    switch (o->phase) {
    case WH_ROLL: {
        if (turn) { o->right = !o->right; d = -d; }
        en_hold(o, roll[R(0xF3) / 4 % 12]);
        int x = px(o->x);
        if (!hard(o, x, feet(o))) { if (x >= CAM_X && x < CAM_X + 256) { o->phase = WH_FALL; o->vy = 0; } break; }
        int e = player_x() - (x + d * 12);
        if (en_tile(o->stage, x, feet(o)) == 15) {
            int n = (o->aux & 63) + 1, gap = o->aux & 64;
            if (n >= (gap ? 8 : 32)) { child(o, x, feet(o) - 14, 0, WH_FLAME); n = 0; gap ^= 64; sound9(0x4C); }
            o->aux = n | gap;
        } else o->aux &= 64;
        if (e >= -12 && e < 12) o->phase = WH_CROUCH;
        break; }
    case WH_FALL:
        en_hold(o, 4); o->y += o->vy;
        if (o->vy > 0 && hard_at(o, px(o->x))) { o->phase = WH_LAND; o->timer = 8; }
        else { o->vy += 0x40; if (o->vy > 0x700) o->vy = 0x700; }
        break;
    case WH_CROUCH: en_hold(o, 6); o->phase = WH_HOP; o->vy = -0x4C0; break;
    case WH_HOP:
        en_hold(o, o->vy < 0 ? 6 : 4); o->y += o->vy;
        if (o->vy < 0) { int y = feet(o) - 12; if (hard(o, px(o->x), y)) { set_feet(o, (y | 15) + 13); o->vy = 0; } }
        else if (hard_at(o, px(o->x))) { o->phase = WH_LANDED; o->timer = 8; o->right = !o->right; break; }
        o->vy += 0x40; if (o->vy > 0x700) o->vy = 0x700;
        if (turn) o->right = !o->right;
        break;
    default:
        en_hold(o, 2);
        if (!--o->timer) { o->phase = WH_ROLL; o->aux = 0; }
    }
    if (feet(o) > 250) o->fate = 2;
}

/* Totem: hidden in the floor; with Mega Man within 96 px it rises (13 frames), waits 32, spits four fireballs 32 frames apart, and so on until he is away.
 * Only its head can be hurt: an unseen part (slot in vx). Fireballs: $3E0 up, one of 12 speeds sideways, through everything. aux = which one;
 * vy = shots left. */
enum { TO_INIT, TO_HIDE, TO_RISE, TO_UP, TO_SPIT, TO_SINK, TO_DEAD, TO_HEAD = 0x80, TO_BALL = 0x90, TO_FLY = 0xA0 };
static void ai_totem(Obj *o)
{
    static const int16_t side[12] = {-0x150, -0x120, -0xF0, -0xC0, -0x90, -0x60, 0x60, 0x90, 0xC0, 0xF0, 0x120, 0x150};
    if (o->phase == TO_HEAD) { weak_part(o, o->kd->type, TO_DEAD, 12, 14, 2); return; }
    if (o->phase >= TO_BALL) {
        if (o->phase < TO_FLY) { o->vx = side[(o->phase - TO_BALL) % 12]; o->vy = -0x3E0; o->phase = TO_FLY; }
        shot_box(o, 2, 8, 8); en_hold(o, 20 + R(0xF3) / 4 % 4); o->right = 0;
        en_move_free(o); o->vy += 0x40; if (o->vy > 0x700) o->vy = 0x700;
        if (touches_player(o, 8, 8)) o->aux = 1; else if (o->aux) o->fate = 2;
        return;
    }
    int near = abs(player_x() - px(o->x)) < 96, f = R(0xF3) / 6 % 6, up = 0, t;
    if (o->phase == TO_INIT) { settle(o); o->phase = TO_HIDE; o->timer = 32; o->vx = 0; en_face_player(o); }
    if (o->phase == TO_DEAD) { if (o->vx) W(O_PHASE + o->vx, TO_HEAD); harmless(o); o->y -= 22 * 256; o->fate = 1; return; }
    switch (o->phase) {
    case TO_HIDE: en_hold(o, f % 4); if (o->timer) --o->timer; else if (near) { o->phase = TO_RISE; o->timer = 0; } break;
    case TO_RISE: t = ++o->timer; en_hold(o, t < 5 ? 4 : t < 8 ? 5 : t < 11 ? 6 : 7); up = t > 7 ? t > 10 ? 2 : 1 : 0; if (t == 13) { o->phase = TO_UP; o->timer = 32; } break;
    case TO_UP:
        en_hold(o, 8 + f); up = 2;
        if (!--o->timer) { o->phase = TO_SPIT; o->aux = rnd(o) % 12; o->vy = 4; o->timer = 0; }
        else if (!near) { o->phase = TO_SINK; o->timer = 0; }
        break;
    case TO_SPIT:
        t = o->timer++; up = 2; en_hold(o, (t < 7 ? 14 : 8) + f);
        if (!t) { child(o, px(o->x), feet(o) - 46, 0, TO_BALL + o->aux); o->aux = (o->aux + 3 + (rnd(o) >> 3 & 1)) % 12; sound9(0x4B); }
        if (o->timer == 32) { o->timer = 0; if (!--o->vy) { o->phase = TO_UP; o->timer = 32; } }
        break;
    default: t = ++o->timer; en_hold(o, t < 5 ? 7 : t < 8 ? 6 : t < 11 ? 5 : 4); up = t < 5 ? 2 : t < 8 ? 1 : 0; if (t == 15) { o->phase = TO_HIDE; o->timer = 32; en_face_player(o); } break;
    }
    int head = o->vx;
    if (head && (en_slot_kind(head) != o->kd->type || R(O_PHASE + head) != TO_HEAD || R(O_AUX + head) != o->slot)) head = 0;
    if (up) {
        box(o, 6, 2, 10, 32); en_take_hits(o); o->fate = 0;
        int y = feet(o) - (up == 2 ? 39 : 23);
        if (!head) { head = child(o, px(o->x), y, 0, TO_HEAD); if (head < 0) head = 0; else W(O_AUX + head, o->slot); }
        else W(O_Y + head, (uint8_t)y);
    } else {
        if (head) { W(O_AUX + head, 0); head = 0; }       /* (it goes by itself) */
        /* its lid: 8 px high, the box is the whole stem's */
        harmless(o);
        if (abs(player_x() - px(o->x)) < 13 && player_feet() > feet(o) - 8) shot_box(o, 2, 12, 32);
    }
    o->vx = head;
}

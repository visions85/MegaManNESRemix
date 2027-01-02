/* [MM7] Wily 2's last boss, page 23: the turtle (TKame $4B8630, TKameFire $4B9BE4, TKameMini $4B9EA0); mm6_e7_wily2.h takes this in.
 * 28 bars, 4 by touch; only its head can be hurt, by the few things that get there, and only while it is out; a hit makes it safe for 60 frames. By turns: four fires, one behind
 * the other ($4B8917; a quarter of the time once more), then it draws everything in, rises 16 px and rushes to the left wall ($4B8A79; up to four times), and the next time it leaves its
 * shell standing and flies off ($4B8D2F): three small turtles come out of it, one of three kinds (the letter over the door: none they walk and hop, S they spin about, E they dig), and it
 * returns when they are gone. The turtle is 128 x 80 px: its greens are background (w2_kame_paint7), what is red, orange and white of it sprites. ram7 has where it is: its picture's
 * left upper corner in the room, as the demake's. */
enum { KM_STEP = W2_COMMON_END, KM_TICK, KM_V, KM_G, KM_N, KM_LAST, KM_HUT, KM_DOOR, KM_X, KM_XF, KM_Y, KM_YF, KM_JET, KM_END };
/* its picture's step and the frames; a count and a speed ($4B8630's v30, f_34); how often, or the small ones' kind; its last attack; the shell's y + 128 (0: it has it on), how far its door is open; x and y + 128
 * with their 1/256; the jets burn */
_Static_assert(KM_END <= OWN7, "the turtle: memory");
enum { KMS_WAIT, KMS_COME, KMS_OPEN, KMS_BAR, KMS_FIRE, KMS_RUSH, KMS_SPLIT, KMS_BEATEN, KMS_GONE };
enum { KMP_BODY = 1, KMP_JET, KMP_FIRE, KMP_THIUN };     /* (and FIRE7: a player on fire, mm6_b7_freeze.h) */
enum { KM_X0 = 113, KM_Y0 = 113, KM_FIRST = 9, KM_JET1 = 4, KM_JET2 = 7, KM_THIUN = 10, KM_BURNS = 13 };
static int km_x7(void) { return W2(KM_X) - (W2(KM_X) >= 192 ? 256 : 0); }                                                /* (-64 to 191) */
static int km_y7(void) { return W2(KM_Y) - 128; }
static void km_go7(int dx, int dy)                       /* 1/256 px */
{
    uint8_t *m = ram7();
    const int x = (m[KM_X] << 8 | m[KM_XF]) + dx, y = (m[KM_Y] << 8 | m[KM_YF]) + dy;
    m[KM_X] = (uint8_t)(x >> 8); m[KM_XF] = (uint8_t)x; m[KM_Y] = (uint8_t)(y >> 8); m[KM_YF] = (uint8_t)y;
}
static void km_at7(int x, int y) { uint8_t *m = ram7(); m[KM_X] = (uint8_t)x; m[KM_Y] = (uint8_t)(y + 128); m[KM_XF] = m[KM_YF] = 0; }
static void km_step7(int s) { W2(KM_STEP) = (uint8_t)s; W2(KM_TICK) = 0; }
/* the cell of a step: 1 to 10 the cells 0 to 9, 14 the open mouth, 17 to 26 back again, 29 without its shell */
static int km_cell7(void) { const int s = W2(KM_STEP); return s == 0 ? 0 : s <= 10 ? s - 1 : s == 14 ? 14 : s >= 17 && s <= 26 ? 26 - s : 10; }
static int km_phase7(void) { return en_slot_kind(8) == T_W2_KAME7 ? R(O_PHASE + 8) : -1; }
static int km_out7(void) { return (W2(KM_STEP) >= 5 && W2(KM_STEP) <= 14) || (W2(KM_STEP) >= 17 && W2(KM_STEP) < 22); }   /* its head can be hit */
static void km_attack7(Obj *o, int state)                /* $4B99E0, $4B9A20, $4B9A60 */
{
    uint8_t *m = ram7();
    m[KM_LAST] = (uint8_t)o->phase; o->phase = state; o->timer = 0; m[KM_V] = m[KM_G] = m[KM_N] = 0;
    km_step7(state == KMS_FIRE ? 14 : 17);
    if (state == KMS_SPLIT) { m[KM_N] = (uint8_t)(1 + rnd(o) % 3); m[KM_HUT] = (uint8_t)(km_y7() - 26 + 128); m[KM_DOOR] = 0; }
    if (en_trace()) fprintf(stderr, "[wily2] turtle: %s%s\n", state == KMS_FIRE ? "fire" : state == KMS_RUSH ? "rush" : "split, kind ", state == KMS_SPLIT ? m[KM_N] == 1 ? "1" : m[KM_N] == 2 ? "2" : "3" : "");
}
static int km_minis7(void) { int n = 0; for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) n += en_slot_kind(i) == T_W2_KMINI7; return n; }
static void ai_w2_kame7(Obj *o)
{
    uint8_t *m = ram7();
    const int at = W2_KAMEP * 256, t = o->timer;
    if (o->phase && b4w_moved_now(o)) return;
    const int start = w2_scene7(W2_KAMEP);
    o->right = 0; o->flash = 0; o->cls = 0;
    if (o->phase == KMS_WAIT) {
        harmless(o); o->hidden = 1; en_hold(o, 0);
        if (!start || !b5w_player_free()) return;
        o->slot = b4w_to_slot8(o->slot);
        memset(m + KM_STEP, 0, KM_END - KM_STEP);
        m[W2_SCENE] = W2S_STAND; o->phase = KMS_COME; o->timer = 0; o->hp = -1; km_at7(KM_X0, -80); o->x = (at + KM_X0 + 24) * 256; o->y = 8 * 256;
        if (en_trace()) fprintf(stderr, "[wily2] the turtle comes\n");
        return;
    }
    if (o->phase >= KMS_FIRE && o->phase < KMS_BEATEN) {
        if (km_out7()) {
            box(o, 1, 4, 16, 28);
            if (cs_hits7(o, C7_KAME, 60) == 2) {         /* $4B986C */
                o->phase = KMS_BEATEN; o->timer = 0; m[KM_G] = 60; m[KM_N] = m[KM_V] = m[KM_JET] = m[KM_HUT] = 0;
                W(0xDC, 0x1A); W(0x0640, 0); harmless(o);
                w2_shots_away7(T_W2_KMINI7);
                for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_W2_KPART7) { W(O_TYPE + i, 0); W(O_CLASS + i, 0); }
                if (en_trace()) fprintf(stderr, "[wily2] the turtle is beaten\n");
            }
        } else { box(o, 6, 4, 16, 28); W(O_INBOX + o->slot, 0); if (R(0x0640)) W(0x0640, R(0x0640) - 1); }
        o->flash = 0;
    } else { harmless(o); W(O_INBOX + o->slot, 0); }
    ++o->timer;
    const int step = m[KM_STEP];
    int hold = 0;                                        /* (its picture's step waits) */
    switch (o->phase) {
    case KMS_COME:                                       /* $4B8668 */
        if (t == 0 && child_as(o, T_W2_KPART7, at + 187, 120, 0, KMP_BODY) < 0) o->timer = 0;
        if (t == 59) SOUND(0x0C);
        if (t < 60) break;
        o->timer = 61;
        km_go7(0, (int8_t)m[KM_G] * 64);
        if ((int8_t)m[KM_G] < 28) ++m[KM_G];
        if (km_y7() < KM_Y0) break;
        km_at7(KM_X0, KM_Y0);
        if (!m[KM_N]) { m[KM_N] = 1; m[KM_G] = (uint8_t)-12; SFX7(eq, 0x26); w2_quake7(90); break; }
        m[KM_N] = m[KM_G] = 0; o->timer = 0; o->phase = KMS_OPEN;
        break;
    case KMS_OPEN:
        if (t == 60) km_step7(1);
        if (t < 60) break;
        o->timer = 61;
        if (step == 10 && ++m[KM_G] >= 31) { m[KM_G] = 0; o->phase = KMS_BAR; o->timer = 0; }
        break;
    case KMS_BAR: o->timer = t; if (cs_fill7(o)) { m[W2_SCENE] = W2S_FREE; o->phase = KMS_WAIT; km_attack7(o, KMS_FIRE); } break;
    case KMS_FIRE:                                       /* $4B8917 */
        if (t == 29) {
            int before = 0, x, y;
            ++m[KM_N]; SFX7(fire, 0x31);
            en_player_pos(&x, &y);
            for (int i = 0; i < 4; ++i) {
                const int s = child_as(o, T_W2_KPART7, at + km_x7() + 8, km_y7() + 74, 0, KMP_FIRE);
                if (s < 0) break;
                W(O_TIMER + s, i * 6); W(O_AUX + s, before); en_set_speed(s, 0, y - 1);   /* (its vy: the height it goes for) */
                before = s;
            }
        } else if (t == 59) {
            if (m[KM_N] < 2 && rnd(o) % 4 == 0) o->timer = 0;
            else km_attack7(o, m[KM_LAST] == KMS_RUSH ? KMS_SPLIT : KMS_RUSH);
        }
        break;
    case KMS_RUSH:                                       /* $4B8A79 (timer: only while it is shut) */
        if (step == 26) { if (t >= 5) { km_step7(0); o->timer = 0; m[KM_JET] = 1; } else hold = 1; break; }
        if (step >= 17) { o->timer = 0; break; }
        if (step == 10) { if (++m[KM_V] >= 5) km_attack7(o, KMS_FIRE); break; }
        if (step) break;
        o->timer = t;
        if (t == 0) {
            if (m[KM_V] < 30) ++m[KM_V];
            else if (KM_Y0 - km_y7() < 16) km_go7(0, -256);
            else { SFX7(boost, 0x3C); o->timer = 1; m[KM_V] = m[KM_G] = 0; }
        } else if (t == 1) {
            km_go7(-m[KM_V] * 256 / 6, 0);
            if (km_x7() + 32 < 16) { SFX7(eq, 0x26); w2_quake7(30); km_at7(-16, km_y7()); o->timer = 2; }
            else if (m[KM_V] < 36) ++m[KM_V];
        } else if (t == 2) {
            if (m[KM_G] < 5) { ++m[KM_G]; break; }
            km_go7(614, 0);
            if (km_x7() < KM_X0) break;
            km_at7(KM_X0, km_y7());
            if (++m[KM_N] < 4 && rnd(o) % 5 < 2) { o->timer = 0; m[KM_V] = 25; m[KM_G] = 0; } else o->timer = 3;
        } else if (km_y7() < KM_Y0) km_go7(0, 256);
        else { km_at7(KM_X0, KM_Y0); m[KM_JET] = 0; m[KM_V] = 0; km_step7(1); }
        break;
    case KMS_SPLIT:                                      /* $4B8D2F */
        if (step == 26) { if (t >= 5) { SFX7(boost, 0x3C); km_step7(29); o->timer = 0; m[KM_JET] = 1; } else hold = 1; break; }
        if (step >= 17 && step < 26) { o->timer = 0; break; }
        if (step == 10) { m[KM_HUT] = 0; km_attack7(o, KMS_FIRE); break; }
        if (step != 29) break;
        o->timer = t;
        if (t == 0) { if (m[KM_HUT] < KM_Y0 + 128) ++m[KM_HUT]; else o->timer = 1; }
        else if (t == 1) {
            if (++m[KM_V] < 30) break;
            if (m[KM_V] == 40) m[KM_DOOR] = 1; else if (m[KM_V] == 45) { m[KM_DOOR] = 2; SFX7(armreturn, 0x27); }
            km_go7(0, -4 * 256);
            if (km_y7() + 80 < -16) { m[KM_JET] = 0; o->timer = 2; m[KM_V] = 60; }
        } else if (t < 5) {                              /* (2-4: a small one after 60, 120, 120 frames) */
            if (m[KM_V] && --m[KM_V]) break;
            const int s = child_as(o, T_W2_KMINI7, at + km_x7() + 77, KM_Y0 + 86, 0, 0);
            if (s < 0) { m[KM_V] = 1; break; }
            m[KM_V] = 120; o->timer = t + 1;
        } else if (t == 5) { if (!km_minis7()) { m[KM_JET] = 1; m[KM_V] = 0; o->timer = 6; } }
        else if (t == 6) {
            if (m[KM_V] < 20) ++m[KM_V];
            if (m[KM_V] == 5) m[KM_DOOR] = 1; else if (m[KM_V] == 10) { m[KM_DOOR] = 0; SFX7(armreturn, 0x27); }
            km_go7(0, 4 * 256);
            if (km_y7() < KM_Y0) break;
            km_at7(KM_X0, KM_Y0); SFX7(eq, 0x26); w2_quake7(30); m[KM_V] = 0; m[KM_JET] = 0; o->timer = 7;
        } else { if (km_y7() + 128 - m[KM_HUT] < 26) --m[KM_HUT]; if (++m[KM_V] > 30) { m[KM_V] = 0; km_step7(1); o->timer = 0; } }
        break;
    case KMS_BEATEN:                                     /* $4B910E: ever more bursts, a flash, and it is gone. (m[KM_V]: 1 the timer's second round) */
        if (t + 256 * m[KM_V] == m[KM_G] + 256 * m[KM_N]) {
            const int n = t + 256 * m[KM_V], to = n < 420 ? n + 20 - n * 15 / 420 : n + 5;
            m[KM_G] = (uint8_t)to; m[KM_N] = (uint8_t)(to >> 8);
            child_as(o, T_W2_KPART7, at + km_x7() + 32 + (R(0xE3) * 80 >> 8), km_y7() + 48 + (R(0xE4) * 48 >> 8), 0, KMP_THIUN); SFX7(explosion, 0x27);
        }
        if (t == 255) { o->timer = 0; m[KM_V] = 1; }
        if (!m[KM_V] || t < 224) { hold = 1; break; }
        o->phase = KMS_GONE; o->timer = 0; cs_beaten7(o, 60);
        break;
    case KMS_GONE: o->hidden = 1; if (t >= 16) o->fate = 2; return;
    }
    /* its picture goes on; where it is */
    if (!hold && ((m[KM_STEP] >= 1 && m[KM_STEP] < 10) || (m[KM_STEP] >= 17 && m[KM_STEP] < 26)) && ++m[KM_TICK] > 5) km_step7(m[KM_STEP] + 1);
    const int c = km_cell7(), y = km_y7() + 16 + 56;
    en_hold(o, c == 14 ? 11 : c);
    o->hidden = y < 8;
    o->x = (at + km_x7() + 24) * 256; o->y = (y < 8 ? 8 : y) * 256;
}
static void ai_w2_kpart7(Obj *o)
{
    const uint8_t *m = ram7();
    const int st = km_phase7(), at = W2_KAMEP * 256;
    if (o->phase == FIRE7) { fire_player7(o, KM_BURNS, st >= KMS_FIRE && st < KMS_BEATEN); return; }
    o->right = 0; o->hidden = 0;
    if (o->phase == KMP_THIUN) { harmless(o); en_hold(o, KM_THIUN + o->timer / 4); if (++o->timer >= 12) { o->fate = 2; o->hidden = 1; } return; }
    if (st < KMS_COME || st > KMS_SPLIT) { o->fate = 2; o->hidden = 1; harmless(o); return; }
    if (o->phase == KMP_BODY) {                          /* what of it is hard: its body, the shell while that stands alone; and its jets */
        const int y = km_y7(), away = m[KM_HUT] && y < 20;
        o->hidden = !m[KM_JET];
        const int side = st == KMS_RUSH && R(O_TIMER + 8) == 1;
        en_hold(o, (side ? KM_JET2 : KM_JET1) + R(0xF3) % 6 / 2);
        o->x = (at + km_x7() + 74) * 256;
        if (away && !m[KM_JET]) { o->y = (KM_Y0 + 16 + 60) * 256; o->x = (at + KM_X0 + 77) * 256; box(o, 6, 0, 50, 40); }
        else { o->y = (y + 16 + 42 < 8 ? 8 : y + 16 + 42) * 256; o->hidden |= y + 58 < 8; box(o, 6, 4, 84, 64); }   /* (when it rushes, a slide fits under it and he standing does not) */
        W(O_INBOX + o->slot, 0);
        return;
    }
    /* KMP_FIRE: 1.25 px a frame; the first after his height, looked up every 20 frames, the others after the one before them (aux) */
    const int lead = o->aux;
    en_hold(o, R(0xF3) / 6 % 4);
    (void)fire_on7(o, 2, 14, 23);
    if (o->timer) { --o->timer; return; }
    o->x -= 320;
    if (!lead) {
        int x, y;
        if (px(o->y) < o->vy) o->y += 128; else if (px(o->y) > o->vy) o->y -= 128;
        en_player_pos(&x, &y);
        if (R(0xF3) % 20 == 0 && x < px(o->x)) o->vy = y - 1;
    } else if (en_slot_kind(lead) == T_W2_KPART7 && R(O_PHASE + lead) == KMP_FIRE) {
        const int d = (int)(en_get_y(lead) - o->y);
        if (d >= 384) o->y += 192; else if (d <= -384) o->y -= 192;
    }
    if (px(o->x) < at - 8) { o->fate = 2; o->hidden = 1; }
}
/* The small turtles. phase: 0 out of the shell, 1 it walks, 2 it hops, 3 a pause, 4 it turns, 5 it rises / digs, 6 it flies about / is under him, 7 it falls / leaps, 8 a pause, 9 home, 10 in; timer: its
 * frames; aux: bounces / px in the ground */
enum { KMI_OUT, KMI_WALK, KMI_HOP, KMI_PAUSE, KMI_TURN, KMI_RISE, KMI_ABOUT, KMI_FALL, KMI_LAND, KMI_HOME, KMI_IN, KMI_DIG, KMI_UP, KMI_LEAP };
enum { KMI_X0 = W2_KAMEP * 256 + KM_X0 + 77, KMI_Y0 = KM_Y0 + 86, KMI_FLOOR = KMI_Y0 + 2 };
static int km_floor7(Obj *o) { if (!solid7(o, 0, 7)) return 0; o->y = (((px(o->y) + 7) & ~15) - 7) * 256; o->vy = 0; return 1; }
static void ai_w2_kmini7(Obj *o)
{
    const int kind = W2(KM_N), at = W2_KAMEP * 256, x = px(o->x) - at;
    int c = o->timer / 7 % 3, cut = 0, in = 0;
    o->hidden = 0;
    if (km_phase7() != KMS_SPLIT) { o->fate = 2; o->hidden = 1; harmless(o); return; }
    if (px(o->x) > KMI_X0 - 16 || o->aux >= 26) harmless(o);
    else { box(o, 1, 3, 24, 16); if (en_take_hits(o) == 2) return; }
    ++o->timer;
    switch (o->phase) {
    case KMI_OUT:
        in = 1; o->right = 0; o->x -= 128;
        if (px(o->x) > KMI_X0 - 48) break;
        o->y = KMI_FLOOR * 256; o->timer = kind == 1 ? 60 : 0; o->phase = kind == 1 ? KMI_WALK : KMI_PAUSE;
        break;
    case KMI_WALK:                                       /* (the wall turns it; a hop each 100 frames) */
        o->x += o->right ? 128 : -128;
        if (!o->right && solid7(o, -16, -8)) o->right = 1;
        if (o->right && px(o->x) >= KMI_X0 - 48) { o->phase = KMI_IN; o->y = KMI_Y0 * 256; break; }
        if (o->timer >= 100) { o->phase = KMI_HOP; o->vy = -16 * 64; SFX7(byon, 0x3B); }
        break;
    case KMI_HOP: c = 0; o->y += o->vy; o->vy += 64; if (o->vy > 0 && km_floor7(o)) { o->phase = KMI_WALK; o->timer = 0; } break;
    case KMI_PAUSE: c = 0; if (o->timer >= 20) { o->phase = KMI_TURN; o->timer = 0; if (kind == 2) SFX7(spin, 0x3C); } break;
    case KMI_TURN:
        c = o->timer < 5 ? 3 : 4 + (o->timer - 5) / 3 % 5;
        if (o->timer >= 50) { o->phase = kind == 2 ? KMI_RISE : KMI_DIG; o->aux = 0; o->timer = 0; }
        break;
    case KMI_RISE: {
        c = 4 + o->timer / 3 % 5; o->y -= 384;
        if (px(o->y) > 48 + 40) break;
        int X, Y;
        en_player_pos(&X, &Y);
        o->phase = KMI_ABOUT; o->aux = 0; sf_toward7(o, X, Y + 5, 0x400, 0); if (!o->vx) o->vx = 1;
        break;
    }
    case KMI_ABOUT:                                      /* 4 px a frame, off the walls, the ceiling and the floor, ten times; then it falls on */
        c = 4 + R(0xF3) / 3 % 5; o->x += o->vx; o->y += o->vy;
        if (o->vy < 0 && px(o->y) < 28) { o->y = 28 * 256; o->vy = -o->vy; ++o->aux; }
        else if (o->vy > 0) { const int v = o->vy; if (km_floor7(o)) { o->vy = -v; ++o->aux; } }
        if (o->vx < 0 && (x < 32 || solid7(o, -16, 0))) { o->x = (at + 32) * 256; o->vx = -o->vx; ++o->aux; }
        else if (o->vx > 0 && (x > 224 || solid7(o, 15, 0))) { o->x = (at + 224) * 256; o->vx = -o->vx; ++o->aux; }
        if (o->aux < 10) break;
        o->phase = KMI_FALL; o->vy = 0; o->aux = 0;
        break;
    case KMI_FALL:
        c = 4 + R(0xF3) / 3 % 5; o->x += o->vx; o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (x < 32) { o->x = (at + 32) * 256; o->vx = abs(o->vx); } else if (x > 224) { o->x = (at + 224) * 256; o->vx = -abs(o->vx); }
        if (km_floor7(o)) { o->phase = KMI_LAND; o->timer = 0; o->vx = 0; }
        break;
    case KMI_DIG: case KMI_UP: {                         /* 153 px down, under him, and up again (aux, px; the object itself stays in the picture) */
        c = 4 + o->timer / 3 % 5;
        if (o->timer > 250) o->timer -= 240;
        if (o->phase == KMI_DIG) {
            if (++o->aux >= 153) { int X, Y; en_player_pos(&X, &Y); X -= at; o->x = (at + (X < 32 ? 32 : X > 224 ? 224 : X)) * 256; o->phase = KMI_UP; }
        } else if (!--o->aux) { o->phase = KMI_LEAP; o->right = player_x() > px(o->x); o->vy = -16 * 64; o->y = KMI_FLOOR * 256; break; }
        o->y = (KMI_FLOOR + (o->aux < 28 ? o->aux : 28)) * 256;
        o->hidden = o->aux >= 18; cut = o->aux < 1 ? 0 : o->aux <= 8 ? 1 : o->aux <= 16 ? 2 : 3;
        break;
    }
    case KMI_LEAP:
        c = 4 + R(0xF3) / 3 % 5; o->x += o->right ? 384 : -384;
        if (o->right ? x > 224 || solid7(o, 15, 0) : x < 32 || solid7(o, -16, 0)) o->right ^= 1;
        o->y += o->vy; o->vy += 64;
        if (o->vy > 0 && km_floor7(o)) { o->phase = KMI_LAND; o->timer = 0; }
        break;
    case KMI_LAND: c = o->timer < 25 ? 4 : 3; if (o->timer >= 30) { o->phase = KMI_HOME; o->right = px(o->x) < KMI_X0 - 48; } break;
    case KMI_HOME:
        o->x += o->right ? 128 : -128;
        if (abs(px(o->x) - (KMI_X0 - 48)) <= 2) { o->phase = KMI_IN; o->y = KMI_Y0 * 256; }
        break;
    default: in = 1; o->right = 1; o->x += 128; if (px(o->x) >= KMI_X0) { o->fate = 2; o->hidden = 1; return; }
    }
    if (o->phase == KMI_WALK || o->phase == KMI_HOME || o->phase == KMI_IN || o->phase == KMI_OUT) if (o->timer > 210) o->timer -= 105;
    if (in) {                                            /* what is behind the shell's front is not seen (E7_MADE: 24, 16, 8 px of it) */
        const int seen = KMI_X0 - 1 - px(o->x);
        o->hidden = seen < 8;
        if (seen < 32) c += KM_FIRST + 3 * (seen >= 24 ? 0 : seen >= 16 ? 1 : 2) + 9 * o->right;
    }
    if (cut) c += KM_FIRST + 18 - 4 + 5 * (cut - 1);
    en_hold(o, c);
}
/* ---- the background's part ---- */
static int km_val7(uint8_t v) { return (v & 15) >= 13 ? 0 : (v & 0x3F) == 0x0B || (v & 0x3F) == 0x16 ? 1 : (v & 0x3F) == 0x1B || (v & 0x3F) == 0x27 ? 2 : 3; }
static void w2_kame_want7(W2Key7 *q)
{
    const uint8_t *m = ram7();
    const int st = km_phase7();
    if (st < KMS_COME || st > KMS_BEATEN || R(0x57) != W2_KAMEP) return;
    if (km_y7() + 96 <= 0 && !m[KM_HUT]) return;
    q->k[0] = W2K_KAME; q->k[2] = km_x7(); q->k[3] = km_y7(); q->k[4] = km_cell7();
    if (m[KM_HUT] && m[KM_STEP] == 29) { q->k[5] = m[KM_HUT]; q->k[6] = m[KM_DOOR]; q->k[7] = m[KM_N]; }
}
static void w2_kame_paint7(const W2Key7 *q)
{
    const int x = q->k[2], y = q->k[3] + 16, c = q->k[4], hy = q->k[5] - 128 + 16;
    if (q->k[5]) {
        w2_blit7("kame", 0, 240, 128, 80, x, y, 1, km_val7);
        w2_blit7("kame", (q->k[6] + 1) * 128, 160, 128, 80, x, hy, 1, km_val7);
        if (q->k[7] > 1) w2_blit7("kame_number", (q->k[7] - 2) * 16, 0, 16, 16, x + 44, hy + 40, 1, km_val7);
    }
    w2_blit7("kame", c % 5 * 128, c / 5 * 80, 128, 80, x, y, 1, km_val7);
    memset(s_w2can7[208], -1, sizeof s_w2can7[0] * 8);                                                                  /* (its lowest row is in the floor, whose colours are others) */
}
static const uint8_t *w2_kame_colours7(void)
{
    static const uint8_t white[3] = {0x30, 0x30, 0x30};
    const int h = R(0x0640);
    return km_phase7() >= KMS_FIRE && h && (60 - h) % 10 >= 5 ? white : k_kame_col7;                                                       /* (kame.pc) */
}
static int km_flash7(int page) { return page == W2_KAMEP && km_phase7() == KMS_GONE && R(O_TIMER + 8) < 6; }
static void w2_kame_tick7(int k) { (void)k; }

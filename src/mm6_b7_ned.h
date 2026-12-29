/* [MM7] Wily 3's boss: Hannya Ned (TNed2 $4BB3F8; mm6_e7_wily3.h takes this in). 144 x 144 px of machine over an endless road: the room goes on to the
 * right with it, 1 px a frame, so here the page stands still, the road runs to the left under Mega Man and takes him with it, and nothing gets him past
 * its left arm. It bobs 24 px up and down and sends a missile every 50 frames (he can ride one: its eyes, all that can be hurt, are too high for a leap from the
 * road); then a beam out of its brow that swings over the room, a run to the middle with two bombs out of its horns, and the missiles again.
 * It is background, as the T. rex (mm6_b7_slash_king.h): the whole page is made anew for each frame out of ram7 and the pictures, only what
 * differs is written. What is red of it is sprites, the beam too (ned_beam7: fifteen pieces are more than there are objects). */
enum { N7_STATE = W3_SEENEND7, N7_TL, N7_TH, N7_BOB, N7_X, N7_Y, N7_ROAD, N7_HL, N7_HR, N7_HIT, N7_SHOTS, N7_BOTH, N7_BOOM, N7_BOOMH,
       N7_SHOW, N7_SX, N7_SYL, N7_SYH, N7_SROAD, N7_SHL, N7_SHR, N7_SHIT, N7_SEYES, N7_SJET, N7_END };
enum { NS_NONE, NS_WALK, NS_DOWN, NS_FILL, NS_SHOOT, NS_BEAM, NS_BOMBS, NS_DYING, NS_GONE };
enum { NP_EYES7 = 1, NP_BODY7, NP_BOOM7 };               /* T_W3_NED7's phases */
enum { NM_MISSILE7 = 1, NM_BOMB7, NM_BEAM7, NM_BURST7 }; /* T_W3_NEDM7's */
enum { NED_PAGE = 37, NED_W = 144, NED_H = 144, NED_REST = 16, NED_ROOF = 176, NED_MID = 40, NED_WALL = 16, NED_ROUND = 96, NED_BEAMS = 15 };
static int ned_t7(void) { return ram7()[N7_TL] | ram7()[N7_TH] << 8; }
static void ned_time7(int t) { ram7()[N7_TL] = (uint8_t)t; ram7()[N7_TH] = (uint8_t)(t >> 8); }
static void ned_go7(int state) { ram7()[N7_STATE] = (uint8_t)state; ned_time7(0); if (en_trace()) fprintf(stderr, "[ned7] state %d\n", state); }
/* its picture's top, from the room's (16 more on the screen); N7_Y has NED_ROOF more */
static int ned_y7(void) { return ram7()[N7_Y] - NED_ROOF + (ram7()[N7_STATE] == NS_DYING ? ned_t7() / 10 : 0); }
static int ned_fights7(void) { const int s = ram7()[N7_STATE]; return s >= NS_SHOOT && s <= NS_BOMBS; }
static int ned_here7(void) { return ram7()[N7_STATE] > NS_NONE && R(0x57) == NED_PAGE && !R(0x56); }
static void ned_colours7(int s);
static int ned_dice7(int n) { return ((R(0xE1) * 5 ^ R(0xE3) * 3 ^ R(0xF3) * 7) & 255) * n >> 8; }   /* 0 to n - 1 (read, never stepped) */
static void ned_bob7(void)                               /* $4BC7F4 */
{
    uint8_t *m = ram7();
    m[N7_Y] = (uint8_t)(NED_ROOF + NED_MID + (24 * sin256(m[N7_BOB] * 2048 / 3) + 128) / 256);
    m[N7_BOB] = (uint8_t)((m[N7_BOB] + 1) % 96);
}
static int ned_child7(int k, int type, int phase, int x, int y)   /* x, y: from its picture's corner, to the object's place */
{
    const int s = en_spawn(k, (unsigned)type, NED_PAGE * 256 + ram7()[N7_X] + x, ned_y7() + 16 + y, 0);
    if (s >= 0) W(O_PHASE + s, phase);
    return s;
}
/* the beam's piece n (its middle; $4BC8DC): from the brow, 16 px each, at an angle in tenths of a degree that swings by 9 a frame. 0: that one is not there */
static int ned_piece7(int k, int n, int *x, int *y)
{
    const int t = ned_t7() - 60, turn = t < 0 ? 0 : t < 85 ? -t : t < 110 ? t - 170 : t < 135 ? 50 - t : t - 220;
    const int a = (720 + 9 * turn) * 4096 / 225, x0 = ram7()[N7_X] + 72, y0 = ned_y7() + 16 + 20;
    if (ram7()[N7_STATE] != NS_BEAM || n >= NED_BEAMS) return 0;
    for (int i = 0; i < n; ++i) {                        /* (as far as the one after the first in something solid) */
        const int X = x0 + (i * 16 * sin256(a + 0x4000) >> 8) + 8, Y = y0 + (i * 16 * sin256(a) >> 8) + 12;
        if (X > 255 || Y > 239 || en_solid(en_tile(k, NED_PAGE * 256 + X, Y))) return 0;
    }
    *x = x0 + (n * 16 * sin256(a + 0x4000) >> 8) + 8; *y = y0 + (n * 16 * sin256(a) >> 8) + 8;
    return 1;
}
static void ned_tick7(int k, int s)
{
    uint8_t *m = ram7();
    const int st = m[N7_STATE], y = ned_y7();
    if (st == NS_NONE) return;
    /* what this frame's sprites were made from; the background has to wait for them */
    m[N7_SHOW] = st >= NS_DOWN && st < NS_GONE; m[N7_SX] = m[N7_X]; m[N7_SYL] = (uint8_t)y; m[N7_SYH] = (uint8_t)(y >> 8); m[N7_SROAD] = m[N7_ROAD];
    m[N7_SHL] = m[N7_HL]; m[N7_SHR] = m[N7_HR]; m[N7_SHIT] = m[N7_HIT]; m[N7_SJET] = (uint8_t)(st == NS_DYING ? 0 : 1 + (R(0xF3) >> 1 & 3));
    m[N7_SEYES] = (uint8_t)(m[N7_HIT] > 40 ? m[N7_HIT] > 50 && m[N7_HIT] <= 55 ? 3 : 2 : pl_alive() && R(O_Y) - HIS7 - 16 < y + 32);
    ned_colours7(s);
    if (R(0x58) || R(0x57) != NED_PAGE) return;
    const int t = ned_t7() + 1;
    if (st != NS_WALK) ned_time7(t);
    if (m[N7_HIT]) --m[N7_HIT];
    if (ned_fights7()) {
        int body = 0, beam = 0;
        if (++m[N7_ROAD] >= NED_WALL + NED_ROUND) m[N7_ROAD] = NED_WALL;
        for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) {
            const int kind = en_slot_kind(i);
            body |= kind == T_W3_NED7 && R(O_PHASE + i) == NP_BODY7; beam |= kind == T_W3_NEDM7 && R(O_PHASE + i) == NM_BEAM7;
            if (kind == T_CBOMB7) { const int x = (R(O_XPAGE + i) << 8 | R(O_X + i)) - 1; W(O_XPAGE + i, x >> 8); W(O_X + i, x); }   /* (a blast stays where it was on the road) */
        }
        if (!body) ned_child7(k, T_W3_NED7, NP_BODY7, 46, 71);
        if (st == NS_BEAM && !beam) ned_child7(k, T_W3_NEDM7, NM_BEAM7, 80, 28);
    }
    switch (st) {
    case NS_DOWN:
        if (m[N7_Y] < NED_ROOF + NED_MID) { m[N7_Y] = (uint8_t)(m[N7_Y] + 2); break; }
        ned_go7(NS_FILL);
        break;
    case NS_FILL: ned_bob7(); break;                     /* (ai_w3_ned7 says when it is over) */
    case NS_SHOOT:
        m[N7_X] = NED_REST; ned_bob7();
        if (t % 50) break;
        ned_time7(t % 200);
        if ((m[N7_SHOTS] >= 3 && ned_dice7(100) >= 60) || m[N7_SHOTS] >= 6) { m[N7_SHOTS] = 0; ned_go7(NS_BEAM); break; }
        ++m[N7_SHOTS];
        ned_child7(k, T_W3_NEDM7, NM_MISSILE7, 32 + 52, 96 + 16);
        SFX7(pounce, 0x25);
        break;
    case NS_BEAM:                                        /* 60 frames as it begins, then as ned_piece7 has it */
        m[N7_X] = NED_REST; ned_bob7();
        SFX7(beam, 0x2D);
        if (t < 60 + 155) break;
        mm6_music7_sfx_stop(SE7_beam);
        m[N7_BOTH] = m[N7_HL] = m[N7_HR] = 0; ned_go7(NS_BOMBS); ned_time7(0);
        break;
    case NS_BOMBS:                                       /* 2 px a frame on, 1 back; a hatch opens at 120 and at 96, 30 frames later its bomb comes out */
        ned_bob7();
        if (!m[N7_BOTH]) { m[N7_X] += 2; if (m[N7_X] > 128) m[N7_BOTH] = 1; break; }
        --m[N7_X];
        if (m[N7_HR] && --m[N7_HR] == 30) { ned_child7(k, T_W3_NEDM7, NM_BOMB7, 98 + 16, 14 + 16); SFX7(boostmini, 0x3C); }
        if (m[N7_HL] && --m[N7_HL] == 30) { ned_child7(k, T_W3_NEDM7, NM_BOMB7, 17 + 16, 11 + 16); SFX7(boostmini, 0x3C); }
        if (m[N7_X] <= NED_REST) {
            if (m[N7_HL] || m[N7_HR]) break;
            m[N7_X] = NED_REST; m[N7_SHOTS] = 0; ned_go7(NS_SHOOT);
            break;
        }
        if (m[N7_BOTH] > 1) break;
        if (!m[N7_HR] && m[N7_X] <= 120) { m[N7_HR] = 60; break; }
        if (!m[N7_HL] && m[N7_X] <= 96) { m[N7_HL] = 60; m[N7_BOTH] = 2; }
        break;
    case NS_DYING: {
        const int next = m[N7_BOOM] | m[N7_BOOMH] << 8;
        W(SHAKE_X, t < 480 ? t >> 1 & 1 : 0);
        if (t == next && t < 480) {
            const int n = t + (t < 390 ? 20 - t * 15 / 390 : 5);
            m[N7_BOOM] = (uint8_t)n; m[N7_BOOMH] = (uint8_t)(n >> 8);
            ned_child7(k, T_W3_NED7, NP_BOOM7, 32 + ned_dice7(64), 32 + (ned_dice7(80) + t) % 80);
            SFX7(explosion, 0x27);
        }
        if (t >= 480) ned_go7(NS_GONE);
        break;
    }
    case NS_GONE: if (t > 200) ned_time7(200); break;
    default: break;
    }
}
static void ned_pad7(void)                               /* what he does instead of his player: to the right edge, and round (a pad counts only when written before he moves: by the object, two players: ned_each7) */
{
    const int t = ned_t7(), held = !t ? R(O_X) < 224 : t < 4 ? 2 : 0;
    if (ram7()[N7_STATE] != NS_WALK || !pl_alive()) return;
    W(0x40, held); W(0x41, 0); W(0x42, 0); W(0x43, 0); W(0x99, held & 15); W(0x9A, 0); W(0x9E, 0);
    mm6_coop_pad(held, 0);
}
/* for each player: the road takes him along, and its arm pushes him ($4BB87A: 48 px from its left edge, his picture's) */
static void ned_each7(int k)
{
    const uint8_t *m = ram7();
    const int least = m[N7_X] + 48 + 16;
    ned_pad7();
    if (!ned_fights7() || R(0x58) || R(O_XPAGE) != NED_PAGE || R(O_YPAGE) || !pl_alive()) return;
    if (R(O_X) > least) en_push_player(k, -256);
    if (R(O_X) < least) W(O_X, least);
}
/* What can be hurt: its eyes (slot 8, with the bar). Its body turns shots away and hurts (4): a second one */
static void ai_w3_ned7(Obj *o)
{
    uint8_t *m = ram7();
    const int st = m[N7_STATE];
    o->right = 0; o->hidden = 1; en_hold(o, 0);
    if (o->phase == NP_BOOM7) { harmless(o); o->fate = 5; return; }
    if (o->phase == NP_BODY7) {
        W(O_INBOX + o->slot, 0); o->flash = 0;
        if (!ned_fights7()) { harmless(o); o->fate = 2; return; }
        o->x = (NED_PAGE * 256 + m[N7_X] + 46) * 256; o->y = (ned_y7() + 16 + 71) * 256; box(o, 6, 4, 68, 124);
        return;
    }
    if (b4w_moved_now(o)) { harmless(o); return; }
    if (st == NS_NONE || !o->phase) {
        harmless(o);
        if (CAM_X != NED_PAGE * 256 || R(0x58) || !b5w_player_free() || R(O_XPAGE) != NED_PAGE || R(O_YPAGE)) return;
        memset(m + N7_STATE, 0, N7_END - N7_STATE);
        m[N7_X] = NED_REST; ned_go7(NS_WALK);
        o->phase = NP_EYES7; o->timer = 0; o->hp = 0;
        o->slot = b4w_to_slot8(o->slot);
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;
    if (st == NS_WALK) {                                 /* the last 16 px of the way the room comes along */
        const int t = ned_t7();
        int far = 0, all = 1;
        harmless(o);
        if (!mm6_coop_ready()) ned_pad7();
        if (t) {
            ned_time7(t + 1);
            if (t >= 8) { SOUND(0x0C); ned_go7(NS_DOWN); }
            return;
        }
        MM6_EACH_PLAYER if (pl_alive()) { far |= R(O_X) >= 128; all &= R(O_X) >= 224; }
        if (far && m[N7_ROAD] < NED_WALL) { ++m[N7_ROAD]; MM6_EACH_PLAYER en_push_player(o->stage, -256); }
        if (all || ++o->timer > 400) ned_time7(1);
        return;
    }
    if (st == NS_DOWN) { harmless(o); b2w_lock_input(1); return; }
    if (st == NS_FILL) { harmless(o); if (cs_fill7(o)) ned_go7(NS_SHOOT); return; }
    if (!ned_fights7()) { harmless(o); if (st == NS_GONE) o->fate = 2; return; }
    o->x = (NED_PAGE * 256 + m[N7_X] + 88) * 256; o->y = (ned_y7() + 16 + 45) * 256; box(o, 1, 4, 16, 26);
    const int hit = cs_hits7(o, C7_NED, 60);
    o->flash = 0;
    if (hit == 1) m[N7_HIT] = 60;
    if (hit != 2) return;
    mm6_music7_sfx_stop(SE7_beam); W(0xDC, 0x1A);        /* (quiet; then its end, ned_tick7) */
    m[N7_HIT] = m[N7_HL] = m[N7_HR] = 0; m[N7_BOOM] = 90; m[N7_BOOMH] = 0;
    ned_go7(NS_DYING); harmless(o);
    cs_beaten7(o, 480 + 60);
}
/* Its missile (TNed2Missile $4BCAD4): 1/10 px a frame faster each frame, up to 4; its top carries, its sides and its nose hurt (2) and burst it. The bomb
 * ($4BCDE8): 2 px a frame, falling; a shot or something solid sets it off. The beam: one piece that hurts, the one at a player. (All 1 px a frame slower: the road) */
static void ai_w3_nedm7(Obj *o)
{
    const int on = ned_fights7(), road = on ? 256 : 0, v = R(O_INBOX + o->slot);
    const int32_t x0 = o->x, y0 = o->y;
    o->right = 0;
    if (ram7()[N7_STATE] >= NS_DYING && o->phase != NM_BURST7) { harmless(o); o->hidden = 1; o->fate = 2; return; }
    switch (o->phase) {
    case NM_MISSILE7: {
        const int ride = en_rider(o);
        int hit = 0;
        W(O_INBOX + o->slot, 0);
        if (o->timer < 40) ++o->timer;
        en_hold(o, R(0xF3) >> 1 & 3);
        o->x += o->timer * 256 / 10 - road;
        MM6_EACH_PLAYER {
            int x, y; en_player_pos(&x, &y);
            hit |= pl_alive() && abs(x - px(o->x)) < 11 + 9 && y + HEAD > px(o->y) - 1 && y - HEAD < px(o->y) + 6;
        }
        if (hit) { shot_box(o, 2, 26, 14); o->phase = NM_BURST7; o->timer = 0; break; }
        solid_box(o, 0x50, 22, 12);
        en_carry(o, ride, x0 - road, y0);
        if (px(o->x) > NED_PAGE * 256 + 256 + 24) { o->fate = 2; o->hidden = 1; }
        break;
    }
    case NM_BURST7:                                      /* (two frames for MM6 to see him in it) */
        shot_box(o, 2, 26, 14); en_hold(o, R(0xF3) >> 1 & 3);
        if (++o->timer < 2) break;
        harmless(o); SFX7(explosion, 0x27); o->fate = 5;
        break;
    case NM_BOMB7:
        W(O_INBOX + o->slot, 0); box(o, 1, 2, 24, 24); en_hold(o, 4);
        o->x += 512 - road; o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (!v && !solid7(o, 0, 11)) break;
        { const int s = child_as(o, T_CBOMB7, px(o->x) + 8, px(o->y) + 8, 0, C7_BLAST); if (s >= 0) W(O_AUX + s, 2); }
        SFX7(d6s2, 0x27); harmless(o); o->hidden = 1; o->fate = 2;
        break;
    case NM_BEAM7: {
        int at = -1, x, y;
        W(O_INBOX + o->slot, 0); o->hidden = 1; en_hold(o, 5);
        if (ram7()[N7_STATE] != NS_BEAM) { harmless(o); o->fate = 2; return; }
        MM6_EACH_PLAYER {
            int hx, hy; en_player_pos(&hx, &hy);
            for (int n = 0; pl_alive() && n < NED_BEAMS && ned_piece7(o->stage, n, &x, &y); ++n)
                if (abs(hx - NED_PAGE * 256 - x) < 7 + 8 && abs(hy - y) < 7 + HEAD && (at < 0 || (R(0xF3) & 1))) { at = n; break; }
        }
        if (at < 0 || !ned_piece7(o->stage, at, &x, &y)) { harmless(o); break; }
        o->x = (NED_PAGE * 256 + x) * 256; o->y = y * 256; shot_box(o, 2, 14, 14);
        break;
    }
    default: o->fate = 2; o->hidden = 1;
    }
}
/* what is red of it: before the objects, so that nothing of it is missing where there are many sprites */
static void ned_red7(int k, int s)
{
    const uint8_t *m = ram7();
    const int st = m[N7_STATE], x = m[N7_X], y = ned_y7() + 16;
    (void)k;
    if (!ned_here7() || st < NS_DOWN || st >= NS_GONE || R(0x58)) return;
    for (int i = 0; i < 3; ++i) w3_pic7(s, T_W3_NED7, i, x + 72, y + 48 * i + 24);
    if (st != NS_DYING) w3_pic7(s, T_W3_NED7, 3, x - 2 + 24, y + 122 + 24);
}
static void ned_beam7(int k, int s)                      /* ... and the beam after them, from its other end each other frame */
{
    if (!ned_here7() || ram7()[N7_STATE] != NS_BEAM || R(0x58)) return;
    for (int i = 0, x, y; i < NED_BEAMS; ++i) {
        const int n = R(0xF3) & 1 ? i : NED_BEAMS - 1 - i;
        if (ned_piece7(k, n, &x, &y)) w3_pic7(s, T_W3_NEDM7, 5 + (R(0xF3) >> 1 & 3), x, y);
    }
}

/* ---- the page ---- */
static struct { int key[12]; int n; uint8_t cell[15][16][4], pal[15][16], tile[256][16]; uint64_t lent[4]; } s_ned7;   /* (made out of the key alone) */
static const uint8_t k_ned_col7[3] = {0x0B, 0x1B, 0x30};
static int ned_row7(int s)                               /* the colour row the page does not use */
{
    int row = 3;
    while (row && mm6x9_row_own(s, NED_PAGE, row)) --row;
    return row;
}
static void ned_colours7(int s)
{
    static const uint8_t white[3] = {0x30, 0x30, 0x30}, k_ned_red7[2][3] = {{0x05, 0x26, 0x27}, {0x1C, 0x2B, 0x30}};
    const int hit = ram7()[N7_HIT], end = ram7()[N7_STATE] == NS_GONE && ned_t7() < 16;
    if (!ned_here7() || R(0x58)) return;
    mm6x9_lend_rows(NED_PAGE, 1u << ned_row7(s));
    put_colours(0x0361 + 4 * ned_row7(s), hit > 55 ? white : k_ned_col7);   /* (ned2.pc: 5 frames) */
    put_colours(0x0379, k_ned_red7[0]); put_colours(0x037D, k_ned_red7[1]);   /* (its sprites': the kinds that only wait in this room's list have others) */
    if (end) { for (int i = 0; i < 16; ++i) W(0x0360 + i, 0x30); W(0x0370, 0x30); W(0x46, 1); }   /* ($4CC878: 16 frames white) */
    else if (R(0x0370) == 0x30) W(0x0370, 0x0F);
}
/* its colour at x, y of its picture (y to 170: the jet), 255 nothing. eyes: 0 at rest, 1 looking up, 2 and 3 hit; hl, hr: the hatches' pictures; jet 1-4 */
typedef struct { int hl, hr, eyes, jet; } NedLook7;
static int ned_px7(const NedLook7 *l, int x, int y)
{
    static int w[4], h[4];
    static const uint8_t *body, *eyes, *hatch, *jet;
    int v = 255;
    if (!body) { body = mm6_rm7_sheet("ned2", &w[0], &h[0]); eyes = mm6_rm7_sheet("ned2_eyes", &w[1], &h[1]); hatch = mm6_rm7_sheet("ned2_hatch", &w[2], &h[2]); jet = mm6_rm7_sheet("ned2_jet", &w[3], &h[3]); }
    if (!body || !eyes || !hatch || !jet || w[0] < NED_W || h[0] < NED_H || w[1] < 48 || h[1] < 48 || w[2] < 192 || h[2] < 96 || w[3] < 192 || h[3] < 48) return 255;
    if (l->hl && x >= 0 && x < 48 && y >= 0 && y < 48) v = hatch[y * w[2] + l->hl * 48 + x];
    if (v == 255 && l->hr && x >= 96 && x < 144 && y >= 0 && y < 48) v = hatch[(48 + y) * w[2] + l->hr * 48 + x - 96];
    if (v == 255 && l->eyes && x >= 48 && x < 96 && y >= 32 && y < 48) v = eyes[((l->eyes - 1) * 16 + y - 32) * w[1] + x - 48];
    if (v == 255 && l->jet && x >= -2 && x < 46 && y >= 122 && y < 170) v = jet[(y - 122) * w[3] + (l->jet - 1) * 48 + x + 2];
    if (v == 255 && x >= 0 && x < NED_W && y >= 0 && y < NED_H) v = body[y * w[0] + x];
    return v;
}
static int ned_value7(int v, const uint8_t c[3])         /* ... as one of three colours; what is red there is a sprite over black */
{
    static struct { uint8_t c[3], v[64]; int on; } like[4];  /* (its own three, and the road's) */
    int i = 0;
    while (i < 3 && like[i].on && memcmp(like[i].c, c, 3)) ++i;
    if (!like[i].on || memcmp(like[i].c, c, 3)) {
        memcpy(like[i].c, c, 3); like[i].on = 1;
        for (int q = 0; q < 64; ++q)
            like[i].v[q] = (uint8_t)((q & 15) >= 13 || q == 0x05 || q == 0x26 || q == 0x27 ? 0 : near_body((uint8_t)(q == 0x20 || q == 0x37 ? 0x30 : q == 0x2B ? 0x1B : q == 0x1C ? 0x0B : q), c));
    }
    return like[i].v[v & 0x3F];
}
static int ned_hatch7(int c) { return c == 0 || c >= 55 || c < 23 ? 0 : c >= 50 ? 1 : c >= 35 ? 2 : c >= 30 ? 3 : c >= 25 ? 2 : 1; }   /* $4BC48A */
static void ned_make7(int k, int s, const NedLook7 *l, int show, int nx, int ny, int road)
{
    static uint8_t t[16][15][4][16], has[16][15]; static uint8_t pals[16][15];   /* the page's own cells as they are in the map */
    uint16_t hash[512]; uint8_t rowpal[15];
    const uint8_t *page = mm6x9_page_palette(s, NED_PAGE);
    const int row = ned_row7(s);
    memset(hash, 0, sizeof hash);
    for (int c = 0; c < 16; ++c) for (int r = 0; r < 15; ++r) {
        uint8_t tile[4], pal = 0;
        has[c][r] = mm6x9_cell(s, NED_PAGE, c, r, tile, &pal) >= 0; pals[c][r] = pal;
        for (int e = 0; e < 4; ++e) {
            const uint8_t *b = has[c][r] ? mm6x7_tile(k, NED_PAGE * 256 + c * 16 + (e & 1) * 8, tile[e]) : NULL;
            if (b) memcpy(t[c][r][e], b, 16); else memset(t[c][r][e], 0, 16);
        }
    }
    for (int r = 0; r < 15; ++r) {                       /* a line of the road has one colour row: the one most of its cells have */
        int most = 0;
        rowpal[r] = pals[1][r];
        for (int c = 1; c < 7; ++c) { int n = 0; for (int q = 1; q < 7; ++q) n += pals[q][r] == pals[c][r]; if (n > most) { most = n; rowpal[r] = pals[c][r]; } }
    }
    s_ned7.n = 0; memset(s_ned7.tile[0], 0, 16);
    for (int r = 0; r < 15; ++r) for (int c = 0; c < 16; ++c) {
        const int wall_ = c * 16 + road < NED_WALL, floor_ = r >= 13;   /* (the page's column 0 as long as it is in the picture) */
        const int any = show && !floor_ && c * 16 + 15 >= nx - 2 && c * 16 < nx + NED_W && r * 16 + 15 >= ny && r * 16 < ny + 170;
        const int pal = any ? row : wall_ ? pals[0][r] : floor_ ? rowpal[r] : row;
        const uint8_t *cols = pal == row ? k_ned_col7 : page + pal * 4 + 1;
        s_ned7.pal[r][c] = (uint8_t)pal;
        for (int e = 0; e < 4; ++e) {
            uint8_t b[16] = {0};
            int some = 0;
            if (any || wall_ || floor_) for (int i = 0; i < 64; ++i) {
                const int x = c * 16 + (e & 1) * 8 + (i & 7), y = r * 16 + (e >> 1) * 8 + (i >> 3);
                int p = show ? ned_px7(l, x - nx, y - ny) : 255, v = 0;
                if (p != 255) v = ned_value7(p, cols);
                else {
                    int X = x + road;
                    if (X >= 16) X = 16 + (X - 16) % NED_ROUND;
                    const uint8_t *g = t[X >> 4][r][(y >> 3 & 1) * 2 + (X >> 3 & 1)];
                    v = (g[y & 7] >> (7 - (X & 7)) & 1) | (g[8 + (y & 7)] >> (7 - (X & 7)) & 1) << 1;
                    if (v && pals[X >> 4][r] != pal) v = near_body(page[pals[X >> 4][r] * 4 + v], cols);
                }
                b[i >> 3] |= (uint8_t)((v & 1) << (7 - (i & 7))); b[8 + (i >> 3)] |= (uint8_t)((v >> 1) << (7 - (i & 7)));
                some |= v;
            }
            int id = 0;
            if (some) {
                uint32_t f = 2166136261u;
                for (int i = 0; i < 16; ++i) f = (f ^ b[i]) * 16777619u;
                unsigned at = (f ^ f >> 15) & 511;
                while (hash[at] && memcmp(s_ned7.tile[hash[at]], b, 16)) at = (at + 1) & 511;
                if (!hash[at] && s_ned7.n < 255) { hash[at] = (uint16_t)++s_ned7.n; memcpy(s_ned7.tile[s_ned7.n], b, 16); }
                id = hash[at];
                if (!id) {                               /* (no place: the most like it) */
                    unsigned best = ~0u;
                    for (int i = 0; i <= s_ned7.n; ++i) { const unsigned d = king_far7(s_ned7.tile[i], b); if (d < best) { best = d; id = i; } }
                }
            }
            s_ned7.cell[r][c][e] = (uint8_t)id;
        }
    }
    memset(s_ned7.lent, 0, sizeof s_ned7.lent);
    for (int i = 1; i <= s_ned7.n; ++i) s_ned7.lent[i >> 6] |= 1ull << (i & 63);
}
static int ned_over7(int s, int page, int x16, int y16, uint8_t t[4], uint8_t *pal)   /* (for a wide picture) */
{
    (void)s;
    if (page != NED_PAGE || !ned_here7() || !s_ned7.key[0] || y16 > 14) return 0;
    memcpy(t, s_ned7.cell[y16][x16], 4); *pal = s_ned7.pal[y16][x16];
    return 2;
}
/* after each upload of MM6's: what differs from what shall be there */
static void ned_draw7(int k, int s)
{
    const uint8_t *m = ram7();
    size_t len = 0, nl = 0;
    const uint8_t *chr = cyc_chr_ram(&len), *nt = cyc_ppu_ciram(&nl);
    if (!chr || len < 0x1000 || !nt || nl < 0x800) return;
    if (!ned_here7() || R(0x58)) { if (mm6x7_lent()) mm6x7_lend(k, NULL); return; }
    const NedLook7 l = {ned_hatch7(m[N7_SHL]), ned_hatch7(m[N7_SHR]), m[N7_SEYES], m[N7_SJET]};
    const int key[12] = {1, k, m[N7_SHOW], m[N7_SHOW] ? m[N7_SX] : 0, m[N7_SHOW] ? (int16_t)(m[N7_SYL] | m[N7_SYH] << 8) : 0, m[N7_SROAD], l.hl, l.hr, l.eyes, l.jet, ned_row7(s), 0};
    if (memcmp(key, s_ned7.key, sizeof key)) {
        ned_make7(k, s, &l, key[2], key[3], key[4] + 16, key[5]);
        memcpy(s_ned7.key, key, sizeof key);
        if (getenv("MM6_ENEMY_TRACE")) fprintf(stderr, "[ned7] at %d, %d: %d tiles\n", key[3], key[4], s_ned7.n);
    }
    mm6x7_lend(k, s_ned7.lent);
    for (int i = 0; i <= s_ned7.n; ++i)
        if (memcmp(chr + i * 16, s_ned7.tile[i], 16)) for (int b = 0; b < 16; ++b) if (chr[i * 16 + b] != s_ned7.tile[i][b]) cyc_mod_chr_poke((uint16_t)(i * 16 + b), s_ned7.tile[i][b]);
    const unsigned base = (unsigned)(R(0xFA) & 1) * 0x400u;
    for (int r = 0; r < 15; ++r) for (int c = 0; c < 16; ++c) {
        const uint8_t *t = s_ned7.cell[r][c];
        const unsigned at = base + (unsigned)(r * 64 + c * 2), a = base + 0x3C0 + (unsigned)(r >> 1) * 8 + (unsigned)(c >> 1), sh = (unsigned)((r & 1) * 4 + (c & 1) * 2);
        for (unsigned h = 0; h < 2; ++h) {
            if (nt[at + h] != t[h]) cyc_mod_ciram_upload(at + h, t + h, 1);
            if (nt[at + 32 + h] != t[h + 2]) cyc_mod_ciram_upload(at + 32 + h, t + h + 2, 1);
        }
        const uint8_t v = (uint8_t)((nt[a] & ~(3u << sh)) | (unsigned)s_ned7.pal[r][c] << sh);
        if (v != nt[a]) cyc_mod_ciram_upload(a, &v, 1);
    }
}

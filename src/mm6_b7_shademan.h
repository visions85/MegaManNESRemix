/* [MM7] Shade Man (TShadeMan $4A8D70; mm6_b7_shade.h takes this in). 28 bars, 4 by touch. He is in slot 8 (phase = move, timer = its time), what he throws is
 * T_SH_NOTE7. A hit: 60 frames nothing else hits him, 3 each himself, a white burst, nothing.
 *   rise ($4A9378) flying, 1 px a frame, to 16 px under the ceiling
 *   hover ($4A93AE) from side to side, 1 px a frame, 0.5 within 8 px of a wall; after 150 frames, 1 in 30 a frame, he dives; after the first dive he goes on (3 in 10)
 *     or dives again, after the second he always goes on
 *   dive ($4A95BC) down at Mega Man and up again: 6.4 px a frame, 0.2 less each frame, the x distance in 32 frames, half as fast on the way up. On the way down his
 *     touch does no damage: he takes Mega Man up
 *   carry ($4A976C) 1 px a frame up and 30 frames there; every 30 frames a bar goes from Mega Man to him. Held 150 frames, 5 less for every button
 *   down ($4A98AC) to the wall ahead, down it to the floor
 *   beam ($4A9A1A) two, that turn Mega Man to stone: he stands 180 frames (a hit does not end it)
 *   noise ($4A9A9D) a small wave to the wall and back (2), which he takes up again and gives back as a big one (4), once from the floor, once from the air; until
 *     then nothing hurts him
 * Mega Man's own Noise Crush does nothing to him: while he rises, or in the last three moves, he gives it back as a big wave ($4AA008). Wild Coil 3, charged 6. */
enum { SHM_INIT, SHM_RISE, SHM_HOVER, SHM_CARRY, SHM_DOWN, SHM_BEAM, SHM_NOISE, SHM_BACK, SHM_DIVE };
enum { SHN_BEAM = 1, SHN_TAIL1, SHN_TAIL2, SHN_NOISE1, SHN_NOISE2 };
static int sh_cell_boss7(int c) { return c < 20 ? c : c < 28 ? c - 3 : c - 5; }   /* (its sheet's cells 20-22, 28 and 29 are empty) */
static void sh_go7(Obj *o, int move) { o->phase = move; o->timer = 0; o->aux = 0; o->vx = o->vy = 0; if (en_trace()) fprintf(stderr, "[shade7] move %d\n", move); }
static void sh_rise7(Obj *o) { sh_go7(o, SHM_RISE); SH(SH_DIVES) = 0; }
static void sh_hover7(Obj *o, int wait) { sh_go7(o, SHM_HOVER); o->aux = wait; SH(SH_WAY) = !o->right; }
static void sh_face7(Obj *o) { const int d = sh_foe_x7() - px(o->x); if (d > 2) o->right = 1; else if (d < 0) o->right = 0; }
/* sideways as he flies; 1: he is at that side's wall */
static int sh_side7(Obj *o, int left)
{
    const int near = solid7(o, left ? -32 : 31, -32);
    o->x += (near ? 128 : 256) * (left ? -1 : 1);
    return near && solid7(o, left ? -24 : 23, -32);
}
static int sh_ceiling7(Obj *o)
{
    if (!solid7(o, 0, -48)) return 0;
    o->y = (((px(o->y) - 48) & ~15) + 32 + 32) * 256;
    return 1;
}
static void sh_note7(Obj *o, int what, int dy)
{
    const int w = sh_dir7(o), x = px(o->x) + (what < SHN_NOISE1 ? 18 : 28) * w, s = child_as(o, T_SH_NOTE7, x, px(o->y) + dy, o->right, what);
    if (s >= 0) W(O_AUX + s, px(o->y) + dy);
    if (what != SHN_BEAM) return;
    for (int i = 1; i < 3; ++i) { const int q = child_as(o, T_SH_NOTE7, x, px(o->y) + dy, o->right, SHN_BEAM + i); if (q >= 0) W(O_AUX + q, px(o->y) + dy); }
}
/* his small wave: 1 it is back at him, or gone */
static int sh_noise_back7(const Obj *o)
{
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) {
        if (en_slot_kind(i) != T_SH_NOTE7 || R(O_PHASE + i) != SHN_NOISE1) continue;
        if (abs(px(en_get_x(i)) - px(o->x)) > 16) return 0;
        W(O_TYPE + i, 0); W(O_CLASS + i, 0);
        return 1;
    }
    return 1;
}
static int sh_wings7(void)
{
    static const uint8_t c[4] = {8, 9, 10, 9};
    const int t = R(0xF3) & 31;
    if (t == 17) SFX7(habataki, 0x2A);
    return c[t >> 3];
}
static void ai_sh_boss7(Obj *o)
{
    sh_held7();
    const int t = o->timer, hit = R(O_INBOX + o->slot), armour = SH(SH_BACK);
    int cell = 0, next = t + 1;
    if (o->phase == SHM_INIT) { settle(o); SH(SH_DIVES) = SH(SH_SEAT) = SH(SH_BACK) = SH(SH_TURN) = 0; }
    box(o, armour ? 6 : o->phase == SHM_DIVE && o->aux >= 32 ? 0xA : 1, o->phase == SHM_DIVE && o->aux >= 32 ? 0 : 4, 24, 32);
    if (hit7(hit, 7) && !armour) {                       /* Noise Crush */
        W(O_INBOX + o->slot, 0);
        if (o->phase == SHM_RISE || (o->phase >= SHM_DOWN && o->phase <= SHM_NOISE)) {
            const int c = SH(SH_CELL), low = c == 16 || c == 19 || c == 30 || c == 31;
            sh_go7(o, SHM_BACK); o->aux = !low;
            return;
        }
    }
    if (en_boss_hits(o) == 2) { SH(SH_SEAT) = 0; return; }
    switch (o->phase) {
    case SHM_INIT: en_face_player(o); if (t >= 15) { sh_rise7(o); return; } break;
    case SHM_RISE: cell = sh_wings7(); o->y -= 256; if (sh_ceiling7(o)) { sh_hover7(o, 0); return; } break;
    case SHM_HOVER:
        cell = sh_wings7(); sh_face7(o);
        if (o->aux) {                                    /* after a dive */
            if (--o->aux) return en_hold(o, sh_cell_boss7(cell));
            SH(SH_WAY) = px(o->x) >= sh_foe_x7();
            if ((SH(SH_DIVES) && rnd(o) % 10 < 3) || SH(SH_DIVES) >= 2) { sh_go7(o, SHM_DOWN); return; }
            next = 0;
            break;
        }
        if (sh_side7(o, SH(SH_WAY))) SH(SH_WAY) ^= 1;
        if (t < 150) break;
        next = 150;
        if (rnd(o) % 30 == 0) {
            const int d = sh_foe_x7() - px(o->x);
            ++SH(SH_DIVES); sh_go7(o, SHM_DIVE); o->vx = d * 8; o->aux = 64;
            return;
        }
        break;
    case SHM_DIVE:                                       /* (aux: 32 + the speed in fifths of a px) */
        cell = t < 8 ? 11 : o->aux > 32 ? 12 : 23;
        if (t == 7) SFX7(pounce, 0x2A);
        if (t < 8) break;
        o->x += o->aux > 32 ? o->vx : o->vx / 2;
        if (solid7(o, 23, -32)) o->x = (((px(o->x) + 23) & ~15) - 23) * 256; else if (solid7(o, -24, -32)) o->x = (((px(o->x) - 24) & ~15) + 16 + 24) * 256;
        o->y += (o->aux - 32) * 256 / 5;
        if (o->aux > 32) {
            if (solid7(o, 0, 15)) sh_land7(o, 15);
            MM6_EACH_PLAYER if (!SH(SH_SEAT) && pl_alive() && R(O_TYPE) != 3 && !R(0xA2) && touches_player(o, 24, 30)) { SH(SH_SEAT) = (uint8_t)(mm6_coop_seat() + 1); SH(SH_HELD) = 150; SH(SH_SUCK) = 0; }
            if (SH(SH_SEAT)) { sh_go7(o, SHM_CARRY); SH(SH_DIVES) = 0; return; }
        }
        if (o->aux) --o->aux;
        if (o->aux == 32) o->right ^= 1;
        if (o->aux < 32 && sh_ceiling7(o)) { sh_hover7(o, 30); return; }
        next = 8;
        break;
    case SHM_CARRY: {                                    /* (aux: the frames at the ceiling; sh_boss_each7 does the rest) */
        static const uint8_t c[4] = {13, 14, 15, 14};
        cell = SH(SH_SEAT) ? c[t >> 3 & 3] : sh_wings7();
        o->y -= 256;
        if (SH(SH_SEAT) && SH(SH_SUCK) == 1 && o->hp < 27) ++o->hp;   /* (O_HP: 27 is all 28 bars) */
        if (sh_ceiling7(o) && ++o->aux >= 30) { SH(SH_SEAT) = 0; sh_rise7(o); return; }
        next = (t + 1) & 31;
        break;
    }
    case SHM_DOWN:                                       /* (aux: 1 at the wall) */
        cell = sh_wings7();
        if (t < 30) { sh_face7(o); break; }
        next = 30;
        if (!o->aux) { sh_face7(o); if (sh_side7(o, SH(SH_WAY))) { o->aux = 1; o->right = SH(SH_WAY); } break; }
        o->y += 256;
        if (solid7(o, 0, 15)) { sh_land7(o, 15); SFX7(etyakuti, 0x26); sh_go7(o, SHM_BEAM); return; }
        break;
    case SHM_BEAM: {                                     /* (the second round is 15 frames shorter) */
        const int r = t < 94 ? t : t - 79;
        cell = r < 30 ? 0 : 30 + ((r - 30) >> 2 & 1);
        if (r == 63) { sh_note7(o, SHN_BEAM, -4); SFX7(dwrap, 0x2A); }
        if (t >= 174) { sh_go7(o, SHM_NOISE); return; }
        break;
    }
    case SHM_NOISE: {                                    /* (aux: the part) */
        static const uint8_t a[][2] = {{0, 30}, {19, 15}, {0, 50}, {9, 5}, {27, 15}, {9, 5}}, big[][2] = {{0, 30}, {9, 5}}, end[][2] = {{27, 15}, {9, 5}, {0, 60}};
        switch (o->aux) {
        case 0:
            cell = SEQ7(a, t);
            if (t == 37 || t == 107) { sh_note7(o, SHN_NOISE1, t == 37 ? 0 : -10); SFX7(cn1, 0x2A); }
            if (t >= 95 && t < 100) o->y -= 128;
            if (t >= 115 && t < 120) o->y += 128;
            if (cell < 0) { cell = 0; next = 120; if (sh_noise_back7(o)) { SH(SH_BACK) = 1; ++o->aux; next = 0; } }
            break;
        case 1:
            cell = t < 24 ? 17 + t / 3 % 2 : 19;
            if (t == 31) { sh_note7(o, SHN_NOISE2, 0); SFX7(cn2, 0x2A); SH(SH_BACK) = 0; }
            if (t >= 38) { ++o->aux; next = 0; }
            break;
        case 2:
            cell = SEQ7(big, t); if (t >= 30 && t < 35) o->y -= 128;
            if (cell < 0) { cell = 24; next = 35; if (sh_noise_back7(o)) { SH(SH_BACK) = 1; ++o->aux; next = 0; } }
            break;
        case 3:
            cell = 25 + t / 4 % 2;
            if (t >= 31) { ++o->aux; next = 0; }
            break;
        default:
            cell = SEQ7(end, t); if (cell < 0) cell = 0;
            if (t == 7) { sh_note7(o, SHN_NOISE2, -10); SFX7(cn2, 0x2A); SH(SH_BACK) = 0; }
            if (t >= 15 && t < 20) o->y += 128;
            if (t >= 79) { settle(o); sh_rise7(o); return; }
        }
        break;
    }
    case SHM_BACK:                                       /* (aux: 1 in the air) */
        cell = o->aux ? t < 32 ? 25 + t / 4 % 2 : 27 : t < 24 ? 17 + t / 3 % 2 : 19;
        if (t == (o->aux ? 39 : 31)) { sh_note7(o, SHN_NOISE2, o->aux ? -10 : 0); SFX7(cn2, 0x2A); }
        if (t >= (o->aux ? 46 : 38)) { sh_rise7(o); return; }
        break;
    default: sh_rise7(o); return;
    }
    o->timer = next;
    SH(SH_CELL) = (uint8_t)cell;
    en_hold(o, sh_cell_boss7(cell));
    const int hurt = R(0x0640);
    o->flash = 0; o->hidden = 0;
    if (hurt) { const int f = (60 - hurt) / 3 % 3; if (f == 1) en_hold(o, 27); else if (f == 2) o->hidden = 1; }
}
/* the beam (TShadeBeam $4AA264: a big one and two that follow it), the waves (TShadeNoise1 $4AA58C, TShadeNoise2 $4AA6EC). aux: the beam's line */
static void ai_sh_note7(Obj *o)
{
    if (!master_alive(T_SH_BOSS7)) { o->fate = 2; o->hidden = 1; return; }
    const int w = sh_dir7(o), t = o->timer;
    o->hidden = 0;
    if (o->phase <= SHN_TAIL2) {                         /* 1.5 px a frame on a wave of 64 frames, 12 px up and down */
        const int n = o->phase - SHN_BEAM, far = t * 3 / 2, a = 90 + t % 64 * 45 / 8 - (n * 45 + 1) / 2;
        if (!t) o->vx = o->x / 256;
        harmless(o);
        o->x = (o->vx + w * (far - 6 * n)) * 256; o->y = o->aux * 256 + 12 * mm6_cos7(a);
        o->hidden = far < 8 * n; en_hold(o, 4 * n + t / 5 % 4);
        if (!n) MM6_EACH_PLAYER if (pl_alive() && R(O_TYPE) != 3 && !R(0xA2) && touches_player(o, 12, 12)) SH(SH_TURN) |= 1 << mm6_coop_seat();   /* (sh_boss_each7: only there are a player's own bytes his) */
        o->timer = t + 1;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    const int big = o->phase == SHN_NOISE2;
    shot_box(o, big ? 4 : 2, big ? 30 : 24, big ? 22 : 16);
    en_hold(o, (big ? 15 : 12) + t / 5 % 3);
    o->x += 512 * w;
    if (!big && !o->aux && (solid7(o, -12, 0) || solid7(o, 11, 0))) { o->right ^= 1; o->aux = 1; }
    o->timer = (t + 1) % 15;
    if (en_offscreen(o)) o->fate = 2;
}
/* a player's frame in his room, after MM6 has moved him: he is stone, or Shade Man has him */
static void sh_grey7(int on)
{
    static const uint8_t g[3] = {0x0F, 0x10, 0x00};
    const int is = R(0x0371) == g[0] && R(0x0372) == g[1] && R(0x0373) == g[2];
    if (is == on) return;
    for (int i = 0; i < 3; ++i) { if (on) SH(SH_HUE + i) = R(0x0371 + i); W(0x0371 + i, on ? g[i] : SH(SH_HUE + i)); }
    W(0x46, 1);
}
static void sh_boss_each7(void)
{
    const int in = pl_alive() && master_alive(T_SH_BOSS7);
    const int me = 1 << mm6_coop_seat();
    if (SH(SH_TURN) & me) { SH(SH_TURN) &= ~me; if (!SH(SH_STONE)) SH(SH_STONE) = 181; }
    if (SH(SH_STONE)) {
        if (!in) SH(SH_STONE) = 1;
        --SH(SH_STONE); sh_grey7(SH(SH_STONE) != 0); sh_hold7(!SH(SH_STONE));
    }
    if (SH(SH_SEAT) != mm6_coop_seat() + 1) { SH(SH_KEYS) = 0xFF; return; }
    if (!in || R(O_PHASE + 8) != SHM_CARRY) { SH(SH_SEAT) = 0; return; }
    int n = SH(SH_HELD) - 1;
    for (int b = (mm6_coop_ready() ? mm6_coop_pressed() : SH(SH_PAD) & ~SH(SH_KEYS)) & 0xCF; b; b &= b - 1) n -= 5;
    SH(SH_KEYS) = SH(SH_PAD);
    if (!SH(SH_SUCK)) { const int hp = R(O_HP); W(O_HP, hp > 0 ? hp - 1 : 0x80); SFX7(damage, 0x2B); }
    SH(SH_SUCK) = (SH(SH_SUCK) + 1) % 30;
    sh_hold7(n <= 0);
    const int right = (R(O_FLAGS + 8) & 0x40) != 0, x = R(O_XPAGE + 8) * 256 + R(O_X + 8) + (right ? 8 : -8);
    W(O_XPAGE, x >> 8); W(O_X, x); W(O_Y, R(O_Y + 8) + 5); W(O_YSUB, 0); W(O_VX, 0); W(O_VXSUB, 0);
    if (n <= 0 || R(O_HP) & 0x80) { SH(SH_SEAT) = 0; n = 0; W(0xA2, 30); }
    SH(SH_HELD) = (uint8_t)n;
}
/* His entrance ($4A9158), before MM6's falling: after 30 frames he flies down from over the picture, 1 px a frame. 1: not there yet, his picture in *pic (-1 none).
 * SH_FLY: the frames; 255 he is down */
static int sh_intro7(int k, int *pic)
{
    if (SH(SH_FLY) == 255) return 0;
    static const uint8_t hue[2][3] = {{0x0F, 0x30, 0x13}, {0x0F, 0x16, 0x37}};
    put_colours(0x0379, hue[0]); put_colours(0x037D, hue[1]);   /* (MM6 gives the boss's only when he has landed) */
    const int t = ++SH(SH_FLY), y = t <= 30 ? 0 : t - 30;
    Obj o; memset(&o, 0, sizeof o);
    o.stage = k; o.slot = 8; o.x = (R(O_XPAGE + 8) * 256 + 216) * 256; o.y = y * 256;
    W(O_X + 8, 216); W(O_Y + 8, y); W(O_FLAGS + 8, R(O_FLAGS + 8) & ~0x40);
    *pic = y < 24 ? -1 : sh_wings7();
    if ((y < 64 || !solid7(&o, 0, 17)) && t < 254) return 1;
    SH(SH_FLY) = 255; SFX7(etyakuti, 0x26);
    return 0;
}

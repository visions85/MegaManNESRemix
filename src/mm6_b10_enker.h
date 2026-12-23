/* [MM10] Enker, the boss of special stage 1 (st0e); included several times by mm6_enemies9x.c and mm6_masters9x.h (mm6_b10_all.h). */
#ifdef B10_ENUM
       T_ENKER10,
#endif
#ifdef B10_MASTERS                                       /* k_master: his pictures' colours (stage MM6X_X9_MM10 + 13); no MM6 intro: he does his own */
    /* (set $63: 1 black, 2 gold, 3 blue, 6 white, 7 skin. Picture 8 is picture 6, the lance up, with a colour of its own for each part: enker_colours10
     * makes the five looks of the flash, pictures 7-11, from it) */
    {MM6X_X9_MM10 + 13, T_ENKER10, 72, 0, {1, 2, 6}, {1, 3, 6}, {0, BK, 0x22, 0x32, 0, 0x11, WH, 0x13, 0x32, 0x21, 0x22, 0x32, 0x22, 0x21, 0x32, 0},
     {0, 2, 3, 3}, {0}, 0xE80, 0, {{0, 0}}},
#endif
#ifdef B10_ROWS                                          /* k_type: he is id M10(0x3FFFFF08u), what he needs besides M10(0x3FFFFFA1u) up */
    {M10(0x3FFFFF08u), T_ENKER10, 15, 23, 0x63, "Enker", 28, 5, -12, {0, 0, 2 | OWN, 3 | OWN}, 0x7000, 0, -1, 0},   /* (free: his waves) */
#endif
#ifdef B10_GUARD                                         /* {MM6X_X9_MM10 + 13, page, T_X}: made with its room */
    {MM6X_X9_MM10 + 13, 30, T_ENKER10},
#endif
#ifdef B10_MATES                                         /* {MM6X_X9_MM10 + 13, T_X}: kinds of their own (another set) loaded with his room */
#endif
#ifdef B10_CASES
    case T_ENKER10: return ai_enker10;
#endif
#ifdef B10_CODE
#include "mm6_spec10.h"
#include "mm6_bass.h"
/* ---- Enker (class 1 index $0C: record $80307750, init $800FB88C, run $800FBA08; set $63) ---------------------------------
 * 28 hits, 5 by touch. Only plain buster shots hurt him, 1 each (class 15: row $802EB370; his boxes' mask $FFFD3FFD): all else bounces off.
 * Intro (state 0, $800FBB08): from the screen's top at x 208, gravity $40, onto the floor; 15 frames; the lance up 80, flashing from the 20th; the bar.
 * A round: 5 frames facing the room's middle (state 1, $800FBDE8), then one of five, never the one before:
 *   0 a hop (48 px high) to the middle, one on to the far side, then he holds the lance up; 1 one leap (56 px) to the far side, then the lance;
 *   2 a dash ($300) to the far side, shots bouncing off, then the lance; 3 a hop to the middle and the dash from there;
 *   4 a hop to the middle, the lance towards Mega Man there, then the dash or the second hop (1 : 1) at him or from him, and the lance once more.
 * The lance (state 5, $800FC730): 15 frames, then up for 96, 64 or 32 frames (3, 5 and 8 of 16), four shots end it. Plain shots that fly at him go
 *   to its tip at $400 from wherever they are; each that hits him counts (and still does its 1 outside his 20 frames).
 * The wave (state 6, $800FCAC0): 8 frames, then one, always: small, middle from 2 shots on, large from 4; $380 / $400 / $580, damage 2 / 4 / 8, a box of
 *   8 x 8 whatever its size, through walls and shots (class 3 index $18, $80307980). 30 frames' rest (48 on Easy and Hard).
 * m: EM_*. phase = move << 4 | step (slot 8), ENK_LANCE the lance's box, ENK_WAVE + size. */
enum { ENK_INTRO, ENK_PICK, ENK_HOP, ENK_LEAP, ENK_DASH, ENK_HOLD, ENK_SHOOT, ENK_END, ENK_WAVE = 0x80, ENK_LANCE = 0x90 };
enum { EM_DIR = MS_A, EM_LAST, EM_TURN, EM_GOT, EM_TIME, EM_FLASH, EM_LIVE, EM_PULLED };   /* (dir: 1 right, 0 left; got: MM10's +$DD, shots and size; pulled: a bit per shot slot) */
enum { ENK_MAGIC = 0xE5 };
static int enker_type10(void) { int t = 0; while (k_type[t].type != T_ENKER10) ++t; return t; }
/* the look of the flash: 0-4 pictures 7-11, -1 none. Row 2 black / gold / white, row 3 its blue (its black is the bar's too) */
static void enker_colours10(int look)
{
    static const uint8_t k[5][3] = {{1, 7, 8}, {9, 10, 11}, {9, 12, 11}, {13, 6, 14}, {6, 7, 9}};
    const int t = enker_type10();
    const uint16_t a2 = (uint16_t)(0x0371 + 4 * row_of(MM6X_X9_MM10 + 13, t, 2)), a3 = (uint16_t)(0x0371 + 4 * row_of(MM6X_X9_MM10 + 13, t, 3));
    uint8_t c2[3], c3[3];
    uint32_t len;
    if (!set_colours(t, 2, c2) || !set_colours(t, 3, c3)) return;
    if (look >= 0) {
        const uint8_t *f = mm6_en9x_part(1, 0x63u | MM6_EN9X_SET10, &len);
        const uint32_t at = f && len >= 20 ? 20 + be16(f + 4) * 8u : 0;
        if (!at || at + 32 > len) return;
        c2[0] = mm6_select_mm9_color(be16(f + at + 2 * k[look][0]));
        c2[1] = mm6_select_mm9_color(be16(f + at + 2 * k[look][1]));
        c3[1] = mm6_select_mm9_color(be16(f + at + 2 * k[look][2]));
    }
    put_colours(a2, c2); put_colours(a3, c3);
}
static int enker_plain10(uint8_t v) { return v >> 4 == 1 && (v & 15) < 3; }   /* a plain buster shot (MM10's weapon ids 1 and 14) */
/* what gets through to the three: a plain shot $11, the DLC weapon each is weak to $13 (3 damage; $802EB370, $802EB3C8, $802EB420: Enker
 * the Ballade Cracker, Punk the Mirror Buster, Ballade the Screw Crusher), the Mirror Buster 1 on Enker too; else 0. The lance takes them all */
static uint8_t spec_takes10(const Obj *o, uint8_t v)
{
    if (enker_plain10(v)) return 0x11;
    if (v >> 4 != 0xE) return 0;
    const int k = mm6_weapons_selected() - MM6_WEAPONS_DLC10_FIRST;   /* 0 mirror, 1 crusher, 2 cracker */
    if (o->kd->type == T_ENKER10) return k == 2 ? 0x13 : k == 0 ? 0x11 : 0;
    return k == (o->kd->type == T_PUNK10 ? 0 : 1) ? 0x13 : 0;
}
static int enker_other10(const Obj *o, int reach)         /* a shot of another kind near him: it must bounce */
{
    for (int s = 1; s <= 7; ++s) {
        const uint8_t c = R(O_CLASS + s);
        if (R(O_TYPE + s) && c >> 4 && c >> 4 != 5 && !spec_takes10(o, c) && abs(px(en_get_x(s)) - px(o->x)) < reach && abs(R(O_Y + s) - px(o->y)) < reach) return 1;
    }
    return 0;
}
/* Punk and Ballade as he: MM10 lets only the plain buster and one DLC weapon each hurt them (masks $FFFF7FFD, $FFFEFFFD). Their box's class */
static int spec_class10(const Obj *o)
{
    W(O_INBOX + 8, R(O_CLASS + 8) >> 4 == 6 ? 0 : spec_takes10(o, R(O_INBOX + 8)));   /* (6: it bounced off him, the weapons tell him all the same) */
    return enker_other10(o, 48) ? 6 : 1;
}
static void enker_wave10(Obj *o)
{
    static const int16_t speed[3] = {0x380, 0x400, 0x580};
    static const uint8_t hurt[3] = {2, 4, 8};
    const int size = o->phase & 3;
    if (!master_alive(T_ENKER10) || R(O_PHASE + 8) >= ENK_END << 4) { harmless(o); o->fate = 5; return; }
    shot_box(o, hurt[size], 8, 8);
    o->hidden = 0;
    en_hold(o, 12 + size);
    o->x += o->right ? speed[size] : -speed[size];
    if (outside(o, 16)) o->fate = 2;
}
static void enker_lance10(Obj *o)                        /* the lance's own box: up it takes shots, ahead they bounce */
{
    const int ph = R(O_PHASE + 8), dir = R(O_FLAGS + 8) & 0x40 ? 1 : -1, x = px(en_get_x(8)), y = px(en_get_y(8)) + 12;
    o->hidden = 1; en_hold(o, 12);
    if (!master_alive(T_ENKER10) || ph >= ENK_END << 4) { harmless(o); o->fate = 2; return; }
    if (ph == (ENK_HOLD << 4 | 2)) {
        const uint8_t v = R(O_INBOX + o->slot);
        W(O_INBOX + o->slot, 0);
        if (R(O_CLASS + o->slot) >> 4 != 6 && spec_takes10(o, v) && !R(O_INBOX + 8)) W(O_INBOX + 8, v);
        o->x = (x + dir * 7) * 256; o->y = (y - 40) * 256;
        box(o, enker_other10(o, 40) ? 6 : 1, 5, 8, 28);
    } else if (ph == (ENK_SHOOT << 4 | 1)) {
        W(O_INBOX + o->slot, 0);
        o->x = (x + dir * 36) * 256; o->y = (y - 11) * 256;
        box(o, 6, 5, 33, 8);
    } else { harmless(o); o->x = en_get_x(8); o->y = en_get_y(8); }
}
static void enker_face10(Obj *o, int player)              /* the player, or the room's middle */
{
    if (player) o->right = px(o->x) <= player_x();
    else o->right = o->x <= (page_x(o) + 128) * 256;
}
static void enker_jump10(Obj *o, int to, int high)        /* `high` px up, down again at the room's x `to` */
{
    const int v = (int)isqrt((uint32_t)high << 15);
    o->vy = -v;
    o->vx = abs((page_x(o) + to) * 256 - o->x) * 256 / (8 * v) * (sram()[EM_DIR] ? 1 : -1);
    MTRACE("jump from %d to %d: %d %d\n", px(o->x) & 255, to, o->vx, o->vy);
}
static int enker_move10(Obj *o)                           /* $800FB6E8 after a step: 1 on the floor, 4 at a wall */
{
    int hit = 0;
    const int y = feet(o) - 8;
    if (o->vx > 0 && con_solid(o, px(o->x) + 12, y)) { o->x = ((px(o->x) + 12) & ~15) * 256 - 12 * 256; hit = 4; }
    else if (o->vx < 0 && con_solid(o, px(o->x) - 12, y)) { o->x = (((px(o->x) - 12) | 15) + 1 + 12) * 256; hit = 4; }
    if (o->vy > 0 && floor_at(o, px(o->x))) hit |= 1;
    return hit;
}
static int enker_air10(Obj *o) { o->y += o->vy; o->x += o->vx; if (o->vy < 0x700) o->vy += 0x40; return enker_move10(o) & 1; }
/* plain shots flying at him turn to the lance's tip, 8 px ahead and 34 up, at $400 ($800FD060, $8007A204) */
static void enker_pull10(Obj *o)
{
    uint8_t *m = sram();
    const int tx = px(o->x) + (o->right ? 8 : -8), ty = feet(o) - 34;
    for (int s = 1; s <= 7; ++s) {
        const int bit = 1 << s;
        if (!R(O_TYPE + s) || !enker_plain10(R(O_CLASS + s))) { m[EM_PULLED] &= (uint8_t)~bit; continue; }
        if (mm6_bass_selected()) continue;                /* (Bass's have an id of their own, 14: they fly on) */
        const int32_t X = en_get_x(s) + R(O_XSUB + s), Y = R(O_Y + s) * 256 + R(O_YSUB + s);
        const int dx = (int)(tx * 256 - X) / 16, dy = (int)(ty * 256 - Y) / 16, d = (int)isqrt((uint32_t)(dx * dx + dy * dy));
        if (!(m[EM_PULLED] & bit)) {
            const int vx = (int8_t)R(O_VX + s);
            if (!((o->x > X && vx > 0) || (o->x < X && vx < 0))) continue;
            m[EM_PULLED] |= (uint8_t)bit;
            MTRACE("pulls shot %d from %d,%d\n", s, (int)(X >> 8) & 255, (int)(Y >> 8));
        }
        if (d <= 0x40) continue;                         /* (there) */
        /* MM6 moves a shot by whole pixels, $05C8 and $05DF: the rest is carried in its fractions */
        const int32_t nx = X + dx * 0x400 / d, ny = Y + dy * 0x400 / d;
        W(O_VX + s, (nx >> 8) - (X >> 8)); W(O_VYSUB + s, (ny >> 8) - (Y >> 8));
        W(O_XSUB + s, nx); W(O_YSUB + s, ny);
    }
}
static int enker_hit10(Obj *o)                            /* 1: beaten */
{
    uint8_t *m = sram();
    const int mv = o->phase >> 4;
    const uint8_t v = R(O_CLASS + 8) >> 4 == 6 ? 0 : spec_takes10(o, R(O_INBOX + 8));
    W(O_INBOX + 8, v);                                   /* (a plain shot 1, the half charge too) */
    if (v && mv == ENK_HOLD) {
        if (m[EM_GOT] < 0xFF) ++m[EM_GOT];
        if (m[EM_GOT] == 1) m[EM_FLASH] = 1;
        if (!R(0x0640)) SFX10(SE10_EM_ENK_ABSORP, SE9_CHARGE, 0x24);
        MTRACE("takes a shot: %d\n", m[EM_GOT]);
    }
    if (en_boss_hits(o) != 2) return 0;
    o->fate = 0; o->flash = 0; o->hp = -1;
    return 1;
}
static void ai_enker10(Obj *o)
{
    if (o->phase >= ENK_LANCE) { enker_lance10(o); return; }
    if (o->phase >= ENK_WAVE) { enker_wave10(o); return; }
    uint8_t *m = sram();
    const int page = page_x(o), hard = s_mode >= 2;
    if (b4w_moved_now(o)) { harmless(o); return; }
    if (o->phase == ENK_INTRO << 4) {
        harmless(o); o->hidden = 1; en_hold(o, 0);
        if (CAM_X != page || !b5w_player_free() || R(O_XPAGE) != page >> 8 || R(O_YPAGE) || R(0x58) || R(0xF9) || !b5w_player_standing()) return;   /* (he falls into the room) */
        for (int i = MS_A; i <= MS_J; ++i) m[i] = 0;
        m[EM_LIVE] = ENK_MAGIC; m[EM_LAST] = 0xFF;
        o->x = (page + 208) * 256; set_feet(o, 12); o->right = 0; o->vx = o->vy = 0;
        o->phase = ENK_INTRO << 4 | 1; o->timer = 0; o->aux = 0;
        SOUND(0x0C);
        b2w_lock_input(1);
        o->slot = b4w_to_slot8(o->slot);
        MTRACE("Enker\n");
        return;
    }
    if (o->hp > 0x7F) o->hp -= 0x100;                    /* (the bar's byte: $FF empty) */
    const int t = ++o->timer, mv = o->phase >> 4;
    if (o->timer > 250) o->timer = 250;
    o->hidden = 0;
    if (mv == ENK_INTRO) {
        harmless(o);
        b2w_lock_input(1);
        switch (o->phase & 15) {
        case 1:
            en_hold(o, 1);
            o->y += o->vy; o->vy += 0x40;
            if (t > 30 && floor_at(o, px(o->x))) { o->vy = 0; SFX10(SE10_LANDING, SE9_LANDING, 0x24); MTRACE("lands at %d,%d after %d\n", px(o->x) & 255, feet(o), t); step(o); }
            break;
        case 2:
            en_hold(o, 0);
            if (t >= 16) step(o);
            break;
        case 3:
            en_hold(o, t <= 20 ? 6 : 8);
            if (t > 20) enker_colours10((t - 21) / 6 % 5);
            if (t >= 81) { enker_colours10(-1); step(o); b4w_start_bar(o); }
            break;
        default:
            en_hold(o, 0);
            if (t % 4 == 1 && o->hp < 0x1B) { ++o->hp; SFX10(SE10_GAGE, 6, 0x31); }
            if (o->hp < 0x1B || t < 116) break;
            b2w_lock_input(0);
            child(o, px(o->x), px(o->y), 0, ENK_LANCE);
            MTRACE("bar full\n");
            go(o, ENK_PICK);
        }
        return;
    }
    if (mv == ENK_END) {
        harmless(o); en_hold(o, 0);
        W(0x0642, 0); o->fate = 4;
        mm6_spec10_boss_down(o->stage, 180);
        return;
    }
    /* his box, by the state of the last frame: standing, in the air, dashing (all bounces), the lance up, ahead */
    const int st = o->phase & 15, up = mv == ENK_HOLD && st == 2, dash = mv == ENK_DASH && st == 1;
    const int cls = dash || enker_other10(o, 48) ? 6 : 1;
    if ((mv == ENK_HOP || mv == ENK_LEAP) && !st) box(o, cls, 5, 11, 29);
    else if (dash) box(o, cls, 5, 16, 24);
    else if (up) box(o, cls, 5, 13, 27);
    else box(o, cls, 5, 15, 23);
    if (enker_hit10(o)) { enker_colours10(-1); harmless(o); go(o, ENK_END); return; }

    switch (o->phase) {
    case ENK_PICK << 4: {
        static const uint8_t move[5] = {ENK_HOP, ENK_LEAP, ENK_DASH, ENK_HOP, ENK_HOP};   /* $8067DC68 */
        if (t == 1) { enker_face10(o, 0); m[EM_TURN] = 0; }
        en_hold(o, 0);
        if (t < 6) break;
        int r = chance(o);                               /* (one number a frame here: of the four or five left, as evenly as MM10's draws until it is another) */
        if (m[EM_LAST] > 4) r %= 5; else { r %= 4; r += r >= m[EM_LAST]; }
        m[EM_LAST] = (uint8_t)r; m[EM_DIR] = (uint8_t)(o->right != 0);
        MTRACE("choice %d\n", r);
        go(o, move[r]);
        break; }

    case ENK_HOP << 4:
        en_hold(o, 1);
        if (t == 1) enker_jump10(o, !m[EM_TURN] ? 128 : m[EM_DIR] ? 208 : 48, 48);
        if (enker_air10(o)) { MTRACE("lands at %d after %d\n", px(o->x) & 255, t); step(o); }
        enker_face10(o, 1);
        break;
    case ENK_HOP << 4 | 1:
        en_hold(o, 0);
        if (t < 4) break;
        if (m[EM_LAST] == 0) go(o, ++m[EM_TURN] == 2 ? ENK_HOLD : ENK_HOP);
        else go(o, m[EM_LAST] == 4 ? ENK_HOLD : ENK_DASH);
        break;

    case ENK_LEAP << 4:
        en_hold(o, 1);
        if (t == 1) enker_jump10(o, m[EM_DIR] ? 208 : 48, 56);
        if (enker_air10(o)) { MTRACE("lands at %d after %d\n", px(o->x) & 255, t); step(o); }
        break;
    case ENK_LEAP << 4 | 1:
        en_hold(o, 0);
        if (t >= 11) go(o, ENK_HOLD);
        break;

    case ENK_DASH << 4:
        en_hold(o, 0);
        if (t >= 4) step(o);
        break;
    case ENK_DASH << 4 | 1: {                              /* until a wall is 40 px ahead: motion 2 */
        static const uint8_t pic[4] = {3, 2, 3, 4};
        if (t == 1) { o->right = m[EM_DIR]; o->vx = o->right ? 0x300 : -0x300; o->vy = 0; }
        en_hold(o, pic[(t - 1) / 4 & 3]);
        o->x += o->vx;
        if (con_solid(o, px(o->x) + (o->vx > 0 ? 40 : -40), feet(o) - 8)) { MTRACE("brakes at %d\n", px(o->x) & 255); step(o); }
        break; }
    case ENK_DASH << 4 | 2:                                /* and slower, x $E8 / $100 */
        en_hold(o, 0);
        o->x += o->vx;
        if (abs(o->vx) > 0x20) o->vx = o->vx * 0xE8 / 256;
        if (enker_move10(o) & 4) { MTRACE("at the wall: %d after %d\n", px(o->x) & 255, t); go(o, ENK_HOLD); }
        break;

    case ENK_HOLD << 4:                                    /* (a shot in these 15 frames counts, but not for the wave) */
        if (t == 1) enker_face10(o, m[EM_LAST] == 4);
        en_hold(o, m[EM_FLASH] ? 8 : 0);
        if (t >= 16) step(o);
        break;
    case ENK_HOLD << 4 | 1: {
        const int r = chance(o) & 15;
        enker_face10(o, m[EM_LAST] == 4);
        m[EM_GOT] = m[EM_FLASH] = 0; m[EM_PULLED] = 0;
        m[EM_TIME] = r < 3 ? 96 : r < 8 ? 64 : 32;
        MTRACE("lance up for %d\n", m[EM_TIME]);
        step(o); o->timer = 1;
        }
        /* fall through */
    case ENK_HOLD << 4 | 2:
        en_hold(o, m[EM_FLASH] ? 8 : 6);
        enker_pull10(o);
        if (o->timer > m[EM_TIME] || m[EM_GOT] >= 4) go(o, ENK_SHOOT);
        break;

    case ENK_SHOOT << 4:
        if (t == 1 && m[EM_LAST] == 4) { enker_face10(o, 1); m[EM_DIR] = (uint8_t)(o->right != 0); }
        m[EM_FLASH] = 0;
        en_hold(o, 0);
        if (t >= 9) step(o);
        break;
    case ENK_SHOOT << 4 | 1:
        en_hold(o, 5);
        if (t == 1) {
            const int size = m[EM_GOT] >= 4 ? 2 : m[EM_GOT] >= 2;
            MTRACE("wave %d (%d shots) from %d\n", size, m[EM_GOT], px(o->x) & 255);
            m[EM_GOT] = (uint8_t)size;
            if (size == 2) SFX10(SE10_EM_ENK_SHOT_L, SE9_CANNON, 0x24); else SFX10(SE10_EM_ENK_SHOT, SE9_SHOT, 0x24);
            child(o, px(o->x) + (o->right ? 30 : -30), feet(o) - 12, o->right, ENK_WAVE + size);
        }
        if (t < (hard ? 49 : 31)) break;
        if (m[EM_LAST] == 4 && !m[EM_TURN]) { m[EM_TURN] = 1; go(o, chance(o) & 1 ? ENK_DASH : ENK_HOP); }
        else go(o, ENK_PICK);
        break;
    default: go(o, ENK_PICK);
    }
    if (m[EM_FLASH]) { enker_colours10((m[EM_FLASH] - 1) / 6); m[EM_FLASH] = (uint8_t)(m[EM_FLASH] % 30 + 1); }
    else enker_colours10(-1);
}
#endif

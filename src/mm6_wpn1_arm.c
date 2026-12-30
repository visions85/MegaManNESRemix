/* MM1's Super Arm (weapon 44, MM1 id 6; MM1_WEAPONS.md 3.6: fire_super_arm
 * 05:$A827, guts_flight 05:$A5C1, shotcoll_guts 05:$A318, guts_block_detect
 * F:$F6FD, guts_block_pickup F:$F78F).
 * - Guts blocks are MM1's override records of type 2 (Cut and Guts Man's
 *   stages), here the crossover's switch group 7 cells (mm6_crossover.c /
 *   mm6_crossover1.c): wpn1_guts_block finds one, wpn1_guts_take removes it.
 * - With nothing out, the block in front (probe x +8 facing right / -9 left,
 *   at Mega Man's y) blinks (its sprite over it every other 4 frames, record
 *   x +16, y +15). B with energy left lifts it: its cells become air and it
 *   is held 26 px above Mega Man (no cost, MM1's sound $17). While he has it he
 *   keeps the throwing pose (guts_flight: ctrl $2F), and gets on no ladder and
 *   does not slide (issue 117; mm6_wpn1_arm_holds, mm6_weapons.c).
 * - B again with 2 units left throws it: x +16, y -16, 3.A0 forward and 3.00
 *   up, gravity 00.40 (cost 2, MM1's throwing pose (mm6_wpose.c), no sound as in MM1). A wall ahead, the floor
 *   under it while falling, or an enemy it hits (one hit, shot byte $E3: MM1
 *   enemies take MM1's Super Arm table, others 3) shatter it into MM1's 4
 *   quarters (F:$F826-$F835): from the block's quadrants, 4.00 / 3.00 forward,
 *   the upper ones 2.00 up; they pierce and pass walls (each hits an enemy
 *   once, shot byte $E2), lost off the screen.
 * - Sprites: the Cut stage's block page (kinds 0, 1: Mega Man's palette 1),
 *   Guts Man's stage the boulder page with the room's palette 3 (kinds 2, 3);
 *   Elec Man's, Wily 1 and Wily 4 have pages of their own (6:$B2E1 high byte,
 *   6:$B2EC bank, by stage): block_page, drawn as the boxes below are;
 *   tileset(): the block and the quarters never show together.
 * In MM6's own stages it takes the boxes Power Mega Man breaks (below); elsewhere it does nothing. State: Shot.phase (held /
 * thrown / quarter); W_TIMER = frame count (the blink), W_MISC 0-1 = the
 * quarters' hit mask, W_MISC 6 = frames since the weapon was equipped, up to
 * $FF: the marker waits out the L/R name label (mm6_wname.c lends tiles
 * $71-$78 for 60 frames + 2) so it never shows the label's letters. */
#include "mm6_weapons_ai.h"
#include "mm6_crossover.h"
#include "mm6_crossover1.h"
#include "mm6_cells.h"
#include "mm6_wpose.h"
#include <string.h>

#define K 44
#define MASK W_MISC
#define SINCE (W_MISC + 6)
enum { LABEL_FRAMES = 64 };
enum { HELD, THROWN, QUARTER };

/* ---- Guts blocks (shared with the Thunder Beam) ---------------------------- */
static int mm1_stage(void)
{
    int k = mm6_crossover_current();
    return mm6x_is_mm1(k) && R(0x51) == 0 ? k : -1;   /* [S1] Wily 1 / 3 / 4 have Guts blocks too */
}
int wpn1_guts_stage(void) { return mm6_crossover_current() == 37 && R(0x51) == 0; }
/* the cells are CS's (mm6_crossover1.c: override type 2, switch group 7) */
int wpn1_guts_block(int x, int y, int *bx, int *by)
{
    int box[4], rec = mm1_stage() < 0 ? -1 : mm6x1_guts_block_at(x, y);
    if (rec < 0 || !mm6x1_guts_block_box(rec, box)) return 0;
    *bx = box[0]; *by = box[1];
    return 1;
}
void wpn1_guts_take(int bx, int by)
{
    int rec = mm1_stage() < 0 ? -1 : mm6x1_guts_block_at(bx, by);
    if (rec >= 0) mm6x1_guts_block_lift(rec);
}
/* Power Mega Man's punch breaks them as it breaks MM6's boxes (user, 2026-12-27; issue 8), by MM6's own rules (38:8D4F, 3F:E14F):
 * the fully charged one only (shot byte $14), where its middle is, and it becomes the explosion $7A in the block's middle. */
int wpn1_guts_punch(int s)
{
    int bx, by;
    if (s < 1 || s > 7 || R(0x0583 + s) != 0x14 || !wpn1_guts_block(R(0x046F + s) << 8 | R(0x0486 + s), R(0x04CB + s), &bx, &by)) return 0;
    wpn1_guts_take(bx, by);
    WSOUND(1, 0x17, 0x36);
    mm6_cells_turn(s, 0x7A, bx + 16, by + 16);
    return 1;
}
/* MM1 fixed-bank byte (bank 7, $C000-$FFFF) */
static int fixed1(unsigned a)
{
    const uint8_t *p = mm6_crossover_mm1();
    return p ? p[7u * 0x4000u + (a & 0x3FFFu)] : 0;
}
/* place_block_quarter: offsets F:$F826 x / $F82A y, speeds $F82E x / $F832 y (px/f, + = up),
 * read from the MM1 PRG */
int wpn1_quarters(int k, int kind, int bx, int by, int right, uint8_t shot)
{
    int n = 0;
    for (unsigned i = 0; i < 4; ++i) {
        int dx = fixed1(0xF826u + i), dy = fixed1(0xF82Au + i), vx = fixed1(0xF82Eu + i), vy = fixed1(0xF832u + i);
        int s = wpn_spawn(k, kind, bx + dx, by + dy, right, shot, wpn_hitbox(16, 16), 1, 7);
        if (s < 0) break;
        wpn_set_speed(s, (right ? vx : -vx) << 8, -vy << 8);
        W(0x060D + s, QUARTER);
        ++n;
    }
    return n;
}

/* ---- MM6's boxes (user, 2026-12-27; mm6_cells.h) ---------------------------------
 * MM6's own stages have no Guts blocks, but boxes only Power Mega Man breaks: there the arm takes those. The same moves and
 * numbers; the picture is the box's own, made for the sprites from its background tiles (tiles()), so its shots are hidden and
 * draw() shows them. A box shot has aux = BOXED | its quarter (0-3); the box's number is in W_MISC 2-3 (low byte, tall). */
#define BOX_NO (W_MISC + 2)
#define BOXED 0x10
static int box_no(void) { return R(BOX_NO) | (R(BOX_NO + 1) & 1) << 8; }
static int boxed(void)                                              /* one is out, in the hand or in the air */
{
    for (int s = 1; s <= 7; ++s) if (wpn_has(K, s) && (R(0x03E5 + s) & BOXED)) return 1;
    return 0;
}
static int box_in_front(int *bx, int *by)
{
    int x, y, r = wpn_player_right();
    wpn_player_pos(&x, &y);
    const int b = wpn_foe() ? -1 : mm6_cells_box(x + (r ? 8 : -9), y, bx, by);
    return b >= 0 || wpn_foe() ? b : mm6_cells_box(x + (r ? 12 : -12), y, bx, by);
}
static int half_w(int box) { return box & MM6_BOX_TALL ? 8 : 16; }
static int half_h(int box) { return box & MM6_BOX_TALL ? 32 : 16; }
static void box_piece(const Mm6BoxArt *a, int q, int x, int y)       /* its quarter q, left top at world x, screen y */
{
    for (int t = 0; t < 4; ++t) wpn_oam(x + (t & 1) * 8 - wpn_cam_x(), y + (t >> 1) * 8, 0x71 + a->tile[q * 4 + t], a->attr[q * 4 + t]);
}
static void box_whole(const Mm6BoxArt *a, int box, int x, int y)
{
    for (int q = 0; q < 4; ++q) {
        if (box & MM6_BOX_TALL) box_piece(a, q, x, y + 16 * q);
        else box_piece(a, q, x + (q & 1) * 16, y + (q >> 1) * 16);
    }
}

/* ---- the weapon ------------------------------------------------------------ */
static int block_kind(void) { return wpn1_guts_stage() ? 2 : 0; }
static int quarter_kind(void) { return wpn1_guts_stage() ? 3 : 1; }
/* guts_block_detect: the block in front of Mega Man (MM1's probe x +8 / -9). MM6's body
 * stops 11-12 px from a wall (against Elec Man's room blocks, ending at x 95: x 107), where
 * MM1's narrower one stands with the probe inside the block: also probe at MM6's contact
 * (x +-12), so the block he stands against is found as in MM1. */
static int in_front(int *bx, int *by)
{
    int x, y, r = wpn_player_right();
    wpn_player_pos(&x, &y);
    return wpn1_guts_block(x + (r ? 8 : -9), y, bx, by) || wpn1_guts_block(x + (r ? 12 : -12), y, bx, by);
}

int mm6_wpn1_arm_holds(void) { return wpn_sel_k() == K && wpn_find(K, -1, HELD) >= 0; }
/* the stage's own block tiles, NULL: Cut Man's (the sheet's set 0) or Guts Man's (set 1) */
static const uint8_t *block_page(void)
{
    const uint8_t *p = mm6_crossover_mm1();
    const int s = mm1_stage() < 0 ? -1 : mm6x_mm1_stage(mm6_crossover_current());
    if (!p || s < 0 || s > 9 || s == 5) return NULL;
    const unsigned at = (p[6u * 0x4000u + 0x32ECu + (unsigned)s] & 7u) * 0x4000u + (p[6u * 0x4000u + 0x32E1u + (unsigned)s] & 0x3Fu) * 0x100u;
    return at == 0x5600u ? NULL : p + at;
}
static int fire(int k)
{
    W(W_TIMER, R(W_TIMER) + 1);
    if (R(SINCE) != 0xFF) W(SINCE, R(SINCE) + 1);
    int held = wpn_find(k, -1, HELD);
    if (held >= 0) {                                               /* his arms stay up */
        if (R(0x97)) { W(0x97, 0x10); mm6_wpose_fired(k); }
        else if (!(wpn_buttons_new() & 0x40) && wpn_can_shoot()) return 2;
    }
    if (!(wpn_buttons_new() & 0x40) || !wpn_can_shoot()) return 0;
    int x, y, right = wpn_player_right();
    wpn_player_pos(&x, &y);
    if (held >= 0) {                                               /* superarm_throw */
        if (wpn_energy(k) < 1) return 0;
        const int box = R(0x03E5 + held) & BOXED ? box_no() : -1;
        wpn_kill(held);
        int s = box < 0 ? wpn_spawn(k, block_kind(), x + (right ? 16 : -16), y - 16, right, 0xE3, wpn_hitbox(32, 32), 1, 7)
                        : wpn_spawn(k, 0, x + (right ? 16 : -16), y - half_h(box), right, 0xE3, wpn_hitbox(2 * half_w(box), 2 * half_h(box)), 1, 7);
        if (s < 0) return 0;
        if (box >= 0) W(0x03E5 + s, BOXED);
        wpn_set_speed(s, right ? 0x3A0 : -0x3A0, -0x300);
        W(0x060D + s, THROWN);
        wpn_use(k, 2);
        return 1;
    }
    int bx, by;
    if (wpn_count(k, -1) || wpn_energy(k) < 0) return 0;
    const int box = box_in_front(&bx, &by);
    if (box >= 0) {                                                /* one of MM6's: the same lift */
        mm6_cells_box_take(bx, by);
        W(BOX_NO, box); W(BOX_NO + 1, box >> 8);
        int s = wpn_spawn(k, 0, x, y - 10 - half_h(box), right, 0, wpn_hitbox(2 * half_w(box), 2 * half_h(box)), 1, 7);
        if (s >= 0) { W(0x060D + s, HELD); W(0x03E5 + s, BOXED); }
        WSOUND(1, 0x17, 0);
        return s >= 0 ? 2 : 0;
    }
    if (!in_front(&bx, &by)) return 0;
    wpn1_guts_take(bx, by);                                        /* lift: no cost */
    int s = wpn_spawn(k, block_kind(), x, y - 26, right, 0, wpn_hitbox(32, 32), 1, 7);
    if (s >= 0) W(0x060D + s, HELD);
    WSOUND(1, 0x17, 0);                                            /* guts_block_pickup */
    return s >= 0 ? 2 : 0;
}

static void shatter(Shot *o)
{
    wpn_mask_clear(MASK);
    WSOUND(1, 0x17, 0x36);
    if (o->aux & BOXED) {
        const int box = box_no(), x = wpx(o->x), y = wpx(o->y);
        for (int q = 0; q < 4; ++q) {                              /* MM1's speeds, each quarter from its place in the box */
            const int px = box & MM6_BOX_TALL ? x : x - 8 + (q & 1) * 16, py = box & MM6_BOX_TALL ? y - 24 + 16 * q : y - 8 + (q >> 1) * 16;
            const int s = wpn_spawn(o->k, 0, px, py, o->right, 0xE2, wpn_hitbox(16, 16), 1, 7);
            if (s < 0) break;
            const int vx = fixed1(0xF82Eu + (unsigned)q), vy = fixed1(0xF832u + (unsigned)q);
            wpn_set_speed(s, (o->right ? vx : -vx) << 8, -vy << 8);
            W(0x060D + s, QUARTER); W(0x03E5 + s, BOXED | q);
        }
    } else wpn1_quarters(o->k, quarter_kind(), wpx(o->x) - 16, wpx(o->y) - 16, o->right, 0xE2);
    o->fate = 2;
}

static int wall(int x, int y) { return wpn_solid(x, y) || mm6_cells_solid(x, y); }
static void shot(Shot *o)
{
    const int box = o->aux & BOXED ? box_no() : -1, hw = box < 0 ? 16 : half_w(box), hh = box < 0 ? 16 : half_h(box);
    o->anim = 0; o->nohit = 1; o->hidden = box >= 0 || (o->phase != QUARTER && block_page());   /* (draw() shows it) */
    if (o->phase == HELD) {                                       /* guts_flight: 26 px above him */
        int px, py;
        wpn_player_pos(&px, &py);
        o->x = (int32_t)px << 8; o->y = (int32_t)(py - 10 - hh) << 8; o->shot = 0;
        o->right = wpn_player_right();
        return;
    }
    if (o->phase == QUARTER) {
        o->x += o->vx; o->y += o->vy;
        if (wpn1_off(o)) { o->fate = 2; return; }
        wpn_hit_once(o, 0xE2, MASK);
        return;
    }
    o->vy += 0x40;                                                 /* thrown */
    if (o->vy > 0xC00) o->vy = 0xC00;
    o->x += o->vx; o->y += o->vy;
    int x = wpx(o->x), y = wpx(o->y);
    if (wpn1_off(o)) { o->fate = 2; return; }
    if (wall(x + (o->right ? hw : -hw), y) || (o->vy > 0 && wall(x, y + hh))) { shatter(o); return; }
    int t = wpn_target(o, 0x15);
    if (t >= 0) { wpn_hit(t, 0xE3); shatter(o); }
}

static void draw(void)
{
    int bx, by, box = boxed() ? box_no() : -1;
    Mm6BoxArt a;
    if (box >= 0) {
        mm6_cells_box_art(box, -1, &a);
        for (int s = 1; s <= 7; ++s) {
            if (!wpn_has(K, s)) continue;
            const int x = R(0x046F + s) << 8 | R(0x0486 + s), y = R(0x04CB + s);
            if (R(0x060D + s) == QUARTER) box_piece(&a, R(0x03E5 + s) & 3, x - 8, y - 8);
            else box_whole(&a, box, x - half_w(box), y - half_h(box));
        }
        return;
    }
    const uint8_t *page = block_page();
    if (page && wpn_count(K, -1)) {
        mm6_cells_block_art(page, 1, &a);
        for (int s = 1; s <= 7; ++s)
            if (wpn_has(K, s) && R(0x060D + s) != QUARTER) box_whole(&a, 0, (R(0x046F + s) << 8 | R(0x0486 + s)) - 16, R(0x04CB + s) - 16);
        return;
    }
    if (wpn_count(K, -1) || (R(W_TIMER) & 4) || R(SINCE) < LABEL_FRAMES) return;
    if ((box = box_in_front(&bx, &by)) >= 0) {                    /* the marker: the box in the arm's colours */
        mm6_cells_box_art(box, 0, &a);
        box_whole(&a, box, bx, by);
        return;
    }
    if (!in_front(&bx, &by)) return;
    if (page) { mm6_cells_block_art(page, 1, &a); box_whole(&a, 0, bx, by - 1); return; }
    wpn_draw_frame(K, block_kind(), 0, bx + 16, by + 15, 0);       /* the blinking marker */
}

/* the box's tiles while one is out or in front (the marker); 0: the Guts blocks' own */
static int tiles(uint8_t *out)
{
    Mm6BoxArt a;
    int bx, by, box = boxed() ? box_no() : -1, pal = -1;
    const uint8_t *page = box < 0 && wpn_find(K, -1, QUARTER) < 0 ? block_page() : NULL;
    if (page && (R(SINCE) >= LABEL_FRAMES || wpn_count(K, -1))) {
        mm6_cells_block_art(page, 1, &a);
        memcpy(out, a.chr, (size_t)a.n * 16);
        return a.n;
    }
    if (box < 0) {
        if (R(SINCE) < LABEL_FRAMES || wpn_count(K, -1) || (box = box_in_front(&bx, &by)) < 0) return 0;
        pal = 0;
    }
    mm6_cells_box_art(box, pal, &a);
    memcpy(out, a.chr, (size_t)a.n * 16);
    return a.n;
}
static int tileset(void)
{
    if (!wpn1_guts_stage()) return 0;
    int s = wpn_find(K, 3, -1);
    return s >= 0 ? 2 : 1;
}

static const WpnDef k_def = {fire, shot, 1, 0, draw, tileset, tiles};
const WpnDef *mm6_wpn1_arm(void) { return &k_def; }

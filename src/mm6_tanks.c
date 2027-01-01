/* W-tanks and M-tanks beside MM6's E-tanks ($06A1).
 *
 * W-tank: refills one weapon (MM6's or a crossover one; the buster has nothing
 * to refill): the one chosen in the menu, the equipped one in play. M-tank:
 * refills life and every owned weapon. Up to 9 each; kept in the progress save
 * (mm6_save.c) like the E-tanks.
 *
 * Objects. A W / M tank is MM6's E-tank object (type $1D): its AI, physics,
 * blink-out and "collected for good" bit are MM6's. It is a W-tank when it was
 * dropped with $03FC = $FF ($FC: a dropped E-tank, $FB: M-tank; MM6's own enemy drops have
 * no tank, so any dropped $1D is ours) or when its stage-list index is marked
 * in s_list (placed W / M spots, MM5's M-tank $73) or in k_m_mm6 / k_w_mm6 (MM6 stages:
 * stage $51, list index). Pickup 3B:93D7 (X = slot):
 * $06A1 is pre-decremented so MM6's INC leaves it as it was, and our count
 * goes up instead.
 *
 * Looks. The tank is the game's own E-tank with the interior plate (8x8 at
 * 4,4) filled with colour 2 and a black (colour 1) letter: one 8x8 overlay
 * sprite in front of MM6's own E-tank sprite, at the start of the sprite pass
 * (3F:E1E1). The overlay tile is $9E, the E-tank's blink frame: while a W / M
 * tank is out every tank's animation is held in step ($0510 / $0555), so in
 * the letter frame no tank shows $9E and it can hold the plate; the frame end
 * (mm6_tanks_frame, after the picture, before the next OAM DMA) puts the
 * plate or the body art (read from the ROM's gfxset $01) in it. With a W- and an M-tank out at once the
 * tile has the W, and the picture puts the M in its place (mm6_tanks_letter). Menu icons:
 * the menu's E-tank icon (BG $4E $4F / $5E $5F) with the same plate, in BG
 * tiles $A4-$AB (free in the menu); black there is colour 0.
 *
 * Menu (tank row, 38:94FC): all kinds side by side (draw_box). Left / Right at 38:9521 go
 * E -> W -> M (the chosen one is the equipped tank for the Use-tank button); A on W / M
 * starts a refill driven from the wait loop 38:9512 (input muted, +1 every 4
 * frames, sound $31, then Down to the forms row as MM6's E-tank does). For the
 * W-tank the cursor first goes up to the weapons and A chooses one (issue 132,
 * mm6_weapons_fill_begin); it is back on the tanks while that one fills, and stays.
 *
 * Use-tank button (mm6_host.c, CYC_GAME_Z, offline): the equipped tank, with
 * the game frozen as by a capsule: the object loop 3F:E41C is skipped (when
 * called from the stage loop 3E:CD56) and the bar ticks +1 every 4 frames.
 *
 * [MM9] Two more kinds are screws (mm6_shop.c): placed ones by s_list, dropped ones by $03FC = $FE small / $FD large.
 * The menu's row goes on to the shop's Eddie call and guard power up (K_ITEM.., over the tanks) when he has one.
 *
 * State: counts, equipped tank and the running refill are C state with a
 * savestate record ("mm6.tanks"); the stage-list marks are built at install. */
#include "mm6_tanks.h"
#include "mm6_endnes.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_keep.h"
#include "mm6_options.h"
#include "mm6_proto.h"
#include "mm6_music9.h"
#include "mm6_music10.h"
#include "mm6_music.h"
#include "mm6_crossover4.h"
#include "mm6_shop.h"
#include "mm6_weapons.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
enum { O_TYPE = 0x03A0, O_FLAGS = 0x03B7, O_LIST = 0x03FC, O_X = 0x0486, O_YPAGE = 0x04B4, O_Y = 0x04CB,
       O_PAIR = 0x0510, O_TIMER = 0x0555 };
enum { ETANK = 0x1D, PLATE = 0x9E, ICON_W = 0xA4, HP = 0x03E5, FULL = 0x1B };
enum { K_E, K_W, K_M, K_ITEM };              /* K_ITEM..: s_equip only, the shop's items */
enum { ICON_ITEM = 0xD8 };                   /* their BG tiles in the menu, 4 each */
#define LIST_BASE 0                          /* $03FC = the list index (3A:81DE) */
#define LIST_MAX 132
uint8_t *en_stage_ram(void);                 /* mm6_enemies_ai.h (its O_ names are these) */
int en_trace(void);
void b2w_lock_input(int on);                 /* mm6_boss2w.h */
static void send_back(void);

static int s_on;
static uint8_t s_w, s_m, s_equip;
typedef struct { uint8_t active, kind, menu, seat, target, clock; } Refill;
static Refill s_r;
static uint8_t s_list[MM6X_STAGES][LIST_MAX], s_key[MM6X_STAGES][LIST_MAX];

static const uint8_t k_glyph[2][8] = {
    {0xC3, 0xC3, 0xC3, 0xDB, 0xDB, 0xFF, 0xE7, 0xC3},   /* W */
    {0xC3, 0xE7, 0xFF, 0xDB, 0xDB, 0xC3, 0xC3, 0xC3},   /* M */
};

int mm6_tanks_w(void) { return s_w; }
int mm6_tanks_m(void) { return s_m; }
void mm6_tanks_set_counts(int w, int m) { s_w = (uint8_t)(w > 9 ? 9 : w); s_m = (uint8_t)(m > 9 ? 9 : m); }
int mm6_tanks_busy(void) { return s_on && s_r.active; }

/* ---- placed tanks ------------------------------------------------------------ */
/* W-tank spots: (crossover stage, index of the source object in its stage list) */
static const uint8_t k_w_spot[][2] = {
    {4, 24},     /* MM2 Quick Man, screen 6: the 1-up beside the E-tank */
    {10, 47},    /* MM3 Gemini Man, screen 24: a large weapon capsule */
    {18, 18},    /* MM4 Drill Man, screen 6: a 1-up */
    {27, 12},    /* MM5 Gyro Man, screen 5: a large weapon capsule */
};
/* M-tanks: six in the game, each off the main path or behind a utility item.
 * MM5 Crystal Man's own $73 (screen 18) is one, MM5 Stone Man's (screen 16)
 * another, a seventh. The others replace placed E-tanks:
 * crossover ones here (stage, source index), MM6's own in k_m_mm6. */
static const uint8_t k_m_spot[][2] = {
    {5, 25},     /* MM2 Flash Man, screen 16 (200,56): the closed upper corridor, Item-1/2/3 */
    {8, 26},     /* MM3 Needle Man, screen 13 (208,40): a high ledge on a pillar, Rush Coil / Jet */
    {19, 24},    /* MM4 Pharaoh Man, screen 17 (216,88): a ledge over the shaft, Rush Coil / Balloon / Wire */
};
/* MM6 stages: (stage $51, index in its object list 3A:80BF) */
static const uint8_t k_m_mm6[][2] = {
    {6, 31},     /* Knight Man, page 16 (208,23): a ledge high on a tower over spikes, Jet Mega Man */
    {1, 37},     /* Wind Man, page 10 (47,39): the high girder, Jet Mega Man */
};
/* MM6's one placed W-tank, as k_m_mm6 */
static const uint8_t k_w_mm6[][2] = {
    {3, 50},     /* Flame Man, page 18 (234,151): the step past the burning oil pit */
};
int mm6_tanks_placed(int stage, int index, uint8_t type, uint8_t sub)
{
    if (mm6x_is_x9(stage)) return type == 0xE6 ? K_M : type == 0xEB ? K_W : type == 0xE7 ? MM6_TANK_SCREW_S : type == 0xE8 ? MM6_TANK_SCREW_L : K_E;   /* [MM10] $0B W-tank */
    if (stage == 19 && type == 0xC2) return MM6_TANK_BALLOON;
    if (stage == 22 && type == 0xC2) return MM6_TANK_WIRE;
    if (mm6x_mm5_stage(stage) >= 0 && type == 0xB6 && sub == 0x73) return K_M;   /* MM5's M-tank ([S5] the castle's too) */
    for (unsigned i = 0; i < sizeof k_w_spot / sizeof k_w_spot[0]; ++i)
        if (k_w_spot[i][0] == stage && k_w_spot[i][1] == index) return K_W;
    for (unsigned i = 0; i < sizeof k_m_spot / sizeof k_m_spot[0]; ++i)
        if (k_m_spot[i][0] == stage && k_m_spot[i][1] == index) return K_M;
    return K_E;
}
/* Placed tanks (E, W and M) are collected once per game, not once per visit:
 * s_got holds a key per collected one, saved in the progress file and in
 * savestates. Key: an MM6 stage's 0x8000 | $51 << 8 | list index, a crossover
 * stage's stage << 8 | list index. Dropped tanks ($03FC bit 7) are not kept. */
static uint16_t s_got[MM6_TANKS_GOT_MAX];
static uint8_t s_ngot;
void mm6_tanks_list(int stage, int n, int kind, int key)
{
    if (stage >= 0 && stage < MM6X_STAGES && n >= 0 && n < LIST_MAX) { s_list[stage][n] = (uint8_t)kind; s_key[stage][n] = (uint8_t)key; }
}
/* -1 not a tank, else K_E / K_W / K_M */
static int kind_of(int s)
{
    if (R(O_TYPE + s) != ETANK) return -1;
    int i = R(O_LIST + s);
    if (i & 0x80)                                                   /* dropped */
        return i == 0xFE ? MM6_TANK_SCREW_S : i == 0xFD ? MM6_TANK_SCREW_L : i == MM6_TANKS_DROP_E ? K_E : i == MM6_TANKS_DROP_M ? K_M : K_W;
    int st = mm6_crossover_current();
    if (st < 0 || R(0x51)) {                                        /* an MM6 stage */
        for (unsigned k = 0; k < sizeof k_m_mm6 / sizeof k_m_mm6[0]; ++k)
            if (k_m_mm6[k][0] == R(0x51) && k_m_mm6[k][1] == i) return K_M;
        for (unsigned k = 0; k < sizeof k_w_mm6 / sizeof k_w_mm6[0]; ++k)
            if (k_w_mm6[k][0] == R(0x51) && k_w_mm6[k][1] == i) return K_W;
        return K_E;
    }
    if (st >= MM6X_STAGES) return K_E;
    i -= LIST_BASE;
    return i >= 0 && i < LIST_MAX ? s_list[st][i] : K_E;
}
/* -1 dropped / not a tank, else the once-per-game key */
static int key_of(int s)
{
    if (R(O_TYPE + s) != ETANK) return -1;
    int i = R(O_LIST + s), st = mm6_crossover_current();
    if (i & 0x80 || kind_of(s) == MM6_TANK_SCREW_S || kind_of(s) == MM6_TANK_SCREW_L) return -1;      /* screws come back */
    if (st < 0 || R(0x51)) return 0x8000 | (R(0x51) & 0x7F) << 8 | i;
    if (st < MM6X_STAGES && i < LIST_MAX) i = s_key[st][i];
    if (mm6x_is_mm9(st) && !mm6x_is_spec9(st) && !mm6x_is_end9(st) && mm6_crossover_mm9_mode()) st += 12 + 12 * mm6_crossover_mm9_mode();   /* [MM9] Hero / Superhero Mode: lists of their own (100-123) */
    return st < 128 ? st << 8 | i : -1;
}
static int got(int key) { for (int i = 0; i < s_ngot; ++i) if (s_got[i] == key) return 1; return 0; }
int mm6_tanks_balloon(void) { return got(19 << 8 | 0x70); }          /* (the one tank object of those pages: mm6_crossover.c, late_page) */
int mm6_tanks_wire(void) { return got(22 << 8 | 0x70); }             /* (late too, on a page that was always there) */
/* a tank collected earlier in this game: gone before MM6 draws it (3F:E1E1). Not the Wire and the Balloon: MM4 does not
 * mark them ($C2 at 3B:$BC52), they lie there again on every visit, and nothing else leads out of their rooms */
static void remove_collected(void)
{
    if (!s_ngot) return;
    for (int s = 8; s <= 0x15; ++s) {
        int key = key_of(s);
        if (key >= 0 && got(key) && kind_of(s) != MM6_TANK_BALLOON && kind_of(s) != MM6_TANK_WIRE) { W(O_TYPE + s, 0); W(O_LIST + s, 0xFF); }
    }
}
int mm6_tanks_collected(uint16_t *out, int cap)
{
    int n = s_ngot < cap ? s_ngot : cap;
    if (out) memcpy(out, s_got, (size_t)n * sizeof *out);
    return n;
}
void mm6_tanks_set_collected(const uint16_t *keys, int n)
{
    s_ngot = 0;
    for (int i = 0; keys && i < n && s_ngot < MM6_TANKS_GOT_MAX; ++i) s_got[s_ngot++] = keys[i];
}
static int alive(int kind)
{
    for (int s = 8; s <= 0x15; ++s) if (kind_of(s) == kind && !(R(O_FLAGS + s) & 2)) return s;
    return -1;
}

int mm6_tanks_kind(int slot) { return s_on ? kind_of(slot) : -1; }
int mm6_tanks_on_screen(void) { return s_on && (alive(K_W) >= 0 || alive(K_M) >= 0); }
int mm6_tanks_make_item(int s, int t, int kind, int x, int y)
{
    size_t n = 0;
    const uint8_t *prg = cyc_mod_prg_data(&n);
    if (!prg || n < 0x7E000) return 0;
    for (int i = 8; s < 0 && i <= 0x15; ++i) if (!R(O_TYPE + i)) s = i;
    if (s < 0) return 0;
    /* as MM6's spawner (3A:81F0) and type $17's drop: no list entry */
    static const uint16_t clr[] = {0x05DF, 0x05F6, 0x060D, 0x0624, 0x0583, 0x056C, O_YPAGE, 0x049D, 0x04E2};
    W(O_TYPE + s, t);
    W(0x042A + s, prg[0x742C9 + t]); W(0x0413 + s, prg[0x743C9 + t]); W(0x0441 + s, prg[0x744C9 + t]); W(0x0458 + s, prg[0x745C9 + (t >> 4)]);
    W(O_FLAGS + s, 1); W(0x03E5 + s, 0xFF);
    W(O_LIST + s, t != ETANK ? 0xFF : kind == MM6_TANK_SCREW_S ? 0xFE : kind == MM6_TANK_SCREW_L ? 0xFD : 0xFF);
    for (unsigned c = 0; c < sizeof clr / sizeof clr[0]; ++c) W(clr[c] + s, 0);
    W(0x046F + s, x >> 8); W(O_X + s, x); W(O_Y + s, y);
    return 1;
}

/* ---- refill ------------------------------------------------------------------ */
static int unit_of(int v) { if (v == 0x80) return -1; int n = (v + 1) & 0xFF; return n >= 0x1C ? -1 : n; }
static int rd(int seat, int a) { return mm6_coop_read(seat, a); }
static void wr(int seat, int a, int v) { mm6_coop_write(seat, a, v); }
static int menu_ok(void) { return s_on && !mm6_coop_independent(); }   /* co-op, shared view: the menu of who opened it */
static int s_dry;
static int all_weapons(void) { return mm6_weapons_refill_all(s_dry); }
static uint8_t *count_of(int kind) { return kind == K_W ? &s_w : &s_m; }
static int count(int seat, int kind) { return kind >= K_ITEM ? mm6_shop_item_count(kind - K_ITEM) : kind == K_E ? rd(seat, 0x06A1) : *count_of(kind); }

/* one unit for kind; target = $0699 value (play; 0 the buster) or menu cell (menu; 0 can be a weapon there); 1 = something filled */
static int step(int kind, int seat, int target, int dry)
{
    int any = 0;
    if (kind != K_W && rd(seat, HP) < FULL) { any = 1; if (!dry) wr(seat, HP, rd(seat, HP) + 1); }
    if (kind == K_W && (target || (s_r.active && s_r.menu))) {
        int n = unit_of(rd(seat, 0x0688 + target));
        if (n >= 0) { any = 1; if (!dry) wr(seat, 0x0688 + target, n); }
    }
    if (kind == K_M) {
        if (!mm6_weapons_page())
            for (int i = 1; i <= 9; ++i) {
                int n = unit_of(rd(seat, 0x0688 + i));
                if (n >= 0) { any = 1; if (!dry) wr(seat, 0x0688 + i, n); }
            }
        s_dry = dry;
        any |= seat == mm6_coop_seat() || !mm6_coop_ready() ? all_weapons() : mm6_coop_other(all_weapons);
    }
    return any;
}
static void start(int kind, int seat, int menu, int target)
{
    if (kind == K_E) wr(seat, 0x06A1, rd(seat, 0x06A1) - 1);
    else --*count_of(kind);
    s_r.active = 1; s_r.kind = (uint8_t)kind; s_r.menu = (uint8_t)menu; s_r.seat = (uint8_t)seat;
    s_r.target = (uint8_t)target; s_r.clock = 0;
}
/* one frame of a running refill: 1 = still running */
static int tick(void (*shown)(void))
{
    if (s_r.clock) { --s_r.clock; return 1; }
    if (!step(s_r.kind, s_r.seat, s_r.target, 0)) { s_r.active = 0; return 0; }
    W(0xDC, 0x31);
    if (shown) shown();
    s_r.clock = 3;                                                  /* 4 frames a unit (C5F6 A = 4) */
    return 1;
}

/* ---- menu ---------------------------------------------------------------------- */
static void put(int at, const uint8_t *t, int n) { cyc_mod_ciram_upload((size_t)at, t, (size_t)n); }
static void bar_at(int at, int e)                                   /* 38:9A2A */
{
    uint8_t bar[7]; int n = 0;
    if (e < 0x80) {
        for (int q = 0; q < e >> 2 && n < 6; ++q) bar[n++] = 0x0F;
        bar[n++] = (uint8_t)(0x0C + (e & 3));
    }
    while (n < 7) bar[n++] = 0x0B;
    put(at, bar, 7);
}
static void menu_bars(void)
{
    if (s_r.kind != K_W) bar_at(6 * 32 + 21, R(HP));
    for (int i = 0; i <= 9; ++i) {
        if (s_r.kind == K_W && i != s_r.target) continue;
        int e = R(0x0688 + i);
        if (e == 0x80 || !mm6_weapons_fill_cell(i)) continue;
        bar_at((11 + 2 * (i % 5)) * 32 + (i / 5 ? 21 : 7), e);
    }
}
/* The row has the room of two of MM6's boxes (user, 2027-01-01: EXIT STAGE, which was in the middle one, went to the window
 * SELECT opens): the line between them is taken out, and every kind stands there at once, with a small arrow before the one
 * that is equipped. Column of each icon, its first row; the count right beside it (MM6 writes the E-tanks' one column further on:
 * mm6_tanks_frame). Shop items only when he has one. */
static const struct { uint8_t col, row; } k_place[K_ITEM + 2] = {{4, 24}, {10, 24}, {16, 24}, {4, 22}, {10, 22}};
enum { E_DIGIT = 25 * 32 + 8, ARROW = 0xAC, WALL = 10, WALL_TOP = 21, WALL_END = 27, BALANCER_ROW = 24, BALANCER_COL = 15, BALANCER_TO_ROW = 22, BALANCER_TO_COL = 16 };
/* the 2 x 2 cells' palette at row, col (both even) */
static void color(int row, int col, int pal)
{
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    const int at = 0x3C0 + row / 4 * 8 + col / 4, shift = (row & 2) * 2 + (col & 2);
    if (!ci || len < 0x400) return;
    const uint8_t v = (uint8_t)((ci[at] & ~(3 << shift)) | pal << shift);
    if (v != ci[at]) cyc_mod_ciram_upload((size_t)at, &v, 1);
}
static uint8_t s_pending, s_lit, s_drawn;             /* the menu is being built: waits until it is drawn; the cursor is in the row (counts down) */
static void light(int on) { for (int k = 0; k < K_ITEM + 2; ++k) color(k_place[k].row, k_place[k].col, on && k == s_equip ? 2 : 0); }
static void draw_box(void)
{
    const int seat = mm6_coop_seat();
    for (int k = 0; k < K_ITEM + 2; ++k) {
        const int at = k_place[k].row * 32 + k_place[k].col, t = k >= K_ITEM ? ICON_ITEM + 4 * (k - K_ITEM) : ICON_W + 4 * (k - 1), n = count(seat, k);
        const int there = k < K_ITEM || n || k == s_equip;
        const uint8_t top[2] = {(uint8_t)(!there ? 0 : k ? t : 0x4E), (uint8_t)(!there ? 0 : k ? t + 1 : 0x4F)};
        const uint8_t bot[2] = {(uint8_t)(!there ? 0 : k ? t + 2 : 0x5E), (uint8_t)(!there ? 0 : k ? t + 3 : 0x5F)};
        const uint8_t digits[2] = {(uint8_t)(there ? 1 : 0), (uint8_t)(there ? 1 + n : 0)}, arrow = k == s_equip ? ARROW : 0;
        put(at, top, 2); put(at + 32, bot, 2); put(at + 34, digits, 2); put(at + 31, &arrow, 1);
    }
    const uint8_t none = 0;
    put(E_DIGIT, &none, 1);
}
void mm6_tanks_menu_box(void) { draw_box(); }
static void open_room(const uint8_t *ci)     /* the line between the two boxes goes; MM6's Energy Balancer goes up, over the M-tank */
{
    static const uint8_t none = 0, top = 0x1A, bottom = 0x15;
    for (int r = WALL_TOP; r <= WALL_END; ++r) put(r * 32 + WALL, r == WALL_TOP ? &top : r == WALL_END ? &bottom : &none, 1);
    color(22, WALL, 0); color(24, WALL, 0);
    for (int r = 0; r < 2; ++r) {
        const int from = (BALANCER_ROW + r) * 32 + BALANCER_COL;
        const uint8_t t[2] = {ci[from], ci[from + 1]}, z[2] = {0, 0};
        if (!t[0] && !t[1]) continue;
        put((BALANCER_TO_ROW + r) * 32 + BALANCER_TO_COL, t, 2);
        put(from, z, 2);
        color(BALANCER_TO_ROW, BALANCER_TO_COL, ci[0x3F3] >> 2 & 3);      /* (its own, that of cols 14-15) */
    }
}
/* the menu's E-tank icon (BG $4E $4F / $5E $5F) with the W / M plate -> BG $A4-$AB */
static void build_icons(void)
{
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!chr || len < 0x1000) return;
    static const uint8_t src[4] = {0x4E, 0x4F, 0x5E, 0x5F};
    uint8_t px[16][16];
    for (int q = 0; q < 4; ++q)
        for (int y = 0; y < 8; ++y)
            for (int x = 0; x < 8; ++x) {
                const uint8_t *t = chr + src[q] * 16;
                px[(q >> 1) * 8 + y][(q & 1) * 8 + x] = (uint8_t)((t[y] >> (7 - x) & 1) | (t[8 + y] >> (7 - x) & 1) << 1);
            }
    for (int k = 0; k < 2; ++k) {
        uint8_t p[16][16];
        memcpy(p, px, sizeof p);
        for (int y = 0; y < 8; ++y)
            for (int x = 0; x < 8; ++x) p[4 + y][4 + x] = (k_glyph[k][y] >> (7 - x) & 1) ? 0 : 2;   /* black = BG colour 0 */
        for (int q = 0; q < 4; ++q)
            for (int y = 0; y < 8; ++y) {
                uint8_t lo = 0, hi = 0;
                for (int x = 0; x < 8; ++x) {
                    int v = p[(q >> 1) * 8 + y][(q & 1) * 8 + x];
                    lo |= (uint8_t)((v & 1) << (7 - x)); hi |= (uint8_t)((v >> 1 & 1) << (7 - x));
                }
                uint16_t a = (uint16_t)((ICON_W + 4 * k + q) * 16 + y);
                cyc_mod_chr_poke(a, lo); cyc_mod_chr_poke((uint16_t)(a + 8), hi);
            }
    }
}
/* 38:9363 (JSR CA89): the menu is built, still black, part of it (the balancer, list $46) still in MM6's VRAM queue */
static int on_menu_built(uint16_t addr)
{
    (void)addr;
    if (menu_ok() && !cyc_mod_isolated()) { s_pending = 2; s_lit = s_drawn = 0; }
    return 0;
}
/* 3E:C5F6 (wait A frames): CA89's second step starts. The first step's 4 frames at fade level $50 (black) flushed the queue, and
 * the screen is still black ($48 = $40): the row goes in now. */
static int on_menu_dark(uint16_t addr)
{
    (void)addr;
    if (!s_pending || cyc_mod_isolated() || !menu_ok() || --s_pending) return 0;
    static int qa_done;
    const char *qa = getenv("MM6_TANKS");                          /* QA: "W,M" counts at the first menu */
    if (qa && !qa_done) { int w = 0, m = 0; sscanf(qa, "%d,%d", &w, &m); mm6_tanks_set_counts(w, m); qa_done = 1; }
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    if (!ci || len < 0x400) return 0;
    build_icons();
    if (mm6_shop_ready()) {
        uint8_t pal[4];
        for (int i = 0; i < 4; ++i) pal[i] = R(0x0360 + i);
        for (int i = 0; i < 2; ++i) mm6_shop_item_icon(i, (uint8_t)(ICON_ITEM + 4 * i), pal);
    }
    static const uint8_t arrow[8] = {0x00, 0x20, 0x30, 0x38, 0x30, 0x20, 0x00, 0x00};
    for (int y = 0; y < 8; ++y) { cyc_mod_chr_poke((uint16_t)(ARROW * 16 + y), arrow[y]); cyc_mod_chr_poke((uint16_t)(ARROW * 16 + 8 + y), 0); }
    open_room(ci);
    draw_box();
    s_drawn = 1;
    return 0;
}
/* 38:9521: a press in the tank row (A not taken here falls to MM6's E-tank) */
static int on_menu_press(uint16_t addr)
{
    (void)addr;
    if (!menu_ok() || cyc_mod_isolated()) return 0;
    int b = R(0x42);
    if (s_r.active) { W(0x42, 0); return 0; }
    if (b & 3) {                                                    /* bit 0 Right, bit 1 Left */
        do s_equip = (uint8_t)((s_equip + (b & 1 ? 1 : K_ITEM + 1)) % (K_ITEM + 2));
        while (s_equip >= K_ITEM && !count(0, s_equip));
        draw_box(); light(1);
        W(0xDC, 0x32); W(0x42, 0);
        return 0;
    }
    if (!(b & 0x80) || s_equip == K_E) return 0;
    if (s_equip >= K_ITEM) {
        W(0x42, 0);
        W(0xDC, mm6_shop_item_use(s_equip - K_ITEM) ? 0x33 : 0x38);
        draw_box();
        return 0;
    }
    W(0x42, 0);
    const int seat = mm6_coop_seat();
    if (s_equip == K_W) {
        if (count(seat, K_W) && mm6_weapons_fill_begin()) return 1;
        W(0xDC, 0x38);
        return 0;
    }
    if (!count(seat, s_equip) || !step(s_equip, seat, 0, 1)) { W(0xDC, 0x38); return 0; }
    start(s_equip, seat, 1, 0);
    draw_box();
    return 0;
}
void mm6_tanks_fill(int cell) { start(K_W, mm6_coop_seat(), 1, cell); draw_box(); }
/* 38:9512: the tank row's wait loop, every frame */
static int on_menu_wait(uint16_t addr)
{
    (void)addr;
    if (!cyc_mod_isolated()) mm6_weapons_fill_end();
    if (s_on && !s_r.active && !cyc_mod_isolated()) mm6_weapons_menu_select();
    if (menu_ok() && !cyc_mod_isolated() && !mm6_options_open()) { light(1); s_lit = 2; }   /* (MM6's own list, 9509, lights the E-tank) */
    if (!s_on || !s_r.active || !s_r.menu || cyc_mod_isolated()) return 0;
    W(0x42, 0);
    if (!tick(menu_bars) && s_r.kind != K_W) W(0x42, 0x04);          /* done: Down -> forms ($32), as 956F */
    return 0;
}

/* ---- play: the Use-tank button and the freeze ----------------------------------- */
void mm6_tanks_button(int seat)
{
    if (!s_on || s_r.active) return;
    int kind = s_equip, target = kind == K_W ? rd(seat, 0x0699) : 0;
    if (kind >= K_ITEM) { W(0xDC, mm6_shop_item_use(kind - K_ITEM) ? 0x33 : 0x38); return; }
    if (target > 0xFF - 0x88) target = 0;
    if (!count(seat, kind) || !step(kind, seat, target, 1)) { W(0xDC, 0x38); return; }
    start(kind, seat, 0, target);
}
/* 3F:E41C from the stage loop (JSR at 3E:CD56): handled (no object runs) while a refill runs */
static int on_freeze(uint16_t addr)
{
    (void)addr;
    if (!s_on || !s_r.active || s_r.menu || cyc_mod_isolated()) return 0;
    CycModRegs r; cyc_mod_regs(&r);
    if (R(0x0101 + r.s) != 0x58 || R(0x0102 + r.s) != 0xCD) return 0;
    return tick(NULL);
}

/* ---- sprites ---------------------------------------------------------------------- */
static void oam(int x, int y, int tile, int attr)
{
    int i = R(0x8C);
    if (i >= 0xFC) return;
    W(0x0200 + i, y); W(0x0201 + i, tile); W(0x0202 + i, attr); W(0x0203 + i, x);
    W(0x8C, i + 4);
}
/* the letter's x in the console's picture; a tank beside it (a wide picture's sides) is no reason to show one 256 px away */
static int plate_x(int s) { return (R(0x046F + s) << 8 | R(O_X + s)) - (R(0x57) << 8 | R(0x56)) - 4; }
static int in_console(int x) { return x >= 0 && x <= 251; }
/* 3F:E1E1, before MM6 draws the objects (and advances their animation) */
static int on_sprites(uint16_t addr)
{
    (void)addr;
    if (!s_on || cyc_mod_isolated()) return 0;
    remove_collected();
    if (alive(K_W) < 0 && alive(K_M) < 0) return 0;
    int pair = (R(0xF3) >> 3 & 1) * 2;
    for (int s = 8; s <= 0x15; ++s) {
        int k = kind_of(s), f = R(O_FLAGS + s);
        if (k < 0 || (f & 2)) continue;
        W(O_PAIR + s, pair); W(O_TIMER + s, 2);                     /* E221 counts it to 1: no advance */
        if (k == K_E || k > K_M || pair || (f & 1) || R(O_YPAGE + s)) continue;
        const int x = plate_x(s), y = (R(O_Y + s) - R(0xF9)) & 0xFF;   /* as E257 / E2A9 */
        if (!in_console(x) || y < 4 || y - 4 >= 0xEF) continue;
        oam(x, y - 4, PLATE, 0);
    }
    return 0;
}
/* the plate of kind (1 W, 2 M) as a sprite tile: colour 1 letter on colour 2 */
static void plate(int kind, uint8_t t[16])
{
    for (int y = 0; y < 8; ++y) { t[y] = k_glyph[kind - 1][y]; t[8 + y] = (uint8_t)~k_glyph[kind - 1][y]; }
}
/* A W- and an M-tank at once: there is one tile, and it has the W. For the picture (mm6_sprites_item): the letter at x, y of the sprites is
 * the nearest tank's; its tile, where that is the M. */
int mm6_tanks_aside(int s, Mm6Aside *a, uint8_t t[16])
{
    const int k = s_on ? kind_of(s) : -1, x = plate_x(s), y = (R(O_Y + s) - R(0xF9)) & 0xFF;
    if ((k != K_W && k != K_M) || R(0xF3) >> 3 & 1 || R(O_FLAGS + s) & 3 || R(O_YPAGE + s) || in_console(x) || y < 4 || y - 4 >= 0xEF) return 0;
    *a = (Mm6Aside){x + (R(0x57) << 8 | R(0x56)), y - 4, PLATE, 0};
    plate(k, t);
    return 1;
}
int mm6_tanks_two_letters(void) { return s_on && alive(K_W) >= 0 && alive(K_M) >= 0; }
const uint8_t *mm6_tanks_letter(int x, int y)
{
    static uint8_t t[16];
    int best = 1 << 16, kind = K_W;
    if (!mm6_tanks_two_letters()) return NULL;
    for (int s = 8; s <= 0x15; ++s) {
        const int k = kind_of(s), dx = (int8_t)(R(O_X + s) - R(0xF7) - 4 - x), dy = (int8_t)(R(O_Y + s) - R(0xF9) - 4 - y);
        if ((k == K_W || k == K_M) && !(R(O_FLAGS + s) & 2) && dx * dx + dy * dy < best) { best = dx * dx + dy * dy; kind = k; }
    }
    if (kind != K_M) return NULL;
    plate(K_M, t);
    return t;
}
/* a sprite tile (the plate: $9E) as the stage's gfxset $01 (C95C descriptor at 37:8004) loads it */
int mm6_tanks_common_tile(int tile, uint8_t t[16])
{
    unsigned d = 0x8000 + 4 * 1;
    unsigned cnt = mm6_controls_prg(0x37, d) * 16, dest = mm6_controls_prg(0x37, d + 1) * 16;
    unsigned low = mm6_controls_prg(0x37, d + 2), flags = mm6_controls_prg(0x37, d + 3);
    dest |= (flags & 128) << 5;
    unsigned at = 0x1000 + (unsigned)tile * 16;
    if (at < dest || at + 16 > dest + cnt) return 0;
    size_t src = (size_t)((flags & 126) >> 1) * 8192 + (low | ((flags & 1) << 8)) * 16 + (at - dest);
    for (int i = 0; i < 16; ++i) t[i] = (uint8_t)mm6_controls_prg((unsigned)(src / 8192), 0x8000 + (unsigned)((src + i) % 8192));
    return 1;
}
static int body(uint8_t t[16]) { return mm6_tanks_common_tile(PLATE, t); }
void mm6_tanks_frame(void)
{
    if (!s_on || cyc_mod_isolated()) return;
    send_back();
    if (s_lit && !mm6_options_open() && !--s_lit) light(0);         /* the cursor has left the row */
    size_t len = 0;
    const uint8_t *ci = s_drawn ? cyc_ppu_ciram(&len) : NULL;
    if (s_drawn && !mm6_weapons_menu_open()) s_drawn = 0;
    else if (ci && len >= 0x400 && ci[E_DIGIT] && !mm6_options_open()) draw_box();      /* (MM6 wrote a new count of E-tanks) */
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!chr || len < 0x2000) return;
    const uint8_t *cur = chr + 0x1000 + PLATE * 16;
    int s = alive(K_W), kind = K_W;
    if (s < 0) { s = alive(K_M); kind = K_M; }
    uint8_t want[16], pw[16], pm[16];
    plate(K_W, pw); plate(K_M, pm);
    if (s >= 0 && R(O_PAIR + s) == 0) plate(kind, want);
    else if (s >= 0 || !memcmp(cur, pw, 16) || !memcmp(cur, pm, 16)) { if (!body(want)) return; }
    else return;
    if (!memcmp(cur, want, 16)) return;
    for (int i = 0; i < 16; ++i) cyc_mod_chr_poke((uint16_t)(0x1000 + PLATE * 16 + i), want[i]);
}

/* ---- the Wire and the Balloon take him back (issue 77) -------------------------------- */
/* MM4 (3B:$BC66, player state $11 3C:$8775, fixed $C835): the weapon jingle, he stands for 255 frames ($0148) and cannot be hurt
 * (contact 3A:$81BB: states from 6 on), beams out, and the stage starts again at checkpoint 1 ($1F = 1, whatever it was) with no
 * life lost. Here MM6's own beam-out, and its $F0 = 1 (won) becomes 2 (start again at page $0684; the life is taken before, at
 * 38:8E8A, so none is). Kept in the stage's RAM: a savestate goes on with it. */
enum { BACK_ID = 11, BACK_ST = 12, BACK_N = 13 };                                 /* en_stage_ram() bytes (Pharaoh Man's and Dive Man's use 0-6) */
enum { BACK_NONE, BACK_POSE, BACK_OUT };
static void send_back(void)
{
    const int k = mm6_crossover_current();
    if ((k != 19 && k != 22) || R(0x51)) return;
    uint8_t *r = en_stage_ram();
    if (r[BACK_ST] == BACK_NONE) return;
    const int over = R(0xF0);
    if (over || R(O_TYPE) != 4) {
        if (over == 1 && r[BACK_ST] == BACK_OUT) {
            const M4Layout *L = mm6x4_layout(k - 16);
            const int id = r[BACK_ID] & 0x7F;
            W(0xF0, 2);
            mm6_endnes_go_on();                                     /* [EN] Endless: on to the next piece (a restart would end the run) */
            W(0x0650 + (id >> 3), R(0x0650 + (id >> 3)) & ~mm6_controls_prg(0x3E, 0xDFB1 + (id & 7)));   /* MM6's own mark (3F:ED21): it comes back */
            if (L && L->cp_start[0] > 0) { W(0x0684, L->cp_start[0]); W(0x0685, 0); W(0x0686, 0); }
            if (en_trace()) fprintf(stderr, "[tanks] sent back to page %d, lives %d\n", R(0x0684), R(0xA9));
        }
        r[BACK_ST] = BACK_NONE;
        return;
    }
    W(0xA2, 2);                                                     /* no contact; shown (MM6 blinks by bit 1 after it took one off) */
    if (r[BACK_ST] == BACK_OUT) return;
    b2w_lock_input(1);
    if (r[BACK_N]) { --r[BACK_N]; return; }
    if (R(0x94) == 7) return;                                       /* standing first */
    b2w_lock_input(0);
    const int air = R(0x05C8) != 0 || R(0x05B1) != 0 || R(0x94) > 2;
    W(0x060D, 0); W(0x0624, 0); W(0x05DF, 0); W(0x05F6, 0); W(0x05B1, 0); W(0x05C8, 0);
    W(0x0441, 0x38); W(0x0413, 0x92); W(0x042A, air ? 0x08 : 0x3A);   /* MM6's teleport out on slot 0 (as mm6_boss4w.c) */
    mm6_coop_lead();
    r[BACK_ST] = BACK_OUT;
}

/* ---- pickups and drops -------------------------------------------------------------- */
/* 3B:93D7 (LDA $06A1 / CMP #9 / BEQ / INC): X = the tank's slot */
static int on_pickup(uint16_t addr)
{
    (void)addr;
    if (!s_on || cyc_mod_isolated()) return 0;
    CycModRegs r; cyc_mod_regs(&r);
    int k = kind_of(r.x), key = key_of(r.x);
    if (key >= 0 && !got(key) && s_ngot < MM6_TANKS_GOT_MAX) s_got[s_ngot++] = (uint16_t)key;
    if (k < K_W) return 0;
    W(0x06A1, R(0x06A1) - 1);                                       /* MM6's INC puts it back (never 10 here) */
    if (k == MM6_TANK_BALLOON || k == MM6_TANK_WIRE) {
        mm6_weapons_grant(k == MM6_TANK_WIRE ? 31 : 32);
        en_stage_ram()[BACK_ID] = R(O_LIST + r.x); en_stage_ram()[BACK_ST] = BACK_POSE; en_stage_ram()[BACK_N] = 255;
        if (mm6_music_fx(4, 0x3A)) W(0xDC, 0xFF);                    /* MM4's jingle, not MM6's $2F */
        return 0;
    }
    if (k >= MM6_TANK_SCREW_S) {
        mm6_shop_add_screws(k == MM6_TANK_SCREW_L ? 20 : 2);
        const int m10 = mm6x_is_mm10(mm6_crossover_current()) && mm6_music10_ready();   /* [MM10] its own in its stages */
        if (m10 ? mm6_music10_sfx(SE10_GET_SCREW) : mm6_music9_sfx(SE9_GET_SCREW)) W(0xDC, 0xFF);   /* not MM6's $2F, asked for just before */
        return 0;
    }
    uint8_t *c = count_of(k);
    if (*c < 9) ++*c;
    return 0;
}
/* A tank among an enemy's drops: 12 in n a W-tank, 8 an E-tank (2/3 of W), 3 an M-tank (1/4 of W). The $03FC value
 * for the E-tank object, 0 = no tank.
 * Mixes $DF, $E0 and the frame count. Not $E1 / $E2: MM6's random routine (3E:C88D) uses $E1 as scratch, which
 * leaves $E2 at 0 and $E1 one of 4 values. Never a W- and an M-tank at once (one plate tile). */
unsigned mm6_tanks_random(void)
{
    return (((uint32_t)R(0xDF) << 16 | (uint32_t)R(0xE0) << 8 | R(0xF3)) * 0x9E3779B1u) >> 16;
}
int mm6_tanks_drop_roll(int n)
{
    if (!s_on || cyc_mod_isolated()) return 0;
    unsigned r = mm6_tanks_random() % (unsigned)n;
    int plate_free = !mm6_shop_plate_busy();                        /* Eddie's */
    if (r < 12) return plate_free && alive(K_M) < 0 ? MM6_TANKS_DROP_W : 0;
    if (r < 20) return MM6_TANKS_DROP_E;
    return r < 23 && plate_free && alive(K_W) < 0 ? MM6_TANKS_DROP_M : 0;
}
/* 30:8208 (JSR CB28 $41, Y = the item type an enemy drops, $8F = its slot).
 * 30:81F0 drops an item when RNG $DF <= $1F (1 in 8 kills) and 8201 picks it by
 * weight (30:8214): the 1-up ($37) is 16/256 of drops, 1 in 128 kills, and stays
 * so. Of the others (15/128 of kills) 12 in 540 become a W-tank (1 in 384
 * kills), 8 an E-tank (1 in 576) and 3 an M-tank (1 in 1536). */
#define ONE_UP 0x37
static int on_drop(uint16_t addr)
{
    (void)addr;
    if (!s_on || cyc_mod_isolated()) return 0;
    CycModRegs r; cyc_mod_regs(&r);
    int list = r.y == ONE_UP || r.y == ETANK ? 0 : mm6_tanks_drop_roll(540);   /* ETANK: mm6_shop.c's screw comes through here too */
    if (!list) return 0;
    W(O_LIST + R(0x8F), list);
    r.y = ETANK;
    cyc_mod_set_regs(&r);
    return 0;
}

/* ---- savestate ------------------------------------------------------------------------ */
/* 11 bytes, or (newer) + the collected count and 2 bytes per key */
#define SS_LEN 11
static int ss_get(uint8_t *out, int cap)
{
    if (cap < SS_LEN + 1 + 2 * s_ngot) return -1;
    out[11] = s_ngot;
    for (int i = 0; i < s_ngot; ++i) { out[12 + 2 * i] = (uint8_t)s_got[i]; out[13 + 2 * i] = (uint8_t)(s_got[i] >> 8); }
    out[0] = 'T'; out[1] = 1; out[2] = s_w; out[3] = s_m; out[4] = s_equip;
    out[5] = s_r.active; out[6] = s_r.kind; out[7] = s_r.menu; out[8] = s_r.seat; out[9] = s_r.target; out[10] = s_r.clock;
    return SS_LEN + 1 + 2 * s_ngot;
}
static int ss_valid(const uint8_t *in, int len)
{
    return !len || (in && (len == SS_LEN || (len > SS_LEN && in[11] <= MM6_TANKS_GOT_MAX && len == SS_LEN + 1 + 2 * in[11])) && in[0] == 'T' && in[1] == 1 && in[2] <= 9 && in[3] <= 9 && in[4] <= K_ITEM + 1 &&
                    in[5] <= 1 && in[6] <= 2 && in[7] <= 1 && in[8] <= 1 && in[10] <= 3);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&s_r, 0, sizeof s_r); s_w = s_m = s_equip = 0; s_ngot = 0;
    if (!len) return 1;
    if (len > SS_LEN) { s_ngot = in[11]; for (int i = 0; i < s_ngot; ++i) s_got[i] = (uint16_t)(in[12 + 2 * i] | in[13 + 2 * i] << 8); }
    s_w = in[2]; s_m = in[3]; s_equip = in[4];
    s_r.active = in[5]; s_r.kind = in[6]; s_r.menu = in[7]; s_r.seat = in[8]; s_r.target = in[9]; s_r.clock = in[10];
    return 1;
}

static const char *const k_hooks[] = {"mm6.tank.menu-built", "mm6.tank.menu-dark", "mm6.tank.menu-press", "mm6.tank.menu-wait", "mm6.tank.freeze",
                                      "mm6.tank.sprites", "mm6.tank.pickup", "mm6.tank.drop"};
void mm6_tanks_enable(int on)
{
    s_on = on != 0;
    s_w = s_m = s_equip = 0; s_ngot = 0;
    memset(&s_r, 0, sizeof s_r);
    for (unsigned i = 0; i < sizeof k_hooks / sizeof k_hooks[0]; ++i) nes_mod_set_function_hook_enabled(k_hooks[i], s_on);
}
void mm6_tanks_register(void)
{
    nes_mod_register_function_entry_plugin("mm6.tank.menu-built", 0x9363, on_menu_built);
    nes_mod_register_function_entry_plugin("mm6.tank.menu-dark", 0xC5F6, on_menu_dark);
    MM6_KEEP("tank.pending", s_pending); MM6_KEEP("tank.lit", s_lit); MM6_KEEP("tank.drawn", s_drawn);
    nes_mod_register_function_entry_plugin("mm6.tank.menu-press", 0x9521, on_menu_press);
    nes_mod_register_function_entry_plugin("mm6.tank.menu-wait", 0x9512, on_menu_wait);
    nes_mod_register_function_entry_plugin("mm6.tank.freeze", 0xE41C, on_freeze);
    nes_mod_register_function_entry_plugin("mm6.tank.sprites", 0xE1E1, on_sprites);
    nes_mod_register_function_entry_plugin("mm6.tank.pickup", 0x93D7, on_pickup);
    nes_mod_register_function_entry_plugin("mm6.tank.drop", 0x8208, on_drop);
    nes_mod_register_savestate_hook("mm6.tanks", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.tanks", ss_valid);
}

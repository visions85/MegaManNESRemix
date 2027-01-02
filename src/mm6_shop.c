/* [MM9] Mega Man 9's item shop, its screws, and what the shop sells.
 *
 * Data: the player's own MM9 (WiiWare, USA) files: shp.bin (the shop's picture: a 32x28 map of 4bpp tiles), and
 * obj_dat.bin / obj_fnt.bin (mm6_enemies9x.c) for the icons (sprite set $39), Mega Man ($38), Roll ($3C), the screws
 * ($01), Eddie ($10A) and Beat ($10B). Without them there is no shop and no screw. Numbers here are MM9's (DOL):
 * prices u8[10] at $80273F5C, limits 80092CC4, purchase 80092D98, screws 800B5B84 (small 2, large 20, at most 999),
 * drops 800406E4 (an ordinary enemy: a small screw in 24 of 256 kills). The texts are ours.
 *
 * Screws are MM6's E-tank object with two more kinds (mm6_tanks.c: placed ones come back with each visit, as in MM9,
 * dropped ones time out). In every stage a kill that MM6 leaves without an item (7/8) drops a small screw with
 * 24/224, which makes MM9's 24/256 of all kills; MM6's own items stay as frequent as they were. 3 of these 24 are big ones: as often as
 * MM6 leaves a large life energy (24 of 256 in 1/8 of the kills, 30:8214; issue 106. MM9's enemies drop none). Enemies whose death has no item
 * roll at all (big explosions, falling apart, mid-bosses: big_kill below, en_screw in mm6_enemies.c) have MM9's 24/256 too, and
 * still nothing else (user, 2026-12-26: every enemy can drop screws, at this rate).
 *
 * The shop: B on the stage select. The select's loop goes on underneath (mm6_select.c hands every press over).
 *
 * Items. 1-UP, energy tank, M-tank, W-tank (not in MM9; user, 2026-12-21): MM6's counters and mm6_tanks.c's. Energy and M-tanks stop at 9, as every tank
 * here (user, 2026-12-21; MM9: 9 energy tanks, 1 M-tank). Energy Balancer: MM6's own ($0696). Eddie call and guard power up
 * are used from the pause menu's tank box (or with the Use-tank button), Beat call and shock guard by themselves:
 * - Eddie (state 800C1A3C): beams down beside Mega Man, throws one item (weights below) and leaves;
 * - guard power up: half damage (38:8F80) until the stage select;
 * - Beat (800AE350): at 38:8EF7, where MM6 would let him fall out of the picture: up at 1 px/f (.75 with MM9's
 *   gravity) for at least 40 frames and until clear of the terrain, then 200 frames steered with the pad; jump lets go;
 * - shock guard: where MM6's spike handlers kill (38:8A89 floor, 38:8AFF the others, $A2 = 0): the hit is taken off,
 *   and he blinks for two seconds (MM6 does not hurt a blinking Mega Man on spikes);
 * - costume and hairstyle: the looks of Roll and Mega Man in the shop.
 *
 * Sprites in play use tiles $99-$9D (the word READY, shown only before a stage starts) and for Eddie $9E (the E-tank's
 * blink): put in at the frame end (after the picture, before the next OAM DMA), taken out when nothing needs them.
 * State: savestate record "mm6.shop"; progress in the save file (version 17). */
#include "mm6_versions.h"
#include "mm6_lang.h"
#include "mm6_words.h"
#include "mm6_rm7fc.h"
#include "mm6_shop.h"
#include "mm6_net.h"
#include "mm6_stats.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_enemies9x.h"
#include "mm6_music.h"
#include "mm6_music9.h"
#include "mm6_proto.h"
#include "mm6_bass.h"
#include "mm6_zero.h"
#include "mm6_save.h"
#include "mm6_select.h"
#include "mm6_tanks.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include "mm6_keep.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#undef R
#undef W
#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
enum { PAD_A = 0x80, PAD_B = 0x40, PAD_UP = 8, PAD_DOWN = 4, PAD_LEFT = 2, PAD_RIGHT = 1 };
enum { SFX_CURSOR = 0x32, SFX_OK = 0x33, SFX_ERROR = 0x38, SFX_ITEM = 0x2F, SFX_BEAM = 0x2A };
/* the shop's own sounds: MM9's, MM6's without its sound file */
static void sfx(int mm9, int mm6) { if (!mm6_music9_sfx(mm9)) cyc_mod_poke(0xDC, (uint8_t)mm6); }
enum { LIVES = 0xA9, ETANKS = 0x06A1, BALANCER = 0x0696, HP = 0x03E5, BLINK = 0xA2,
       P_XPAGE = 0x046F, P_X = 0x0486, P_YPAGE = 0x04B4, P_Y = 0x04CB, P_VYSUB = 0x05B1, P_VY = 0x05C8,
       PAL_BUF = 0x0360, PAL_DIRTY = 0x46, OAM = 0x0200 };
enum { SET_SCREW = 0x01, SET_MEGA = 0x38, SET_ICON = 0x39, SET_ROLL = 0x3C, SET_EDDIE = 0x10A, SET_BEAT = 0x10B, SET_ICON10 = MM6_EN9X_SET10 | 0x7F };
/* what is his for good: S.own.has; in use: S.own.on (the characters only has) */
enum { F_COSTUME = MM6_SHOP_COSTUME, F_HAIR = MM6_SHOP_HAIR, F_SHIELD = MM6_SHOP_SHIELD, F_STEP = MM6_SHOP_STEP, F_BLUE = MM6_SHOP_BLUE,
       F_CHARGER = MM6_SHOP_CHARGER, F_PROTO = MM6_SHOP_PROTO, F_BASS = MM6_SHOP_BASS, F_JUMP = MM6_SHOP_JUMP, F_ARM = MM6_SHOP_ARM, F_KEEP = MM6_SHOP_KEEP, F_ZERO = MM6_SHOP_ZERO,
       F_ON = 63 | F_JUMP | F_ARM | F_KEEP };
enum { I_1UP, I_ETANK, I_MTANK, I_WTANK, I_EDDIE, I_BEAT, I_BALANCER, I_GUARD, I_SHOCK, I_SHIELD, I_STEP, I_COSTUME, I_HAIR,
       I_CHARGER, I_BLUE, I_PROTO, I_BASS, I_JUMP, I_ARM, I_KEEP, I_ZERO, ITEMS };
enum { SCREWS_MAX = 999, TANKS_MAX = 9, CHARGE_FULL = 28 };

static const struct { uint16_t price; uint8_t icon; const char *name, *what[2]; } k_item[ITEMS] = {
    {20, 2, "1-UP", {"ONE MORE LIFE.", ""}},
    {30, 0, "ENERGY TANK", {"FILLS THE LIFE ENERGY.", "KEPT UNTIL USED."}},
    {50, 1, "MYSTERY TANK", {"FILLS LIFE AND EVERY WEAPON.", "KEPT UNTIL USED."}},
    {30, 0, "WEAPON TANK", {"FILLS ONE WEAPON.", "KEPT UNTIL USED."}},   /* not in MM9 (user): the E's icon with a W */
    {50, 3, "EDDIE CALL", {"EDDIE BRINGS AN ITEM.", "USE IT FROM THE TANK BOX."}},
    {50, 4, "BEAT CALL", {"BEAT CATCHES YOU WHEN YOU", "FALL INTO A HOLE. ONE USE."}},
    {100, 5, "ENERGY BALANCER", {"WEAPON ENERGY GOES TO THE", "WEAPON THAT NEEDS IT MOST."}},
    {100, 9, "GUARD POWER UP", {"HALF DAMAGE FOR ONE STAGE.", "USE IT FROM THE TANK BOX."}},
    {50, 8, "SHOCK GUARD", {"TAKES ONE HIT FROM SPIKES", "FOR YOU."}},
    {300, 0, "POWER SHIELD", {"NO PUSH BACK WHEN YOU ARE", "HIT. YOURS FOR GOOD."}},   /* [MM8] both Mega Man 8's (user); prices the user's; our icons (k_own_icon) */
    {300, 0, "STEP BOOSTER", {"YOU CLIMB LADDERS TWICE AS", "FAST. YOURS FOR GOOD."}},
    {200, 13, "COSTUME", {"NEW CLOTHES FOR ROLL.", ""}},
    {20, 14, "BOOK OF HAIRSTYLES", {"A LOOK WITHOUT THE HELMET.", "WORN IN EVERY STAGE."}},
    {200, 0, "TANK CHARGER", {"HEALTH YOU DO NOT NEED", "FILLS A NEW ENERGY TANK."}},      /* the user's (2026-12-22), no game's */
    {20, 14, "BLUE HAIR", {"NO HELMET AND BLUE HAIR.", "WORN IN EVERY STAGE."}},
    {300, 0, "PROTO MAN", {"PLAY AS HIM. PICK HIM WHEN", "YOU START OR CONTINUE."}},
    {300, 0, "BASS", {"PLAY AS HIM. PICK HIM WHEN", "YOU START OR CONTINUE."}},
    {400, 0, "DOUBLE JUMP", {"JUMP ONCE MORE IN THE AIR.", "YOURS FOR GOOD."}},   /* Bass's shop only (user, 2026-12-26; mm6_bass.c) */
    {800, 0, "HOMING ARM", {"THE ARM OF THE SUPER", "ADAPTER FINDS ENEMIES."}},   /* [S.ADAPT] not in Bass's (user, 2026-12-29; mm6_adapt.c) */
    {400, 0, "CHARGE KEEPER", {"A HIT DOES NOT TAKE YOUR", "CHARGE. YOURS FOR GOOD."}},   /* no game's: a player's wish (F9 report 657c98; user, 2027-01-01). Not in Bass's: his buster has no charge */
    {300, 0, "ZERO", {"Z-BUSTER AND Z-SABER.", "PICK HIM WHEN YOU START."}},   /* [ZERO] (user, 2027-01-02) */
};
/* [BASS] MM10's shop with him: lists $80678FC8 (which), $80678FB8 (screws); icon: a motion of its set $7F, or -1 the one above */
static const struct { uint8_t item; uint16_t price; int8_t icon; const char *name, *what[2]; } k_bass[] = {
    {I_1UP, 30, 0x11, NULL, {NULL, NULL}}, {I_ETANK, 40, 0, NULL, {NULL, NULL}}, {I_WTANK, 40, 2, NULL, {NULL, NULL}},
    {I_MTANK, 50, 1, NULL, {NULL, NULL}},    /* not in MM10's for him (issue 150; user, 2027-01-02) */
    {I_EDDIE, 20, 0x16, "TREBLE ITEM", {"TREBLE BRINGS AN ITEM.", "USE IT FROM THE TANK BOX."}},
    {I_BEAT, 30, 0x15, "TREBLE RESCUE", {"TREBLE CARRIES YOU WHEN YOU", "FALL INTO A HOLE. ONE USE."}},
    {I_SHOCK, 30, -1, NULL, {NULL, NULL}}, {I_BALANCER, 150, -1, NULL, {NULL, NULL}},
    {I_SHIELD, 300, -1, NULL, {NULL, NULL}}, {I_STEP, 300, -1, NULL, {NULL, NULL}},
    {I_CHARGER, 200, -1, NULL, {NULL, NULL}}, {I_JUMP, 400, -1, NULL, {NULL, NULL}}};
enum { BASS_ITEMS = sizeof k_bass / sizeof k_bass[0] };
static int for_bass(void) { return mm6_bass_selected(); }
/* two rows: what is used up, what stays his. They scroll (user, 2026-12-22): six columns are shown */
static const uint8_t k_row[2][12] = {{I_1UP, I_ETANK, I_MTANK, I_WTANK, I_EDDIE, I_BEAT, I_GUARD, I_SHOCK},
                                    {I_BALANCER, I_SHIELD, I_STEP, I_CHARGER, I_COSTUME, I_HAIR, I_BLUE, I_ARM, I_KEEP, I_PROTO, I_BASS, I_ZERO}};
static const uint8_t k_row_bass[2][12] = {{I_1UP, I_ETANK, I_MTANK, I_WTANK, I_EDDIE, I_BEAT, I_SHOCK}, {I_BALANCER, I_SHIELD, I_STEP, I_CHARGER, I_JUMP}};
static int row_len(int row) { return for_bass() ? row ? 5 : 7 : row ? 11 + (mm6_bass_ready() != 0) : 8; }
static int at_place(int row, int col) { if (!for_bass() && row & 1 && col == 10 && !mm6_bass_ready()) return I_ZERO; return (for_bass() ? k_row_bass : k_row)[row & 1][col < row_len(row & 1) ? col : 0]; }
static int bass_row(int item) { if (for_bass()) for (int i = 0; i < BASS_ITEMS; ++i) if (k_bass[i].item == item) return i; return -1; }
static int price(int item) { const int r = bass_row(item); return r >= 0 ? k_bass[r].price : k_item[item].price; }
static const char *name(int item) { const int r = bass_row(item); return r >= 0 && k_bass[r].name ? k_bass[r].name : k_item[item].name; }
static const char *what(int item, int line) { const int r = bass_row(item); return r >= 0 && k_bass[r].what[line] ? k_bass[r].what[line] : k_item[item].what[line]; }

/* ---- files ------------------------------------------------------------------- */
enum { SHP_SIZE = 7548 };
#define SHP_FNV 0x4cbb00d8u
static uint8_t *s_shp;
static int s_on;
static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static unsigned be16(const uint8_t *p) { return (unsigned)p[0] << 8 | p[1]; }
int mm6_shop_load(void)
{
    uint8_t *d = mm6_wii_file(9, SHP_SIZE, SHP_FNV, NULL);
    if (!d) { fprintf(stderr, "[shop] Mega Man 9's shp.bin was not found, or is changed: no item shop\n"); return 0; }
    mm6_net_file(SHP_FNV);
    free(s_shp);
    s_shp = d;
    return 1;
}
int mm6_shop_loaded(void) { uint32_t n; return s_shp && mm6_en9x_part(0, SET_ICON, &n) && mm6_en9x_part(1, SET_ICON, &n); }
int mm6_shop_ready(void) { return s_on && mm6_shop_loaded(); }
static int active(void) { return mm6_shop_ready() && !mm6_coop_ready() && !cyc_mod_isolated(); }   /* offline only: one Mega Man */

/* ---- sprite sets (the layout and motion formats: mm6_enemies9x.c) --------------------------- */
typedef Mm6Spr9 Spr9;
static int frame_sprites(unsigned set, int frame, Spr9 *out, int cap)
{
    uint32_t n;
    const uint8_t *d = mm6_en9x_part(0, set, &n);
    if (!d || n < 8) return 0;
    uint32_t lay = be32(d) + 4;
    if (lay + 4u * (unsigned)(frame + 1) > n) return 0;
    const uint8_t *e = d + lay + 4 * frame;
    uint32_t at = lay + be16(e);
    int k = 0;
    if (at + 6u * e[2] > n) return 0;
    for (int q = 0; q < e[2]; ++q) {
        const uint8_t *s = d + at + 6 * q;
        int w = 1 << (s[2] >> 3 & 3), h = 1 << (s[2] & 3), fx = s[2] >> 7, fy = s[2] >> 6 & 1;
        for (int c = 0; c < w * h && k < cap; ++c) {
            int cx = c % w, cy = c / w;
            out[k].tile = (int)be16(s) + c;
            out[k].x = (int8_t)s[4] + 8 * (fx ? w - 1 - cx : cx);
            out[k].y = (int8_t)s[5] + 8 * (fy ? h - 1 - cy : cy);
            out[k++].flip = (fx ? 0x40 : 0) | (fy ? 0x80 : 0);
        }
    }
    return k;
}
/* the frame of motion m at tick t; *over = a motion that stops is at its last step */
static int motion_frame(unsigned set, int m, int t, int *over)
{
    uint32_t n;
    const uint8_t *d = mm6_en9x_part(0, set, &n);
    if (over) *over = 0;
    if (!d || n < 8) return 0;
    uint32_t mot = be32(d + 4) + 4, end;
    if (mot + 2 > n) return 0;
    int count = (int)be16(d + mot) / 2;
    if (m >= count || mot + 2u * (unsigned)count > n) return 0;
    end = m + 1 < count ? mot + be16(d + mot + 2 * (m + 1)) : n;
    uint32_t p = mot + be16(d + mot + 2 * m);
    if (end > n) end = n;
    int total = 0, loop = 0, last = 0;
    for (uint32_t q = p; q + 2 <= end; q += 2) {
        if (d[q + 1] >= 0xFE) { loop = d[q + 1] == 0xFE; break; }
        total += d[q + 1]; last = d[q];
    }
    if (!total) return last;
    if (t >= total) { if (!loop) { if (over) *over = 1; return last; } t %= total; }
    for (uint32_t q = p; q + 2 <= end; q += 2) { if (t < d[q + 1]) return d[q]; t -= d[q + 1]; }
    return last;
}
int mm6_shop_frame_sprites(unsigned set, int frame, Mm6Spr9 *out, int cap) { return frame_sprites(set, frame, out, cap); }
int mm6_shop_frame_font(unsigned set, int frame)          /* [T9] the font header a frame's tiles come from (byte 3) */
{
    uint32_t n;
    const uint8_t *d = mm6_en9x_part(0, set, &n);
    if (!d || n < 8) return 0;
    uint32_t lay = be32(d) + 4;
    return lay + 4u * (unsigned)(frame + 1) <= n ? d[lay + 4 * frame + 3] : 0;
}
int mm6_shop_motion_frame(unsigned set, int motion, int tick) { return motion_frame(set, motion, tick, NULL); }
int mm6_shop_motion_over(unsigned set, int motion, int tick) { int o; (void)motion_frame(set, motion, tick, &o); return o; }
static uint32_t rgb555(unsigned v) { return (v >> 11) * 255 / 31 << 16 | (v >> 6 & 31) * 255 / 31 << 8 | (v >> 1 & 31) * 255 / 31; }   /* MM9's colours: 5-5-5 and a 0 bit */
static long dist(uint32_t a, uint32_t b)
{
    long r = (long)(a >> 16) - (long)(b >> 16), g = (long)(a >> 8 & 255) - (long)(b >> 8 & 255), l = (long)(a & 255) - (long)(b & 255);
    return 3 * r * r + 5 * g * g + 2 * l * l;
}
/* tile i of a sprite set as NES 2bpp in the colours pal[1-3] (pal[0] too when bg); returns the error */
static long convert(unsigned set, int i, const uint8_t pal[4], int bg, uint8_t out[16])
{
    uint32_t n;
    const uint8_t *f = mm6_en9x_part(1, set, &n);
    long err = 0;
    memset(out, 0, 16);
    if (!f || n < 20) return 0;
    const uint32_t head = be32(f) == 12 ? 12 : 20;            /* where the tiles start: 12 in a set without a palette (1: the screws) */
    uint32_t bytes = be16(f + 4) * 8u, at = head + (uint32_t)i * 32, pl = head + bytes;
    if (at + 32 > pl) return 0;
    int map[16];
    long cost[16];
    for (int c = 1; c < 16; ++c) {
        if (set != SET_ICON10 && pl + 2u * (unsigned)c + 2 > n) { map[c] = c >= 13 ? c - 12 : c & 3; cost[c] = 0; continue; }   /* no palette: NES colours */
        uint32_t v = set == SET_ICON10 ? mm6_bass_color(c) & 0xFFFFFF : rgb555(be16(f + pl + 2 * c));
        map[c] = 0; cost[c] = -1;
        for (int k = bg ? 0 : 1; k < 4; ++k) {
            long e = dist(v, mm6_select_nes_rgb(pal[k]));
            if (cost[c] < 0 || e < cost[c]) { cost[c] = e; map[c] = k; }
        }
    }
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x) {
            uint32_t b = at + (unsigned)(y * 4 + x / 2);
            int c = b < n ? f[b] >> (x & 1 ? 4 : 0) & 15 : 0;
            if (!c) continue;
            out[y] |= (uint8_t)((map[c] & 1) << (7 - x)); out[y + 8] |= (uint8_t)((map[c] >> 1) << (7 - x));
            err += cost[c] / 64;
        }
    return err;
}
static void poke_tile(int at, const uint8_t t[16]) { for (int i = 0; i < 16; ++i) cyc_mod_chr_poke((uint16_t)(at * 16 + i), t[i]); }

/* ---- state ------------------------------------------------------------------------ */
enum { M_BROWSE, M_ASK, M_SAY };
enum { SAY_WELCOME, SAY_THANKS, SAY_NO, SAY_POOR, SAY_FULL, SAY_HAVE, SAY_ON, SAY_OFF, SAY_LAST = SAY_OFF };
static const char *const k_say[] = {"TRADE YOUR SCREWS HERE.", "THANK YOU! ANYTHING ELSE?", "NO? TAKE YOUR TIME.",
                                    "YOU NEED MORE SCREWS.", "YOU CANNOT CARRY MORE.", "THAT IS YOURS ALREADY.", "NOW IT IS IN USE.", "PUT AWAY."};
enum { CHR_BYTES = 0x2000, NT_BYTES = 0x400, PAL_BYTES = 32, OAM_BYTES = 0x100 };
typedef struct {                                        /* progress: the save file */
    uint16_t screws;
    uint8_t eddie, beat, guard, shock;
    uint16_t on, has;                                   /* F_ */
    uint8_t no_balancer;                                /* MM6's balancer ($0696) is his, but put away */
    uint8_t charge;                                     /* the tank charger: units toward the next energy tank */
} Own;
typedef struct {
    uint8_t guard_on;
    uint8_t eddie, eddie_right, eddie_want;             /* step 0 = away; want: called, not come yet */
    int16_t eddie_x, eddie_y, eddie_floor, eddie_timer;
    uint8_t beat;                                       /* 0 away, 1 lifting, 2 steered, 3 leaving */
    int16_t beat_timer;
    int32_t beat_y;                                     /* 1/256 px */
    int16_t beat_x;
    uint8_t beat_lost;                                  /* frames without Mega Man's own routine (hurt, dying) */
    uint8_t beat_jump;                                  /* A was up since the rescue began */
    uint8_t dirty, last[6][16];                         /* our tiles in $99-$9E */
} Play;
static struct {
    Own own;
    Play play;
    uint8_t open, row, col, view, mode, say, roll_turn, mega_turn;   /* view: the first column shown */
    uint8_t fade, closing;                              /* frames of black left while the screen changes */
    uint16_t shown, tick, turn_tick;
    uint8_t chr[CHR_BYTES], nt[NT_BYTES], pal[PAL_BYTES], oam[OAM_BYTES];   /* the select under it */
} S;
static uint32_t s_hidden;                               /* screw slots hidden for this sprite pass */
static int s_want_set = -1, s_want_frame, s_want_small, s_want_pal, s_pass;   /* this frame's sprite pass: what $99-$9E must hold */

static int trace(void) { static int on = -1; if (on < 0) on = getenv("MM6_SHOP_TRACE") != NULL; return on; }   /* QA */
#define TRACE(...) do { if (trace()) fprintf(stderr, "[shop] " __VA_ARGS__); } while (0)
int mm6_shop_screws(void) { return mm6_save_cheat(MM6_CHEAT_SCREWS, -1) ? SCREWS_MAX : S.own.screws; }   /* (INFINITE SCREWS, issue 133: his own are kept, and there again without it) */
void mm6_shop_add_screws(int n) { mm6_stats_add(STAT_SCREWS, n); int v = S.own.screws + n; S.own.screws = (uint16_t)(v > SCREWS_MAX ? SCREWS_MAX : v); TRACE("screws %d\n", S.own.screws); }
void mm6_shop_beat_calls(void) { S.own.beat = 3; TRACE("beat calls %d\n", S.own.beat); }   /* [MM7] */
static int drop_forced(void) { static int force = -1; if (force < 0) { const char *e = getenv("MM6_SCREW_DROP"); force = !e ? 0 : atoi(e) == 2 ? MM6_TANK_SCREW_L : MM6_TANK_SCREW_S; } return force; }   /* QA: 2 big ones */
enum { DROP_ANY = 24, DROP_BIG = 3 };                    /* of 256 kills */
static int screw_of(unsigned r) { return !active() ? 0 : drop_forced() ? drop_forced() : r < DROP_BIG ? MM6_TANK_SCREW_L : r < DROP_ANY ? MM6_TANK_SCREW_S : 0; }
int mm6_shop_drop_roll(unsigned r) { return screw_of(r % 224); }
int mm6_shop_gift_roll(unsigned n, unsigned of) { return active() && (drop_forced() == MM6_TANK_SCREW_L || mm6_tanks_random() % of < n); }
void mm6_shop_save(uint8_t b[MM6_SHOP_SAVE])
{
    const Own *o = &S.own;
    b[0] = (uint8_t)o->screws; b[1] = (uint8_t)(o->screws >> 8); b[2] = (uint8_t)(o->eddie | (o->has & F_JUMP ? 2 : 0) | (o->on & F_JUMP ? 4 : 0) | (o->has & F_ARM ? 8 : 0) | (o->on & F_ARM ? 16 : 0) | (o->has & F_KEEP ? 32 : 0) | (o->on & F_KEEP ? 64 : 0) | (o->has & F_ZERO ? 128 : 0)); b[3] = o->beat; b[4] = (uint8_t)(o->guard | o->charge << 1); b[5] = o->shock;
    b[6] = (uint8_t)((o->on & 63) | o->no_balancer << 6); b[7] = (uint8_t)o->has;   /* (before 2026-12-22: b[6] = costume 1, hair 2; b[7] = 0; before 2026-12-26: b[2] = Eddie only) */
}
static int own_ok(const uint8_t *b) { return (b[0] | b[1] << 8) <= SCREWS_MAX && b[3] <= 3 && b[4] >> 1 < CHARGE_FULL && b[5] <= 3 && b[6] < 128; }
void mm6_shop_restore(const uint8_t b[MM6_SHOP_SAVE])
{
    memset(&S.own, 0, sizeof S.own);
    memset(&S.play, 0, sizeof S.play);
    /* a count past its limit becomes the limit: one bad byte must not lose the screws */
    const int n = b[0] | b[1] << 8;
#define UPTO(v, m) (uint8_t)((v) > (m) ? (m) : (v))
    S.own.screws = (uint16_t)(n > SCREWS_MAX ? SCREWS_MAX : n);
    S.own.eddie = b[2] & 1; S.own.beat = UPTO(b[3], 3); S.own.guard = b[4] & 1; S.own.shock = UPTO(b[5], 3);
    S.own.charge = UPTO(b[4] >> 1, CHARGE_FULL - 1); S.own.no_balancer = b[6] >> 6 & 1;
    S.own.on = (uint16_t)((b[6] & 63) | (b[2] & 4 ? F_JUMP : 0) | (b[2] & 16 ? F_ARM : 0) | (b[2] & 64 ? F_KEEP : 0)); S.own.has = (uint16_t)(b[7] | S.own.on | (b[2] & 2 ? F_JUMP : 0) | (b[2] & 8 ? F_ARM : 0) | (b[2] & 32 ? F_KEEP : 0) | (b[2] & 128 ? F_ZERO : 0));
#undef UPTO
}
void mm6_shop_stage_select(void)
{
    static int qa_done;
    const char *qa = getenv("MM6_SHOP");                          /* QA: screws,eddie (+ 2 the double jump his, + 4 on, + 8 the homing arm, + 16 on, + 32 the charge keeper, + 64 on),beat,guard + 2 * charge,shock,on,has */
    memset(&S.play, 0, sizeof S.play);
    if (qa && !qa_done) {
        int v[7] = {0};
        sscanf(qa, "%d,%d,%d,%d,%d,%d,%d", v, v + 1, v + 2, v + 3, v + 4, v + 5, v + 6);
        uint8_t b[MM6_SHOP_SAVE] = {(uint8_t)v[0], (uint8_t)(v[0] >> 8), (uint8_t)v[1], (uint8_t)v[2], (uint8_t)v[3], (uint8_t)v[4], (uint8_t)v[5], (uint8_t)v[6]};
        mm6_shop_restore(b);
        qa_done = 1;
    }
}

/* ---- the shop's screen ------------------------------------------------------------------ */
/* The picture's map is 32x28 (22 rows of picture); it starts two rows down, so its 16x16 colour cells stay whole.
 * BG rows: 0, 1 the picture's; 2, 3 the icons'. Colour 1 is the text: yellow on the picture, white elsewhere. */
/* The icons and their prices are in the middle of the window, which is black from (24, 32) to (232, 104) (user, 2027-01-02). That is an odd column and
 * row: an icon's colours lie over four colour cells, its price is in the last two and so white (mm6_shop_shade makes it yellow). Only the shown icons are
 * among the 256 tiles, and next to nothing is free there */
enum { TOP = 2, ICON_COL = 5, ICON_STEP = 4, SHOWN = 6, ICON_ROW = 5, ICON_ROWS = 4, SCREW_ROW = 14, SCREW_COL = 8, HAVE_COL = 15, TEXT_ROW = 26,
       FEET = (TOP + 22) * 8, ROLL_X = 80, MEGA_X = 168 };
static const uint8_t k_icon_pal[2][4] = {{0x0F, 0x30, 0x21, 0x11}, {0x0F, 0x30, 0x16, 0x1A}};
static const uint8_t k_icon_pal_bass[2][4] = {{0x0F, 0x30, 0x27, 0x00}, {0x0F, 0x30, 0x37, 0x27}};
static const uint8_t *icon_pal(int r) { return for_bass() ? k_icon_pal_bass[r] : k_icon_pal[r]; }
enum { ICON_CAP = 12 };
/* item i's icon: sprites with 0, 0 its top left corner; returns the set */
static unsigned icon_sprites(int i, Spr9 sp[ICON_CAP], int *n)
{
    const int r = bass_row(i);
    if (r >= 0 && k_bass[r].icon >= 0) {
        *n = frame_sprites(SET_ICON10, motion_frame(SET_ICON10, k_bass[r].icon, 0, NULL), sp, ICON_CAP);
        for (int q = 0; q < *n; ++q) { sp[q].x += 8; sp[q].y += 8; }
        return SET_ICON10;
    }
    *n = frame_sprites(SET_ICON, k_item[i].icon, sp, 4);
    return SET_ICON;
}
/* [MM8] our own icons, colours 1-3 of the icon's row: a shield; a boot with an arrow up; [JUMP] two arrows up */
static const char *const k_own_icon[4][16] = {
    {"                ", "  333333333333  ", " 31111111111113 ", " 31222222222213 ", " 31222211222213 ", " 31222211222213 ", " 31221111112213 ", " 31221111112213 ",
     " 31222211222213 ", " 31222211222213 ", "  312222222213  ", "  312222222213  ", "   3122222213   ", "    31222213    ", "     311113     ", "      3333      "},
    {"                ", "            1   ", "  33333    111  ", "  32223   11111 ", "  32223  1111111", "  32223    111  ", "  32223    111  ", "  32223    111  ",
     "  32223         ", "  322233333     ", "  3222222223    ", "  32222222223   ", "  32222222223   ", "  33333333333   ", "  111  111111   ", "                "},
    {"       33       ", "      3113      ", "     311113     ", "    31111113    ", "   3111331113   ", "  311133331113  ", "  31133  33113  ", "  333  33  333  ",
     "      3223      ", "     322223     ", "    32222223    ", "   3222332223   ", "  322233332223  ", "  32233  33223  ", "  333      333  ", "                "},
    {"     333333     ", "   3322222233   ", "  322222112223  ", " 32222211222223 ", " 32222112222223 ", "3222211222222223", "3222111111222223", "3222211111122223",
     "3222222112222223", "3222221122222223", " 32222112222223 ", " 32221122222223 ", "  322112222223  ", "  322222222223  ", "   3322222233   ", "     333333     "}};
static const uint8_t k_spr_pal[4][4] = {{0x0F, 0x0F, 0x21, 0x37}, {0x0F, 0x0F, 0x21, 0x11}, {0x0F, 0x0F, 0x16, 0x37}, {0x0F, 0x0F, 0x16, 0x27}};
static uint8_t s_chr_tile[128], s_icon[ITEMS][4][16], s_icon_row[ITEMS], s_slot, s_in_slot[2 * SHOWN];   /* s_slot: the shown icons' first tile; what each holds, 255 not known */
static int s_slide, s_slide_t;                          /* scrolling: the way, frames left (MM6_KEEP below) */
static uint8_t s_base[NT_BYTES];
static int s_free_tile, s_built;                        /* BG tiles in use while open (rebuilt after a savestate) */

static int glyph(char c, uint8_t g[8])
{
    static const struct { char c; uint8_t g[8]; } k_extra[] = {
        {'.', {0, 0, 0, 0, 0, 0x18, 0x18, 0}}, {',', {0, 0, 0, 0, 0, 0x18, 0x18, 0x30}}, {'!', {0x18, 0x18, 0x18, 0x18, 0, 0x18, 0x18, 0}},
        {'?', {0x3C, 0x66, 0x06, 0x1C, 0x18, 0, 0x18, 0}}, {'-', {0, 0, 0, 0x3C, 0x3C, 0, 0, 0}},
        {'<', {0x04, 0x0C, 0x1C, 0x3C, 0x1C, 0x0C, 0x04, 0}}, {'>', {0x20, 0x30, 0x38, 0x3C, 0x38, 0x30, 0x20, 0}}};
    for (unsigned i = 0; i < sizeof k_extra / sizeof k_extra[0]; ++i)
        if (k_extra[i].c == c) { memcpy(g, k_extra[i].g, 8); return 1; }
    int t = c >= '0' && c <= '9' ? 0x01 + c - '0' : c >= 'A' && c <= 'Z' ? 0x20 + c - 'A' : -1;
    if (t < 0) return 0;
    for (int y = 0; y < 8; ++y)                              /* MM6's menu letters (PRG bank $11), as mm6_options.c */
        g[y] = (uint8_t)(mm6_controls_prg(0x11, 0x9000 + 16u * (unsigned)t + (unsigned)y) | mm6_controls_prg(0x11, 0x9008 + 16u * (unsigned)t + (unsigned)y));
    return 1;
}
static int add_bg(const uint8_t t[16], int poke)
{
    if (s_free_tile > 255) return 0;
    if (poke) poke_tile(s_free_tile, t);
    return s_free_tile++;
}
static void add_text(const char *s, int poke)
{
    for (; *s; ++s) {
        uint8_t g[8], t[16] = {0};
        if (*s == ' ' || s_chr_tile[(unsigned char)*s] || !glyph(*s, g)) continue;
        memcpy(t, g, 8);
        s_chr_tile[(unsigned char)*s] = (uint8_t)add_bg(t, poke);
    }
}
static void set_attr(uint8_t *nt, int row, int col, int pal)
{
    uint8_t *a = &nt[0x3C0 + row / 4 * 8 + col / 4];
    int sh = row % 4 / 2 * 4 + col % 4 / 2 * 2;
    *a = (uint8_t)((*a & ~(3 << sh)) | pal << sh);
}
/* [W-tank] the energy tank's icon with a W: its letter is the dark colour 0 in the 8 x 8 square at (4, 4) of the 16 x 16
 * icon; each column's light colour is kept (the stem's columns take the first lit one's) */
static int px_get(uint8_t t[4][16], int x, int y)
{
    const uint8_t *b = t[(y >= 8) * 2 + (x >= 8)];
    int sh = 7 - (x & 7);
    return (b[y & 7] >> sh & 1) | (b[8 + (y & 7)] >> sh & 1) << 1;
}
static void px_set(uint8_t t[4][16], int x, int y, int c)
{
    uint8_t *b = t[(y >= 8) * 2 + (x >= 8)];
    int sh = 7 - (x & 7);
    b[y & 7] = (uint8_t)((b[y & 7] & ~(1 << sh)) | (c & 1) << sh);
    b[8 + (y & 7)] = (uint8_t)((b[8 + (y & 7)] & ~(1 << sh)) | (c >> 1 & 1) << sh);
}
static void w_letter(uint8_t t[4][16], int plus)
{
    static const uint8_t k_letter[2][8] = {{0xC3, 0xC3, 0xC3, 0xDB, 0xDB, 0xFF, 0xE7, 0xC3}, {0x00, 0x18, 0x18, 0x7E, 0x7E, 0x18, 0x18, 0x00}};   /* bit set: the letter W; + (the tank charger) */
    const uint8_t *k_w = k_letter[plus];
    int light[8], first = 0;
    for (int x = 0; x < 8; ++x) {
        light[x] = 0;
        for (int y = 0; y < 8 && !light[x]; ++y) light[x] = px_get(t, 4 + x, 4 + y);
        if (light[x] && !first) first = light[x];
    }
    for (int x = 0; x < 8; ++x)
        for (int y = 0; y < 8; ++y) px_set(t, 4 + x, 4 + y, k_w[y] >> (7 - x) & 1 ? 0 : light[x] ? light[x] : first);
}
/* the icon's 16 x 16 as four BG tiles in the colours pal (the first sprite in front); returns the error */
static long icon_tiles(unsigned set, const Spr9 *sp, int n, const uint8_t pal[4], uint8_t out[4][16])
{
    long e = 0;
    memset(out, 0, 4 * 16);
    for (int q = 0; q < n; ++q) {
        uint8_t t[16];
        e += convert(set, sp[q].tile, pal, 1, t);
        for (int b = 0; b < 64; ++b) {
            const int u = b & 7, v = b >> 3, c = (t[v] >> (7 - u) & 1) | (t[v + 8] >> (7 - u) & 1) << 1;
            const int x = sp[q].x + (sp[q].flip & 0x40 ? 7 - u : u), y = sp[q].y + (sp[q].flip & 0x80 ? 7 - v : v);
            if (c && x >= 0 && x < 16 && y >= 0 && y < 16 && !px_get(out, x, y)) px_set(out, x, y, c);
        }
    }
    return e;
}
/* every item's icon (s_icon), in the row of the shop's icon colours that fits it better (s_icon_row) */
static uint32_t rgb_of(int nes) { return mm6_select_nes_rgb(nes) & 0xFFFFFF; }
static int nearest(uint32_t c, const uint8_t pal[4])
{
    int best = 0;
    for (int k = 1; k < 4; ++k) if (dist(c & 0xFFFFFF, rgb_of(pal[k])) < dist(c & 0xFFFFFF, rgb_of(pal[best]))) best = k;
    return best;
}
static int face_px(int i, uint32_t px[256]) { if (i != I_ZERO) return mm6_bass_face(i == I_PROTO, px); mm6_zero_face(px); return 1; }
static void build_icons(void)
{
    for (int i = 0; i < ITEMS; ++i) {
        uint8_t tiles[2][4][16];
        if (i == I_PROTO || i == I_BASS || i == I_ZERO) {    /* his face: MM10's by the lives */
            uint32_t px[256];
            const int r = i != I_BASS;
            memset(s_icon[i], 0, sizeof s_icon[i]);
            s_icon_row[i] = (uint8_t)r;
            if (face_px(i, px)) for (int b = 0; b < 256; ++b) if (px[b]) px_set(s_icon[i], b & 15, b >> 4, nearest(px[b], icon_pal(r)));
            continue;
        }
        Spr9 sp[ICON_CAP];
        int n;
        const unsigned set = icon_sprites(i, sp, &n);
        long best = -1;
        for (int r = 0; r < 2; ++r) {
            const long e = icon_tiles(set, sp, n, icon_pal(r), tiles[r]);
            if (best < 0 || e < best) { best = e; s_icon_row[i] = (uint8_t)r; }
        }
        if (i == I_BLUE || i == I_HAIR) s_icon_row[i] = i == I_HAIR;   /* the same book, in the blues and in red */
        uint8_t (*t)[16] = tiles[s_icon_row[i]];
        if (i == I_SHIELD || i == I_STEP || i == I_JUMP || i == I_KEEP) {
            const char *const *own = k_own_icon[i == I_SHIELD ? 0 : i == I_STEP ? 1 : i == I_JUMP ? 2 : 3];
            t = tiles[s_icon_row[i] = i == I_STEP];
            memset(t, 0, 4 * 16);
            for (int b = 0; b < 256; ++b) { const char c = own[b >> 4][b & 15]; if (c != ' ') px_set(t, b & 15, b >> 4, c - '0'); }
        }
        if (i == I_ARM) {                                    /* [S.ADAPT] Rockman 7 FC's picture of it: white, orange, black */
            int w, h;
            const uint8_t *p = mm6_rm7_sheet("item", &w, &h);
            t = tiles[s_icon_row[i] = 1];
            if (p && w >= 12 * 16 && h >= 16) {
                memset(t, 0, 4 * 16);
                for (int b = 0; b < 256; ++b) { const int c = p[(b >> 4) * w + 11 * 16 + (b & 15)]; if (c != 255) px_set(t, b & 15, b >> 4, (c & 0x3F) == 0x0F ? 0 : (c & 0x30) == 0x30 || (c & 15) == 0 ? 1 : 2); }
            }
        }
        if (i == I_CHARGER) {                                /* (the tank is shaded on one side only; here that side is a green line: both as the left) */
            t = tiles[s_icon_row[i] = 1]; w_letter(t, 1);
            for (int b = 0; b < 256; ++b) if ((b & 15) < 8) px_set(t, 15 - (b & 15), b >> 4, px_get(t, b & 15, b >> 4));
        }
        if (i == I_WTANK && set == SET_ICON) w_letter(t, 0);
        memcpy(s_icon[i], t, sizeof s_icon[i]);
    }
}
static void build_screen(int poke)
{
    const uint8_t *m = s_shp + (be32(s_shp + 4) >> 1), *f = s_shp + (be32(s_shp + 8) >> 1);
    const uint8_t *cell = m + be32(m) + 8;
    uint8_t map[256], blank[16] = {0};
    s_free_tile = 0;
    memset(s_chr_tile, 0, sizeof s_chr_tile);
    memset(s_base, 0, sizeof s_base);
    memset(map, 0, sizeof map);
    add_bg(blank, poke);
    for (int i = 0; i < 32 * 28; ++i) {
        unsigned v = be16(cell + 2 * i), t = v >> 6;
        int row = i / 32 + TOP, col = i % 32, solid = 0;
        if (row >= 30 || t > 171) continue;
        if (!map[t]) {
            uint8_t b[16] = {0};
            for (int y = 0; y < 8; ++y)
                for (int x = 0; x < 8; ++x) {
                    int c = f[20 + t * 32 + (unsigned)(y * 4 + x / 2)] >> (x & 1 ? 4 : 0) & 3;
                    b[y] |= (uint8_t)((c & 1) << (7 - x)); b[y + 8] |= (uint8_t)((c >> 1) << (7 - x));
                    solid |= c;
                }
            if (solid) map[t] = (uint8_t)add_bg(b, poke);
        }
        s_base[row * 32 + col] = map[t];
        if (map[t]) set_attr(s_base, row, col, v & 1);
    }
    add_text("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.!?-<>", poke);
    build_icons();
    s_slot = (uint8_t)s_free_tile;
    s_free_tile += 4 * 2 * SHOWN;
    memset(s_in_slot, 255, sizeof s_in_slot);
    if (trace()) fprintf(stderr, "[shop] %d of 256 tiles\n", s_free_tile);
    s_built = 1;
}
static uint8_t letter(char c) { return s_chr_tile[(unsigned char)c & 127]; }
static void put(uint8_t *nt, int row, int col, const char *s)
{
    if (col < 32) (void)mm6_words_put(row * 32 + col, mm6_tr(s), 32 - col, 0, 1, letter, nt + row * 32 + col);
}
/* what Mega Man has of item i, or -1 when he can hold no more */
static int have(int i)
{
    switch (i) {
    case I_1UP: return R(LIVES);
    case I_ETANK: return R(ETANKS);
    case I_MTANK: return mm6_tanks_m();
    case I_WTANK: return mm6_tanks_w();
    case I_EDDIE: return S.own.eddie;
    case I_BEAT: return S.own.beat;
    case I_GUARD: return S.own.guard;
    case I_SHOCK: return S.own.shock;
    default: return -1;
    }
}
static int flag_of(int i)                               /* an item of the second row: its F_ */
{
    static const uint16_t f[ITEMS] = {[I_BALANCER] = MM6_SHOP_BALANCER, [I_SHIELD] = F_SHIELD, [I_STEP] = F_STEP, [I_COSTUME] = F_COSTUME, [I_HAIR] = F_HAIR,
                                     [I_CHARGER] = F_CHARGER, [I_BLUE] = F_BLUE, [I_PROTO] = F_PROTO, [I_BASS] = F_BASS, [I_JUMP] = F_JUMP, [I_ARM] = F_ARM, [I_KEEP] = F_KEEP, [I_ZERO] = F_ZERO};
    return f[i];
}
int mm6_shop_owned(void) { return S.own.has & 255; }
int mm6_shop_has(int f) { return f == MM6_SHOP_BALANCER ? R(BALANCER) || S.own.no_balancer : (S.own.has & f) != 0; }
int mm6_shop_on(int f) { return f == MM6_SHOP_BALANCER ? R(BALANCER) != 0 : (S.own.on & S.own.has & f) != 0; }
void mm6_shop_wear(int f, int on)
{
    if (!mm6_shop_has(f)) return;
    if (f == MM6_SHOP_BALANCER) { W(BALANCER, on ? 1 : 0); S.own.no_balancer = !on; return; }
    if (!(f & F_ON)) return;
    if (on && f & (F_HAIR | F_BLUE)) S.own.on &= (uint16_t)~(F_HAIR | F_BLUE);
    S.own.on = (uint16_t)(on ? S.own.on | f : S.own.on & ~f);
}
void mm6_shop_give(int f) { if (f != MM6_SHOP_BALANCER) S.own.has |= (uint16_t)f; else if (!mm6_shop_has(f)) W(BALANCER, 1); }
static int full(int i)
{
    static const uint8_t most[ITEMS] = {[I_1UP] = 9, [I_ETANK] = TANKS_MAX, [I_MTANK] = TANKS_MAX, [I_WTANK] = TANKS_MAX, [I_EDDIE] = 1, [I_BEAT] = 3, [I_GUARD] = 1, [I_SHOCK] = 3};
    if (flag_of(i) & (F_PROTO | F_BASS | F_ZERO) && mm6_save_cheat(MM6_CHEAT_PLAYERS, -1)) return 1;   /* (OPTIONS' cheat: nothing to buy) */
    return flag_of(i) ? mm6_shop_has(flag_of(i)) : have(i) >= most[i];
}
static int wearable(int i) { return flag_of(i) && flag_of(i) != F_PROTO && flag_of(i) != F_BASS && flag_of(i) != F_ZERO; }
static int cannot(int i) { return full(i) ? !wearable(i) : mm6_shop_screws() < price(i); }   /* too dear, or no more of it to be had: grey (user, 2027-01-02). What he can put on and off is not */
static int icon_at(int c)                                /* the cell column of the item in column c of its row, 0 when it is not shown */
{
    const int col = ICON_COL + (c - S.view) * ICON_STEP + (s_slide_t ? 2 * s_slide : 0);   /* half a step from the way they come */
    return col < ICON_COL || col > ICON_COL + (SHOWN - 1) * ICON_STEP ? 0 : col;
}
static void label(int i, char t[12])
{
    if (full(i)) snprintf(t, 12, "%s", !wearable(i) ? "---" : mm6_shop_on(flag_of(i)) ? " ON" : "OFF");
    else snprintf(t, 12, "%3d", price(i));
}
static void draw(void)
{
    uint8_t nt[NT_BYTES];
    char t[40];
    if (!s_built) build_screen(0);
    memcpy(nt, s_base, sizeof nt);
    mm6_words_wipe(0, 0x3C0);
    for (int c = S.view; c < S.view + SHOWN; ++c) for (int r = 0; r < 2; ++r) {
        if (c >= row_len(r)) continue;
        const int i = at_place(r, c), slot = c % SHOWN * 2 + r, row = ICON_ROW + r * ICON_ROWS, col = icon_at(c);
        if (s_in_slot[slot] != i) { s_in_slot[slot] = (uint8_t)i; for (int q = 0; q < 4; ++q) poke_tile(s_slot + 4 * slot + q, s_icon[i][q]); }
        if (!col) continue;
        for (int q = 0; q < 4; ++q) { nt[(row + q / 2) * 32 + col + q % 2] = (uint8_t)(s_slot + 4 * slot + q); set_attr(nt, row + q / 2, col + q % 2, 2 + s_icon_row[i]); }
        label(i, t);
        put(nt, row + 2, col - 1, t);
    }
    if (S.view) put(nt, ICON_ROW + 3, 3, "<");       /* at the window's two edges, half way down */
    if (S.view + SHOWN < (row_len(0) > row_len(1) ? row_len(0) : row_len(1))) put(nt, ICON_ROW + 3, 28, ">");
    snprintf(t, sizeof t, "%03d", S.shown);
    put(nt, SCREW_ROW, SCREW_COL, t);
    const int c = at_place(S.row, S.col), his = flag_of(c) && full(c);
    if (have(c) >= 0) snprintf(t, sizeof t, mm6_tr("YOU HAVE %d"), have(c));
    else snprintf(t, sizeof t, "%s", his ? "YOURS" : "");
    put(nt, SCREW_ROW, HAVE_COL, t);
    for (int col = HAVE_COL - 1; col < 28; col += 2) set_attr(nt, SCREW_ROW, col, 2);
    for (int row = TOP + 22; row < 30; row += 2) for (int col = 0; col < 32; col += 2) set_attr(nt, row, col, 2);
    const int low = mm6_lang() == MM6_LANG_JAPANESE;         /* (the marks of Japanese letters want a free row above; what a thing does fits one line) */
    put(nt, TEXT_ROW - 1, 2, name(c));
    put(nt, TEXT_ROW + low, 2, what(c, 0));
    if (!low) put(nt, TEXT_ROW + 1, 2, what(c, 1));
    if (S.mode == M_ASK) put(nt, TEXT_ROW + 2 + low, 2, "BUY IT?  A YES  B NO");
    else if (S.mode == M_SAY) put(nt, TEXT_ROW + 2 + low, 2, k_say[S.say]);
    else put(nt, TEXT_ROW + 2 + low, 2, his && wearable(c) ? "A ON OR OFF  B LEAVE" : "A BUY  B LEAVE");
    cyc_mod_ciram_upload(0, nt, sizeof nt);
}
static void set_palettes(void)
{
    const uint8_t *f = s_shp + (be32(s_shp + 8) >> 1) + 20 + 172 * 32;
    for (int p = 0; p < 2; ++p)
        for (int c = 0; c < 4; ++c) {
            uint32_t v = rgb555(be16(f + 2 * (16 * p + c)));
            W(PAL_BUF + 4 * p + c, c ? mm6_select_nes_color((int)(v >> 16), (int)(v >> 8 & 255), (int)(v & 255)) : 0x0F);
        }
    for (int i = 0; i < 8; ++i) W(PAL_BUF + 8 + i, icon_pal(i / 4)[i % 4]);
    for (int i = 0; i < 16; ++i) W(PAL_BUF + 16 + i, k_spr_pal[i / 4][i % 4]);
    W(PAL_DIRTY, 1);
}
static int s_oam, s_spr_tile;
/* a frame of a set with its origin at x, y; rows first..first+1 of the sprite colours, whichever fits each tile */
static void show(unsigned set, int frame, int x, int y, int mirror, int first)
{
    Spr9 sp[24];
    int n = frame_sprites(set, frame, sp, 24);
    for (int i = 0; i < n && s_oam < 64 && s_spr_tile < 256; ++i) {
        uint8_t a[16], b[16];
        long ea = convert(set, sp[i].tile, k_spr_pal[first], 0, a), eb = convert(set, sp[i].tile, k_spr_pal[first + 1], 0, b);
        if (set == SET_MEGA && eb >= ea) {                    /* blue hair beside his face: its dots once more in front, in the row that has the blue */
            const int blue = mm6_blue_color(set);
            uint32_t len;
            const uint8_t *f = mm6_en9x_part(1, set, &len);
            uint8_t c[16] = {0}, any = 0;
            for (int d = 0; blue && d < 64; ++d) {
                const uint32_t at = 20 + (uint32_t)sp[i].tile * 32 + (unsigned)(d >> 3) * 4 + (unsigned)(d & 7) / 2;
                if (at < len && (f[at] >> (d & 1 ? 4 : 0) & 15) == blue) { c[d >> 3] |= (uint8_t)(0x80 >> (d & 7)); c[8 + (d >> 3)] |= (uint8_t)(0x80 >> (d & 7)); any = 1; }
            }
            if (any && s_oam < 63) {
                const int o = OAM + 4 * s_oam++;
                poke_tile(256 + s_spr_tile, c);
                W(o, y + sp[i].y - 1); W(o + 1, s_spr_tile++); W(o + 2, (first + 1) | (sp[i].flip ^ (mirror ? 0x40 : 0))); W(o + 3, x + (mirror ? -sp[i].x - 8 : sp[i].x));
            }
        }
        poke_tile(256 + s_spr_tile, eb < ea ? b : a);
        int o = OAM + 4 * s_oam++, sx = x + (mirror ? -sp[i].x - 8 : sp[i].x);
        W(o, y + sp[i].y - 1); W(o + 1, s_spr_tile++);
        W(o + 2, (first + (eb < ea)) | (sp[i].flip ^ (mirror ? 0x40 : 0))); W(o + 3, sx);
    }
}
static void sprites(void)
{
    int over = 0, t = S.tick, tt = S.turn_tick;
    s_oam = 0; s_spr_tile = S.tick & 1 ? 128 : 0;            /* tiles are there at once, the sprites a frame later: never over the ones on the screen */
    if (S.mode != M_ASK || S.tick & 8)
        show(SET_ICON, motion_frame(SET_ICON, 5, t, NULL), (ICON_COL + (S.col - S.view) * ICON_STEP) * 8 + 8,
             (ICON_ROW + S.row * ICON_ROWS) * 8 + 12, 0, 0);   /* around the icon and its price */
    if (for_bass()) { for (; s_oam < 64; ++s_oam) W(OAM + 4 * s_oam, 0xF8); return; }   /* [BASS] mm6_shop_people */
    int rf = motion_frame(SET_ROLL, mm6_shop_costume() ? 8 : 6, t, NULL), mf = motion_frame(SET_MEGA, mm6_shop_hair() ? 0x24 : 0xD, t, NULL);
    if (S.roll_turn) { rf = motion_frame(SET_ROLL, mm6_shop_costume() ? 9 : 7, tt, &over); if (over) S.roll_turn = 0; }
    if (S.mega_turn) { mf = motion_frame(SET_MEGA, mm6_shop_hair() ? 0x22 : 0x23, tt, &over); if (over) S.mega_turn = 0; }
    show(SET_ROLL, rf, ROLL_X, FEET, 1, 2);
    if (!mm6_zero_selected()) show(SET_MEGA, mf, MEGA_X, FEET, 0, 0);   /* ([ZERO] painted: mm6_zero_shop) */
    for (; s_oam < 64; ++s_oam) W(OAM + 4 * s_oam, 0xF8);
}
/* the palette reaches the screen at the next frame, tiles at once: black first, then the tiles */
static void go_black(void)
{
    for (int i = 0; i < PAL_BYTES; ++i) W(PAL_BUF + i, 0x0F);
    W(PAL_DIRTY, 1);
    S.fade = 3;
}
int mm6_shop_is_open(void) { return S.open; }
int mm6_shop_hair(void) { return (S.own.on & (F_HAIR | F_BLUE)) != 0; }
int mm6_shop_blue(void) { return (S.own.on & F_BLUE) != 0; }
int mm6_shop_costume(void) { return (S.own.on & F_COSTUME) != 0; }
void mm6_shop_show(void)
{
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len), *ci;
    if (!mm6_shop_ready() || !chr || len < CHR_BYTES) return;
    memcpy(S.chr, chr, CHR_BYTES);
    ci = cyc_ppu_ciram(&len);
    if (!ci || len < NT_BYTES) return;
    memcpy(S.nt, ci, NT_BYTES);
    mm6_words_aside();
    for (int i = 0; i < PAL_BYTES; ++i) S.pal[i] = R(PAL_BUF + i);
    for (int i = 0; i < OAM_BYTES; ++i) S.oam[i] = R(OAM + i);
    S.open = 1; S.row = S.col = S.view = 0; s_slide_t = 0; S.mode = M_SAY; S.say = SAY_WELCOME; S.shown = (uint16_t)mm6_shop_screws();
    S.tick = S.turn_tick = 0; S.roll_turn = S.mega_turn = 0;
    S.closing = 0;
    mm6_music_shop(1);
    sfx(SE9_SELECT, SFX_OK);
    go_black();
}
static void close_shop(void)
{
    for (int i = 0; i < CHR_BYTES; ++i) cyc_mod_chr_poke((uint16_t)i, S.chr[i]);
    cyc_mod_ciram_upload(0, S.nt, NT_BYTES);
    mm6_words_back();
    for (int i = 0; i < PAL_BYTES; ++i) W(PAL_BUF + i, S.pal[i]);
    for (int i = 0; i < OAM_BYTES; ++i) W(OAM + i, S.oam[i]);
    W(PAL_DIRTY, 1);
    S.open = 0;
    mm6_music_shop(0);
}
static void wear(int i, int on)                         /* and the two in the shop show it */
{
    mm6_shop_wear(flag_of(i), on);
    if (i == I_COSTUME) S.roll_turn = 1;
    else if (i == I_HAIR || i == I_BLUE) S.mega_turn = 1;
    else return;
    S.turn_tick = 0;
}
static void buy(int i)
{
    if (!mm6_save_cheat(MM6_CHEAT_SCREWS, -1)) S.own.screws = (uint16_t)(S.own.screws - price(i));
    switch (i) {
    case I_1UP: W(LIVES, R(LIVES) + 1); break;
    case I_ETANK: W(ETANKS, R(ETANKS) + 1); break;
    case I_MTANK: mm6_tanks_set_counts(mm6_tanks_w(), mm6_tanks_m() + 1); break;
    case I_WTANK: mm6_tanks_set_counts(mm6_tanks_w() + 1, mm6_tanks_m()); break;
    case I_EDDIE: ++S.own.eddie; break;
    case I_BEAT: ++S.own.beat; break;
    case I_GUARD: ++S.own.guard; break;
    case I_SHOCK: ++S.own.shock; break;
    default: mm6_shop_give(flag_of(i)); wear(i, 1); break;
    }
    mm6_save_write();
}
void mm6_shop_select_frame(uint8_t pressed)
{
    int redraw = 0;
    if (S.fade) {
        if (--S.fade) return;
        if (S.closing) { close_shop(); return; }
        W(0xFC, (R(0xFC) & ~0x18) | 0x08);                   /* BG tiles at $0000, sprites at $1000: MM1's and MM2's select looks have them the other way, and set it again after */
        build_screen(1);
        set_palettes();
        draw();
        sprites();
        return;
    }
    ++S.tick; ++S.turn_tick;
    if (S.shown != mm6_shop_screws()) {                           /* MM9 counts down by 4 a frame */
        int d = S.shown - mm6_shop_screws();
        S.shown = (uint16_t)(d > 4 ? S.shown - 4 : mm6_shop_screws());
        redraw = 1;
    }
    if (S.col >= row_len(S.row)) S.col = 0;                  /* (a state from before the rows scrolled) */
    if (S.col < S.view || S.col >= S.view + SHOWN) S.view = (uint8_t)(S.col < SHOWN ? 0 : S.col - SHOWN + 1);
    if (s_slide_t && !--s_slide_t) redraw = 1;
    const int it = at_place(S.row, S.col);
    if (S.mode == M_ASK) {
        if (pressed & PAD_A) {
            S.mode = M_SAY;
            if (mm6_shop_screws() < price(it)) { S.say = SAY_POOR; sfx(SE9_ERROR, SFX_ERROR); }
            else { buy(it); S.say = SAY_THANKS; sfx(SE9_BUY, SFX_ITEM); }
            redraw = 1;
        } else if (pressed & PAD_B) { S.mode = M_SAY; S.say = SAY_NO; sfx(SE9_CANCEL, SFX_CURSOR); redraw = 1; }
    } else if (pressed & PAD_B) { sfx(SE9_CANCEL, SFX_OK); S.closing = 1; go_black(); return; }
    else if (pressed & PAD_A) {
        if (full(it) && wearable(it)) {
            const int on = !mm6_shop_on(flag_of(it));
            wear(it, on); mm6_save_write();
            S.mode = M_SAY; S.say = on ? SAY_ON : SAY_OFF; sfx(SE9_SELECT, SFX_CURSOR);
        } else if (full(it)) { S.mode = M_SAY; S.say = flag_of(it) ? SAY_HAVE : SAY_FULL; sfx(SE9_ERROR, SFX_ERROR); }
        else { S.mode = M_ASK; sfx(SE9_SELECT, SFX_CURSOR); }
        redraw = 1;
    } else if (pressed & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) {
        int row = S.row, col = S.col, view = S.view;
        if (pressed & (PAD_UP | PAD_DOWN)) { row ^= 1; if (col >= row_len(row)) col = row_len(row) - 1; }   /* the other row, the same column or its last */
        else { const int len = row_len(row); col = (col + (pressed & PAD_RIGHT ? 1 : len - 1)) % len; }
        if (col < view) view = col;
        if (col >= view + SHOWN) view = col - SHOWN + 1;
        if (view != S.view) { s_slide = view > S.view ? 1 : -1; s_slide_t = 4; }
        S.row = (uint8_t)row; S.col = (uint8_t)col; S.view = (uint8_t)view; S.mode = M_BROWSE;
        sfx(SE9_CURSOR, SFX_CURSOR);
        redraw = 1;
    }
    if (redraw || !s_built) draw();
    sprites();
}

/* ---- the pause menu's items -------------------------------------------------------------- */
int mm6_shop_plate_busy(void) { return S.play.eddie != 0; }
int mm6_shop_item_count(int item) { return !active() ? 0 : item == MM6_SHOP_EDDIE ? S.own.eddie : S.own.guard; }
int mm6_shop_guard_on(void) { return S.play.guard_on; }
int mm6_shop_item_use(int item)
{
    if (!mm6_shop_item_count(item)) return 0;
    if (item == MM6_SHOP_GUARD) {
        if (S.play.guard_on) return 0;
        --S.own.guard; S.play.guard_on = 1;
        TRACE("guard on\n");
        return 1;
    }
    if (S.play.eddie || S.play.eddie_want) return 0;
    --S.own.eddie; S.play.eddie_want = 1;
    return 1;
}
void mm6_shop_item_icon(int item, uint8_t tile, const uint8_t pal[4])
{
    uint8_t t[4][16];
    Spr9 sp[ICON_CAP];
    int n;
    const unsigned set = icon_sprites(item == MM6_SHOP_EDDIE ? I_EDDIE : I_GUARD, sp, &n);
    (void)icon_tiles(set, sp, n, pal, t);
    for (int q = 0; q < 4; ++q) poke_tile(tile + q, t[q]);
}

/* the big screw as four BG tiles of the pause menu, in its palette 1 (white, tan; its outline is the box's black) */
void mm6_shop_screw_icon(uint8_t tile)
{
    static const uint8_t pal[4] = {0x0F, 0x0F, 0x20, 0x37};
    Spr9 sp[4];
    uint8_t t[16];
    const int n = frame_sprites(SET_SCREW, 12, sp, 4);
    for (int q = 0; q < n; ++q) {
        convert(SET_SCREW, sp[q].tile, pal, 0, t);
        for (int y = 0; y < 8; ++y) { const uint8_t lo = t[y], hi = t[8 + y]; t[y] = (uint8_t)(hi & ~lo); t[8 + y] = (uint8_t)(hi & lo); }
        poke_tile(tile + q, t);
    }
}
/* the pause menu (mm6_items.c): an item's icon as four BG tiles in one palette of the menu's, by brightness (it has the greys) */
static int light(uint32_t c) { return (int)((c >> 16 & 255) * 3 + (c >> 8 & 255) * 6 + (c & 255)); }
static void menu_tiles(int f, const uint8_t pal[4], uint8_t t[4][16])
{
    static const struct { int f; uint8_t i; } k[] = {{MM6_SHOP_BALANCER, I_BALANCER}, {F_SHIELD, I_SHIELD}, {F_STEP, I_STEP}, {F_CHARGER, I_CHARGER}, {F_JUMP, I_JUMP}, {F_COSTUME, I_COSTUME},
        {F_HAIR, I_HAIR}, {F_BLUE, I_BLUE}, {MM6_SHOP_N_EDDIE, I_EDDIE}, {MM6_SHOP_N_BEAT, I_BEAT}, {MM6_SHOP_N_GUARD, I_GUARD}, {MM6_SHOP_N_SHOCK, I_SHOCK}};
    int i = I_BALANCER;
    for (unsigned q = 0; q < sizeof k / sizeof k[0]; ++q) if (k[q].f == f) i = k[q].i;
    build_icons();
    memset(t, 0, 4 * 16);
    for (int b = 0; b < 256; ++b) {
        const int v = px_get(s_icon[i], b & 15, b >> 4);
        if (!v) continue;
        const int l = light(rgb_of(icon_pal(s_icon_row[i])[v]));
        int best = 1;
        for (int c = 2; c < 4; ++c) if (abs(light(rgb_of(pal[c])) - l) < abs(light(rgb_of(pal[best])) - l)) best = c;
        px_set(t, b & 15, b >> 4, best);
    }
}
void mm6_shop_menu_icon(int f, uint8_t tile, const uint8_t pal[4])
{
    uint8_t t[4][16];
    menu_tiles(f, pal, t);
    for (int q = 0; q < 4; ++q) poke_tile(tile + q, t[q]);
}
void mm6_shop_menu_dots(int f, const uint8_t pal[4], uint8_t px[256])
{
    uint8_t t[4][16];
    menu_tiles(f, pal, t);
    for (int b = 0; b < 256; ++b) px[b] = (uint8_t)px_get(t, b & 15, b >> 4);
}
int mm6_shop_count(int f) { return f == MM6_SHOP_N_EDDIE ? S.own.eddie : f == MM6_SHOP_N_BEAT ? S.own.beat : f == MM6_SHOP_N_GUARD ? S.own.guard : f == MM6_SHOP_N_SHOCK ? S.own.shock : 0; }

/* ---- play ----------------------------------------------------------------------------------- */
#define CAM_X ((int)R(0x57) << 8 | R(0x56))
static int in_stage_loop(void)                                /* 3F:E41C called from 3E:CD56 */
{
    CycModRegs r;
    cyc_mod_regs(&r);
    return R(0x0101 + r.s) == 0x58 && R(0x0102 + r.s) == 0xCD;
}
/* MM6's own test (3E:D9CD, object 0 = Mega Man) of the point dx, dy from him: 1 solid */
static int terrain(int dx, int dy)
{
    int v = 0;
    if (!cyc_mod_isolate_begin()) return 0;
    W(0x00, dx); W(0x01, dy); W(0x11, 0); W(0x8F, 0);     /* D9CD takes its object from $8F */
    CycModRegs r;
    cyc_mod_regs(&r);
    r.x = 0;
    if (cyc_mod_call(0xD9CD, &r)) v = R(0x11) & 1;
    cyc_mod_isolate_end();
    return v;
}
/* Eddie: steps */
enum { ED_AWAY, ED_FALL, ED_STAND, ED_OPEN, ED_WAIT, ED_LEAVE };
static void eddie_gift(void)
{
    static const struct { uint8_t weight, type, kind; } k_gift[7] = {   /* MM9's items 0-4, 7, 8 */
        {76, 0x38, 0}, {40, 0x39, 0}, {48, 0x49, 0}, {24, 0x4A, 0}, {18, 0x37, 0}, {32, 0x1D, MM6_TANK_SCREW_S}, {18, 0x1D, MM6_TANK_SCREW_L}};
    int r = mm6_tanks_random() & 0xFF, i = 0;
    const char *qa = getenv("MM6_EDDIE_GIFT");
    while (i < 6 && r >= k_gift[i].weight) r -= k_gift[i++].weight;
    if (qa) i = atoi(qa) % 7;
    int x = S.play.eddie_x + (S.play.eddie_right ? 16 : -16);
    mm6_tanks_make_item(-1, k_gift[i].type, k_gift[i].kind, x, S.play.eddie_y - 20);
}
static void eddie_tick(void)
{
    Play *p = &S.play;
    if (p->eddie_want && !p->eddie && !p->beat && !(R(0x03B7) & 2) && !(R(HP) & 0x80) && !mm6_tanks_on_screen()) {
        int face = R(0x03B7) & 0x40 ? 1 : -1, off = 0;         /* beside him, on the floor he stands over */
        if (!terrain(0, 14) && !R(0xAD)) return;               /* wait until he stands */
        if (!terrain(face * 24, 0) && terrain(face * 24, 14)) off = 24 * face;
        else if (!terrain(-face * 24, 0) && terrain(-face * 24, 14)) off = -24 * face;
        int x = (R(P_XPAGE) << 8 | R(P_X)) + off, sx = x - (CAM_X);
        if (sx < 12 || sx > 244) x = R(P_XPAGE) << 8 | R(P_X);
        TRACE("eddie comes at %d\n", x);
        p->eddie_want = 0; p->eddie = ED_FALL; p->eddie_right = (uint8_t)(x <= (R(P_XPAGE) << 8 | R(P_X)));
        p->eddie_x = (int16_t)x; p->eddie_floor = (int16_t)(R(P_Y) + 12); p->eddie_y = 0; p->eddie_timer = 0;
        W(0xDC, SFX_BEAM);
    }
    switch (p->eddie) {
    case ED_FALL:
        p->eddie_y = (int16_t)(p->eddie_y + 8);
        if (p->eddie_y >= p->eddie_floor) { p->eddie_y = p->eddie_floor; p->eddie = ED_STAND; p->eddie_timer = 30; }
        break;
    case ED_STAND: if (!--p->eddie_timer) { p->eddie = ED_OPEN; p->eddie_timer = 0; } break;
    case ED_OPEN:                                             /* motion 2: the lid; MM9 throws at its third step */
        if (++p->eddie_timer == 8) eddie_gift();
        if (p->eddie_timer == 16) { p->eddie = ED_WAIT; p->eddie_timer = 60; }
        break;
    case ED_WAIT: if (!--p->eddie_timer) { p->eddie = ED_LEAVE; p->eddie_timer = 0x200; W(0xDC, SFX_BEAM); } break;
    case ED_LEAVE:                                            /* MM9: up at 2 px/f, +.5 a frame, at most 6 */
        p->eddie_y = (int16_t)(p->eddie_y - (p->eddie_timer >> 8));
        p->eddie_timer = (int16_t)(p->eddie_timer < 0x580 ? p->eddie_timer + 0x80 : 0x600);
        if (p->eddie_y < 4) p->eddie = ED_AWAY;
        break;
    }
}
static void unhide(void)
{
    for (int s = 8; s <= 0x15; ++s) if (s_hidden >> s & 1) W(0x03B7 + s, R(0x03B7 + s) & ~1);
    s_hidden = 0;
}
/* 30:820F (JMP E456): a kill that leaves nothing; X = the slot. A screw: the item spawn at 8208 with Y = $1D. */
static int on_no_drop(uint16_t addr)
{
    (void)addr;
    const int kind = cyc_mod_isolated() ? 0 : mm6_shop_drop_roll(mm6_tanks_random());
    if (!kind) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    W(0x03FC + r.x, kind == MM6_TANK_SCREW_L ? MM6_TANKS_DROP_SCREW_L : MM6_TANKS_DROP_SCREW_S);
    TRACE("%s drop slot %d\n", kind == MM6_TANK_SCREW_L ? "big" : "small", r.x);
    r.y = 0x1D;
    W(0x0100 + r.s, 0x82); W(0x0100 + (uint8_t)(r.s - 1), 0x07);   /* the hook's RTS goes to $8208 */
    r.s = (uint8_t)(r.s - 2);
    cyc_mod_set_regs(&r);
    return 1;
}
/* A screw won by mm6_shop_kill_roll: made at once, or (every slot taken: Big Snakey's body and its explosions) when one is free */
static struct { uint16_t x; uint8_t y, t, kind; } s_due; /* t: frames it still waits */
static void due_screw(void)
{
    if (!s_due.t) return;
    if (mm6_tanks_make_item(-1, 0x1D, s_due.kind, s_due.x, s_due.y)) { TRACE("screw at %d,%d\n", s_due.x, s_due.y); s_due.t = 0; }
    else --s_due.t;
}
void mm6_shop_kill_roll(int x, int y)
{
    const int kind = screw_of(mm6_tanks_random() % 256);
    if (!kind) return;
    s_due.kind = (uint8_t)kind; s_due.x = (uint16_t)x; s_due.y = (uint8_t)y; s_due.t = 60;
    due_screw();
}
/* MM6's own enemies that go in the big explosion (type $25, no item roll; the Gorilla Tank's gun: $7F): seen in the next
 * object loop. Not those that only blow themselves up. */
static uint8_t s_was[14];
static int big_kill(int was)
{
    switch (was) {
    case 0x10: case 0x2B: case 0x52: case 0x59: case 0x6E:    /* Squidon, Pooker, Gorilla Tank, Power Slam, Molier */
    case 0xA2: case 0xB6: case 0xC5: case 0xCA: return 1;     /* Ben K, Rounder II, Dachone, Yaffu */
    }
    return 0;
}
static void big_kills(void)
{
    const int own = mm6_crossover_current() < 0 || R(0x51);
    for (int i = 0; i < 14; ++i) {
        const int t = R(0x03A8 + i), was = s_was[i];
        s_was[i] = (uint8_t)t;
        if (own && t != was && (t == 0x25 || t == 0x7F) && big_kill(was) && !R(0x04BC + i))
            mm6_shop_kill_roll(R(0x0477 + i) << 8 | R(0x048E + i), R(0x04D3 + i));
    }
}
/* 3F:E41C, the object loop: before any object runs */
static int s_filled;                                    /* the charger filled a tank: its's own sound, when MM6's unit is through */
static int on_objects(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    unhide();
    if (!active() || !in_stage_loop() || mm6_tanks_busy()) return 0;
    due_screw();
    big_kills();
    if (S.own.no_balancer && R(BALANCER)) W(BALANCER, 0);
    if (s_filled) { s_filled = 0; W(0xDC, SFX_ITEM); }
    eddie_tick();
    if ((S.play.beat == 1 || S.play.beat == 2) && (++S.play.beat_lost > 40 || R(HP) & 0x80)) S.play.beat = 3;
    if (S.play.beat == 3) {                                   /* Beat flies off */
        S.play.beat_y -= 0x300;
        if (S.play.beat_y < 0x800) S.play.beat = 0;
    }
    return 0;
}
/* 38:8EF7 (LDA $04B4 ..: below the picture?), every frame of a Mega Man who was not hurt, after he moved */
static int on_player(uint16_t addr)
{
    (void)addr;
    Play *p = &S.play;
    if (!active()) return 0;
    if ((!p->beat || p->beat == 3) && S.own.beat && !R(P_YPAGE) && R(P_Y) >= 0xF0 && !(R(HP) & 0x80)) {
        --S.own.beat;
        TRACE("beat\n");
        p->beat = 1; p->beat_timer = 240; p->beat_y = 0xEF00; p->beat_jump = 0;
        W(P_Y, 0xEF);
        W(0xDC, SFX_BEAM);
    }
    if (p->beat != 1 && p->beat != 2) return 0;
    p->beat_lost = 0;
    int pad = R(0x40), vy = 0, let_go = 0;
    if (!(pad & PAD_A)) p->beat_jump = 1;
    if (p->beat == 1) {
        vy = -0xC0;                                           /* MM9: -$100 and $40 of gravity */
        if (--p->beat_timer < 200 && !terrain(-6, 0) && !terrain(6, 0) && !terrain(-6, 11) && !terrain(6, 11)) p->beat = 2;
        if (terrain(-6, -14) || terrain(6, -14)) p->beat = 2;   /* a ceiling over the hole: steer out from under it */
        if (p->beat_timer < -240) let_go = 1;
    } else {
        vy = pad & PAD_UP ? -0xC0 : pad & PAD_DOWN ? 0x140 : 0x40;
        if (vy < 0 && (terrain(-6, -13) || terrain(6, -13))) vy = 0;
        if (vy > 0 && (terrain(-6, 13) || terrain(6, 13))) let_go = 1;
        if (--p->beat_timer <= 0 || (p->beat_jump && pad & PAD_A)) let_go = 1;
    }
    p->beat_y += vy;
    if (p->beat_y < 0x2000) p->beat_y = 0x2000;
    if (p->beat_y > 0xE800 && p->beat == 2) p->beat_y = 0xE800;
    if (!let_go || p->beat_jump) { W(P_YPAGE, 0); W(P_Y, p->beat_y >> 8); W(P_VY, 0); W(P_VYSUB, 0); }
    p->beat_x = (int16_t)(R(P_XPAGE) << 8 | R(P_X));
    if (let_go) TRACE("beat lets go at %d, timer %d\n", p->beat_y >> 8, p->beat_timer);
    if (let_go) { p->beat = 3; p->beat_y -= 0x1600; }
    return 0;
}
/* 38:8F80 (LDA $03E5): $04 = the damage of this hit */
static int on_damage(uint16_t addr)
{
    (void)addr;
    if (S.play.guard_on && active()) { W(0x04, (R(0x04) + 1) / 2); TRACE("guard: hit of %d\n", R(0x04)); }
    return 0;
}
/* 38:8A89 / 38:8AFF (LDA $A2 / BNE / JMP 8E62): Mega Man on spikes; $A2 = the frames he still blinks */
static int on_spikes(uint16_t addr)
{
    (void)addr;
    if (!active() || R(BLINK) || !S.own.shock) return 0;
    --S.own.shock;
    TRACE("shock guard\n");
    W(BLINK, 120);
    W(0xDC, 0x25);
    return 0;
}
/* 3E:CDC3: a stage (or a restart page) loads */
static int on_stage_load(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    Play was = S.play;
    if (S.play.eddie_want || (S.play.eddie && S.play.eddie < ED_WAIT && S.play.eddie_timer < 8)) S.own.eddie = 1;   /* he never came */
    memset(&S.play, 0, sizeof S.play);
    S.play.guard_on = was.guard_on; S.play.dirty = was.dirty; memcpy(S.play.last, was.last, sizeof was.last);
    s_hidden = 0;
    return 0;
}

/* ---- sprites in play -------------------------------------------------------------------------- */
enum { T_FIRST = 0x99, T_LAST = 0x9E };
static void oam(int x, int y, int tile, int attr)
{
    int i = R(0x8C);
    if (i >= 0xFC || x < 0 || x > 248 || y < 0 || y >= 0xEF) return;
    W(OAM + i, y); W(OAM + 1 + i, tile); W(OAM + 2 + i, attr); W(OAM + 3 + i, x);
    W(0x8C, i + 4);
}
/* the sprite palette of the moment that fits the set's frame best */
static int best_row(unsigned set, int frame)
{
    Spr9 sp[8];
    int n = frame_sprites(set, frame, sp, 8), at = 1;
    long best = -1;
    for (int r = 0; r < 4; ++r) {
        uint8_t pal[4], t[16];
        long e = 0;
        for (int i = 0; i < 4; ++i) pal[i] = R(PAL_BUF + 16 + 4 * r + i);
        for (int i = 0; i < n; ++i) e += convert(set, sp[i].tile, pal, 0, t);
        if (best < 0 || e < best) { best = e; at = r; }
    }
    return at;
}
static void show_play(unsigned set, int frame, int x, int y, int mirror, int pal)
{
    s_want_pal = pal;
    Spr9 sp[8];
    int n = frame_sprites(set, frame, sp, 8), max = set == SET_EDDIE ? 6 : 4, k = 0;
    s_want_set = (int)set; s_want_frame = frame;
    for (int i = 0; i < n && k < max; ++i) {
        if (n > max && i == 2) continue;                      /* Eddie's open lid has a seventh tile: left out */
        oam(x + (mirror ? -sp[i].x - 8 : sp[i].x), y + sp[i].y, T_FIRST + k++, pal | (sp[i].flip ^ (mirror ? 0x40 : 0)));
    }
}
/* The screw or balloon in slot s: its sprites, x in the stage. (MM6 keeps the low byte of x alone: in a wide picture one beside the
 * console's 256 px was shown 256 px away from its place.) Not before he is there: READY's letters are in the same tiles (F9 report 062016). */
static int small_item(int s, Mm6Aside o[4])
{
    const int k = mm6_tanks_kind(s), x = R(0x046F + s) << 8 | R(0x0486 + s), y = (R(0x04CB + s) - R(0xF9)) & 0xFF;
    if (k < MM6_TANK_SCREW_S || R(0x03A0) == 3 || R(0x03B7 + s) & 2 || (R(0x03B7 + s) & 1 && !(s_hidden >> s & 1)) || s_want_set >= 0 || R(0x04B4 + s)) return 0;
    if (k == MM6_TANK_SCREW_S) { o[0] = (Mm6Aside){x - 4, y - 1, T_FIRST + 4, 0}; return 1; }
    for (int q = 0; q < 4; ++q) o[q] = (Mm6Aside){x - 8 + (q & 1) * 8, y - 9 + (q >> 1) * 8, (uint8_t)(T_FIRST + q), k == MM6_TANK_BALLOON || k == MM6_TANK_WIRE ? 2 : 0};
    return 4;
}
/* A screw's tile q (0-3 the big one's, 4 the small one), each dot its colour in MM9's and MM10's item set, which has none of its own: 1-3 the
 * row of who plays (black, light, dark), 6 and 7 the next one (white, skin: its head). NULL without the files. */
static const uint8_t *screw_dots(int q)
{
    static uint8_t px[5][64];
    static int known;
    if (!known) {
        uint32_t n;
        const uint8_t *f = mm6_en9x_part(1, SET_SCREW, &n);
        Spr9 sp[5];
        if (!f || n < 20 || frame_sprites(SET_SCREW, 12, sp, 4) != 4 || frame_sprites(SET_SCREW, 11, sp + 4, 1) != 1) return NULL;
        const uint32_t head = be32(f) == 12 ? 12 : 20;
        for (int k = 0; k < 5; ++k) for (int b = 0; b < 64; ++b) {
            const uint32_t at = head + (uint32_t)sp[k].tile * 32 + (uint32_t)(b / 2);
            px[k][b] = (uint8_t)(at < n ? f[at] >> (b & 1 ? 4 : 0) & 7 : 0);
        }
        known = 1;
    }
    return px[q];
}
static void screw_tile(int q, uint8_t out[16])                /* for the console, which has one row for it: the head in the light colour */
{
    const uint8_t *px = screw_dots(q);
    memset(out, 0, 16);
    for (int b = 0; px && b < 64; ++b) {
        const int v = px[b] > 3 ? 2 : px[b];
        out[b >> 3] |= (uint8_t)((v & 1) << (7 - (b & 7))); out[8 + (b >> 3)] |= (uint8_t)((v >> 1) << (7 - (b & 7)));
    }
}
/* is a sprite with this tile and these attributes a screw (others use its tiles: READY, Eddie)? Its dots as above. known: it is one of mm6_shop_aside's */
const uint8_t *mm6_shop_screw(int tile, int attr, int known)
{
    uint8_t t[16];
    if (!s_on || tile < T_FIRST || tile > T_FIRST + 4 || attr & 0xC3) return NULL;
    if (known) return screw_dots(tile - T_FIRST);
    screw_tile(tile - T_FIRST, t);
    for (int b = 0; b < 16; ++b) if (mm6_view_chr(0x1000 + tile * 16 + b) != t[b]) return NULL;
    return screw_dots(tile - T_FIRST);
}
int mm6_shop_aside(int s, Mm6Aside a[4])
{
    Mm6Aside o[4];
    int n = 0;
    if (!mm6_shop_ready() || S.open) return 0;
    for (int i = 0, m = small_item(s, o); i < m; ++i) if ((o[i].x < CAM_X || o[i].x > CAM_X + 248) && o[i].y >= 0 && o[i].y < 0xEF) a[n++] = o[i];
    return n;
}
/* 3F:E1E1, before MM6 draws the objects */
static int on_sprites(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    unhide();
    s_want_set = -1; s_want_small = 0; s_pass = 1;
    if (!mm6_shop_ready() || S.open) return 0;
    const Play *p = &S.play;
    int cam = CAM_X, t = R(0xF3);
    if (p->eddie)                                             /* the E-tanks' blink frame uses $9E: hold their animation */
        for (int s = 8; s <= 0x15; ++s) if (!mm6_tanks_kind(s)) { W(0x0510 + s, 0); W(0x0555 + s, 2); }
    if (for_bass()) { }                                       /* [BASS] mm6_shop_helper */
    else if (p->beat) {
        if (p->beat == 3) show_play(SET_BEAT, motion_frame(SET_BEAT, 1, t % 54, NULL), p->beat_x - cam, p->beat_y >> 8, 0, 0);
        else show_play(SET_BEAT, motion_frame(SET_BEAT, 0, t % 54, NULL), p->beat_x - cam, (p->beat_y >> 8) - 22, !(R(0x03B7) & 0x40), 0);
    } else if (p->eddie)
        show_play(SET_EDDIE, p->eddie == ED_OPEN ? motion_frame(SET_EDDIE, 2, p->eddie_timer, NULL) : 0, p->eddie_x - cam, p->eddie_y, !p->eddie_right, best_row(SET_EDDIE, 0));
    for (int s = 8; s <= 0x15; ++s) {
        int k = mm6_tanks_kind(s), f = R(0x03B7 + s);
        if (k < MM6_TANK_SCREW_S) continue;
        Mm6Aside o[4];
        const int n = small_item(s, o);
        if (n) s_want_small = k == MM6_TANK_BALLOON ? 2 : k == MM6_TANK_WIRE ? 3 : 1;
        for (int q = 0; q < n; ++q) oam(o[q].x - cam, o[q].y, o[q].tile, o[q].attr);
        if (!(f & 1)) { W(0x03B7 + s, f | 1); s_hidden |= 1u << s; }   /* MM6's E-tank picture stays out; back at E41C */
    }
    return 0;
}
int mm6_shop_rescued(void) { return S.play.beat == 1 || S.play.beat == 2; }
int mm6_shop_helper(Mm6ShopHelper out[2])
{
    const Play *p = &S.play;
    const int cam = CAM_X;
    int n = 0;
    if (!mm6_shop_ready() || S.open || !for_bass()) return 0;
    if (p->beat == 3) out[n++] = (Mm6ShopHelper){3, 0, p->beat_x - cam, p->beat_y >> 8, 0};
    else if (p->beat) out[n++] = (Mm6ShopHelper){6, 240 - p->beat_timer, p->beat_x - cam, (p->beat_y >> 8) + 10, 0};
    if (p->eddie) {                                           /* beam, landing, waiting, the howl, off again */
        const int t = p->eddie == ED_STAND ? 30 - p->eddie_timer : p->eddie == ED_OPEN ? p->eddie_timer : 99;
        const int m = p->eddie == ED_FALL || p->eddie == ED_LEAVE ? 3 : p->eddie == ED_STAND ? (t < 10 ? 4 : 0) : 2;
        out[n++] = (Mm6ShopHelper){m, t, p->eddie_x - cam, p->eddie_y - 2, p->eddie_right};
    }
    return n;
}
/* [ZERO] the customer is he: painted over the screen, as Bass and his keeper are */
int mm6_shop_zero(void) { return S.open && !S.fade && mm6_zero_selected(); }
int mm6_shop_people(int *keeper, int *customer, int *tick)
{
    if (!S.open || S.fade || !for_bass()) return 0;
    const int glad = S.mode == M_SAY && S.say == SAY_THANKS;
    *keeper = glad ? 1 : 2; *customer = glad ? 6 : 0; *tick = S.tick;
    return 1;
}
/* The faces on the icons: the two colour rows of the icons have no skin and no fair hair, so those dots are painted over the picture
 * (mm6_select_paint): set $39's colours 7 and 14, and all of Proto Man's and Bass's. NULL: are they on the screen? */
int mm6_shop_faces(void (*dot)(void *, int, int, uint32_t), void *ctx)
{
    uint32_t size;
    const uint8_t *f = mm6_en9x_part(1, SET_ICON, &size);
    if (!S.open || S.fade || for_bass() || !f || size < 20 || cyc_render_palette(8 + 1) != k_icon_pal[0][1]) return 0;   /* (the colours are on the screen a frame after the icons) */
    const uint32_t head = be32(f) == 12 ? 12 : 20, pal = head + be16(f + 4) * 8u;
    for (int c = S.view; dot && c < S.view + SHOWN; ++c) for (int r = 0; r < 2; ++r) {
        const int i = at_place(r, c), col = icon_at(c);      /* (as draw) */
        const int x0 = 8 * col, y0 = 8 * (ICON_ROW + r * ICON_ROWS);
        if (c >= row_len(r) || !col) continue;
        uint32_t px[256];
        if (i == I_PROTO || i == I_BASS || i == I_ZERO) {
            if (face_px(i, px)) for (int b = 0; b < 256; ++b) if (px[b]) dot(ctx, x0 + (b & 15), y0 + (b >> 4), 0xFF000000u | px[b]);
            continue;
        }
        Spr9 sp[ICON_CAP];
        uint8_t done[256] = {0};
        int n;
        if (icon_sprites(i, sp, &n) != SET_ICON) continue;
        for (int q = 0; q < n; ++q) for (int b = 0; b < 64; ++b) {
            const uint32_t at = head + (uint32_t)sp[q].tile * 32 + (uint32_t)(b / 2);
            const int v = at < pal && pal + 32 <= size ? f[at] >> (b & 1 ? 4 : 0) & 15 : 0;
            const int x = sp[q].x + (sp[q].flip & 0x40 ? 7 - (b & 7) : b & 7), y = sp[q].y + (sp[q].flip & 0x80 ? 7 - (b >> 3) : b >> 3);
            if (!v || x < 0 || x > 15 || y < 0 || y > 15 || done[16 * y + x]) continue;
            done[16 * y + x] = 1;                            /* (the first sprite is in front) */
            if (v == 7 || v == 14) dot(ctx, x0 + x, y0 + y, 0xFF000000u | rgb555(be16(f + pal + 2 * v)));
        }
    }
    return 1;
}
/* The items once more over the finished picture, faces and all: what he cannot buy is grey, and the prices get the picture's yellow. The console has no
 * colours left for either. One of three digits also moves half a letter, to the middle under its icon. The cursor is a sprite and stays in front.
 * NULL: are they on the screen? */
int mm6_shop_shade(uint32_t *out, int width, int origin)
{
    if (!S.open || S.fade || cyc_render_palette(8 + 1) != icon_pal(0)[1]) return 0;
    if (!out) return 1;
    const uint32_t RGB = 0xFFFFFF, black = cyc_render_color(0) & RGB, white = cyc_render_color(8 + 1) & RGB, yellow = cyc_render_color(1) & RGB;
    for (int c = S.view; c < S.view + SHOWN; ++c) for (int r = 0; r < 2; ++r) {
        const int col = icon_at(c), x0 = origin + 8 * col, y0 = 8 * (ICON_ROW + r * ICON_ROWS);
        if (c >= row_len(r) || !col || x0 < 8 || x0 + 24 > width) continue;
        const int i = at_place(r, c), no = cannot(i);
        for (int b = 0; no && b < 256; ++b) {
            uint32_t *p = &out[(y0 + (b >> 4)) * width + x0 + (b & 15)];
            if ((*p & RGB) != black) *p = 0xFF000000u | (uint32_t)(44 + light(*p & RGB) * 88 / 2550) * 0x010101u;
        }
        char t[12];
        const uint32_t ink = 0xFF000000u | (no ? 0x686868u : yellow);
        label(i, t);
        const char *s = mm6_tr(t);
        uint8_t g[3][8];
        const int three = strlen(s) == 3 && glyph(s[0], g[0]) && glyph(s[1], g[1]) && glyph(s[2], g[2]);
        for (int y = 0; y < 8; ++y) {
            uint32_t *p = &out[(y0 + 16 + y) * width + x0 - 8];
            for (int x = 0; x < 24; ++x) if ((p[x] & RGB) == white) p[x] = three ? 0xFF000000u | black : ink;
            for (int x = 0; three && x < 24; ++x) if (g[x >> 3][y] >> (7 - (x & 7)) & 1 && (p[x + 4] & RGB) == black) p[x + 4] = ink;
        }
    }
    return 1;
}
void mm6_shop_frame(void)
{
    if (!s_on || cyc_mod_isolated() || S.open) return;
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!s_pass) return;
    s_pass = 0;
    uint8_t want[6][16], pal[4];
    int have_tile[6] = {0};
    if (!chr || len < 0x2000) return;
    if (s_want_set >= 0) {
        Spr9 sp[8];
        int n = frame_sprites((unsigned)s_want_set, s_want_frame, sp, 8), max = s_want_set == SET_EDDIE ? 6 : 4, k = 0;
        for (int i = 0; i < 4; ++i) pal[i] = R(PAL_BUF + 16 + 4 * s_want_pal + i);
        for (int i = 0; i < n && k < max; ++i) {
            if (n > max && i == 2) continue;
            convert((unsigned)s_want_set, sp[i].tile, pal, 0, want[k]); have_tile[k++] = 1;
        }
    } else if (s_want_small > 1 && mm6_crossover_mm4()) {     /* MM4's Balloon and Wire items: animations $52 and $51 of its bank $0D, two pictures of 7 frames */
        static const uint16_t at[2][4] = {{0x7940, 0x7950, 0x79C0, 0x79D0}, {0x7960, 0x7970, 0x79E0, 0x79F0}};
        for (int q = 0; q < 4; ++q) { memcpy(want[q], mm6_crossover_mm4() + at[R(0xF3) / 7 & 1][q] - (s_want_small == 3 ? 0x40 : 0), 16); have_tile[q] = 1; }
    } else if (s_want_small) {
        for (int q = 0; q < 5; ++q) { screw_tile(q, want[q]); have_tile[q] = 1; }
    }
    for (int i = 0; i < 6; ++i) {
        if (!have_tile[i]) {
            if (!(S.play.dirty >> i & 1)) continue;
            S.play.dirty &= (uint8_t)~(1 << i);
            if (memcmp(chr + 0x1000 + (T_FIRST + i) * 16, S.play.last[i], 16)) continue;   /* another screen's tiles */
            if (!mm6_tanks_common_tile(T_FIRST + i, want[i])) continue;
        } else { S.play.dirty |= (uint8_t)(1 << i); memcpy(S.play.last[i], want[i], 16); }
        if (memcmp(chr + 0x1000 + (T_FIRST + i) * 16, want[i], 16)) poke_tile(256 + T_FIRST + i, want[i]);
    }
}

/* ---- savestate --------------------------------------------------------------------------------- */
#define SS_HEAD (4 + MM6_SHOP_SAVE + (int)sizeof(Play) + 4)
#define SS_OPEN (8 + 6 + CHR_BYTES + NT_BYTES + PAL_BYTES + OAM_BYTES)
static int ss_get(uint8_t *out, int cap)
{
    static const uint8_t none[MM6_SHOP_SAVE + sizeof(Play)];
    uint8_t *o = out;
    uint8_t own[MM6_SHOP_SAVE];
    mm6_shop_save(own);
    if (!S.open && !memcmp(own, none, sizeof own) && !memcmp(&S.play, none, sizeof S.play) && !s_hidden) return 0;
    if (cap < SS_HEAD + (S.open ? SS_OPEN : 0)) return -1;
    memcpy(o, "SHP1", 4); o += 4;
    memcpy(o, own, sizeof own); o += sizeof own;
    memcpy(o, &S.play, sizeof S.play); o += sizeof S.play;
    for (int i = 0; i < 4; ++i) *o++ = (uint8_t)(s_hidden >> 8 * i);
    if (!S.open) return SS_HEAD;
    uint8_t h[14] = {S.open, (uint8_t)(S.col | S.row << 4 | S.view << 5), S.mode, S.say, S.roll_turn, S.mega_turn, S.fade, S.closing, (uint8_t)S.shown, (uint8_t)(S.shown >> 8),
                     (uint8_t)S.tick, (uint8_t)(S.tick >> 8), (uint8_t)S.turn_tick, (uint8_t)(S.turn_tick >> 8)};
    memcpy(o, h, 14); o += 14;
    memcpy(o, S.chr, CHR_BYTES); o += CHR_BYTES;
    memcpy(o, S.nt, NT_BYTES); o += NT_BYTES;
    memcpy(o, S.pal, PAL_BYTES); o += PAL_BYTES;
    memcpy(o, S.oam, OAM_BYTES);
    return SS_HEAD + SS_OPEN;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || (len != SS_HEAD && len != SS_HEAD + SS_OPEN) || memcmp(in, "SHP1", 4) || !own_ok(in + 4)) return 0;
    Play p;
    memcpy(&p, in + 4 + MM6_SHOP_SAVE, sizeof p);
    if (p.guard_on > 1 || p.eddie > ED_LEAVE || p.eddie_want > 1 || p.beat > 3) return 0;
    const uint8_t *h = in + SS_HEAD;
    return len == SS_HEAD || (h[0] == 1 && h[2] <= M_SAY && h[3] <= SAY_LAST && h[6] <= 3 && h[7] <= 1 && (h[8] | h[9] << 8) <= SCREWS_MAX);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&S, 0, sizeof S);
    s_hidden = 0; s_built = 0; s_want_set = -1; s_want_small = 0;
    if (!len) return 1;
    mm6_shop_restore(in + 4);
    memcpy(&S.play, in + 4 + MM6_SHOP_SAVE, sizeof S.play);
    const uint8_t *o = in + 4 + MM6_SHOP_SAVE + sizeof S.play;
    for (int i = 0; i < 4; ++i) s_hidden |= (uint32_t)*o++ << 8 * i;
    if (len == SS_HEAD) return 1;
    S.open = 1; S.col = o[1] & 15; S.row = o[1] >> 4 & 1; S.view = o[1] >> 5; S.mode = o[2]; S.say = o[3]; S.roll_turn = o[4]; S.mega_turn = o[5]; S.fade = o[6]; S.closing = o[7];
    S.shown = (uint16_t)(o[8] | o[9] << 8); S.tick = (uint16_t)(o[10] | o[11] << 8); S.turn_tick = (uint16_t)(o[12] | o[13] << 8);
    o += 14;
    memcpy(S.chr, o, CHR_BYTES); o += CHR_BYTES;
    memcpy(S.nt, o, NT_BYTES); o += NT_BYTES;
    memcpy(S.pal, o, PAL_BYTES); o += PAL_BYTES;
    memcpy(S.oam, o, OAM_BYTES);
    return 1;
}
/* The charge keeper. A hit (38:84B0) takes the charge off and ends its glow (the task's state: its stack stays) before the first frame of the knockback
 * (38:8504), where they are put back. MM6 leaves the charge alone while he is hurt; with B let go meanwhile the shot goes as soon as he can shoot again.
 * Both happen in one go, with no frame's end between: nothing for a save state. */
enum { CHARGED = 0x9E, GLOW_TASK = 0x22, METER = 0xA5 };
static struct { uint8_t charge, task, meter; } s_hit;
void mm6_shop_hit(void)
{
    s_hit.charge = 0;
    if (!active() || !(S.own.on & F_KEEP) || R(CHARGED) & 0x80) return;   /* ($FF: the Power adapter's punch) */
    s_hit.charge = (uint8_t)R(CHARGED); s_hit.task = (uint8_t)R(GLOW_TASK); s_hit.meter = (uint8_t)R(METER);
    TRACE("hit: the charge of %d stays\n", s_hit.charge);
}
/* [MM8] 38:8504, each frame of MM6's knockback, its x speed just read into $EB / $ED (mm6_proto.c doubles it there: 0 stays 0) */
static int on_knockback(uint16_t a)
{
    (void)a;
    if (active() && S.own.on & F_SHIELD) { W(0xEB, 0); W(0xED, 0); }
    if (s_hit.charge) { W(CHARGED, s_hit.charge); W(GLOW_TASK, s_hit.task); W(METER, s_hit.meter); s_hit.charge = 0; }
    return 0;
}
/* [MM8] 38:83D9, the climb's move (JSR E4D1), its y speed (+-1.30) in $EC / $EE: every game's ladders, each character */
static int on_climb(uint16_t a)
{
    (void)a;
    if (active() && S.own.on & F_STEP) { const int v = (int16_t)(R(0xEE) << 8 | R(0xEC)) * 2; W(0xEC, v); W(0xEE, v >> 8); }
    return 0;
}
/* 3B:94CA, one unit of a health pickup (2 or 10 of them, each a call): the tank charger takes the ones he has no room for.
 * MM6 fills his last unit again then: its sound and its wait, as with any refill (user, 2026-12-22) */
static int on_health(uint16_t a)
{
    (void)a;
    if (!active() || !(S.own.on & F_CHARGER) || R(HP) != CHARGE_FULL - 1 || R(ETANKS) >= TANKS_MAX) return 0;
    W(HP, CHARGE_FULL - 2);
    if (++S.own.charge >= CHARGE_FULL) { S.own.charge = 0; W(ETANKS, R(ETANKS) + 1); s_filled = 1; }
    TRACE("charge %d, tanks %d\n", S.own.charge, R(ETANKS));
    return 0;
}
int mm6_shop_charge(void) { return S.own.charge; }
static const char *const k_hooks[] = {"mm6.shop.health", "mm6.shop.knockback", "mm6.shop.climb", "mm6.shop.objects", "mm6.shop.player", "mm6.shop.damage", "mm6.shop.spikes-floor",
                                      "mm6.shop.spikes-side", "mm6.shop.stage", "mm6.shop.sprites", "mm6.shop.no-drop"};
void mm6_shop_enable(int on)
{
    s_on = on != 0;
    memset(&S, 0, sizeof S);
    s_hidden = 0; s_built = 0; s_want_set = -1; s_want_small = 0;
    for (unsigned i = 0; i < sizeof k_hooks / sizeof k_hooks[0]; ++i) nes_mod_set_function_hook_enabled(k_hooks[i], mm6_shop_ready());
}
void mm6_shop_register(void)
{
    nes_mod_register_function_entry_plugin("mm6.shop.objects", 0xE41C, on_objects);
    nes_mod_register_function_entry_plugin("mm6.shop.player", 0x8EF7, on_player);
    nes_mod_register_function_entry_plugin("mm6.shop.damage", 0x8F80, on_damage);
    nes_mod_register_function_entry_plugin("mm6.shop.spikes-floor", 0x8A89, on_spikes);
    nes_mod_register_function_entry_plugin("mm6.shop.spikes-side", 0x8AFF, on_spikes);
    nes_mod_register_function_entry_plugin("mm6.shop.stage", 0xCDC3, on_stage_load);
    nes_mod_register_function_entry_plugin("mm6.shop.sprites", 0xE1E1, on_sprites);
    nes_mod_register_function_entry_plugin("mm6.shop.no-drop", 0x820F, on_no_drop);
    nes_mod_register_function_entry_plugin("mm6.shop.health", 0x94CA, on_health);
    nes_mod_register_function_entry_plugin("mm6.shop.knockback", 0x8504, on_knockback);
    nes_mod_register_function_entry_plugin("mm6.shop.climb", 0x83D9, on_climb);
    nes_mod_register_savestate_hook("mm6.shop", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.shop", ss_valid);
}
/* (in every save state: mm6_keep.h) */
NES_MOD_CONSTRUCTOR(keep_mm6_shop)
{
    MM6_KEEP("shop.slide", s_slide);
    MM6_KEEP("shop.slide-t", s_slide_t);
    MM6_KEEP("shop.filled", s_filled);
    MM6_KEEP("shop.was", s_was);
    MM6_KEEP("shop.due", s_due);
}

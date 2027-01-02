/* Mega Man 2's, 3's, 4's and 5's weapons in MM6: more pages of MM6's weapon menu.
 * Weapons 1-8 are MM2's, 9-19 MM3's (8 weapons + Rush Coil/Jet/Marine),
 * 20-22 MM2's items, 23-32 MM4's (8 weapons + Wire, Balloon), 33-42 MM5's
 * (8 weapons + Super Arrow, Beat), 43-49 MM1's (Cutter, Super Arm, Ice, Bomb,
 * Fire, Thunder, Magnet; menu page 7); see mm6_weapons_ai.h,
 * tools/crossover/mm3/MM3_WEAPONS.md, tools/crossover/mm4/MM4_WEAPONS.md,
 * tools/crossover/mm5/MM5_WEAPONS.md and tools/crossover/mm1/MM1_WEAPONS.md.
 *
 * MM5 and MM1 weapons (33-49, "shared") share ONE $0699 value ($3E) and one
 * live energy byte ($06C6, W5_LIVE): no free RAM is left at $0688 + v. Which
 * shared weapon it is (s5_cur 1-17) and the others' energies (s5_en) are
 * savestate-hooked C state; the live byte always holds the energy of weapon
 * 32 + s5_cur (sel5()).
 *
 * Notes: tools/crossover/weapons/MM6_WEAPON_NOTES.md (MM6 side, the plan in
 * section 10) and MM2_WEAPONS.md (MM2 side). The weapon files and their API:
 * mm6_weapons_ai.h.
 *
 * - Ownership: MM2 boss k beaten (mm6_bosses_beaten) = weapon k owned; its
 *   energy $06AF+k is refilled at every stage entry (hook 3B:BA3F), like
 *   MM6's own weapons.
 * - Menu: one strip of weapon columns (MM1 .. MM6, then Rush + items) that
 *   Left / Right scroll at the screen's edge (hook 38:9477); two columns show
 *   in MM6's layout, so the stock cursor, highlight and ownership skip work:
 *   $0688-$0691 hold the shown cells' energies (MM6's own kept in s_nat) and
 *   rows 9-19 are redrawn. Open (38:9363, before the fade in) shows the selected weapon's columns;
 *   close (38:958E) restores the bytes and keeps $0699 = 0 for a crossover pick
 *   so MM6 loads its normal palette and tiles; 38:95F8 then sets $0699.
 * - Firing: hook 38:856A (every frame); shots: hook 3F:E482 for slots 1-7;
 *   Mega Man's colours: hook 3E:C9EF (palette set $B0 = an MM2 weapon); shot
 *   tiles $71-$7F poked every stage frame (hook 3F:E41C) while selected;
 *   scenes that reload weapon gfx by $0699 (39:9AC4-9AE5) see $0699 = 0.
 * - Damage: shot byte $E0 | n; mm6_enemies.c asks mm6_weapons_mm2_damage for
 *   MM2 enemies and bosses; MM6 Robot Masters / fortress bosses take 1 (read
 *   overrides of their id-E table entries, installed with the crossover). */
#include "cyc_render.h"
#include "mm6_sellook.h"
#include "mm6_lang.h"
#include "mm6_cheats.h"
#include "mm6_wname.h"
#include "mm6_adapt.h"
#include "mm6_weapons.h"
#include "mm6_stats.h"
#include "mm6_weak.h"
#include "mm6_weapons_ai.h"
#include "mm6_wpose.h"
#include "mm6_bosses.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_set3.h"
#include "mm6_cells.h"
#include "mm6_crossover5.h"
#include "mm6_enemies.h"
#include "mm6_proto.h"
#include "mm6_char.h"
#include "mm6_zero.h"
#include "mm6_bass.h"
#include "mm6_exit.h"
#include "mm6_items.h"
#include "mm6_shop.h"
#include "mm6_options.h"
#include "mm6_rm7fc.h"
#include "mm6_tanks.h"
#include "mm6_world.h"
#include "mm6_wily2.h"
#include "mm6_wily3.h"
#include "cyc_core.h"
#include "cyc_ring.h"
#include "mod_function_hooks.h"
#include "mm6_keep.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BANK_PHYS 144u
#define BANK_ALIAS 0x70u
#define BANK4_PHYS MM6X_WEAPONS4               /* MM4 kinds: second sprite bank pair */
#define BANK4_ALIAS 0xE0u
#define BANK5_PHYS MM6X_WEAPONS5               /* MM5 kinds: third sprite bank pair */
#define BANK5_ALIAS 0xE2u
#define BANK1_PHYS MM6X_WEAPONS1               /* MM1 kinds: fourth sprite bank pair */
#define BANK1_ALIAS 0xE4u
#define BANK7_PHYS MM6X_WEAPONS7               /* [MM7] its kinds: fifth sprite bank pair */
#define BANK7_ALIAS 0xE8u                      /* ($E6 / $E7: MM1's music driver) */
#define VAL5 0x3E                              /* $0699 of every MM5 weapon (energy $06C6 = W5_LIVE) */
#define EXPL_BANK 0x20                         /* MM6's sprite bank of type $17's small explosion */
#define EXPL_FS 9
#define CARRIER 0x81                  /* MM6's Yamato spear type: AI bank $38, mover 38:9AF7 */
#define PAL_SET 0xB0                  /* $AE while an MM2 weapon is selected */

enum {
    O_TYPE = 0x03A0, O_FLAGS = 0x03B7, O_DIR = 0x03CE, O_CONT_HI = 0x0413, O_CONT_LO = 0x042A, O_BANK = 0x0441,
    O_SPRBANK = 0x0458, O_XPAGE = 0x046F, O_X = 0x0486, O_XSUB = 0x049D, O_YPAGE = 0x04B4, O_Y = 0x04CB,
    O_YSUB = 0x04E2, O_ANIM_LEN = 0x04F9, O_ANIM_PAIR = 0x0510, O_ANIM_HI = 0x0527, O_ANIM_LO = 0x053E,
    O_ANIM_TIMER = 0x0555, O_INBOX = 0x056C, O_CLASS = 0x0583, O_HITBOX = 0x059A, O_VXSUB = 0x05B1,
    O_VX = 0x05C8, O_VYSUB = 0x05DF, O_VY = 0x05F6, O_PHASE = 0x060D, O_TIMER = 0x0624,
};
/* per shot slot 1-7 (index slot-1) */
#define W_GET 0x0698                  /* weapon-get screen running for MM2 weapon k (free in MM6) */
static void poke_tiles(int k);
static int buster_tiles(void);
static int mm1_busy(void);
static uint8_t s_scene;                                  /* the adaptor's screen: 1 from the menu's slide on until it closes */
static uint8_t s_page, s_saved[9], s_cols[20], s_ncols, s_view, s_swapped, s_pick, s_nat[10], s_oam_y[65];
/* speeds in free RAM; the kind (+1) and aux in MM6's slot fields $05B1 / $03E5,
 * which the carrier's mover 38:9AF7 and 8FDF never use for the shot itself
 * (S_KIND + slot - 1 = $05B1 + slot) */
enum { S_VXL = 0x06C8, S_VXH = 0x06CF, S_VYL = 0x06D6, S_VYH = 0x06DD, S_KIND = 0x05B2, S_AUX = 0x03E6 };
#define EXPL_MARK 0xFE                         /* S_AUX of a visual-only explosion (wpn_explosion_at) */

static int s_built, s_built4, s_built5, s_built1, s_built7, s_on;
static const uint8_t *s_mm2, *s_mm3, *s_mm4, *s_mm5, *s_mm1;
/* MM5 + MM1 (savestate): the shared weapon whose energy is in W5_LIVE (1-18 =
 * weapon 32 + s5_cur, 0 none), the others' energies, Beat letter plates picked
 * up (bit j = letter j), $0699 kept while a scene reloads gfx (was RAM $06C6,
 * now W5_LIVE), and MM1's Magnet Beam picked up (s1_magnet) */
#define SHARED_N MM6_WEAPONS_SHARED /* 44 */                             /* (33-76) */
static uint8_t s5_cur, s5_en[SHARED_N], s5_letters, s_stash, s1_magnet, s9_won, s10_won, s7_won, s7_plates;   /* s9_won: [MM9] bosses whose weapon is won, bit = stage slot (mm6_weapons_mm9); s10_won: [MM10]'s (mm6_weapons_mm10); s7_won: [MM7]'s */
/* MM1 Ice Slasher (savestate): frames each enemy slot 8-$15 stays frozen, and
 * the object type it was frozen as (a new object in the slot is not frozen) */
#define FRZ_N 14
static uint8_t s1_frz[FRZ_N], s1_frz_type[FRZ_N];
/* [MM9] Black Hole Bomb (savestate record "mm6.wpndrag", only while something is caught): per enemy slot 8-$15 the type it was
 * caught as (0 none), its class before that ($00 = it outlived the middle: not caught again), and the middle of its hole */
typedef struct { uint8_t type, cls, xpage, x, y; } Drag;
static Drag s_drag[FRZ_N];
/* [B1b] hostile owner (mm6_weapons.h "foe"; the Copy Robot, mm6_boss1w_copy.c). Savestate record
 * "mm6.wpnfoe": f_mask bit s = shot slot s (1-7) belongs to the foe; f_owner = its enemy slot (0 none);
 * f_proxy = the enemy slot MM6's contact check meets when a foe shot touches Mega Man; f_dmg its damage;
 * f_new / f_held = the foe's pad this frame (wpn_buttons_new / _held in a foe call); f_bank = the foe's
 * copy of the weapon-wide RAM $06F2-$06FF (W_TIMER .. W_MISC), swapped in for a foe call so the player's
 * own weapon state is never touched. s_foe (frame-local, 0 between calls) = a foe call runs now; s_foe_x
 * = the x of the foe shot being run (the knockback side). With f_mask = 0 nothing below changes. */
#define F_BANK 0x06F2
#define F_BANK_N 14
static uint8_t f_mask, f_owner, f_proxy, f_dmg, f_new, f_held, f_bank[F_BANK_N];
static int s_foe, s_foe_x;
/* menu: the crossover weapon chosen there (applied after the close; savestate). The menu's strip and
 * view: "the weapon menu" below. */
static uint8_t s_pending;
#define NPAGES 8                               /* (old savestates' page menu: pages 0-7) */
const uint8_t *mm6_en9x_weapon_chr(void);          /* mm6_enemies9x.h (its object names clash with ours) */
const uint8_t *mm6_en9x_weapon_hues(unsigned tile);
const uint8_t *mm6_rm7_weapon_chr(void);           /* [MM7] mm6_wpn7.c */
static const uint8_t *src_of(int k)
{
    int g = k_wpn[k - 1].game;
    if (g == 9) return s_built1 ? mm6_en9x_weapon_chr() : NULL;   /* [MM9] converted tiles */
    if (g == 7) return s_built7 ? mm6_rm7_weapon_chr() : NULL;    /* [MM7] likewise */
    if (g == 1) return s_built1 ? s_mm1 : NULL;   /* MM1 PRG (CHR-RAM game: tiles are PRG data) */
    return g == 5 ? (s_built5 ? s_mm5 : NULL) : g == 4 ? (s_built4 ? s_mm4 : NULL) : g == 3 ? s_mm3 : s_mm2;
}
/* framesets per sprite bank pair (0: $70/$71 MM2+MM3, 1: $E0/$E1 MM4, 2: $E2/$E3 MM5, 3: $E4/$E5 MM1,
 * 4: $E6/$E7 [MM7]) */
enum { WPN_PAIRS = 5 };
static uint16_t s_fs_ptr[WPN_PAIRS][256];
static uint8_t s_fs_len[WPN_PAIRS][256], s_fs_empty[WPN_PAIRS][256], s_fs_base[WPN_KINDS];
static uint8_t s_hbw[0x69], s_hbh[0x69];
static uint16_t s_expl_ptr;
static uint8_t s_expl_len, s_expl_frames;
static int bank_of(int ki) { return ki >= WPN_KINDS7_FIRST ? 4 : ki >= WPN_KINDS1_FIRST ? 3 : ki >= WPN_KINDS5_FIRST ? 2 : ki >= WPN_KINDS4_FIRST; }
static uint8_t alias_of(int ki) { static const uint8_t a[WPN_PAIRS] = {BANK_ALIAS, BANK4_ALIAS, BANK5_ALIAS, BANK1_ALIAS, BANK7_ALIAS}; return a[bank_of(ki)]; }
/* $0699 value of weapon k and back (k 1-22: $27 + k; 23-32: $45 + k; 33-76: $3E, s5_cur) */
static int is_shared(int k) { return k >= MM6_WEAPONS_MM5_FIRST && k <= MM6_WEAPONS_MM5_FIRST + SHARED_N - 1 && k <= WPN_COUNT; }
static int is5(int k) { return k >= MM6_WEAPONS_MM5_FIRST && k < MM6_WEAPONS_MM1_FIRST; }   /* MM5's own (33-42) */
static int val_of(int k) { return k <= 22 ? 0x27 + k : is_shared(k) ? VAL5 : 0x45 + k; }
static int k_of(int v)
{
    if (v == VAL5) return s5_cur >= 1 && s5_cur <= SHARED_N ? 32 + s5_cur : 0;
    return v >= 0x28 && v <= 0x3D ? v - 0x27 : v >= 0x5C && v <= 0x45 + 32 ? v - 0x45 : 0;
}
static uint16_t ea(int k) { return (uint16_t)(0x0688 + val_of(k)); }   /* energy byte (MM5: the live one) */
/* energy of weapon k ($80 not owned); shared: the live byte for weapon 32 + s5_cur, else s5_en */
static uint8_t en_get(int k) { return is_shared(k) && s5_cur != k - 32 ? s5_en[k - 33] : R(ea(k)); }
static void en_set(int k, int v)
{
    if (is_shared(k) && s5_cur != k - 32) s5_en[k - 33] = (uint8_t)v;
    else W(ea(k), v);
}
/* shared (MM5 / MM1) weapon k becomes the one in the live byte */
static void sel5(int k)
{
    if (!is_shared(k) || s5_cur == k - 32) return;
    if (s5_cur >= 1 && s5_cur <= SHARED_N) s5_en[s5_cur - 1] = R(W5_LIVE);
    s5_cur = (uint8_t)(k - 32);
    W(W5_LIVE, s5_en[k - 33]);
}

static const WpnDef *def_of(int k)
{
    static const WpnDef *(*const f[WPN_COUNT])(void) = {mm6_wpn_heat, mm6_wpn_air, mm6_wpn_wood, mm6_wpn_bubble,
        mm6_wpn_quick, mm6_wpn_flash, mm6_wpn_metal, mm6_wpn_crash, mm6_wpn3_needle, mm6_wpn3_magnet, mm6_wpn3_gemini,
        mm6_wpn3_hard, mm6_wpn3_top, mm6_wpn3_snake, mm6_wpn3_spark, mm6_wpn3_shadow, mm6_wpn3_coil, mm6_wpn3_jet,
        mm6_wpn3_marine, mm6_wpn_item1, mm6_wpn_item2, mm6_wpn_item3, mm6_wpn4_flash, mm6_wpn4_rain, mm6_wpn4_drill,
        mm6_wpn4_pharaoh, mm6_wpn4_ring, mm6_wpn4_dust, mm6_wpn4_dive, mm6_wpn4_skull, mm6_wpn4_wire, mm6_wpn4_balloon,
        mm6_wpn5_gravity, mm6_wpn5_water, mm6_wpn5_stone, mm6_wpn5_gyro, mm6_wpn5_star, mm6_wpn5_charge,
        mm6_wpn5_napalm, mm6_wpn5_crystal, mm6_wpn5_arrow, mm6_wpn5_beat, mm6_wpn1_cutter, mm6_wpn1_arm, mm6_wpn1_ice,
        mm6_wpn1_bomb, mm6_wpn1_fire, mm6_wpn1_thunder, mm6_wpn1_magnet, mm6_wpn9_concrete,
        mm6_wpn9_magma, mm6_wpn9_hornet, mm6_wpn9_hole, mm6_wpn9_tornado, mm6_wpn9_jewel, mm6_wpn9_trident, mm6_wpn9_plug,
        mm6_wpn10_blade, mm6_wpn10_shield, mm6_wpn10_spike, mm6_wpn10_bomb, mm6_wpn10_wool, mm6_wpn10_striker, mm6_wpn10_wheel,
        mm6_wpn10_blaze, mm6_wpn10_mirror, mm6_wpn10_screw, mm6_wpn10_cracker,
        mm6_wpn7_wrap, mm6_wpn7_coil, mm6_wpn7_cracker, mm6_wpn7_claw, mm6_wpn7_bolt, mm6_wpn7_junk, mm6_wpn7_wheel, mm6_wpn7_noise};
    static const WpnDef k_treble = {mm6_bass_treble_fire, NULL, 0, NULL, NULL, NULL};   /* [BASS] in place of Rush Coil */
    if (k == MM6_BASS_TREBLE && src_of(k) && mm6_bass_treble()) return &k_treble;
    return k >= 1 && k <= WPN_COUNT && src_of(k) ? f[k - 1]() : NULL;
}
/* crossover weapon selected: 1-76, else 0 */
static int sel(void) { return s_on ? k_of(R(0x0699)) : 0; }
static int s_tbl_k;
static void boss_tables(int on);
static void boss_tables_of(int k);
static void qa_equip(void);
int mm6_weapons_selected(void) { const int k = mm6_coop_hitter(); return k >= 0 && s_on ? k : sel(); }   /* (co-op: who hit the object that asks) */
int wpn_sel_k(void) { return sel(); }
int wpn_cam_x(void) { return R(0x57) << 8 | R(0x56); }

/* ---- sprite bank (MM6 animation format, as mm6_enemies.c) ---------------- */
static unsigned s_bank_phys;
static uint8_t *bank_at(uint8_t *img, unsigned addr) { return img + s_bank_phys * 0x2000u + (addr - 0x8000u); }

int mm6_weapons_build(uint8_t *img, const uint8_t *mm2, const uint8_t *mm3)
{
    s_mm2 = mm2; s_mm3 = mm3; s_mm4 = mm6_crossover_mm4(); s_mm5 = mm6_crossover_mm5(); s_mm1 = mm6_crossover_mm1();
    s_built = s_built4 = s_built5 = s_built1 = s_built7 = 0;
    mm6_rush_marine_rom(mm3);
    const int mm9 = mm6_en9x_weapon_chr() != NULL;              /* its kind is in MM1's bank pair */
    const int mm7 = mm6_rm7_weapon_chr() != NULL;   /* [MM7] */
    if (!mm2 && !mm3 && !s_mm4 && !s_mm5 && !s_mm1) return 0;
    memcpy(s_hbw, img + 0x7F7DC, sizeof s_hbw); memcpy(s_hbh, img + 0x7F845, sizeof s_hbh);
    {   /* type $17's small explosion: frameset EXPL_FS of sprite bank $20 (as mm6_enemies.c) */
        const uint8_t *b = img + (unsigned)EXPL_BANK * 0x2000u;
        s_expl_ptr = (uint16_t)(b[0x0600 + EXPL_FS] | b[0x0700 + EXPL_FS] << 8);
        s_expl_len = s_expl_ptr >= 0x8000 && s_expl_ptr < 0xC000 ? b[s_expl_ptr - 0x8000] & 0x7F : 0;
        s_expl_frames = 0;
        for (unsigned i = 0; i + 1 < s_expl_len; i += 2) s_expl_frames = (uint8_t)(s_expl_frames + b[s_expl_ptr - 0x8000 + 2 + i]);
        if (s_expl_len != 10 || !s_expl_frames) { fprintf(stderr, "[weapons] MM6 explosion not found\n"); s_expl_len = 0; }
    }
    for (int bk = 0; bk < WPN_PAIRS; ++bk) {
    if (bk == 4 ? !mm7 : bk == 3 ? !s_mm1 && !mm9 : bk == 2 ? !s_mm5 : bk ? !s_mm4 : !mm2 && !mm3) continue;
    s_bank_phys = bk == 4 ? BANK7_PHYS : bk == 3 ? BANK1_PHYS : bk == 2 ? BANK5_PHYS : bk ? BANK4_PHYS : BANK_PHYS;
    memset(bank_at(img, 0x8000), 0, 0x4000);
    unsigned at = 0x8800, sid = 0, fsid = 0;
    #define PUT(v) (*bank_at(img, at++) = (uint8_t)(v))
    static const unsigned k_first[WPN_PAIRS] = {0, WPN_KINDS4_FIRST, WPN_KINDS5_FIRST, WPN_KINDS1_FIRST, WPN_KINDS7_FIRST},
                          k_end[WPN_PAIRS] = {WPN_KINDS4_FIRST, WPN_KINDS5_FIRST, WPN_KINDS1_FIRST, WPN_KINDS7_FIRST, WPN_KINDS};
    for (unsigned k = k_first[bk]; k < k_end[bk]; ++k) {
        const WpnKind *kd = &k_wpn_kind[k];
        if (fsid + kd->frames + 1 > 256 || sid + kd->frames > 256) { fprintf(stderr, "[weapons] too many frames\n"); return 0; }
        s_fs_base[k] = (uint8_t)fsid;
        unsigned first_sid = sid;
        for (unsigned a = 0; a < kd->frames; ++a, ++sid) {
            const WpnFrame *fr = &k_wpn_frame[kd->frame + a];
            unsigned n = fr->n ? fr->n : 1;
            *bank_at(img, 0x8400 + sid) = (uint8_t)at; *bank_at(img, 0x8500 + sid) = (uint8_t)(at >> 8);
            for (unsigned s = 0; s < n; ++s) {
                if (fr->n) { PUT(k_wpn_spr[fr->spr + s].y); PUT(k_wpn_spr[fr->spr + s].x); }
                else { PUT(0); PUT(0); }
            }
            *bank_at(img, 0x8000 + sid) = (uint8_t)at; *bank_at(img, 0x8200 + sid) = (uint8_t)(at >> 8);
            PUT(n - 1); PUT(sid);
            for (unsigned s = 0; s < n; ++s) {
                if (fr->n) { PUT(k_wpn_spr[fr->spr + s].tile); PUT(k_wpn_spr[fr->spr + s].attr); }
                else { PUT(0x71); PUT(0); }
            }
            uint16_t fs = (uint16_t)at;
            s_fs_ptr[bk][fsid + a] = fs; s_fs_len[bk][fsid + a] = 2; s_fs_empty[bk][fsid + a] = !fr->n;
            *bank_at(img, 0x8600 + fsid + a) = (uint8_t)fs; *bank_at(img, 0x8700 + fsid + a) = (uint8_t)(fs >> 8);
            PUT(2); PUT(sid); PUT(255);
        }
        unsigned loop = fsid + kd->frames;
        uint16_t fs = (uint16_t)at;
        s_fs_ptr[bk][loop] = fs; s_fs_len[bk][loop] = (uint8_t)(2 * kd->frames); s_fs_empty[bk][loop] = 0;
        *bank_at(img, 0x8600 + loop) = (uint8_t)fs; *bank_at(img, 0x8700 + loop) = (uint8_t)(fs >> 8);
        PUT(2 * kd->frames);
        for (unsigned a = 0; a < kd->frames; ++a) { PUT(first_sid + a); PUT(k_wpn_frame[kd->frame + a].dur); }
        fsid = loop + 1;
        if (at > 0xBF00) { fprintf(stderr, "[weapons] sprite bank full\n"); return 0; }
    }
    #undef PUT
    if (bk == 1) s_built4 = 1;
    if (bk == 2) s_built5 = 1;
    if (bk == 3) s_built1 = 1;
    if (bk == 4) s_built7 = 1;
    }
    s_built = 1;
    return 1;
}
int mm6_weapons_aliases(void)
{
    return s_built && cyc_mod_set_prg_alias((uint8_t)BANK_ALIAS, BANK_PHYS) &&
           cyc_mod_set_prg_alias((uint8_t)(BANK_ALIAS + 1), BANK_PHYS + 1) &&
           (!s_built4 || (cyc_mod_set_prg_alias((uint8_t)BANK4_ALIAS, BANK4_PHYS) &&
                          cyc_mod_set_prg_alias((uint8_t)(BANK4_ALIAS + 1), BANK4_PHYS + 1))) &&
           (!s_built5 || (cyc_mod_set_prg_alias((uint8_t)BANK5_ALIAS, BANK5_PHYS) &&
                          cyc_mod_set_prg_alias((uint8_t)(BANK5_ALIAS + 1), BANK5_PHYS + 1))) &&
           (!s_built1 || (cyc_mod_set_prg_alias((uint8_t)BANK1_ALIAS, BANK1_PHYS) &&
                          cyc_mod_set_prg_alias((uint8_t)(BANK1_ALIAS + 1), BANK1_PHYS + 1))) &&
           (!s_built7 || (cyc_mod_set_prg_alias((uint8_t)BANK7_ALIAS, BANK7_PHYS) &&
                          cyc_mod_set_prg_alias((uint8_t)(BANK7_ALIAS + 1), BANK7_PHYS + 1)));
}

/* ---- helpers for the weapon files --------------------------------------- */
static int kind_index(int k, int kind) { return k_wpn[k - 1].kind + kind; }
int wpn_frames(int k, int kind) { return k_wpn_kind[kind_index(k, kind)].frames; }
int wpn_dur(int k, int kind, int anim) { const WpnKind *kd = &k_wpn_kind[kind_index(k, kind)]; return k_wpn_frame[kd->frame + anim].dur; }

/* [B1b] in a foe call "the player" is the foe: its slot's position / facing, its pad */
void wpn_player_pos(int *x, int *y)
{
    int s = s_foe && f_owner ? f_owner : 0;
    *x = R(O_XPAGE + s) << 8 | R(O_X + s); *y = R(O_Y + s);
}
int wpn_player_right(void) { return (R(O_FLAGS + (s_foe && f_owner ? f_owner : 0)) & 0x40) != 0; }
int wpn_buttons_new(void) { return s_foe ? f_new : R(0x42); }
int wpn_buttons_held(void) { return s_foe ? f_held : R(0x40); }
int wpn_foe(void) { return s_foe; }
/* 38:8605: $96 = E12C[$9B*8 | $94] (the player's shooting frameset), negative = cannot shoot */
int wpn_can_shoot(void)
{
    if (s_foe) return 1;                                        /* [B1b] the foe's own AI decides */
    uint8_t v = (uint8_t)mm6_controls_prg(0x3F, 0xE12C + ((R(0x9B) << 3 | R(0x94)) & 0xFF));
    W(0x96, v);
    return v < 0x80;
}
int wpn_energy(int k) { uint8_t e = en_get(k); return e >= 0x80 ? -1 : e; }
void wpn_use(int k, int units)
{
    int e = wpn_energy(k);
    if (e < 0 || s_foe || mm6_cheats_ammo()) return;            /* [B1b] the foe never spends the player's energy */
    e -= units;
    en_set(k, e < 0 ? 0xFF : e);   /* MM6: negative = empty (9E8E) */
}
/* INFINITE AMMO (mm6_cheats.c): every weapon this player has is full (without co-op: seat 0) */
void mm6_weapons_fill(int seat)
{
    uint8_t *kept = mm6_coop_kept(seat);                        /* (s5_cur and s5_en of a player whose turn it is not) */
    for (int k = 1; k <= WPN_COUNT && s_on; ++k) {
        const int n = is_shared(k) ? k - 32 : 0;
        if (!src_of(k)) continue;
        if (n && n != (kept ? kept[0] : s5_cur)) { uint8_t *e = kept ? kept + n : s5_en + n - 1; if (*e != 0x80) *e = 0x1B; }
        else if (mm6_coop_read(seat, ea(k)) != 0x80) mm6_coop_write(seat, ea(k), 0x1B);
    }
}
int wpn_use_every(int k, int n)
{
    int c = R(W_COUNTER) + 1;
    if (c >= n) { W(W_COUNTER, 0); wpn_use(k, 1); return 1; }
    W(W_COUNTER, c);
    return 0;
}
int wpn_hitbox(int w, int h)
{
    int best = 0x05, bd = 1 << 30;
    for (int i = 0; i < 0x69; ++i) {
        if (i == 0x00 || i == 0x19 || i == 0x4D) continue;
        int d = (s_hbw[i] > w / 2 ? s_hbw[i] - w / 2 : w / 2 - s_hbw[i]) + (s_hbh[i] > h / 2 ? s_hbh[i] - h / 2 : h / 2 - s_hbh[i]);
        if (d < bd) { bd = d; best = i; }
    }
    return best;
}
static int is_ours(int s)
{
    uint8_t b = R(O_SPRBANK + s);
    return R(O_TYPE + s) == CARRIER && (b == BANK_ALIAS || b == BANK4_ALIAS || b == BANK5_ALIAS || b == BANK1_ALIAS || b == BANK7_ALIAS || b == EXPL_BANK) &&
           R(S_KIND + s - 1);
}
/* [B1b] a foe shot / a shot of the caller's side (the player's outside a foe call, the foe's in one) */
static int foe_slot(int s) { return s >= 1 && s <= 7 && (f_mask >> s & 1) && is_ours(s); }
static int mine(int s) { return is_ours(s) && foe_slot(s) == s_foe; }
int wpn_mine(int s) { return s >= 1 && s <= 7 && mine(s); }
static void foe_swap(void)
{
    for (int i = 0; i < F_BANK_N; ++i) { uint8_t t = R(F_BANK + i); W(F_BANK + i, f_bank[i]); f_bank[i] = t; }
}
static void foe_enter(void) { foe_swap(); s_foe = 1; }
static void foe_leave(void) { s_foe = 0; foe_swap(); }
static int shot_run(int s);
int wpn_count(int k, int kind)
{
    int n = 0;
    for (int s = 1; s <= 7; ++s) {
        if (!mine(s) || R(S_AUX + s - 1) == EXPL_MARK) continue;   /* wpn_explosion_at's are not shots */
        int ki = R(S_KIND + s - 1) - 1;
        n += kind < 0 ? ki >= k_wpn[k - 1].kind && ki < k_wpn[k - 1].kind + k_wpn[k - 1].nkinds : ki == kind_index(k, kind);
    }
    return n;
}
/* frameset fs (of kind ki's bank) on shot slot s */
static void set_frameset(int s, int ki, int fs)
{
    int b = bank_of(ki);
    uint16_t p = s_fs_ptr[b][fs];
    if (R(O_SPRBANK + s) == alias_of(ki) && R(O_ANIM_LO + s) == (uint8_t)p && R(O_ANIM_HI + s) == (uint8_t)(p >> 8)) return;
    W(O_SPRBANK + s, alias_of(ki));
    W(O_ANIM_PAIR + s, 0xFE); W(O_ANIM_LO + s, p); W(O_ANIM_HI + s, p >> 8);
    W(O_ANIM_LEN + s, s_fs_len[b][fs]); W(O_ANIM_TIMER + s, 1);
}
void wpn_set_speed(int s, int vx, int vy)
{
    if (s < 1 || s > 7) return;
    W(S_VXL + s - 1, vx); W(S_VXH + s - 1, vx >> 8); W(S_VYL + s - 1, vy); W(S_VYH + s - 1, vy >> 8);
}
/* a shot in a free slot last..first (MM6 takes the highest free one) as 3A:81F0 does */
int wpn_spawn(int k, int kind, int x, int y, int right, uint8_t shot, int hitbox, int first, int last)
{
    for (int s = last; s >= first && s >= 1; --s) {
        if (s > 7 || (R(O_TYPE + s) && (s_foe || !foe_slot(s)))) continue;   /* [B1b] the player's shot takes a foe shot's slot */
        int ki = kind_index(k, kind);
        W(O_TYPE + s, CARRIER); W(O_CONT_LO + s, 0xF7); W(O_CONT_HI + s, 0x9A); W(O_BANK + s, 0x38);
        W(O_SPRBANK + s, alias_of(ki)); W(O_FLAGS + s, right ? 0x40 : 0); W(0x03FC + s, 0xFF);
        static const uint16_t clr[] = {O_VXSUB, O_VX, O_VYSUB, O_VY, O_PHASE, O_TIMER, O_INBOX, O_XSUB, O_YSUB, O_YPAGE};
        for (unsigned i = 0; i < sizeof clr / sizeof clr[0]; ++i) W(clr[i] + s, 0);
        W(O_XPAGE + s, x >> 8); W(O_X + s, x); W(O_Y + s, y);
        W(O_CLASS + s, shot); W(O_HITBOX + s, hitbox); W(O_DIR + s, R(O_DIR));
        W(S_KIND + s - 1, ki + 1); W(S_AUX + s - 1, 0);
        wpn_set_speed(s, 0, 0);
        W(0x03E5 + s, 0);
        set_frameset(s, ki, s_fs_base[ki]);
        f_mask = (uint8_t)(s_foe ? f_mask | 1 << s : f_mask & ~(1 << s));   /* [B1b] whose shot */
        return s;
    }
    return -1;
}
int wpn_solid(int x, int y)
{
    /* the weapon-get demo has no stage: no walls, and the ground is where he stands. The stage left behind is not seen there: a
     * Hyper Bomb fell out of MM2's picture and lay in the narrow box below it (issue 52) */
    if (R(W_GET)) return y >= R(0x04CB) + 12;
    int stage = mm6_crossover_current();
    if (stage >= 0 && R(0x51) == 0) {
        int t = mm6_crossover_mm2_tile(stage, x, y);
        if (t && mm6_enemies_unseen_wall(stage, x, y)) return 0;
        return t == 1 || t == 5 || mm6_set3_wall_at(x, y, x + 1, y + 1) >= 0;   /* (an object, solid as terrain is) */
    }
    Mm6WorldTile t;
    if (y < 0 || y > 255 || !mm6_world_tile(x, y, &t)) return 0;
    int c = t.flags >> 4;
    return c == 1 || c == 5;
}
int wpn_spike(int x, int y)                               /* a spike there (MM6's type 15, every game's: the crossovers' cells are its types too) */
{
    const int stage = mm6_crossover_current();
    if (stage >= 0 && R(0x51) == 0) return mm6_crossover_mm2_tile(stage, x, y) == 15;
    Mm6WorldTile t;
    return y >= 0 && y <= 255 && mm6_world_tile(x, y, &t) && t.flags >> 4 == 15;
}
void wpn_set_frozen(int on) { if (s_foe) return; W(W_FROZEN, on ? (on == 2 ? 2 : 1) : 0); }
int wpn_frozen(void) { return R(W_FROZEN) != 0; }
/* MM2: Flash Man is immune to his own weapon (the only object not stopped).
 * MM3 Spark Shock: a shock of its second sprite kind ($9D) holds the slot
 * in its Shot.aux frozen (no AI, no hits) while it lives. */
static int is_plat(int s);
static void solid_from_above(int s, int on);
/* an object MM6's shots can hit (class not 0 / 5 / 7 / D), not a platform */
static int hittable(int t)
{
    int c = R(O_CLASS + t);
    return R(O_TYPE + t) && c && (c >> 4) != 5 && (c >> 4) != 7 && (c >> 4) != 0xD && R(O_HITBOX + t) < 0x69 && !is_plat(t);
}
/* MM4: Flash Stopper freezes what bank $2C marks (among MM4 bosses only Pharaoh
 * Man); other games' objects freeze unless they are a Robot Master (a crossover
 * stage's boss kind, or anything while MM6 shows a boss bar) other than one whose
 * weakness-chart MM4 pick is Flash Stopper (mm6_weak.c). An MM4 Robot
 * Master's kind (body and its shots, one kind) follows the body's entry (3A:8097
 * stun $82). MM4's self-pausing invisible spawners ($15, $40, $B4, $BD: entry 0,
 * they test the stop timer) have class 0 here, so they take the generic stop. */
static const uint8_t k_mm4_boss_body[8] = {0x8B, 0x8D, 0x7E, 0x84, 0x75, 0x79, 0x7C, 0x71};   /* stages 16-23 */
static int flash_freezable(int t)
{
    int m = mm6_enemies_mm4_type(t);
    if (m >= 0) return wpn4_tbl(0xC, m) > 0;
    int st = mm6_crossover_current();
    if (st >= 0 && R(0x51) == 0 && mm6_enemies_boss_type(st) >= 0 && R(O_TYPE + t) == mm6_enemies_boss_type(st))
        return st >= 16 && st < 24 ? wpn4_tbl(0xC, k_mm4_boss_body[st - 16]) > 0 : mm6_weak_flash_freezes(st);
    return !R(0x0642);
}
/* MM4 Rain Flush: hits each object once with a nonzero Rain value (inbox
 * $E2; the AI takes it this frame), then it stays stunned for the rest */
static int rain_freezes(int t)
{
    int bit = 1 << (t - 8), m = R(W4_RAIN_HIT) | R(W4_RAIN_HIT + 1) << 8;
    if (m & bit) return R(O_INBOX + t) == 0;               /* a pending hit is taken first */
    int m4 = mm6_enemies_mm4_type(t);
    if (!hittable(t) || (m4 >= 0 && wpn4_tbl(4, m4) <= 0)) return 0;
    m |= bit;
    W(W4_RAIN_HIT, m); W(W4_RAIN_HIT + 1, m >> 8);
    W(O_INBOX + t, 0xE2);
    mm6_coop_hit(t);
    return 0;
}
/* MM1 Ice Slasher: the per-object freeze (05:$A2B1: ent_timer = $FF, the
 * object's motion and AI skipped), counted down once a frame by on_frame */
static int frozen1(int slot)
{
    int i = slot - 8;
    if (!s1_frz[i]) return 0;
    if (R(O_TYPE + slot) != s1_frz_type[i]) { s1_frz[i] = 0; return 0; }
    return 1;
}
void mm6_weapons_mm1_freeze(int slot, int frames)
{
    if (!s_on || slot < 8 || slot > 0x15 || !R(O_TYPE + slot) || is_plat(slot)) return;
    s1_frz[slot - 8] = (uint8_t)(frames > 255 ? 255 : frames < 0 ? 0 : frames);
    s1_frz_type[slot - 8] = R(O_TYPE + slot);
}
int mm6_weapons_mm1_frozen(int slot) { return s_on && slot >= 8 && slot <= 0x15 && frozen1(slot) ? s1_frz[slot - 8] : 0; }
static void frz_tick(void)
{
    for (int i = 0; i < FRZ_N; ++i)
        if (s1_frz[i] && frozen1(8 + i)) --s1_frz[i];
}
/* ---- [MM9] the Black Hole Bomb's pull ($800450DC, every ordinary enemy's state for it): no AI and no boxes; straight to the
 * middle, through walls, at 4 px a frame less 1/8 px for each px it is away (at least 1 px a frame), also when the hole is gone
 * by then; 8 px from it it dies as from any shot, whatever its hp ---- */
static int drag_trace(void) { static int on = -1; if (on < 0) on = getenv("MM6_DRAG_TRACE") != NULL; return on; }   /* QA */
#define DLOG(...) do { if (drag_trace()) fprintf(stderr, "[drag] f%u ", (unsigned)cyc_ring_frame), fprintf(stderr, __VA_ARGS__); } while (0)
static int dragged(int slot) { return s_drag[slot - 8].type && s_drag[slot - 8].cls; }
int wpn_drag(int t, int x, int y)
{
    if (s_foe || t < 8 || t > 0x15 || !hittable(t) || R(0x0642)) return 0;   /* (not while a boss's energy bar shows) */
    Drag *d = &s_drag[t - 8];
    const int c = R(O_CLASS + t) >> 4;
    if (d->type && d->type != R(O_TYPE + t)) memset(d, 0, sizeof *d);
    if (d->type || c == 2 || c == 3 || c == 6 || c == 8 || wpn_hb_w(R(O_HITBOX + t)) > 20 || !mm6_enemies_drag(t)) return 0;
    d->type = R(O_TYPE + t); d->cls = R(O_CLASS + t);
    d->xpage = (uint8_t)(x >> 8); d->x = (uint8_t)x; d->y = (uint8_t)y;
    W(O_CLASS + t, 0); W(O_INBOX + t, 0);
    mm6_coop_hit(t);                                           /* (whose kill it is) */
    DLOG("slot %02X type %02X caught at %d,%d hp %d for %d,%d\n", t, d->type, R(O_XPAGE + t) << 8 | R(O_X + t), R(O_Y + t), R(0x03E5 + t), x, y);
    return 1;
}
/* a new hole: what outlived the last one may be caught again */
void wpn_drag_new(void) { for (int i = 0; i < FRZ_N; ++i) if (!s_drag[i].cls) s_drag[i].type = 0; }
/* the slot's turn in the object loop: 1 = it was moved, 0 = its own AI runs (it is not caught, or it dies of the hit it gets here) */
int mm6_weapons_drag(int s)
{
    if (!s_on || s < 8 || s > 0x15) return 0;
    Drag *d = &s_drag[s - 8];
    if (!d->type) return 0;
    if (R(O_TYPE + s) != d->type || (R(O_BANK + s) == 0x39 && !R(O_CONT_LO + s))) { memset(d, 0, sizeof *d); return 0; }   /* another object, or placed anew */
    if (!d->cls && R(0x03E5 + s) == 0xFF && !R(O_CLASS + s)) { d->type = 0; return 0; }   /* (its explosion) */
    if (!d->cls) { DLOG("slot %02X type %02X outlived it (hp %02X, hit box %02X, bank %02X, flags %02X list %02X, %d,%d)\n", s, d->type, R(0x03E5 + s), R(O_HITBOX + s), R(O_BANK + s), R(0x03B7 + s), R(0x03FC + s), R(O_XPAGE + s) << 8 | R(O_X + s), R(O_Y + s)); return 0; }
    if (R(O_CLASS + s)) { DLOG("slot %02X taken over\n", s); memset(d, 0, sizeof *d); return 0; }
    int32_t x = R(O_XPAGE + s) << 16 | R(O_X + s) << 8 | R(O_XSUB + s), y = R(O_Y + s) << 8 | R(O_YSUB + s);
    const int32_t dx = ((int32_t)(d->xpage << 8 | d->x) << 8) - x, dy = ((int32_t)d->y << 8) - y;
    if (labs(dx) > 0x8000 || labs(dy) > 0x8000 || R(O_YPAGE + s) || R(0x58)) { DLOG("slot %02X let go\n", s); W(O_CLASS + s, d->cls); memset(d, 0, sizeof *d); return 0; }   /* (another room) */
    const uint32_t q = (uint32_t)(dx * dx) + (uint32_t)(dy * dy);
    int32_t r = 0;
    for (int32_t b = 1 << 15; b; b >>= 1) if ((uint32_t)(r + b) * (uint32_t)(r + b) <= q) r += b;
    if (r <= 0x800) {
        W(O_CLASS + s, d->cls); W(0x03E5 + s, 0); W(O_INBOX + s, 0xEF);
        DLOG("slot %02X type %02X in the middle, %d,%d\n", s, d->type, x >> 8, y >> 8);
        d->cls = 0; d->xpage = 0;                              /* (xpage counts now: mm6_weapons_drag_end) */
        return 0;
    }
    int32_t v = 0x100 - r / 32; v = (v < 0x40 ? 0x40 : v) * 4;
    x += dx * v / r; y += dy * v / r;
    W(O_XPAGE + s, x >> 16); W(O_X + s, x >> 8); W(O_XSUB + s, x); W(O_Y + s, y >> 8); W(O_YSUB + s, y);
    return 1;
}
/* [MM7] the picture went up or down in a room higher than it (mm6_tall.c): the holes stand there with everything else */
void mm6_weapons_drag_moved(int pages, int dy)
{
    for (int i = 0; i < FRZ_N; ++i) {
        Drag *d = &s_drag[i];
        if (!d->type || !d->cls) continue;                     /* (else xpage counts) */
        const int y = d->y + dy;
        d->xpage = (uint8_t)(d->xpage + pages); d->y = (uint8_t)(y < 0 ? 0 : y > 255 ? 255 : y);
    }
}
int mm6_weapons_drag_end(int s, int killed)
{
    Drag *d = &s_drag[s - 8];
    if (!d->type || d->cls || d->xpage == 0xFF) return 0;
    if (killed) d->xpage = 0xFF;
    return killed ? 0 : ++d->xpage;
}
/* MM6's own items: the energies, the 1-UP, the tanks */
static int pickup(int slot)
{
    const int t = R(O_TYPE + slot);
    return R(O_BANK + slot) != 0x39 && (t == 0x1D || (t >= 0x37 && t <= 0x39) || t == 0x49 || t == 0x4A);
}
static int freezes_by(int slot, int hit)
{
    if (s_mm3 && k_wpn[14].nkinds > 1)
        for (int s = 1; s <= 7; ++s)
            if (is_ours(s) && R(S_KIND + s - 1) - 1 == kind_index(15, 1) && R(S_AUX + s - 1) == slot) return 1;
    int f = R(W_FROZEN);
    if (f == 1) return !hit && !pickup(slot) && !(slot == 8 && R(0x51) == 0 && mm6_enemies_stage_now() == 5 && R(O_TYPE + 8) == mm6_enemies_boss_type(5));
    if (!s_built4 || R(W_GET) || !R(O_TYPE + slot) || is_plat(slot)) return 0;
    if (mm6_wpn4_rain_left() > 0 && rain_freezes(slot)) return 1;
    if (f == 2) return !R(O_INBOX + slot) && flash_freezable(slot);   /* hits still land (MM4: damage while frozen) */
    return 0;
}
static int freezes(int slot) { return freezes_by(slot, 0); }
static int freezes_hit(int slot) { return freezes_by(slot, 1); }
/* MM6's explosion $17, or the short one of our enemies (EXPL_FLAG in mm6_enemies.c) */
static int explosion(int slot) { return R(O_BANK + slot) == 0x39 ? (R(0x03B7 + slot) & 0x10) != 0 : R(O_TYPE + slot) == 0x17; }
/* A shot has hit it and its turn has not come yet ($20 / $30 / $40: only somebody on it or beside it) */
static int shot_waits(int slot) { const int v = R(O_INBOX + slot); return v && v != 0x20 && v != 0x30 && v != 0x40; }
int mm6_weapons_freezes(int slot)
{
    if (!s_on || slot < 8 || slot > 0x15) return 0;
    if (dragged(slot)) return 1;
    if (explosion(slot)) return 0;                             /* (it died while it was held: the blast goes on) */
    /* What the Ice Slasher or the Time Stopper holds can be hurt (MM1 05:motion_tick; MM2 0F:apply_simple_physics looks for shots too): it gets
     * its turn for each hit, as with the Flash Stopper. It had none before it thawed, and of all the hits only the last one counted (issue 140) */
    const int hit = shot_waits(slot);
    if (!hit && frozen1(slot)) return 1;
    return mm6_coop_any(hit ? freezes_hit : freezes, slot);
}
static int flash_stop(int unused) { (void)unused; return R(W_FROZEN) == 2; }
int mm6_weapons_flash_stopped(void) { return s_on && mm6_coop_any(flash_stop, 0); }

/* ---- MM4 helpers ------------------------------------------------------------ */
/* [B1b] a foe call's only target is Mega Man, as "slot 0": wpn_target / wpn_target_box return 0 when the box
 * touches him (from >= 0), wpn_hittable(0) is 1, wpn_hit(0, ..) hurts him through the foe's proxy object */
static int foe_touch(int x, int y, int hw, int hh)
{
    if (R(O_TYPE) != 0x04 || y < 0 || y > 0xEF) return 0;
    int h = R(O_HITBOX) < 0x69 ? R(O_HITBOX) : 0x05;
    int dx = (R(O_XPAGE) << 8 | R(O_X)) - x, dy = R(O_Y) - y;
    return abs(dx) <= hw + s_hbw[h] && abs(dy) <= hh + s_hbh[h];
}
static void foe_hurt(void)
{
    int s = f_proxy;
    if (s < 8 || s > 0x15 || !R(O_TYPE + s)) return;
    int px = R(O_XPAGE) << 8 | R(O_X), x = px + (s_foe_x < px ? -3 : 3);   /* knocked away from the shot */
    W(O_XPAGE + s, x >> 8); W(O_X + s, x); W(O_YPAGE + s, R(O_YPAGE)); W(O_Y + s, R(O_Y));
    W(O_CLASS + s, 0xD0 | (f_dmg & 0x0F)); W(O_HITBOX + s, 0x05);
    W(O_TIMER + s, 2);                                          /* (the proxy keeps the class 2 of its frames) */
}
int wpn_target(const Shot *o, int from)
{
    int h0 = o->hitbox < 0x69 ? o->hitbox : 0x05, bw = s_hbw[h0], bh = s_hbh[h0], x = wpx(o->x), y = wpx(o->y);
    if (s_foe) return from >= 0 && foe_touch(x, y, bw, bh) ? 0 : -1;
    for (int t = from > 0x15 ? 0x15 : from; t >= 8; --t) {
        if (!hittable(t)) continue;
        int h = R(O_HITBOX + t), dx = (R(O_XPAGE + t) << 8 | R(O_X + t)) - x, dy = R(O_Y + t) - (y & 0xFF);
        if (abs(dx) <= bw + s_hbw[h] && abs(dy) <= bh + s_hbh[h]) return t;
    }
    return -1;
}
int wpn_hit(int t, uint8_t shot)
{
    if (s_foe) { if (t == 0 && shot) foe_hurt(); return t == 0 && shot; }
    int c = R(O_CLASS + t) >> 4;
    if (c == 2 || c == 3 || c == 6 || c == 8) { if (!mm6_music_stage_sound(0x27)) SOUND(0x27); return 0; }   /* shields: MM4's tink */
    W(O_INBOX + t, shot);
    mm6_coop_hit(t);
    return 1;
}
int wpn_has(int k, int s)                                     /* slot s (1-7) has a shot of weapon k */
{
    const int ki = R(S_KIND + s - 1) - 1;
    return mine(s) && R(S_AUX + s - 1) != EXPL_MARK && ki >= k_wpn[k - 1].kind && ki < k_wpn[k - 1].kind + k_wpn[k - 1].nkinds;
}
int wpn_has_kind(int k, int kind, int s)                      /* .. of that kind */
{
    return wpn_has(k, s) && R(S_KIND + s - 1) - 1 == kind_index(k, kind);
}
int wpn_find(int k, int kind, int phase)
{
    for (int s = 1; s <= 7; ++s) {
        if (!mine(s) || R(S_AUX + s - 1) == EXPL_MARK) continue;
        int ki = R(S_KIND + s - 1) - 1;
        if (ki < k_wpn[k - 1].kind || ki >= k_wpn[k - 1].kind + k_wpn[k - 1].nkinds) continue;
        if ((kind < 0 || ki == kind_index(k, kind)) && (phase < 0 || R(O_PHASE + s) == phase)) return s;
    }
    return -1;
}
/* [MM9] for things that are no enemies: a flying shot of weapon k whose box meets x0-x1, y0-y1 (world px): its slot or -1 */
int mm6_wpn_shot_in(int k, int x0, int y0, int x1, int y1)
{
    for (int s = 1; s <= 7; ++s) {
        if (!mine(s) || R(S_AUX + s - 1) == EXPL_MARK || (!R(O_CLASS + s) && k != 45 && k < MM6_WEAPONS_MM7_FIRST)) continue;   /* (Ice Slasher, [MM7]: they hit by themselves, always 0) */
        int ki = R(S_KIND + s - 1) - 1, h = R(O_HITBOX + s), x = R(O_XPAGE + s) << 8 | R(O_X + s), y = R(O_Y + s);
        if (ki < k_wpn[k - 1].kind || ki >= k_wpn[k - 1].kind + k_wpn[k - 1].nkinds || h >= 0x69 || R(O_YPAGE + s)) continue;
        if (x + s_hbw[h] > x0 && x - s_hbw[h] < x1 && y + s_hbh[h] > y0 && y - s_hbh[h] < y1) return s;
    }
    return -1;
}
void mm6_wpn_shot_end(int slot) { wpn_kill(slot); }
void wpn_kill(int s)
{
    if (s < 1 || s > 7) return;
    W(O_TYPE + s, 0); W(0x03FC + s, 0xFF); W(S_KIND + s - 1, 0); W(S_AUX + s - 1, 0);
}
int wpn_hittable(int t) { if (s_foe) return t == 0 && R(O_TYPE) == 0x04; return t >= 8 && t <= 0x15 && hittable(t); }
int wpn_hb_w(int id) { return id >= 0 && id < 0x69 ? s_hbw[id] : 0; }
int wpn_hb_h(int id) { return id >= 0 && id < 0x69 ? s_hbh[id] : 0; }
int wpn_target_box(int x, int y, int hw, int hh, int from, int any)
{
    if (s_foe) return from >= 0 && foe_touch(x, y, hw, hh) ? 0 : -1;
    for (int t = from > 0x15 ? 0x15 : from; t >= 8; --t) {
        int c = R(O_CLASS + t) >> 4, h = R(O_HITBOX + t);
        if (any ? !R(O_TYPE + t) || !R(O_CLASS + t) || c == 5 || c == 7 || h >= 0x69 || is_plat(t) : !hittable(t)) continue;
        int dx = (R(O_XPAGE + t) << 8 | R(O_X + t)) - x, dy = R(O_Y + t) - (y & 0xFF);
        if (abs(dx) <= hw + s_hbw[h] && abs(dy) <= hh + s_hbh[h]) return t;
    }
    return -1;
}
/* MM4 Skull Barrier (weapon 30, mm6_wpn4_skull.c) */
#define BARRIER_K 30
#define BARRIER_HALF 22                                        /* its 44 x 44 box */
int mm6_weapons_barrier_touches(int x, int y, int hw, int hh, int brk)
{
    if (!s_on || !s_built4) return 0;
    int b = wpn_find(BARRIER_K, -1, -1);
    if (b < 0) return 0;
    int bx = R(O_XPAGE + b) << 8 | R(O_X + b), by = R(O_Y + b);
    if (abs(bx - x) > BARRIER_HALF + hw || abs(by - y) > BARRIER_HALF + hh) return 0;
    if (brk) wpn_kill(b);
    return 1;
}
/* MM4 (3A:810B): the barrier against a contact-only object (MM6 class $D, which
 * shots pass) of an MM4 Robot Master's kind: a type with Skull value >= $80
 * goes with the barrier, any other only breaks it. A boss's shots are one kind
 * here, so the stage's shot type stands for them all (Bright $8C, Drill's blast
 * $83, Pharaoh $85/$86, Ring $76, Dust $7A/$7B, Dive $7D, Skull $72: all $FF but
 * Drill's; Toad has none: his class-$D object is the rain's damage tick). */
static const uint8_t k_mm4_boss_shot[8] = {0x8C, 0x00, 0x83, 0x85, 0x76, 0x7A, 0x7D, 0x72};
int wpn4_barrier_boss_shot(const Shot *o, int *destroy)
{
    int st = mm6_crossover_current();
    if (s_foe || st < 16 || st > 23 || R(0x51) || !k_mm4_boss_shot[st - 16] || mm6_enemies_boss_type(st) < 0) return -1;
    int h0 = o->hitbox < 0x69 ? o->hitbox : 0x05, x = wpx(o->x), y = wpx(o->y);
    for (int t = 0x15; t >= 9; --t) {
        if (R(O_TYPE + t) != mm6_enemies_boss_type(st) || (R(O_CLASS + t) >> 4) != 0xD) continue;
        int h = R(O_HITBOX + t), dx = (R(O_XPAGE + t) << 8 | R(O_X + t)) - x, dy = R(O_Y + t) - (y & 0xFF);
        if (h >= 0x69 || abs(dx) > s_hbw[h0] + s_hbw[h] || abs(dy) > s_hbh[h0] + s_hbh[h]) continue;
        *destroy = wpn4_tbl(0xD, k_mm4_boss_shot[st - 16]) >= 0x80;
        return t;
    }
    return -1;
}
const uint8_t *wpn4_rom(void) { return s_built4 ? s_mm4 : NULL; }
int wpn_expl_frames(void) { return s_expl_frames ? s_expl_frames : 10; }
void wpn_explode(Shot *o)
{
    o->anim = -1; o->loop = 0;
    int s = o->slot;
    if (!s_expl_len || s < 1 || s > 7) { o->hidden = 1; return; }
    W(O_SPRBANK + s, EXPL_BANK); W(O_ANIM_PAIR + s, 0xFE); W(O_ANIM_LO + s, s_expl_ptr); W(O_ANIM_HI + s, s_expl_ptr >> 8);
    W(O_ANIM_LEN + s, s_expl_len); W(O_ANIM_TIMER + s, 1);
}
void wpn_explosion_at(int k, int x, int y)
{
    if (!s_expl_len || y < 0 || y > 0xEF) return;
    int s = wpn_spawn(k, 0, x, y, 0, 0, 0x05, 1, 7);
    if (s < 0) return;
    W(S_AUX + s - 1, EXPL_MARK); W(O_TIMER + s, 0);
    W(O_SPRBANK + s, EXPL_BANK); W(O_ANIM_PAIR + s, 0xFE); W(O_ANIM_LO + s, s_expl_ptr); W(O_ANIM_HI + s, s_expl_ptr >> 8);
    W(O_ANIM_LEN + s, s_expl_len); W(O_ANIM_TIMER + s, 1);
}
int wpn_oam(int x, int y, int tile, int attr)
{
    if (x < 0 || x > 255 || y < 0 || y >= 0xEF) return 1;           /* off screen: skipped */
    int i = R(0x8C);
    if (i >= 0xFC) return 0;                                        /* keep the last entry for MM6's overflow mark */
    W(0x0200 + i, y); W(0x0201 + i, tile); W(0x0202 + i, attr); W(0x0203 + i, x);
    W(0x8C, i + 4);
    return 1;
}
void wpn_set_kind(Shot *o, int kind)
{
    if (o->slot < 1 || o->slot > 7) return;
    W(S_KIND + o->slot - 1, k_wpn[o->k - 1].kind + kind + 1);
    o->kind = kind;
    o->anim = -1; o->loop = 0;
}
int wpn4_tbl(int id, int t)
{
    if (!s_mm4 || id < 0 || id > 0xD || t < 0 || t > 0xFF) return -1;
    return s_mm4[(unsigned)(0x20 | id) * 0x2000u + 0x1700u + (unsigned)t];
}
/* F's mm6_enemies.c defines the real one */
__attribute__((weak)) int mm6_enemies_mm4_type(int slot) { (void)slot; return -1; }

/* ---- platform objects (Rush, MM2 items) in enemy slots 8-$15 -------------- */
/* type $81 running MM6's timer coroutine 38:8D95 (DEC $05B1,x / delete at 0):
 * the hook below runs the weapon's platform() instead, so MM6's coroutine
 * only runs (and deletes the object at once) if the hooks are off */
#define PLAT_CONT_LO 0x95
#define PLAT_CONT_HI 0x8D
static int is_plat(int s)
{
    return s >= 8 && s <= 0x15 && R(O_TYPE + s) == CARRIER && R(O_BANK + s) == 0x38 && R(O_CONT_HI + s) == PLAT_CONT_HI &&
           R(O_CONT_LO + s) == PLAT_CONT_LO;
}
int wpn_plat_spawn(int k, int x, int y, int right)
{
    for (int s = 0x15; s >= 8; --s) {                           /* 3F:E59B order */
        if (R(O_TYPE + s)) continue;
        static const uint16_t clr[] = {O_DIR, O_VX, O_VYSUB, O_VY, O_PHASE, O_TIMER, O_INBOX, O_XSUB, O_YSUB, O_YPAGE,
                                       O_CLASS, O_ANIM_LO, O_ANIM_HI};
        for (unsigned i = 0; i < sizeof clr / sizeof clr[0]; ++i) W(clr[i] + s, 0);
        W(O_TYPE + s, CARRIER); W(O_BANK + s, 0x38); W(O_CONT_LO + s, PLAT_CONT_LO); W(O_CONT_HI + s, PLAT_CONT_HI);
        W(O_VXSUB + s, 1); W(0x03FC + s, 0xFF); W(0x03E5 + s, k); W(O_HITBOX + s, 0x4A);
        W(O_FLAGS + s, right ? 0x40 : 0);
        W(O_XPAGE + s, x >> 8); W(O_X + s, x); W(O_Y + s, y); W(O_YPAGE + s, y < 0 ? 0xFF : 0);
        mm6_coop_plat_made(s);
        return s;
    }
    return -1;
}
int wpn_plat_find(int k, int n)
{
    for (int s = 0x15; s >= 8; --s)
        if (is_plat(s) && R(0x03E5 + s) == k && !n--) return s;
    return -1;
}
int wpn_plat_count(int k) { int n = 0; while (wpn_plat_find(k, n) >= 0) ++n; return n; }
void wpn_plat_kill(int s) { W(O_TYPE + s, 0); W(0x03FC + s, 0xFF); W(O_CLASS + s, 0); }
void wpn_plat_frame(int s, int k, int kind, int anim)
{
    int ki = kind_index(k, kind), n = k_wpn_kind[ki].frames;
    int fs = s_fs_base[ki] + (anim < 0 ? n : anim < n ? anim : n - 1);
    set_frameset(s, ki, fs);
    W(O_FLAGS + s, (R(O_FLAGS + s) & ~1) | (s_fs_empty[bank_of(ki)][fs] ? 1 : 0));   /* MM2's blank frames */
}
void wpn_plat_solid(int s, int on) { mm6_coop_solid(s, on); solid_from_above(s, on); }
/* What his box puts his feet lower than standing. In the slide (box 3) it is as much lower as it is flatter, so they stay where they are
 * (counted 3 px too low, he fell through a Magnet Beam or an Item when he slid: issue 129) */
static int feet_down(void) { return R(O_HITBOX) == 3 ? 0 : R(O_HITBOX); }
static void solid_from_above(int s, int on)
{
    int h = R(O_HITBOX + s);
    int rest = 11 + (h < 0x69 ? s_hbh[h] : 4);                  /* 38:8F96: player half-height 12 + h - 1 */
    int feet = (int)(int8_t)R(O_YPAGE) * 256 + R(O_Y) + feet_down();
    int top = (int)(int8_t)R(O_YPAGE + s) * 256 + R(O_Y + s);
    W(O_CLASS + s, on && feet - top <= -rest && R(0x05C8) < 0x80 ? 0x50 : 0);
}
/* Mega Man standing on platform s: his y = its top - rest (sub-pixel 0), the
 * height 38:8F96 puts him at (a relative carry would be undone by MM6's
 * gravity, which sinks him 0x40 sub-pixels a frame until the snap) */
void wpn_plat_carry(int s)
{
    int h = R(O_HITBOX + s);
    int rest = 11 + (h < 0x69 ? s_hbh[h] : 4);
    int y = (int)(int8_t)R(O_YPAGE + s) * 256 + R(O_Y + s) - rest - feet_down();
    W(O_YPAGE, (uint8_t)(y >> 8)); W(O_Y, (uint8_t)y); W(0x04E2, 0);
}
/* Rush (MM3) and MM4's balloons: removed when the menu opens (MM4 clears slots 1-4) */
static int is_rush_plat(int s) { int k = R(0x03E5 + s); return is_plat(s) && ((k >= 17 && k <= 19) || k == 32 || k == 41); }
int mm6_weapons_is_rush(int s) { return is_plat(s) && R(0x03E5 + s) >= 17 && R(0x03E5 + s) <= 19; }   /* Coil / Jet / Marine */
static int item_out(void)
{
    for (int s = 8; s <= 0x15; ++s) if (is_plat(s) && R(0x03E5 + s) >= 20 && R(0x03E5 + s) <= 22) return 1;
    return 0;
}

/* ---- firing (38:856A) ----------------------------------------------------- */
/* 3F:E55D for the player: frameset y from slot 0's sprite bank */
static void player_frameset(int y)
{
    unsigned b = R(O_SPRBANK);
    unsigned lo = mm6_controls_prg(b, 0x8600 + y), hi = mm6_controls_prg(b, 0x8700 + y), p = lo | hi << 8;
    W(O_ANIM_LO, lo); W(O_ANIM_HI, hi);
    unsigned len = mm6_controls_prg(p < 0xA000 ? b : b + 1, p) & 0x7F;
    if (len < R(O_ANIM_LEN)) W(O_ANIM_TIMER, 1);
    W(O_ANIM_LEN, len);
}
/* The firing sound of weapon k: its own game's, as that game's own code queues it (tools/crossover/STAGE_SOUNDS.md has the
 * places). 0 = silent there. Weapons whose file is `silent` play theirs themselves (or have none); MM9 / MM10 weapons too. */
static void wpn_fire_sound(int k)
{
    static const uint8_t k_fire[50] = {
        0, 0x38, 0x3F, 0, 0x24, 0x24, 0x21, 0x23, 0x24,                         /* MM2: heat air wood bubble quick flash metal crash */
        0x15, 0x2A, 0x2B, 0x15, 0x2C, 0x15, 0x2D, 0x2E, 0x15, 0x15, 0x15,       /* MM3: needle magnet gemini hard top snake spark shadow, Rush */
        0, 0, 0,                                                                 /* MM2 Items */
        0x17, 0x21, 0x1A, 0x1B, 0x19, 0x21, 0x21, 0, 0, 0x21,                   /* MM4: flash rain drill pharaoh ring dust dive skull wire balloon */
        0x44, 0x40, 0x43, 0x41, 0, 0x23, 0x1A, 0x1A, 0x1A, 0x1A,                /* MM5: gravity water stone gyro star charge napalm crystal arrow beat */
        0x25, 0, 0x2A, 0, 0x2E, 0x1E, 0x13,                                     /* MM1: cutter arm ice bomb fire thunder magnet */
    };
    if (k < 1 || k >= 50) { SOUND(0x23); return; }
    const int g = k <= 8 || (k >= 20 && k <= 22) ? 2 : k <= 19 ? 3 : k <= 32 ? 4 : k <= 42 ? 5 : 1;
    if (k_fire[k] && !mm6_music_fx(g, k_fire[k])) SOUND(0x23);
}
void mm6_weapons_player_stands(void) { player_frameset(mm6_controls_prg(0x3F, 0xE114 + (R(0x9B) << 3 & 0xFF))); }
static int on_fire(uint16_t addr)
{
    (void)addr;
    if (mm6_controls_buster_fire()) return 0;                   /* the X buster: MM6's own runs, weapon kept (mm6_host.c) */
    if (mm6_coop_ready()) qa_equip();
    int k = sel();
    if (mm6_coop_ready()) {                                     /* (each player's turn) */
        if (k != s_tbl_k) boss_tables_of(k);
        if (R(W_FROZEN) == 2 && !wpn_count(23, -1)) W(W_FROZEN, 0);
    }
    if (!k) {                                                   /* [B1b] MM6's own fire code sees no foe shot */
        for (int s = 1; s <= 7; ++s) if (foe_slot(s)) wpn_kill(s);
        return 0;
    }
    if (src_of(k) && k < MM6_WEAPONS_MM7_FIRST && R(0x07F8) == R(0x07F9) && !buster_tiles() && !mm6_wname_up()) poke_tiles(k);   /* ([MM7]: on_frame only, see on_draw) */
    const WpnDef *d = def_of(k);
    int hid = 0;                                                /* [B1b] foe shots are hidden from the player's */
    for (int s = 1; s <= 7; ++s) if (foe_slot(s)) { hid |= 1 << s; W(O_TYPE + s, 0); }   /* fire(): his limits as before */
    /* On a ladder MM6 turns him after the shot (38:83F4: $97 = 16, then 38:8531), and its own shots look which way he stands later. Ours do at
     * once: he turns before, and back when nothing was fired (issue 140; [MM7]'s first). Not only as B goes down: Quick Boomerang and Needle Cannon
     * go on while it is held, Atomic Fire, Pharaoh Shot and Magma Bazooka go when it is let go */
    const int asks = (R(0x42) & 0x40) || k == 5 || k == 9 || ((k == 1 || k == 26 || k == 51) && !(R(0x40) & 0x40));
    const int turns = asks && R(0x94) >= 4 && R(0x94) <= 5 && R(0x99) && R(0x99) != R(0x03CE), was = R(O_FLAGS), way = R(0x03CE);
    if (turns) { W(0x03CE, R(0x99)); W(O_FLAGS, (was & ~0x40) | (R(0x99) == 1 ? 0x40 : 0)); }
    int fired = d && d->fire && d->fire(k);
    if (turns && !fired) { W(0x03CE, way); W(O_FLAGS, was); }
    for (int s = 1; s <= 7; ++s)                                /* a slot he took (or killed) stays his */
        if ((hid >> s & 1) && !R(O_TYPE + s) && R(S_KIND + s - 1) && (f_mask >> s & 1)) W(O_TYPE + s, CARRIER);
    if (fired) {                                                /* 38:8615 + E55D */
        if (fired != 2) mm6_stats_fired(k);                     /* (2: the pose alone) */
        mm6_wpose_fired(k);
        wpn_can_shoot();
        W(0x97, mm6_wpose_frames()); W(0x98, 0x18); W(0x9E, 0);
        if (R(0x96) < 0x80) player_frameset(R(0x96));
        if (!d->silent) wpn_fire_sound(k);
    } else if (R(0x97)) {                                       /* 38:86B2: the pose ends */
        W(0x97, R(0x97) - 1);
        if (!R(0x97)) {
            player_frameset(mm6_controls_prg(0x3F, 0xE114 + ((R(0x9B) << 3 | R(0x94)) & 0xFF)));
            W(0x98, 0);
        }
    }
    return 1;                                                   /* RTS */
}

/* ---- shots (3F:E482, X = $8F) -------------------------------------------- */
int mm6_boss3w_routine(int slot);   /* [D3] mm6_boss3w.h */
int b3w_row(int table, int routine);
int b2w_themed(int boss_id, uint8_t v);      /* mm6_boss2w.h */
int wpn_mm2_wards(int t, int shot_x, uint8_t shot)
{
    const int c = R(O_CLASS + t) >> 4, m = mm6_enemies_mm2_type(t), b = m < 0 ? mm6_enemies_mm2_boss(t) : -1;
    if (m < 0 && b < 0) return -1;
    if (c == 2 || c == 6 || c == 8) return 1;
    if (c == 3) return ((R(O_FLAGS + t) & 0x40) != 0) == (shot_x > (R(O_XPAGE + t) << 8 | R(O_X + t)));   /* a shield in front */
    if (b < 0) return mm6_weapons_mm2_damage(m, -1, shot) == 0;
    if (R(0x0640) || mm6_weapons_mm2_heals(b, shot) || b2w_themed(b, shot) > 0 || (b < 8 && mm6_weak_hit(b, shot) > 0)) return 0;
    return mm6_weapons_mm2_damage(-1, b, shot) == 0;
}
/* MM2's own shots, each bounces off in its way, from enemies and bosses alike (0F weapon_*_deflect, 0B boss_hit_*; sound $2D; issue 140):
 * Atomic Fire is gone, Air Shooter stops there as a puff of 16 frames ($3D: mm6_wpn_air.c), Leaf Shield (type $3B) flutters down, Bubble Lead goes straight up, Quick
 * Boomerang ($3C) turns round and falls in a bow, Metal Blade goes up and on. Crash Bomber sticks (mm6_wpn_crash.c). */
#define BOUNCED 0xFC                           /* S_AUX of such a shot */
static void bounce_start(Shot *o)
{
    WSOUND(2, 0x2D, 0x27);
    o->shot = 0; o->aux = BOUNCED; o->phase = 0; o->timer = 0;
    switch (o->k) {
    case 1: o->fate = 2; break;
    case 2: o->kind = 1; o->anim = 0; o->vx = o->vy = 0; o->timer = 16; break;
    case 3: o->kind = 1; o->anim = 0; o->vx = o->vy = 0; break;
    case 4: o->vx = 0; o->vy = -0x400; break;
    case 5: o->kind = 1; o->anim = 0; o->right = !o->right; o->vx = o->right ? 0xC0 : -0xC0; o->vy = -0x400; break;
    case 7: o->vx = o->right ? 0x187 : -0x187; o->vy = -0x3B2; break;
    }
}
static void bounce_run(Shot *o)
{
    if (o->k == 3) {                                           /* type3B_bounce_ai: 2 frames still, 17 down and aside, faster and faster, to and fro */
        if (!o->phase && !o->timer) {
            o->right = !o->right; o->anim = o->right ? 2 : 1;
            o->vx = o->right ? 0x100 : -0x100; o->vy = 0x200; o->timer = 0x10; o->phase = 1;
        } else if (o->phase) {
            o->vx += o->right ? 0x40 : -0x40;
            if (!o->timer) { o->anim = 0; o->vx = o->vy = 0; o->timer = 2; o->phase = 0; }
        }
        o->timer--;
    } else if (o->k == 2) { if (--o->timer <= 0) o->fate = 2; else o->anim = (16 - o->timer) / 4; }
    else if (o->k == 5 && o->vy < 0x0C00) o->vy += 0x40;
    o->x += o->vx; o->y += o->vy;
}
/* An MM2 weapon's shot and the first thing 8FDF would find in its way: 0 MM6 goes on with its hit test, 1 it bounced, 2 no hit test (it
 * went through what it killed, as in MM2; a blast goes on over what it does nothing to) */
static int mm2_meets(int s, Shot *o)
{
    const int k = o->k;
    if (!o->shot || o->nohit || o->fate || k > 8 || o->hitbox >= 0x69 || mm6_crossover_current() < 0) return 0;
    const int bw = s_hbw[o->hitbox], bh = s_hbh[o->hitbox], x = wpx(o->x), y = wpx(o->y);
    for (int t = 0x15; t >= 8; --t) {
        const int c = R(O_CLASS + t) >> 4;
        if (!R(O_TYPE + t) || c == 5 || c == 7 || c == 0xD || !R(O_CLASS + t)) continue;
        const int h = R(O_HITBOX + t), dx = (R(O_XPAGE + t) << 8 | R(O_X + t)) - x, dy = R(O_Y + t) - (y & 0xFF);
        if (h >= 0x69 || abs(dx) > bw + s_hbw[h] || abs(dy) > bh + s_hbh[h]) continue;
        const int wards = wpn_mm2_wards(t, x, o->shot);
        if (wards > 0) {
            if (k == 8) return o->kind ? 2 : 0;
            if (mm6_enemies_mm2_boss(t) == 4) W(0x056C + t, 0xF0);   /* Quick Man reels (mm6_boss_quick.c) */
            bounce_start(o);
            return 1;
        }
        const int m = wards < 0 ? -1 : mm6_enemies_mm2_type(t), d = m < 0 ? 0 : mm6_weapons_mm2_damage(m, -1, o->shot);
        if (d <= 0 || c == 6) return 0;
        if (mm6_enemies_mm2_kills(t, d)) { W(0x056C + t, o->shot); return 2; }
        /* (8FDF lets a shot go on when its nibble > hp + 1: one that this enemy lives through is used up; not Atomic, its nibble is the charge) */
        if (k != 1 && mm6_enemies_mm2_shakes(t, d)) o->shot = 0xE1;
        return 0;
    }
    (void)s;
    return 0;
}
/* MM3-MM5: a weapon that does 0 damage to an enemy bounces off it. MM6's 8FDF would delete the shot (class-1 target that survives), so the
 * first target 8FDF would test is checked here: an enemy immune to the weapon gets MM6's own deflect (38:90D6) instead, as with a buster
 * shot on a shield. */
static int other_deflect(int s, int k, const Shot *o)
{
    if (!o->shot || o->nohit || k <= 8 || k == 30 || mm6_crossover_current() < 0) return 0;   /* (MM4 Skull Barrier: deleted, not deflected) */
    if (k >= MM6_WEAPONS_MM1_FIRST) return 0;                  /* MM1: no generic deflect (0 = no effect, MM1_WEAPONS.md 1.3) */
    int bw = s_hbw[o->hitbox], bh = s_hbh[o->hitbox], x = wpx(o->x), y = wpx(o->y);
    for (int t = 0x15; t >= 8; --t) {
        int c = R(O_CLASS + t) >> 4;
        if (!R(O_TYPE + t) || c == 5 || c == 7 || c == 0xD || (!c && !R(O_CLASS + t))) continue;
        int h = R(O_HITBOX + t), dx = (R(O_XPAGE + t) << 8 | R(O_X + t)) - x, dy = R(O_Y + t) - (y & 0xFF);
        if (h >= 0x69 || abs(dx) > bw + s_hbw[h] || abs(dy) > bh + s_hbh[h]) continue;
        if (k >= 33) {                                          /* MM5: 0 in its table = tink (Water: consumed) */
            int m = mm6_enemies_mm5_type(t);
            if (k == 34 || m < 0 || (mm6_weapons_mm5_damage(m, o->shot) & 0x7F) != 0) return 0;
        } else if (k >= 23) {                                   /* MM4: 0 in its table = tink */
            int m = mm6_enemies_mm4_type(t);
            if (m < 0 || mm6_weapons_mm4_damage(m, o->shot) != 0) return 0;
        } else {                                                /* MM3: 0 = tink; $58 (freeze) is Spark's */
            int rt = mm6_boss3w_routine(t);                     /* [D3] an MM3 endgame boss: its live routine */
            if (rt >= 0) { if (k > 16 || b3w_row(2 + k - 9, rt) != 0) return 0; }   /* (b3w tables 2-9: Needle-Shadow) */
            else {
                int m = mm6_enemies_mm3_type(t);
                if (m < 0 || wpn3_damage(k, m) != 0) return 0;
            }
        }
        int sp = abs(o->vx) >> 8;
        W(O_CLASS + s, 0); W(S_KIND + s - 1, 0);                /* MM6 owns it from now on */
        W(O_VX + s, sp < 2 ? 2 : sp); W(O_VXSUB + s, 0); W(O_VY + s, 0); W(O_VYSUB + s, 0xFC);
        uint8_t f = R(O_FLAGS + s) ^ 0x40;
        W(O_FLAGS + s, f); W(O_DIR + s, mm6_controls_prg(0x38, 0x9117 + (f >> 6 & 1)));
        if (!mm6_music_stage_sound(0x27)) SOUND(0x27);
        return 1;
    }
    return 0;
}
/* Mega Man's turn begins: on Rush Jet in flight he stands (issue 80, MM4 3C:$820C), and on the ground he does while he throws one of MM2's weapons
 * (issue 99); he may turn round then, as in MM2. $99 is Left / Right for MM6's walk; $40 stays, a throw is aimed with it.
 * MM2 only takes his speed away (0E:$880D): he is still in his run, and goes on at full speed after the 16 frames. Here he stands, and MM6 begins
 * every walk with a step of 6 frames in one place (38:8069, $95): 22 frames a throw. Who ran into the throw has that step behind him, and so has
 * who held the direction for as long in it. */
int mm6_rush_jet_rider(void);
int mm6_wpn1_arm_holds(void);
void mm6_wpn1_magnet_under(int slot);
enum { FIRST_STEP = 6 };
static uint8_t s_stepped[2];                                     /* by seat: frames of that step a throw has taken off */
NES_MOD_CONSTRUCTOR(keep_stepped) { MM6_KEEP("weapons.stepped", s_stepped); }
static void stand_still(void)
{
    uint8_t *step = &s_stepped[mm6_coop_seat() & 1];
    if (R(O_TYPE) == 4 && R(0x03E5) < 0x80 && mm6_wpn4_wire_holds()) { *step = 0; return; }
    /* a block in his hands (Super Arm): no ladder, and Down and A is a jump (issue 117) */
    if (R(O_TYPE) == 4 && R(0x94) != 4 && R(0x94) != 5 && mm6_wpn1_arm_holds()) W(0x40, R(0x40) & ~0x0C);
    if (R(O_TYPE) != 4 || R(0x94) > 2 || R(0x03E5) >= 0x80) { *step = 0; return; }
    if (mm6_rush_jet_rider()) {
        *step = 0;
        if (R(0x9A)) W(0x40, R(0x40) & ~4);                     /* Down and A: a jump, no slide */
        W(0x99, 0);
    } else if (mm6_wpose_stops()) {
        const int to = R(0x99);
        if (to && to != R(0x03CE) && mm6_wpose_stops() < 2) { W(0x03CE, to); W(O_FLAGS, (R(O_FLAGS) & ~0x40) | (to == 1 ? 0x40 : 0)); }
        *step = (uint8_t)(!to ? 0 : R(0x94) == 2 || *step >= FIRST_STEP ? FIRST_STEP : *step + 1);
        W(0x99, 0);
    } else if (*step) {
        if (R(0x94) == 1 && R(0x95) > FIRST_STEP - *step) W(0x95, *step < FIRST_STEP ? FIRST_STEP - *step : 1);
        if (R(0x94) || !R(0x99)) *step = 0;                     /* (he still stands in the turn in which the step begins) */
    }
}
static int on_object(uint16_t addr)
{
    (void)addr;
    if (!s_on || cyc_mod_isolated()) return 0;
    int s = R(0x8F);
    /* E482 is JMP ($0008): the object loop's AI call (where $08/$09 = the slot's
     * continuation) and also 8FDF's hit-handler call with X = the shot. Only the
     * first runs the AI. */
    if (s >= 0 && s <= 0x17 && (R(0x08) != R(O_CONT_LO + s) || R(0x09) != R(O_CONT_HI + s))) return 0;
    if (!s) { stand_still(); return 0; }
    if (is_plat(s)) {                                           /* Rush, MM2 items */
        int k = R(0x03E5 + s);
        if (k == MM6_ZERO_PLAT) { mm6_zero_plat_run(s); return 1; }   /* [ZERO] one of his platforms */
        const WpnDef *d = k >= 1 && k <= WPN_COUNT ? def_of(k) : NULL;
        if (d && d->platform) mm6_coop_plat(s, d->platform); else wpn_plat_kill(s);
        return 1;
    }
    if (s >= 8 && s <= 0x15) return mm6_weapons_freezes(s);    /* Time Stopper */
    if (s < 1 || s > 7 || !is_ours(s)) return 0;
    if (foe_slot(s)) {                                          /* [B1b] a foe shot: run in a foe call */
        foe_enter();
        int r = shot_run(s);
        foe_leave();
        return r;
    }
    return shot_run(s);
}
/* 38:8D4F: Power Mega Man's punch looks for one of MM6's boxes, each frame it is out; MM1's Guts blocks go the same way */
static int on_punch(uint16_t addr) { (void)addr; return !cyc_mod_isolated() && wpn1_guts_punch(R(0x8F)); }

/* [B1b] after a foe shot's shot(): no MM6 hit test (it never hits enemies); a live shot byte touching Mega
 * Man hurts him (the foe's proxy, MM1's in-fight contact damage); off the screen it goes as 9AF7 / E485
 * would delete it (screen x < 4 or > 255, y off the screen) unless the shot asked for nohit */
static int foe_after(int s, const Shot *o)
{
    int x = wpx(o->x), y = wpx(o->y), h = o->hitbox < 0x69 ? o->hitbox : 0x05, sx = x - wpn_cam_x();
    s_foe_x = x;
    if (o->shot && !o->hidden && foe_touch(x, y, s_hbw[h], s_hbh[h])) foe_hurt();
    if (!o->nohit && (sx < 4 || sx > 255 || y < 0 || y >= 0xF8)) { W(O_TYPE + s, 0); W(0x03FC + s, 0xFF); W(S_KIND + s - 1, 0); W(S_AUX + s - 1, 0); }
    return 1;
}
/* the weapons that melt MM6's ice (user, 2026-12-27): Atomic Fire, Pharaoh Shot, Napalm Bomb (the blast), Fire Storm, Magma
 * Bazooka, Solar Blaze ([MM7] and Scorch Wheel, by itself: mm6_wpn7.c) */
static int fire_weapon(int k) { return k == 1 || k == 26 || k == 39 || k == 47 || k == 51 || k == 65; }
static int shot_run(int s)
{
    int i = s - 1, ki = R(S_KIND + i) - 1, k = 0;
    for (int w = 1; w <= WPN_COUNT; ++w) if (k_wpn[w - 1].nkinds && ki >= k_wpn[w - 1].kind && ki < k_wpn[w - 1].kind + k_wpn[w - 1].nkinds) k = w;
    if (!R(O_CLASS + s) && R(O_VYSUB + s) == 0xFC && R(S_AUX + i) != EXPL_MARK) {   /* 8FDF deflected it (90D6 sets $05DF = $FC): MM6 moves it away */
        W(S_KIND + i, 0);
        return 0;
    }
    if (R(S_AUX + i) == EXPL_MARK) {                            /* wpn_explosion_at: shown, then gone */
        int t = R(O_TIMER + s) + 1;
        if (t >= s_expl_frames) { W(O_TYPE + s, 0); W(0x03FC + s, 0xFF); W(S_KIND + i, 0); W(S_AUX + i, 0); return 1; }
        W(O_TIMER + s, t);
        return 1;
    }
    const WpnDef *d = def_of(k);
    if (!k || !d || !d->shot || (s_foe && (!f_owner || sel() != k))) { W(O_TYPE + s, 0); W(0x03FC + s, 0xFF); return 1; }   /* [B1b] a foe shot goes with its owner / the player's choice */
    Shot o;
    memset(&o, 0, sizeof o);
    o.slot = s; o.k = k; o.kind = ki - k_wpn[k - 1].kind;
    o.x = (int32_t)(R(O_XPAGE + s) << 16 | R(O_X + s) << 8 | R(O_XSUB + s));
    o.y = (int32_t)((int8_t)R(O_YPAGE + s) * 65536 + (R(O_Y + s) << 8 | R(O_YSUB + s)));
    o.vx = (int16_t)(R(S_VXL + i) | R(S_VXH + i) << 8); o.vy = (int16_t)(R(S_VYL + i) | R(S_VYH + i) << 8);
    o.phase = R(O_PHASE + s); o.timer = R(O_TIMER + s); o.aux = R(S_AUX + i);
    o.right = (R(O_FLAGS + s) & 0x40) != 0;
    o.shot = R(O_CLASS + s); o.hitbox = R(O_HITBOX + s); o.anim = -1;
    int kind0 = o.kind;
    if (s_foe) s_foe_x = wpx(o.x);                              /* [B1b] */
    if (k <= 8 && o.aux == BOUNCED && !o.shot) bounce_run(&o); else d->shot(&o);
    const int met = s_foe ? 0 : mm2_meets(s, &o);
    if (o.fate == 2) { W(O_TYPE + s, 0); W(0x03FC + s, 0xFF); W(S_KIND + i, 0); W(S_AUX + i, 0); return 1; }
    if (o.kind != kind0 && o.kind >= 0 && o.kind < k_wpn[k - 1].nkinds) {   /* shot() switched sprite kind */
        ki = k_wpn[k - 1].kind + o.kind;
        W(S_KIND + i, ki + 1);
        if (o.anim < 0 && !o.loop) o.anim = 0;
    }
    W(O_XPAGE + s, (uint8_t)(o.x >> 16)); W(O_X + s, (uint8_t)(o.x >> 8)); W(O_XSUB + s, (uint8_t)o.x);
    W(O_YPAGE + s, (uint8_t)(o.y >> 16)); W(O_Y + s, (uint8_t)(o.y >> 8)); W(O_YSUB + s, (uint8_t)o.y);
    W(O_VX + s, 0); W(O_VY + s, 0); W(O_VYSUB + s, 0);   /* 9AF7 moves by these ($05B1 + slot is S_KIND) */
    W(S_VXL + i, o.vx); W(S_VXH + i, o.vx >> 8); W(S_VYL + i, o.vy); W(S_VYH + i, o.vy >> 8);
    W(O_PHASE + s, o.phase); W(O_TIMER + s, o.timer); W(S_AUX + i, o.aux);
    W(O_CLASS + s, o.shot); W(O_HITBOX + s, o.hitbox);
    int fs = -1;
    if (o.loop) fs = s_fs_base[ki] + k_wpn_kind[ki].frames;
    else if (o.anim >= 0) fs = s_fs_base[ki] + (o.anim < k_wpn_kind[ki].frames ? o.anim : k_wpn_kind[ki].frames - 1);
    if (fs >= 0) set_frameset(s, ki, fs);
    int empty = fs >= 0 && s_fs_empty[bank_of(ki)][fs];
    W(O_FLAGS + s, (R(O_FLAGS + s) & 0x20) | (o.right ? 0x40 : 0) | (o.hidden || empty ? 1 : 0));
    if (s_foe) return foe_after(s, &o);                         /* [B1b] */
    if (o.shot && o.hitbox < 0x69 && fire_weapon(k)) {          /* MM6's ice, as its Flame Blast (the shot goes on) */
        const int x = wpx(o.x), y = wpx(o.y), bw = s_hbw[o.hitbox], bh = s_hbh[o.hitbox];
        mm6_cells_melt(x - bw, y - bh, x + bw, y + bh);
    }
    if (met) return met == 2;
    if (other_deflect(s, k, &o)) return 0;
    /* a bomb on one of MM3's walls (every other shot bounces off them): no hit test, it blows up there */
    if ((k == 8 || k == 25 || k == 29 || k == 39 || k == 46) && !o.nohit && o.hitbox < 0x69) {
        const int x = wpx(o.x), y = wpx(o.y), w = s_hbw[o.hitbox] + 1, h = s_hbh[o.hitbox] + 1;
        if (mm6_set3_wall_at(x - w, y - h, x + w, y + h) >= 0) return 1;
    }
    return o.nohit;                                             /* 0: MM6's 9AF7 hit test and off-screen check */
}

/* ---- Mega Man's colours (3E:C9EF, A = palette set) ------------------------- */
static void apply_palette(int k)
{
    const uint8_t *p = k_wpn[k - 1].game == 5 && s_mm5 ? s_mm5 + k_wpn[k - 1].pal_off : k_wpn[k - 1].pal;   /* MM5: from its ROM */
    /* $0370 is uploaded to $3F10, the backdrop's mirror: keep the backdrop
     * (0F here flashed a sky stage black for a frame on every switch) */
    W(0x0370, R(0x0360)); W(0x0371, p[0]); W(0x0372, p[1]); W(0x0373, p[2]);
    W(0x46, 1);
}
/* Weapon-get screen, 3B:BDC3 (A = $F7 + $0699): the big Mega Man after the flash is BG
 * tiles in BG palette 1, which MM6's sets $F8-$FF fill with 0F, the weapon's light colour,
 * its dark one and a darker one (sets $B0-$B7 vs $F8-$FF: 20 24 -> 20 24 14, 37 26 -> 37 26 16;
 * Wind's 20 00 -> 20 10 00). The crossover runs the screen with $0699 = 0, whose set $F7
 * writes no BG colours (the body stayed black), so weapon W_GET's colours go there. */
int mm6_weapons_colours(int k, uint8_t *light, uint8_t *dark)
{
    if (k < 1 || k > WPN_COUNT || !src_of(k)) return 0;
    const uint8_t *p = k_wpn[k - 1].game == 5 && s_mm5 ? s_mm5 + k_wpn[k - 1].pal_off : k_wpn[k - 1].pal;
    *light = p[1] & 0x3F; *dark = p[2] & 0x3F;
    return 1;
}
static void apply_get_palette(int k)
{
    const uint8_t *p = k_wpn[k - 1].game == 5 && s_mm5 ? s_mm5 + k_wpn[k - 1].pal_off : k_wpn[k - 1].pal;
    uint8_t c1 = p[1] & 0x3F, c2 = p[2] & 0x3F, mid = c2, dark;
    if ((c2 & 0x0F) >= 0x0D) dark = 0x0F;                       /* (a black: keep it) */
    else if (c2 >= 0x10) dark = (uint8_t)(c2 - 0x10);
    else { mid = (uint8_t)(c2 + 0x10); dark = c2; }             /* as Wind's 20 00 -> 20 10 00 */
    W(0x0364, 0x0F); W(0x0365, c1); W(0x0366, mid); W(0x0367, dark);
    W(0x46, 1);
}
static int on_palette(uint16_t addr)
{
    (void)addr;
    CycModRegs r; cyc_mod_regs(&r);
    if (s_on && R(W_GET) >= 1 && R(W_GET) <= WPN_COUNT && r.a == 0xF7) { apply_get_palette(R(W_GET)); return 1; }
    int k = sel();
    if (!k && s_on) k = k_of(s_stash);
    if (s_on && R(W_GET) >= 1 && R(W_GET) <= WPN_COUNT && r.a == 0xAF) k = R(W_GET);   /* weapon get: $AF + $0699 (0) */
    else if (!k || r.a != PAL_SET) return 0;
    apply_palette(k);
    return 1;
}

/* the 16 bytes of a weapon tile as MM6 shows it: MM1's sprite tiles drawn with
 * palettes 0-1 (Mega Man's, MM6 order 0F 0F light dark) have their pixel values
 * 1/2/3 remapped to 2/3/1 (MM1 order 0F light dark 0F): low plane = high, high
 * plane = low ^ high (gen_weapon_data.py, WpnSet.raw) */
static void tile_bytes(int k, uint32_t off, int raw, uint8_t out[16])
{
    const uint8_t *src = src_of(k) + off;
    if (k_wpn[k - 1].game != 1 || raw) { memcpy(out, src, 16); return; }
    for (int r = 0; r < 8; ++r) { out[r] = src[8 + r]; out[8 + r] = (uint8_t)(src[r] ^ src[8 + r]); }
}
static uint8_t *s_tiles_out;                     /* (within one call: poke_tiles writes there, not to CHR-RAM) */
static void poke_tile(int k, uint32_t off, int raw, uint16_t addr)
{
    uint8_t t[16];
    tile_bytes(k, off, raw, t);
    if (s_tiles_out) { memcpy(s_tiles_out + addr - 0x1000, t, 16); return; }
    for (int b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(addr + b), t[b]);
}
/* weapon k's tiles as its sheet has them, for a WpnDef.tiles that changes some: how many */
int wpn_sheet_tiles(int k, uint8_t *out)
{
    if (k < 1 || k > WPN_COUNT || !src_of(k)) return 0;
    for (int t = 0; t < k_wpn[k - 1].ntiles; ++t) tile_bytes(k, k_wpn[k - 1].tile[t], 0, out + 16 * t);
    return k_wpn[k - 1].ntiles;
}

/* the tile that is `on` tiles after the sheet's tile t in the game's ROM */
void wpn_rom_tile(int k, int t, int on, uint8_t out[16]) { tile_bytes(k, k_wpn[k - 1].tile[t] + 16u * (unsigned)on, 0, out); }

/* ---- shot tiles $71-$7F (every stage frame, 3F:E41C) ---------------------- */
/* The X buster (mm6_host.c) fires MM6's own shots with a crossover weapon kept
 * equipped; their art (the charged shot's above all) is in the buster's tiles
 * $71-$7F, which poke_tiles overwrites. From mm6_weapons_buster_shot() until
 * no MM6 shot is left in slots 1-7 (and X is let go), the buster's own tiles
 * are put there instead (a crossover shot out meanwhile draws with them). */
static uint8_t s_buster_tiles[2];               /* (each player's) */
NES_MOD_CONSTRUCTOR(keep_weapons_buster) { MM6_KEEP("weapons.buster-tiles", s_buster_tiles); }
void mm6_weapons_buster_shot(void) { if (s_on) s_buster_tiles[mm6_coop_seat()] = 1; }
static int buster_tiles(void)
{
    if (!s_buster_tiles[mm6_coop_seat()]) return 0;
    int out = mm6_controls_buster_held();
    for (int s = 1; s <= 7 && !out; ++s) if (R(O_TYPE + s) && R(O_TYPE + s) != CARRIER) out = 1;
    uint8_t chr[2048];
    if (!out || !mm6_controls_buster_tiles(chr)) { s_buster_tiles[mm6_coop_seat()] = 0; return 0; }
    for (int b = 0x710; b < 0x800; ++b) cyc_mod_chr_poke((uint16_t)(0x1000 + b), chr[b]);
    return 1;
}
static void poke_tiles(int k)
{
    const WpnInfo *w = &k_wpn[k - 1];
    const WpnDef *d = def_of(k);
    uint8_t own[15 * 16];
    const int n = d && d->tiles ? d->tiles(own) : 0;            /* tiles it made itself (Super Arm: MM6's boxes) */
    if (n > 0) {
        if (s_tiles_out) { memcpy(s_tiles_out + 0x710, own, (size_t)n * 16); return; }
        for (int b = 0; b < n * 16; ++b) cyc_mod_chr_poke((uint16_t)(0x1710 + b), own[b]);
        return;
    }
    if (w->nsets) {                                             /* MM5: the tile set the weapon shows now */
        const int his = d && d->tileset && k >= MM6_WEAPONS_MM7_FIRST && !wpn_count(k, -1) && mm6_weapons_foe_shots(k) > 0;   /* [MM7] only the foe's are out */
        if (his) foe_enter();
        int set = d && d->tileset ? d->tileset() : 0;
        if (his) foe_leave();
        if (set < 0 || set >= w->nsets) set = 0;
        const WpnSet *st = &k_wpn_set[w->set + set];
        for (int t = 0; t < st->n; ++t) poke_tile(k, k_wpn_tset[st->first + t], st->raw, (uint16_t)(0x1710 + 16 * t));
        return;
    }
    for (int t = 0; t < w->ntiles; ++t) {
        if (s_tiles_out) { memcpy(s_tiles_out + 0x710 + 16 * t, src_of(k) + w->tile[t], 16); continue; }
        for (int b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(0x1710 + 16 * t + b), src_of(k)[w->tile[t] + b]);
    }
}
/* The colours of the shot tile `tile` ($71-$7F) that are not the weapon's: MM9's and MM10's shots have white and skin of his face too (mm6_en9x_weapon_hues), which
 * the console's one row for them has not. By what is in the tile now, so it does not matter which set is loaded, or if the X buster's are. NULL: none */
const uint8_t *mm6_weapons_hues(int tile)
{
    const int k = s_on && tile >= 0x71 && tile <= 0x7F ? sel() : 0;
    if (!k || k_wpn[k - 1].game != 9 || !src_of(k)) return NULL;
    const WpnInfo *w = &k_wpn[k - 1];
    uint8_t now[16];
    unsigned any = 0;
    for (int b = 0; b < 16; ++b) any |= now[b] = cyc_render_chr((uint16_t)(0x1000 + 16 * tile + b));
    if (!any) return NULL;
    const int sets = w->nsets, first = sets ? k_wpn_set[w->set].first : 0, n = sets ? k_wpn_set[w->set + sets - 1].first + k_wpn_set[w->set + sets - 1].n - first : w->ntiles;
    for (int t = 0; t < n; ++t) {
        const uint32_t off = sets ? k_wpn_tset[first + t] : w->tile[t];
        if (!memcmp(src_of(k) + off, now, 16)) return mm6_en9x_weapon_hues(off / 16);
    }
    return NULL;
}
/* co-op (mm6_host.c): the tiles of the weapon in use, to CHR-RAM or into out ($1000-$17FF) */
int mm6_weapons_tiles(uint8_t *out)
{
    const int k = sel();
    if (!k || !src_of(k)) return 1;
    if (s_buster_tiles[mm6_coop_seat()] && out) return 1;       /* (his X buster's shots are out: its own) */
    s_tiles_out = out;
    poke_tiles(k);
    s_tiles_out = NULL;
    return 1;
}
void mm6_weapons_shared(uint8_t *kept, int load)                /* s5_cur and s5_en: each player has his own */
{
    if (load) { s5_cur = kept[0] <= SHARED_N ? kept[0] : 0; memcpy(s5_en, kept + 1, SHARED_N); return; }
    kept[0] = s5_cur; memcpy(kept + 1, s5_en, SHARED_N);
}
int mm6_weapons_plat(int slot) { return s_on && is_plat(slot); }
void mm6_weapons_solids(uint32_t mask)                          /* before a player moves: solid for him when he is over it */
{
    for (int s = 8; s <= 0x15; ++s) if ((mask >> s & 1) && is_plat(s)) {
        if (R(0x03E5 + s) == 49) mm6_wpn1_magnet_under(s); else solid_from_above(s, 1);
    }
}
void mm6_weapons_hitting(int k) { if (s_on && k != s_tbl_k) boss_tables_of(k); }
int mm6_weapons_draws(void) { const WpnDef *d = s_on && sel() ? def_of(sel()) : NULL; return d && (d->draw || d->late); }
void mm6_weapons_draw(void)
{
    if (!mm6_weapons_draws()) return;
    const WpnDef *d = def_of(sel());
    if (d->draw) d->draw();
    if (d->late) d->late();
}
void wpn_draw_frame(int k, int kind, int anim, int x, int y, int right)
{
    if (k < 1 || k > WPN_COUNT || !src_of(k) || kind < 0 || kind >= k_wpn[k - 1].nkinds) return;
    const WpnKind *kd = &k_wpn_kind[kind_index(k, kind)];
    if (anim < 0 || anim >= kd->frames) return;
    const WpnFrame *fr = &k_wpn_frame[kd->frame + anim];
    int sx = x - wpn_cam_x();
    for (int i = 0; i < fr->n; ++i) {
        const WpnSpr *sp = &k_wpn_spr[fr->spr + i];
        int dx = right ? -sp->x - 8 : sp->x;
        wpn_oam(sx + dx, y + sp->y, sp->tile, sp->attr ^ (right ? 0x40 : 0));
    }
}
/* QA: MM6_WPN_EQUIP=k (1-76) keeps weapon k equipped while the player is in play (routes
 * cannot press L / R; owned weapons only: pair it with MM6_WPN_BEATEN), another one from a frame on with k,FRAME:k2; co-op:
 * MM6_WPN_EQUIP2 is player 2's */
static void qa_equip(void)
{
    const char *eq = getenv(mm6_coop_seat() ? "MM6_WPN_EQUIP2" : "MM6_WPN_EQUIP");
    if (eq) {
        int qk = atoi(eq);
        while ((eq = strchr(eq, ',')) != NULL) { const char *of = strchr(++eq, ':'); if (of && (long)cyc_ring_frame >= atol(eq)) qk = atoi(of + 1); }
        if (qk >= 1 && qk <= WPN_COUNT && sel() != qk && R(0x03A0) == 0x04 && !R(W_GET) && en_get(qk) != 0x80)   /* (the weapon-get demo shows its own) */
            mm6_weapons_equip(is_shared(qk) ? 0xA0 + qk - 33 : val_of(qk), 1);   /* VIRT5 (below) */
    }
}
/* mm6_wname.c, in the NMI: the name's letters have left the tiles of the weapon in use */
void mm6_weapons_retile(void)
{
    const int k = s_on ? sel() : 0;
    if (k && src_of(k) && R(0x07F8) == R(0x07F9) && !buster_tiles()) poke_tiles(k);
}
static int on_frame(uint16_t addr)
{
    (void)addr;
    if (s_on) qa_equip();
    if (s_on && getenv("MM6_WPN_FULL") && R(0x03A0) == 0x04)    /* QA: owned weapons kept full (routes that fire all fight) */
        for (int qk = 1; qk <= WPN_COUNT; ++qk) if (src_of(qk) && (!is_shared(qk) || qk >= 50) && en_get(qk) != 0x80) en_set(qk, 0x1B);
    int k = sel();
    if (k && src_of(k) && R(0x07F8) == R(0x07F9) && !buster_tiles() && !mm6_wname_up()) {   /* (its name's letters are there: at a gate this comes after they were put, issue 112) */
        poke_tiles(k);
        if (k >= MM6_WEAPONS_MM7_FIRST) mm6_view_chr_changed(0x1710, 15 * 16);   /* (the wide picture took its tiles in the NMI) */
    }
    if (s_on && k != s_tbl_k) boss_tables(1);
    if (s_on) frz_tick();
    if (s_on && R(W_FROZEN) == 2 && !wpn_count(23, -1)) W(W_FROZEN, 0);   /* Flash Stopper lost (death, scene) */
    if (s_on && R(W_FROZEN) == 1 && ((R(O_TYPE) != 4 && !wpn_count(6, -1)) || (R(0x03E5) & 0x80))) W(W_FROZEN, 0);   /* Time Stopper: he died or beams in */
    return 0;
}

/* ---- ownership (3B:BA3F, stage entry: MM6 refills its weapons) ------------- */
/* boss k-1 beaten gives weapon k (1-16); MM3: Rush Coil from the start, Rush
 * Jet with Needle Man (boss 8) or four of MM9's eight, Rush Marine with Shadow Man (boss 15); MM2
 * (boss_beaten_mask_hi $C281): Item-1 with Heat Man (0), Item-2 with Air Man
 * (1), Item-3 with Flash Man (5). MM4 boss j (16 + j) gives weapon 23 + j;
 * MM4's adaptor items lie in Dive Man's (Wire) and Pharaoh Man's stage
 * (Balloon) as in MM4, and come with those two (22, 19) too. MM1 (43-49):
 * boss 32 + j gives {43, 45, 46, 47, 48, 44}[j] (mm6_bosses_weapon), the Magnet
 * Beam (49) is the pickup in Elec Man's stage (s1_magnet). */
static int owned_by(uint64_t beaten, int k)
{
    if (!src_of(k)) return 0;
    static const uint8_t k_mm1_boss[6] = {32, 37, 33, 34, 35, 36};   /* weapons 43-48: Cut Guts Ice Bomb Fire Elec */
    if (k == 49) return s1_magnet;
    if ((k == 18 || k == 19) && mm6_bass_treble()) return 0;    /* [BASS] no Rush: his Treble Boost is weapon 17 */
    if (k >= 17 && k <= 19 && mm6_zero_selected()) return 0;    /* [ZERO] no Rush at all (user, 2027-01-02) */
    if (k >= MM6_WEAPONS_MM7_FIRST) return s7_won >> (k - MM6_WEAPONS_MM7_FIRST) & 1;   /* [MM7] by stage slot */
    if (k >= MM6_WEAPONS_DLC10_FIRST) return (getenv("MM6_WPN_DLC10") ? 7 : mm6_bosses_special10() | mm6_char_other_special10()) >> (k - MM6_WEAPONS_DLC10_FIRST) & 1;   /* [MM10] its special stages' (QA: MM6_WPN_DLC10=1 all three) */
    if (k >= MM6_WEAPONS_MM10_FIRST) return s10_won >> (k - MM6_WEAPONS_MM10_FIRST) & 1;   /* [MM10] by stage slot (stages 131-138: no bit in the mask) */
    if (k >= 50) return (s9_won | mm6_bosses_beaten9()) >> (k == 50 ? 7 : k - 51) & 1;   /* [MM9] stages 76-83: no bit in the mask */
    if (k >= MM6_WEAPONS_MM1_FIRST) return beaten >> k_mm1_boss[k - MM6_WEAPONS_MM1_FIRST] & 1;
    if (k == 41) return beaten >> 28 & 1;                       /* MM5: Super Arrow with Star Man's weapon get */
    if (k == 42) return s5_letters == 0xFF;                      /* MM5 Beat: all eight letter plates (M E G A M A N V) */
    if (k >= 33) return beaten >> (24 + k - 33) & 1;
    if (k == 31) return (beaten >> 22 & 1) || mm6_tanks_wire();
    if (k == 32) return (beaten >> 19 & 1) || mm6_tanks_balloon();
    if (k >= 23) return beaten >> (16 + k - 23) & 1;
    if (k <= 16) return beaten >> (k - 1) & 1;
    if (k >= 20) return beaten >> (k == 20 ? 0 : k == 21 ? 1 : 5) & 1;
    if (k == 18 && !(beaten >> 8 & 1)) {                         /* [MM9] its Rush Jet comes with four of its eight; Wily 1's long spikes need it */
        int n = 0;
        for (unsigned m = (s9_won | mm6_bosses_beaten9()) & 0xFF; m; m &= m - 1) ++n;
        return n >= 4;
    }
    return k == 17 ? 1 : k == 18 ? 1 : beaten >> 15 & 1;
}
/* 3E:CDC3, a stage begins (after a death too): MM6 loads the buster's tiles here, but takes the weapon off only at its end (CE32). In
 * between poke_tiles put the weapon's tiles over the fresh ones: the charged shots then were made of them
 * until the next weapon change (issue 114: the Super Arm's block, just won). So a crossover weapon goes first. */
static int on_stage_begin(uint16_t addr)
{
    (void)addr;
    if (!cyc_mod_isolated() && sel()) W(0x0699, 0);
    return 0;
}
static int on_stage_entry(uint16_t addr)
{
    (void)addr;
    if (!s_on) return 0;
    uint64_t beaten = mm6_bosses_beaten() | mm6_char_other_beaten();   /* [PM] weapons are shared: either character's wins */
    const char *qa = getenv("MM6_WPN_BEATEN");                   /* QA: hex mask of bosses counted as beaten here */
    if (qa) beaten |= (uint64_t)strtoull(qa, NULL, 16);
    if ((qa = getenv("MM6_WPN_LETTERS")) != NULL) s5_letters |= (uint8_t)strtoul(qa, NULL, 16);   /* QA: Beat plates */
    if (getenv("MM6_WPN_MAGNET")) s1_magnet = 1;                 /* QA: MM1's Magnet Beam picked up */
    if (getenv("MM6_WPN_CONCRETE")) s9_won |= 0x80;              /* QA: [MM9] Concrete Shot owned */
    if (getenv("MM6_WPN_MM9")) s9_won = 0xFF;                    /* QA: [MM9] all eight */
    if (getenv("MM6_WPN_MM10")) s10_won = 0xFF;                  /* QA: [MM10] all its weapons */
    if (getenv("MM6_WPN_MM7")) s7_won = 0xFF;                    /* QA: [MM7] likewise */
    if ((qa = getenv("MM6_WPN_PLATES")) != NULL) s7_plates |= (uint8_t)(strtoul(qa, NULL, 16) & 15);   /* QA: [MM7] R U S H */
    const int keep = mm6_wily2_keep_ammo() || mm6_wily3_keep_ammo();   /* MM2 / [S3] MM3 Wily chained: energy carried over */
    for (int k = 1; k <= WPN_COUNT && !keep; ++k) en_set(k, owned_by(beaten, k) ? 0x1B : 0x80);
    if (!keep) mm6_char_mm6_weapons();                           /* [PM] MM6's own weapons the other character won (MM6's refill follows) */
    W(W_FROZEN, 0); s_stash = 0; W(W_GET, 0); W(W4_RAIN_HIT, 0); W(W4_RAIN_HIT + 1, 0); W(W4_RAIN_SHOW, 0);
    s_page = 0; s_pending = 0; s_ncols = 0; s_swapped = 0; s_pick = 0; s_scene = 0;
    memset(s1_frz, 0, sizeof s1_frz); memset(s_drag, 0, sizeof s_drag);
    f_mask = f_owner = f_proxy = f_new = f_held = 0; memset(f_bank, 0, sizeof f_bank);   /* [B1b] */
    return keep;                                                 /* keep: RTS, MM6's own refill skipped too */
}
const char *mm6_weapons_name(int k)                              /* always English: it goes into the cartridge too, which is the same online (mm6_names where it is shown) */
{
    if (k < 1 || k > WPN_COUNT || !src_of(k)) return NULL;
    return k == MM6_BASS_TREBLE && mm6_bass_treble() ? "TREBLE B" : k_wpn[k - 1].name;   /* [BASS] as in the pause menu */
}

/* ---- MM6's weapon-get screen (3B:BD1B) for an MM2 boss --------------------
 * mm6_crossover's stage overrides make F700[0] = 0 (the screen runs with the
 * buster as a stand-in until its demo) and put the MM2 name in text list $60.
 * $0698 (free) = k while it runs: its palette $AF+$0699 becomes the MM2
 * colours, and 3B:BE42 (after the grant and the gfx load) selects the MM2
 * weapon for the demo, which fires through the 856A hook. */
void mm6_weapons_get(int k) { if (s_on && k >= 1 && k <= WPN_COUNT) W(W_GET, k); }
static int on_get_demo(uint16_t addr)
{
    (void)addr;
    int k = R(W_GET);
    if (!s_on || k < 1 || k > WPN_COUNT || !src_of(k)) return 0;
    sel5(k);
    W(0x0699, val_of(k)); en_set(k, 0x1B);
    poke_tiles(k);
    return 0;
}

void mm6_weapons_grant(int k)
{
    if (s_on && k >= 1 && k <= WPN_COUNT && src_of(k)) { en_set(k, 0x1B); mm6_coop_grant(ea(k), is_shared(k) ? k - 32 : 0); }
}

/* ---- the weapon menu: one strip of columns, scrolled left / right ---------- */
static const char *const k_page1_name[10] = {"M.BUSTER", "Y.SPEAR", "W.STORM", "B.ATTACK", "F.BLAST",
                                             "PLANT.B", "KNIGHT.C", "SILVER.T", "C.FLASH", "BEAT"};
static const uint8_t k_page1_icon[10][4] = {{0x70, 0x71, 0x72, 0x73}, {0x6E, 0x6F, 0x7E, 0x7F}, {0x6C, 0x6D, 0x7C, 0x7D},
    {0x48, 0x49, 0x58, 0x59}, {0x4C, 0x4D, 0x5C, 0x5D}, {0x68, 0x69, 0x78, 0x79}, {0x66, 0x67, 0x76, 0x77},
    {0x6A, 0x6B, 0x7A, 0x7B}, {0x4A, 0x4B, 0x5A, 0x5B}, {0x74, 0x75, 0xE6, 0xE7}};
/* BG tiles $B0-$D7 (4 per screen cell 0-9): never used by the menu screen ($80-$E5 are free; mm6_tanks.c
 * has $A4-$AC) */
#define ICON_TILE 0xB0

static uint8_t font(char c)
{
    if (c >= '0' && c <= '9') return (uint8_t)(1 + c - '0');
    if (c >= 'A' && c <= 'Z') return (uint8_t)(0x20 + c - 'A');
    return c == '.' ? 0x46 : 0;
}
/* [VIEWS] Rush and the utility items: a plate with two letters, as MM10's menu has them (user, 2026-12-22: their sprites, cut
 * to 16x16, looked odd). The letters are the menu's own font */
static int plate(int k, uint8_t px[16][16])
{
    static const struct { uint8_t k; char t[3]; } k_plate[] = {{17, "RC"}, {18, "RJ"}, {19, "RM"}, {20, "I1"}, {21, "I2"}, {22, "I3"}, {31, "WI"}, {32, "BA"}, {41, "SA"}, {42, "BT"}, {49, "MB"}};
    const char *t = NULL;
    for (unsigned i = 0; i < sizeof k_plate / sizeof k_plate[0]; ++i) if (k_plate[i].k == k) t = k_plate[i].t;
    if (k == MM6_BASS_TREBLE && mm6_bass_treble()) t = "TB";     /* [BASS] */
    if (!t) return 0;
    for (int y = 0; y < 15; ++y) for (int x = 0; x < 16; ++x) {
        const int edge = !x || x == 15 || !y || y == 14, corner = (!x || x == 15) && (!y || y == 14);
        px[y][x] = corner ? 0 : edge ? 2 : (x >= 9 && y <= 6) || (x <= 6 && y >= 8) ? 3 : 0;
    }
    for (int g = 0; g < 2; ++g) for (int y = 0; y < 7; ++y) for (int x = 0; x < 7; ++x)
        if ((mm6_controls_prg(0x11, 0x9000u + font(t[g]) * 16u + (unsigned)y) | mm6_controls_prg(0x11, 0x9008u + font(t[g]) * 16u + (unsigned)y)) >> (7 - x) & 1) px[1 + 6 * g + y][1 + 7 * g + x] = 1;
    return 1;
}
/* sprite tiles of weapon k's icon frame -> 16x16 of BG tiles ICON_TILE + 4 * cell .. */
static void icon_dots(int k, uint8_t px[16][16])
{
    const WpnInfo *w = &k_wpn[k - 1];
    memset(px, 0, 256);
    const int own = plate(k, px);
    for (int i = 0; i < w->nicon && !own; ++i) {
        const WpnIconSpr *sp = &k_wpn_icon[w->icon + i];
        for (int r = 0; r < 8; ++r)
            for (int c = 0; c < 8; ++c) {
                int sr = sp->attr & 0x80 ? 7 - r : r, sc = sp->attr & 0x40 ? 7 - c : c;
                const uint8_t *src = src_of(k);
                int v = (src[sp->off + sr] >> (7 - sc) & 1) | (src[sp->off + 8 + sr] >> (7 - sc) & 1) << 1;
                if (w->game == 1 && (sp->attr & 3) < 2 && v) v = v == 3 ? 1 : v + 1;   /* MM1 colour order (tile_bytes) */
                int y = sp->y + 8 + r, x = sp->x + 8 + c;
                if (v && x >= 0 && x < 16 && y >= 0 && y < 16) px[y][x] = (uint8_t)v;
            }
    }
}
static void poke_icon(int k, int cell)
{
    uint8_t px[16][16];
    icon_dots(k, px);
    for (int q = 0; q < 4; ++q)
        for (int r = 0; r < 8; ++r) {
            uint8_t lo = 0, hi = 0;
            for (int c = 0; c < 8; ++c) {
                int v = px[(q >> 1) * 8 + r][(q & 1) * 8 + c];
                lo |= (uint8_t)((v & 1) << (7 - c)); hi |= (uint8_t)((v >> 1 & 1) << (7 - c));
            }
            uint16_t a = (uint16_t)((ICON_TILE + 4 * cell + q) * 16 + r);
            cyc_mod_chr_poke(a, lo); cyc_mod_chr_poke((uint16_t)(a + 8), hi);
        }
}
static void put(int row, int col, const uint8_t *t, int n) { cyc_mod_ciram_upload((size_t)(row * 32 + col), t, (size_t)n); mm6_words_wipe(row * 32 + col, n); }
static void put_words(int row, int col, const Mm6Letter *t, int n) { mm6_words_write(row * 32 + col, t, n, 0, 1); }

/* [VIEWS] (user, 2026-12-22) The strip has an items side, turned two columns at a time, left of the weapons:
 *   the shop's things (mm6_items.c, two columns) | Rush, MM4's and MM2's items || the weapons.
 * SELECT, while the weapons show, changes their order: by game (every column there is, what is not won as a line of
 * dashes), A to Z, by kind (only what he has). A column with nothing in it still takes the cursor, on its first cell (NONE);
 * the shop's cells (SHOP) take A for themselves. Both kinds hold a full $1B in MM6's cells, so no tank fills them.
 * s_strip has the entries, s_colid each column's number in k_strip (255 none), s_main the first weapon column.
 *
 * The menu is one strip of 5-row columns, two of them on the screen (MM6's ten cells: column 0 = cells
 * 0-4, column 1 = cells 5-9). Strip order (k_col_order): the Mega Buster alone (no game's: user, 2026-12-21),
 * MM1, MM2, MM3, MM4, MM5, MM6, MM7, MM9, MM10, then Rush + the items (Rush Coil / Jet / Marine, MM4's Wire / Balloon |
 * MM1's Magnet Beam, MM2's Items 1-3, MM5's Super Arrow). MM6's two columns keep its weapons in MM6's own cells, the
 * buster's (cell 0) empty, so its BEAT letter plates still sit over cell 9. Entries: 1-76 a crossover weapon,
 * NAT(n) MM6's own menu position n, 0 none. A column with nothing owned is left out (MM6's two go together,
 * kept while either has a weapon or a plate is out; the buster's partner, empty, only when the buster would be
 * alone). Left on the left column / Right on the right one scrolls one column
 * (38:9477, before MM6 toggles the column); at the strip's ends the press does nothing.
 * While the menu is open, $0688-$0691 hold the shown cells' energies (MM6's view: its cursor, skip of
 * $80 cells and highlight work unchanged); MM6's own ten are kept in s_nat while the menu is open (s_swapped:
 * always, since no view is MM6's own any more), and put back at the close (38:958E), where the cell chosen (s_pick, taken at
 * 38:9477 on A / Start) is applied: a crossover weapon after the close (s_pending, 38:95F8), one of MM6's
 * by its own $0699. */
#define NAT(n) (100 + (n))
#define NONE 99                                 /* the cell an empty column lends the cursor */
#define SHOP(n) (120 + (n))
#define IS_NAT(e) ((e) >= NAT(0) && (e) < SHOP(0))
#define COL_SHOP 30                             /* s_colid: the shop's two */
#define COLS_MAX 40
enum { V_GAME, V_AZ, V_KIND, V_COUNT };
enum { DASH = 0xAD, TO_LEFT = 0xAE, TO_RIGHT = 0xAF };   /* BG tiles, free in the menu */
static uint8_t s_mode, s_main, s_strip[COLS_MAX][5], s_colid[COLS_MAX];
#define NCOLS 24
#define NCOLS20 20                              /* (savestates of 105 bytes and more) */
#define COL_BUSTER 18
#define NCOLS14 14                              /* (savestates of 88 bytes) */
#define NCOLS16 16                              /* (savestates of 92 and 99 bytes) */
#define COL_ITEMS 13
#define IS_TOOLS(c) ((c) / 2 == COL_ITEMS / 2)
#define COL_MM6 10
static const uint8_t k_strip[NCOLS][5] = {
    {43, 44, 45, 46, 47}, {48, 0, 0, 0, 0},                                 /* MM1 (its Magnet Beam is with the tools: user, 2027-01-02) */
    {1, 2, 3, 4, 5}, {6, 7, 8, 0, 0},                                       /* MM2 */
    {9, 10, 11, 12, 13}, {14, 15, 16, 0, 0},                                /* MM3 */
    {23, 24, 25, 26, 27}, {28, 29, 30, 0, 0},                               /* MM4 */
    {33, 34, 35, 36, 37}, {38, 39, 40, 42, 0},                              /* MM5 */
    {0, NAT(1), NAT(2), NAT(3), NAT(4)}, {NAT(5), NAT(6), NAT(7), NAT(8), NAT(9)},        /* MM6 (its own cells; the buster's empty) */
    {17, 18, 19, 31, 32}, {49, 20, 21, 22, 41},                             /* Rush + items (MM5's Beat is a weapon, as MM6's: the Magnet Beam has his cell) */
    {50, 51, 52, 53, 54}, {55, 56, 57, 0, 0},                                    /* MM9 */
    {58, 59, 60, 61, 62}, {63, 64, 65, 0, 0},                                        /* MM10 */
    {NAT(0), 0, 0, 0, 0}, {0, 0, 0, 0, 0},                                        /* the Mega Buster, its empty partner */
    {66, 67, 68, 0, 0}, {0, 0, 0, 0, 0},                                            /* MM10's DLC, its empty partner */
    {69, 70, 71, 72, 73}, {74, 75, 76, 0, 0},                                       /* [MM7] (last: savestates hold column numbers) */
};
static const char *const k_col_name[NCOLS / 2] = {"MM1", "MM2", "MM3", "MM4", "MM5", "MM6", "RUSH", "MM9", "MM10", "", "MM10 DLC", "MM7"};
/* the strip's order (column numbers stay as above, for savestates): the games in order, Rush + items last */
static const uint8_t k_col_order[NCOLS] = {COL_BUSTER, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 22, 23, 14, 15, 16, 17, 20, 21, 12, 13, COL_BUSTER + 1};
/* savestate: the strip (s_ncols = 0: menu shut), the left column shown, MM6's own energies, the pick */


static int ent_cross(int e) { return e >= 1 && e <= WPN_COUNT && src_of(e); }
static int cell_entry(int i)
{
    if (i < 0 || i > 9) return 0;
    if (!s_ncols) return NAT(i);
    int e = s_strip[s_view + i / 5][i % 5];
    return e >= NONE || ent_cross(e) ? e : 0;
}
static int entry_cell(int e) { for (int i = 0; i < 10; ++i) if (cell_entry(i) == e) return i; return -1; }
/* entry e's energy while it is not shown ($80 = not owned) */
static int ent_energy(int e)
{
    if (e == NONE) return 0x1B;
    if (e >= SHOP(0)) return mm6_items_has(e - SHOP(0)) ? 0x1B : 0x80;
    return IS_NAT(e) ? s_nat[e - NAT(0)] : ent_cross(e) ? en_get(e) : 0x80;
}
static int ent_owned(int e) { return e == NAT(0) || (e && ent_energy(e) != 0x80); }
static int mm6_view(void) { return s_colid[s_view] == COL_MM6 && s_colid[s_view + 1] == COL_MM6 + 1; }
static const char *ent_name(int e)
{
    if (e >= SHOP(0)) return mm6_tr(mm6_items_name(e - SHOP(0)));
    return mm6_tr(e == NAT(0) && mm6_zero_selected() ? MM6_ZERO_BUSTER : e == NAT(0) && mm6_bass_selected() ? MM6_BASS_BUSTER : IS_NAT(e) ? k_page1_name[e - NAT(0)] : e == MM6_BASS_TREBLE && mm6_bass_treble() ? "TREBLE B" : k_wpn[e - 1].name);
}

/* the tiles of strip column at's entry e, energy en: its name and the line under it (bar or the shop's text); 0: not his */
static int cell_tiles(int at, int e, int en, Mm6Letter name[8], Mm6Letter line[8])
{
    const int owned = e && e != NONE && en != 0x80;
    memset(name, 0, 8 * sizeof *name); memset(line, 0, 8 * sizeof *line);
    if (owned) {
        mm6_words_read(ent_name(e), name, 8, font);
        if (e >= SHOP(0)) { mm6_items_line(e - SHOP(0), line); return 1; }
        int n = e == NAT(0) ? 0x1B : en, b = 0;          /* 38:9A2A */
        if (n < 0x80) {
            for (int q = 0; q < n >> 2; ++q) line[b++] = 0x0F;
            line[b++] = 0x0Cu + (n & 3);
        }
        while (b < 7) line[b++] = 0x0B;
    } else if (e == NONE || (e && s_mode == V_GAME) || e >= SHOP(0) || (e && at < s_main)) {   /* not his yet */
        if (e == NONE || !(e == NAT(9) && mm6_view())) for (int q = 0; q < 8; ++q) name[q] = DASH;   /* (BEAT's letter plates are there) */
    }
    return owned;
}
/* one menu cell: position i (column i/5, row i%5) */
static void draw_cell(int i)
{
    int c = i / 5, r = i % 5, row = 10 + 2 * r;
    int e = cell_entry(i);
    uint8_t icon[4] = {0};
    Mm6Letter name[8], line[8];
    if (cell_tiles(s_view + c, e, R(0x0688 + i), name, line)) {
        if (IS_NAT(e)) memcpy(icon, k_page1_icon[e - NAT(0)], 4);
        else for (int q = 0; q < 4; ++q) icon[q] = (uint8_t)(ICON_TILE + 4 * i + q);
    }
    int ic = c ? 18 : 4, tc = c ? 21 : 7;
    put(row, ic, icon, 2); put(row + 1, ic, icon + 2, 2);
    put_words(row, tc, name, 8);
    put_words(row + 1, tc, line, 8);
}
/* what a weapon does, for the view by kind; of the items side's and a kind's columns, only the first is named */
enum { K_SHOT, K_SPREAD, K_HOMING, K_BOUNCE, K_RETURN, K_GROUND, K_BOMB, K_SHIELD, K_CLOSE, K_SCREEN, K_TOOL, KINDS };
static const char *const k_kind_name[KINDS] = {"SHOTS", "SPREAD", "HOMING", "BOUNCING", "RETURN", "GROUND", "BOMBS", "SHIELDS", "CLOSE", "SCREEN", "TOOLS"};
static int kind_of_entry(int e)
{
    static const uint8_t nat[10] = {K_SHOT, K_SHOT, K_GROUND, K_SPREAD, K_BOMB, K_SHIELD, K_RETURN, K_RETURN, K_SCREEN, K_HOMING};
    static const uint8_t k[WPN_COUNT + 1] = {0,
        K_SHOT, K_SPREAD, K_SHIELD, K_GROUND, K_RETURN, K_SCREEN, K_SHOT, K_BOMB,                    /* MM2: 1-8 */
        K_SHOT, K_HOMING, K_BOUNCE, K_SHOT, K_CLOSE, K_GROUND, K_SHOT, K_RETURN,                    /* MM3: 9-16 */
        K_TOOL, K_TOOL, K_TOOL, K_TOOL, K_TOOL, K_TOOL,                                            /* Rush, Items 1-3 */
        K_SCREEN, K_SCREEN, K_BOMB, K_SHOT, K_RETURN, K_SHOT, K_HOMING, K_SHIELD, K_TOOL, K_TOOL,   /* MM4: 23-30, Wire, Balloon */
        K_SCREEN, K_GROUND, K_SPREAD, K_SHOT, K_SHIELD, K_CLOSE, K_BOMB, K_BOUNCE, K_TOOL, K_HOMING, /* MM5: 33-40, Arrow, Beat */
        K_RETURN, K_BOMB, K_SHOT, K_BOMB, K_SHOT, K_SPREAD, K_TOOL,                                 /* MM1: 43-49 */
        K_SHOT, K_SPREAD, K_HOMING, K_BOMB, K_SCREEN, K_SHIELD, K_SHOT, K_GROUND,                   /* MM9: 50-57 */
        K_SPREAD, K_SHIELD, K_BOMB, K_BOMB, K_GROUND, K_BOUNCE, K_GROUND, K_SPREAD,                 /* MM10: 58-65 */
        K_SHIELD, K_SHOT, K_BOMB,                                                                   /* its DLC: 66-68 */
        K_BOMB, K_BOUNCE, K_SPREAD, K_CLOSE, K_SPREAD, K_SHIELD, K_GROUND, K_BOUNCE};               /* [MM7]: 69-76 */
    return IS_NAT(e) ? nat[e - NAT(0)] : k[e];
}
static uint8_t sign(char c) { return c == '-' ? DASH : c == '<' ? TO_LEFT : c == '>' ? TO_RIGHT : font(c); }
static void text(int row, int col, const char *s, int n)
{
    Mm6Letter t[32] = {0};
    mm6_words_read(mm6_tr(s), t, n, sign);
    put_words(row, col, t, n);
}
static int first_of(int at) { return s_strip[at][0]; }
static int last_of(int at) { int z = s_strip[at][0]; for (int r = 0; r < 5; ++r) if (s_strip[at][r]) z = s_strip[at][r]; return z; }
/* over a column: its game, letters (first and last entry) or kind; a game's second column, or a kind's, only when the one before
 * it (id0 -1: not shown) does not say it */
static void label(int id, int e, int z, int mode, int id0, int e0, Mm6Letter t[8])
{
    char nm[24] = "";
    if (id >= COL_SHOP && id < 255) snprintf(nm, sizeof nm, "%s", id == COL_SHOP ? "GEAR" : "ITEMS");
    else if (id < NCOLS) snprintf(nm, sizeof nm, "%s", id == COL_ITEMS ? "TOOLS" : id0 >= 0 && id % 2 ? "" : id / 2 == 6 && mm6_bass_treble() ? "TREBLE" : k_col_name[id / 2]);
    else if (e && mode == V_KIND) { if (id0 < 0 || kind_of_entry(e0) != kind_of_entry(e)) snprintf(nm, sizeof nm, "%s", k_kind_name[kind_of_entry(e)]); }
    memset(t, 0, 8 * sizeof *t);
    if (id >= NCOLS && (id < COL_SHOP || id == 255) && e && mode != V_KIND) {      /* the first letters of its first and last */
        mm6_words_read(ent_name(e), t, 1, font); t[1] = DASH; mm6_words_read(ent_name(z), t + 2, 1, font);
        return;
    }
    mm6_words_read(mm6_tr_in(mode == V_KIND ? "KIND" : "MENU", nm), t, 8, sign);
}
static uint8_t s_fill;                                   /* [W-TANK] the cursor chooses the weapon a W-tank fills (issue 132) */
NES_MOD_CONSTRUCTOR(keep_weapons_fill) { MM6_KEEP("weapons.fill", s_fill); }
/* row 28, the border under the boxes: what SELECT does (what to do, while a W-tank waits for its weapon), white on the border's own colour, a tile to each letter */
static uint8_t border(char c) { (void)c; return 0x10; }
static void draw_hint(void)
{
    enum { ROW = 28, COL = 9, N = 15, TILE = 0x80, BORDER = 0x10 };
#ifdef __SWITCH__
    const char *const options = mm6_lang() == MM6_LANG_ENGLISH ? "MINUS: OPTIONS" : "SELECT: OPTIONS";   /* (what is on the button) */
#else
    const char *const options = "SELECT: OPTIONS";
#endif
    const char *const k = s_fill ? "CHOOSE A WEAPON" : options, *const ja = mm6_tr(k);
    if (mm6_lang() == MM6_LANG_JAPANESE && ja[0] & 0x80) {
        Mm6Letter w[N];
        for (int i = 0; i < N; ++i) w[i] = BORDER;
        const int cells = mm6_lang_cells(ja, 0);
        mm6_words_read(ja, w + (cells < N ? (N - cells) / 2 : 0), N, border);
        mm6_words_write(ROW * 32 + COL, w, N, BORDER, 1);
        return;
    }
    static const uint8_t colon[8] = {0, 0x18, 0x18, 0, 0x18, 0x18, 0, 0};
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    uint8_t t[N];
    if (!chr || len < 0x1000) return;
    const int lead = (N - mm6_lang_cells(ja, 0)) / 2;           /* (the English ones fill it) */
    const char *next = ja;
    for (int i = 0, mark; i < N; ++i) {
        const int a = (TILE + i) * 16, c = i < lead ? ' ' : mm6_lang_next(&next, &mark), blank = !c || c == ' ';
        uint8_t own[8] = {0};
        if (c > 127) (void)mm6_lang_glyph(c, own);
        t[i] = blank ? BORDER : (uint8_t)(TILE + i);
        for (int y = 0; y < 8 && !blank; ++y) {
            const int g = c > 127 ? own[y] : c == ':' ? colon[y] : chr[font((char)c) * 16 + y] | chr[font((char)c) * 16 + 8 + y];
            cyc_mod_chr_poke((uint16_t)(a + y), 0xFF); cyc_mod_chr_poke((uint16_t)(a + 8 + y), (uint8_t)~g);
        }
    }
    put(ROW, COL, t, N);
}
/* over the lives: the screws he has (issue 14), as the shop counts them */
static void draw_screws(void)
{
    enum { ROW = 22, COL = 23, TILE = 0x90, AT = 0x3C0 + ROW / 4 * 8 + COL / 4 };
    static const uint8_t icon[4] = {TILE, TILE + 1, TILE + 2, TILE + 3};
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    char n[8];
    if (!mm6_shop_ready() || !ci || len < 0x400) return;
    const uint8_t at[2] = {(uint8_t)((ci[AT] & ~0xC0) | 0x40), (uint8_t)((ci[AT + 1] & ~0x30) | 0x10)};   /* (columns 22-25, inside the box, in palette 1) */
    mm6_shop_screw_icon(TILE);
    put(ROW, COL, icon, 2); put(ROW + 1, COL, icon + 2, 2);
    cyc_mod_ciram_upload(AT, at, 2);
    snprintf(n, sizeof n, "%03d", mm6_shop_screws());
    text(ROW + 1, COL + 3, n, 3);
}
/* [MM7] the items side's last row: the letter plates R U S H he has, and an empty one for each he has not (user, 2026-12-29: issue 49) */
static void rush_plates(void)
{
    enum { ROW = 20, COL = 4, TILE = 0x94 };
    static const uint8_t k[5][8] = {                     /* light, the letter cut out; the last the frame of none */
        {0x7E, 0xC3, 0xDB, 0xC7, 0xD3, 0xDB, 0xFF, 0x7E}, {0x7E, 0xDB, 0xDB, 0xDB, 0xDB, 0xC3, 0xFF, 0x7E},
        {0x7E, 0xC3, 0xDF, 0xC3, 0xFB, 0xC3, 0xFF, 0x7E}, {0x7E, 0xDB, 0xDB, 0xC3, 0xDB, 0xDB, 0xFF, 0x7E},
        {0x7E, 0x81, 0x81, 0x81, 0x81, 0x81, 0x81, 0x7E}};
    uint8_t t[8] = {0};
    if (!mm6_rm7_ready()) return;
    for (int n = 0; n < 4; ++n) {
        const uint8_t *g = k[s7_plates >> n & 1 ? n : 4];
        for (int y = 0; y < 8; ++y) { cyc_mod_chr_poke((uint16_t)((TILE + n) * 16 + y), g[y]); cyc_mod_chr_poke((uint16_t)((TILE + n) * 16 + 8 + y), 0); }
        t[2 * n] = (uint8_t)(TILE + n);
    }
    put(ROW, COL, t, 8);
}
/* row 9 (blank inside the weapon box): the game, the letters or the kind of each shown column; row 20: where Left / Right lead */
static void draw_labels(void)
{
    static const uint8_t glyph[3][8] = {{0, 0, 0, 0x3C, 0, 0, 0, 0}, {0x04, 0x0C, 0x1C, 0x3C, 0x1C, 0x0C, 0x04, 0}, {0x20, 0x30, 0x38, 0x3C, 0x38, 0x30, 0x20, 0}};
    for (int g = 0; g < 3; ++g) for (int y = 0; y < 8; ++y) { cyc_mod_chr_poke((uint16_t)((DASH + g) * 16 + y), glyph[g][y]); cyc_mod_chr_poke((uint16_t)((DASH + g) * 16 + 8 + y), 0); }
    for (int c = 0; c < 2; ++c) {
        Mm6Letter t[8];
        const int at = s_view + c, e = first_of(at);
        label(s_colid[at], e, last_of(at), s_mode, c ? s_colid[at - 1] : -1, c ? first_of(at - 1) : 0, t);
        put_words(9, c ? 21 : 7, t, 8);
    }
    const int side = s_view < s_main;
    text(20, 4, !s_main ? "" : side ? "" : "< ITEMS", 8 + mm6_lang_spanish());   /* (< OBJETOS) */
    text(20, 14, side ? "     WEAPONS >" : "", 14);
    if (side) rush_plates();
    size_t len = 0;                                             /* [ES] over the energy bar MM6 has written LIFE */
    const uint8_t *const ci = mm6_told("MENU: LIFE") ? cyc_ppu_ciram(&len) : NULL;
    if (ci && len >= 0x400 && ci[5 * 32 + 22] == font('L') && ci[5 * 32 + 23] == font('I') && ci[5 * 32 + 24] == font('F') && ci[5 * 32 + 25] == font('E')) text(5, 22, "MENU: LIFE", 4);
    draw_hint();
    draw_screws();
}
/* MM6's BEAT letter plates (objects type $50 in slots 1-4, drawn over cell 9 while Beat is not owned) are hidden while the
 * cells are not MM6's own: $03B7 bit 0 for MM6's next redraw, and their OAM entries, which are kept to put them back.
 * s_oam_y[0] = the slots hidden here, then the 16 entries. show 2: the menu closes, the objects back but not on the picture */
NES_MOD_CONSTRUCTOR(keep_weapons_plates) { MM6_KEEP("weapons.plates", s_oam_y); }   /* (from the open to the close: hidden ones are found again after a state is loaded) */
static int letter(const uint8_t *q) { return q[1] >= 0x23 && q[1] <= 0x2D && q[0] >= 0x8C && q[0] < 0xA0 && q[3] >= 0x90; }   /* $23-$2C one he has, $2D an empty plate */
static void plates(int show)
{
    uint8_t (*const kept)[4] = (uint8_t (*)[4])(s_oam_y + 1), on[16][4];
    int n = 0;
    for (int s = 1; s <= 4; ++s) {
        if (R(O_TYPE + s) != 0x50) continue;
        if (!show && !(R(O_FLAGS + s) & 1)) { W(O_FLAGS + s, R(O_FLAGS + s) | 1); s_oam_y[0] |= (uint8_t)(1 << s); }
        else if (show && (s_oam_y[0] >> s & 1)) { W(O_FLAGS + s, R(O_FLAGS + s) & ~1); s_oam_y[0] &= (uint8_t)~(1 << s); }
    }
    memset(on, 0, sizeof on);
    for (int i = 0; i < 64; ++i) {
        const uint16_t a = (uint16_t)(0x0200 + 4 * i);
        const uint8_t q[4] = {R(a), R(a + 1), R(a + 2), R(a + 3)};
        if (!letter(q)) continue;
        if (n < 16) memcpy(on[n++], q, 4);
        if (!show) W(a, 0xF8);
    }
    if (n) memcpy(kept, on, sizeof on);
    else if (show == 1) for (int i = 63, k = 0; i >= 0 && k < 16; --i) {   /* MM6 has drawn its sprites without them since: into free ones */
        const uint16_t a = (uint16_t)(0x0200 + 4 * i);
        while (k < 16 && !letter(kept[k])) ++k;
        if (k < 16 && R(a) >= 0xF0) { for (int d = 0; d < 4; ++d) W(a + d, kept[k][d]); ++k; }
    }
}
/* the shown cells' energies back to their owners */
static void store_view(void)
{
    for (int i = 0; i < 10; ++i) {
        int e = cell_entry(i);
        if (IS_NAT(e)) s_nat[e - NAT(0)] = R(0x0688 + i);
        else if (e && e < NONE) en_set(e, R(0x0688 + i));
    }
}
static void shop_icon(int e, int cell)                   /* in the colours its cell has now */
{
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    const int row = 10 + 2 * (cell % 5), col = cell / 5 ? 18 : 4;
    uint8_t pal[4] = {0x0F, 0x30, 0x10, 0x00};
    if (ci && len >= 0x400) { const int p = ci[0x3C0 + row / 4 * 8 + col / 4] >> (row % 4 / 2 * 4 + col % 4 / 2 * 2) & 3; for (int q = 0; q < 4; ++q) pal[q] = R(0x0360 + 4 * p + q); }
    pal[0] = R(0x0360);
    mm6_items_icon(e - SHOP(0), (uint8_t)(ICON_TILE + 4 * cell), pal);
}
static void show_view(int v, int store)
{
    if (store) store_view();
    s_view = (uint8_t)v;
    for (int i = 0; i < 10; ++i) {
        int e = cell_entry(i), en = e ? ent_energy(e) : 0x80;
        W(0x0688 + i, en);
        if (e && e < NONE && en != 0x80) poke_icon(e, i);
        if (e >= SHOP(0) && en != 0x80) shop_icon(e, i);
    }
    s_swapped = 1;
    plates(mm6_view());
    for (int i = 0; i < 10; ++i) draw_cell(i);
    draw_labels();
}
static void set_view(int v) { show_view(v, 1); }
/* columns of the list e[n], five to a column, from strip column s_ncols on */
static void add_list(const uint8_t *e, int n)
{
    for (int i = 0; i < n; ++i) {
        if (i % 5 == 0) { if (s_ncols >= COLS_MAX) return; memset(s_strip[s_ncols], 0, 5); s_colid[s_ncols++] = 255; }
        s_strip[s_ncols - 1][i % 5] = e[i];
    }
}
static void add_col(int c)                               /* k_strip's */
{
    int any = 0, own = 0;
    uint8_t *q = s_strip[s_ncols];
    for (int r = 0; r < 5; ++r) { const int e = k_strip[c][r]; q[r] = (uint8_t)(IS_NAT(e) || ent_cross(e) ? e : 0); any |= q[r]; own |= ent_owned(q[r]); }
    if (!any) return;                                        /* (that game's files are not there) */
    if (!own) q[0] = NONE;
    s_colid[s_ncols++] = (uint8_t)c;
}
/* the strip in the view s_mode; MM6's own energies are in s_nat */
static void lay_out(void)
{
    s_ncols = 0;
    if (mm6_items_ready()) for (int c = 0; c < 2; ++c) {
        int own = 0;
        for (int r = 0; r < 5; ++r) { s_strip[c][r] = (uint8_t)SHOP(5 * c + r); own |= ent_owned(SHOP(5 * c + r)); }
        if (!own) s_strip[c][0] = NONE;
        s_colid[s_ncols++] = (uint8_t)(COL_SHOP + c);
    }
    add_col(COL_ITEMS - 1); add_col(COL_ITEMS);
    if (s_ncols & 1) { memset(s_strip[s_ncols], 0, 5); s_strip[s_ncols][0] = NONE; s_colid[s_ncols++] = 255; }
    s_main = s_ncols;
    if (s_mode == V_GAME) { for (int o = 0; o < NCOLS - 1; ++o) if (!IS_TOOLS(k_col_order[o])) add_col(k_col_order[o]); }
    else {
        uint8_t e[WPN_COUNT + 10];
        int n = 0;
        for (int i = 0; i < 10; ++i) if (ent_owned(NAT(i))) e[n++] = (uint8_t)NAT(i);
        for (int c = 0; c < NCOLS; ++c) if (!IS_TOOLS(c)) for (int r = 0; r < 5; ++r) if (k_strip[c][r] && k_strip[c][r] < NONE && ent_owned(k_strip[c][r])) e[n++] = k_strip[c][r];
        for (int i = 1; i < n; ++i)                          /* by name */
            for (int j = i; j && strcmp(ent_name(e[j - 1]), ent_name(e[j])) > 0; --j) { const uint8_t t = e[j]; e[j] = e[j - 1]; e[j - 1] = t; }
        if (s_mode == V_AZ) add_list(e, n);
        else for (int k = 0; k < KINDS; ++k) {
            uint8_t q[WPN_COUNT + 10];
            int m = 0;
            if (k == K_SHOT) q[m++] = NAT(0);                /* (the buster first) */
            for (int i = 0; i < n; ++i) if (e[i] != NAT(0) && kind_of_entry(e[i]) == k) q[m++] = e[i];
            add_list(q, m);
        }
    }
    if (s_ncols - s_main < 2) { memset(s_strip[s_ncols], 0, 5); s_colid[s_ncols++] = 255; }   /* (two are shown) */
}
static void build_strip(void)
{
    for (int i = 0; i < 10; ++i) s_nat[i] = R(0x0688 + i);
    s_view = 0; s_swapped = 0; s_pick = 0;
    memset(s_oam_y, 0, sizeof s_oam_y);
    lay_out();
}
static int col_owned(int c) { for (int r = 0; r < 5; ++r) if (ent_owned(s_strip[c][r])) return 1; return 0; }
/* the left column to show for entry e, and its cell there in *pos (-1: it is not in the strip, the weapons' first column) */
static int view_of(int e, int *pos)
{
    int at = -1, row = 0;
    for (int c = 0; c < s_ncols && at < 0; ++c) for (int r = 0; r < 5; ++r) if (s_strip[c][r] == e) { at = c; row = r; }
    *pos = -1;
    if (at < 0) return s_main;
    int v = at < s_main ? at & ~1 : at > s_main && s_colid[at] < NCOLS && s_colid[at - 1] / 2 == s_colid[at] / 2 ? at - 1 : at;
    if (v > s_ncols - 2) v = s_ncols - 2;
    *pos = (at - v) * 5 + row;
    return v;
}
/* old savestates (page menu): a page > 0 shown at the save (s_page, MM6's $0689-$0691 in s_saved; no
 * strip, so the move hook stays out); at the close the page's energies go back, MM6's own return and the
 * cell under the cursor is the pick */
static int legacy_k_at(int page, int i)
{
    int k = i < 1 || i > 9 ? 0 : page == 1 && i <= 8 ? i : page == 2 && i <= 8 ? 8 + i :
            page == 3 && i <= 3 ? 16 + i : page == 3 && i <= 5 ? 27 + i : page == 4 && i <= 3 ? 19 + i :
            page == 5 && i <= 8 ? 22 + i : page == 6 && i <= 8 ? 32 + i : page == 3 && (i == 6 || i == 7) ? 35 + i :
            page == 7 && i <= 7 ? 42 + i : 0;
    return k && src_of(k) ? k : 0;
}
static int legacy_flush(void)
{
    if (!s_page) return 0;
    int k = legacy_k_at(s_page, R(0x0699));
    for (int i = 1; i <= 9; ++i) { int q = legacy_k_at(s_page, i); if (q) en_set(q, R(0x0688 + i)); }
    for (int i = 0; i < 9; ++i) W(0x0689 + i, s_saved[i]);
    s_page = 0;
    build_strip();                                              /* (MM6's own in place: the close's restore) */
    return k ? k : -1;
}
static uint8_t s_still;                                  /* it is on the items side, and the cursor has not moved */
static uint8_t s_pane;                                   /* the SELECT press is L (1) or R (2) */
static uint8_t s_was;                                    /* the entry in use when the menu opened */
/* co-op: the shared view's menu is the opener's, whose weapons are the live ones; the split views' second pane (mm6_menu.c) knows MM6's own only */
static int menu_ok(void) { return s_on && !mm6_coop_independent(); }
int mm6_weapons_menu_view(int set) { if (set >= 0) s_mode = (uint8_t)(set < V_COUNT ? set : 0); return s_mode; }
/* [WIDE] */
int mm6_weapons_menu_strip(Mm6MenuStrip *m)
{
    static const uint8_t grey[4] = {0x0F, 0x20, 0x10, 0x00};
    if (!s_ncols || s_page || s_scene) return 0;
    const int side = s_view < s_main;
    memset(m, 0, sizeof *m);
    m->from = side ? 0 : s_main; m->to = side ? s_main : s_ncols; m->view = s_view; m->mode = s_mode; m->main = s_main;
    for (int c = m->from; c < m->to && c < MM6_MENU_COLS; ++c) {
        m->id[c] = s_colid[c]; m->first[c] = (uint8_t)first_of(c); m->last[c] = (uint8_t)last_of(c);
        for (int r = 0; r < 5; ++r) {                           /* (the shown cells' energies are in MM6's ten) */
            const int e = s_strip[c][r], en = c == s_view || c == s_view + 1 ? R(0x0688 + (c - s_view) * 5 + r) : e ? ent_energy(e) : 0x80;
            if (e && e != NONE && e < SHOP(0) && en != 0x80) m->entry[c][r] = (uint8_t)e;
        }
        if (c == s_view || c == s_view + 1) continue;           /* (the game's own picture has them) */
        for (int r = 0; r < 5; ++r) {
            const int e = s_strip[c][r];
            Mm6MenuCell *q = &m->cell[c][r];
            if (!e || !cell_tiles(c, e, ent_energy(e), q->name, q->line)) continue;
            if (e >= SHOP(0)) mm6_items_dots(e - SHOP(0), grey, q->icon);
            else if (IS_NAT(e)) {                                /* MM6's own icons: BG tiles */
                size_t len = 0;
                const uint8_t *chr = cyc_chr_ram(&len);
                for (int d = 0; d < 256 && chr && len >= 0x1000; ++d) {
                    const uint8_t *t = chr + k_page1_icon[e - NAT(0)][(d >> 7) * 2 + (d >> 3 & 1)] * 16 + (d >> 4 & 7);
                    q->icon[d] = (uint8_t)((t[0] >> (7 - (d & 7)) & 1) | (t[8] >> (7 - (d & 7)) & 1) << 1);
                }
            } else {
                uint8_t px[16][16];
                icon_dots(e, px); memcpy(q->icon, px, 256);
            }
        }
    }
    return 1;
}
void mm6_weapons_menu_label(const Mm6MenuStrip *m, int c, int prev, Mm6Letter t[8])
{
    label(m->id[c], m->first[c], m->last[c], m->mode, prev ? m->id[c - 1] : -1, prev ? m->first[c - 1] : 0, t);
}
int mm6_weapons_menu_open(void) { return s_ncols != 0; }
/* Rush's adaptor put on (38:965F): the menu slides out to the left, the "MEGA MAN VI" screen (the other nametable) in after
 * it, and Rush joins him there; START ends it (958E). That screen has MM6's whole tile set (11:9000, gfxset $88), of which
 * the remix's letters, icons and texts have taken some for the menu: at the start of the slide it gets the ones it shows
 * back, and the menu loses the cells drawn with those; at the end (96BE) it gets all of them, for the words to come. */
int mm6_weapons_menu_scene(void) { return s_scene; }
/* how far the menu has slid out of the picture's line y, px; 256 = all of it */
int mm6_weapons_menu_slid(int y)
{
    if (!s_scene) return 0;
    const int x = cyc_render_line_scroll_x(y) & 511;
    return x > 256 ? 256 : x;
}
static void scene_tiles(int all)
{
    enum { NT = 0x3C0, CLEAR = 0x00, BORDER = 0x10 };
    size_t len = 0, clen = 0;
    const uint8_t *chr = cyc_chr_ram(&len), *ci = cyc_ppu_ciram(&clen);
    uint8_t shown[256] = {0};
    if (!chr || len < 0x1000 || !ci || clen < 0x800) return;
    for (int i = 0; i < NT; ++i) shown[ci[0x400 + i]] = 1;
    for (int t = 0; t < 256; ++t) {
        uint8_t own[16];
        for (int b = 0; b < 16; ++b) own[b] = (uint8_t)mm6_controls_prg(0x11, 0x9000u + 16u * (unsigned)t + (unsigned)b);
        if ((!all && !shown[t]) || !memcmp(chr + t * 16, own, 16)) continue;
        for (int i = 0; i < NT && !all; ++i) {
            if (ci[i] != t) continue;
            const uint8_t none = i >= 27 * 32 ? BORDER : CLEAR;   /* (the lines under the boxes) */
            cyc_mod_ciram_upload((size_t)i, &none, 1);
        }
        for (int b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(t * 16 + b), own[b]);
    }
}
static int on_menu_scene(uint16_t addr)
{
    if (cyc_mod_isolated()) return 0;
    if (addr == 0x965F) s_scene = 1;
    scene_tiles(addr != 0x965F);
    return 0;
}
static int on_menu_open(uint16_t addr)
{
    (void)addr;
    mm6_wname_menu();
    if (!cyc_mod_isolated()) { s_scene = 0; mm6_adapt_menu_open(); }
    if (!menu_ok()) return 0;
    W(W_FROZEN, 0); W(W_COUNTER, 0);
    for (int s = 8; s <= 0x15; ++s) if (is_rush_plat(s)) wpn_plat_kill(s);   /* (924D removed him already) */
    s_page = 0; s_fill = 0;
    build_strip();
    const int k = sel(), now = k ? k : NAT(R(0x0699) <= 9 ? R(0x0699) : 0);
    int pos;
    int v = view_of(now, &pos);
    s_still = v < s_main;
    if (s_still) { v = s_main; pos = 0; }                       /* (START opens the weapons, user 2026-12-22: START again keeps the item in use) */
    show_view(v, 0);                                            /* (MM6's own are in s_nat: nothing to store) */
    if (now != NAT(0) && pos >= 0) { W(0x06A4, 1); W(0x06A2, pos / 5); W(0x06A3, pos % 5); W(0x0699, pos); }
    s_was = (uint8_t)now;
    return 0;
}
/* 3F:EAB3: MM6's tough enemies read damage from tables by weapon id
 * (EB42/EB52/EB62) where id E is 0 = immune. An MM2 shot is passed as the
 * buster (id 1), which those tables 1-2 treat as "damage = nibble" (table 0
 * stays immune to it, as to the buster). */
static int on_tough_hit(uint16_t addr)
{
    (void)addr;
    unsigned x = R(0x8F), v = R(0x056C + x);
    if (s_on && (v & 0xF0) == 0xE0) W(0x056C + x, 0x10 | (v & 0x0F));
    return 0;
}
/* 38:924D (Start -> pause menu): MM2 doesn't open the menu while a weapon
 * object is out (weapon_menu_wait_clear $C575): during Time Stopper, or with
 * an item platform out */
static int on_menu_block(uint16_t addr)
{
    (void)addr;
    if (!s_on) return 0;
    if (R(W_FROZEN) || item_out()) return 1;
    if (s_built4 && sel() == 24 && wpn_count(24, -1)) return 1;   /* MM4: no pause while Rain Flush runs */
    if (mm1_busy()) return 1;                                   /* MM1: no menu while a weapon shot is out ($60) */
    if (R(0x42) & 0x10)                                         /* MM3: Start removes Rush at once */
        for (int s = 8; s <= 0x15; ++s) if (is_rush_plat(s)) wpn_plat_kill(s);
    return 0;
}

/* MM1 (MM1_WEAPONS.md 1.2): the menu stays shut while the selected MM1 weapon
 * has a shot out ($60 != 0: a cutter, Fire Storm, a held Super Arm block, a
 * Magnet Beam...) */
static int mm1_busy(void)
{
    int k = sel();
    return s_built1 && k >= MM6_WEAPONS_MM1_FIRST && k <= 49 && wpn_count(k, -1) > 0;
}

/* ---- sprite draw (3F:E1DD, and E1E1 which the stage loop D1E4 calls directly):
 * Mega Man hidden while he rides Rush Marine (running twice is harmless) ---- */
static int on_draw(uint16_t addr)
{
    if (!s_on || cyc_mod_isolated() || mm6_sellook_up()) return 0;   /* (a select page of another game: its picture is in the weapon's tiles, MM2's Wily mark became Super Arm's blocks: issue 113) */
    mm6_rush_draw();
    W(W_OAM0, addr == 0xE1E1 ? R(0x8C) : 0);                    /* where the pass starts (mm6_crossover4.c's split) */
    if (addr == 0xE1E1) {                                       /* $8C = the OAM index here (E1DD clears it after its hook) */
        const WpnDef *d = def_of(sel());
        if (d && d->tileset && sel() < MM6_WEAPONS_MM7_FIRST && R(0x07F8) == R(0x07F9) && !mm6_wname_up()) poke_tiles(sel());   /* MM5 tile sets: as the objects left them ([MM7]: a set a frame, so not under the picture still on screen: on_frame) */
        if (d && d->draw) d->draw();
        if (d && d->draw && mm6_weapons_foe_shots(sel()) > 0) { foe_enter(); d->draw(); foe_leave(); }   /* [B1b] the foe's */
        mm6_wpn4_rain_show_draw();
    }
    return 0;
}
/* 3F:E27A: MM6's objects are in the OAM up to $8C, what is after it is hidden next */
static int on_late(uint16_t addr)
{
    (void)addr;
    if (!s_on || cyc_mod_isolated()) return 0;
    const WpnDef *d = def_of(sel());
    if (!d || !d->late) return 0;
    d->late();
    if (mm6_weapons_foe_shots(sel()) > 0) { foe_enter(); d->late(); foe_leave(); }
    return 0;
}
/* another order (the OPTIONS screen): the weapons laid out again, the cursor's weapon kept in sight; its cell, -1 when the cursor was elsewhere */
static int sort_view(int cell)
{
    const int e = cell >= 0 ? cell_entry(cell) : NAT(0);
    int pos;
    store_view();
    lay_out();
    show_view(view_of(e, &pos), 0);
    return pos < 0 ? 0 : pos;
}
/* [VIEWS] L1 / L2: the items side (user, 2026-12-22), again: its other two columns; R1: back to the weapons, the one in use
 * in sight. mm6_host.c turns the press into SELECT, which all of the menu's loops look at, and says so in s_pane.
 * Returns the cell for the cursor, -1 when there is nowhere to go */
static int turn_pane(void)
{
    const int which = s_pane;
    int pos = -1;
    s_pane = 0;
    if (which == 1 ? s_view < 2 || !s_main : s_view >= s_main) return -1;
    store_view();
    if (which == 1) show_view(s_view >= s_main ? s_main - 2 : s_view - 2, 0);
    else {
        const int v = view_of(s_was, &pos);
        if (v < s_main) pos = -1;
        show_view(v < s_main ? s_main : v, 0);
    }
    W(0xDC, 0x32);
    for (int i = 0; i < 10 && pos < 0; ++i) if (R(0x0688 + i) != 0x80) pos = i;
    return pos < 0 ? 0 : pos;
}
void mm6_weapons_menu_pane(int which) { s_pane = (uint8_t)which; }
/* 38:9397, the forms' loop has the new presses ($42; the tanks': mm6_tanks.c) */
void mm6_weapons_menu_select(void)
{
    if (!menu_ok() || !s_ncols || s_page || !(R(0x42) & 0x20)) return;
    W(0x42, 0);
    if (s_pane == 3) { s_pane = 0; if (s_view >= s_main) (void)sort_view(-1); }
    else if (s_pane) (void)turn_pane();
    else mm6_options_show_game();
}
static void go(uint16_t addr);
/* [W-TANK] A on the W-tank (mm6_tanks.c): the cursor goes up to the weapons and A there fills that one, as in the games that have
 * W-tanks (issue 132). Before, it filled the cell the cursor had passed last on its way down to the tanks: the column's bottom one,
 * full or empty as it was. B, START, or leaving the weapons: nothing is used. It starts on the weapon in use, or on the first
 * that needs energy. */
static int needs(int e, int en) { return e && e != NAT(0) && (IS_NAT(e) || e < NONE) && en < 0x1B; }   /* ($80: not owned) */
int mm6_weapons_fill_cell(int i) { const int e = cell_entry(i); return e && e != NAT(0) && (IS_NAT(e) || e < NONE); }
void mm6_weapons_fill_end(void) { if (s_fill) { s_fill = 0; draw_hint(); } }
int mm6_weapons_fill_begin(void)                         /* 0: no weapon needs it; else the hook that asked returns 1 */
{
    if (!menu_ok() || !s_ncols) return 0;
    store_view();
    int e = needs(s_was, ent_energy(s_was)) ? s_was : 0, pos;
    for (int n = 0; n < s_ncols && !e; ++n) {                /* the weapons first, then the items side */
        const int c = (s_main + n) % s_ncols;
        for (int r = 0; r < 5 && !e; ++r) if (needs(s_strip[c][r], ent_energy(s_strip[c][r]))) e = s_strip[c][r];
    }
    if (!e) return 0;
    const int v = view_of(e, &pos);
    if (pos < 0) return 0;
    s_fill = 1;
    if (v != s_view) show_view(v, 0); else draw_hint();
    W(0x06A2, pos / 5); W(0x06A3, pos % 5);
    W(0xDC, 0x32); W(0x42, 0);
    go(0x9439);                                              /* MM6's way up from the tanks */
    return 1;
}
static void fill_back(void) { mm6_weapons_fill_end(); W(0x42, 0); go(0x94CF); }   /* down to the tanks, the cell's light out */
/* 38:9468, the weapon row's wait loop, every frame: MM6 does not look at B there */
static int on_menu_grid(uint16_t addr)
{
    (void)addr;
    if (!s_fill || cyc_mod_isolated() || !(R(0x42) & 0x40)) return 0;
    W(0xDC, 0x32);
    fill_back();
    return 1;
}
static int on_menu_forms(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    mm6_weapons_fill_end();
    mm6_weapons_menu_select();
    const int to = mm6_adapt_menu_top();                       /* [S.ADAPT] a fourth figure in this row */
    if (to) go((uint16_t)to);
    return to != 0;
}
/* go on at addr when the hook returns 1 (its RTS) */
static void go(uint16_t addr)
{
    CycModRegs r; cyc_mod_regs(&r);
    const uint8_t s = (uint8_t)(r.s - 2);
    W(0x0100 + (uint8_t)(s + 1), (uint8_t)(addr - 1)); W(0x0100 + (uint8_t)(s + 2), (uint8_t)((addr - 1) >> 8));
    r.s = s;
    cyc_mod_set_regs(&r);
}
/* 38:9477, the weapon row after a new press (and after MM6 skips a $80 cell: then $42 has no Left /
 * Right bit). A / Start: the cell chosen. Left / Right at the screen's edge: the strip scrolls one
 * column and $06A2 is pre-toggled, so MM6's own toggle keeps the cursor in the same screen column and
 * re-runs its skip and highlight (38:9441). */
static int on_menu_move(uint16_t addr)
{
    (void)addr;
    if (!menu_ok() || !s_ncols) return 0;
    int b = R(0x42);
    const int here = R(0x0699), e = cell_entry(here), still = s_still;
    s_still = 0;
    if (s_fill && b & 0x90) {
        if (b & 0x80 && !needs(e, R(0x0688 + here))) { W(0xDC, 0x38); W(0x42, 0); return 0; }
        if (b & 0x80) mm6_tanks_fill(here); else W(0xDC, 0x32);
        fill_back();
        return 1;
    }
    if (still && b & 0x10) { s_pick = s_was; return 0; }
    if (b & 0x20) {
        W(0x42, 0);
        if (!s_pane) { mm6_options_show_game(); return 0; }      /* (user, 2026-12-22) */
        const int again = s_pane == 3, to = !again ? turn_pane() : s_view >= s_main ? sort_view(e == NONE ? -1 : here) : -1;
        s_pane = 0;
        if (to < 0) return 0;
        W(0x06A2, to / 5); W(0x06A3, to % 5);
        go(0x9441);                                            /* MM6 lights the cell */
        return 1;
    }
    if (b & 0x80 && (e == NONE || e >= SHOP(0))) {              /* the shop's: used here, the menu stays */
        W(0x42, 0);
        const int ok = e != NONE && mm6_items_use(e - SHOP(0));
        W(0xDC, ok ? 0x33 : 0x38);
        if (ok && ent_owned(e)) shop_icon(e, here);
        if (ok) { if (!ent_owned(e)) W(0x0688 + here, 0x80); draw_cell(here); mm6_tanks_menu_box(); }
        if (ok && !ent_owned(e)) {                              /* the last one: on to the next cell there is */
            const int c = s_view + here / 5;
            if (!col_owned(c)) { s_strip[c][0] = NONE; W(0x0688 + here / 5 * 5, 0x1B); draw_cell(here / 5 * 5); }
            for (int r = 0; r < 5; ++r) if (R(0x0688 + here / 5 * 5 + r) != 0x80) { W(0x06A3, r); break; }
            go(0x9441);
            return 1;
        }
        return 0;
    }
    if (b & 0x90 && e == NAT(0)) mm6_adapt_wear(0);            /* [S.ADAPT] the buster chosen here: as he is, like MM6's two */
    if (b & 0x90) { s_pick = e == NONE || e >= SHOP(0) ? s_was : (uint8_t)e; return 0; }
    if (!(b & 3)) return 0;
    int col = R(0x06A2) & 1, dir = b & 1 ? 1 : -1, t = s_view + col + dir, v = s_view;
    store_view();
    if (t < 0 || t >= s_ncols || !s_strip[t][0]) {              /* the strip's end ([0] of a real column can be empty: MM6's first) */
        int any = 0;
        if (t >= 0 && t < s_ncols) for (int r = 0; r < 5; ++r) any |= s_strip[t][r];
        if (!any) { W(0x42, 0); return 0; }
    }
    if (t == s_view + (col ^ 1)) return 0;                     /* the other shown column: MM6's toggle */
    if (t < s_main) v = t & ~1;                                /* the items side: two at a time */
    else if (s_view < s_main) v = s_main;
    else v = dir > 0 ? t - 1 : t;
    if (v > s_ncols - 2) v = s_ncols - 2;
    if (v < 0) v = 0;
    set_view(v);
    W(0x06A2, (t - v) ^ 1);                                    /* MM6 toggles it to the target's screen column */
    return 0;
}
static int on_menu_close(uint16_t addr)
{
    (void)addr;
    if (!menu_ok() && !s_ncols) return 0;                     /* (a view chosen while it was open: closed as it was opened) */
    s_fill = 0;
    W(W_COUNTER, 0);
    int lk = legacy_flush();
    if (!s_ncols) return 0;
    int pick = lk > 0 ? lk : lk < 0 ? 0 : s_pick;
    store_view();
    for (int i = 0; i < 10; ++i) W(0x0688 + i, s_nat[i]);   /* MM6's own back in place */
    plates(mm6_view() ? 1 : 2);
    s_ncols = 0; s_swapped = 0; s_pick = 0;
    if (IS_NAT(pick)) W(0x0699, pick - NAT(0));               /* one of MM6's: its close loads it (95E2) */
    else if (pick && pick < NONE) { s_pending = (uint8_t)pick; W(0x0699, 0); }
    return 0;
}
static int on_menu_closed(uint16_t addr)
{
    (void)addr;
    if (!cyc_mod_isolated()) s_scene = 0;                      /* (faded out by now) */
    int k = s_pending;
    if (!s_on || !k) return 0;
    s_pending = 0;
    if (R(0x0699) != val_of(k)) for (int i = 0; i < 7; ++i) W(W_MISC + i, 0);
    W(W_TIMER, 0); W(W_CHARGE, 0);                             /* a weapon chosen: its scratch starts clean */
    sel5(k);
    W(0x0699, val_of(k)); W(0xAE, PAL_SET);
    apply_palette(k);
    poke_tiles(k);
    return 0;
}

/* ---- scenes (39:9AC4 reloads gfx by $0699; 9AE5 is its RTS) ---------------- */
static int on_scene(uint16_t addr)
{
    if (!s_on) return 0;
    if (addr == 0x9AC4) {
        if (sel()) { s_stash = (uint8_t)R(0x0699); W(0x0699, 0); }
    } else if (s_stash) {
        W(0x0699, s_stash); s_stash = 0;
    }
    return 0;
}

/* ---- damage ---------------------------------------------------------------- */
/* MM2 damage tables (headerless PRG offsets): enemies by MM2 type, bosses by boss id */
static const uint32_t k_enemy_tbl[9] = {0x3E998, 0x3EA14, 0x3EA8C, 0x3EB04, 0x3EB7C, 0x3EBF4, 0, 0x3ECE4, 0x3EC6C};
static const uint32_t k_boss_tbl[9] = {0x2E942, 0x2E950, 0x2E95E, 0x2E96C, 0x2E97A, 0x2E988, 0, 0x2E9A4, 0x2E996};
int mm6_weapons_mm2_heals(int boss, uint8_t shot)
{
    const int k = mm6_weapons_selected();
    return s_mm2 && k >= 1 && k <= 8 && k != 6 && (shot >> 4) == 0xE && boss >= 0 && boss <= 13 && s_mm2[k_boss_tbl[k] + boss] == 0xFF;
}
int mm6_weapons_mm2_damage(int mm2_type, int boss, uint8_t shot)
{
    int k = mm6_weapons_selected();
    if (!k || k > 8 || !s_mm2 || (shot >> 4) != 0xE) return -1;
    if (k == 6) return 0;                                       /* Time Stopper: no shots */
    if (boss >= 0) {
        if (boss > 13) return 0;
        if (k == 1) {                                          /* Atomic: full entry first (0 / $FF) */
            int full = s_mm2[k_boss_tbl[1] + boss];
            if (!full || full == 0xFF) return 0;
            int lvl = shot & 0x0F;
            return lvl >= 3 ? full : lvl == 2 ? 3 * s_mm2[k_boss_tbl[0] + boss] : s_mm2[k_boss_tbl[0] + boss];
        }
        int v = s_mm2[k_boss_tbl[k] + boss];
        return v == 0xFF ? 0 : v;
    }
    if (mm2_type < 0 || mm2_type > 0x77) return 0;
    if (k == 1) {
        int lvl = shot & 0x0F;
        return lvl >= 3 ? s_mm2[k_enemy_tbl[1] + mm2_type] : (lvl == 2 ? 3 : 1) * s_mm2[k_enemy_tbl[0] + mm2_type];
    }
    return s_mm2[k_enemy_tbl[k] + mm2_type];
}

/* MM3 damage tables (bank $0A, headerless PRG): $A100 buster, $A200 Needle,
 * $A300 Magnet, $A400 Gemini, $A500 Hard, $A600 Top, $A700 Snake, $A800 Spark,
 * $A900 Shadow, indexed by the enemy's routine (bank $00 $A100 + global id) */
int wpn3_damage(int k, int mm3_type)
{
    if (!s_mm3 || k < 9 || k > 19 || mm3_type < 0 || mm3_type > 0xFF) return -1;
    unsigned tbl = k <= 16 ? 0x14200u + 0x100u * (unsigned)(k - 9) : 0x14100u;
    return s_mm3[tbl + s_mm3[0x0100u + (unsigned)mm3_type]];
}
int mm6_weapons_mm3_damage(int mm3_type, uint8_t shot)
{
    int k = mm6_weapons_selected();
    if (k < 9 || k > 19 || (shot >> 4) != 0xE) return -1;
    return wpn3_damage(k, mm3_type);
}
/* MM3 bosses' damage row (P GE NE HA MA TO SN SP SH) index of the selected weapon */
int mm6_weapons_mm3_index(void)
{
    static const int8_t k_idx[11] = {2, 4, 1, 3, 5, 6, 7, 8, 0, 0, 0};
    int k = mm6_weapons_selected();
    return k >= 9 && k <= 19 ? k_idx[k - 9] : -1;
}

/* MM4 damage tables (bank $20 | weapon id, $B700 + entity type) */
static const uint8_t k_mm4_id[10] = {0xC, 0x4, 0x9, 0xB, 0x8, 0xA, 0x7, 0xD, 0x5, 0x6};   /* weapons 23-32 */
int mm6_weapons_mm4_index(void)
{
    int k = mm6_weapons_selected();
    return k >= 23 && k <= 32 ? k_mm4_id[k - 23] : -1;
}
int mm6_weapons_mm4_damage(int mm4_type, uint8_t shot)
{
    int id = mm6_weapons_mm4_index();
    if (id < 0 || (shot >> 4) != 0xE || !s_mm4) return -1;
    int v = wpn4_tbl(id == 0xC ? 0 : id, mm4_type);             /* Flash Stopper fires buster pellets */
    if (v < 0) return 0;
    if (id == 0xB && (shot & 0x0F) >= 3 && v < 0x80) v = 3 * v > 0x7F ? 0x7F : 3 * v;   /* full Pharaoh Shot */
    return v;
}

/* MM5 damage tables (bank w, $A800 + type; Beat: bank $0C), headerless PRG */
static const int8_t k_mm5_id[10] = {7, 1, 6, 2, 9, 8, 4, 3, 5, 0xC};   /* weapons 33-42 */
int mm6_weapons_mm5_index(void)
{
    int k = mm6_weapons_selected();
    return is5(k) ? k_mm5_id[k - 33] : -1;
}
int wpn5_tbl(int id, int t)
{
    if (!s_mm5 || id < 0 || id > 0xC || t < 0 || t > 0xFF) return -1;
    return s_mm5[(unsigned)id * 0x2000u + 0x0800u + (unsigned)t];
}
const uint8_t *wpn5_rom(void) { return s_built5 ? s_mm5 : NULL; }
int mm6_weapons_mm5_damage(int mm5_type, uint8_t shot)
{
    int id = mm6_weapons_mm5_index();
    if (id < 0 || (shot >> 4) != 0xE || !s_mm5) return -1;
    if (id == 0xC && (shot & 0x0F) == 1) {                     /* MM5's buster pellet (B while Beat is out; Beat hits $E2) */
        int v = wpn5_tbl(0, mm5_type);
        return v > 0 ? 1 : 0;
    }
    int v = wpn5_tbl(id, mm5_type);
    return v < 0 ? 0 : v;
}
static int gravity_held(int unused) { (void)unused; return sel() == 33 && wpn_count(33, -1) > 0; }
int mm6_weapons_mm5_gravity_kill(int slot)
{
    return slot >= 8 && slot <= 0x15 && mm6_coop_any(gravity_held, 0);
}
int mm6_weapons_mm1_magnet(void) { return s1_magnet; }
void mm6_weapons_mm1_set_magnet(int on) { s1_magnet = on ? 1 : 0; }
int mm6_weapons_mm9(void) { return s9_won; }
int mm6_weapons_mm10(void) { return s10_won; }
void mm6_weapons_set_mm10(int mask) { s10_won = (uint8_t)mask; }
int mm6_weapons_mm7(void) { return s7_won; }
void mm6_weapons_set_mm7(int mask) { s7_won = (uint8_t)mask; }
void mm6_weapons_mm7_plate(int n) { if (n >= 0 && n < 4) s7_plates |= (uint8_t)(1 << n); }
int mm6_weapons_mm7_plates(void) { return s7_plates; }
void mm6_weapons_set_mm7_plates(int mask) { s7_plates = (uint8_t)(mask & 15); }
void mm6_weapons_set_mm9(int mask) { s9_won = (uint8_t)mask; }
void mm6_weapons_mm1_magnet_pickup(void)
{
    s1_magnet = 1;
    if (s_on) mm6_weapons_grant(49);                              /* MM1 item $42: $71 = 28, each time */
}
/* MM1 damage tables (fixed bank F:$FC51 + $3B * id, 59 entries by ai_type $00-$3A;
 * pointers 05:$BF44): id 0 buster, 1 Cutter, 2 Ice, 3 Bomb, 4 Fire, 5 Thunder,
 * 6 Super Arm; the Magnet Beam (7) has none (it never collides) */
int mm6_weapons_mm1_tbl(int id, int mm1_type)
{
    if (!s_mm1 || id < 0 || id > 6 || mm1_type < 0 || mm1_type > 0x3A) return -1;
    return s_mm1[0x1C000u + 0x3C51u + 0x3Bu * (unsigned)id + (unsigned)mm1_type];
}
/* the selected MM1 weapon as MM1's weapon id $5F (1 C, 2 I, 3 B, 4 F, 5 E, 6 G, 7 M), -1 none */
int mm6_weapons_mm1_index(void)
{
    static const int8_t k_id[7] = {1, 6, 2, 3, 4, 5, 7};   /* weapons 43-49 */
    int k = mm6_weapons_selected();
    return k >= MM6_WEAPONS_MM1_FIRST && k <= 49 ? k_id[k - MM6_WEAPONS_MM1_FIRST] : -1;
}
int mm6_weapons_mm1_damage(int mm1_type, uint8_t shot)
{
    int id = mm6_weapons_mm1_index();
    if (id < 0 || (shot >> 4) != 0xE || !s_mm1) return -1;
    if (id == 7) return 0;
    int v = mm6_weapons_mm1_tbl(id, mm1_type);
    return v < 0 ? 0 : v;
}
int mm6_weapons_mm5_has_letter(int j) { return j >= 0 && j < 8 && (s5_letters >> j & 1); }
int mm6_weapons_mm5_letters(void) { return s5_letters; }
void mm6_weapons_mm5_set_letters(int mask) { s5_letters = (uint8_t)mask; }
void mm6_weapons_mm5_letter(int j)
{
    if (j >= 0 && j < 8) s5_letters |= (uint8_t)(1u << j);
    if (s_on && en_get(42) & 0x80 && owned_by(mm6_bosses_beaten(), 42)) mm6_weapons_grant(42);
}
/* F's mm6_enemies.c defines the real one: MM5 object type in that slot (bosses included), -1 = none */
__attribute__((weak)) int mm6_enemies_mm5_type(int slot) { (void)slot; return -1; }

/* ---- host controls (mm6_host.c): L/R cycling and the X buster button -------- */
/* MM5 / MM1 weapons share $0699 = $3E: cycle() names shared weapon 33 + j as
 * the virtual value $A0 + j (distinct per weapon, $A0-$B8), which equip() accepts */
#define VIRT5 0xA0
static int value_k(int v) { return v >= VIRT5 && v < VIRT5 + SHARED_N ? 33 + v - VIRT5 : k_of(v); }
int mm6_weapons_value_k(int v) { return v >= 0 && v <= 9 ? 0 : value_k(v); }
int mm6_weapons_busy(void)
{
    if (!s_on) return 0;
    if (R(W_FROZEN) || item_out()) return 1;
    if (s_built4 && sel() == 24 && wpn_count(24, -1)) return 1;
    if (s_built5 && sel() == 33 && wpn_count(33, -1)) return 1;  /* Gravity Hold's flash */
    if (s_built5 && sel() == 38 && R(W_TIMER)) return 1;         /* Charge Kick mid-kick */
    if (mm1_busy()) return 1;
    return 0;
}
int mm6_weapons_cycle(int value, int step)
{
    int list[80], n = 0;                                        /* the menu strip's order */
    for (int o = 0; o < NCOLS; ++o)
        for (int r = 0; r < 5 && n < 80; ++r) {
            int e = k_strip[k_col_order[o]][r];
            if (e >= NAT(0)) { int i = e - NAT(0); if (i ? R(0x0688 + i) != 0x80 : !n) list[n++] = i; }   /* (the buster once: first) */
            else if (s_on && ent_cross(e) && en_get(e) != 0x80) list[n++] = is_shared(e) ? VIRT5 + e - 33 : val_of(e);
        }
    int cur = -1, want = value == VAL5 && s5_cur >= 1 && s5_cur <= SHARED_N ? VIRT5 + s5_cur - 1 : value;
    for (int i = 0; i < n; ++i) if (list[i] == want) cur = i;
    if (cur < 0) cur = 0;
    else if (n < 2) return value;
    int nx = ((cur + (step < 0 ? -1 : 1)) % n + n) % n;
    return list[nx];
}
/* ---- the weapon wheel (mm6_wheel.c) ---- */
int mm6_weapons_entry_buster(void) { return NAT(0); }
int mm6_weapons_entry_tool(int e)
{
    for (int c = 0; e && c < NCOLS; ++c) for (int r = 0; IS_TOOLS(c) && r < 5; ++r) if (k_strip[c][r] == e) return 1;
    return 0;
}
int mm6_weapons_entries(int tools, uint8_t *out, int cap)
{
    int n = 0;
    for (int o = 0; o < NCOLS; ++o)
        for (int r = 0; r < 5; ++r) {
            const int c = k_col_order[o], e = k_strip[c][r];
            if (e && e != NAT(0) && IS_TOOLS(c) == !!tools && n < cap) out[n++] = (uint8_t)e;
        }
    return n;
}
int mm6_weapons_entry_has(int e, int *value)
{
    int en = 0x80, v = 0;
    if (e == NAT(0)) en = 0x1B;
    else if (e > NAT(0) && e <= NAT(9)) { v = e - NAT(0); en = R(0x0688 + v); }
    else if (s_on && ent_cross(e)) { v = is_shared(e) ? VIRT5 + e - 33 : val_of(e); en = en_get(e); }
    if (en == 0x80) return 0;
    if (value) *value = v;
    return en & 0x80 ? 1 : 2;
}
const char *mm6_weapons_entry_name(int e) { return IS_NAT(e) || ent_cross(e) ? ent_name(e) : ""; }
void mm6_weapons_entry_icon(int e, uint8_t px[256])
{
    memset(px, 0, 256);
    if (ent_cross(e)) { uint8_t dots[16][16]; icon_dots(e, dots); memcpy(px, dots, 256); }
    else if (IS_NAT(e) && e <= NAT(9)) for (int d = 0; d < 256; ++d) {      /* the menu's tiles, 11:9000 */
        const unsigned a = 0x9000u + k_page1_icon[e - NAT(0)][(d >> 7) * 2 + (d >> 3 & 1)] * 16u + (unsigned)(d >> 4 & 7);
        px[d] = (uint8_t)((mm6_controls_prg(0x11, a) >> (7 - (d & 7)) & 1) | (mm6_controls_prg(0x11, a + 8) >> (7 - (d & 7)) & 1) << 1);
    }
}
/* the icon in the colours he wears with that weapon: hue[1-3] for the menu's white, light and dark grey */
void mm6_weapons_entry_colors(int e, uint8_t hue[4])
{
    uint8_t c[8] = {0}, light = 0x10, dark = 0x00;
    if (ent_cross(e)) (void)mm6_weapons_colours(e, &light, &dark);
    else if (IS_NAT(e) && e <= NAT(9) && mm6_controls_palette_colors(0, e == NAT(0) ? mm6_controls_prg(0x38, 0x96CA) : mm6_controls_prg(0x38, 0x962Fu + (unsigned)(e - NAT(0))), c)) { light = c[2] & 0x3F; dark = c[3] & 0x3F; }
    const int pale = (light & 0x0F) == 0 ? light >= 0x20 : light == 0x3D, black = (dark & 0x0F) >= 0x0D;
    if (black && !pale) dark = light >= 0x10 ? (uint8_t)(light - 0x10) : light;      /* (black would be lost on the box) */
    else if (black) dark = 0x00;
    if (pale) light = (dark & 0x0F) && dark < 0x30 ? (uint8_t)(dark + 0x10) : 0x10;   /* (white is the first already) */
    hue[0] = 0x0F; hue[1] = 0x20; hue[2] = light; hue[3] = dark;
}
int mm6_weapons_value_now(int current) { return current == VAL5 && s5_cur >= 1 && s5_cur <= SHARED_N ? VIRT5 + s5_cur - 1 : current; }
int mm6_weapons_value_entry(int value) { return value >= 0 && value <= 9 ? NAT(value) : value_k(value); }
int mm6_weapons_menu_cursor(void)
{
    enum { SECTION = 0x06A4, WEAPONS = 1 };
    const int here = R(0x0699);
    if (!s_ncols || s_page || s_scene || R(SECTION) != WEAPONS || here > 9 || R(0x0688 + here) == 0x80) return 0;
    const int e = cell_entry(here);
    return e == NONE || e >= SHOP(0) ? 0 : e;
}
void mm6_weapons_leave(void)
{
    if (!s_on) return;
    for (int s = 8; s <= 0x15; ++s) if (is_rush_plat(s)) wpn_plat_kill(s);
    W(W_TIMER, 0);                                               /* (Charge Kick's kick state) */
}
int mm6_weapons_equip(int value, int fresh)
{
    int k = value_k(value);
    if (!s_on || !k || !src_of(k)) return 0;
    if (fresh) { for (int i = 0; i < 7; ++i) W(W_MISC + i, 0); W(W_TIMER, 0); W(W_CHARGE, 0); }
    sel5(k);
    W(0x0699, val_of(k)); W(0xAE, PAL_SET);
    apply_palette(k);
    poke_tiles(k);
    return 1;
}

/* ---- tanks (mm6_tanks.c) ------------------------------------------------------ */
/* nonzero while the menu's cells show other than MM6's own ten (they are in s_nat then) */
int mm6_weapons_page(void) { return s_on && s_ncols ? s_swapped : 0; }
/* one capsule unit (MM6 3B:94F6: + 1, $FF empty -> 0, stop at $1B), -1 = not owned / full */
static int unit_of(int v) { if (v == 0x80) return -1; int n = (v + 1) & 0xFF; return n >= 0x1C ? -1 : n; }
/* 3B:949C, what a weapon capsule fills ($0688 + the $05C8,x this leaves): the weapon in hand, or with the buster and the Energy
 * Balancer the emptiest one. MM6 looks at its own nine only, and with none of them (the shop sells the balancer to anybody) it
 * took what was left in $01 for the weapon: $11 there is $0699 itself, which counted up to 10, and the fire dispatch jumped into
 * nowhere (an F9 report: Bass was gone). Every game's weapons count here; nothing to fill: 0, and the capsule is just gone. */
static int on_balance(uint16_t a)
{
    (void)a;
    if (R(0x0699) || !R(0x0696) || cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (r.x < 8 || r.x > 0x15) return 0;
    int least = 0x1C, v = 0, cross = 0;
    for (int i = 9; i; --i) { const int n = unit_of(R(0x0688 + i)); if (n >= 0 && n < least) { least = n; v = i; } }
    for (int k = 1; k <= WPN_COUNT; ++k) { const int n = src_of(k) ? unit_of(en_get(k)) : -1; if (n >= 0 && n < least) { least = n; cross = k; } }
    if (cross) { sel5(cross); v = val_of(cross); }
    W(0x05C8 + r.x, v);
    return 1;
}
/* mm6_exit.c: the energies of weapons 1-n ($80 not owned), and putting them back on weapons
 * owned now (a weapon not owned then keeps its energy) */
void mm6_weapons_energies(uint8_t *out, int n)
{
    for (int k = 1; k <= n; ++k) out[k - 1] = k <= WPN_COUNT && s_on && src_of(k) ? en_get(k) : 0x80;
}
void mm6_weapons_set_energies(const uint8_t *in, int n)
{
    for (int k = 1; k <= n && k <= WPN_COUNT; ++k)
        if (s_on && src_of(k) && in[k - 1] != 0x80 && en_get(k) != 0x80) en_set(k, in[k - 1]);
}
int mm6_weapons_refill_all(int dry)
{
    if (!s_on) return 0;
    int any = 0;
    for (int k = 1; k <= WPN_COUNT; ++k) {
        if (!src_of(k)) continue;
        int cell = s_ncols ? entry_cell(k) : -1;                 /* shown in the menu now: its cell */
        int n = unit_of(cell >= 0 ? R(0x0688 + cell) : en_get(k));
        if (n < 0) continue;
        any = 1;
        if (dry) continue;
        if (cell >= 0) W(0x0688 + cell, n); else en_set(k, n);
    }
    if (mm6_weapons_page())                                      /* MM6's own, kept while other cells show */
        for (int i = 1; i <= 9; ++i) {
            int cell = entry_cell(NAT(i)), n = unit_of(cell >= 0 ? R(0x0688 + cell) : s_nat[i]);
            if (n < 0) continue;
            any = 1;
            if (dry) continue;
            if (cell >= 0) W(0x0688 + cell, n); else s_nat[i] = (uint8_t)n;
        }
    return any;
}

/* ---- [B1b] the hostile owner (mm6_weapons.h) ---------------------------------- */
void mm6_weapons_foe_set(int owner, int proxy, int dmg)
{
    if (!owner) {
        for (int s = 1; s <= 7; ++s) if (foe_slot(s)) wpn_kill(s);
        f_mask = 0; f_new = f_held = 0; memset(f_bank, 0, sizeof f_bank);
    }
    f_owner = (uint8_t)(owner >= 8 && owner <= 0x15 ? owner : 0);
    f_proxy = (uint8_t)(proxy >= 8 && proxy <= 0x15 ? proxy : 0);
    f_dmg = (uint8_t)(dmg & 0x0F);
}
int mm6_weapons_foe_can(int k)
{
    const WpnDef *d = s_on ? def_of(k) : NULL;
    return d && d->fire && d->shot;
}
int mm6_weapons_foe_fire(int k, int pad_new, int pad_held)
{
    const WpnDef *d = s_on && f_owner && !s_foe ? def_of(k) : NULL;
    if (!d || !d->fire) return 0;
    f_new = (uint8_t)pad_new; f_held = (uint8_t)pad_held;
    s_foe_x = R(O_XPAGE + f_owner) << 8 | R(O_X + f_owner);
    int n0 = mm6_weapons_foe_shots(-1);
    foe_enter();
    int r = d->fire(k);
    foe_leave();
    if (r && !d->silent) wpn_fire_sound(k);
    return r || mm6_weapons_foe_shots(-1) > n0;                 /* (shields etc. fire with no pose: 0) */
}
int mm6_weapons_foe_energy(int k)
{
    if (k >= 1 && k <= WPN_COUNT) return wpn_energy(k);
    if (k) return -1;
    int v = R(0x0699);                                          /* MM6's own: the buster gates on Mega Man's hp (MM1) */
    if (!v) return R(0x03E5) & 0x80 ? -1 : R(0x03E5);
    uint8_t e = v <= 9 ? R(0x0688 + v) : 0xFF;
    return e >= 0x80 ? -1 : e;
}
int mm6_weapons_foe_shots(int k)
{
    int n = 0;
    for (int s = 1; s <= 7; ++s) {
        if (!foe_slot(s) || R(S_AUX + s - 1) == EXPL_MARK) continue;
        int ki = R(S_KIND + s - 1) - 1;
        n += k < 1 || k > WPN_COUNT || (ki >= k_wpn[k - 1].kind && ki < k_wpn[k - 1].kind + k_wpn[k - 1].nkinds);
    }
    return n;
}
#define FOE_SS_LEN (6 + F_BANK_N)
static int foe_ss_get(uint8_t *out, int cap)
{
    if (cap < FOE_SS_LEN) return -1;
    out[0] = f_mask; out[1] = f_owner; out[2] = f_proxy; out[3] = f_dmg; out[4] = f_new; out[5] = f_held;
    memcpy(out + 6, f_bank, F_BANK_N);
    return FOE_SS_LEN;
}
static int foe_ss_valid(const uint8_t *in, int len) { return !len || (in && len == FOE_SS_LEN && !(in[0] & 1)); }
static int foe_ss_set(const uint8_t *in, int len)
{
    if (!foe_ss_valid(in, len)) return 0;
    f_mask = f_owner = f_proxy = f_dmg = f_new = f_held = 0; memset(f_bank, 0, sizeof f_bank);
    if (!len) return 1;
    f_mask = in[0]; f_owner = in[1]; f_proxy = in[2]; f_dmg = in[3]; f_new = in[4]; f_held = in[5];
    memcpy(f_bank, in + 6, F_BANK_N);
    return 1;
}

static int drag_get(uint8_t *out, int cap)
{
    int any = 0;
    for (int i = 0; i < FRZ_N; ++i) any |= s_drag[i].type;
    if (!any) return 0;
    if (cap < (int)sizeof s_drag) return -1;
    memcpy(out, s_drag, sizeof s_drag);
    return (int)sizeof s_drag;
}
static int drag_valid(const uint8_t *in, int len) { return !len || (in && len == (int)sizeof s_drag); }
static int drag_set(const uint8_t *in, int len)
{
    if (!drag_valid(in, len)) return 0;
    memset(s_drag, 0, sizeof s_drag);
    if (len) memcpy(s_drag, in, sizeof s_drag);
    return 1;
}
/* ---- savestate: the menu state ------------------------------------------------ */
/* 11 bytes (older states), 24: + $0699 stash, s5_cur (1-10), s5_en[0..9], Beat
 * letters; or 32: + s5_en[10..16] (MM1 energies, bytes 24-30), s5_cur up to 17,
 * the Magnet Beam flag (31); or 60: + the Ice Slasher freezes of slots 8-$15
 * (frames 32-45, object types 46-59); or 88: + the scrolling menu (60 view, 61 swapped, 62 pick,
 * 63 columns in the strip (0 = menu shut), 64-73 MM6's own energies, 74-87 the strip). Older states load
 * with the MM1 energies at $80 and nothing frozen; one saved with a page > 0 of the old page menu shown
 * (byte 0) is put back to MM6's own cells at the next menu hook (legacy_flush);
 * 92: + weapon 50's energy (88), won (89), the strip's columns 14-15 (90-91);
 * 99: + the energies of weapons 51-57 (92-98); byte 89 is the mask of MM9 bosses then;
 * 105: + weapon 58's energy (99), the mask of MM10 bosses (100), the strip's columns 16-19 (101-104);
 * 112: + the energies of weapons 59-65 (105-111);
 * 115: + those of 66-68 (112-114);
 * 124: [MM7] + those of 69-76 (115-122), the mask of MM7 bosses (123). */
#define SS_LEN 125
#define SS_LEN124 124
#define SS_LEN115 115
#define SS_LEN112 112
#define SS_LEN105 105
#define SS_LEN99 99
#define SS_LEN92 92
#define SS_LEN88 88
#define SS_LEN60 60
static int ss_get(uint8_t *out, int cap)
{
    if (cap < SS_LEN) return -1;
    out[0] = s_page; out[1] = s_pending; memcpy(out + 2, s_saved, 9);
    out[11] = s_stash; out[12] = s5_cur; memcpy(out + 13, s5_en, 10); out[23] = s5_letters;
    memcpy(out + 24, s5_en + 10, 7); out[31] = s1_magnet;
    memcpy(out + 32, s1_frz, FRZ_N); memcpy(out + 32 + FRZ_N, s1_frz_type, FRZ_N);
    out[60] = 0; out[61] = s_swapped; out[62] = s_pick; out[63] = s_ncols ? 2 : 0;   /* (the strip: record "mm6.weapons.strip") */
    s_cols[0] = COL_BUSTER; s_cols[1] = COL_BUSTER + 1;
    memcpy(out + 64, s_nat, 10); memcpy(out + 74, s_cols, NCOLS14);
    out[88] = s5_en[17]; out[89] = s9_won; memcpy(out + 90, s_cols + NCOLS14, NCOLS16 - NCOLS14);
    memcpy(out + SS_LEN92, s5_en + 18, 8);           /* (92-99) */
    out[100] = s10_won; memcpy(out + 101, s_cols + NCOLS16, NCOLS20 - NCOLS16);
    memcpy(out + SS_LEN105, s5_en + 26, SHARED_N - 26);
    out[SS_LEN124 - 1] = s7_won; out[SS_LEN - 1] = s7_plates;
    return SS_LEN;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (len == SS_LEN || len == SS_LEN124 || len == SS_LEN115 || len == SS_LEN112 || len == SS_LEN105 || len == SS_LEN99 || len == SS_LEN92 || len == SS_LEN88) {   /* the strip: known columns, the view inside it */
        const int nc = len >= SS_LEN105 ? NCOLS20 : len != SS_LEN88 ? NCOLS16 : NCOLS14;
        if (!in || in[63] > nc || in[61] > 1 || (in[63] && in[60] + 1 >= in[63])) return 0;
        for (int i = 0; i < in[63]; ++i) if (in[i < NCOLS14 ? 74 + i : i < NCOLS16 ? 76 + i : 85 + i] >= nc) return 0;
        if (len == SS_LEN92 && in[89] > 1) return 0;
    }
    return !len || (in && (len == 11 || (len == 24 && in[12] <= 10) || ((len == 32 || len == SS_LEN60 || len == SS_LEN88 || len == SS_LEN92 || len == SS_LEN99 || len == SS_LEN105 || len == SS_LEN112 || len == SS_LEN115 || len == SS_LEN124 || len == SS_LEN) && in[12] <= (len >= SS_LEN124 ? SHARED_N : len == SS_LEN115 ? 36 : len == SS_LEN112 ? 33 : len == SS_LEN105 ? 26 : 25) && in[31] <= 1)) &&
                    in[0] < NPAGES && in[1] <= WPN_COUNT);
}
static void reset5(void)
{
    s5_cur = 0; memset(s5_en, 0x80, sizeof s5_en); s5_letters = 0; s_stash = 0; s1_magnet = 0; s9_won = 0; s10_won = 0; s7_won = 0; s7_plates = 0;
    memset(s1_frz, 0, sizeof s1_frz); memset(s1_frz_type, 0, sizeof s1_frz_type);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    reset5();
    s_ncols = s_view = s_swapped = s_pick = 0; memset(s_nat, 0, sizeof s_nat);
    if (!len) { s_page = s_pending = 0; memset(s_saved, 0, 9); return 1; }
    s_page = in[0]; s_pending = in[1]; memcpy(s_saved, in + 2, 9);
    if (len >= 24) { s_stash = in[11]; s5_cur = in[12]; memcpy(s5_en, in + 13, 10); s5_letters = in[23]; }
    if (len >= 32) { memcpy(s5_en + 10, in + 24, 7); s1_magnet = in[31]; }
    if (len >= SS_LEN60) { memcpy(s1_frz, in + 32, FRZ_N); memcpy(s1_frz_type, in + 32 + FRZ_N, FRZ_N); }
    if (len >= SS_LEN88) {
        s_view = in[60]; s_swapped = in[61]; s_pick = in[62]; s_ncols = in[63];
        memcpy(s_nat, in + 64, 10); memcpy(s_cols, in + 74, NCOLS14);
    }
    if (len >= SS_LEN92) { s5_en[17] = in[88]; s9_won = len == SS_LEN92 ? (in[89] ? 0x80 : 0) : in[89]; memcpy(s_cols + NCOLS14, in + 90, NCOLS16 - NCOLS14); }
    if (len >= SS_LEN99) memcpy(s5_en + 18, in + SS_LEN92, 7);
    if (len >= SS_LEN105) { s5_en[25] = in[99]; s10_won = in[100]; memcpy(s_cols + NCOLS16, in + 101, NCOLS20 - NCOLS16); }
    if (len >= SS_LEN112) memcpy(s5_en + 26, in + SS_LEN105, (size_t)((len >= SS_LEN124 ? SS_LEN124 - 1 : len) - SS_LEN105));
    if (len >= SS_LEN124) s7_won = in[SS_LEN124 - 1];
    if (len == SS_LEN) s7_plates = in[SS_LEN - 1] & 15;
    s_main = 0;                                                /* a state from before the views: its strip, by game */
    for (int c = 0; c < s_ncols; ++c) { s_colid[c] = s_cols[c]; memcpy(s_strip[c], k_strip[s_cols[c]], 5); }
    mm6_coop_loaded();                                         /* ("mm6.coop" is read before this one) */
    return 1;
}
/* the views: which one; while the menu is open its strip */
static int strip_get(uint8_t *out, int cap)
{
    if (!s_mode && !s_ncols && !s_scene) return 0;
    const int len = 5 + 6 * s_ncols;
    if (cap < len) return -1;
    out[0] = (uint8_t)(s_mode | s_still << 4 | s_pane << 5 | s_scene << 7); out[1] = s_ncols;
    out[2] = s_ncols ? s_view : 0; out[3] = s_ncols ? s_main : 0; out[4] = s_ncols ? s_was : 0;   /* (closed: what the last opening left says nothing) */
    for (int c = 0; c < s_ncols; ++c) { out[5 + 6 * c] = s_colid[c]; memcpy(out + 6 + 6 * c, s_strip[c], 5); }
    return len;
}
static int strip_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len < 5 || (in[0] & 15) >= V_COUNT || (in[0] & 0x7F) > 0x72 || in[1] > COLS_MAX || len != 5 + 6 * in[1]) return 0;
    /* only with the menu open: up to v0.98.6 a state kept the last opening's columns, and none made after it would load (issue 20) */
    if (in[1] && (in[3] > in[1] || in[2] + 1 >= in[1])) return 0;
    for (int i = 5; i < len; ++i) {
        const int v = in[i];
        if ((i - 5) % 6 == 0 ? v >= NCOLS && v != COL_SHOP && v != COL_SHOP + 1 && v != 255 : v > WPN_COUNT && v != NONE && !(v >= NAT(0) && v <= NAT(9)) && !(v >= SHOP(0) && v < SHOP(MM6_ITEMS_N))) return 0;
    }
    return 1;
}
/* After "mm6.weapons", which leaves two columns of an open menu: records are read in the order of their names (as
 * "mm6.menu-strip" this came first, and a step back in the menu left him those two) */
static int strip_set(const uint8_t *in, int len)
{
    if (!strip_valid(in, len)) return 0;
    s_mode = len ? in[0] & 15 : 0; s_still = len ? in[0] >> 4 & 1 : 0; s_pane = len ? in[0] >> 5 & 3 : 0; s_scene = len ? in[0] >> 7 : 0;
    if (!len || !in[1]) return 1;
    s_ncols = in[1]; s_view = in[2]; s_main = in[3]; s_was = in[4];
    for (int c = 0; c < s_ncols; ++c) { s_colid[c] = in[5 + 6 * c]; memcpy(s_strip[c], in + 6 + 6 * c, 5); }
    return 1;
}

/* ---- enable / register ----------------------------------------------------- */
static const char *const k_hooks[] = {"mm6.wpn.fire", "mm6.wpn.shot", "mm6.wpn.punch", "mm6.wpn.palette", "mm6.wpn.frame",
    "mm6.wpn.stage-begin", "mm6.wpn.stage-entry", "mm6.wpn.menu-open", "mm6.wpn.menu-move", "mm6.wpn.menu-grid", "mm6.wpn.menu-forms", "mm6.wpn.menu-close", "mm6.wpn.menu-closed", "mm6.wpn.menu-scene", "mm6.wpn.menu-scene-in",
    "mm6.wpn.scene", "mm6.wpn.scene-end", "mm6.wpn.get-demo",
    "mm6.wpn.menu-block", "mm6.wpn.tough-hit", "mm6.wpn.fort-hit", "mm6.wpn.draw", "mm6.wpn.sprites", "mm6.wpn.late", "mm6.wpn.balance"};
/* MM6's own bosses read damage by weapon id from tables with no sane id-E
 * entry: Robot Masters 31:9A45 + 16 * boss ($FF = 15) and the fortress
 * bosses 3F:EFE0 + 8 * id. The Robot Masters' entry replaces the hit's inbox
 * byte, whose low nibble is the damage (31:99F2): crossover weapons do 1, a
 * Robot Master's weakness-chart pick its themed damage (mm6_weak.c), set from
 * the selected weapon (s_tbl_k: the weapon the entries are set for).
 * The fortress table's would be past its end, F050-F057: those bytes are Beat's
 * hover offsets (38:9F10) and the stage select's banks (3F:F0DC), so they stay as
 * they are, and the hit says id 1, whose damage MM6 takes from the hit (on_fort_hit). */
static int on_fort_hit(uint16_t addr)                          /* 3F:EF62, X = 8: LDA $056C,X, a fortress boss's inbox */
{
    (void)addr;
    if (!cyc_mod_isolated() && R(0x51) >= 8 && R(0x056C + 8) >> 4 == 0xE) W(0x056C + 8, 0x11);
    return 0;
}
static int s_tbl_k = -1;
static void boss_tables(int on) { boss_tables_of(on ? sel() : -1); }
static void boss_tables_of(int k)
{
    const int on = k >= 0;
    if (on && !mm6_controls_cart()) { s_tbl_k = -2; return; }   /* power-on: MM6's bytes are not there to compare yet; on_frame() sets them */
    for (int i = 0; i < 8; ++i) {
        const unsigned addr = 0x9A45 + 16 * i + 0xE;
        const uint32_t off = 0x31 * 0x2000u + (addr & 0x1FFFu);
        cyc_mod_remove_prg_read_override(off);
        if (on) cyc_mod_set_prg_read_override(off, (uint8_t)mm6_controls_prg(0x31, addr), mm6_weak_mm6_entry(i, k));
    }
    s_tbl_k = k;
}
/* whose damage the tables have, exactly: the entries are in no state themselves */
static int tables_get(uint8_t *out, int cap) { if (cap < 1) return -1; out[0] = (uint8_t)(s_tbl_k + 2); return 1; }
static int tables_valid(const uint8_t *in, int len) { return !len || (in && len == 1 && in[0] <= WPN_COUNT + 2); }
static int tables_set(const uint8_t *in, int len)
{
    if (!tables_valid(in, len)) return 0;
    const int k = len ? in[0] - 2 : -1;                         /* (an older state: on_frame() sets them) */
    if (k != s_tbl_k) boss_tables_of(k);
    if (k == -2) s_tbl_k = k;
    return 1;
}
void mm6_weapons_enable(int on)
{
    f_mask = f_owner = f_proxy = f_new = f_held = 0; memset(f_bank, 0, sizeof f_bank);   /* [B1b] */
    s_on = on && s_built;
    s_page = s_pending = 0; s_ncols = s_swapped = s_pick = 0; s_scene = 0;
    reset5();
    boss_tables(s_on);
    for (unsigned i = 0; i < sizeof k_hooks / sizeof k_hooks[0]; ++i) nes_mod_set_function_hook_enabled(k_hooks[i], s_on);
}
void mm6_weapons_register(void)
{
    nes_mod_register_function_entry_plugin("mm6.wpn.fire", 0x856A, on_fire);
    nes_mod_register_function_entry_plugin("mm6.wpn.shot", 0xE482, on_object);
    nes_mod_register_function_entry_plugin("mm6.wpn.punch", 0x8D4F, on_punch);
    nes_mod_register_function_entry_plugin("mm6.wpn.palette", 0xC9EF, on_palette);
    nes_mod_register_function_entry_plugin("mm6.wpn.frame", 0xE41C, on_frame);
    nes_mod_register_function_entry_plugin("mm6.wpn.stage-begin", 0xCDC3, on_stage_begin);
    nes_mod_register_function_entry_plugin("mm6.wpn.stage-entry", 0xBA3F, on_stage_entry);
    nes_mod_register_function_entry_plugin("mm6.wpn.menu-open", 0x9363, on_menu_open);
    nes_mod_register_function_entry_plugin("mm6.wpn.menu-move", 0x9477, on_menu_move);
    nes_mod_register_function_entry_plugin("mm6.wpn.menu-grid", 0x9468, on_menu_grid);
    nes_mod_register_function_entry_plugin("mm6.wpn.menu-forms", 0x9397, on_menu_forms);
    nes_mod_register_function_entry_plugin("mm6.wpn.menu-close", 0x958E, on_menu_close);
    nes_mod_register_function_entry_plugin("mm6.wpn.menu-closed", 0x95F8, on_menu_closed);
    nes_mod_register_function_entry_plugin("mm6.wpn.menu-scene", 0x965F, on_menu_scene);
    nes_mod_register_function_entry_plugin("mm6.wpn.menu-scene-in", 0x96BE, on_menu_scene);
    nes_mod_register_function_entry_plugin("mm6.wpn.get-demo", 0xBE42, on_get_demo);
    nes_mod_register_function_entry_plugin("mm6.wpn.menu-block", 0x924D, on_menu_block);
    nes_mod_register_function_entry_plugin("mm6.wpn.tough-hit", 0xEAB3, on_tough_hit);
    nes_mod_register_function_entry_plugin("mm6.wpn.fort-hit", 0xEF62, on_fort_hit);
    nes_mod_register_function_entry_plugin("mm6.wpn.draw", 0xE1DD, on_draw);
    nes_mod_register_function_entry_plugin("mm6.wpn.sprites", 0xE1E1, on_draw);
    nes_mod_register_function_entry_plugin("mm6.wpn.late", 0xE27A, on_late);
    nes_mod_register_function_entry_plugin("mm6.wpn.balance", 0x949C, on_balance);
    nes_mod_register_function_entry_plugin("mm6.wpn.scene", 0x9AC4, on_scene);
    nes_mod_register_function_entry_plugin("mm6.wpn.scene-end", 0x9AE5, on_scene);
    nes_mod_register_savestate_hook("mm6.weapons", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.weapons", ss_valid);
    nes_mod_register_savestate_hook("mm6.weapons.strip", strip_get, strip_set);
    nes_mod_register_savestate_validator("mm6.weapons.strip", strip_valid);
    nes_mod_register_savestate_hook("mm6.weapons.tables", tables_get, tables_set);
    nes_mod_register_savestate_validator("mm6.weapons.tables", tables_valid);
    nes_mod_register_savestate_hook("mm6.wpnfoe", foe_ss_get, foe_ss_set);   /* [B1b] */
    nes_mod_register_savestate_validator("mm6.wpnfoe", foe_ss_valid);
    nes_mod_register_savestate_hook("mm6.wpndrag", drag_get, drag_set);      /* [MM9] */
    nes_mod_register_savestate_validator("mm6.wpndrag", drag_valid);
}

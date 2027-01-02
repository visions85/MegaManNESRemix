/* Mega Man 2 Robot Master fights in the converted MM2 stages.
 *
 * MM6 runs the fight from the boss room's scroll config ($0A, 3F:F946):
 * music, walk-in, intro object $93 in slot 8 (drop, pose, HP fill), then
 * it waits for slot 8 to empty and does the victory, the defeat record
 * (3F:F4E7), the teleport and the weapon-get screen (3F:F6FB). See
 * tools/crossover/bosses/MM6_BOSS_NOTES.md. An MM2 stage plays in MM6's
 * stage 0 slot, whose defeat bit is Blizzard Man's: these hooks keep MM2
 * defeats in their own mask instead (MM3 stages 8-15: bits 8-15, MM4 stages
 * 16-23: bits 16-23, MM5 stages 24-31: bits 24-31, MM1 stages 32-37: bits
 * 32-37) and show the boss's weapon
 * on the weapon-get screen. */
#include <stdlib.h>
#include "mm6_bosses.h"
#include "mm6_stats.h"
#include "mm6_crossover.h"
#include "mm6_weapons.h"
#include "mm6_wget.h"
#include "mm6_wily2.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include "mm6_hub.h"   /* [HUB] */
#include "mm6_endnes.h"  /* [EN] */
#include "mm6_wily5h.h"   /* [H5] */
#include <string.h>

/* bit k: crossover boss k (MM2 heat..crash 0-7, MM3 needle..shadow 8-15,
 * MM4 bright toad drill pharaoh ring dust dive skull 16-23, MM5 gravity wave
 * stone gyro star charge napalm crystal 24-31, MM1 cut ice bomb fire elec
 * guts 32-37; the MM2 Wily stages 38-43 never set theirs) */
static uint64_t s_beaten;
static uint8_t s_special;                         /* [MM9] bit 0: Fake Man beaten (stage 88); [MM10] bits 1-3: its special stages' bosses (144-146) */
static uint8_t s_beaten9[MM6X_MM9_MODES];        /* [MM9] by version (normal, Hero, Superhero), bit s: MM9 stage s (stages 76-83 are past the mask) */
static uint8_t s_clears2[2];   /* [M2] Mega Man 2's stages completed: Normal, Difficult */
static uint8_t s_clears7, s_clears10;            /* [MM7] [MM10] their Robot Masters, by stage slot (past the mask too) */

/* The weapon boss k gives (mm6_weapons.c numbering), 0 = none yet.
 * MM2/MM3: weapon k + 1 (1-16; 17-19 Rush, 20-22 MM2 Items).
 * MM4 (k 16-23): weapon 23 + (k - 16) (Wire and Balloon come with the Dive
 * and Pharaoh stages, mm6_weapons.c owned_by). MM5 (k 24-31): weapon
 * 33 + (k - 24); Star gives Super Arrow (41) (Beat, 42: the letter plates).
 * MM1 (k 32-37): {43, 45, 46, 47, 48, 44}[k - 32] (Cutter, Ice Slasher, Hyper
 * Bomb, Fire Storm, Thunder Beam, Super Arm; Magnet Beam 49: a pickup in Elec
 * Man's stage, mm6_weapons_mm1_magnet_pickup). */
int mm6_bosses_weapon(int k)
{
    if (k >= 0 && getenv("MM6_WGET_WEAPON")) return atoi(getenv("MM6_WGET_WEAPON"));   /* QA: every boss gives this one */
    if (k >= 0 && k < 16) return k + 1;
    if (k >= 16 && k < 24) return MM6_WEAPONS_MM4_FIRST + (k - 16);
    if (k >= 24 && k < 32) return MM6_WEAPONS_MM5_FIRST + (k - 24);   /* MM5: weapons 33-40 */
    static const uint8_t k_mm1_weapon[6] = {43, 45, 46, 47, 48, 44};   /* cut ice bomb fire elec guts */
    if (k >= 32 && k < 38) return k_mm1_weapon[k - 32];
    if (mm6x_is_wily9(k) || mm6x_is_spec9(k) || mm6x_is_end9(k) || mm6x_is_wily10(k) || mm6x_is_end10(k)) return 0;
    if (mm6x_is_spec10(k)) return MM6_WEAPONS_DLC10_FIRST + (k - MM6X_SPEC10_FIRST);   /* [MM10] Enker, Punk, Ballade: 66-68 */
    if (mm6x_is_mm9(k)) return mm6x_mm9_stage(k) == 7 ? 50 : 51 + mm6x_mm9_stage(k);   /* [MM9] */
    if (mm6x_is_mm10(k)) return MM6_WEAPONS_MM10_FIRST + (k - MM6X_MM10_FIRST);   /* [MM10] by stage slot: 58-65 */
    if (mm6x_is_mm7(k) && k < MM6X_MM7_FIRST + 8) return MM6_WEAPONS_MM7_FIRST + (k - MM6X_MM7_FIRST);   /* [MM7] by stage slot: 69-76 */
    return 0;
}

static int mm2_stage(void) { return cyc_mod_peek(0x51) == 0 ? mm6_crossover_current() : -1; }
static uint16_t caller(const CycModRegs *r)   /* return address of the JSR that entered the hook */
{
    uint16_t lo = cyc_mod_peek((uint16_t)(0x100 + (uint8_t)(r->s + 1))), hi = cyc_mod_peek((uint16_t)(0x100 + (uint8_t)(r->s + 2)));
    return (uint16_t)((lo | hi << 8) + 1);
}

/* 3F:F4E7, after the boss: record the defeat ($0692 bit for stage slot 0). */
static int on_record(uint16_t addr)
{
    (void)addr;
    int k = mm2_stage();
    mm6_stats_add(STAT_BOSSES, 1);
    if (mm6_endnes_run()) { cyc_mod_poke(0x06A5, 0x80); return 1; }   /* [EN] Endless: no bit, no weapon, straight to the teleport out */
    if (k < 0) return 0;
    if (mm6x_is_wily2(k)) { cyc_mod_poke(0x06A5, 0x80); return 1; }   /* MM2 Wily: no Robot Master bit, no weapon: $80 = straight to the teleport out (38:9162) [B] */
    if (mm6_wily2_refight() == k) { cyc_mod_poke(0x06A5, 0); return 1; }   /* Wily 5 refight: no bit, no weapon */
    if (k < 8 && !mm6_hub_rematch()) s_clears2[mm6_crossover_mm2_difficult()] |= (uint8_t)(1u << k);   /* [M2] */
    if (k < 64) s_beaten |= 1ull << k;          /* [S5] (stages 64+ have no bit: the rematch room, the castles) */
    if (mm6x_is_wily9(k) || mm6x_is_wily7(k) || mm6x_is_end9(k) || mm6x_is_end10(k)) { cyc_mod_poke(0x06A5, 0x80); return 1; }   /* [MM9] its castle, [E9] Endless Attack: as MM2's Wily stages */
    if (mm6x_is_spec10(k)) {                      /* [MM10] its special stages': the clear is the weapon (mm6_weapons.c owned_by) */
        s_special |= (uint8_t)(2u << (k - MM6X_SPEC10_FIRST));
        mm6_weapons_grant(mm6_bosses_weapon(k));
        cyc_mod_poke(0x06A5, mm6_weapons_name(mm6_bosses_weapon(k)) ? 0 : 0x80);
        return 1;
    }
    if (mm6x_is_mm10(k) && !mm6_bosses_weapon(k)) { cyc_mod_poke(0x06A5, 0x80); return 1; }   /* [MM10] a boss without his weapon yet: straight to the teleport out */
    if (mm6x_is_mm7(k) && k < MM6X_MM7_FIRST + 8) { s_clears7 |= (uint8_t)(1u << (k - MM6X_MM7_FIRST)); mm6_weapons_set_mm7(mm6_weapons_mm7() | 1 << (k - MM6X_MM7_FIRST)); }   /* [MM7] */
    if (mm6x_is_mm10(k)) { s_clears10 |= (uint8_t)(1u << (k - MM6X_MM10_FIRST)); mm6_weapons_set_mm10(mm6_weapons_mm10() | 1 << (k - MM6X_MM10_FIRST)); }   /* [MM10] */
    if (mm6x_is_spec9(k)) { s_special |= 1; cyc_mod_poke(0x06A5, 0x80); return 1; }   /* Fake Man: no weapon */
    if (mm6x_is_mm9(k)) s_beaten9[mm6_crossover_mm9_mode()] |= (uint8_t)(1u << mm6x_mm9_stage(k));   /* [MM9] */
    if (mm6_bosses_weapon(k)) mm6_weapons_grant(mm6_bosses_weapon(k));
    if (mm6x_is_mm9(k)) mm6_weapons_set_mm9(mm6_weapons_mm9() | 1 << mm6x_mm9_stage(k));   /* [MM9] */
    if (k == 8) mm6_weapons_grant(18);          /* MM3: Needle Man also gives Rush Jet */
    if (k == 15) mm6_weapons_grant(19);         /* Shadow Man gives Rush Marine */
    if (k == 28) mm6_weapons_grant(41);         /* MM5: Star Man also gives Super Arrow */
    cyc_mod_poke(0x06A5, 0);
    return 1;                                   /* RTS */
}
/* 3F:F523 (boss room, JSR at F94D) / 3F:F52F (stage load, JSR at CDFA), Y = stage:
 * C = 1 when that boss is beaten. Other callers (stage select) keep stock.
 * The stage load asks for the colours only: MM6 shows its own stages in other ones once their boss is beaten ($06A0 = 1, palettes from bank $28
 * in place of $37, 3E:C9EF). The other games' stages have one set, in bank $37, so they are never beaten there: with the bit MM2's came back
 * in Blizzard Man's colours (issue 140; MM1's and MM3's to MM5's put their own in afterwards). */
static int on_beaten(uint16_t addr)
{
    int k = mm2_stage();
    CycModRegs r; cyc_mod_regs(&r);
    uint16_t from = caller(&r);
    if (addr == 0xF523 && from == 0xF950 && (mm6_hub_rematch() || mm6_endnes_arena() || mm6_wily5h_refight() >= 0)) {   /* [HUB] a rematch (MM6's own stages too): fight; [H5] MM5 Wily 3's refights */
        r.p = (uint8_t)(r.p & ~1u);
        cyc_mod_set_regs(&r);
        return 1;
    }
    if (k < 0 || r.y != 0 || !((addr == 0xF523 && from == 0xF950) || (addr == 0xF52F && from == 0xCDFD))) return 0;
    r.p = (uint8_t)((r.p & ~1u) | (uint8_t)(addr == 0xF52F || mm6_wily2_refight() == k || k >= 64 ? 0 : s_beaten >> k & 1u));   /* [S5] k >= 64: no bit (was a shift past 63) */   /* refight: never beaten */
    cyc_mod_set_regs(&r);
    return 1;
}
/* 3F:F6FB `JSR CB28 / $4A`: the weapon-get screen. For a crossover boss k it
 * shows weapon k + 1 (mm6_weapons.c); without the weapons it is skipped. */
/* [WGET] the second thing won with boss k (mm6_wget.c names it on the screen): MM2's items (Heat, Air, Flash), MM3's
 * Rush Jet (Needle) / Rush Marine (Shadow), MM4's Balloon (Pharaoh) / Wire (Dive), MM5's Super Arrow (Star) */
static int extra_of(int k)
{
    switch (k) {
    case 0: return 20; case 1: return 21; case 5: return 22;
    case 8: return 18; case 15: return 19;
    case 19: return 32; case 22: return 31;
    case 28: return 41;
    default: return 0;
    }
}
static int on_weapon_get(uint16_t addr)
{
    (void)addr;
    int k = mm2_stage();
    if (k < 0) {                                                  /* MM6's own boss: $51, its extras by $06A5 (3B:BDF0; 4 = a Beat part, 3F:F4F8) */
        static const uint8_t k_f700[8] = {3, 2, 5, 4, 1, 7, 6, 8};   /* 3F:F700: $51 -> $0699 */
        const uint8_t s = cyc_mod_peek(0x51), v = cyc_mod_peek(0x06A5);
        if (s < 8 && !(v & 0x80)) {
            int x = s == 2 ? WGET_MM6 + 9 : s == 3 ? WGET_MM6 + 10 : v == 4 && s >= 4 ? WGET_MM6 + 11 : 0;   /* Jet, Power, Beat */
            (void)mm6_wget_arm(WGET_MM6 + k_f700[s], x);
        }
        return 0;
    }
    int w = mm6_bosses_weapon(k);
    if (!w || !mm6_weapons_name(w)) return 1;                    /* no weapon (ROM missing, or MM4 for now) */
    mm6_weapons_get(w);
    (void)mm6_wget_arm(w, mm6_weapons_name(extra_of(k)) ? extra_of(k) : 0);
    return 0;
}

/* 3F:F9C6 (from F9A2, after the victory jingle): walks the player to x $80;
 * F9A5 then waits for Y >= $B4 (immediate at F9B1), MM6's boss floor. MM2 rooms have steps and
 * other floor heights, so the player teleports out where he stands (the $B4
 * is overridden to 0 in mm6_crossover.c). */
static int on_victory_walk(uint16_t addr)
{
    (void)addr;
    return mm2_stage() >= 0;
}

/* 3F:FA39 (CMP #$40, once a frame): MM6 walks him into the boss room until x >= $40, without jumping, and only
 * then starts the intro. A room whose floor steps up before that can stop him for good: Flash Man's, when he
 * jumps through the door so that he falls past the ledge at x $30. Standing right before a wall, he is there
 * (MM2 starts the fight wherever he stands). */
static int on_walk_in(uint16_t addr)
{
    (void)addr;
    const int k = mm2_stage();
    if (k < 0 || cyc_mod_isolated() || cyc_mod_peek(0x05C8) || cyc_mod_peek(0x05B1)) return 0;   /* in the air */
    const int x = cyc_mod_peek(0x57) * 256 + cyc_mod_peek(0x0486), y = cyc_mod_peek(0x04CB);
    #define SOLID(px, py) (mm6_crossover_mm2_tile(k, px, py) == 1 || mm6_crossover_mm2_tile(k, px, py) == 5)   /* wall, ice */
    if (!(SOLID(x - 7, y + 12) || SOLID(x + 7, y + 12)) || !(SOLID(x + 8, y + 4) || SOLID(x + 8, y - 8))) return 0;   /* (not his feet: beamed in, he lands 1 px deep) */
    #undef SOLID
    CycModRegs r; cyc_mod_regs(&r);
    r.a = 0xFF;
    cyc_mod_set_regs(&r);
    return 0;
}

uint64_t mm6_bosses_beaten(void) { return s_beaten; }
void mm6_bosses_set_beaten(uint64_t mask) { s_beaten = mask; }
uint8_t mm6_bosses_beaten9(void) { return s_beaten9[0] | s_beaten9[1] | s_beaten9[2]; }
uint8_t mm6_bosses_clears9(int mode) { return s_beaten9[mode]; }
uint8_t mm6_bosses_clears2(int mode) { return s_clears2[mode]; }
void mm6_bosses_set_clears2(int mode, uint8_t mask) { s_clears2[mode] = mask; }
uint8_t mm6_bosses_clears7(void) { return s_clears7; }
uint8_t mm6_bosses_clears10(void) { return s_clears10; }
void mm6_bosses_set_clears7(int mask) { s_clears7 = (uint8_t)mask; }
void mm6_bosses_set_clears10(int mask) { s_clears10 = (uint8_t)mask; }
int mm6_bosses_special9(void) { return s_special & 1; }
int mm6_bosses_special10(void) { return s_special >> 1 & 7; }
int mm6_bosses_specials(void) { return s_special; }
void mm6_bosses_set_specials(int bits) { s_special = (uint8_t)(bits & 15); }
void mm6_bosses_set_clears9(int mode, uint8_t mask) { s_beaten9[mode] = mask; }

/* Savestate: the mask, 7 bytes (bits 32-37 MM1 in byte 4; [S3] bits 44-48 MM3's Docs and Break Man in
 * bytes 5-6; older states: 1 to 5), then MM9's three versions (older states: none, or the normal one), then Fake Man,
 * then MM2's two versions (older states: what is beaten is Normal's), then MM7's and MM10's (older states: mm6_char_old_clears). */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < 15) return -1;
    for (int i = 0; i < 7; ++i) out[i] = (uint8_t)(s_beaten >> (8 * i));
    memcpy(out + 7, s_beaten9, 3);
    out[10] = s_special;
    memcpy(out + 11, s_clears2, 2);
    out[13] = s_clears7; out[14] = s_clears10;
    return 15;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && len >= 1 && (len <= 8 || len == 10 || len == 11 || len == 13 || len == 15)); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    s_beaten = 0;
    memset(s_beaten9, 0, sizeof s_beaten9);
    if (len > 7) memcpy(s_beaten9, in + 7, len > 10 ? 3 : (size_t)len - 7);
    s_special = len > 10 ? in[10] & 15 : 0;
    for (int i = 0; i < len && i < 7; ++i) s_beaten |= (uint64_t)in[i] << (8 * i);
    s_clears2[0] = len > 12 ? in[11] : (uint8_t)s_beaten; s_clears2[1] = len > 12 ? in[12] : 0;
    s_clears7 = len > 13 ? in[13] : 0; s_clears10 = len > 14 ? in[14] : 0;
    return 1;
}

void mm6_bosses_enable(int on)
{
    s_beaten = 0; memset(s_beaten9, 0, sizeof s_beaten9); s_special = 0; s_clears2[0] = s_clears2[1] = 0;
    s_clears7 = getenv("MM6_WPN_MM7") ? 0xFF : 0; s_clears10 = getenv("MM6_WPN_MM10") ? 0xFF : 0;   /* (QA: as their weapons, mm6_weapons.c) */
    nes_mod_set_function_hook_enabled("mm6.boss.record", on);
    nes_mod_set_function_hook_enabled("mm6.boss.beaten", on);
    nes_mod_set_function_hook_enabled("mm6.boss.beaten2", on);
    nes_mod_set_function_hook_enabled("mm6.boss.weapon-get", on);
    nes_mod_set_function_hook_enabled("mm6.boss.victory-walk", on);
    nes_mod_set_function_hook_enabled("mm6.boss.walk-in", on);
}
void mm6_bosses_register(void)
{
    nes_mod_register_function_entry_plugin("mm6.boss.record", 0xF4E7, on_record);
    nes_mod_register_function_entry_plugin("mm6.boss.beaten", 0xF523, on_beaten);
    nes_mod_register_function_entry_plugin("mm6.boss.beaten2", 0xF52F, on_beaten);
    nes_mod_register_function_entry_plugin("mm6.boss.weapon-get", 0xF6FB, on_weapon_get);
    nes_mod_register_function_entry_plugin("mm6.boss.victory-walk", 0xF9C6, on_victory_walk);
    nes_mod_register_function_entry_plugin("mm6.boss.walk-in", 0xFA39, on_walk_in);
    nes_mod_register_savestate_hook("mm6.bosses", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.bosses", ss_valid);
}

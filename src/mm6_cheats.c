/* INFINITE HEALTH and INFINITE AMMO (issue 125), INFINITE LIVES (issue 133), ONE-HIT ENEMIES and ONE-HIT BOSSES (issue 143),
 * MOON JUMP (OPTIONS' CHEATS page, mm6_options.c).
 *
 * Health: a hit is a hit. It throws him back, ends a hold or a stun, and costs him his energy, but never the last of it
 * (38:8F86, the store after the subtraction), and it is full again at the end of the next frame. Not at once: what lets go
 * of a player once he is hurt (Metall Daddy's quake, Dark Man 3, the stuns, co-op's locks) compares his energy with that of
 * the frame before. His meter shows it full all the while. What kills outright ($80 in $03E5, and holes and spikes, which do
 * not use it) still kills: he would be stuck in it otherwise.
 *
 * Ammo: a shot costs nothing, MM6's own (38:9E8E, A = what is added) and the remix's (wpn_use), and the weapons
 * he has are filled up, for a cheat switched on with empty ones. The jet's fuel is no ammo: it comes back by itself.
 *
 * Lives: he dies as ever and starts again at his restart point, but the life stays (38:8E8A, the DEC), so there is never a
 * game over. The Megalopolis tells a death by the life that is gone: it is told (mm6_megal_spared), and leaving a stage there
 * costs none either. An Endless run still ends with a death: it has no lives.
 *
 * One hit: a hit that takes some energy takes all of it. What does nothing (a shield, a weapon it is proof against) still does nothing, and
 * what cannot be destroyed stays. The added games' enemies and bosses ask mm6_cheats_dmg where they take the energy away; MM6's own do it in
 * thirteen places of its code (on_taken, at the instruction after the subtraction). Which of the two switches: a boss's energy bar is up ($0642) or not, so
 * what fights beside a boss is the boss's. (MM3's Break Man has no bar: his stage is nothing but him.) A boss with several energies (a Wily Machine, the Yellow Devil's parts...) loses one a hit.
 *
 * Moon jump (user, 2027-01-01): in the air he rises for as long as A is held, out of a jump or a fall, at the speed a jump has half way up; letting
 * go cuts it short as any jump (38:811F). At the top of the picture he stays: what is above it nobody sees. What throws him up faster is
 * left alone, and a pit he is already in keeps him.
 *
 * (INFINITE SCREWS, issue 133: mm6_shop.c.)
 *
 * Both players in co-op. Off online: both computers must agree. */
#include "mm6_cheats.h"
#include "mm6_bass.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_set4.h"
#include "mm6_keep.h"
#include "mm6_megal.h"
#include "mm6_save.h"
#include "mm6_shop.h"
#include "mm6_weapons.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"
#include <stdint.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
enum { LIVES = 0xA9, BAR = 0x0642, HP = 0x03E5, TYPE = 0x03A0, FULL = 0x1B, OWN = 0x0688, OWN_N = 10, NOT_OWNED = 0x80, ONE_HIT = 0x80, TORNADO = 0x9049,
       STATE = 0x94, IN_AIR = 7, Y = 0x04CB, YPAGE = 0x04B4, VY = 0x05C8, VYSUB = 0x05B1, PAD = 0x40, PAD_A = 0x80, ENV = 0x064B, WATER = 8,
       RISE = -0x2F4, TOP = 40 };

static uint8_t s_low[2];   /* each player's energy was not full at the end of the frame before */

int mm6_cheats_ammo(void) { return mm6_save_cheat(MM6_CHEAT_AMMO, -1); }
int mm6_cheats_lives(void) { return mm6_save_cheat(MM6_CHEAT_LIVES, -1); }
static int health(void) { return mm6_save_cheat(MM6_CHEAT_HEALTH, -1); }
int mm6_cheats_hp(int hp) { return hp < FULL && health() ? FULL : hp; }

/* 38:8F86 (STA $03E5): A = what the hit leaves him */
static int on_hit(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated() || !health()) return 0;
    CycModRegs r; cyc_mod_regs(&r);
    if (!r.a || r.a & 0x80) { r.a = 1; cyc_mod_set_regs(&r); }
    return 0;
}
/* 3E:CF6C (STA $01): A = the energy his meter is drawn with (also for co-op's second one, which is drawn apart) */
static int on_meter(uint16_t addr)
{
    (void)addr;
    CycModRegs r; cyc_mod_regs(&r);
    const int hp = mm6_cheats_hp(r.a);
    if (hp != r.a) { r.a = (uint8_t)hp; cyc_mod_set_regs(&r); }
    return 0;
}
/* 38:9E8E (LDY $0699): A = what this shot adds to the weapon's energy (negative) */
static int on_shot(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated() || !mm6_cheats_ammo()) return 0;
    CycModRegs r; cyc_mod_regs(&r);
    r.a = 0; cyc_mod_set_regs(&r);
    return 0;
}
/* 38:8E8A (DEC $A9; BPL: $F0 = 2, a death, else 3, the game over): one more to take away */
static int on_life(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated() || !mm6_cheats_lives()) return 0;
    mm6_megal_spared();
    cyc_mod_poke(LIVES, (uint8_t)(R(LIVES) + 1));
    return 0;
}
/* 38:86D5, the player's move, before gravity joins his y speed (+ = down, by $40, in water $18). The low byte ends in $C as a jump's: 38:811F */
static int on_move(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated() || R(STATE) != IN_AIR || !(R(PAD) & PAD_A) || !R(VYSUB) || R(TYPE) != 4) return 0;   /* (a fraction of 0: standing, or held by something) */
    if (!mm6_save_cheat(MM6_CHEAT_JUMP, -1) || mm6_shop_rescued() || mm6_jetski5_riding() || mm6_bass_flying()) return 0;
    const int up = mm6x_player_upside(), y = up ? 0xF0 - R(Y) : R(Y);
    if (R(YPAGE) || y < 0 || y >= 0xF0) return 0;        /* above the picture, or in a pit */
    const int to = (y < TOP ? -1 : RISE) - (R(ENV) == WATER ? 0x18 : 0x40);
    if ((int16_t)(R(VY) << 8 | R(VYSUB)) <= to) return 0;
    cyc_mod_poke(VY, (uint8_t)(to >> 8)); cyc_mod_poke(VYSUB, (uint8_t)to);
    return 0;
}
int mm6_cheats_dmg(int dmg)
{
    const int boss = R(BAR) || mm6x_is_break3(mm6_crossover_current());
    return dmg > 0 && mm6_save_cheat(boss ? MM6_CHEAT_BOSSES : MM6_CHEAT_ENEMIES, -1) ? ONE_HIT : dmg;
}
/* MM6's own: A = the energy a hit leaves the object in slot X, its sign in N (a BPL / BMI follows). At 3F:EB95 and 38:9049 (there in slot Y)
 * it is what Wind Storm would leave: below 0 it is carried off. ($40 and more: nothing of MM6's that is meant to be destroyed has that much.) */
static int on_taken(uint16_t addr)
{
    if (cyc_mod_isolated()) return 0;
    CycModRegs r; cyc_mod_regs(&r);
    const int hp = R(HP + (addr == TORNADO ? r.y : r.x));
    if (hp >= 0x40 || r.a == hp || mm6_cheats_dmg(1) == 1) return 0;
    r.a = 0xFF; r.p = (uint8_t)((r.p | 0x80) & ~0x02);
    cyc_mod_set_regs(&r);
    return 0;
}
/* 3F:E47E: every object has had its turn, and each player's bytes are his own again */
static int on_objects_done(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    const int two = mm6_coop_ready(), ammo = mm6_cheats_ammo();
    for (int seat = 0; seat < 1 + two; ++seat) {
        const int here = two ? mm6_coop_live(seat) : R(TYPE) == 0x04 && R(HP) < 28;
        const int low = here && mm6_coop_read(seat, HP) < FULL && health();
        if (low && s_low[seat]) mm6_coop_write(seat, HP, FULL);
        s_low[seat] = (uint8_t)(low && !s_low[seat]);
        if (!here || !ammo || mm6_weapons_menu_open()) continue;
        for (int i = 1; i < OWN_N; ++i) {
            const int e = mm6_coop_read(seat, OWN + i);
            if (e != NOT_OWNED && e != FULL) mm6_coop_write(seat, OWN + i, FULL);
        }
        mm6_weapons_fill(seat);
    }
    return 0;
}
static const struct { const char *id; uint16_t addr; NESModFunctionEntryCallback call; } k_hooks[] = {
    {"mm6.cheats.hit", 0x8F86, on_hit}, {"mm6.cheats.meter", 0xCF6C, on_meter},
    {"mm6.cheats.shot", 0x9E8E, on_shot}, {"mm6.cheats.life", 0x8E8A, on_life}, {"mm6.cheats.fill", 0xE47E, on_objects_done}, {"mm6.cheats.moon-jump", 0x86D5, on_move},
    {"mm6.cheats.one-ea08", 0xEA08, on_taken}, {"mm6.cheats.one-ea51", 0xEA51, on_taken}, {"mm6.cheats.one-eb19", 0xEB19, on_taken},   /* 3F: enemies, tough ones */
    {"mm6.cheats.one-eb95", 0xEB95, on_taken}, {"mm6.cheats.one-9049", TORNADO, on_taken},   /* Wind Storm */
    {"mm6.cheats.one-81a5", 0x81A5, on_taken}, {"mm6.cheats.one-8372", 0x8372, on_taken}, {"mm6.cheats.one-98a5", 0x98A5, on_taken},   /* banks 30 and 3B: with a count of their own */
    {"mm6.cheats.one-82bd", 0x82BD, on_taken}, {"mm6.cheats.one-9842", 0x9842, on_taken},
    {"mm6.cheats.one-efa3", 0xEFA3, on_taken}, {"mm6.cheats.one-9a15", 0x9A15, on_taken}, {"mm6.cheats.one-9af7", 0x9AF7, on_taken},   /* the castles' bosses; the Robot Masters, and the Power Adapter's punch on one */
};
enum { HOOKS = sizeof k_hooks / sizeof k_hooks[0] };
void mm6_cheats_enable(int on)
{
    for (int i = 0; i < HOOKS; ++i) nes_mod_set_function_hook_enabled(k_hooks[i].id, on);
}
NES_MOD_CONSTRUCTOR(register_mm6_cheats)
{
    MM6_KEEP("cheats.low", s_low);
    for (int i = 0; i < HOOKS; ++i) nes_mod_register_function_entry_plugin(k_hooks[i].id, k_hooks[i].addr, k_hooks[i].call);
}

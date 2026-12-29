/* Robot Master weakness chart: every Robot Master is weak to one weapon of each
 * Mega Man game, MM1-MM6 (the MM1 picks become live with MM1's weapons 43-48,
 * which are numbered but not ownable yet). The pick from the boss's own game is its original weakness and keeps its
 * original damage (that game's tables, mm6_enemies.c / MM6's 31:9A45); the other
 * picks are themed on that original (fire bosses take water / ice, wind bosses heavy
 * or plant shields, ...) and do `dmg`: clearly more than the buster, less than the
 * original. Other weapons from another game do the buster's damage.
 *
 * Special picks: Time Stopper (no shots) drains a themed boss 1 HP per 60 frames
 * while it runs (Quick Man, its original, 1 per 30: mm6_wpn_flash.c); Flash Stopper
 * freezes a themed boss and its pellets do `dmg` (mm6_weapons.c). MM6's own bosses
 * read the damage of any crossover weapon (id E) from their table: the entry is
 * $E0 | damage, set from the selected weapon (mm6_weapons.c boss_tables). */
#include "mm6_weak.h"
#include "mm6_weapons.h"

typedef struct { uint8_t pick[6], dmg; } Weak;

/* MM1: 43 Cutter 44 Arm 45 Ice 46 Bomb 47 Fire 48 Thunder. MM2: 1 Atomic 2 Air 3 Leaf
 * 4 Bubble 5 Quick 6 Time 7 Metal 8 Crash. MM3: 9 Needle 10 Magnet 11 Gemini 12 Hard
 * 13 Top 14 Snake 15 Spark 16 Shadow. MM4: 23 Flash 24 Rain 25 Drill 26 Pharaoh
 * 27 Ring 28 Dust 29 Dive 30 Skull. MM5: 33 Gravity 34 Water 35 Stone 36 Gyro 37 Star
 * 38 Charge 39 Napalm 40 Crystal. MM6 (weapon id): 5 Yamato 6 Wind 7 Blizzard 8 Flame
 * 9 Plant A Knight B Tomahawk C Centaur. '*' = the original weakness.
 * Rows: crossover bosses 0-31 (MM2-MM5), 32-37 MM1 (Cut Ice Bomb Fire Elec Guts),
 * then MM6's own (MM6_WEAK_MM6 + MM6 boss index). */
static const Weak k_weak[MM6_WEAK_BOSSES] = {
    {{45,  4, 13, 24, 34, 0x7}, 4},   /* Heat     Ice *Bubble Top Rain Water Blizzard */
    {{44,  3, 14, 30, 37, 0x9}, 4},   /* Air      Arm *Leaf Snake Skull Star Plant */
    {{47,  1, 16, 26, 39, 0x8}, 4},   /* Wood     Fire *Atomic Shadow Pharaoh Napalm Flame */
    {{48,  7,  9, 27, 36, 0xB}, 3},   /* Bubble   Thunder *Metal Needle Ring Gyro Tomahawk */
    {{45,  6, 15, 23, 33, 0xC}, 4},   /* Quick    Ice *Time Spark Flash Gravity Centaur */
    {{43,  7, 12, 25, 35, 0x5}, 3},   /* Flash    Cutter *Metal Hard Drill Stone Yamato */
    {{43,  7, 10, 28, 33, 0xA}, 4},   /* Metal    Cutter *Metal Magnet Dust Gravity Knight */
    {{43,  2, 13, 24, 36, 0x6}, 4},   /* Crash    Cutter *Air Top Rain Gyro Wind */
    {{48,  1, 11, 26, 40, 0xC}, 4},   /* Needle   Thunder Atomic *Gemini Pharaoh Crystal Centaur */
    {{48,  7, 15, 27, 38, 0xB}, 4},   /* Magnet   Thunder Metal *Spark Ring Charge Tomahawk */
    {{46,  3, 14, 29, 38, 0x9}, 4},   /* Gemini   Bomb Leaf *Snake Dive Charge Plant */
    {{46,  1, 10, 25, 33, 0xA}, 3},   /* Hard     Bomb Atomic *Magnet Drill Gravity Knight */
    {{44,  6, 12, 29, 35, 0x5}, 4},   /* Top      Arm Time *Hard Dive Stone Yamato */
    {{45,  5,  9, 25, 40, 0x7}, 3},   /* Snake    Ice Quick *Needle Drill Crystal Blizzard */
    {{43,  4, 16, 24, 34, 0x8}, 3},   /* Spark    Cutter Bubble *Shadow Rain Water Flame */
    {{46,  2, 13, 27, 36, 0x6}, 4},   /* Shadow   Bomb Air *Top Ring Gyro Wind */
    {{45,  4,  9, 24, 34, 0x6}, 3},   /* Bright   Ice Bubble Needle *Rain Water Wind */
    {{46,  8,  9, 25, 39, 0x7}, 3},   /* Toad     Bomb Crash Needle *Drill Napalm Blizzard */
    {{46,  8, 10, 29, 35, 0x5}, 2},   /* Drill    Bomb Crash Magnet *Dive Stone Yamato */
    {{45,  6, 15, 23, 34, 0x7}, 2},   /* Pharaoh  Ice Time Spark *Flash Water Blizzard */
    {{47,  1, 11, 26, 39, 0x8}, 2},   /* Ring     Fire Atomic Gemini *Pharaoh Napalm Flame */
    {{43,  5, 16, 27, 36, 0xB}, 3},   /* Dust     Cutter Quick Shadow *Ring Gyro Tomahawk */
    {{48,  3, 10, 30, 37, 0x9}, 3},   /* Dive     Thunder Leaf Magnet *Skull Star Plant */
    {{44,  8, 12, 28, 35, 0xA}, 3},   /* Skull    Arm Crash Hard *Dust Stone Knight */
    {{48,  3, 10, 30, 37, 0x9}, 3},   /* Gravity  Thunder Leaf Magnet Skull *Star Plant */
    {{48,  7, 15, 30, 38, 0xA}, 3},   /* Wave     Thunder Metal Spark Skull *Charge Knight */
    {{46,  8, 12, 25, 39, 0x8}, 3},   /* Stone    Bomb Crash Hard Drill *Napalm Flame */
    {{44,  2, 10, 29, 33, 0x6}, 3},   /* Gyro     Arm Air Magnet Dive *Gravity Wind */
    {{45,  4, 13, 24, 34, 0x7}, 3},   /* Star     Ice Bubble Top Rain *Water Blizzard */
    {{44,  6, 12, 28, 35, 0xA}, 3},   /* Charge   Arm Time Hard Dust *Stone Knight */
    {{48,  4, 11, 23, 40, 0xC}, 2},   /* Napalm   Thunder Bubble Gemini Flash *Crystal Centaur */
    {{43,  5, 16, 27, 36, 0xB}, 3},   /* Crystal  Cutter Quick Shadow Ring *Gyro Tomahawk */
    {{44,  8, 12, 28, 35, 0xA}, 4},   /* Cut      *Arm Crash Hard Dust Stone Knight */
    {{48,  1, 15, 26, 39, 0x8}, 4},   /* Ice      *Thunder Atomic Spark Pharaoh Napalm Flame */
    {{47,  1, 15, 26, 39, 0x8}, 3},   /* Bomb     *Fire Atomic Spark Pharaoh Napalm Flame */
    {{45,  4, 13, 24, 34, 0x7}, 3},   /* Fire     *Ice Bubble Top Rain Water Blizzard */
    {{43,  7, 16, 27, 36, 0xB}, 4},   /* Elec     *Cutter Metal Shadow Ring Gyro Tomahawk */
    {{46,  8, 10, 25, 39, 0x5}, 4},   /* Guts     *Bomb Crash Magnet Drill Napalm Yamato */
    {{47,  1, 15, 26, 39, 0x8}, 3},   /* Blizzard Fire Atomic Spark Pharaoh Napalm *Flame */
    {{44,  3, 11, 26, 40, 0xC}, 3},   /* Wind     Arm Leaf Gemini Pharaoh Crystal *Centaur */
    {{47,  1, 16, 26, 38, 0x7}, 3},   /* Plant    Fire Atomic Shadow Pharaoh Charge *Blizzard */
    {{45,  2, 13, 24, 34, 0x6}, 3},   /* Flame    Ice Air Top Rain Water *Wind */
    {{43,  7, 16, 27, 40, 0xB}, 3},   /* Yamato   Cutter Metal Shadow Ring Crystal *Tomahawk */
    {{47,  3, 14, 30, 37, 0x9}, 3},   /* Tomahawk Fire Leaf Snake Skull Star *Plant */
    {{48,  5,  9, 25, 33, 0x5}, 3},   /* Knight   Thunder Quick Needle Drill Gravity *Yamato */
    {{44,  8, 12, 28, 35, 0xA}, 3},   /* Centaur  Arm Crash Hard Dust Stone *Knight */
};

/* the game (1-5, [MM7] 7, [MM9] 9, [MM10] 10) of crossover weapon k (Rush, items, Wire, Balloon, Arrow, Beat, Magnet Beam: 0) */
static int game_of(int k)
{
    return k >= 1 && k <= 8 ? 2 : k >= 9 && k <= 16 ? 3 : k >= 23 && k <= 30 ? 4 : k >= 33 && k <= 40 ? 5 :
           k >= 43 && k <= 48 ? 1 : k >= 50 && k <= 57 ? 9 : k >= 58 && k <= 68 ? 10 : k >= MM6_WEAPONS_MM7_FIRST && k < MM6_WEAPONS_MM7_FIRST + 8 ? 7 : 0;
}
/* [MM9] Every boss of MM1-MM6 (Robot Masters and castles) is weak to one MM9 weapon too, with the row's themed `dmg`.
 * The pick follows the row's theme: an MM6 Wind Storm row takes Tornado Blow (54), a Plant Barrier row Jewel Satellite
 * (55); otherwise the MM1 pick's kind: Rolling Cutter -> Hornet Chaser (52), Super Arm -> Concrete Shot (50), Ice Slasher
 * -> Splash Trident (56), Hyper Bomb -> Black Hole Bomb (53), Fire Storm -> Magma Bazooka (51), Thunder Beam -> Plug
 * Ball (57); a row with no MM1 pick goes by its MM6 one (Yamato, Blizzard -> Trident, Flame -> Bazooka, Knight ->
 * Concrete, Tomahawk -> Hornet, Centaur -> Plug Ball). The chart: tools/crossover/weapons/MM9_WEAKNESS.md. */
static int pick9(const Weak *b)
{
    switch (b->pick[5]) { case 0x6: return 54; case 0x9: return 55; default: break; }
    switch (b->pick[0]) {
    case 43: return 52; case 44: return 50; case 45: return 56; case 46: return 53; case 47: return 51; case 48: return 57;
    default: break;
    }
    switch (b->pick[5]) {
    case 0x5: case 0x7: return 56; case 0x8: return 51; case 0xA: return 50; case 0xB: return 52; case 0xC: return 57;
    default: return 0;
    }
}
/* [MM10] and to one MM10 weapon, by the same themes: Rolling Cutter or Silver Tomahawk -> Triple Blade (58); an MM6 Wind Storm
 * row Wheel Cutter (64), a Plant Barrier row Water Shield (59); then Super Arm or Knight Crush -> Rebound Striker (63), Ice Slasher ->
 * Chill Spike (60), or Water Shield where MM5's Water Wave is the pick too; Hyper Bomb -> Commando Bomb (61), Fire Storm ->
 * Solar Blaze (65), Thunder Beam -> Thunder Wool (62); no MM1 pick: Yamato -> Wheel Cutter, Blizzard -> Chill Spike,
 * Flame -> Solar Blaze, Centaur -> Thunder Wool. The chart: tools/crossover/mm10/MM10_WEAKNESS.md. */
static int pick10(const Weak *b)
{
    if (b->pick[0] == 43 || b->pick[5] == 0xB) return 58;
    switch (b->pick[5]) { case 0x6: return 64; case 0x9: return 59; default: break; }
    switch (b->pick[0]) {
    case 44: return 63; case 45: return b->pick[4] == 34 ? 59 : 60; case 46: return 61; case 47: return 65; case 48: return 62;
    default: break;
    }
    switch (b->pick[5]) {
    case 0x5: return 64; case 0x7: return 60; case 0x8: return 65; case 0xA: return 63; case 0xC: return 62;
    default: return 0;
    }
}
/* [MM7] and to one MM7 weapon, by the same themes: Hyper Bomb -> Danger Wrap (69); then an MM6 Wind Storm row Noise Crush (76: its waves go
 * through the air as the storm does), a Plant Barrier row Junk Shield (74); then Rolling Cutter -> Slash Claw (72), Super Arm -> Wild Coil (70),
 * Ice Slasher -> Freeze Cracker (71), Fire Storm -> Scorch Wheel (75), Thunder Beam -> Thunder Bolt (73); no MM1 pick: Yamato or Tomahawk ->
 * Slash Claw, Blizzard -> Freeze Cracker, Flame -> Scorch Wheel, Knight -> Wild Coil, Centaur -> Thunder Bolt.
 * The chart: tools/crossover/mm7/MM7_WEAKNESS.md. */
static int pick7(const Weak *b)
{
    if (b->pick[0] == 46) return 69;
    switch (b->pick[5]) { case 0x6: return 76; case 0x9: return 74; default: break; }
    switch (b->pick[0]) {
    case 43: return 72; case 44: return 70; case 45: return 71; case 47: return 75; case 48: return 73;
    default: break;
    }
    switch (b->pick[5]) {
    case 0x5: case 0xB: return 72; case 0x7: return 71; case 0x8: return 75; case 0xA: return 70; case 0xC: return 73;
    default: return 0;
    }
}
/* the row's pick for game g (1-7, 9, 10) */
static int pick_of(const Weak *b, int g) { return g == 7 ? pick7(b) : g == 10 ? pick10(b) : g == 9 ? pick9(b) : g >= 1 && g <= 6 ? b->pick[g - 1] : 0; }
static int own_game(int boss) { return boss < 32 ? 2 + boss / 8 : boss < MM6_WEAK_MM6 ? 1 : 6; }

int mm6_weak_pick(int boss, int g)
{
    return boss >= 0 && boss < MM6_WEAK_BOSSES ? pick_of(&k_weak[boss], g) : 0;
}

/* [MM9] besides MM9's own weapons (k_dmg9 below): the kind of weapon each is weak to in MM9. Concrete Man: bombs, drills and, as
 * concrete cracks in it, fire */
#define MM9_FIRST 76
static const Weak k_weak9[9] = {
    {{45,  2, 13, 24, 34, 0x6}, 4},   /* Magma    Ice Air Top Rain Water Wind (MM9: Tornado Blow; puts his fire out) */
    {{47,  1, 15, 26, 39, 0x8}, 4},   /* Hornet   Fire Atomic Spark Pharaoh Napalm Flame (MM9: Magma Bazooka) */
    {{44,  8, 12, 28, 35, 0xA}, 4},   /* Galaxy   Arm Crash Hard Dust Stone Knight (MM9: Concrete Shot) */
    {{48,  7, 15, 25, 33, 0xA}, 4},   /* Tornado  Thunder Metal Spark Drill Gravity Knight (MM9: Plug Ball) */
    {{46,  7, 10, 25, 33, 0xB}, 4},   /* Jewel    Bomb Metal Magnet Drill Gravity Tomahawk (MM9: Black Hole Bomb) */
    {{48,  5, 10, 29, 36, 0x5}, 4},   /* Splash   Thunder Quick Magnet Dive Gyro Yamato (MM9: Hornet Chaser) */
    {{44,  3, 12, 30, 37, 0x9}, 4},   /* Plug     Arm Leaf Hard Skull Star Plant (MM9: Jewel Satellite) */
    {{46,  8, 12, 25, 39, 0x8}, 3},   /* Concrete Bomb Crash Hard Drill Napalm Flame */
    {{44,  3, 12, 30, 37, 0x9}, 3},   /* Fake Man (special stage): as Plug Man (MM9: Jewel Satellite too) */
};
#define SPECIAL9 88                    /* MM6X_SPEC9 */
static int is_mm9(int stage) { return (stage >= MM9_FIRST && stage < MM9_FIRST + 8) || stage == SPECIAL9; }
/* [MM10] Its Robot Masters, themed on the one weapon each is weak to in MM10 (DOL $802EAEA0, [boss][weapon id - 1], 22 a boss, Blade
 * Man the second: MM10_WEAKNESS.md); as in MM10 nothing else is above the buster. `dmg` is at most the original's. */
#define MM10_FIRST 131                 /* MM6X_MM10_FIRST */
static const Weak k_weak10[8] = {
    {{46,  8, 12, 25, 39, 0x8}, 4},   /* Blade    Bomb Crash Hard Drill Napalm Flame (MM10: Commando Bomb 5) */
    {{48,  3, 15, 30, 38, 0xA}, 4},   /* Pump     Thunder Leaf Spark Skull Charge Knight (Thunder Wool 5) */
    {{47,  1, 15, 26, 39, 0x8}, 3},   /* Chill    Fire Atomic Spark Pharaoh Napalm Flame (Solar Blaze 3) */
    {{43,  5, 13, 27, 36, 0x5}, 3},   /* Commando Cutter Quick Top Ring Gyro Yamato (Wheel Cutter 4) */
    {{43,  5, 11, 27, 40, 0xA}, 4},   /* Sheep    Cutter Quick Gemini Ring Crystal Knight (Rebound Striker 3, more after each bounce; from 4 it breaks off his move) */
    {{43,  7, 16, 27, 36, 0xB}, 3},   /* Strike   Cutter Metal Shadow Ring Gyro Tomahawk (Triple Blade 4) */
    {{45,  4,  9, 24, 34, 0x7}, 4},   /* Nitro    Ice Bubble Needle Rain Water Blizzard (Chill Spike 5) */
    {{45,  4, 13, 24, 34, 0x7}, 4},   /* Solar    Ice Bubble Top Rain Water Blizzard (Water Shield 6) */
};
static int is_mm10(int stage) { return stage >= MM10_FIRST && stage < MM10_FIRST + (int)(sizeof k_weak10 / sizeof k_weak10[0]); }
/* [MM7] Its Robot Masters (stages 189 up), themed on what each is weak to in MM7. `dmg`: what that weapon does to them in Rockman 7 FC (k_dmg7),
 * at most 4 */
#define MM7_FIRST 189                  /* MM6X_MM7_FIRST */
static const Weak k_weak7[8] = {
    {{47,  1,  9, 26, 39, 0x8}, 4},   /* Burst    Fire Atomic Needle Pharaoh Napalm Flame (MM7: Scorch Wheel 4) */
    {{43,  7, 16, 27, 36, 0xB}, 4},   /* Spring   Cutter Metal Shadow Ring Gyro Tomahawk (Slash Claw 4; blades) */
    {{44,  3, 12, 30, 37, 0x9}, 4},   /* Freeze   Arm Leaf Hard Skull Star Plant (Junk Shield 4; shields and heavy things) */
    {{45,  4, 11, 24, 40, 0x7}, 4},   /* Slash    Ice Bubble Gemini Rain Crystal Blizzard (Freeze Cracker 6; cold) */
    {{46,  8, 10, 29, 39, 0x6}, 4},   /* Cloud    Bomb Crash Magnet Dive Napalm Wind (Danger Wrap 4; what bursts, or gets up to him) */
    {{48,  7, 15, 26, 33, 0xC}, 4},   /* Junk     Thunder Metal Spark Pharaoh Gravity Centaur (Thunder Bolt 4; current in scrap iron) */
    {{44,  2, 13, 24, 36, 0x6}, 3},   /* Turbo    Arm Air Top Rain Gyro Wind (Noise Crush 3; the Super Arm 2 there) */
    {{44,  5, 14, 26, 38, 0xA}, 3},   /* Shade    Arm Quick Snake Pharaoh Charge Knight (Wild Coil 3; the Super Arm 4 there) */
};
static int is_mm7(int stage) { return stage >= MM7_FIRST && stage < MM7_FIRST + (int)(sizeof k_weak7 / sizeof k_weak7[0]); }
static int row9(int stage) { return stage == SPECIAL9 ? 8 : stage - MM9_FIRST; }

/* [MM7] The bosses of its castle (C7_* in mm6_weak.h), the same idea: themed on what each is weak to in Rockman 7 FC (its classes' Damage), in k_dmg: {the lesser
 * hit, the full one} of each MM7 weapon, 0 = it bounces off. `dmg` is at most the best of those. */
static const struct { Weak w; uint8_t dmg7[8][2]; } k_castle7[C7_BOSSES] = {
    /*                                                          Danger  Coil    Cracker Claw    Bolt    Junk    Wheel   Noise */
    [C7_FORTE]   = {{{44,  8, 12, 28, 35, 0xA}, 3}, {{2, 2}, {1, 2}, {1, 2}, {1, 1}, {2, 2}, {1, 1}, {2, 2}, {2, 2}}},
    [C7_GUTS]    = {{{43,  7, 16, 27, 36, 0xB}, 2}, {{0, 0}, {0, 0}, {0, 0}, {2, 2}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}},   /* (his rock, sent back by Slash Claw or Noise Crush, takes 4: mm6_b7_guts.h) */
    [C7_SUPER]   = {{{44,  3, 12, 30, 37, 0x9}, 2}, {{2, 2}, {1, 2}, {1, 2}, {1, 1}, {2, 2}, {1, 1}, {2, 2}, {2, 2}}},   /* (as Freeze Man; the Super Arm 4 there) */
    [C7_KAME]    = {{{46,  8, 14, 26, 38, 0xA}, 3}, {{1, 1}, {2, 3}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}},   /* (what bounces, bursts or runs along the ground; Wild Coil 3) */
    [C7_NED]     = {{{43,  7, 16, 27, 36, 0xB}, 3}, {{0, 0}, {0, 0}, {0, 0}, {3, 3}, {0, 0}, {2, 2}, {0, 0}, {2, 4}}},   /* ($4BB3F8: the Slash Claw 3; blades) */
    [C7_MACHINE] = {{{48,  7, 15, 26, 33, 0xC}, 2}, {{0, 0}, {0, 0}, {1, 1}, {0, 0}, {2, 2}, {0, 0}, {2, 2}, {0, 0}}},   /* (current and heat; as Junk Man's) */
    [C7_CAPSULE] = {{{44,  5, 14, 26, 38, 0xA}, 2}, {{0, 0}, {1, 2}, {1, 1}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}},   /* (what jumps up to it; as Shade Man's) */
};
static const uint8_t k_full7[8] = {0, 3, 2, 0, 3, 0, 0, 4};   /* the power that is the full hit (mm6_wpn7.c) */
int mm6_weak_castle7_pick(int boss, int g) { return boss >= 0 && boss < C7_BOSSES ? pick_of(&k_castle7[boss].w, g) : 0; }
int mm6_weak_castle7_dmg(int boss, uint8_t v)
{
    const int w = v >> 4, k = mm6_weapons_selected();
    if (boss < 0 || boss >= C7_BOSSES || !v || v == 0x20 || v == 0x30 || v == 0x40) return -1;
    const Weak *b = &k_castle7[boss].w;
    if (v == 0x14) return 2;
    if (w == 1) return (v & 0x0F) >= 3 ? 3 : 1;          /* the buster, a full charge */
    if (w == 0xE && game_of(k) == 7) { const int i = k - MM6_WEAPONS_MM7_FIRST; return k_castle7[boss].dmg7[i][(v & 0x0F) >= k_full7[i]]; }
    if (w == 0xE) return pick_of(b, game_of(k)) == k ? b->dmg : 1;
    if (w >= 5 && w <= 0xC && b->pick[5] == w) return b->dmg;
    return w == 0x9 || w == 0xC ? 0 : 1;                 /* (Plant Barrier, Centaur Flash: as with the Robot Masters) */
}

int mm6_weak_hit(int stage, uint8_t v)
{
    if (stage < 0 || (stage >= MM6_WEAK_MM6 && !is_mm9(stage) && !is_mm10(stage) && !is_mm7(stage))) return -1;
    const Weak *b = is_mm7(stage) ? &k_weak7[stage - MM7_FIRST] : is_mm10(stage) ? &k_weak10[stage - MM10_FIRST] : is_mm9(stage) ? &k_weak9[row9(stage)] : &k_weak[stage];
    int w = v >> 4, own = is_mm7(stage) ? 7 : is_mm10(stage) ? 10 : is_mm9(stage) ? 9 : own_game(stage);
    if (w == 0xE && is_mm9(stage) && mm6_weapons_selected() >= 50 && mm6_weapons_selected() <= 57) {   /* MM9's own weapon: MM9's table ($80274588), by stage slot and weapon - 50 */
        static const uint8_t k_dmg9[9][8] = {
            /*            Concrete Magma Hornet Hole Tornado Jewel Trident Plug */
            /* Magma   */ {1, 1, 1, 1, 6, 1, 1, 1}, /* Hornet   */ {1, 2, 1, 1, 1, 1, 1, 1},
            /* Galaxy  */ {4, 1, 1, 1, 1, 1, 1, 1}, /* Tornado  */ {1, 1, 1, 1, 1, 1, 1, 3},
            /* Jewel   */ {1, 1, 1, 5, 1, 2, 1, 1}, /* Splash   */ {1, 1, 4, 1, 1, 1, 2, 1},
            /* Plug    */ {1, 1, 1, 1, 1, 4, 1, 1}, /* Concrete */ {1, 1, 1, 1, 1, 1, 3, 1},
            /* Fake Man */ {1, 1, 1, 1, 1, 3, 1, 1}};
        int k = mm6_weapons_selected(), d = k <= 57 ? k_dmg9[row9(stage)][k - 50] : 1;
        return k == 51 && d == 2 && (v & 0x0F) >= 3 ? 4 : d;   /* Hornet Man: the charged bazooka 4 */
    }
    if (w == 0xE && is_mm10(stage) && game_of(mm6_weapons_selected()) == 10) {   /* MM10's own weapon: MM10's table ($802EAEA0), by stage slot and weapon - 58 */
        static const uint8_t k_dmg10[8][11] = {   /* (the last three: the DLC's, 66-68) */
            /*              Blade Shield Spike Bomb Wool Striker Wheel Blaze, Mirror Screw Cracker (Spike: its ice, Bomb: its blast, Wool: its lightning) */
            /* Blade    */ {1, 1, 1, 5, 1, 1, 1, 1, 1, 1, 1}, /* Pump     */ {1, 1, 1, 2, 5, 1, 1, 1, 2, 2, 1},
            /* Chill    */ {1, 1, 1, 1, 1, 1, 1, 3, 1, 2, 1}, /* Commando */ {1, 1, 1, 1, 1, 1, 4, 1, 1, 1, 1},
            /* Sheep    */ {1, 1, 1, 1, 1, 3, 1, 1, 1, 1, 1}, /* Strike   */ {4, 1, 1, 1, 1, 1, 2, 1, 2, 1, 1},
            /* Nitro    */ {1, 1, 5, 2, 2, 1, 1, 1, 1, 1, 1}, /* Solar    */ {1, 6, 1, 1, 1, 1, 1, 1, 4, 1, 1}};
        const int s10 = stage - MM10_FIRST, k = mm6_weapons_selected() - 58, p = v & 0x0F;
        if ((k == 2 && p < 3) || (k == 4 && p < 4)) return 1;      /* the flying spike, the cloud */
        if (k == 3 && p < 4) return s10 == 0 ? 2 : 1;              /* the bomb itself */
        return k_dmg10[s10][k] + (k == 5 && s10 == 4 && p > 2 ? p - 2 : 0);   /* Sheep Man: 1 more a bounce ($80058374) */
    }
    if (w == 0xE && is_mm7(stage) && game_of(mm6_weapons_selected()) == 7) {   /* MM7's own weapon: Rockman 7 FC's table, by stage slot and weapon - 69 */
        static const uint8_t k_dmg7[8][8][2] = {               /* {the lesser hit, the full one}; 0: it bounces off */
            /*            Danger  Coil    Cracker Claw    Bolt    Junk    Wheel   Noise (Coil and Noise: charged, Cracker: a splinter, Bolt: a half) */
            /* Burst  */ {{0, 0}, {1, 1}, {3, 4}, {1, 1}, {1, 1}, {1, 1}, {4, 4}, {1, 2}},
            /* Spring */ {{1, 1}, {0, 0}, {1, 1}, {4, 4}, {0, 0}, {1, 1}, {1, 1}, {1, 2}},
            /* Freeze */ {{1, 1}, {1, 1}, {0, 0}, {1, 1}, {1, 1}, {4, 4}, {3, 3}, {1, 2}},
            /* Slash  */ {{0, 0}, {1, 1}, {4, 6}, {1, 1}, {1, 1}, {1, 1}, {4, 4}, {1, 2}},
            /* Cloud  */ {{4, 4}, {1, 1}, {1, 1}, {1, 1}, {2, 2}, {1, 1}, {1, 1}, {1, 2}},
            /* Junk   */ {{1, 1}, {1, 1}, {1, 1}, {2, 2}, {4, 4}, {1, 1}, {0, 0}, {1, 2}},
            /* Turbo  */ {{1, 1}, {1, 1}, {1, 1}, {1, 1}, {0, 0}, {1, 1}, {0, 0}, {3, 6}},
            /* Shade  */ {{1, 1}, {3, 6}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {0, 0}}};
        const int k = mm6_weapons_selected() - MM6_WEAPONS_MM7_FIRST;
        return k_dmg7[stage - MM7_FIRST][k][(v & 0x0F) >= k_full7[k]];
    }
    if (w == 0xE) {
        int k = mm6_weapons_selected(), g = game_of(k);
        return g && g != own && pick_of(b, g) == k ? b->dmg : -1;
    }
    return w >= 5 && w <= 0xC && b->pick[5] == w ? b->dmg : -1;
}

uint8_t mm6_weak_mm6_entry(int row, int k)
{
    if (row < 0 || row > 7) return 0xE1;
    const Weak *b = &k_weak[MM6_WEAK_MM6 + row];
    int g = game_of(k);
    return (uint8_t)(0xE0 | (g && pick_of(b, g) == k ? b->dmg : 1));
}

int mm6_weak_time_drain(int stage)
{
    if (stage < 0 || stage >= MM6_WEAK_MM6 || k_weak[stage].pick[1] != 6) return 0;
    return own_game(stage) == 2 ? 30 : 60;
}

int mm6_weak_flash_freezes(int stage)
{
    return stage >= 0 && stage < MM6_WEAK_MM6 && own_game(stage) != 4 && k_weak[stage].pick[3] == 23;
}

/* [A] MM2's Wily Castle bosses (boss_id 8-13: Mecha Dragon, Picopico-kun, Guts-Dozer, Boobeam
 * Trap, Wily Machine 2, Alien), the same idea: the MM2 column is the original (MM2's own tables,
 * read at run time, keep their damage: mm6_boss2w.c b2w_hits / b2w_part_themed), the other five
 * are themed on what the boss is and on that original. `dmg` is the chart's themed damage to the
 * boss bar; mm6_boss2w.c keeps it above the buster and below the boss's best MM2 entry. */
static const Weak k_fort[6] = {
    {{45,  1, 13, 24, 34, 0x7}, 3},   /* Mecha Dragon  Ice *Atomic Top Rain Water Blizzard (fire breather) */
    {{46,  1, 12, 25, 35, 0xA}, 0},   /* Picopico-kun  Bomb *Atomic/Bubble Hard Drill Stone Knight (blocks: hits, b2w_part_themed) */
    {{46,  1, 10, 25, 39, 0x5}, 4},   /* Guts-Dozer    Bomb *Atomic Magnet Drill Napalm Yamato (tank) */
    {{46,  8, 14, 25, 39, 0xA}, 0},   /* Boobeam Trap  Bomb *Crash Snake Drill Napalm Knight (turrets in a wall: hits) */
    {{48,  1, 15, 26, 39, 0x8}, 4},   /* Wily Machine  Thunder *Atomic Spark Pharaoh Napalm Flame (machine) */
    {{45,  4, 11, 24, 40, 0x7}, 1},   /* Alien         Ice *Bubble Gemini Rain Crystal Blizzard (hologram) */
};
int mm6_weak_fortress_pick(int boss_id, int g)
{
    return boss_id >= 8 && boss_id <= 13 ? pick_of(&k_fort[boss_id - 8], g) : 0;
}
int mm6_weak_fortress_dmg(int boss_id) { return boss_id >= 8 && boss_id <= 13 ? k_fort[boss_id - 8].dmg : 0; }
int mm6_weak_fortress_hit(int boss_id, uint8_t v)
{
    if (boss_id < 8 || boss_id > 13) return 0;
    const Weak *b = &k_fort[boss_id - 8];
    int w = v >> 4;
    if (w == 0xE) {
        int k = mm6_weapons_selected(), g = game_of(k);
        /* Boobeam Trap: every explosive weapon (user, 2026-12-15): MM4's Dive Missile (29) as
         * well as the chart's Drill Bomb; Hyper Bomb, Crash Bomber, Napalm Bomb are its picks */
        if (boss_id == 11 && k == 29) return 1;
        return g && g != 2 && pick_of(b, g) == k;
    }
    return w >= 5 && w <= 0xC && b->pick[5] == w;
}

/* [W3a] Mega Man 3's endgame bosses (mm6_boss3w.h B3W_*: 0-7 the Doc Robots by MM3 type - $68, rows for
 * D3 to fill; 8-13 the castle), the same idea as MM2's castle: the MM3 column is the original (MM3's
 * bank $0A rows, read at run time, keep their damage: mm6_boss3w.c b3w_shot_dmg), the other five are
 * themed picks (MM3_ENDGAME_BOSSES.md 6.1, pending the user's approval); `dmg` is kept above the
 * routine's buster entry and below its best MM3 entry. Kamegoro's picks act on the turtles (hp 3:
 * one hit), as Picopico-kun's on its robots. */
static const Weak k_mm3x[14] = {
    /* [D3] Doc Robots (by MM3 type - $68): the mimicked MM2 Robot Master's row, MM3 column = the Doc's best
     * MM3 weapon (MM3's rows, kept), MM2 column = that master's own MM2 weakness; no Time / Flash Stopper
     * (Doc Quick: Crash Bomber and Dive Missile instead) */
    [0]  = {{43,  7,  9, 25, 35, 0x5}, 3},   /* Doc Flash   Cutter Metal *Needle/Gemini Drill Stone Yamato */
    [1]  = {{48,  7, 15, 27, 36, 0xB}, 3},   /* Doc Bubble  Thunder Metal *Spark/Shadow Ring Gyro Tomahawk */
    [2]  = {{45,  8, 11, 29, 33, 0xC}, 3},   /* Doc Quick   Ice Crash *Gemini/Snake Dive Gravity Centaur */
    [3]  = {{47,  1,  9, 26, 39, 0x8}, 3},   /* Doc Wood    Fire Atomic *Needle/Snake Pharaoh Napalm Flame */
    [4]  = {{43,  2, 12, 24, 36, 0x6}, 4},   /* Doc Crash   Cutter Air *Hard Rain Gyro Wind */
    [5]  = {{44,  3, 10, 30, 37, 0x9}, 3},   /* Doc Air     Arm Leaf *Magnet/Spark Skull Star Plant */
    [6]  = {{43,  7, 10, 28, 33, 0xA}, 3},   /* Doc Metal   Cutter Metal *Magnet/Hard Dust Gravity Knight */
    [7]  = {{45,  4, 13, 24, 34, 0x7}, 4},   /* Doc Heat    Ice Bubble *Top Rain Water Blizzard */
    [8]  = {{48,  8, 12, 25, 35, 0xA}, 3},   /* Kamegoro Maker   Thunder Crash *Hard/Top/Snake Drill Stone Knight (turtles in water) */
    [9]  = {{48,  8, 12, 28, 35, 0xA}, 3},   /* Yellow Devil MK-II Thunder Crash *Hard Dust Stone Knight (blocks) */
    [10] = {{48,  5, 13, 29, 40, 0xC}, 4},   /* Holograph        Thunder Quick *Top/Snake Dive Crystal Centaur (copies) */
    [11] = {{48,  1, 12, 26, 39, 0x8}, 4},   /* Wily Machine 3   Thunder Atomic *Hard Pharaoh Napalm Flame */
    [12] = {{44,  8, 12, 25, 35, 0xA}, 2},   /* Gamma phase 1    Arm Crash *Hard Drill Stone Knight */
    [13] = {{43,  3, 13, 30, 37, 0x9}, 1},   /* Gamma phase 2    Cutter Leaf *Top/Snake Skull Star Plant (contact; Charge Kick cannot reach the head) */
};
int mm6_weak_mm3x_pick(int boss, int g)
{
    return boss >= 0 && boss < 14 ? pick_of(&k_mm3x[boss], g) : 0;
}
int mm6_weak_mm3x_dmg(int boss) { return boss >= 0 && boss < 14 ? k_mm3x[boss].dmg : 0; }
int mm6_weak_mm3x_hit(int boss, uint8_t v)
{
    if (boss < 0 || boss >= 14) return 0;
    const Weak *b = &k_mm3x[boss];
    int w = v >> 4;
    if (w == 0xE) {
        int k = mm6_weapons_selected(), g = game_of(k);
        return g && g != 3 && pick_of(b, g) == k;
    }
    return w >= 5 && w <= 0xC && b->pick[5] == w;
}

/* [K4a] Mega Man 4's endgame bosses (mm6_boss4w.h B4W_*: 0 Mothraya, 1 Square Machine, 2 Cockroach Twin,
 * 3 Cossack Catcher, 4 Metall Daddy, 5 Tako Trash, 6 / 7 Wily Machine 4 phase 1 / 2, 8 Wily Capsule), the
 * same idea as MM3's castle: the MM4 column is the first bold (best) MM4 weapon; every MM4 weapon keeps
 * MM4's own damage (bank ($20|w) $B700 rows, read at run time: mm6_boss4w.c b4w_shot_dmg). The other five
 * are themed picks (MM4_ENDGAME_BOSSES.md 6.1, approved by the user 2026-12-12); `dmg` is kept above the
 * target's buster entry and below its best MM4 entry (b4w_shot_dmg). Each boss worker checks its row
 * reaches the weak point in the room and reports a swap. */
static const Weak k_mm4x[9] = {
    [0] = {{48, 7, 16, 27, 36, 0xB}, 3},   /* Mothraya         Thunder Metal Shadow *Ring Gyro Tomahawk */
    [1] = {{46, 8, 12, 28, 35, 0xA}, 3},   /* Square Machine   Bomb Crash Hard *Dust Stone Knight */
    [2] = {{48, 7, 14, 27, 40, 0xB}, 2},   /* Cockroach Twin   Thunder Metal Snake *Ring/Drill Crystal Tomahawk */
    [3] = {{48, 7, 10, 28, 35, 0xA}, 2},   /* Cossack Catcher  Thunder Metal Magnet *Dust Stone Knight */
    [4] = {{46, 8, 12, 27, 35, 0x5}, 2},   /* Metall Daddy     Bomb Crash Hard *Ring/Dust Stone Yamato */
    [5] = {{48, 7, 15, 27, 36, 0xB}, 3},   /* Tako Trash       Thunder Metal Spark *Ring Gyro Tomahawk */
    [6] = {{48, 5, 16, 27, 36, 0xB}, 2},   /* Wily Machine 4-1 Thunder Quick Shadow *Ring Gyro Tomahawk */
    [7] = {{46, 8, 10, 25, 35, 0xA}, 3},   /* Wily Machine 4-2 Bomb Crash Magnet *Drill Stone Knight */
    [8] = {{48, 1, 11, 26, 40, 0xC}, 1},   /* Wily Capsule     Thunder Atomic Gemini *Pharaoh Crystal Centaur */
};
int mm6_weak_mm4x_pick(int boss, int g)
{
    return boss >= 0 && boss < 9 ? pick_of(&k_mm4x[boss], g) : 0;
}
int mm6_weak_mm4x_dmg(int boss) { return boss >= 0 && boss < 9 ? k_mm4x[boss].dmg : 0; }
int mm6_weak_mm4x_hit(int boss, uint8_t v)
{
    if (boss < 0 || boss >= 9) return 0;
    const Weak *b = &k_mm4x[boss];
    int w = v >> 4;
    if (w == 0xE) {
        int k = mm6_weapons_selected(), g = game_of(k);
        return g && g != 4 && pick_of(b, g) == k;
    }
    return w >= 5 && w <= 0xC && b->pick[5] == w;
}

/* [B1a] Mega Man 1's Wily castle bosses (mm6_boss1w.h B1W_*: 0 Yellow Devil, 1 Copy Robot, 2 CWU-01P's
 * bubbles, 3 / 4 Wily Machine 1 phase 1 / 2), the same idea as MM4's castle: the MM1 column is the first bold
 * (best) MM1 weapon (0 = none: phase 2's row is flat); every MM1 weapon keeps MM1's own damage (F:$FDEE +
 * mode * 8 rows, CWU's bubbles the type-$3A enemy rows, read at run time: mm6_boss1w.c b1w_shot_dmg /
 * b1w_enemy_dmg). The other five are themed picks (MM1_WILY_BOSSES.md 6.1, approved by the user 2026-12-12,
 * with 2 for the Wily Machine phase-2 picks); `dmg` is kept above the target's buster entry and below its best
 * MM1 entry (phase 2: the user's exception, 2). Each boss worker checks its row reaches the weak point. */
static const Weak k_mm1x[5] = {
    [0] = {{48, 8, 12, 28, 35, 0xA}, 3},   /* Yellow Devil    *Thunder Crash Hard Dust Stone Knight (blocks; eye) */
    [1] = {{46, 5, 14, 29, 40, 0xC}, 2},   /* Copy Robot      *Bomb/Fire/Thunder Quick Snake Dive Crystal Centaur */
    [2] = {{44, 7,  9, 27, 36, 0x5}, 10},  /* CWU-01P bubble  *Arm Metal Needle Ring Gyro Yamato (sharp things) */
    [3] = {{47, 1, 15, 26, 35, 0x8}, 3},   /* Wily Machine 1-1 *Fire Atomic Spark Pharaoh Stone Flame */
    [4] = {{ 0, 7, 10, 29, 36, 0xA}, 2},   /* Wily Machine 1-2 (flat) Metal Magnet Dive Gyro Knight */
};
int mm6_weak_mm1x_pick(int boss, int g)
{
    return boss >= 0 && boss < 5 ? pick_of(&k_mm1x[boss], g) : 0;
}
int mm6_weak_mm1x_dmg(int boss) { return boss >= 0 && boss < 5 ? k_mm1x[boss].dmg : 0; }
int mm6_weak_mm1x_hit(int boss, uint8_t v)
{
    if (boss < 0 || boss >= 5) return 0;
    const Weak *b = &k_mm1x[boss];
    int w = v >> 4;
    if (w == 0xE) {
        int k = mm6_weapons_selected(), g = game_of(k);
        return g && g != 1 && pick_of(b, g) == k;
    }
    return w >= 5 && w <= 0xC && b->pick[5] == w;
}

/* [D5a] Mega Man 5's endgame bosses (mm6_boss5w.h B5W_*: 0-3 Dark Man 1-4, 4 Big Pets, 5 Circring Q9, 6 Wily
 * Press, 7 Wily Machine 5, 8 Wily Capsule), the same idea as MM4's castle: the MM5 column is the first bold
 * (best) MM5 weapon (Beat 42 / Super Arrow 41 are MM5 weapons too); every MM5 weapon keeps MM5's own damage
 * (bank w $A800 rows, Beat bank $0C, read at run time: mm6_boss5w.c b5w_shot_dmg). The other five are themed
 * picks (MM5_ENDGAME_BOSSES.md 6.1, approved by the user 2026-12-17); `dmg` is kept above the target's buster
 * entry and below its best MM5 entry (the capsule: no room, so it equals the best, 2). Each boss worker checks
 * its row reaches the weak point in the room and reports a swap. */
static const Weak k_mm5x[9] = {
    [0] = {{45, 4, 11, 24, 34, 0x7}, 2},   /* Dark Man 1     Ice Bubble Gemini Rain *Water/Beat Blizzard */
    [1] = {{47, 7, 10, 29, 42, 0xB}, 2},   /* Dark Man 2     Fire Metal Magnet Dive *Beat Tomahawk ([final] Fire Storm for Hyper Bomb: its fuse rarely met him, the user asked for a reliable pick) */
    [2] = {{43, 2, 16, 27, 42, 0x6}, 2},   /* Dark Man 3     Cutter Air Shadow Ring *Beat Wind */
    [3] = {{46, 8, 12, 28, 42, 0xA}, 2},   /* Dark Man 4     Bomb Crash Hard Dust *Beat Knight */
    [4] = {{48, 7, 11, 26, 40, 0xC}, 3},   /* Big Pets       Thunder Metal Gemini Pharaoh *Crystal Centaur */
    [5] = {{43, 2, 10, 27, 36, 0xB}, 3},   /* Circring Q9    Cutter Air Magnet Ring *Gyro Tomahawk */
    [6] = {{48, 7, 10, 26, 37, 0xB}, 3},   /* Wily Press     Thunder Metal Magnet Pharaoh *Star Tomahawk ([G3] Magnet for Hard Knuckle: the fist never reached the head) */
    [7] = {{43, 7,  9, 29, 41, 0x5}, 3},   /* Wily Machine 5 Cutter Metal Needle Dive *Arrow Yamato */
    [8] = {{48, 7, 10, 29, 42, 0xC}, 2},   /* Wily Capsule   Thunder Metal Magnet Dive *Beat Centaur */
};
int mm6_weak_mm5x_pick(int boss, int g)
{
    return boss >= 0 && boss < 9 ? pick_of(&k_mm5x[boss], g) : 0;
}
int mm6_weak_mm5x_dmg(int boss) { return boss >= 0 && boss < 9 ? k_mm5x[boss].dmg : 0; }
int mm6_weak_mm5x_hit(int boss, uint8_t v)
{
    if (boss < 0 || boss >= 9) return 0;
    const Weak *b = &k_mm5x[boss];
    int w = v >> 4;
    if (w == 0xE) {
        int k = mm6_weapons_selected(), g = game_of(k);
        return g && g != 5 && pick_of(b, g) == k;
    }
    return w >= 5 && w <= 0xC && b->pick[5] == w;
}

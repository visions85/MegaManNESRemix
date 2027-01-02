/* [MM9] Objects of the Mega Man 9 stages (crossover 76-83). So far Concrete Man's: moving blocks, items, enemies and boss.
 *
 * The data: three more of the player's own MM9 (WiiWare, USA) files, beside the stage files, checked by FNV.
 * Only ids, offsets and numbers are in this source. All big-endian:
 * - wsc_nrm.bin, part = stage number (st01 = 1): u32 spawn count, u32 offset of the spawns, u32 their end, ...;
 *   at 16 the 12-byte types (u32 type id first); a spawn is four u16: 0, x, y (stage px), type index;
 * - obj_dat.bin, part = sprite set: u32 offset of the layouts and of the motions, both from the part's start + 4.
 *   Layouts: per frame u16 offset (from the layouts), u8 sprites, u8 0; a sprite is u16 tile, u8 size (bits 3-4
 *   the width, 0-1 the height: 8 << n px; bit 7 flipped in x, bit 6 in y), u8 attribute (0), s8 x, s8 y of its top left from the object, the front one first.
 *   Motions: per motion u16 offset, u8 0, u8 last step; a step is u8 frame, u8 ticks;
 * - obj_fnt.bin, part = sprite set: 20-byte header (u16 at 4 = tile bytes / 8), 4bpp tiles, one palette (RGB 5-5-5, a 0 bit below).
 *   Its 16 colours are four groups of three (1-3, 5-7, 9-11, 13-15; k_type.row: the sprite colour row of each).
 * MM9's stage rooms are 14 rows, MM6's pages 15: a room sits one row down (mm6_crossover9.c), so do its objects.
 *
 * Moving blocks (type ids $01050400 UP_BLOCK, $01050401 DOWN_BLOCK; DOL: definition $8027F888, states $800CBCB8 /
 * $800CBE84, sprite sets $19 / $1A): solid, still until stood on; then the block dips 3 px for 8 frames, snaps
 * back and leaves upwards / downwards at 1.5 px/f, +$20/256 a frame up to $5C0/256, through the terrain, and is
 * gone 8 px outside the view (MM6 spawns it again when its place scrolls back in). The light blinks while it waits
 * and while it moves (frames 0 and 1, 8 ticks each), not while it dips. MM9 sets the block 1 px lower than its
 * placement; MM6 draws every sprite 1 px low, so that is left out. MM9's sounds ($38 / $39) are not here yet.
 * State: phase (below), timer = the dip, aux = the light's tick, vy; all in the object's RAM. */
#include "mm6_cheats.h"
#include "mm6_edge.h"
#include "mm6_words.h"
#include "mm6_proto.h"
#include "mm6_versions.h"
#include "cyc_core.h"
#include "cyc_render.h"
#include "mm6_coop.h"
#include "mm6_net.h"
#include "mod_function_hooks.h"
#include "mm6_tall.h"
#include "mm6_enemies9x.h"
#include "mm6_wget.h"
#include "mm6_post.h"
#include "mm6_rm7fc.h"
#include "mm6_lang.h"
#include "mm6_wide.h"
#include "mm6_bass.h"
#include "mm6_crossover.h"
#include "mm6_crossover9.h"
#include "mm6_music9.h"
#include "mm6_music10.h"   /* [MM10] */
#include "mm6_music7.h"    /* [MM7] */
#include "mm6_select.h"
#include "mm6_boss2w.h"
#include "mm6_wily9.h"
#include "mm6_wily10.h"
#include "mm6_wily7.h"
#include "mm6_wily9h.h"
#include "mm6_wily10.h"
#include "mm6_boss4w.h"
#include "mm6_weak.h"
#include "mm6_boss5w.h"
#include "mm6_shop.h"
#include "mm6_weapons.h"
#include "mm6_wpose.h"
#include "mm6_endnes.h"
#include "mm6_tanks.h"
#include "mm6_keep.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NST (MM6X_X9_MM7 + MM6X_MM7_STAGES)              /* [MM10] its stages after MM9's (mm6_crossover9.c's numbers) */
_Static_assert(MM6X_X9_MM10 == MM6X_MM9_STAGES, "MM10 after MM9");
/* [MM10] Its object files have MM9's format; its type ids reuse MM9's numbers for other things, so here they are
 * id | $40000000 (M10), which no MM9 id is. While s_g10 is set, part() reads MM10's files. */
#define M10(id) ((uint32_t)(id) | 0x40000000u)
static int id10(uint32_t id) { return (id & 0xC0000000u) == 0x40000000u; }
static int is10(int s) { return s >= MM6X_X9_MM10 && s < MM6X_X9_MM7; }
#define M7(id) ((uint32_t)(id) | 0xE0000000u)            /* [MM7] its kinds' ids (mm6_e7.h) */
static int is7(int s) { return s >= MM6X_X9_MM7; }        /* [MM7] (mm6_e7.h) */
static int s_g10;
enum { SPECIAL = 12, FAKE_SET = 0x182, FAKE_SHOT = 21 };                 /* MM6X_SPEC9 */
enum { T_UP = 1, T_DOWN, T_GAB, T_SPIDER, T_CANNON_L, T_CANNON_R, T_JUMP, T_HOLE, T_BARD, T_ELE, T_ELE_B, T_CONC, T_MAGMA, T_HORNET, T_GALAXY, T_TORNADO, T_JEWEL, T_SPLASH, T_PLUG, T_DRAGON, T_STONE,
       T_BUWN0, T_BUWN1, T_BUWN2, T_BUWN3, T_WARP, T_SWING, T_MOVE, T_ROLL, T_BUB_A, T_BUB_B, T_BUB_G, T_LAVA, T_HORN, T_UTU, T_PIERO,
       T_MET, T_SHIELD, T_TELLY, T_DISC, T_WELDER, T_JOE, T_WALLC, T_SHADOW, T_NINJA, T_OCTOPUS,
       T_MINE, T_SCISSORS, T_BIGEYE, T_JET, T_EYE, T_EYE_Y, T_SAUCER, T_BALLOON, T_BOMBPOT, T_UMBRELLA, T_PLANT, T_PLANTC, T_FISH, T_PLASMA,
       T_WHEEL, T_TOTEM, T_TOTEM_G,
       T_POLICE, T_POLICE_G, T_PROP, T_BRICK, T_PAINTER, T_BEAM, T_FLOW, T_MET_UP, T_PUSHER, T_SHARK, T_TWIN, T_GATE, T_WILY, T_FAKE,
       T_SPRING10, T_AXE10, T_PROP10, T_SPIDER10, T_SPIDER10L, T_CANNON10, T_FORT10, T_SEESAW10, T_BLADE10, T_CBLOCK10, T_WAVE10, T_WAVE10L,   /* [MM10] (mm6_blade10x.h) */
#define E10_ENUM
#include "mm6_e10_all.h"
#undef E10_ENUM
#define B10_ENUM
#include "mm6_b10_all.h"
#undef B10_ENUM
       T_FIRE10P,                                        /* (mm6_e10_mini.h; last, so that the others keep their numbers in saved states) */
       T_LAST10,
       T_FIRST7 = 0x100,                                 /* [MM7] past the items, whose numbers end at 0xEF */
#define E7_ENUM
#include "mm6_e7.h"
#undef E7_ENUM
       T_LAST7 };
_Static_assert(T_LAST10 < 0xE0, "kind numbers run into the items (T_ITEM)");   /* our kind numbers (Mm2Kind.type) */
enum { MAXK = 1024, MAXF = 16384, MAXS = 196608, MAXT = 4096,   /* [E10] (were 512, 6144, 65536), [MM7] its castle (12288, 131072) */   /* [E9] (were 192, 2048: Endless Attack has 42 stages more) */
        MAXO = 128, MAXR = 48, MAXC = 32512, MAXID = 256, MAXV = 3584, MAXMATE = 48 };
/* w, h: the box both ways (MM6 has one, centred on the object; MM9 a hurt and an attack box with offsets): cy moves
 * the object from MM9's origin to the box's centre. free: frames (projectiles, effects) drawn from their own origin.
 * row[g]: the sprite colour row of colours 4g+1 .. 4g+3 (2 / 3: the room's, 1: MM6's own black / white / skin, | OWN:
 * this kind's colours decide it; else it takes what the room has there; 1 | WISH: row 2 or 3 in its own colours while nothing in view
 * needs that row (wish_colours), else row 1: orange and yellow are skin). shot: frames drawn with row 1 only.
 * xset / xframe: one more frame, of another set (the common bullet). */
enum { OWN = 0x80, WISH = 0x40 };
static const struct {
    uint32_t id; uint16_t type; uint8_t w, h; uint16_t set; const char *name;
    uint8_t hp, contact; int8_t cy; uint8_t row[4]; uint32_t free, shot; int16_t xset; uint8_t xframe, pal;   /* pal: which of its set's palettes */
} k_type[] = {
    {0x01050400u, T_UP, 32, 16, 0x19, "MM9 up block", 0x7F, 0, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {0x01050401u, T_DOWN, 32, 16, 0x1A, "MM9 down block", 0x7F, 0, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {0x01020200u, T_GAB, 16, 8, 0x05, "MM9 Gabyoall", 1, 3, -2, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {0x01020e00u, T_SPIDER, 28, 15, 0x13, "MM9 spider robot", 2, 3, -4, {2 | OWN, 0, 0, 0}, 0x3E000, 0, -1, 0},
    {0x01021000u, T_CANNON_L, 28, 18, 0x15, "MM9 cannon (left)", 6, 3, -8, {0, 0, 3 | OWN, 1 | WISH}, 0x100, 0x100, -1, 0},
    {0x01021001u, T_CANNON_R, 28, 18, 0x15, "MM9 cannon (right)", 6, 3, -8, {0, 0, 3 | OWN, 1 | WISH}, 0x100, 0x100, -1, 0},
    {0x01021500u, T_JUMP, 10, 34, 0x21, "MM9 jumping robot", 6, 4, -17, {0, 0, 3 | OWN, 2}, 0x20, 0, -1, 0},
    {0x01021600u, T_HOLE, 15, 15, 0x22, "MM9 pit robot", 1, 3, 0, {0, 0, 3, 0}, 0, 0, 0, 25},
    {0x01022a00u, T_BARD, 14, 14, 0x61, "MM9 bird", 1, 4, 0, {0, 0, 1 | WISH, 2 | OWN}, 0, 0, -1, 0},
    {0x01022600u, T_ELE, 64, 56, 0x46, "MM9 elephant", 15, 5, -29, {0, 1, 3 | OWN, 2}, 0, 0, -1, 0},
    {0x01022601u, T_ELE_B, 64, 56, 0x46, "MM9 elephant (bouncing ball)", 15, 5, -29, {0, 1, 3 | OWN, 2}, 0, 0, -1, 0},
    {0x01022400u, T_UTU, 20, 41, 0x42, "MM9 pitcher plant", 28, 0, -4, {0, 0, 2 | OWN, 3 | OWN}, 1, 0, -1, 0},
    {0x01010100u, T_PIERO, 10, 20, 0x31, "MM9 flower on the wheel", 15, 4, -10, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, 0x32, 0},   /* (mini-boss; + its balls) */
    /* the seven other stages' (mm6_robots9x.h) */
    {0x01020000u, T_MET, 16, 14, 0x02, "MM9 Met", 1, 2, -5, {1, 0, 0, 1 | WISH}, 0, 0, 0, 25},
    {0x01020100u, T_SHIELD, 14, 30, 0x04, "MM9 shield attacker", 4, 3, 0, {3, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {0x01020300u, T_TELLY, 15, 15, 0x06, "MM9 Telly", 1, 2, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0, 1},
    {0x01020400u, T_DISC, 15, 9, 0x07, "MM9 disc", 1, 3, -4, {0, 0, 0, 2 | OWN}, 0xE, 0, -1, 0},
    {0x01020500u, T_WELDER, 18, 18, 0x09, "MM9 welding robot", 1, 3, 0, {0, 2 | OWN, 3 | OWN, 1}, 0, 0, -1, 0},
    {0x01020b00u, T_JOE, 22, 24, 0x10, "MM9 machine gun soldier", 6, 3, -10, {0, 0, 2 | OWN, 0}, 0x10, 0, -1, 0},
    {0x01020c00u, T_WALLC, 18, 28, 0x11, "MM9 wall cannon", 3, 3, 0, {0, 0, 2 | OWN, 1 | WISH}, 0, 0, -1, 0},
    {0x01020d00u, T_SHADOW, 14, 24, 0x12, "MM9 shadow", 2, 3, -10, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {0x01020f00u, T_NINJA, 14, 16, 0x14, "MM9 ninja robot", 1, 3, 0, {0, 0, 2 | OWN, 0}, 0, 0, 0, 25},
    {0x01021100u, T_OCTOPUS, 24, 16, 0x0F, "MM9 octopus", 3, 3, -6, {2, 0, 2 | OWN, 0}, 0x80, 0, -1, 0},
    {0x01020600u, T_MINE, 14, 14, 0x0A, "MM9 mine", 1, 3, 0, {1, 1, 2 | OWN, 0}, 0, 0, -1, 0},
    {0x04020700u, T_SCISSORS, 28, 14, 0x0B, "MM9 scissors", 1, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {0x01020800u, T_BIGEYE, 20, 44, 0x0C, "MM9 Big Eye", 12, 8, -22, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {0x01020900u, T_JET, 20, 22, 0x0E, "MM9 jet robot", 1, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {0x01020a00u, T_EYE, 22, 22, 0x0D, "MM9 one-eyed ball (green)", 2, 3, 0, {0, 1, 2 | OWN, 0}, 0, 0, -1, 0},
    {0x01020a02u, T_EYE_Y, 22, 22, 0x0D, "MM9 one-eyed ball (yellow)", 2, 3, 0, {0, 1, 2 | OWN, 0}, 0, 0, -1, 0, 1},
    {0x04021200u, T_SAUCER, 14, 12, 0x16, "MM9 saucer", 1, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {0x01021300u, T_BALLOON, 12, 11, 0x1E, "MM9 balloon robot", 3, 3, 7, {0, 0, 2 | OWN, 1}, 0, 0, 0, 25},
    {0x01021700u, T_BOMBPOT, 24, 28, 0x23, "MM9 bomb pot", 6, 3, -13, {0, 1, 2 | OWN, 3 | OWN}, 0x10, 0, -1, 0},
    {0x01021900u, T_UMBRELLA, 24, 26, 0x25, "MM9 umbrella", 2, 4, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {0x01021a00u, T_PLANT, 11, 25, 0x26, "MM9 rocket plant", 4, 3, -11, {1, 2 | OWN, 2, 3 | OWN}, 0xFFF0FFC0u, 0, -1, 0},
    {0x01021a02u, T_PLANTC, 11, 25, 0x26, "MM9 rocket plant (cactus)", 4, 3, -11, {1, 1, 2 | OWN, 3 | OWN}, 0xFFF0FFC0u, 0, -1, 0},
    {0x01021c00u, T_FISH, 25, 12, 0x2A, "MM9 fish", 1, 3, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {0x01021f00u, T_PLASMA, 14, 14, 0x2F, "MM9 plasma ball", 1, 6, 0, {1, 1, 1 | WISH, 0}, 0, 0, -1, 0},
    {0x01022b00u, T_WHEEL, 10, 12, 0x62, "MM9 hopping wheel", 2, 2, -6, {0, 0, 2 | OWN, 3 | OWN}, 0x380, 0, -1, 0},
    {0x01022c00u, T_TOTEM, 10, 32, 0x63, "MM9 fire totem", 4, 2, -16, {1, 0, 3 | OWN, 2 | OWN}, 0xF00000, 0, -1, 0},
    {0x01022c01u, T_TOTEM_G, 10, 32, 0x63, "MM9 fire totem (green)", 4, 2, -16, {1, 0, 3 | OWN, 2 | OWN}, 0xF00000, 0, -1, 0, 1},
    /* Wily's castle (mm6_castle9x.h) */
    {0x01021b00u, T_POLICE, 26, 36, 0x28, "MM9 police robot", 10, 5, -18, {0, 0, 2 | OWN, 0}, 0x2000, 0, -1, 0},
    {0x01021b01u, T_POLICE_G, 26, 36, 0x28, "MM9 police robot (green)", 10, 5, -18, {0, 0, 2 | OWN, 0}, 0x2000, 0, -1, 0, 1},
    {0x01050f00u, T_PROP, 48, 24, 0x36, "MM9 propeller platform", 0x7F, 0, 12, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {0x01050100u, T_BRICK, 32, 32, 0, "MM9 breakable block", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
    {0x01021d00u, T_PAINTER, 29, 20, 0x2B, "MM9 painting robot", 1, 2, -3, {0, 3 | OWN, 2 | OWN, 0}, 0, 0, -1, 0},
    {0x01050300u, T_BEAM, 5, 16, 0x18, "MM9 beam", 0x7F, 4, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {0x01050600u, T_FLOW, 32, 32, 0x64, "MM9 lava across the room", 0x7F, 0, 0, {0, 2 | OWN, 0, 0}, 0, 0, -1, 0},
    {0x01020001u, T_MET_UP, 16, 14, 0x02, "MM9 Met under a 1-UP", 1, 2, -5, {1, 0, 0, 1 | WISH}, 0, 0, 0, 25},
    /* gimmicks (mm6_gimmicks9x.h); an id's low byte that is a parameter is masked by type_of() */
    {0x01050900u, T_BUWN0, 16, 16, 0x27, "MM9 appearing block 0", 0x7F, 0, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {0x01050901u, T_BUWN1, 16, 16, 0x27, "MM9 appearing block 1", 0x7F, 0, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {0x01050902u, T_BUWN2, 16, 16, 0x27, "MM9 appearing block 2", 0x7F, 0, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {0x01050903u, T_BUWN3, 16, 16, 0x27, "MM9 appearing block 3", 0x7F, 0, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {0x10050800u, T_WARP, 40, 16, 0x1F, "MM9 warp hole", 0x7F, 0, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {0x01050500u, T_SWING, 80, 16, 0x1B, "MM9 swing", 0x7F, 0, 0, {2 | OWN, 0, 0, 0}, 0, 0, -1, 0},
    {0x01050700u, T_MOVE, 32, 16, 0x1D, "MM9 wall block", 0x7F, 0, 0, {2 | OWN, 0, 0, 0}, 0, 0, -1, 0},
    {0x04050b80u, T_ROLL, 32, 16, 0x2C, "MM9 rope platform", 0x7F, 0, 8, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {0x01050a00u, T_BUB_A, 16, 16, 0x29, "MM9 bubbles", 0x7F, 0, 0, {2 | OWN, 0, 0, 0}, 0, 0, -1, 0},
    {0x01050a01u, T_BUB_B, 16, 16, 0x29, "MM9 bubbles", 0x7F, 0, 0, {2 | OWN, 0, 0, 0}, 0, 0, -1, 0},
    {0x01050a10u, T_BUB_G, 16, 16, 0x29, "MM9 bubbles", 0x7F, 0, 0, {2 | OWN, 0, 0, 0}, 0, 0, -1, 0},
    {0x01050602u, T_LAVA, 16, 8, 0x1C, "MM9 lava fall", 0x7F, 0, 0, {2 | OWN, 3 | OWN, 0, 0}, 0, 0, -1, 0},
    {0x04050c00u, T_HORN, 20, 22, 0x30, "MM9 party horn", 0x7F, 0, -4, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {0xFFFFFFFFu, T_CONC, 22, 33, 0x40, "Concrete Man", 28, 5, -16, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},   /* (no spawn: build() places him) */
    /* (nor the others: mm6_masters9x.h; free: what he throws) */
    {0xFFFFFFF0u, T_MAGMA, 18, 30, 0x37, "Magma Man", 28, 4, -14, {0, 0, 2 | OWN, 3 | OWN}, 0xFFF00000u, 0, -1, 0},
    {0xFFFFFFF1u, T_HORNET, 15, 31, 0x4A, "Hornet Man", 28, 4, -14, {0, 0, 2 | OWN, 3 | OWN}, 0xC0000, 0, -1, 0},
    {0xFFFFFFF2u, T_GALAXY, 20, 24, 0x3F, "Galaxy Man", 28, 4, -11, {0, 0, 2 | OWN, 3 | OWN}, 0x3FFFC000, 0, -1, 0},
    {0xFFFFFFF3u, T_TORNADO, 16, 23, 0x3B, "Tornado Man", 28, 4, -11, {0, 0, 2 | OWN, 3 | OWN}, 0xF000, 0, -1, 0},
    {0xFFFFFFF4u, T_JEWEL, 15, 31, 0x44, "Jewel Man", 28, 4, -14, {0, 0, 2 | OWN, 3 | OWN}, 0xF800, 0, -1, 0},
    {0xFFFFFFF5u, T_SPLASH, 14, 29, 0x3A, "Splash Woman", 28, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {0xFFFFFFF6u, T_PLUG, 14, 28, 0x3D, "Plug Man", 28, 4, -13, {0, 0, 2 | OWN, 3 | OWN}, 0x3C000, 0, -1, 0},
    {0xFFFFFFF7u, T_FAKE, 15, 31, FAKE_SET, "Fake Man", 28, 4, -14, {0, 0, 2 | OWN, 3 | OWN}, 1u << FAKE_SHOT, 0, -1, 0},   /* (the special stage's) */
    {0x01010200u, T_DRAGON, 41, 27, 0x33, "MM9 dragon", 15, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {0xFFFFFFE0u, T_PUSHER, 25, 28, 0x35, "MM9 totems and spiked balls", 28, 0, -14, {0, 0, 2 | OWN, 3 | OWN}, 0x1FE00000, 0, -1, 0},   /* (no spawn either: k_guard) */
    {0xFFFFFFE1u, T_SHARK, 24, 48, 0x2D, "MM9 shark", 28, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {0xFFFFFFE1u, T_WILY, 42, 27, 0x48, "MM9 Wily Machine", 28, 0, 0, {0, 0, 2, 3}, 0, 0, -1, 0},   /* (wily_draw sets its rows) */
    {0xFFFFFFE2u, T_TWIN, 14, 14, 0x50, "MM9 Twin Devil", 28, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {0x01051200u, T_GATE, 8, 8, 0x4F, "MM9 teleporter light", 0x7F, 0, 0, {0, 2 | OWN, 0, 0}, 0, 0, -1, 0},
    {0x01010800u, T_STONE, 32, 32, 0x3E, "MM9 stone head", 15, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    /* [MM10] Blade Man's stage (mm6_blade10x.h). Boxes from MM10's class records; hp are ours (not found yet) */
    {M10(0x01020100u), T_SPRING10, 17, 13, 0x04, "MM10 springer", 1, 3, -6, {0, 0, 0, 2 | OWN}, 0, 0, 0, 26},
    {M10(0x01020200u), T_AXE10, 24, 24, 0x05, "MM10 flying axe", 3, 3, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {M10(0x01020300u), T_PROP10, 20, 16, 0x06, "MM10 propeller gunner", 1, 3, 0, {0, 0, 3 | OWN, 2 | OWN}, 0x10, 0x10, -1, 0},
    {M10(0x01020400u), T_SPIDER10, 20, 12, 0x0C, "MM10 jumping spider (ceiling)", 2, 3, 1, {0, 0, 0, 2 | OWN}, 0xF80, 0, -1, 0},
    {M10(0x01020401u), T_SPIDER10L, 20, 12, 0x0C, "MM10 jumping spider (floor)", 2, 3, 1, {0, 0, 0, 2 | OWN}, 0xF80, 0, -1, 0},
    {M10(0x01020b00u), T_CANNON10, 32, 19, 0x14, "MM10 cannon", 6, 3, -8, {0, 0, 3 | OWN, 2 | OWN}, 0x20000, 0, -1, 0},
    {M10(0x01010400u), T_FORT10, 24, 12, 0x25, "MM10 fort", 12, 0, 0, {1, 2 | OWN, 0, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x3FFFFF00u), T_BLADE10, 15, 24, 0x13, "Blade Man", 28, 5, -12, {0, 0, 2 | OWN, 3 | OWN}, 0x3FFFC4, 0, -1, 0},   /* (no spawn: build() places him; free: his air pictures, whose origin is his middle, and his blades) */
    {M10(0x02050f00u), T_CBLOCK10, 32, 32, 0, "MM10 breakable block", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},   /* (02050f00-3: type_of) */
    {M10(0x01050500u), T_WAVE10, 24, 24, 0x16, "MM10 rocket ball (spike)", 0x7F, 0, -10, {3 | OWN, 0, 0, 1}, 0, 0, -1, 0},
    {M10(0x01050501u), T_WAVE10L, 24, 24, 0x16, "MM10 rocket ball (lift)", 0x7F, 0, -10, {3 | OWN, 0, 0, 1}, 0, 0, -1, 0},
    {M10(0x04050600u), T_SEESAW10, 48, 8, 0x1C, "MM10 seesaw", 0x7F, 0, 0, {2 | OWN, 3 | OWN, 0, 0}, 0, 0, -1, 0},
#define E10_ROWS
#include "mm6_e10_all.h"                                 /* [MM10] the other seven stages' (one file each) */
#undef E10_ROWS
#define E7_ROWS
#include "mm6_e7.h"                                      /* [MM7] */
#undef E7_ROWS
#define B10_ROWS
#include "mm6_b10_all.h"                                 /* [MM10] their Robot Masters */
#undef B10_ROWS
};
#define NTYPE ((int)(sizeof k_type / sizeof k_type[0]))
enum { MAXTYPE = 512 };
typedef struct { uint64_t b[MAXTYPE / 64]; } Kinds;       /* a bit per k_type entry */
_Static_assert(sizeof k_type / sizeof k_type[0] <= MAXTYPE, "Kinds");
static int kin(const Kinds *k, int t) { return (int)(k->b[t >> 6] >> (t & 63) & 1); }
static void kadd(Kinds *k, int t) { k->b[t >> 6] |= (uint64_t)1 << (t & 63); }
static void kjoin(Kinds *k, const Kinds *o) { for (int i = 0; i < MAXTYPE / 64; ++i) k->b[i] |= o->b[i]; }
/* the type whose id's low bits are a parameter (warp number, distance and speed, direction) */
static uint32_t type_of(uint32_t id)
{
    uint32_t f = id & 0xFFFFFF00u;
    if ((id & 0xF0000000u) == M7(0)) return f;           /* [MM7] */
    if (f == 0x01020c00u || f == 0x01020900u || f == 0x04021200u || f == 0x01021700u || f == 0x01021f00u || f == 0x01022b00u || f == 0x01050f00u || f == 0x01021d00u) return f;
    if (f == 0x01050600u && id != 0x01050602u) return f;
    if (f == 0x01020a00u) return id & ~1u;
    if (f == M10(0x01051500u)) return f;                 /* (special stage 3's bomb blocks) */
    if (f == M10(0x01050200u) || id == M10(0x10050208u)) return M10(0x01050200u);   /* [MM10] Chill Man's ice blocks */
    if (f == M10(0x01050800u) || f == M10(0x01021800u) || f == M10(0x01022200u) || f == M10(0x01041300u) || f == M10(0x01022100u)) return f;   /* (Sheep Man's) */
    if (f == M10(0x02050f00u) || f == M10(0x01021900u) || f == M10(0x04050c00u) || f == M10(0x01020600u) || f == M10(0x01020e00u) || f == M10(0x01021d00u) || f == M10(0x01021400u) || f == M10(0x01021b00u)) return f;
    if (f == M10(0x01022500u) || f == M10(0x01051000u) || f == M10(0x01051700u)) return f;   /* (Wily's castle) */
    if (f == M10(0x01021600u)) return f | 1;
    if (f == M10(0x01021a00u)) return f | 6;
    if (f == M10(0x01050b00u) && id <= f + 6) return f;                 /* [MM10] */
    if (f == M10(0x01050900u)) return f | (id & 0x10);
    if (f == 0x01021a00u) return f | (id & 2);
    return f == 0x10050800u || f == 0x01050700u || f == 0x04050c00u ? f : f == 0x04050b00u ? 0x04050b80u : id;
}
static int is_ele(int t) { return k_type[t].type == T_ELE || k_type[t].type == T_ELE_B; }
/* Items (type ids $020600xx) are MM6's own pickups: our type number is $E0 + xx. The screws ($07 / $08) are E-tank
 * objects of their own kinds (mm6_tanks.c, mm6_shop.c), there when the shop is. */
enum { T_ITEM = 0xE0 };
int mm6_en9x_item(unsigned type)
{
    switch (type) {
    case T_ITEM + 0: return 0x38;                       /* small / large life */
    case T_ITEM + 1: return 0x39;
    case T_ITEM + 2: return 0x49;                       /* small / large weapon energy */
    case T_ITEM + 3: return 0x4A;
    case T_ITEM + 4: return 0x37;                       /* 1-UP */
    case T_ITEM + 5: case T_ITEM + 6: case T_ITEM + 11: return 0x1D;   /* E-tank, M-tank, [MM10] W-tank (mm6_tanks.c) */
    case T_ITEM + 7: case T_ITEM + 8: return mm6_shop_loaded() ? 0x1D : -1;
    default: return -1;
    }
}

/* MM9 stands a placed item (its type's 5th byte is 2; MM10's 5 stays where it is) on the first cell from its place down that is
 * not air or a ladder ($8009C704, $800A43B4; issue 96). y: ours; returns the item's. */
static int item_floor(int s, int page, int x, int y, int item)
{
    const int h = item == 0 || item == 2 ? 4 : item == 3 ? 6 : 8;   /* (MM6's pickups: from their middle down to their lowest line) */
    for (int r = y >> 4; r <= 14; ++r) {
        const int a = mm6x9_cell(s, page, x >> 4, r, NULL, NULL);
        if (a < 0) break;
        if (a & 15 && (a & 15) != 2) return r * 16 - h;
    }
    return y;
}

/* ---- the files ------------------------------------------------------------ */
enum { F_WSC, F_DAT, F_FNT, NFILE, F_HRD = NFILE, F_EXP, F_SPW, F_SPO, F_SPF, F_ATO, F_PRO, F_PRF, NALL };   /* [E9] F_ATO: Endless Attack's placements */   /* (after the first three: the DLC's placements for Hero and Superhero Mode; its special stage's, and Fake Man's sprite set; optional) */
static const struct { const char *name; uint32_t size, fnv; } k_file[NALL] = {
    {"wsc_nrm.bin", 24604, 0x39a71f3fu}, {"obj_dat.bin", 87320, 0x0d524783u}, {"obj_fnt.bin", 344864, 0x662cf3fcu},
    {"wsc_hrd.bin", 25412, 0xd96baf13u}, {"wsc_exp.bin", 26860, 0x0c19f672u},
    {"wsc_sp0.bin", 3192, 0x397dc1b2u}, {"o182.bin", 900, 0xe8f97bdau}, {"f182.bin", 7092, 0x72103f6eu}, {"wsc_ato.bin", 9320, 0x3dead8c0u},
    {"o180.bin", 904, 0x16471f92u}, {"f180.bin", 12620, 0x3ca4b1b6u}};   /* [TURN] Proto Man's set, from the download that is not asked for */
static uint8_t *s_file[NALL];
enum { F10_SP = NFILE, F10_O185 = F10_SP + 3, F10_F185, F10_O186, F10_O187, F10_O188, F10_O189, F10_ATO, NALL10 };   /* [MM10] */
static const struct { const char *name; uint32_t size, fnv; } k_file10[NALL10] = {   /* [MM10] (USA, WiiWare) */
    {"wsc_nrm.bin", 31560, 0xab30c019u}, {"obj_dat.bin", 146024, 0xee2d491eu}, {"obj_fnt.bin", 976704, 0xb7c7cf32u},
    {"wsc_sp0.bin", 3192, 0x8397e37eu}, {"wsc_sp1.bin", 2484, 0x439d3ee1u}, {"wsc_sp2.bin", 2276, 0xa45fe976u},   /* the DLC's special stages */
    {"o185.bin", 484, 0x8f437918u}, {"f185.bin", 5684, 0xdbdca404u}, {"o186.bin", 328, 0x025309abu}, {"o187.bin", 48, 0x071b37a2u},   /* their bosses' */
    {"o188.bin", 308, 0x3551f488u}, {"o189.bin", 72, 0xa9c4523eu},
    {"wsc_ato.bin", 8760, 0x6aaab8c9u}};                 /* [E10] Endless Attack's placements */
static uint8_t *s_file10[NALL10];
static uint8_t s_special10[MM6X_SPEC10_STAGES];          /* [MM10] the special stages' files are there */
static uint8_t s_endless10;                              /* [E10] wsc_ato.bin is */
static uint8_t s_special, s_endless;                     /* the same of Mega Man 9 */
static int s_mode;                                       /* 0 normal, 1 Hero, 2 Superhero */

static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static unsigned be16(const uint8_t *p) { return (unsigned)p[0] << 8 | p[1]; }

static int load_file(int i)
{
    const int g10 = i >= NALL;                           /* [MM10] NALL + i: its file i */
    if (g10) i -= NALL;
    const uint32_t h = g10 ? k_file10[i].fnv : k_file[i].fnv;
    uint8_t *d = mm6_wii_file(g10 ? 10 : 9, g10 ? k_file10[i].size : k_file[i].size, h, NULL);
    if (!d) return 0;
    if (g10 || i < F_PRO) mm6_net_file(h);               /* (that one is for the eye alone: who plays online may lack it) */
    uint8_t **to = g10 ? &s_file10[i] : &s_file[i];
    free(*to);
    *to = d;
    return 1;
}
static int load_own(int game)                            /* the three files of the game itself */
{
    for (int i = 0; i < NFILE; ++i) {
        if (load_file(game == 10 ? NALL + i : i)) continue;
        fprintf(stderr, "[crossover] Mega Man %d's %s was not found, or is changed: its stages have no objects\n", game, game == 10 ? k_file10[i].name : k_file[i].name);
        return 0;
    }
    return 1;
}
/* [MM10] its object files, and the DLC's */
int mm6_en10x_load(void)
{
    static const uint8_t obj[3][2] = {{F10_O185, F10_F185}, {F10_O186, F10_O187}, {F10_O188, F10_O189}};
    if (!load_own(10)) return 0;
    for (int s = 0; s < MM6X_SPEC10_STAGES; ++s) s_special10[s] = load_file(NALL + F10_SP + s) && load_file(NALL + obj[s][0]) && load_file(NALL + obj[s][1]);
    s_endless10 = (uint8_t)load_file(NALL + F10_ATO);    /* [E10] */
    return 1;
}
int mm6_en10x_has_endless(void) { return s_endless10; }
int mm6_en10x_has_special(int i) { return i >= 0 && i < MM6X_SPEC10_STAGES && s_special10[i]; }
int mm6_en9x_load(void)
{
    if (!load_own(9)) return 0;
    load_file(F_HRD); load_file(F_EXP);
    s_special = load_file(F_SPW) && load_file(F_SPO) && load_file(F_SPF);
    s_endless = (uint8_t)load_file(F_ATO);               /* [E9] */
    load_file(F_PRO); load_file(F_PRF);
    return 1;
}
/* the folder's files go (mm6_crossover_forget_wii) */
void mm6_en9x_forget(void)
{
    for (int i = 0; i < NALL; ++i) { free(s_file[i]); s_file[i] = NULL; }
    s_special = s_endless = 0;
}
void mm6_en10x_forget(void)
{
    for (int i = 0; i < NALL10; ++i) { free(s_file10[i]); s_file10[i] = NULL; }
    memset(s_special10, 0, sizeof s_special10);
    s_endless10 = 0;
}
int mm6_en9x_has_special(void) { return s_special; }
int mm6_en9x_has_endless(void) { return s_endless; }
int mm6_en9x_modes(void) { return !s_file[F_WSC] ? 0 : 1 | (s_file[F_HRD] ? 2 : 0) | (s_file[F_EXP] ? 4 : 0); }
void mm6_en9x_set_mode(int mode) { s_mode = mode; }
/* part i of file f: its data, *len its length */
static const uint8_t *list7(int i7, uint32_t *len);      /* [MM7] mm6_e7.h */
static const uint8_t *part(int f, unsigned i, uint32_t *len)
{
    if (f == F_WSC && i > MM6X_X9_MM7) return list7((int)i - 1 - MM6X_X9_MM7, len);   /* [MM7] */
    if (s_g10) {                                         /* [MM10] */
        if (f >= NFILE) return NULL;
        if (f == F_WSC) i -= MM6X_X9_MM10;
        if (f == F_WSC && i > 16) { f = F10_ATO; i = 17; if (!s_file10[f]) return NULL; }   /* [E10] */
        else if (f == F_WSC && i > 13) { f = F10_SP + (int)i - 14; if (!s_file10[f]) return NULL; }   /* a special stage: part 14, 15, 16 of its own file */
        const uint8_t *d = s_file10[f];
        const uint32_t size = k_file10[f].size;
        if (!d || i >= be32(d) || 4 + 4 * (i + 2) > size) return NULL;
        uint32_t a = be32(d + 4 + 4 * i) >> 1, b = be32(d + 8 + 4 * i) >> 1;
        if (a > b || b > size) return NULL;
        *len = b - a;
        return d + a;
    }
    if (f == F_WSC && i == SPECIAL + 1) { f = F_SPW; i = 14; }   /* (st0e's; the same in every mode) */
    else if (f == F_WSC && i > SPECIAL + 1) { f = F_ATO; i = 13; }   /* [E9] Endless Attack: all its stages are st0d's rooms */
    else if (f == F_WSC && s_mode) f = F_HRD + s_mode - 1;
    if (i == FAKE_SET && (f == F_DAT || f == F_FNT)) {   /* Fake Man's set: files of their own, without a list of parts */
        f = f == F_DAT ? F_SPO : F_SPF;
        *len = k_file[f].size;
        return s_file[f];
    }
    if (i == MM6_EN9X_PROTO && (f == F_DAT || f == F_FNT)) {   /* Proto Man's likewise */
        f = f == F_DAT ? F_PRO : F_PRF;
        *len = k_file[f].size;
        return s_file[f];
    }
    const uint8_t *d = s_file[f];
    uint32_t size = k_file[f].size;
    if (!d || i >= be32(d) || 4 + 4 * (i + 2) > size) return NULL;
    uint32_t a = be32(d + 4 + 4 * i) >> 1, b = be32(d + 8 + 4 * i) >> 1;
    if (a > b || b > size) return NULL;
    *len = b - a;
    return d + a;
}

int mm6_en9x_place(int s, uint32_t id, int n, int *x, int *y)
{
    if (s < 0 || s >= NST) return 0;
    uint32_t len;
    s_g10 = is10(s);                                     /* [MM10] (its ids: M10) */
    const uint8_t *w = part(F_WSC, (unsigned)s + 1, &len);
    s_g10 = 0;
    if (!w || len < 16) return 0;
    uint32_t types = be32(w + 4), end = be32(w + 8);
    if (end > len) return 0;
    for (uint32_t p = types; p + 8 <= end; p += 8) {
        unsigned ty = be16(w + p + 6);
        if (16 + 12 * (ty + 1) > types || (is10(s) ? M10(be32(w + 16 + 12 * ty)) : be32(w + 16 + 12 * ty)) != id || n--) continue;
        *x = (int)be16(w + p + 2); *y = (int)be16(w + p + 4);
        return 1;
    }
    return 0;
}

const uint8_t *mm6_en9x_part(int fnt, unsigned set, uint32_t *len)
{
    if (!(set & MM6_EN9X_SET10)) { const uint8_t *p = part(fnt ? F_FNT : F_DAT, set, len); return fnt ? mm6_blue_part(set, p, *len) : p; }
    const int was = s_g10;                               /* [MM10] its set (mm6_sellook10.c) */
    s_g10 = 1;
    const uint8_t *d = part(fnt ? F_FNT : F_DAT, set & ~MM6_EN9X_SET10, len);
    s_g10 = was;
    return fnt ? mm6_blue_part(set, d, *len) : d;
}

/* ---- the built data --------------------------------------------------------- */
static Mm2Kind s_kind[MAXK];
static Mm2Frame s_frame[MAXF];
static Mm2Spr s_spr[MAXS];
static uint32_t s_sg[MAXS];                              /* per sprite: the colour groups its pixels are of, a bit each; 0: not of its kind's palette (mm6_en9x_own). Bits 4 on: its s_true, 0 none */
/* Tiles with more colours than a sprite can have, for EXTRA COLOURS: per pixel, lines down, 0 nothing, else its set's colour 1-15 | 16 * the one it is drawn as, 1-3 (0 not at all), or TRUE_HUE | a NES colour */
enum { MAXTRUE = 8192, TRUE_HUE = 0x40 };
static uint8_t s_true[MAXTRUE][64];
static unsigned s_ntrue = 1;
static int16_t s_true_first[4096], s_true_next[MAXTRUE];   /* the tiles of s_true by their hash, 0 = no more */
static unsigned true_tile(const uint8_t px[64])          /* 0: no room (the console's colours then) */
{
    uint32_t h = 2166136261u;
    for (int i = 0; i < 64; ++i) h = (h ^ px[i]) * 16777619u;
    h = (h ^ h >> 15) & 4095;
    for (int i = s_true_first[h]; i; i = s_true_next[i]) if (!memcmp(s_true[i], px, 64)) return (unsigned)i;
    if (s_ntrue == MAXTRUE) { static int said; if (!said++) fprintf(stderr, "[enemies9x] no room for more tiles in their own colours\n"); return 0; }
    memcpy(s_true[s_ntrue], px, 64);
    s_true_next[s_ntrue] = s_true_first[h]; s_true_first[h] = (int16_t)s_ntrue;
    return s_ntrue++;
}
static Mm2Anim s_anim[MAXK];
static uint16_t s_kt[MAXK];                              /* kind -> k_type */
static Mm2Tile s_tile[MAXT];
enum { NWISH = 8 };
static uint8_t s_chr[MAXC * 16];
static unsigned s_nk, s_nf, s_ns, s_na, s_nt, s_nc;
static struct {
    Mm2Stage def;
    Mm2Obj obj[MAXO];
    Mm2Room room[MAXR];
    uint16_t kind[30];
    struct { uint8_t lead, y, par; } mate[MAXMATE];      /* what shares the list entry of object `lead`, at its x (stack) */
    uint8_t nmate;
    uint8_t par[MAXO], par2[MAXO];                       /* per object: its id's low byte, its type record's parameter */
    uint8_t flip[MAXTYPE];                                   /* [type] 1: its sprite rows 2 and 3 are swapped in this stage */
    uint8_t vpal[MAXTYPE];                                   /* [MM10] [type] its palette in this stage + 1, 0 = k_type's (castle) */
    uint16_t vt[MAXV], nvt;                              /* the tiles loaded as they are needed (mm6_en9x_dma): number -> s_chr tile */
    uint16_t vt2[MAXV], nvt2;                            /* [MM7] the same for the Robot Master's room, where a stage has too many for one list */
    uint8_t nwish, wkind[NWISH], wv[MAXV];   /* WISH: a kind of each set; per tile number: its set's place in wkind + 1 */
    uint8_t keep[MAXR][12];                              /* per room: sprite tiles $A0-$FF it must not use (a bit each) */
    uint8_t ok;
} s_st[NST];

int mm6_en9x_ready(int k) { return mm6x_is_x9(k) && s_st[mm6x_x9_stage(k)].ok; }
const Mm2Stage *mm6_en9x_stage(int k) { return &s_st[mm6x_x9_stage(k)].def; }
const Mm2Obj *mm6_en9x_obj(int k, unsigned i) { return &s_st[mm6x_x9_stage(k)].obj[i]; }
const Mm2Room *mm6_en9x_room(int k, unsigned r) { return &s_st[mm6x_x9_stage(k)].room[r]; }
unsigned mm6_en9x_stage_kind(int k, unsigned i) { return s_st[mm6x_x9_stage(k)].kind[i]; }
const Mm2Kind *mm6_en9x_kind(unsigned i) { return i - MM6_EN9X_KBASE < s_nk ? &s_kind[i - MM6_EN9X_KBASE] : NULL; }
const Mm2Frame *mm6_en9x_frame(unsigned i) { return i - MM6_EN9X_FBASE < s_nf ? &s_frame[i - MM6_EN9X_FBASE] : NULL; }
const Mm2Spr *mm6_en9x_spr(unsigned i) { return i - MM6_EN9X_SBASE < s_ns ? &s_spr[i - MM6_EN9X_SBASE] : NULL; }
const Mm2Anim *mm6_en9x_anim(unsigned i) { return i - MM6_EN9X_ABASE < s_na ? &s_anim[i - MM6_EN9X_ABASE] : NULL; }
const Mm2Tile *mm6_en9x_tile(unsigned i) { return i - MM6_EN9X_TBASE < s_nt ? &s_tile[i - MM6_EN9X_TBASE] : NULL; }
const uint8_t *mm6_en9x_chr(void) { return s_chr; }

/* The sprite sets of MM9's weapons, one after another (gen_weapon_data.py has the same order): Concrete Shot, then weapons
 * 51-57; then [MM10]'s (tile 117 on), weapons 58-65, 66-68 (the mirror's set twice: its colour 2, then its white, 6). Colours 1-3 as they are, 5-7 as them too (the hornet's tiles with those
 * have MM6's other palette). Without MM10's files its tiles stay blank (its weapons are never won then).
 * 5-7 are the colours of his face in both games, black, white and skin: as 1-3 they came out in the weapon's (Thunder Wool was yellow and grey, not white; F9 report 276e63).
 * s_whue has them for the picture, a NES colour for each such pixel (mm6_weapons_hues) */
static uint8_t s_whue[347][64], s_whued[347];
const uint8_t *mm6_en9x_weapon_hues(unsigned tile) { return tile < 347 && s_whued[tile] ? s_whue[tile] : NULL; }
const uint8_t *mm6_en9x_weapon_chr(void)
{
    static const struct { uint16_t set; uint8_t n, g10, only; } k[20] = {{0x108, 24, 0}, {0x101, 23, 0}, {0x102, 15, 0}, {0x103, 18, 0}, {0x104, 8, 0}, {0x105, 15, 0}, {0x106, 10, 0}, {0x107, 4, 0},
                                                              {0x101, 28, 1}, {0x102, 9, 1}, {0x103, 48, 1}, {0x104, 24, 1}, {0x105, 22, 1}, {0x106, 25, 1}, {0x107, 16, 1}, {0x108, 24, 1},
                                                              {0x110, 10, 1, 2}, {0x110, 10, 1, 6}, {0x111, 8, 1}, {0x112, 4, 1}};
    static uint8_t chr[347 * 16];
    static int done;
    for (int s = 0, base = 0; s < 20; base += k[s++].n) {
        uint32_t n;
        const int g10 = s_g10;
        s_g10 = k[s].g10;
        const uint8_t *f = part(F_FNT, k[s].set, &n);
        s_g10 = g10;
        if (k[s].g10 && (!f || n < 12 + k[s].n * 32u)) continue;
        if (!f || n < 12 + k[s].n * 32u) return NULL;      /* (no palette: its header is 12 bytes) */
        for (int i = 0; i < k[s].n * 64 && !done; ++i) {
            unsigned c = f[12 + i / 2] >> (i & 1 ? 4 : 0) & 15, v = c ? ((c - 1) & 3) + 1 : 0, bit = 7 - (i & 7);
            if (k[s].only && c != k[s].only) continue;
            uint8_t *t = chr + (base + i / 64) * 16 + (i >> 3 & 7);
            t[0] |= (uint8_t)((v & 1) << bit); t[8] |= (uint8_t)((v >> 1 & 1) << bit);
            if (c >= 5 && c <= 7) { static const uint8_t face[3] = {0x0F, 0x20, 0x37}; s_whue[base + i / 64][i & 63] = face[c - 5]; s_whued[base + i / 64] = 1; }
        }
    }
    for (int w = 0; w < 2; ++w) for (int y = 0; y < 16; ++y) {   /* the mirror's middle, tiles 2 and 3: each colour is at most 8 px wide, one tile (from pixel 5, 4 on) */
        const uint8_t *t = chr + (313 + 10 * w + 2) * 16 + y;
        chr[(345 + w) * 16 + y] = (uint8_t)((t[0] << 8 | t[16]) >> (3 + w));
    }
    done = 1;
    return chr;
}

/* [MM10] the Mirror Buster (mm6_wpn10c.c) and what is in enemy slot t: 1 it throws that back, 0 it does not, -1 as its class says. In
 * MM10 the attack's byte 6 says it (bit 3: not): Punk's crushers yes; Ballade's bombs and Solar Man's fire no */
int mm6_en9x_mirror(int t)
{
    if (!mm6x_is_mm10(mm6_crossover_current())) return -1;
    switch (en_slot_kind(t)) { case T_PUCRUSH10: return 1; case T_BALBOMB10: case T_BLAZE10: return 0; default: return -1; }
}

/* the pixels of sprite tile t (4bpp) that row r draws (row[g] = the row of colour group g) as an NES tile: its index,
 * -1 no such pixel, -2 no room */
/* [MM10] Sets whose pictures use colours 4, 8 and 12 or a group's colours in another order: from frame `from` on, colour c is drawn
 * as to[c], dx px further right. (The colours black, white, own of every such kind are in one order, so that a clash of two kinds only tints.) */
static const struct { uint8_t type, from, to[16]; int8_t dx; } k_map10[] = {
    {0, 0, {0}, 0},
#define E10_MAPS
#include "mm6_e10_all.h"
#include "mm6_b10_ballade.h"
#undef E10_MAPS
};
enum { NMAP10 = sizeof k_map10 / sizeof k_map10[0] };
static int s_dx10;
static const uint8_t *s_map10;                           /* the one for the frame being made (mm6_e10_pump.h sets its own) */
static const uint8_t *map10(int type, unsigned frame)
{
    const uint8_t *m = NULL;
    s_dx10 = 0;
    for (int i = 1; i < NMAP10; ++i) if (k_map10[i].type == type && k_map10[i].from <= frame) { m = k_map10[i].to; s_dx10 = k_map10[i].dx; }
    return m;
}
/* [MM10] Sheep Man's kinds, with fewer sprites (their black is a colour of another group): 1 all in row 1 (colours 3 and 4 its third);
 * 2 colours 9-11 in row 1, 13-15 in the kind's own, a tile that has no 11 or no 15 all in one of them; 3 colour 1 is 13 */
static int s_mix;
static unsigned mixed(const uint8_t *t, unsigned c, const uint8_t row[4], int r)
{
    if (s_mix == 1) return r != 1 || !c ? 0 : c == 4 ? 3 : c == 15 ? 2 : c < 4 ? c : 0;
    if (s_mix == 3) return r != (row[3] & 3) || (c != 1 && c < 13) ? 0 : c == 1 ? 1 : c - 12;
    int skin = 0, body = 0;
    for (int i = 0; i < 32; ++i) { skin |= (t[i] & 15) == 11 || t[i] >> 4 == 11; body |= (t[i] & 15) == 15 || t[i] >> 4 == 15; }
    if (r == 1) return !skin || c < 9 || c == 12 || (c > 12 && body) ? 0 : c > 12 ? c - 12 : c - 8;
    return r != (row[3] & 3) || (skin && !body) || c < 9 || c == 12 || (c < 13 && skin) ? 0 : c > 12 ? c - 12 : c - 8;
}
static int16_t s_chr_first[4096], s_chr_next[MAXC];        /* the tiles of s_chr by their hash, -1 = no more (add_tile only; mm6_en9x_build empties it) */
static unsigned s_groups;                                /* s_sg of the last tile */
static const uint8_t *s_pal;                             /* the palette of a picture that is not of its kind's set (EXTRA COLOURS), NULL its kind's */
static int add_tile(const uint8_t *t, const uint8_t row[4], int r)
{
    uint8_t b[16], own[64];
    int any = 0, more = s_mix || s_map10;
    s_groups = 0;
    for (int y = 0; y < 8; ++y) {
        unsigned lo = 0, hi = 0;
        for (int x = 0; x < 8; ++x) {
            unsigned c = t[y * 4 + x / 2] >> (x & 1 ? 4 : 0) & 15;
            const unsigned of = c;
            if (s_map10) c = s_map10[c];
            const unsigned g = (c - 1) >> 2;
            if (s_mix) c = mixed(t, c, row, r);
            else c = c && (row[(c - 1) >> 2] & 3) == r ? ((c - 1) & 3) + 1 : 0;
            const int left = c == 4;                     /* colours 4, 8, 12 are the next group's "transparent": EXTRA COLOURS alone have them */
            if (left) { c = 0; more = 1; }
            any |= (int)c;
            own[y * 8 + x] = (uint8_t)(!c && !left ? 0 : s_pal ? TRUE_HUE | mm6_select_mm9_color(be16(s_pal + 2 * of)) : c << 4 | of);
            if (c) s_groups |= 1u << g;
            lo = lo << 1 | (c & 1); hi = hi << 1 | c >> 1;
        }
        b[y] = (uint8_t)lo; b[y + 8] = (uint8_t)hi;
    }
    if (!any) return -1;
    if (more || s_groups & (s_groups - 1)) {
        const unsigned n = true_tile(own);
        s_groups = n ? s_groups | n << 4 : 0;            /* (no room: its row's colours, whatever they are) */
    }
    uint32_t h = 2166136261u;
    for (int i = 0; i < 16; ++i) h = (h ^ b[i]) * 16777619u;
    h = (h ^ h >> 15) & 4095;
    for (int i = s_chr_first[h]; i >= 0; i = s_chr_next[i]) if (!memcmp(s_chr + i * 16, b, 16)) return i;
    if (s_nc == MAXC) return -2;
    memcpy(s_chr + s_nc * 16, b, 16);
    s_chr_next[s_nc] = s_chr_first[h]; s_chr_first[h] = (int16_t)s_nc;
    return (int)s_nc++;
}

/* Frame `frame` of sprite set `set` as the kind's next frame. A sprite is a block of (8 << (size >> 3 & 3)) x
 * (8 << (size & 3)) px, size bit 7 = flipped in x, bit 6 in y; its tiles run row by row. A tile with colours of two
 * rows becomes two sprites. A sprite's tile number is for now its place in the kind's list ids[] (*nid long). */
static int s_row0;                                       /* 1: row 0 (Mega Man's own colours) is drawn too; else a 0 in row[] = left out */
static int make_frame(unsigned set, unsigned frame, int dy, const uint8_t row[4], uint16_t ids[MAXID], int *nid)
{
    uint32_t nd, nf;
    const uint8_t *d = part(F_DAT, set, &nd), *f = part(F_FNT, set, &nf);
    if (!d || !f || nd < 8 || nf < 20 || s_nf == MAXF) return 0;
    uint32_t lay = be32(d) + 4, tiles = be16(f + 4) * 8u, hdr = be32(f) == 12 ? 12 : 20;   /* (Mega Man's set has no palette) */
    if (lay + 4 * (frame + 1) > nd || hdr + tiles > nf) return 0;
    const uint8_t *e = d + lay + 4 * frame;
    uint32_t at = lay + be16(e);
    if (at + 6u * e[2] > nd) return 0;
    Mm2Frame *fr = &s_frame[s_nf++];
    fr->spr = MM6_EN9X_SBASE + s_ns; fr->n = 0; fr->dur = 8;
    for (unsigned q = 0; q < e[2]; ++q) {
        const uint8_t *sp = d + at + 6 * q;
        int cols = 1 << (sp[2] >> 3 & 3), rows = 1 << (sp[2] & 3);
        if (sp[3]) return 0;
        for (int c = 0; c < cols * rows; ++c)
            for (int r = !s_row0; r < 4; ++r) {
                uint32_t src = (be16(sp) + (unsigned)c) * 32u;
                if (src + 32 > tiles) return 0;
                int id = add_tile(f + hdr + src, row, r), j = 0;
                if (id == -1) continue;
                if (id < 0 || s_ns == MAXS) return 0;
                while (j < *nid && ids[j] != id) ++j;
                if (j == MAXID) return 0;
                if (j == *nid) ids[(*nid)++] = (uint16_t)id;
                int cx = sp[2] & 0x80 ? cols - 1 - c % cols : c % cols, cy = sp[2] & 0x40 ? rows - 1 - c / cols : c / cols;
                s_sg[s_ns] = s_groups;
                Mm2Spr *o = &s_spr[s_ns++];
                o->x = (int8_t)((int8_t)sp[4] + cx * 8 + (s_map10 ? s_dx10 : 0)); o->y = (int8_t)((int8_t)sp[5] + cy * 8 + dy);
                o->chr = (uint8_t)j; o->attr = (uint8_t)(r | (sp[2] & 0x80 ? 0x40 : 0) | (sp[2] & 0x40 ? 0x80 : 0));
                fr->n++;
            }
    }
    return 1;
}
/* the same of a set whose palette is not the kind's (the common bullet, a 1-UP, Mega Man himself) */
static int foreign_frame(unsigned set, unsigned frame, int dy, const uint8_t row[4], uint16_t ids[MAXID], int *nid)
{
    const unsigned from = s_ns;
    const int ok = make_frame(set, frame, dy, row, ids, nid);
    memset(s_sg + from, 0, (s_ns - from) * sizeof *s_sg);
    return ok;
}
/* frame i is drawn from its own origin, not the body's (past the mask: the petals of T_PIERO) */
/* what moves frame i down from MM9's origin: the box's centre is at cy */
static int frame_dy(int t, unsigned i)
{
    int own = i < 32 ? k_type[t].free >> i & 1 : (k_type[t].type == T_PIERO && i >= 48) || k_type[t].type == T_PLANT || k_type[t].type == T_PLANTC;
    if (k_type[t].type == T_PLANT || k_type[t].type == T_PLANTC) own &= i < 30 || i > 33;
    if (k_type[t].type == T_BALLOON && (i == 2 || i == 3)) return 12;   /* (the balloon alone: its own box) */
    if (k_type[t].type == T_SPRING10 && i < 6) return -k_type[t].cy - 2;   /* (its lowest row is where Mega Man's is, in MM10; F9 report 061612) */
    if ((k_type[t].type == T_SPIDER10 || k_type[t].type == T_SPIDER10L) && 0x39 >> i & 1) return 4;   /* (on the floor its box is 6 px over its feet, on the ceiling 1 under; its lowest row as the springer's; F9 report 3f34fc) */
    return own ? 0 : -k_type[t].cy;
}
/* The kind of k_type[t]: every frame of its sprite set. 0 = not decoded. */
enum { TURNS = 5 };                                      /* T_ROLL: its last frames */
static int is_e7(uint32_t id);                           /* [MM7] mm6_e7.h */
static int e7_make(int s, int t, uint16_t ids[MAXID], int *nid);
static const uint8_t *col7(int type, int row);
static int pump10(int type);                             /* [MM10] mm6_e10_pump.h: kinds with pictures made there */
static int pump10_make(int s, int t, uint16_t ids[MAXID], int *nid);
static unsigned pump10_colour(int type, unsigned n);
static int make_kind(int s, int t, uint16_t ids[MAXID], int *nid)
{
    if (is_e7(k_type[t].id)) return e7_make(s, t, ids, nid);
    if (pump10(k_type[t].type)) return pump10_make(s, t, ids, nid);
    uint32_t nd;
    const uint8_t *d = part(F_DAT, k_type[t].set, &nd);
    if (!d || nd < 8 || s_nk == MAXK || be32(d) + 6 > nd) return 0;
    Mm2Kind *kd = &s_kind[s_nk];
    memset(kd, 0, sizeof *kd);
    kd->type = k_type[t].type; kd->game = 9; kd->name = k_type[t].name; kd->hp = k_type[t].hp; kd->contact = k_type[t].contact;
    kd->buster = 1;
    kd->hit_w = k_type[t].w; kd->hit_h = k_type[t].h;
    kd->frame = (uint16_t)(MM6_EN9X_FBASE + s_nf); kd->anim = (uint16_t)(MM6_EN9X_ABASE + s_na); kd->nanims = 1;
    unsigned frames = be16(d + be32(d) + 4) / 4;
    if (!frames || frames > 62) return 0;
    if (k_type[t].type == T_BOONE10 && frames > 5) frames = 5;    /* [MM10] Sheep Man's stage is full ("too many frames"): only what their AIs show */
    if (k_type[t].type == T_RUN10 && frames > 3) frames = 3;
    if (k_type[t].type == T_BULB10 && frames > 17) frames = 17;
    static const uint8_t row1[4] = {1, 1, 1, 1};
    uint64_t unused = k_type[t].type == T_PLANT ? 0xFFFFC0000000ull : k_type[t].type == T_PLANTC ? 0xF0003FFFFFE7ull : 0;   /* (the other one's) */
    const int ty = k_type[t].type;
    s_mix = ty == T_STAND10 || ty == T_STAND10L ? 1 : ty == T_HEAD10 || ty == T_PARTS10 ? 2 : ty == T_MOUSE10 || ty == T_RUN10 ? 3 : 0;
    for (unsigned i = 0; i < frames; ++i) {
        s_map10 = map10(k_type[t].type, i);
        if (unused >> i & 1) { if (s_nf == MAXF) return 0; s_frame[s_nf].spr = MM6_EN9X_SBASE + s_ns; s_frame[s_nf].n = 0; s_frame[s_nf++].dur = 8; }
        else if (!make_frame(k_type[t].set, i, frame_dy(t, i), i < 32 && k_type[t].shot >> i & 1 ? row1 : k_type[t].row, ids, nid)) { s_map10 = NULL; s_mix = 0; return 0; }
    }
    s_map10 = NULL;
    s_mix = 0;
    if (k_type[t].xset >= 0 && !foreign_frame((unsigned)k_type[t].xset, k_type[t].xframe, 0, row1, ids, nid)) return 0;
    if (k_type[t].type == T_HORN) for (int q = s_frame[kd->frame - MM6_EN9X_FBASE].spr - MM6_EN9X_SBASE; q < s_ns; ++q) s_spr[q].x = (int8_t)(s_spr[q].x - 4);   /* (ai_horn) */
    kd->frames = (uint8_t)(frames + (k_type[t].xset >= 0));
    if (k_type[t].type == T_PIERO) {                     /* one more: the petal (48) upside down */
        const Mm2Frame *up = &s_frame[kd->frame - MM6_EN9X_FBASE + 48];
        if (frames != 52 || s_nf == MAXF || s_ns + up->n > MAXS) return 0;
        Mm2Frame *fr = &s_frame[s_nf++];
        *fr = *up; fr->spr = MM6_EN9X_SBASE + s_ns;
        for (unsigned q = 0; q < fr->n; ++q) {
            s_spr[s_ns] = s_spr[up->spr - MM6_EN9X_SBASE + q]; s_sg[s_ns] = s_sg[up->spr - MM6_EN9X_SBASE + q];
            s_spr[s_ns].y = (int8_t)(-8 - s_spr[s_ns].y); s_spr[s_ns++].attr ^= 0x80;
        }
        ++kd->frames;
    }
    if (k_type[t].type == T_LIFT10) {                    /* [MM10] the same again, their sprites from last to first: it has 12 on a line (ai_lift10) */
        if (s_nf + (int)frames > MAXF) return 0;
        for (unsigned i = 0; i < frames; ++i) {
            const Mm2Frame *fw = &s_frame[kd->frame - MM6_EN9X_FBASE + i];
            Mm2Frame *fr = &s_frame[s_nf++];
            if (s_ns + fw->n > MAXS) return 0;
            *fr = *fw; fr->spr = MM6_EN9X_SBASE + s_ns;
            for (unsigned q = fw->n; q--; ) { s_sg[s_ns] = s_sg[fw->spr - MM6_EN9X_SBASE + q]; s_spr[s_ns++] = s_spr[fw->spr - MM6_EN9X_SBASE + q]; }
        }
        kd->frames = (uint8_t)(2 * frames);
    }
    if (k_type[t].type == T_ROLL) {                      /* TURNS more: Mega Man going round the rope (his set, frames 26-30; the last three upside down) */
        static const uint8_t own[4] = {0, 1, 1, 1};      /* (colours 9-15: none) */
        for (unsigned i = 0; i < TURNS; ++i) {
            s_row0 = 1;
            int ok = foreign_frame(0x140, 26 + i, 0, own, ids, nid);
            s_row0 = 0;
            if (!ok) return 0;
            const Mm2Frame *fr = &s_frame[s_nf - 1];
            for (unsigned q = 0; q < fr->n && i >= 2; ++q) { Mm2Spr *sp = &s_spr[fr->spr - MM6_EN9X_SBASE + q]; sp->y = (int8_t)(-8 - sp->y); sp->attr ^= 0x80; }
        }
        kd->frames = (uint8_t)(kd->frames + TURNS);
    }
    Mm2Anim *a = &s_anim[s_na++];
    a->id = 0; a->first = 0; a->n = kd->frames;
    s_kt[s_nk] = (uint16_t)t;
    s_st[s].kind[s_st[s].def.nkinds++] = (uint16_t)(MM6_EN9X_KBASE + s_nk++);
    return 1;
}
/* ---- the elephant's pictures: more than an NES can show as sprites (up to 103 tiles). Its body (colours 9-11) is
 * drawn into the background (ele_body, below), what has other colours (tusks, eye, tongue) is sprites, cut anew into as
 * few tiles as the best of the 64 grids gives; black there goes into the body. Kind frames: 0-2 the arrival (layouts 18-20),
 * 3-4 the ball (13, 14 / 16, 17), 5-10 the sprites of body layouts 0-5 / 6-11. Sprite tiles in the same ids, loaded when
 * needed by ele_tiles: set 0 the arrival's, 1 the ball's, 2-7 a body picture's. The sprites on the screen are last
 * frame's, so pictures that follow each other have ids of their own: 0 and 2; 1, 3 and 4; 5 (and the arrival). */
enum { EB_X = 64, EB_Y = 72, EB_W = 104, EB_H = 80, EF_BEAM = 0, EF_BALL = 3, EF_BODY = 5, EF_N = 11 };
static uint8_t s_ele_body[12][EB_H][EB_W];               /* 0 nothing, 1-3 colours 9-11; [y + EB_Y][x + EB_X] */
static struct { uint16_t ids[8][MAXID]; int n[8], off[8], base; } s_ele[2];   /* [0] T_ELE, [1] T_ELE_B */
static int s_left = EB_X, s_up = EB_Y;                                  /* columns / rows of the canvas before the origin */
static int s_free, s_under;                              /* of what layout_put drew: rows of the canvas free above it, rows of it lost below the canvas */
/* a picture of a set, its origin at x0, y0, over what is in c (cw x ch): MM9's 16 colours, 0 nothing */
static int layout_put(unsigned set, unsigned frame, uint8_t *c, int cw, int ch, int x0, int y0)
{
    uint32_t nd, nf;
    const uint8_t *d = part(F_DAT, set, &nd), *f = part(F_FNT, set, &nf);
    if (!d || !f || nd < 8 || nf < 20) return 0;
    uint32_t lay = be32(d) + 4, tiles = be16(f + 4) * 8u;
    if (lay + 4 * (frame + 1) > nd || 20 + tiles > nf) return 0;
    const uint8_t *e = d + lay + 4 * frame;
    uint32_t at = lay + be16(e);
    if (at + 6u * e[2] > nd) return 0;
    for (int q = e[2] - 1; q >= 0; --q) {                /* the front sprite last */
        const uint8_t *sp = d + at + 6 * q;
        int w = 8 << (sp[2] >> 3 & 3), h = 8 << (sp[2] & 3);
        if ((be16(sp) + (unsigned)(w * h / 64)) * 32u > tiles) return 0;
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x) {
                const uint8_t *t = f + 20 + (be16(sp) + (unsigned)(y / 8 * (w / 8) + x / 8)) * 32u;
                int v = t[y % 8 * 4 + x % 8 / 2] >> (x & 1 ? 4 : 0) & 15;
                int X = (int8_t)sp[4] + (sp[2] & 0x80 ? w - 1 - x : x) + x0, Y = (int8_t)sp[5] + (sp[2] & 0x40 ? h - 1 - y : y) + y0;
                if (v && Y < s_free) s_free = Y;
                if (v && Y - ch >= s_under) s_under = Y - ch + 1;
                if (v && X >= 0 && X < cw && Y >= 0 && Y < ch) c[Y * cw + X] = (uint8_t)v;
            }
    }
    return 1;
}
static int layout_canvas(unsigned set, unsigned frame, uint8_t c[EB_H][EB_W])
{
    memset(c, 0, EB_H * EB_W);
    return layout_put(set, frame, c[0], EB_W, EB_H, s_left, s_up);
}
static int make_elephant(int s, int t, int *nid)
{
    static uint8_t c[EB_H][EB_W];
    int b = k_type[t].type == T_ELE_B;
    static const uint8_t beam[4] = {0, 0, 3, 0}, ball[4] = {0, 1, 0, 2};
    if (s_nk == MAXK) return 0;
    Mm2Kind *kd = &s_kind[s_nk];
    memset(kd, 0, sizeof *kd);
    memset(&s_ele[b], 0, sizeof s_ele[b]);
    kd->type = k_type[t].type; kd->game = 9; kd->name = k_type[t].name; kd->hp = k_type[t].hp; kd->contact = k_type[t].contact; kd->buster = 1;
    kd->hit_w = k_type[t].w; kd->hit_h = k_type[t].h; kd->frames = EF_N;
    kd->frame = (uint16_t)(MM6_EN9X_FBASE + s_nf); kd->anim = (uint16_t)(MM6_EN9X_ABASE + s_na); kd->nanims = 1;
    for (unsigned i = 0; i < 3; ++i) if (!make_frame(k_type[t].set, 18 + i, 0, beam, s_ele[b].ids[0], &s_ele[b].n[0])) return 0;
    for (unsigned i = 0; i < 2; ++i) if (!make_frame(k_type[t].set, (b ? 16u : 13u) + i, 0, ball, s_ele[b].ids[1], &s_ele[b].n[1])) return 0;
    for (int i = 0; i < 6; ++i) {
        uint16_t *ids = s_ele[b].ids[2 + i];
        int *n = &s_ele[b].n[2 + i];
        uint8_t (*body)[EB_W] = s_ele_body[6 * b + i];
        if (!layout_canvas(k_type[t].set, (unsigned)(6 * b + i), c) || s_nf == MAXF) return 0;
        for (int y = 0; y < EB_H; ++y)
            for (int x = 0; x < EB_W; ++x) {
                int v = c[y][x], col = v ? ((v - 1) & 3) + 1 : 0;
                body[y][x] = (uint8_t)(v && (v - 1) >> 2 == 2 ? col : v ? 1 : 0);   /* (under a sprite: black) */
                if (col == 1) c[y][x] = 0;               /* black: the body's */
            }
        Mm2Frame *fr = &s_frame[s_nf++];
        fr->spr = MM6_EN9X_SBASE + s_ns; fr->n = 0; fr->dur = 8;
        for (int g = 3; g >= 1; g -= 2) {                /* colours 13-15, then 5-7 */
            int best = 1 << 30, bx = 0, by = 0;
            for (int gy = 0; gy < 8; ++gy)
                for (int gx = 0; gx < 8; ++gx) {
                    uint8_t hit[EB_H / 8 + 2][EB_W / 8 + 2] = {{0}};
                    int k = 0;
                    for (int y = 0; y < EB_H; ++y)
                        for (int x = 0; x < EB_W; ++x)
                            if (c[y][x] && (c[y][x] - 1) >> 2 == g && !hit[(y + gy) / 8][(x + gx) / 8]) { hit[(y + gy) / 8][(x + gx) / 8] = 1; ++k; }
                    if (k < best) { best = k; bx = gx; by = gy; }
                }
            for (int ty = -by; ty < EB_H; ty += 8)
                for (int tx = -bx; tx < EB_W; tx += 8) {
                    uint8_t px4[32] = {0}, row[4] = {0, 0, 0, 0};
                    row[g] = (uint8_t)(g == 1 ? 1 : 2);
                    for (int y = 0; y < 8; ++y)
                        for (int x = 0; x < 8; ++x) {
                            int X = tx + x, Y = ty + y;
                            if (X >= 0 && X < EB_W && Y >= 0 && Y < EB_H) px4[y * 4 + x / 2] |= (uint8_t)(c[Y][X] << (x & 1 ? 4 : 0));
                        }
                    int id = add_tile(px4, row, row[g]), j = 0;
                    if (id == -1) continue;
                    if (id < 0 || s_ns == MAXS) return 0;
                    while (j < *n && ids[j] != id) ++j;
                    if (j == MAXID) return 0;
                    if (j == *n) ids[(*n)++] = (uint16_t)id;
                    Mm2Spr *o = &s_spr[s_ns++];
                    /* from the box's centre, 7 px left of the origin; a row up: MM6 draws sprites 1 px lower than the BG */
                    o->x = (int8_t)(tx - EB_X + 7); o->y = (int8_t)(ty - EB_Y + 29 - 1);
                    o->chr = (uint8_t)j; o->attr = row[g]; fr->n++;
                }
        }
    }
    static const uint8_t bank[8] = {3, 0, 1, 2, 1, 2, 2, 3};
    *nid = 0;
    for (int k = 0; k < 4; ++k) {
        int most = 0;
        for (int i = 0; i < 8; ++i) if (bank[i] == k) { s_ele[b].off[i] = *nid; if (s_ele[b].n[i] > most) most = s_ele[b].n[i]; }
        *nid += most;
    }
    for (int i = 0; i < EF_N; ++i) {
        const Mm2Frame *fr = &s_frame[kd->frame - MM6_EN9X_FBASE + i];
        for (unsigned q = 0; q < fr->n; ++q) s_spr[fr->spr - MM6_EN9X_SBASE + q].chr += (uint8_t)s_ele[b].off[i < EF_BALL ? 0 : i < EF_BODY ? 1 : i - EF_BODY + 2];
    }
    if (getenv("MM6X_DEBUG")) {
        fprintf(stderr, "[enemies9x] elephant %d: %d sprite tiles, sprites a frame:", b, *nid);
        for (int i = 0; i < EF_N; ++i) fprintf(stderr, " %d", s_frame[kd->frame - MM6_EN9X_FBASE + i].n);
        fprintf(stderr, "\n");
    }
    Mm2Anim *a = &s_anim[s_na++];
    a->id = 0; a->first = 0; a->n = kd->frames;
    s_kt[s_nk] = (uint16_t)t;
    s_st[s].kind[s_st[s].def.nkinds++] = (uint16_t)(MM6_EN9X_KBASE + s_nk++);
    return 1;
}
/* ---- Concrete Man's pictures (sprite set $40): 13 of the body, up to 37 tiles each, and 6 of the concrete. The body's
 * are loaded one at a time (mm6_en9x_boss_drawn), the concrete's stay. Each is cut anew into two layers, row 2 (black,
 * white, orange) and row 3 (black, concrete, blue), each band of 8 lines in as few
 * tiles as it takes: a line holds 8 sprites. Colours 1-3 have only their black, 5-7 only
 * their white. Kind frames: 0-12 body, 13-18 concrete (MM9's numbers), then MM6's boss intro: the fall and MM9's pose. */
enum { CF_N = 19, CF_BODY = 13, CF_INTRO = 7 };
static const struct { uint8_t pic, dur; } k_con_intro[CF_INTRO] = {{4, 1}, {10, 10}, {11, 6}, {12, 20}, {10, 10}, {11, 6}, {12, 1}};
static struct { uint16_t ids[CF_BODY][MAXID]; int n[CF_BODY], base, fixed; } s_con;
/* the first column from x on where the 8 lines from ty have a pixel of colour group g, -1 none */
static int con_next(uint8_t c[EB_H][EB_W], int g, int ty, int x)
{
    for (; x < EB_W; ++x)
        for (int y = ty < 0 ? 0 : ty; y < ty + 8 && y < EB_H; ++y) if (c[y][x] && (c[y][x] - 1) >> 2 == g) return x;
    return -1;
}
static int con_row_sprites(uint8_t c[EB_H][EB_W], int g, int gy, int line[EB_H + 16])
{
    int n = 0;
    for (int ty = -gy; ty < EB_H; ty += 8)
        for (int x = con_next(c, g, ty, 0); x >= 0; x = con_next(c, g, ty, x + 8)) { ++n; for (int y = 0; y < 8; ++y) ++line[ty + 8 + y]; }
    return n;
}
static int make_concrete(int s, int t, uint16_t ids[MAXID], int *nid)
{
    static uint8_t c[EB_H][EB_W];
    if (s_nk == MAXK || s_nf + CF_N + CF_INTRO > MAXF) return 0;
    Mm2Kind *kd = &s_kind[s_nk];
    memset(kd, 0, sizeof *kd);
    memset(&s_con, 0, sizeof s_con);
    kd->type = T_CONC; kd->game = 9; kd->name = k_type[t].name; kd->hp = k_type[t].hp; kd->contact = k_type[t].contact; kd->buster = 1;
    kd->hit_w = k_type[t].w; kd->hit_h = k_type[t].h; kd->frames = CF_N + CF_INTRO;
    kd->frame = (uint16_t)(MM6_EN9X_FBASE + s_nf); kd->anim = (uint16_t)(MM6_EN9X_ABASE + s_na); kd->nanims = 2;
    for (int i = 0; i < CF_N; ++i) {
        int body = i < CF_BODY;
        uint16_t *to = body ? s_con.ids[i] : ids;
        int *n = body ? &s_con.n[i] : nid;
        s_free = EB_H; s_under = 0;
        if (!layout_canvas(k_type[t].set, (unsigned)i, c)) return 0;
        const int by = s_under < s_free ? s_under : s_free;      /* (as in make_master: the block reaches below the canvas) */
        if (by > 0) { s_up = EB_Y - by; const int ok = layout_canvas(k_type[t].set, (unsigned)i, c); s_up = EB_Y; if (!ok) return 0; }
        for (int y = 0; y < EB_H; ++y)                   /* to colours 9-11 (row 2) and 13-15 (row 3) */
            for (int x = 0; x < EB_W; ++x) {
                int v = c[y][x], g = (v - 1) >> 2, k = ((v - 1) & 3) + 1;
                if (!v) continue;
                if (k == 1) g = body ? 2 : 3;            /* black: whichever the picture has more of */
                else if (g == 1) g = 2;
                c[y][x] = (uint8_t)(4 * g + k);
            }
        Mm2Frame *fr = &s_frame[s_nf++];
        fr->spr = MM6_EN9X_SBASE + s_ns; fr->n = 0; fr->dur = 8;
        int gy[4] = {0}, best = 1 << 30;
        for (int a = 0; a < 64; ++a) {                   /* the two layers' rows: the fewest sprites over 8 a line, then the fewest */
            int line[EB_H + 16] = {0}, n2 = con_row_sprites(c, 2, a & 7, line) + con_row_sprites(c, 3, a >> 3, line);
            for (int y = 0; y < EB_H + 16; ++y) if (line[y] > 8) n2 += 1000 * (line[y] - 8);
            if (n2 < best) { best = n2; gy[2] = a & 7; gy[3] = a >> 3; }
        }
        for (int g = 3; g >= 2; --g)
            for (int ty = -gy[g]; ty < EB_H; ty += 8)
                for (int tx = con_next(c, g, ty, 0); tx >= 0; tx = con_next(c, g, ty, tx + 8)) {
                    uint8_t px4[32] = {0}, row[4] = {0, 0, 0, 0};
                    row[g] = (uint8_t)g;
                    for (int y = 0; y < 8; ++y)
                        for (int x = 0; x < 8; ++x) {
                            int X = tx + x, Y = ty + y;
                            if (X < EB_W && Y >= 0 && Y < EB_H) px4[y * 4 + x / 2] |= (uint8_t)(c[Y][X] << (x & 1 ? 4 : 0));
                        }
                    int id = add_tile(px4, row, g), j = 0;
                    if (id < 0 || s_ns == MAXS) return 0;
                    while (j < *n && to[j] != id) ++j;
                    if (j == MAXID) return 0;
                    if (j == *n) to[(*n)++] = (uint16_t)id;
                    Mm2Spr *o = &s_spr[s_ns++];
                    o->x = (int8_t)(tx - EB_X); o->y = (int8_t)(ty - EB_Y + (by > 0 ? by : 0) - (body ? k_type[t].cy : 0));
                    o->chr = (uint8_t)j; o->attr = (uint8_t)g; fr->n++;
                }
    }
    s_con.fixed = *nid;
    int most = 0;
    for (int i = 0; i < CF_BODY; ++i) {
        const Mm2Frame *fr = &s_frame[kd->frame - MM6_EN9X_FBASE + i];
        for (unsigned q = 0; q < fr->n; ++q) s_spr[fr->spr - MM6_EN9X_SBASE + q].chr += (uint8_t)*nid;
        if (s_con.n[i] > most) most = s_con.n[i];
    }
    *nid += most;
    for (int i = 0; i < CF_INTRO; ++i) {                 /* (the same sprites again: build() must not shift them twice) */
        s_frame[s_nf] = s_frame[kd->frame - MM6_EN9X_FBASE + k_con_intro[i].pic];
        s_frame[s_nf++].dur = k_con_intro[i].dur;
    }
    if (getenv("MM6X_DEBUG")) fprintf(stderr, "[enemies9x] Concrete Man: %d + %d sprite tiles\n", s_con.fixed, most);
    Mm2Anim *a = &s_anim[s_na];
    s_na += 2;
    a[0].id = 0; a[0].first = 0; a[0].n = CF_N;
    a[1].id = 1; a[1].first = CF_N; a[1].n = CF_INTRO;
    s_kt[s_nk] = (uint16_t)t;
    s_st[s].kind[s_st[s].def.nkinds++] = (uint16_t)(MM6_EN9X_KBASE + s_nk++);
    return 1;
}
#define MM9X_MASTER_TABLE
#include "mm6_masters9x.h"
/* The seven other Robot Masters (k_master): as few sprites as a picture can take. Its colours go to the rows k_master says;
 * a colour several rows have (black, mostly) goes to one of them, the best for the picture, and each row's 8 x 8 cuts are
 * placed anew. Their tiles are loaded as needed, like the enemies'. */
static int s_late7;                                      /* [MM7] into the last room's list (e7_make) */
/* A tile's number in its stage, 256 and on, is in the sprite's tile byte and in its attribute's bits 2-4, which the NES has no use for: 1792 of them. In
 * MM7's stages with more than that (Shade Man's, Wily 3: no picture is ever upside down there) bit 7 is another: twice as many ($800-$8FF cannot be: bits
 * 2-4 at 0 are a real tile number). In the others it turns a sprite over, as ever (Turbo Man's hanging flames, the cockroaches on Junk Man's ceilings). */
static int many_tiles(int s) { return is7(s) && (s_st[s].nvt > MAXV / 2 || s_st[s].nvt2 > MAXV / 2); }
static unsigned most_tiles(int s) { return is7(s) ? MAXV : MAXV / 2; }
static unsigned tile_num(unsigned i) { return 256 + i + (i >= MAXV / 2 ? 256 : 0); }
static unsigned num_at(unsigned v) { return v - (v >= 0x900 ? 512 : 256); }   /* the way back */
static uint8_t num_attr(unsigned v) { return (uint8_t)((v >> 8 & 7) << 2 | (v >> 11) << 7); }
static unsigned attr_num(int s, int attr, int tile) { const unsigned h = (unsigned)attr >> 2 & 7; return h << 8 | (unsigned)tile | (h && attr & 0x80 && many_tiles(s) ? 0x800u : 0); }
static int place_tile(int s, int id)                     /* its number in the stage, -1 full */
{
    uint16_t *vt = s_late7 ? s_st[s].vt2 : s_st[s].vt, *n = s_late7 ? &s_st[s].nvt2 : &s_st[s].nvt;
    unsigned v = 0;
    while (v < *n && vt[v] != id) ++v;
    if (v == most_tiles(s)) return -1;
    if (v == *n) vt[(*n)++] = (uint16_t)id;
    return (int)tile_num(v);
}
/* a number's tile now, NULL none */
static const uint8_t *placed_tile(int s, unsigned v)
{
    const M4Layout *L = s_st[s].nvt2 ? mm6x9_layout(s) : NULL;
    const int late = L && (R(0x57) >= L->pages - 1 || (mm6_wily7h_guest() >= 0 && s != mm6x_x9_stage(mm6_crossover_current())));   /* (or his rematch in Wily 4) */
    const unsigned i = num_at(v);
    return v < 256 || i >= (late ? s_st[s].nvt2 : s_st[s].nvt) ? NULL : s_chr + (late ? s_st[s].vt2 : s_st[s].vt)[i] * 16;
}
enum { SOLAR10_PICS = 15 };
static int solar_canvas10(unsigned i, uint8_t c[EB_H][EB_W]);          /* [MM10] mm6_b10_solar.h */
static int capsule_canvas10(unsigned i, uint8_t c[EB_H][EB_W]);        /* [MM10] mm6_c10_capsule.h */
enum { BLOCK10_PICS = 34 };
static int block_canvas10(unsigned i, uint8_t c[EB_H][EB_W]);          /* [MM10] mm6_c10_block.h */
enum { MACHINE10_PICS = 31 };
static int machine_canvas10(unsigned i, uint8_t c[EB_H][EB_W]);        /* [MM10] mm6_c10_machine.h */
static int make_master(int s, int t)
{
    static uint8_t raw[EB_H][EB_W], c[EB_H][EB_W], best_c[EB_H][EB_W];
    const int b = master_of(k_type[t].type);
    if (is_e7(k_type[t].id)) { int n = 0; return e7_make(s, t, NULL, &n); }   /* [MM7] */
    uint32_t nd;
    const uint8_t *d = part(F_DAT, k_type[t].set, &nd);
    if (b < 0 || !d || nd < 8 || s_nk == MAXK || be32(d) + 6 > nd) return 0;
    const int dragon = k_type[t].type == T_DRAGON;
    const unsigned all = dragon ? DRAGON_PICS : be16(d + be32(d) + 4) / 4u, nin = k_master[b].nintro;
    const int twin = k_type[t].type == T_TWIN;         /* (the rest of the two's sets is only drawn into the background) */
    const int wily = k_type[t].type == T_WILY;
    const int fake = k_type[t].type == T_FAKE;         /* (one more: his bullet, the common one) */
    const int solar = k_type[t].type == T_SOLAR10;     /* (some more: the intro's, with his sun) */
    const int machine = k_type[t].type == T_MACHINE10; /* (only its shots; the rest is drawn into the background) */
    const int capsule = k_type[t].type == T_CAPSULE10; /* (and the common pellet) */
    const int bdevil = k_type[t].type == T_BLOCK10;    /* (the rest of its set is only drawn into the background) */
    const unsigned frames = machine ? MACHINE10_PICS : bdevil ? BLOCK10_PICS : solar ? SOLAR10_PICS : capsule ? 22 : fake ? FAKE_SHOT + 1 : wily ? WILY_PICS : twin ? 12 : k_type[t].type == T_SHARK && all > 32 ? 32 : all;
    if (!frames || frames > (k_type[t].type == T_SHEEP10 || bdevil ? 34u : 32u) || s_nf + frames + nin > MAXF) return 0;
    Mm2Kind *kd = &s_kind[s_nk];
    memset(kd, 0, sizeof *kd);
    kd->type = k_type[t].type; kd->game = 9; kd->name = k_type[t].name; kd->hp = k_type[t].hp; kd->contact = k_type[t].contact; kd->buster = 1;
    kd->hit_w = k_type[t].w; kd->hit_h = k_type[t].h; kd->frames = (uint8_t)(frames + nin);
    kd->frame = (uint16_t)(MM6_EN9X_FBASE + s_nf); kd->anim = (uint16_t)(MM6_EN9X_ABASE + s_na); kd->nanims = 2;
    for (unsigned i = 0; i < frames; ++i) {
        Mm2Frame *fr = &s_frame[s_nf++];
        fr->spr = MM6_EN9X_SBASE + s_ns; fr->n = 0; fr->dur = 8;
        if (i < 32 && k_master[b].unused >> i & 1) continue;
        /* (most of his pictures stand on the origin, what he throws lies round it: one that reaches below the canvas moves up in it. It lost
         * its lower rows until 0.99.3: Galaxy Man's open hole, Blade Man's blades, Tornado Man's tornadoes, the stone head: issue 51) */
        int up = k_master[b].up, ok = 0, least = 1 << 30, gy[4] = {0};
        for (int again = 0; again < 2; ++again) {
            s_up = up; s_free = EB_H; s_under = 0;
            ok = machine ? machine_canvas10(i, raw) : bdevil ? block_canvas10(i, raw) : solar ? solar_canvas10(i, raw) : capsule ? capsule_canvas10(i, raw) : dragon ? dragon_canvas(i, raw) : wily ? wily_canvas(i, raw) : fake && i == FAKE_SHOT ? layout_canvas(0, 25, raw) : layout_canvas(k_type[t].set, !twin ? i : i < 9 ? 90 + i : 9 + i, raw);
            const int by = s_under < s_free ? s_under : s_free;
            if (!ok || by <= 0) break;
            if (getenv("MM6X_DEBUG") && !again) fprintf(stderr, "[enemies9x] %s picture %u: %d rows below the canvas, %d free above\n", k_type[t].name, i, s_under, s_free);
            up -= by;
        }
        if (twin && i >= 9) for (int y = 0; y < EB_H; ++y) for (int x = 0; x < EB_W; ++x) if (raw[y][x] != 12) raw[y][x] = 0;   /* (of its eye only the red) */
        s_up = EB_Y;
        if (!ok) return 0;
        /* what was best for this picture in another of the three modes: the search is most of the loading time */
        static struct { uint64_t raw; int8_t way, gy[4]; } known[sizeof k_master / sizeof k_master[0]][40];
        uint64_t h = 14695981039346656037ull;
        for (int y = 0; y < EB_H; ++y) for (int x = 0; x < EB_W; ++x) h = (h ^ raw[y][x]) * 1099511628211ull;
        const int again = known[b][i].raw == h ? known[b][i].way : -1;
        int won = 0;
        for (int way = again < 0 ? 0 : again; way < (again < 0 ? 27 : again + 1); ++way) {   /* black's, white's and the third colour's row */
            int r[3] = {way % 3 + 1, way / 3 % 3 + 1, way / 9 + 1}, n = 0, g0[4] = {0};
            if (!k_master[b].white[r[1]] || (r[0] == 2 && (k_master[b].to[11] == 0x21 || k_master[b].row2[0] >= 16))) continue;   /* (row 2 without black: the stone head, Solar Man) */
            if (k_master[b].other[2] ? !k_master[b].other[r[2]] : r[2] > 1) continue;
            for (int y = 0; y < EB_H; ++y)
                for (int x = 0; x < EB_W; ++x) {
                    int v = raw[y][x], to = v ? k_master[b].to[v] : 0;
                    if (to >= F_BLACK) { int f = to - F_BLACK; to = r[f] << 4 | (f == 0 ? 1 : f == 1 ? k_master[b].white[r[1]] : k_master[b].other[r[2]]); }
                    c[y][x] = (uint8_t)(to ? 4 * (to >> 4) + (to & 15) : 0);
                }
            if (again >= 0) { for (int g = 0; g < 4; ++g) gy[g] = known[b][i].gy[g]; memcpy(best_c, c, sizeof c); won = way; break; }
            for (int g = 1; g < 4 && n < least; ++g) {   /* (no better than the best: the rest does not matter) */
                int few = 1 << 30;
                for (int a = 0; a < 8; ++a) {
                    int line[EB_H + 16] = {0}, n2 = con_row_sprites(c, g, a, line);
                    if (n2 < few) { few = n2; g0[g] = a; }
                }
                n += few;
            }
            if (n < least) { least = n; won = way; memcpy(gy, g0, sizeof gy); memcpy(best_c, c, sizeof c); }
        }
        known[b][i].raw = h; known[b][i].way = (int8_t)won;
        for (int g = 0; g < 4; ++g) known[b][i].gy[g] = (int8_t)gy[g];
        const int dy = up + (i >= 32 || k_type[t].free >> i & 1 ? 0 : k_type[t].cy);
        for (int g = 1; g < 4; ++g)
            for (int ty = -gy[g]; ty < EB_H; ty += 8)
                for (int tx = con_next(best_c, g, ty, 0); tx >= 0; tx = con_next(best_c, g, ty, tx + 8)) {
                    static const uint8_t row[4] = {0, 1, 2, 3};
                    uint8_t px4[32] = {0};
                    for (int y = 0; y < 8; ++y)
                        for (int x = 0; x < 8; ++x) {
                            int X = tx + x, Y = ty + y;
                            if (X < EB_W && Y >= 0 && Y < EB_H) px4[y * 4 + x / 2] |= (uint8_t)(best_c[Y][X] << (x & 1 ? 4 : 0));
                        }
                    int id = add_tile(px4, row, g), v = id < 0 ? -1 : place_tile(s, id);
                    if (v < 0 || s_ns == MAXS) return 0;
                    Mm2Spr *o = &s_spr[s_ns++];
                    o->x = (int8_t)(tx - EB_X); o->y = (int8_t)(ty - dy);
                    o->chr = (uint8_t)v; o->attr = (uint8_t)(g | v >> 8 << 2); fr->n++;
                }
    }
    for (unsigned i = 0; i < nin; ++i) {
        s_frame[s_nf] = s_frame[kd->frame - MM6_EN9X_FBASE + k_master[b].intro[i].pic];
        s_frame[s_nf++].dur = k_master[b].intro[i].dur;
    }
    Mm2Anim *a = &s_anim[s_na];
    s_na += 2;
    a[0].id = 0; a[0].first = 0; a[0].n = (uint8_t)frames;
    a[1].id = 1; a[1].first = (uint8_t)frames; a[1].n = (uint8_t)nin;
    s_kt[s_nk] = (uint16_t)t;
    s_st[s].kind[s_st[s].def.nkinds++] = (uint16_t)(MM6_EN9X_KBASE + s_nk++);
    return 1;
}
static int is_boss(int t) { return k_type[t].type == T_CONC || master_of(k_type[t].type) >= 0; }
/* the NES colours of group g of a kind's palette */
static const uint8_t *s_vpal;                            /* [MM10] vpal[] of the stage being built or shown */
/* [MM10] the palette of a set for the parameter in a type record: the n-th, the frozen look (0073EE white ACE6FF) not counted */
static int pal10(unsigned set, unsigned n)
{
    uint32_t len;
    const uint8_t *f = part(F_FNT, set, &len);
    const uint32_t at = f && len >= 20 ? 20 + be16(f + 4) * 8u : 0;
    for (unsigned i = 0; at && at + 32 * (i + 1) <= len; ++i) {
        int ice = 0;
        for (unsigned q = 1; q < 16; ++q) { const unsigned c = be16(f + at + 32 * i + 2 * q) >> 1; ice |= c == 0x1DD ? 1 : c == 0x579F ? 2 : 0; }
        if (ice != 3 && !n--) return (int)i;
    }
    return -1;
}
static const uint8_t *set_palette(int t)                 /* the 16 colours of k_type[t], NULL none */
{
    uint32_t n;
    const int g10 = s_g10;
    s_g10 = id10(k_type[t].id);                          /* [MM10] its kinds' sets are in its files */
    const uint8_t *f = part(F_FNT, k_type[t].set, &n);
    s_g10 = g10;
    uint32_t pal = f && n >= 20 ? 20 + be16(f + 4) * 8u : 0;
    if (pal) pal += 32u * (s_vpal && s_vpal[t] ? s_vpal[t] - 1u : k_type[t].pal);
    return !pal || pal + 32 > n ? NULL : f + pal;
}
static int set_colours(int t, int g, uint8_t c[3])
{
    if (is_e7(k_type[t].id)) { memcpy(c, col7(k_type[t].type, g), 3); return 1; }   /* [MM7] */
    const uint8_t *pal = set_palette(t);
    if (!pal) return 0;
    const int b = master_of(k_type[t].type), g10 = s_g10;
    for (int i = 0; i < 3; ++i) {
        unsigned n1 = b < 0 ? pump10_colour(k_type[t].type, (unsigned)(4 * g + 1 + i)) : g == 2 ? k_master[b].row2[i] : k_master[b].row3[i];
        const uint8_t *m = map10(k_type[t].type, 0);
        for (unsigned q = 1; m && q < 16; ++q) if (m[q] == 4 * g + 1 + i) { n1 = q; break; }
        unsigned v = be16(pal + 2 * n1);
        if (b >= 0 && n1 >= 16) {                        /* [MM10] 16 + a colour of the set after his (Commando Man's bombs) */
            uint32_t n2;
            s_g10 = id10(k_type[t].id);
            const uint8_t *f2 = part(F_FNT, k_type[t].set + 1u, &n2);
            s_g10 = g10;
            const uint32_t at = f2 && n2 >= 20 ? 20 + be16(f2 + 4) * 8u + 2 * (n1 - 16) : 0;
            v = at && at + 2 <= n2 ? be16(f2 + at) : 0;
        }
        c[i] = mm6_select_mm9_color(v);
    }
    return 1;
}
/* Fake Man's face for the stage select: 32 x 32 NES colours (the salute, from the cap to the chest); 0 = no files */
int mm6_en9x_fake_portrait(uint8_t img[32][32])
{
    uint32_t n;
    const uint8_t *f = part(F_FNT, FAKE_SET, &n);
    if (!f) return 0;
    const uint8_t *pal = f + 20 + be16(f + 4) * 8u;
    memset(img, 0, 32 * 32);
    if (!layout_put(FAKE_SET, 15, img[0], 32, 32, 17, 38)) return 0;
    for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) img[y][x] = img[y][x] ? mm6_select_mm9_color(be16(pal + 2 * img[y][x])) : 0x0F;
    return 1;
}
/* [MM10] the special stages' bosses likewise: the picture's top 32 lines, its middle */
int mm6_en10x_portrait(int i, uint8_t img[32][32])
{
    static const struct { uint8_t set, pic; } k[3] = {{0x63, 0}, {0x61, 6}, {0x64, 0}};
    static uint8_t c[96][96];
    uint32_t n;
    const int g10 = s_g10;
    s_g10 = 1;
    memset(c, 0, sizeof c); memset(img, 0x0F, 32 * 32);
    const uint8_t *f = part(F_FNT, k[i].set, &n);
    const int ok = f && layout_put(k[i].set, k[i].pic, c[0], 96, 96, 48, 72);
    s_g10 = g10;
    if (!ok) return 0;
    const uint8_t *pal = f + 20 + be16(f + 4) * 8u;
    int top = 96, x0 = 96, x1 = 0;
    for (int y = 0; y < 96; ++y) for (int x = 0; x < 96; ++x) if (c[y][x]) { if (y < top) top = y; if (y < top + 32) { if (x < x0) x0 = x; if (x > x1) x1 = x; } }
    x0 = (x0 + x1 + 1) / 2 - 16;
    for (int y = 0; y < 32; ++y)
        for (int x = 0; x < 32; ++x) {
            const int v = top + y < 96 && x0 + x >= 0 && x0 + x < 96 ? c[top + y][x0 + x] : 0;
            if (v) img[y][x] = mm6_select_mm9_color(be16(pal + 2 * v));
        }
    return 1;
}
/* the row (0 none, 1-3) of colour group g of kind t in stage s */
static int row_of(int s, int t, int g) { int r = k_type[t].row[g] & 3; return r >= 2 && s_st[s].flip[t] ? r ^ 1 : r; }
/* the colours kind t wants in rows 2 and 3 join pal[] (have[] = the rows taken); 0 = another kind's are there (they stay) */
static int want_rows(int s, int t, uint8_t pal[2][3], uint8_t have[2])
{
    int ok = 1;
    for (int g = 0; g < 4; ++g) {
        int r = row_of(s, t, g) - 2;
        uint8_t c[3];
        if (!(k_type[t].row[g] & OWN)) continue;
        if (!set_colours(t, g, c)) return 0;
        if (have[r] && memcmp(pal[r], c, 3)) { ok = 0; continue; }
        memcpy(pal[r], c, 3); have[r] = 1;
    }
    return ok;
}
static int wish_group(int t) { for (int g = 0; g < 4; ++g) if (k_type[t].row[g] & WISH) return g; return -1; }
/* set's place in the stage's list (a new one with add), -1 none */
static int wish_no(int s, int t, int add)
{
    if (wish_group(t) < 0) return -1;
    for (int o = 0; o < s_st[s].nwish; ++o) if (k_type[s_st[s].wkind[o]].set == k_type[t].set) return o;
    if (!add || s_st[s].nwish == NWISH) return -1;
    s_st[s].wkind[s_st[s].nwish] = (uint8_t)t;
    return s_st[s].nwish++;
}
/* the kinds that cannot have their own colours with the others of their page (and the next), all pages of a stage */
static int row_clashes(int s, const Kinds *near, int pages)
{
    int n = 0;
    for (int q = 0; q < pages; ++q) {
        uint8_t pal[2][3], have[2] = {0, 0};
        for (int t = 0; t < NTYPE; ++t) if (kin(&near[q], t) && !want_rows(s, t, pal, have)) ++n;
    }
    return n;
}

#define HEAD 12                                          /* Mega Man's half height (MM6 hitbox $00) */
static int wall(const Obj *o, int x, int y);
static int touches_player(const Obj *o, int w, int h);
static int child(const Obj *o, int x, int y, int right, int phase);
static int child_as(const Obj *o, unsigned type, int x, int y, int right, int phase);
static uint8_t *sram(void);
static int pl_alive(void);
static void no_input(int last);
static void held_input(int last);
static int floor_stun(void);
static uint32_t isqrt(uint32_t);
static void box(Obj *o, int cls, int damage, int w, int h);
/* MM9's effect, or MM6's without MM9's sound file */
#define SFX9(id, mm6) do { if (!mm6_music9_sfx(id)) SOUND(mm6); } while (0)
static int on_sky(uint16_t a);                              /* the rising blocks, below */
#include "mm6_gimmicks9x.h"

static Mm2Kind *new_kind(int s, int t, int frames)
{
    if (s_nk == MAXK) return NULL;
    Mm2Kind *kd = &s_kind[s_nk];
    memset(kd, 0, sizeof *kd);
    kd->type = k_type[t].type; kd->game = 9; kd->name = k_type[t].name; kd->hp = k_type[t].hp; kd->contact = k_type[t].contact; kd->buster = 1;
    kd->hit_w = k_type[t].w; kd->hit_h = k_type[t].h;
    kd->frame = (uint16_t)(MM6_EN9X_FBASE + s_nf); kd->frames = (uint8_t)frames; kd->anim = (uint16_t)(MM6_EN9X_ABASE + s_na); kd->nanims = 1;
    Mm2Anim *a = &s_anim[s_na++];
    a->id = 0; a->first = 0; a->n = (uint8_t)frames;
    s_kt[s_nk] = (uint16_t)t;
    s_st[s].kind[s_st[s].def.nkinds++] = (uint16_t)(MM6_EN9X_KBASE + s_nk++);
    return kd;
}
#define E7_MAKE
#include "mm6_e7.h"                                      /* [MM7] */
#undef E7_MAKE
static int make_blank(int s, int t)                      /* one empty picture */
{
    if (s_nf == MAXF || !new_kind(s, t, 1)) return 0;
    s_frame[s_nf].spr = MM6_EN9X_SBASE + s_ns; s_frame[s_nf].n = 0; s_frame[s_nf++].dur = 8;
    return 1;
}
/* The Met under a 1-UP: the 1-UP alone, raised with the Met under it, the pellet. (Set 1 has Mega Man's colours: row 0) */
static int make_met_up(int s, int t, uint16_t ids[MAXID], int *nid)
{
    static const uint8_t up[4] = {0, 1, 1, 1}, row1[4] = {1, 1, 1, 1};
    const int dy = -k_type[t].cy;
    if (!new_kind(s, t, 3)) return 0;
    s_row0 = 1;
    int ok = foreign_frame(1, 13, dy, up, ids, nid) && foreign_frame(1, 14, dy, up, ids, nid);
    s_row0 = 0;
    if (!ok || !make_frame(2, 3, dy, k_type[t].row, ids, nid)) return 0;
    --s_nf; s_frame[s_nf - 1].n = (uint8_t)(s_frame[s_nf - 1].n + s_frame[s_nf].n);   /* (their sprites follow each other) */
    return foreign_frame(0, 25, 0, row1, ids, nid);
}

static const struct { uint8_t s, page, type; } k_guard[] = {{8, 23, T_PUSHER}, {9, 25, T_SHARK}, {9, 24, T_SHARK}, {9, 23, T_SHARK}, {10, 28, T_TWIN}, {11, 18, T_WILY},
#define B10_GUARD
#include "mm6_b10_all.h"
#undef B10_GUARD
};
static const struct { uint8_t s; uint16_t type; } k_mate10[] = {     /* [MM10] what a Robot Master makes, when it is a kind of its own */
#define B10_MATES
#include "mm6_b10_all.h"
#undef B10_MATES
#define E7_MATES
#include "mm6_e7.h"                                      /* [MM7] */
#undef E7_MATES
    {0xFF, 0}};
static int bomb_add10(int page, int x, int y);           /* [MM10] (mm6_e10_special.h) */
static int ice_add10(int s, int page, int x, int y, int variant);   /* [MM10] (mm6_e10_chill.h) */
static int build_(int s);
static int build(int s) { s_g10 = is10(s); int ok = build_(s); s_g10 = 0; return ok; }   /* [MM10] its files while its stage is built */
static int build_(int s)
{
    const M4Layout *L = mm6x9_layout(s);
    memset(&s_st[s], 0, sizeof s_st[s]);
    s_vpal = s_st[s].vpal;
    Mm2Stage *g = &s_st[s].def;
    static const char *const names[NST] = {"magma", "hornet", "galaxy", "tornado", "jewel", "splash", "plug", "concrete", "wily9-1", "wily9-2", "wily9-3", "wily9-4", "special9",
        [MM6X_X9_MM7] = "burst7", "spring7", "freeze7", "slash7", "cloud7", "junk7", "turbo7", "shade7", "wily7-1", "wily7-2", "wily7-3", "wily7-4", [MM6X_X9_MM10] = "blade", "pump", "chill", "commando", "sheep", "strike", "nitro", "solar", "wily10-1", "wily10-2", "wily10-3", "wily10-4", "wily10-5", "special10-1", "special10-2", "special10-3"};
    g->name = names[s] ? names[s] : is10(s) ? "endless10" : "endless9";   /* [E9] */
    uint32_t n;
    const uint8_t *w = part(F_WSC, (unsigned)s + 1, &n);
    if (!L || !w || n < 16) return 0;
    uint32_t p = be32(w + 4), end = be32(w + 8);
    if (p < 16 || p > end || end > n) return 0;
    int kind_of[NTYPE], nid[NTYPE] = {0}, base[NTYPE];
    static uint16_t ids[NTYPE][MAXID];
    Kinds on[M4_MAX_PAGES] = {{{0}}}, in[MAXR] = {{{0}}};      /* the kinds placed on a page / drawn in a room */
    for (int t = 0; t < NTYPE; ++t) kind_of[t] = -1;
    for (; p + 8 <= end; p += 8) {
        unsigned x = be16(w + p + 2), y = be16(w + p + 4), ty = be16(w + p + 6);
        if (16 + 12 * (ty + 1) > be32(w + 4)) continue;
        int t = 0, page = mm6x9_page_of(s, (int)(x >> 8), (int)(y / 224));
        const uint32_t raw = be32(w + 16 + 12 * ty), id = s_g10 && raw >> 8 != 0x020600u ? M10(raw) : raw;   /* [MM10] (items as MM9's) */
        while (t < NTYPE && k_type[t].id != type_of(id) + ((id == 0x01022c00u || id == 0x01021b00u || type_of(id) == M10(0x01021d00u) || id >> 8 == M10(0x01020600u) >> 8 || id == M10(0x01020e00u)) && w[16 + 12 * ty + 4] == 1) + (id == M10(0x01022300u) && w[16 + 12 * ty + 4] == 2)) ++t;
        if (page < 0) continue;                          /* a room off the route */
        int item = id >> 8 == 0x020600u && id % 256 < 16 && mm6_en9x_item((uint8_t)(T_ITEM + id % 256)) >= 0;
        if (!item && t == NTYPE) {                       /* not here yet */
            if (mm6x_is_end10(MM6X_MM10_FIRST + s - MM6X_X9_MM10) && getenv("MM6X_DEBUG") && raw >> 8 != 0x010500u && raw >> 8 != 0x010518u) fprintf(stderr, "[enemies9x] stage %d page %d: no kind for %08x\n", s, page, raw);
            continue;
        }
        if (s == 9 && s_mode == 2 && !item && (k_type[t].type == T_FISH || k_type[t].type == T_MINE || k_type[t].type == T_SAUCER)) {
            unsigned l = 0;                              /* MM6's lists end at 128 entries, Wily 2 has 150 in Superhero Mode: one above the other they share one */
            while (l < g->nobj && (s_st[s].obj[l].screen != page || s_st[s].obj[l].x != (uint8_t)x || s_st[s].obj[l].type != k_type[t].type)) ++l;
            if (l < g->nobj && s_st[s].nmate < MAXMATE) {
                s_st[s].mate[s_st[s].nmate].lead = (uint8_t)l; s_st[s].mate[s_st[s].nmate].y = (uint8_t)(y % 224 + 16);
                s_st[s].mate[s_st[s].nmate++].par = (uint8_t)id;
                continue;
            }
        }
        if (!item && k_type[t].type == T_ICEBLOCK10) {   /* [MM10] cells of the map, too many for MM6's list: the stage's tick looks after them */
            if (!ice_add10(s, page, (int)(x & 255), (int)(y % 224 + 16), (int)(id & 255))) return 0;
            if (kind_of[t] < 0) { kind_of[t] = (int)s_nk; if (!make_kind(s, t, ids[t], &nid[t])) return 0; }
            kadd(&on[page], t);
            continue;
        }
        if (!item && k_type[t].type == T_BOMB10) {       /* [MM10] likewise */
            if (!bomb_add10(page, (int)(x & 255), (int)(y % 224 + 16))) return 0;
            if (kind_of[t] < 0) { kind_of[t] = (int)s_nk; if (!make_blank(s, t)) return 0; }
            kadd(&on[page], t);
            continue;
        }
        if (g->nobj == MAXO) return 0;
        s_st[s].par[g->nobj] = (uint8_t)id; s_st[s].par2[g->nobj] = w[16 + 12 * ty + 4];
        Mm2Obj *o = &s_st[s].obj[g->nobj++];             /* (an item is drawn by MM6: no kind, no room) */
        o->screen = (uint8_t)page; o->x = (uint8_t)x; o->y = (uint8_t)(y % 224 + 16);
        o->type = item ? (uint8_t)(T_ITEM + id % 256) : k_type[t].type;
        if (item && w[16 + 12 * ty + 4] == 2) o->y = (uint8_t)item_floor(s, page, o->x, o->y, (int)(id % 256));
        if (item) continue;
        if (kind_of[t] < 0) {
            /* ([E10] the blocks that come and go: 5-9 colours 3, 10-14 colours 4, $800BE038) */
            const int pl = s >= MM6X_X9_MM10 + 8 && k_type[t].set ? pal10(k_type[t].set, k_type[t].type == T_BOONE10 && (id & 255) > 4 ? ((id & 255) - 5) / 5 + 3 : w[16 + 12 * ty + 4]) : -1;
            if (pl >= 0 && pl != k_type[t].pal) s_st[s].vpal[t] = (uint8_t)(pl + 1);   /* [MM10] the castle's: other colours than in the Robot Master's stage */
            kind_of[t] = (int)s_nk;
            if (!(master_of(k_type[t].type) >= 0 ? make_master(s, t) : is_ele(t) ? make_elephant(s, t, &nid[t]) : k_type[t].type == T_SWING ? make_swing(s, t, ids[t], &nid[t]) : k_type[t].type == T_BRICK || k_type[t].type == T_CBLOCK10 || k_type[t].type == T_CAR10 || k_type[t].type == T_PRESS10 || k_type[t].type == T_STORM10L || k_type[t].type == T_STORM10R ? make_blank(s, t) : k_type[t].type == T_MET_UP ? make_met_up(s, t, ids[t], &nid[t]) : k_type[t].type == T_LAVA || k_type[t].type == T_FLOW ? make_drip(s, t, ids[t], &nid[t]) : make_kind(s, t, ids[t], &nid[t]))) { if (getenv("MM6X_DEBUG")) fprintf(stderr, "[enemies9x] %s: %s not made\n", g->name, k_type[t].name); return 0; }
        }
        kadd(&on[page], t);
    }
    for (int page = 0; s == MM6X_X9_MM10 + 10 && page < L->pages; ++page) {   /* [MM10] Wily 3's lift: its pictures on every page of its shafts (tick_wily3 makes it) */
        int t = 0;
        if (mm6x10_lift(s, page, NULL, NULL) < 0) continue;
        if (g->nobj == MAXO) return 0;
        while (k_type[t].type != T_LIFT10) ++t;
        Mm2Obj *o = &s_st[s].obj[g->nobj++];
        o->screen = (uint8_t)page; o->x = 128; o->y = 120; o->type = T_LIFT10;
        if (kind_of[t] < 0) { kind_of[t] = (int)s_nk; if (!make_kind(s, t, ids[t], &nid[t])) return 0; }
        kadd(&on[page], t);
    }
    for (unsigned i = 0; i < sizeof k_guard / sizeof k_guard[0]; ++i) {   /* the castle's bosses: MM9 makes them at their doors */
        int t = 0;
        if (k_guard[i].s != s || g->nobj == MAXO) continue;
        while (k_type[t].type != k_guard[i].type) ++t;
        Mm2Obj *o = &s_st[s].obj[g->nobj++];
        o->screen = k_guard[i].page; o->x = 128; o->y = 120; o->type = k_guard[i].type;
        if (kind_of[t] < 0) { kind_of[t] = (int)s_nk; if (!make_master(s, t)) return 0; }
        kadd(&on[k_guard[i].page], t);
    }
    static const struct { uint8_t s, page, type, x, y; } mini[] = {   /* [MM10] its mini-bosses too (mm6_e10_mini.h) */
#define E10_MINI
#include "mm6_e10_all.h"
#undef E10_MINI
    };
    for (unsigned i = 0; i < sizeof mini / sizeof mini[0]; ++i) {
        int t = 0;
        if (mini[i].s != s) continue;
        if (g->nobj == MAXO) return 0;
        while (k_type[t].type != mini[i].type) ++t;
        Mm2Obj *o = &s_st[s].obj[g->nobj++];
        o->screen = mini[i].page; o->x = mini[i].x; o->y = mini[i].y; o->type = mini[i].type;
        if (kind_of[t] < 0) { kind_of[t] = (int)s_nk; if (!make_kind(s, t, ids[t], &nid[t])) return 0; }
        kadd(&on[mini[i].page], t);
        const int with = mini[i].type == T_BULB10 ? T_BOONE10 : mini[i].type == T_FIRE10 ? T_FIRE10P : 0;   /* (the bulb's steps, the second bird) */
        for (int q = 0; with && q < NTYPE; ++q) {
            if (k_type[q].type != with) continue;
            if (kind_of[q] < 0) { kind_of[q] = (int)s_nk; if (!make_kind(s, q, ids[q], &nid[q])) return 0; }
            kadd(&on[mini[i].page], q);
        }
    }
    if (!g->nobj && s < 13) return 0;                 /* [E9] an Endless arena or quiet segment may have none */
    for (int t = 0; t < NTYPE; ++t) {                    /* the Robot Master: MM6's intro puts him in the last room */
        const int b = master_of(k_type[t].type);
        if (s == 7 ? k_type[t].type != T_CONC : b < 0 || k_master[b].stage != s || !k_master[b].nintro) continue;
        kind_of[t] = (int)s_nk;
        if (!(s == 7 ? make_concrete(s, t, ids[t], &nid[t]) : make_master(s, t))) return 0;
        kadd(&on[L->pages - 1], t);
    }
    for (unsigned i = 0; k_mate10[i].s != 0xFF; ++i) {
        int t = 0;
        if (k_mate10[i].s != s) continue;
        while (k_type[t].type != k_mate10[i].type) ++t;
        if (kind_of[t] < 0) { kind_of[t] = (int)s_nk; if (!make_kind(s, t, ids[t], &nid[t])) return 0; }
        kadd(&on[L->pages - 1], t);
    }
    /* Which kinds use rows 2 and 3 the other way round: while a swap of one kind saves a colour clash */
    Kinds near[M4_MAX_PAGES];
    for (int q = 0; q < L->pages; ++q) {
        near[q] = on[q];
        if (q + 1 < L->pages && L->section[q + 1] == L->section[q]) kjoin(&near[q], &on[q + 1]);
        for (int p = 0; p < L->pages; ++p) if (mm6_tall_same(s, q, p)) kjoin(&near[q], &on[p]);   /* (a room higher than the picture: all of it) */
    }
    for (int best = row_clashes(s, near, L->pages), go = 1; best && go;) {
        go = 0;
        for (int t = 0; t < NTYPE; ++t) {
            if (kind_of[t] < 0 || is_ele(t) || is_boss(t) || (k_type[t].type >= T_MISSILE10 && k_type[t].type <= T_VENT10) || k_type[t].type == T_W3_NED7 || k_type[t].type == T_W3_NEDM7) continue;   /* ([MM10] Solar Man's have theirs chosen; [MM7] Ned's: ned_colours7) */
            s_st[s].flip[t] ^= 1;
            int n2 = row_clashes(s, near, L->pages);
            if (n2 < best) { best = n2; go = 1; } else s_st[s].flip[t] ^= 1;
        }
        if (!go && getenv("MM6X_DEBUG")) fprintf(stderr, "[enemies9x] %s: %d colour clashes left\n", g->name, best);
        for (int q = 0; !go && q < L->pages && getenv("MM6X_DEBUG"); ++q) {
            uint8_t pal[2][3], have[2] = {0, 0};
            for (int t = 0; t < NTYPE; ++t) if (kin(&near[q], t) && !want_rows(s, t, pal, have)) fprintf(stderr, "[enemies9x] %s: page %d: %s not in its colours\n", g->name, q, k_type[t].name);
        }
    }
    for (int t = 0; t < NTYPE; ++t) {                    /* (the frames were made with the table's rows) */
        if (kind_of[t] < 0 || !s_st[s].flip[t]) continue;
        const Mm2Kind *kd = &s_kind[kind_of[t]];
        for (unsigned i = 0; i < kd->frames; ++i) {
            const Mm2Frame *fr = &s_frame[kd->frame - MM6_EN9X_FBASE + i];
            for (unsigned q = 0; q < fr->n; ++q) { Mm2Spr *sp = &s_spr[fr->spr - MM6_EN9X_SBASE + q]; if (sp->attr & 2) sp->attr ^= 1; }
        }
    }
    /* Rooms (sprite tiles and colours): the pages of a section as long as the kinds of a page and of the next one,
     * which shows beside it, get along with the colours so far */
    for (int q = 0; q < L->pages; ++q) {
        Mm2Room *rm = g->nrooms ? &s_st[s].room[g->nrooms - 1] : NULL;
        Kinds k = on[q];
        if (q + 1 < L->pages && L->section[q + 1] == L->section[q]) kjoin(&k, &on[q + 1]);
        for (int p = 0; p < L->pages; ++p) if (mm6_tall_same(s, q, p)) kjoin(&k, &on[p]);
        static uint8_t have[2];
        uint8_t pal[2][3], h[2];
        int ok = rm && L->section[rm->first] == L->section[q];
        if (ok) {
            memcpy(pal, rm->pal, sizeof pal); memcpy(h, have, sizeof h);
            for (int t = 0; t < NTYPE && ok; ++t) if (kin(&k, t)) ok = want_rows(s, t, pal, h);
        }
        if (!ok) {
            if (g->nrooms == MAXR) return 0;
            rm = &s_st[s].room[g->nrooms++];
            rm->first = (uint8_t)q; memset(h, 0, sizeof h); memset(pal, 0x0F, sizeof pal);
            for (int t = 0; t < NTYPE; ++t) if (kin(&k, t)) want_rows(s, t, pal, h);   /* (a clash: the first kind's colours) */
        }
        rm->last = (uint8_t)q; kjoin(&in[g->nrooms - 1], &k);
        memcpy(rm->pal, pal, sizeof pal); memcpy(have, h, sizeof h);
    }
    /* a row nobody decides: the green of the first kind that has one there (the pit robots without a cannon) */
    for (int r = 0; r < g->nrooms; ++r)
        for (int t = 0; t < NTYPE; ++t)
            for (int q = 0; q < 4; ++q) {
                int w2 = row_of(s, t, q);
                if (kin(&in[r], t) && w2 >= 2 && !(k_type[t].row[q] & OWN) && s_st[s].room[r].pal[w2 - 2][1] == 0x0F)
                    set_colours(t, q, s_st[s].room[r].pal[w2 - 2]);
            }
    /* Sprite tiles. The elephants and Concrete Man load their own into a range of $A0-$FF. All other pictures name their
     * tiles by a number (256 up) whose high bits are in bits 2-4 of the sprite's attributes, which neither MM6 nor the
     * NES looks at: mm6_en9x_dma turns it into a tile that is in CHR-RAM when the sprites are sent. */
    for (int t = 0; t < NTYPE; ++t) {
        Kinds with = {{0}};
        if (kind_of[t] < 0) continue;
        const Mm2Kind *kd = &s_kind[kind_of[t]];
        if (master_of(kd->type) >= 0 || big7(kd->type)) continue;   /* (numbered already) */
        if (!is_ele(t) && kd->type != T_CONC) {
            uint16_t num[MAXID];
            for (int i = 0; i < nid[t]; ++i) {
                unsigned v = 0;
                while (v < s_st[s].nvt && s_st[s].vt[v] != ids[t][i]) ++v;
                if (v == most_tiles(s)) return 0;
                if (v == s_st[s].nvt) s_st[s].vt[s_st[s].nvt++] = ids[t][i];
                num[i] = (uint16_t)tile_num(v);
            }
            const int w = wish_no(s, t, 1);
            const unsigned own = kd->frames - (k_type[t].xset >= 0);   /* (the common bullet after them) */
            for (unsigned i = 0; i < kd->frames; ++i) {
                const Mm2Frame *fr = &s_frame[kd->frame - MM6_EN9X_FBASE + i];
                for (unsigned q = 0; q < fr->n; ++q) {
                    Mm2Spr *sp = &s_spr[fr->spr - MM6_EN9X_SBASE + q];
                    unsigned v = num[sp->chr];
                    if (w >= 0 && (sp->attr & 3) == 1 && i < own && !(i < 32 && k_type[t].shot >> i & 1)) s_st[s].wv[num_at(v)] = (uint8_t)(w + 1);
                    sp->chr = (uint8_t)v; sp->attr |= num_attr(v);
                }
            }
            continue;
        }
        for (int r = 0; r < g->nrooms; ++r) if (kin(&in[r], t)) kjoin(&with, &in[r]);
        for (base[t] = 0;; ++base[t]) {
            int clash = 0;
            if (base[t] + nid[t] > 96) return 0;
            for (int u = 0; u < t; ++u) clash |= is_ele(u) && !is_ele(t) && kin(&with, u) && kind_of[u] >= 0 && base[u] < base[t] + nid[t] && base[t] < base[u] + nid[u];
            if (!clash) break;
        }
        if (is_ele(t)) s_ele[k_type[t].type == T_ELE_B].base = 0xA0 + base[t];
        else s_con.base = 0xA0 + base[t] + s_con.fixed;
        for (unsigned i = 0; i < (kd->type == T_CONC ? CF_N : kd->frames); ++i) {
            const Mm2Frame *fr = &s_frame[kd->frame - MM6_EN9X_FBASE + i];
            for (unsigned q = 0; q < fr->n; ++q) s_spr[fr->spr - MM6_EN9X_SBASE + q].chr += (uint8_t)(0xA0 + base[t]);
        }
    }
    for (int r = 0; r < g->nrooms; ++r) {
        Mm2Room *rm = &s_st[s].room[r];
        rm->tiles = (uint16_t)(MM6_EN9X_TBASE + s_nt);
        for (int t = 0; t < NTYPE; ++t) {
            if (!kin(&in[r], t) || (!is_ele(t) && k_type[t].type != T_CONC)) continue;
            for (int i = base[t]; i < base[t] + nid[t]; ++i) s_st[s].keep[r][i >> 3] |= (uint8_t)(1 << (i & 7));
            if (is_ele(t)) continue;                     /* (the elephants load their own) */
            int fixed = s_con.fixed;                     /* (his body's: mm6_en9x_boss_drawn) */
            if (s_nt + (unsigned)fixed > MAXT) return 0;
            for (int i = 0; i < fixed; ++i, ++s_nt, ++rm->ntiles) { s_tile[s_nt].tile = (uint8_t)(0xA0 + base[t] + i); s_tile[s_nt].off = ids[t][i] * 16u; }
        }
        if (getenv("MM6X_DEBUG"))
            fprintf(stderr, "[enemies9x] %s: pages %d-%d kinds %llX:%016llX, %u tiles, colours %02X %02X %02X / %02X %02X %02X\n", g->name, rm->first, rm->last,
                    (unsigned long long)in[r].b[1], (unsigned long long)in[r].b[0], rm->ntiles, rm->pal[0][0], rm->pal[0][1], rm->pal[0][2], rm->pal[1][0], rm->pal[1][1], rm->pal[1][2]);
    }
    if (getenv("MM6X_DEBUG")) fprintf(stderr, "[enemies9x] %s: %u rooms, %u objects, %u kinds, %u + %u tiles loaded as needed\n", g->name, g->nrooms, g->nobj, g->nkinds, s_st[s].nvt, s_st[s].nvt2);
    for (unsigned i = 0; i < g->nkinds && getenv("MM6X_DEBUG"); ++i) {
        const Mm2Kind *kd = &s_kind[s_st[s].kind[i] - MM6_EN9X_KBASE];
        unsigned bytes = 0;
        for (unsigned a = 0; a < kd->frames; ++a) bytes += 9 + 4 * s_frame[kd->frame - MM6_EN9X_FBASE + a].n;
        fprintf(stderr, "[enemies9x] %s:   %-20s %2u frames, %5u bytes of 14080\n", g->name, kd->name, kd->frames, bytes);
    }
    return 1;
}
/* The sprites are about to be sent: each of ours gets its tile (see build). A tile stays in CHR-RAM until another needs
 * the place; what the sprites being sent show is never replaced. What is there is compared, not remembered: MM6's menu
 * and a loaded state change it. */
static struct { uint32_t now, used[96]; uint16_t have[96]; } s_dma;   /* (in every save state: which place a tile gets) */
/* does sprite row r show the colours c, or what a fade has left of them (row 1 tells how far it is: white, less $10 a step)? */
static int row_shows(int r, const uint8_t c[3])
{
    const int light = R(0x0376) == 0x0F ? 0x40 : 0x20 - R(0x0376);
    for (int i = 0; i < 3; ++i) if (R(0x0371 + 4 * r + i) != (c[i] == 0x0F || c[i] < light ? 0x0F : c[i] - light)) return 0;
    return 1;
}
static int wish_set(int s, int o, uint8_t c[3]) { const int t = s_st[s].wkind[o]; s_vpal = s_st[s].vpal; return set_colours(t, wish_group(t), c); }
/* the sprite row for tile number v of row 1: a wish's own while it is there */
static int wish_row(int s, unsigned v)
{
    uint8_t c[3];
    if (!s_st[s].wv[num_at(v)] || !wish_set(s, s_st[s].wv[num_at(v)] - 1, c)) return 1;
    return row_shows(3, c) ? 3 : row_shows(2, c) ? 2 : 1;
}
void mm6_en9x_dma(int k, int room)
{
    uint16_t *const have = s_dma.have;                   /* the number whose tile should be there, 0 none */
    uint32_t *const used = s_dma.used, now = ++s_dma.now;
    const int s = mm6x_x9_stage(k);
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (s < 0 || !s_st[s].ok || !chr || len < 0x2000) return;
    const uint8_t *keep = room >= 0 && room < s_st[s].def.nrooms ? s_st[s].keep[room] : NULL;
    uint8_t busy[96], own[96] = {0};                     /* own: a sprite that says its place itself has it (his splash's: mm6_water.c) */
    for (int i = 0; i < 96; ++i) busy[i] = keep && (keep[i >> 3] >> (i & 7) & 1);
    for (int pass = 0; pass < 3; ++pass)                 /* sprites that have their tile (sent before), tiles that are there, new ones */
        for (int a = 0x0200; a < 0x0300; a += 4) {
            const uint8_t at = R(a + 2), id = R(a + 1);
            const unsigned v = attr_num(s, at, id);
            int p = -1;
            if (R(a) >= 0xF0) continue;
            if (v < 256) { if (!pass && id >= 0xA0) { busy[id - 0xA0] = own[id - 0xA0] = 1; used[id - 0xA0] = now; } continue; }
            if (!pass) continue;
            if (!placed_tile(s, v)) { W(a, 0xF8); continue; }
            for (int i = 0; i < 96 && p < 0; ++i) if (have[i] == v && !own[i] && !(keep && (keep[i >> 3] >> (i & 7) & 1))) p = i;
            if (p < 0) {
                if (pass == 1) continue;
                for (int i = 0; i < 96; ++i) if (!busy[i] && (p < 0 || used[i] < used[p])) p = i;
                if (p < 0) { W(a, 0xF8); continue; }     /* (64 sprites, 96 tiles: only beside an elephant) */
                have[p] = (uint16_t)v;
            }
            busy[p] = 1; used[p] = now;
            const uint8_t *src = placed_tile(s, v);
            if (memcmp(chr + 0x1A00 + p * 16, src, 16)) for (unsigned b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(0x1A00 + p * 16 + (int)b), src[b]);
            W(a + 1, 0xA0 + p); W(a + 2, (at & (v >= 0x800 ? 0x60 : 0xE0)) | ((at & 3) == 1 ? wish_row(s, v) : at & 3));
        }
}
/* is the place of tile id (from $A0) in the picture on the screen, or in the one before it? */
int mm6_en9x_shows(int id) { const uint32_t at = s_dma.used[id - 0xA0]; return at && s_dma.now - at < 2; }
/* the no-flicker capture sees the sprites before that */
const uint8_t *mm6_en9x_vtile(int k, uint8_t *attr, int tile)
{
    const int s = mm6x_x9_stage(k);
    if (s < 0 || !s_st[s].ok) return NULL;
    const unsigned v = attr_num(s, *attr, tile);
    if (v >= 0x800) *attr &= 0x7F;                       /* (that bit was the number's) */
    return placed_tile(s, v);
}
/* ... and its row, for the same */
int mm6_en9x_vrow(int k, int attr, int tile)
{
    const int s = mm6x_x9_stage(k);
    const unsigned v = s < 0 ? 0 : attr_num(s, attr, tile);
    return s < 0 || !s_st[s].ok || !placed_tile(s, v) || (attr & 3) != 1 ? attr & 3 : wish_row(s, v);
}
/* EXTRA COLOURS (MM9_STAGES.md, user 2026-12-28): every enemy in its own colours, also where the console's sprite rows have no
 * room for them. Only the picture has them (mm6_sprites.c): the rows, the cartridge and the savestates are as ever. What a sprite's
 * row shows already comes from the row, and so does what the game moves there (a colour that is nobody's here: a flash).
 * The table: for each tile number of the stage, per kind and row its colours; made when a stage is first drawn. */
enum { MAXOWN = 6144, MAXHUE = 96, MAXPIC = 512 };
static struct {
    int key, n, nhue;
    int16_t head[MAXV];
    struct { uint16_t type; uint8_t row, hue, rank; int16_t next, pic; } e[MAXOWN];
    uint8_t hue[MAXHUE][3];
    int npic;
    uint8_t pic[MAXPIC + 1][64];                             /* tiles with more than one set's: per pixel its colour + TRUE_HUE, 0 nothing */
} s_own = {.key = -1};
static int own_hue(const uint8_t c[3])
{
    for (int i = 0; i < s_own.nhue; ++i) if (!memcmp(s_own.hue[i], c, 3)) return i;
    if (s_own.nhue == MAXHUE) return -1;
    memcpy(s_own.hue[s_own.nhue], c, 3);
    return s_own.nhue++;
}
/* k_type[t]'s tile px in its colours, -1 when the set `is` does for it, NOROOM */
enum { NOROOM = -3 };
static int own_pic(int t, const uint8_t px[64], int is)
{
    const uint8_t *pal = is_e7(k_type[t].id) ? NULL : set_palette(t);
    uint8_t *to = s_own.pic[s_own.npic];
    int more = 0;
    for (int i = 0; i < 64; ++i) {
        const unsigned c = px[i];
        const int own = c >= TRUE_HUE ? (int)(c & 0x3F) : c && pal ? mm6_select_mm9_color(be16(pal + 2 * (c & 15))) : 0x0F;
        more |= c && (c < 16 || c >= TRUE_HUE || own != s_own.hue[is][(c >> 4) - 1]);
        to[i] = (uint8_t)(c ? TRUE_HUE | own : 0);
    }
    if (!more) return -1;
    for (int i = 0; i < s_own.npic; ++i) if (!memcmp(s_own.pic[i], to, 64)) return i;
    return s_own.npic == MAXPIC ? NOROOM : s_own.npic++;
}
static void own_table(int s)
{
    int twice = 0;                                       /* tiles that are one tile here and two pictures there */
    s_own.key = s << 2 | s_mode; s_own.n = s_own.nhue = s_own.npic = 0;
    memset(s_own.head, 0xFF, sizeof s_own.head);
    s_vpal = s_st[s].vpal;
    for (unsigned r = 0; r < s_st[s].def.nrooms; ++r) for (int p = 0; p < 2; ++p) own_hue(s_st[s].room[r].pal[p]);
    for (unsigned i = 0; i < s_st[s].def.nkinds; ++i) {
        const unsigned at = s_st[s].kind[i] - MM6_EN9X_KBASE;
        const Mm2Kind *kd = &s_kind[at];
        const int t = s_kt[at];
        if (kd->type == T_ARC10 || kd->type == T_ARCS10) continue;   /* (the archive's colours are ar_colours's: its weapons' set has black there) */
        int hue[4], rank[4];                             /* a tile with two groups: the one with colours, not an all-black outline (a Met's) */
        if (master_of(kd->type) >= 0 && !is_e7(k_type[t].id)) continue;
        for (int g = 0; g < 4; ++g) {
            uint8_t c[3];
            hue[g] = set_colours(t, g, c) ? own_hue(c) : -1;
            rank[g] = hue[g] < 0 ? 0 : k_type[t].row[g] & WISH ? 3 : c[0] != 0x0F || c[1] != 0x0F || c[2] != 0x0F ? 2 : 1;
        }
        for (unsigned f = 0; f < kd->frames; ++f) {
            const Mm2Frame *fr = &s_frame[kd->frame - MM6_EN9X_FBASE + f];
            for (unsigned q = 0; q < fr->n; ++q) {
                const unsigned a = fr->spr - MM6_EN9X_SBASE + q, v = attr_num(s, s_spr[a].attr, s_spr[a].chr);
                const uint8_t row = s_spr[a].attr & 3;
                int g = 0, e, pic = -1;
                if (v < 256 || num_at(v) >= MAXV || !s_sg[a]) continue;
                while (!(s_sg[a] >> g & 1)) ++g;
                for (int h = g + 1; h < 4; ++h) if (s_sg[a] >> h & 1 && rank[h] > rank[g]) g = h;
                if (hue[g] >= 0 && s_sg[a] >> 4) pic = own_pic(t, s_true[s_sg[a] >> 4], hue[g]);
                for (e = s_own.head[num_at(v)]; e >= 0 && (s_own.e[e].type != kd->type || s_own.e[e].row != row); e = s_own.e[e].next) ;
                const int two = e >= 0 && s_own.e[e].pic != pic;   /* (MM7's crab, red: its row has the red then) */
                twice += two;
                if (e >= 0 && rank[g] > s_own.e[e].rank) { s_own.e[e].hue = (uint8_t)hue[g]; s_own.e[e].rank = (uint8_t)rank[g]; s_own.e[e].pic = (int16_t)pic; }   /* (the same picture in another group) */
                if (two) s_own.e[e].pic = s_own.e[e].rank > 1 ? -2 : NOROOM;   /* its group's colours for both; none, when that is all black (unused: the colours come from elsewhere) */
                if (e >= 0 || hue[g] < 0 || s_own.n == MAXOWN) continue;
                s_own.e[s_own.n].rank = (uint8_t)rank[g]; s_own.e[s_own.n].pic = (int16_t)pic;
                s_own.e[s_own.n].type = kd->type; s_own.e[s_own.n].row = row; s_own.e[s_own.n].hue = (uint8_t)hue[g];
                s_own.e[s_own.n].next = s_own.head[num_at(v)]; s_own.head[num_at(v)] = (int16_t)s_own.n++;
            }
        }
    }
    if (getenv("MM6X_DEBUG")) fprintf(stderr, "[enemies9x] own colours: stage %d, %d tiles, %d sets of colours, %d tiles of more than one (%d are one here and two there)\n", s, s_own.n, s_own.nhue, s_own.npic, twice);
}
/* the colours (c[1] to c[3], as a fade has them) of the sprite with these attributes and tile, of the object in slot; 0: its row's.
 * 2: px too, the tile's pixels, lines down, each its colour + TRUE_HUE or 0 */
int mm6_en9x_own(int k, int slot, int attr, int tile, uint8_t c[4], uint8_t px[64])
{
    const int s = mm6x_x9_stage(k), row = attr & 3;
    if (s < 0 || !s_st[s].ok || !row) return 0;
    const unsigned v = attr_num(s, attr, tile);
    if (!placed_tile(s, v)) return 0;
    const int type = en_slot_kind(slot), white = R(0x0376), light = white == 0x0F ? 0x40 : 0x20 - white;
    if (type < 0 || light < 0) return 0;
    if (s_own.key != (s << 2 | s_mode)) own_table(s);
    int e = s_own.head[num_at(v)], known = row == 1;
    while (e >= 0 && (s_own.e[e].type != type || s_own.e[e].row != row)) e = s_own.e[e].next;
    if (e < 0 || s_own.e[e].pic == NOROOM) return 0;
    const uint8_t *own = s_own.hue[s_own.e[e].hue], *pic = s_own.e[e].pic < 0 ? NULL : s_own.pic[s_own.e[e].pic];
    if (row_shows(row, own)) { if (!pic) return 0; known = 1; }
    for (int i = 0; i < s_own.nhue && !known; ++i) known = row_shows(row, s_own.hue[i]);
    if (!known) return 0;
    #define FADED(n) ((n) == 0x0F || (n) < light ? 0x0F : (uint8_t)((n) - light))
    for (int i = 0; i < 3; ++i) c[1 + i] = FADED(own[i]);
    for (int i = 0; pic && i < 64; ++i) px[i] = pic[i] ? TRUE_HUE | FADED(pic[i] & 0x3F) : 0;
    #undef FADED
    return pic ? 2 : 1;
}
/* Building takes 0.3 s, too long between the version menu and the stage, and gives the same each time: a copy of all it
 * made is kept for each mode. keep 1: make the copy; 0: take it back, 0 = there is none */
static int built_copy(int keep)
{
    static uint8_t *copy[3];
    const struct { void *at; size_t size; } part_[] = {
        {s_kind, sizeof s_kind}, {s_frame, sizeof s_frame}, {s_spr, sizeof s_spr}, {s_sg, sizeof s_sg}, {s_true, sizeof s_true}, {&s_ntrue, sizeof s_ntrue}, {s_anim, sizeof s_anim}, {s_kt, sizeof s_kt}, {s_tile, sizeof s_tile},
        {s_chr, sizeof s_chr}, {s_st, sizeof s_st}, {&s_ele, sizeof s_ele}, {&s_con, sizeof s_con},
        {&s_nk, sizeof s_nk}, {&s_nf, sizeof s_nf}, {&s_ns, sizeof s_ns}, {&s_na, sizeof s_na}, {&s_nt, sizeof s_nt}, {&s_nc, sizeof s_nc}};
    const unsigned parts = sizeof part_ / sizeof part_[0];
    size_t size = 0, at = 0;
    for (unsigned i = 0; i < parts; ++i) size += part_[i].size;
    if (keep && !copy[s_mode]) copy[s_mode] = malloc(size);
    if (!copy[s_mode]) return 0;
    for (unsigned i = 0; i < parts; at += part_[i++].size)
        if (keep) memcpy(copy[s_mode] + at, part_[i].at, part_[i].size); else memcpy(part_[i].at, copy[s_mode] + at, part_[i].size);
    return 1;
}
int mm6_en9x_build(void)
{
    int n = 0;
    if (built_copy(0)) {
        for (int s = 0; s < NST; ++s) n += s_st[s].ok;
        return n;
    }
    s_nk = s_nf = s_ns = s_na = s_nt = s_nc = 0;
    memset(s_sg, 0, sizeof s_sg); s_ntrue = 1; memset(s_true_first, 0, sizeof s_true_first);
    memset(s_chr_first, 0xFF, sizeof s_chr_first);
    for (int s = 0; s < NST; ++s) {
        s_st[s].ok = 0;
        uint8_t *const *fs = is10(s) ? s_file10 : s_file;   /* [MM10] */
        uint32_t len;
        if (!mm6x9_layout(s) || (is7(s) ? !list7(s - MM6X_X9_MM7, &len) : !fs[F_WSC] || !fs[F_DAT] || !fs[F_FNT])) continue;
        s_st[s].ok = (uint8_t)build(s);
        if (s_st[s].ok) ++n;
        else fprintf(stderr, "[enemies9x] MM%d stage %d: objects not decoded\n", is7(s) ? 7 : is10(s) ? 10 : 9, is7(s) ? s - MM6X_X9_MM7 + 1 : is10(s) ? s - MM6X_X9_MM10 + 1 : s + 1);
    }
    if (getenv("MM6X_DEBUG")) fprintf(stderr, "[enemies9x] kinds %u/%d frames %u/%d sprites %u/%d anims %u tiles %u/%d chr %u/%d\n", s_nk, MAXK, s_nf, MAXF, s_ns, MAXS, s_na, s_nt, MAXT, s_nc, MAXC);
    if (getenv("MM6X_DEBUG")) for (int s = 0; s < NST; ++s) if (s_st[s].ok) own_table(s);
    if (getenv("MM6X_DEBUG")) fprintf(stderr, "[enemies9x] %u of %d tiles in their own colours\n", s_ntrue, MAXTRUE);
    built_copy(1);
    return n;
}

/* an MM9 sound, or the MM6 one that stands in for it without MM9's sound file */

/* ---- moving blocks ----------------------------------------------------------- */
/* Above the picture (issue 46): MM9 knows no top edge for him. A rising block carries him on until it goes, 8 px above the
 * picture, and from there he still jumps his full height (the rooms over the pit are open). MM6 holds him at y 0 (38:8F1A),
 * so a late jump to the last block came down too early. His way above the edge is counted here while he rides and until he
 * stands again: he comes down when it is used up. */
static struct { int32_t over; uint8_t on; } s_sky[2];      /* [seat]: how far above it (1/256 px), 1 = he rides or has left a block */
static void sky_put(int32_t y)                             /* y: his real place */
{
    const int k = mm6_coop_seat();
    s_sky[k].over = y < 0 ? -y : 0;
    if (y < 0) y = 0;
    W(O_YPAGE, (uint8_t)(y >> 16)); W(O_Y, (uint8_t)(y >> 8)); W(O_YSUB, (uint8_t)y);
}
static int on_sky(uint16_t a)                              /* 38:8EF7, every frame after he moved */
{
    (void)a;
    const int k = mm6_coop_seat();
    if (!s_sky[k].on || cyc_mod_isolated()) return 0;
    const int32_t y = en_get_y(0);
    if (!pl_alive() || y >= 0x1000 * 16 || (s_sky[k].over && y >= 0x1000)) { s_sky[k].on = 0; s_sky[k].over = 0; }   /* (put elsewhere: a restart, a ladder) */
    else if (R(0x94) == 7) sky_put(y - s_sky[k].over);
    else if (s_sky[k].over) sky_put(-s_sky[k].over);      /* he stands on it (MM6 moves him onto its top: that is counted) */
    else s_sky[k].on = y < 0x4000;                         /* (the block sets it again every frame) */
    return 0;
}
enum { B_WAIT, B_PRESS, B_DIP, B_START, B_MOVE };
static void ai_block(Obj *o)
{
    int up = o->kd->type == T_UP, ride = en_rider(o);
    int32_t x0 = o->x, y0 = o->y;
    W(O_INBOX + o->slot, 0);
    o->cls = 0x50; o->hitbox = (uint8_t)en_hitbox(32, 16); o->right = 0; o->hidden = 0;
    switch (o->phase) {
    case B_WAIT:
        o->aux = (o->aux + 1) & 15;
        if (ride) o->phase = B_PRESS;
        break;
    case B_PRESS:
        o->y += 0x300; o->timer = 8; o->phase = B_DIP;   /* fall through: MM9 counts this frame */
        /* fallthrough */
    case B_DIP:
        if (o->timer) { --o->timer; break; }
        o->y -= 0x300; o->phase = B_START;
        break;
    case B_START:
        o->vy = up ? -0x180 : 0x180; o->phase = B_MOVE;
        mm6_music9_sfx(up ? SE9_BLOCK_UP : SE9_BLOCK_DOWN);
        /* fallthrough */
    default:
        o->aux = (o->aux + 1) & 15;
        o->y += o->vy;
        o->vy += up ? -0x20 : 0x20;
        if (o->vy < -0x5C0) o->vy = -0x5C0;
        if (o->vy > 0x5C0) o->vy = 0x5C0;
        if (px(o->y) <= 8 || px(o->y) >= 0xF8) o->fate = 2;
        break;
    }
    en_hold(o, o->aux >> 3);
    if (ride && o->y < y0) {                             /* a ceiling over the rider: the block goes on without him */
        int x, y; en_player_pos(&x, &y);
        int top = y - HEAD + px(o->y) - px(y0);
        if (top < 0) top = 0;                            /* (row 0 is the room above's last: open there, he rides on out of the picture, as in MM9; issue 46) */
        if (en_solid(en_tile(o->stage, x - 6, top)) || en_solid(en_tile(o->stage, x + 6, top))) ride = 0;
    }
    en_carry(o, ride, x0, y0);
    if (ride && up && o->phase == B_MOVE) { const int k = mm6_coop_seat(); s_sky[k].on = 1; sky_put(en_get_y(0) - s_sky[k].over); }
}
/* ---- enemies ------------------------------------------------------------------
 * Numbers are MM9's (DOL, Concrete Man's classes: Gabyoall $80044C54, spider $80050000, cannon $80052850, jumping
 * robot $8005750C, pit robot $800581B0, bird $8006DC00). Speeds 8.8 px a frame. Common to all: x, y are the box's
 * centre (k_type.cy from MM9's origin); children are spawned as their parent's kind and told apart by phase >= $80.
 * Killed by MM6's burst and item roll (fate 1); MM9 rolls its own table. Pulled into the Black Hole: mm6_weapons_drag
 * (mm6_weapons.c), for every game's enemies. Not here: MM9's other reactions to its own special weapons (frozen, ...). */
static int cy_of(const Obj *o) { return k_type[s_kt[s_st[mm6x_x9_stage(o->stage)].kind[o->local] - MM6_EN9X_KBASE]].cy; }
static int feet(const Obj *o) { return px(o->y) - cy_of(o); }          /* MM9's y: the first row below the object */
static void set_feet(Obj *o, int y) { o->y = (int32_t)(y + cy_of(o)) * 256; }
static int wall(const Obj *o, int x, int y) { return y >= 0 && en_solid(en_tile(o->stage, x, y)); }
static int rnd(const Obj *o) { return R(0xE1) ^ R(0xE3) ^ (R(0xF3) >> 1) ^ o->slot * 5; }   /* (read, never stepped) */
/* standing in the floor at x: up onto it */
static int floor_at(Obj *o, int x)
{
    int y = feet(o) - 1;
    if (!wall(o, x, y)) return 0;
    set_feet(o, y & ~15);
    return 1;
}
/* placed: onto the floor here or the first one below. Where the place itself (MM9's y, px(o->y) as it is spawned) is inside a floor, up out of that one
 * ($800A36F8): Hornet Man's cactus, in its platform, which fell through to the floor of the room (issue 141). Only with room over it: an ice breaker of
 * MM10's Hard Mode is placed inside thick rock */
static void settle(Obj *o)
{
    int y = px(o->y);
    if (!o->phase && wall(o, px(o->x), y) && !wall(o, px(o->x), (y & ~15) - 1)) { set_feet(o, y & ~15); return; }
    y = feet(o);
    if (wall(o, px(o->x), y - 1)) { set_feet(o, (y - 1) & ~15); return; }
    while (y < 240 && !wall(o, px(o->x), y)) ++y;
    if (y < 240) set_feet(o, y);
}
static void box(Obj *o, int cls, int damage, int w, int h) { o->cls = (uint8_t)(cls << 4 | damage); o->hitbox = (uint8_t)en_hitbox(w, h); }
static int touches_player(const Obj *o, int w, int h)
{
    int x, y; en_player_pos(&x, &y);
    return abs(x - px(o->x)) < w / 2 + 8 && abs(y - px(o->y)) < h / 2 + HEAD;
}
static int child(const Obj *o, int x, int y, int right, int phase)
{
    int s = en_spawn(o->stage, o->kd->type, x, y, right);
    if (s >= 0) W(O_PHASE + s, phase);
    return s;
}

/* Gabyoall: along the floor at $80, $200 while Mega Man's feet are 16 px above to 2 px below its own level; turns at
 * walls and edges. Shots bounce and stop it for $78 frames; other weapons kill it.
 * phase 1 + animation tick, timer = stopped, aux = going right. */
static void ai_gab(Obj *o)
{
    uint8_t v = R(O_INBOX + o->slot);
    W(O_INBOX + o->slot, 0);
    if (!o->phase) { settle(o); o->phase = 1; }
    box(o, 6, 3, 16, 8);
    if (v && v != 0x20 && v != 0x30 && v != 0x40) {
        if (v >> 4 == 1) o->timer = 0x78;
        else { SFX9(SE9_HIT, 0x35); o->fate = 1; return; }
    }
    int x, y; en_player_pos(&x, &y);
    y += HEAD;
    if (o->timer) --o->timer;
    else {
        int fast = y > feet(o) - 16 && y < feet(o) + 2;
        o->x += (fast ? 0x200 : 0x80) * (o->aux ? 1 : -1);
        o->phase = o->phase % 10 + 1;
    }
    int edge = px(o->x) + (o->aux ? 7 : -8);
    if (wall(o, edge, feet(o) - 1)) {
        o->x = (int32_t)(o->aux ? (edge & ~15) - 8 : (edge & ~15) + 16 + 8) * 256;
        o->aux = !o->aux;
    } else if (!wall(o, edge, feet(o) + 1)) o->aux = !o->aux;
    en_hold(o, (o->phase - 1) / 5);
}

/* Spider robot: walks 32 px to either side under the ceiling at $80; drops on its thread when Mega Man is within
 * 32 px, waits 20 frames and jumps at him (up $500, gravity $40, aimed to arrive in 40 frames, at most $200). After a
 * landing 20 frames' rest or, by chance (never 4 times the same), the next jump at once.
 * SP_WALK: vy = the x it started from, aux = animation tick. From SP_LAND on aux: bit 0 jump on at once, bit 1 the last
 * choice, bits 2-3 how often in a row. */
enum { SP_INIT, SP_WALK, SP_DROP, SP_LAND, SP_JUMP, SP_AIR, SP_THREAD = 0x80 };
static void spider_choose(Obj *o, int first)
{
    int c = rnd(o) & 1, last = o->aux >> 1 & 1, n = o->aux >> 2 & 3;
    if (first) n = 0;
    else if (c != last) n = 0;
    else if (++n == 3) { c = !c; n = 0; }
    o->aux = c | c << 1 | n << 2;
}
static void ai_spider(Obj *o)
{
    if (o->phase == SP_THREAD) {
        static const uint8_t f[6][2] = {{15, 4}, {16, 5}, {17, 10}, {14, 5}, {13, 5}, {17, 8}};
        int t = o->timer++, i = 0;
        W(O_INBOX + o->slot, 0); o->cls = 0; o->right = 0;
        while (i < 6 && t >= f[i][1]) t -= f[i++][1];
        if (i == 6) { o->fate = 2; return; }
        en_hold(o, f[i][0]);
        return;
    }
    int x, y, down = 0; en_player_pos(&x, &y);
    if (o->phase == SP_INIT) {
        /* onto the ceiling first ($80050484: down out of it or, $800A44BC, up to it, 6 px below): most of Jewel Man's are placed 24 px
         * under theirs, found none at their side and turned round every frame (issue 40) */
        int c = feet(o) - 6;
        while (c >= 0 && !wall(o, px(o->x), c)) c = (c & ~15) - 1;
        if (c >= 0) { while (wall(o, px(o->x), c)) c = (c | 15) + 1; set_feet(o, (c & ~15) + 6); }
        o->phase = SP_WALK; o->vx = -0x80; o->vy = (int16_t)px(o->x); o->aux = 0;
    }
    box(o, 1, 3, 28, 15);
    if (en_take_hits(o) == 2) return;
    switch (o->phase) {
    case SP_WALK: {
        o->x += o->vx;
        o->aux = (o->aux + 1) % 24;
        o->right = o->vx > 0;
        en_hold(o, 3 + o->aux / 12);
        if (abs(x - px(o->x)) <= 32) { o->phase = SP_DROP; o->vy = 0; o->timer = 0; break; }
        int side = o->vx < 0 ? -15 : 14, edge = px(o->x) + side, x0 = (uint16_t)o->vy;
        if (wall(o, edge, feet(o))) { o->x = (int32_t)(side < 0 ? (edge & ~15) + 16 + 15 : (edge & ~15) - 15) * 256; o->vx = -o->vx; }
        else if (!wall(o, edge, feet(o) - 9)) o->vx = -o->vx;
        else if (abs(px(o->x) - x0) > 32) { o->x = (int32_t)(x0 + (side < 0 ? -32 : 32)) * 256; o->vx = -o->vx; }
        break; }
    case SP_DROP:
        en_hold(o, 5);
        o->y += o->vy; o->timer += o->vy >> 8; o->vy += 0x40;
        if (o->timer >= 14 && en_count(o->stage, T_SPIDER) < 7) { child(o, px(o->x), feet(o) - 7, 0, SP_THREAD); o->timer = 0; }
        down = floor_at(o, px(o->x)) | floor_at(o, px(o->x) - 14) | floor_at(o, px(o->x) + 13);
        if (down) { o->phase = SP_LAND; o->timer = 20; o->vy = 0; SFX9(SE9_LANDING, 0x3B); spider_choose(o, 1); }
        break;
    case SP_LAND:
        if (o->aux & 0x10) en_face_player(o);
        en_hold(o, o->timer > 14 ? 1 : 2);
        if (!--o->timer) o->phase = SP_JUMP;
        break;
    case SP_JUMP:
        en_face_player(o);
        o->vy = -0x500;
        o->vx = (x - px(o->x)) * 256 / 40;
        if (abs(o->vx) > 0x200) o->vx = o->right ? 0x200 : -0x200;
        o->timer = 0; o->phase = SP_AIR;
        /* fallthrough */
    default:
        en_hold(o, o->timer < 4 ? 1 : 0);
        if (o->timer < 4) ++o->timer;
        o->x += o->vx;
        for (int dy = 14; dy >= 1; dy -= 13) {
            int l = px(o->x) - 15, r = px(o->x) + 14;
            if (wall(o, l, feet(o) - dy)) o->x = (int32_t)((l & ~15) + 16 + 15) * 256;
            else if (wall(o, r, feet(o) - dy)) o->x = (int32_t)((r & ~15) - 15) * 256;
        }
        o->y += o->vy; o->vy += 0x40;
        for (int dx = -15; dx <= 14 && o->vy < 0x40; dx += 14) {
            int top = feet(o) - 14;
            if (wall(o, px(o->x) + dx, top)) { o->vy = 0; set_feet(o, (top & ~15) + 16 + 14); }
        }
        if (o->vy <= 0) break;
        down = floor_at(o, px(o->x)) | floor_at(o, px(o->x) - 15) | floor_at(o, px(o->x) + 14);
        if (!down) break;
        if (o->aux & 1) { o->aux &= ~1; o->phase = SP_JUMP; break; }
        SFX9(SE9_LANDING, 0x3B); o->phase = SP_LAND; o->timer = 20; spider_choose(o, 0); o->aux |= 0x10;
        break;
    }
}

/* Cannon: faces one way, aims by distance ($40, $68, $88 px) every 8 frames, waits $5A frames and fires when Mega Man
 * is within $B0 px. The ball flies under gravity $40 and bursts on walls and on him (32x32, 12 frames); one shot
 * destroys it. vx = the aim. */
enum { CA_INIT, CA_WAIT, CA_FIRE, CA_BALL = 0x80, CA_FLY = 0x90, CA_BURST };
static int cannon_aim(const Obj *o)
{
    int x, y; en_player_pos(&x, &y);
    int d = o->right ? x - px(o->x) : px(o->x) - x;
    return d < 0x40 ? 0 : d < 0x68 ? 1 : d < 0x88 ? 2 : 3;
}
static void ai_cannon(Obj *o)
{
    static const uint8_t mx[4] = {18, 17, 11, 5}, my[4] = {11, 20, 26, 32};
    /* speeds $300 $380 $4C0 $600 at 0, 22.5, 45 and 56.25 degrees */
    static const int16_t sx[4] = {0x300, 0x33B, 0x35C, 0x355}, sy[4] = {0, -0x157, -0x35C, -0x4FD};
    if (o->phase >= CA_BALL) {
        if (o->phase < CA_FLY) {
            int a = o->phase & 3;
            o->vx = o->right ? sx[a] : -sx[a]; o->vy = sy[a]; o->hp = 1; o->phase = CA_FLY;
        }
        if (o->phase == CA_BURST) {
            W(O_INBOX + o->slot, 0); box(o, 0xD, 4, 32, 32);
            if (!--o->timer) o->fate = 2;
            return;
        }
        box(o, 1, 4, 12, 10);
        if (en_take_hits(o)) { o->fate = 5; return; }
        en_hold(o, 8);
        o->x += o->vx; o->y += o->vy; o->vy += 0x40;
        if (px(o->y) >= 0 && (wall(o, px(o->x), px(o->y)) || touches_player(o, 10, 8))) {
            o->phase = CA_BURST; o->timer = 12; o->vx = o->vy = 0; box(o, 0xD, 4, 32, 32);
            SFX9(SE9_EXPLOSION, 0x27); en_show_burst(o);
        }
        return;
    }
    o->right = o->kd->type == T_CANNON_R;
    if (o->phase == CA_INIT) { settle(o); o->phase = CA_WAIT; o->timer = 0x5A; o->aux = 8; o->vx = cannon_aim(o); }
    box(o, 1, 3, 28, 18);
    if (en_take_hits(o) == 2) return;
    int x, y; en_player_pos(&x, &y);
    if (o->phase == CA_WAIT) {
        if (o->aux) --o->aux; else { o->vx = cannon_aim(o); o->aux = 8; }
        en_hold(o, 4 + (o->vx & 3));
        if (o->timer) { --o->timer; return; }
        if (abs(x - px(o->x)) > 0xB0) return;
        int a = cannon_aim(o);
        o->vx = a; o->phase = CA_FIRE; o->timer = 3;
        child(o, px(o->x) + (o->right ? mx[a] : -mx[a]), feet(o) - my[a], o->right, CA_BALL | a);
        SFX9(SE9_CANNON, 0x27);
    }
    en_hold(o, o->timer ? o->vx & 3 : 4 + (o->vx & 3));
    if (!o->timer) { o->phase = CA_WAIT; o->timer = 0x5A; o->aux = 8; } else --o->timer;
}

/* Jumping robot: waits $28 frames, then as soon as Mega Man is within $38 px crouches 6 frames, jumps ($480, gravity
 * $40) and at the top throws a shot to each side (out $100, up $200, gravity $40; nothing stops them); lands and
 * crouches 8 frames. */
enum { JU_INIT, JU_WAIT, JU_CROUCH, JU_UP, JU_DOWN, JU_LAND, JU_SHOT = 0x80, JU_FLY = 0x82 };
static void ai_jump(Obj *o)
{
    if (o->phase >= JU_SHOT) {
        if (o->phase < JU_FLY) { o->vx = o->phase & 1 ? 0x100 : -0x100; o->vy = -0x200; o->phase = JU_FLY; }
        W(O_INBOX + o->slot, 0); box(o, 0xD, 4, 8, 8);
        en_hold(o, 5);
        en_move_free(o); o->vy += 0x40;
        return;
    }
    int x, y; en_player_pos(&x, &y);
    if (o->phase == JU_INIT) { settle(o); en_face_player(o); o->phase = JU_WAIT; o->timer = 0x28; }
    box(o, 1, 4, 10, 34);
    if (en_take_hits(o) == 2) return;
    switch (o->phase) {
    case JU_WAIT:
        en_hold(o, 0);
        if (o->timer) { --o->timer; break; }
        if (abs(x - px(o->x)) > 0x38) break;
        o->phase = JU_CROUCH; o->timer = 6; en_face_player(o);
        break;
    case JU_CROUCH:
        en_hold(o, 1);
        if (!--o->timer) { o->phase = JU_UP; o->vy = -0x480; }
        break;
    case JU_UP: case JU_DOWN: {
        o->y += o->vy; o->vy += 0x40;
        int top = feet(o) - 30;
        if (top >= 0 && wall(o, px(o->x), top)) { if (o->vy < 0) o->vy = 0; set_feet(o, (top & ~15) + 16 + 30); }
        if (o->phase == JU_UP && o->vy >= 0) {
            o->phase = JU_DOWN; o->timer = 6; SFX9(SE9_CANNON, 0x27);
            child(o, px(o->x), feet(o) - 28, 0, JU_SHOT); child(o, px(o->x), feet(o) - 28, 0, JU_SHOT | 1);
        }
        en_hold(o, o->phase == JU_UP ? 2 : o->timer ? 3 : 4);
        if (o->timer) --o->timer;
        if (o->vy > 0 && floor_at(o, px(o->x))) { o->phase = JU_LAND; o->timer = 8; o->vy = 0; SFX9(SE9_LANDING, 0x3B); }
        break; }
    default:
        en_hold(o, 1);
        if (!--o->timer) { o->phase = JU_WAIT; o->timer = 0x28; }
        break;
    }
}

/* Pit robot: its place sends one up every $78 frames while Mega Man is within $28 px, at most 3 at a time. It rises at
 * $2C0 to 136, 168 or 200 px (never the same height 4 times running, here: not twice), opens, shoots to both sides at
 * $240, closes, sinks at $180 for $40 frames and, if still in view, does it again.
 * Place: aux = the last height. Robot: aux = the y to rise to. */
enum { HO_PLACE, HO_NEW = 0x80, HO_RISE, HO_OPEN, HO_SHOOT, HO_SINK, HO_SHOT = 0xA0 };
static void ai_hole(Obj *o)
{
    int x, y; en_player_pos(&x, &y);
    if (o->phase >= HO_SHOT) {
        W(O_INBOX + o->slot, 0); box(o, 0xD, 2, 6, 6);
        en_hold(o, 3);
        o->x += o->phase & 1 ? 0x240 : -0x240;
        return;
    }
    if (o->phase == HO_PLACE) {
        static const uint8_t rise[3] = {136, 168, 200};
        W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = 1; en_hold(o, 0);
        if (o->timer) { --o->timer; return; }
        int n = 0;
        for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) n += en_slot_kind(s) == T_HOLE && R(O_PHASE + s) >= HO_NEW && R(O_PHASE + s) < HO_SHOT;
        if (n >= 3 || abs(x - px(o->x)) > 0x28) return;
        int h = rnd(o) % 3;
        if (h + 1 == o->aux) h = (h + 1) % 3;
        int s = child(o, px(o->x), 0xF7, 0, HO_NEW);
        if (s < 0) return;
        W(O_AUX + s, 0xF8 - rise[h]);
        o->aux = h + 1; o->timer = 0x78;
        return;
    }
    box(o, 1, 3, o->phase == HO_OPEN || o->phase == HO_SHOOT ? 22 : 15, 15);
    if (o->phase == HO_NEW) o->phase = HO_RISE;
    if (en_take_hits(o) == 2) return;
    switch (o->phase) {
    case HO_RISE:
        en_hold(o, 0);
        o->y -= 0x2C0;
        if (px(o->y) <= o->aux) { o->phase = HO_OPEN; o->timer = 12; }
        break;
    case HO_OPEN:
        en_hold(o, o->timer > 8 ? 0 : 1 + (o->timer > 3));
        if (--o->timer) break;
        child(o, px(o->x) - 12, px(o->y), 0, HO_SHOT); child(o, px(o->x) + 12, px(o->y), 0, HO_SHOT | 1);
        SFX9(0x3D, 0x23); o->phase = HO_SHOOT; o->timer = 8;   /* (SE_EM_SHOT: $80072D04) */
        break;
    case HO_SHOOT:
        en_hold(o, 1 + (o->timer > 3));
        if (!--o->timer) { o->phase = HO_SINK; o->timer = 0x40; }
        break;
    default:
        en_hold(o, 0);
        o->y += 0x180;
        if (o->timer) --o->timer;
        else if (px(o->y) < 240) { o->phase = HO_OPEN; o->timer = 12; }
        break;
    }
}

/* Bird: its place sends one in every $C0 frames from the side Mega Man faces, while it is no more than 16 px beside MM9's 256 px
 * (it wakes there and sleeps again 24 px out, $800EA2E4; a wide picture does not wake it sooner: issue 96). It crosses at $220 on an 8 px wave with an
 * egg 10 px below it and lets go when he is within 48 px. The egg falls (gravity $40, at most $700) and breaks on the
 * floor into two chicks and two bits of shell; without its bird it falls too.
 * Bird: vy = the wave's middle (y, 8.8), timer = the wave, aux = frames since the egg left. Egg: aux = the bird's slot. */
enum { BA_PLACE, BA_BIRD = 0x80, BA_FLY, BA_EMPTY, BA_EGG = 0x90, BA_FALL, BA_BIT = 0xA0, BA_BITFLY = 0xA8 };
static void ai_bard(Obj *o)
{
    static const int8_t wave[16] = {0, 3, 6, 7, 8, 7, 6, 3, 0, -3, -6, -7, -8, -7, -6, -3};
    int x, y; en_player_pos(&x, &y);
    int cam = R(0x57) << 8 | R(0x56);
    if (o->phase == BA_PLACE) {
        W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = 1; en_hold(o, 0);
        const int sx = px(o->x) - cam;
        if (sx < -24 || sx > 280) o->timer = 0;
        if (o->timer) { --o->timer; return; }
        if (sx < -16 || sx >= 272) return;
        int ahead = (R(O_FLAGS) & 0x40) != 0;
        child(o, cam + (ahead ? 255 : 4), px(o->y), !ahead, BA_BIRD);
        o->timer = 0xC0 - 1;
        return;
    }
    if (o->phase >= BA_BIT) {
        static const int16_t vx[4] = {0x128, -0x68, 0x60, -0xC0}, vy[4] = {-0x358, -0x4C8, -0x3C0, -0x300};
        if (o->phase < BA_BITFLY) {
            int i = o->phase & 3;
            en_face_player(o);
            o->vx = o->right ? vx[i] : -vx[i]; o->vy = vy[i]; o->phase = BA_BITFLY + i;
        }
        int i = o->phase & 3;
        if (i < 2) { box(o, 1, 3, 8, 8); if (en_take_hits(o)) { o->fate = 5; en_screw(px(o->x), px(o->y)); return; } }
        else { W(O_INBOX + o->slot, 0); o->cls = 0; }
        en_hold(o, i < 2 ? 6 + i : 8);
        en_move_free(o); en_gravity4(o);
        return;
    }
    if (o->phase >= BA_EGG) {
        int p = o->aux, held = o->phase == BA_EGG && en_slot_kind(p) == T_BARD && R(O_PHASE + p) == BA_FLY;
        box(o, 1, 3, 15, 14);
        if (en_take_hits(o)) { o->fate = 5; return; }
        en_hold(o, 5);
        int broken = 0;
        if (held) { o->x = en_get_x(p); o->y = en_get_y(p) + 0xA00; o->right = (R(O_FLAGS + p) & 0x40) != 0; return; }
        if (o->phase == BA_EGG) { o->phase = BA_FALL; o->vy = 0; broken = wall(o, px(o->x), px(o->y)); }
        if (!broken) {
            o->y += o->vy; en_gravity4(o);
            broken = px(o->y) < 0xF0 && wall(o, px(o->x), px(o->y) + 8);
        }
        if (!broken) return;
        for (int i = 0; i < 4; ++i) child(o, px(o->x), px(o->y), 0, BA_BIT | i);
        SFX9(SE9_BIRD, 0x35); o->fate = 2;
        return;
    }
    if (o->phase == BA_BIRD) {
        en_face_player(o);
        o->phase = BA_FLY; o->vx = o->right ? 0x220 : -0x220; o->vy = (int16_t)(uint16_t)(px(o->y) << 8);
        int s = child(o, px(o->x), px(o->y) + 10, o->right, BA_EGG);
        if (s >= 0) W(O_AUX + s, o->slot);
    }
    box(o, 1, 4, 13, 14);
    if (en_take_hits(o) == 2) return;
    o->x += o->vx;
    o->timer = (o->timer + (o->phase == BA_FLY && o->timer < 0xC0 ? 3 : 6) + (R(0xF3) % 5 == 0)) & 255;
    o->y = (int32_t)(uint16_t)o->vy + wave[o->timer >> 4] * 256;
    if (o->phase == BA_FLY && abs(x - px(o->x)) < 48 && !wall(o, px(o->x) - 6, px(o->y) + 10) && !wall(o, px(o->x) + 6, px(o->y) + 10)) {
        o->phase = BA_EMPTY; o->aux = 16;
    }
    int f = R(0xF3) / 10 & 1;
    if (o->aux) { --o->aux; en_hold(o, 4); } else en_hold(o, f);
}

/* ---- the elephant (MM9 $80068A70) --------------------------------------------
 * Its place is on a page of its own: once the camera is there it stays until the elephant is beaten. It arrives as a beam,
 * stands at the right edge and rolls its ball out ($300 a frame, braking $40; the second one's bounces, $280), which comes
 * back after 30 frames' pause; meanwhile the elephant inhales, pulling Mega Man at $100. 15 hits; the ball and its blast
 * are harmless to shoot at (shots bounce).
 * Stage RAM (en_stage_ram): what its parts share. */
enum { SR_FLASH, SR_BALL, SR_STATE, SR_PIC };         /* SR_PIC: the body picture of last frame's sprites */
enum { EL_PLACE, EL_BEAM, EL_SPLASH, EL_STAND, EL_A0, EL_A1, EL_A2, EL_A3, EL_I0, EL_I1, EL_I2, EL_DIE,
       EL_BALL = 0x80, EL_ROLL, EL_TRUNK = 0x90, EL_BOOM = 0xA0 };
enum { ELE_X = 219, ELE_FEET = 2 };                      /* MM9's x on the screen; our feet 2 px up: whole in the cells over the floor */
static uint8_t *sram(void) { return en_stage_ram(); }
static void ele_tiles(int b, int set)
{
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!chr || len < 0x2000) return;
    for (int i = 0; i < s_ele[b].n[set]; ++i) {
        unsigned at = 0x1000u + (unsigned)(s_ele[b].base + s_ele[b].off[set] + i) * 16u;
        const uint8_t *src = s_chr + s_ele[b].ids[set][i] * 16;
        if (memcmp(chr + at, src, 16)) for (unsigned k = 0; k < 16; ++k) cyc_mod_chr_poke((uint16_t)(at + k), src[k]);
    }
}
static void put_colours(int at, const uint8_t c[3])
{
    int change = 0;
    for (int i = 0; i < 3; ++i) if (R(at + i) != c[i]) { W(at + i, c[i]); change = 1; }
    if (change) W(0x46, 1);
}
/* the nearest of the body's colours (0 black) for a stage colour beside it in a 16x16 cell */
static int near_body(uint8_t nes, const uint8_t body[3])
{
    if (nes == 0x0F) return 0;
    uint32_t a = mm6_select_nes_rgb(nes);
    int best = 0; long d0 = -1;
    for (int i = 0; i < 4; ++i) {
        uint32_t b = i ? mm6_select_nes_rgb(body[i - 1]) : 0;
        long d = 0;
        for (int k = 0; k < 24; k += 8) { long q = (long)(a >> k & 255) - (long)(b >> k & 255); d += q * q; }
        if (d0 < 0 || d < d0) { d0 = d; best = i; }
    }
    return best;
}
/* The body's first colour is black, as the backdrop: its place in the row goes to the commonest colour of the stage where the body
 * comes (the grass, which was gone in every cell the trunk reached: issue 96), and its black is the backdrop's. 1 = done */
static int ele_spare(int s, int page, int x, int y, uint8_t body[3])
{
    const uint8_t *bg = mm6x9_chr(s), *pal = mm6x9_page_palette(s, page);
    uint16_t n[64] = {0};
    int best = 0x0F;
    if ((body[0] & 0x3F) != 0x0F) return 0;
    for (int cy = (y - EB_Y) >> 4; cy <= (y - 1) >> 4; ++cy)
        for (int cx = (x - EB_X) >> 4; cx < 16 * (page + 1); ++cx) {
            uint8_t tile[4], p;
            if (cy < 0 || cx < 16 * page || mm6x9_cell(s, page, cx & 15, cy, tile, &p) < 0) continue;
            for (int i = 0; i < 256; ++i) {
                const uint8_t *b = bg + tile[(i >> 7) * 2 + (i >> 3 & 1)] * 16;
                const int yy = i >> 4 & 7, bit = 7 - (i & 7), c = (b[yy] >> bit & 1) | (b[yy + 8] >> bit & 1) << 1;
                if (c) ++n[pal[p * 4 + c] & 0x3F];
            }
        }
    n[0x0F] = 0;
    for (int c = 0; c < 64; ++c) if (n[c] > n[best]) best = c;
    if (!n[best]) return 0;
    body[0] = (uint8_t)best;
    return 1;
}
/* Body layout f (0-11; -1: the stage again) with MM9's origin at world x, y, into the 16x16 cells right of `left` on
 * page `page`. Its tiles go into the pattern table after the stage's. Drawn again every frame: nothing to remember. */
static void ele_body(int stage, int page, int x, int y, int f)
{
    int s = mm6x_x9_stage(stage), ntile = mm6x9_ntiles(s), used = 0, row = 3;
    const uint8_t *bg = mm6x9_chr(s), *pal = mm6x9_page_palette(s, page);
    static uint8_t t[256][16];
    uint8_t body[3];
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!chr || len < 0x2000) return;
    while (row > 0 && !mm6x9_row_free(s, page, row)) --row;
    int kt = 0; while (kt < NTYPE && k_type[kt].type != T_ELE) ++kt;
    if (!set_colours(kt, 2, body)) return;
    const int spare = ele_spare(s, page, x, y, body);
    if (f >= 0) {
        const uint8_t white[3] = {spare ? body[0] : 0x20, 0x20, 0x20};
        put_colours(0x0361 + 4 * row, sram()[SR_FLASH] ? white : body);
    }
    for (int cy = (y - EB_Y) >> 4; cy <= (y - 1) >> 4; ++cy)
        for (int cx = (x - EB_X) >> 4; cx < 16 * (page + 1); ++cx) {
            uint8_t tile[4], p;
            if (cy < 0 || cx < 16 * page || mm6x9_cell(s, page, cx & 15, cy, tile, &p) < 0) continue;
            int any = 0;
            #define BODY(X, Y) ((X) - x + EB_X >= 0 && (X) - x + EB_X < EB_W && (Y) - y + EB_Y >= 0 && (Y) - y + EB_Y < EB_H ? s_ele_body[f][(Y) - y + EB_Y][(X) - x + EB_X] : 0)
            for (int i = 0; f >= 0 && i < 256 && !any; ++i) any = BODY(cx * 16 + (i & 15), cy * 16 + (i >> 4));
            for (int q = 0; any && q < 4; ++q) {
                uint8_t n[16] = {0}, blank = 0;
                for (int yy = 0; yy < 8; ++yy)
                    for (int xx = 0; xx < 8; ++xx) {
                        int v = BODY(cx * 16 + (q & 1) * 8 + xx, cy * 16 + (q >> 1) * 8 + yy);
                        if (!v) {
                            const uint8_t *b = bg + tile[q] * 16;
                            int c = (b[yy] >> (7 - xx) & 1) | (b[yy + 8] >> (7 - xx) & 1) << 1;
                            v = c ? near_body(pal[p * 4 + c], body) : 0;
                        } else if (v == 1 && spare) v = 0;
                        n[yy] |= (uint8_t)((v & 1) << (7 - xx)); n[yy + 8] |= (uint8_t)((v >> 1) << (7 - xx));
                        blank |= (uint8_t)v;
                    }
                if (!blank) { tile[q] = 0; continue; }
                int j = 0;
                while (j < used && memcmp(t[j], n, 16)) ++j;
                if (ntile + j > 255) { tile[q] = 0; continue; }
                if (j == used) memcpy(t[used++], n, 16);
                tile[q] = (uint8_t)(ntile + j);
            }
            #undef BODY
            en_put_cell(cx * 16, cy * 16, tile, any ? row : p);
        }
    for (int j = 0; j < used; ++j) {
        unsigned at = (unsigned)(ntile + j) * 16u;
        if (memcmp(chr + at, t[j], 16)) for (unsigned k = 0; k < 16; ++k) cyc_mod_chr_poke((uint16_t)(at + k), t[j][k]);
    }
}
static void ai_ele_ball(Obj *o)
{
    uint8_t *m = sram();
    int bound = o->kd->type == T_ELE_B, cam = (px(o->x) >> 8) << 8, home = cam + ELE_X - 60;
    W(O_INBOX + o->slot, 0);
    if (!m[SR_STATE] || m[SR_STATE] == EL_DIE) { SFX9(SE9_EXPLOSION, 0x27); o->fate = 5; return; }   /* goes with its elephant */
    box(o, 6, 4, 26, 26);
    if (o->phase == EL_BALL) {
        o->aux = 0; o->timer = 0; en_hold(o, EF_BALL);
        if (m[SR_STATE] < EL_A1 || m[SR_STATE] > EL_A3) return;
        o->phase = EL_ROLL; o->vx = bound ? -0x280 : -0x300;
        o->vy = bound ? -0x7F8 : 0;                      /* the first hop: 64 px, gravity $AA; the second: 40 px, $100 */
        o->timer = bound ? 1 : 0;                        /* bits 0-1: the hop; 2: has braked to a stop; 3-7: the pause */
        return;
    }
    /* aux: animation */
    int hop = o->timer & 3, pause = o->timer >> 3;
    if (pause) --pause; else o->x += o->vx;
    if (hop) {
        o->y += o->vy; o->vy += hop == 1 ? 0xAA : 0x100;
        if (o->vy > 0 && wall(o, px(o->x), px(o->y) + 13)) {
            o->y = (int32_t)(((px(o->y) + 13) & ~15) - 14) * 256;
            o->vy = hop == 1 ? -0x800 : 0; hop = hop == 1 ? 2 : 0;
        }
    }
    /* brakes $40 a frame from where it stops 16 px from the left edge */
    if (px(o->x) < cam + 16 + (bound ? 14 : 20) || (o->timer & 4) || o->vx > -0x280) o->vx += 0x40;
    int stopped = o->timer & 4;
    if (o->vx >= 0 && !stopped) { stopped = 4; pause = 30; }
    if (o->vx > 0x280) o->vx = 0x280;
    o->timer = hop | stopped | pause << 3;
    o->aux = (o->aux + (abs(o->vx) >> 8) + 1) & 15;
    en_hold(o, EF_BALL + (o->aux >> 3));
    if (stopped && px(o->x) >= home) { o->x = (int32_t)home * 256; o->phase = EL_BALL; }
}
static void ai_elephant(Obj *o)
{
    uint8_t *m = sram();
    int b = o->kd->type == T_ELE_B, page = px(o->x) >> 8, cam = page << 8;
    if (o->phase == EL_BOOM) { W(O_INBOX + o->slot, 0); o->fate = 5; return; }
    if (o->phase == EL_TRUNK) {                          /* the trunk stretched out: 17x26, its hits count for the elephant */
        uint8_t v = R(O_INBOX + o->slot);
        W(O_INBOX + o->slot, 0);
        if (m[SR_STATE] != EL_I1) { o->fate = 2; return; }
        if (v && !R(O_INBOX + o->aux)) W(O_INBOX + o->aux, v);
        box(o, 1, 5, 18, 28); o->hidden = 1; en_hold(o, EF_BODY);
        return;
    }
    if (o->phase >= EL_BALL) { ai_ele_ball(o); return; }
    uint8_t tongue[3];
    int kt = 0; while (kt < NTYPE && k_type[kt].type != T_ELE) ++kt;
    if (o->phase == EL_PLACE) {
        W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = 1; m[SR_STATE] = 0;
        if (R(0x57) != page || R(0x56) > 7) return;
        o->phase = EL_BEAM; o->timer = 8; o->x = (int32_t)(cam + ELE_X) * 256; o->y = 8 * 256; m[SR_FLASH] = 0;
    }
    W(0x71, 0);                                          /* the camera stays (bits 0 / 1: may scroll right / left) */
    if (set_colours(kt, 3, tongue)) put_colours(0x0379, tongue);
    int x, y;
    MM6_EACH_PLAYER if (en_player_pos(&x, &y), x > cam + 236) { W(O_XPAGE, page); W(O_X, 236); W(O_XSUB, 0); }
    en_player_pos(&x, &y); (void)y;
    o->right = 0;
    if (o->phase <= EL_SPLASH) {
        W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = 0;
        ele_tiles(b, 0);
        if (o->phase == EL_BEAM) {
            en_hold(o, EF_BEAM);
            o->y += 0x600;
            if (o->timer) { --o->timer; return; }
            int f = (px(o->y) + 47) & ~15;
            if (!wall(o, px(o->x), px(o->y) + 47)) return;
            o->y = (int32_t)(f - 0x18) * 256; o->phase = EL_SPLASH; o->timer = 5; SOUND(0x3B);
            return;
        }
        en_hold(o, o->timer > 3 ? 1 : 2);
        if (--o->timer) return;
        set_feet(o, px(o->y) + 0x18 - ELE_FEET); o->x -= 7 * 256;
        o->phase = EL_STAND; o->timer = 20;
        int s = child(o, cam + ELE_X - 60, feet(o) + ELE_FEET - 14, 0, EL_BALL);
        m[SR_BALL] = (uint8_t)(s < 0 ? 0 : s);
        m[SR_STATE] = EL_STAND; m[SR_PIC] = 0;
    }
    ele_tiles(b, 1);
    if (m[SR_FLASH]) --m[SR_FLASH];
    if (o->phase == EL_DIE) {
        W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = 1;
        ele_body(o->stage, page, cam + ELE_X, feet(o), -1);
        if (o->timer == 8) child(o, px(o->x) + 24, feet(o) - 24, 0, EL_BOOM);
        if (o->timer == 4) child(o, px(o->x), feet(o) - 50, 0, EL_BOOM);
        if (--o->timer) return;
        m[SR_STATE] = 0; en_reload_room();                /* ($71 stays 0: his room is one page between two gates, issue 96) */
        o->x -= 17 * 256; o->y -= 10 * 256;
        o->fate = 1;
        return;
    }
    box(o, 1, 5, 64, 56); o->hidden = 0;
    if ((R(O_INBOX + o->slot) >> 4) == 0xE && mm6_weapons_selected() >= 50)   /* MM9's own weapons: Plug Ball 3, the others 1 */
        W(O_INBOX + o->slot, mm6_weapons_selected() == 57 ? 0xE3 : 0xE1);
    int hit = en_take_hits(o);
    if (hit == 1) m[SR_FLASH] = 3;
    o->flash = 0;                                        /* (the body cannot blink: it turns white) */
    if (hit == 2) { o->fate = 0; o->hp = 1; o->phase = m[SR_STATE] = EL_DIE; o->timer = 8; o->hidden = 1; SFX9(SE9_EXPLOSION, 0x27); return; }
    int f = 0, ball = m[SR_BALL], bx = en_slot_kind(ball) == o->kd->type && R(O_PHASE + ball) >= EL_BALL && R(O_PHASE + ball) < EL_TRUNK ? px(en_get_x(ball)) : -1;
    if (bx < 0 && o->phase < EL_I0) {                    /* the ball is gone (no object was free): a new one */
        int s = child(o, cam + ELE_X - 60, feet(o) + ELE_FEET - 14, 0, EL_BALL);
        if (s >= 0) m[SR_BALL] = (uint8_t)s;
    }
    switch (o->phase) {
    case EL_STAND: if (!--o->timer) { o->phase = EL_A0; o->timer = 9; } break;
    case EL_A0: if (!--o->timer) { o->phase = EL_A1; o->timer = 21; } break;
    case EL_A1: f = o->timer > 17 ? 1 : 2; if (!--o->timer) { o->phase = EL_A2; o->timer = 9; } break;
    case EL_A2: f = 3; if (!--o->timer) o->phase = EL_A3; break;
    case EL_A3: if (bx >= 0 && bx < cam + 60) { o->phase = EL_I0; o->timer = 9; } break;
    case EL_I0:
        if (--o->timer) break;
        o->phase = EL_I1; SFX9(SE9_ELEPHANT, 0x3B);
        { int s = child(o, cam + ELE_X - 48, feet(o) - 21, 0, EL_TRUNK); if (s >= 0) W(O_AUX + s, o->slot); }
        break;
    case EL_I1:
        f = 4 + (R(0xF3) >> 2 & 1);
        MM6_EACH_PLAYER if (en_player_pos(&x, &y), x < cam + ELE_X - 60 && R(0x94) != 4 && R(0x94) != 5) en_push_player(o->stage, 0x100);   /* (4, 5: on a ladder, climbing over its top: MM9 moves him up and down only there; issues 46, 96) */
        if (bx < 0 || cam + ELE_X - bx <= 76) { o->phase = EL_I2; o->timer = 31; }
        break;
    default: if (!--o->timer) { o->phase = EL_A0; o->timer = 9; } break;
    }
    m[SR_STATE] = (uint8_t)o->phase;
    en_hold(o, EF_BODY + f);
    ele_tiles(b, 2 + f);
    ele_body(o->stage, page, cam + ELE_X, feet(o), 6 * b + m[SR_PIC]);
    m[SR_PIC] = (uint8_t)f;
}

/* ---- Concrete Man (MM9 $8001C4B8, sprite set $40) ------------------------------
 * 28 hits, 20 frames without hits after one. Standing he picks his next move by the distance to Mega Man: the concrete, the
 * run or the jump. Never one of them 3 times running, the concrete not twice; the concrete at the latest after 3 others.
 * - Concrete: 11 frames' wind-up, then 3 shots a frame apart, 32 px short of him, 32 px past him and a high one at him; with
 *   him within 32 px of the fist only one, level at $200. After it 61 frames' rest, 31 when 3 have hardened.
 * - Run: 17 frames on the spot, $400 to the wall, off it with a hop ($500 up, $80 back); 17 frames' rest.
 * - Jump: 11 frames' crouch, a leap of 112 px that is over Mega Man at its top, 21 frames in the air, down at $400 + $40 a
 *   frame. Landing stuns a Mega Man on the ground for 70 frames. 49 + 9 frames' rest.
 * - The concrete: gravity $40; on terrain it hardens (8 frames) into a 16x16 block to stand on, for 121 frames, cracks and
 *   breaks; his run and his landing break it sooner. Mega Man hit by a wet one takes 4 and is stuck in it, until 40 button
 *   presses later or until Concrete Man gets him.
 * Body: phase = move << 4 | step, timer, vx, vy; what he remembers is in the stage RAM. Concrete: phase C_*, timer. */
enum { SC_LAST = 4, SC_REPEAT, SC_OTHERS, SC_LANDED, SC_SHOTS, SC_STUN, SC_HELD, SC_HP, SC_DRAWN, SC_PAL };   /* SC_PAL: 3 bytes; SC_HELD: presses left, SC_STUN: frames + 1 left */
enum { CM_INIT, CM_SHOOT, CM_RUN, CM_JUMP, C_AIR = 0x80, C_HARDEN, C_WET, C_BLOCK, C_CRACK, C_RUBBLE, C_HOLD };
#define SHAKE_Y 0x069C
#define SHAKE_X 0x069D
#define CTRACE(...) do { if (en_trace()) fprintf(stderr, "[concrete] " __VA_ARGS__); } while (0)
static int con_alive(void) { return en_slot_kind(8) == T_CONC && R(O_BANK + 8) == 0x39; }
/* (0 is his last bar: MM6 kills him below it, 38:8EE5) */
static int pl_alive(void) { return R(O_TYPE) && !(R(O_HP) & 0x80); }
/* no input reaches Mega Man (slot 0 runs last); last: the first free frame, buttons still held are not new presses */
static void held_input(int last)                             /* (he himself is held, or carried) */
{
    if (!last) mm6_coop_mute();
    W(0x42, 0); W(0x43, 0); W(0x9A, 0);
    if (last) return;
    W(0x40, 0); W(0x41, 0); W(0x99, 0); W(0x9E, 0);
}
static void no_input(int last) { if (!mm6_coop_stun(last)) held_input(last); }   /* a quake: those who stood */
static int floor_stun(void)
{
    int n = 0;
    MM6_EACH_PLAYER if (R(0xAD) && pl_alive()) { n = 1; mm6_coop_stun_add(); }
    return n;
}
/* his room is one page: its two border columns are walls for him and the concrete, the closed door in the left one too */
static int con_solid(Obj *o, int x, int y) { return (x & 0xFF) < 16 || (x & 0xFF) >= 240 || wall(o, x, y); }
/* Mega Man in concrete is grey (his picture: mm6_wpose.c): his colours (sprite row 0) wait in the stage RAM */
static void grey(int on)
{
    static const uint8_t g[3] = {MM6_STONE_LINE, MM6_STONE, MM6_STONE};
    uint8_t *m = sram();
    int is = R(0x0371) == g[0] && R(0x0372) == g[1] && R(0x0373) == g[2];
    if (is == on) return;
    if (on) for (int i = 0; i < 3; ++i) m[SC_PAL + i] = R(0x0371 + i);
    for (int i = 0; i < 3; ++i) W(0x0371 + i, on ? g[i] : m[SC_PAL + i]);
    W(0x46, 1);
}
static void con_free(void)
{
    uint8_t *m = sram();
    if (!m[SC_HELD]) return;
    CTRACE("free, presses left %d\n", m[SC_HELD]);
    m[SC_HELD] = 0; grey(0); held_input(1);
}
static uint32_t isqrt(uint32_t v) { uint32_t r = 0; while ((r + 1) * (r + 1) <= v) ++r; return r; }
/* up to height h (8.8) under gravity $40: the speed; *t = the frames to the top (8.8) */
static int rise(int h, int *t)
{
    int v = (int)isqrt((uint32_t)(0x400 * h / 256) * 512 / 256) * 0x400 / 256;
    *t = v * 256 / 0x40;
    return v;
}
static void con_shot(Obj *o, int kind)                       /* 0 past him, 1 short of him, 2 level, 3 high at him */
{
    int x, y, t, sx = px(o->x) + (o->right ? 24 : -24); en_player_pos(&x, &y);
    int s = child(o, sx, feet(o) - 23, o->right, C_AIR), d = x - sx;
    SFX9(SE9_FOE_CEMENT, 0x27);
    if (s < 0) return;
    if (kind == 2) { en_set_speed(s, o->right ? 0x200 : -0x200, 0); return; }
    int v = rise(kind == 3 ? 0x3800 : 0x1000, &t), dir = d < 0 ? -1 : 1;
    if (kind < 2) d += kind ? -32 * dir : 32 * dir;
    en_set_speed(s, d * 65536 / (2 * t), -v);
}
static void con_choose(Obj *o)
{
    static const uint8_t k_pick[4][16] = {                   /* |dx| up to 31, 79, 175, more */
        {1, 1, 1, 1, 1, 1, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2}, {1, 1, 1, 1, 1, 1, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2},
        {1, 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 2, 2, 2, 2, 2}, {1, 1, 1, 1, 1, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2}};
    uint8_t *m = sram();
    int x, y; en_player_pos(&x, &y);
    int d = abs(x - px(o->x)), row = d <= 31 ? 0 : d <= 79 ? 1 : d <= 175 ? 2 : 3, r = (rnd(o) ^ rnd(o) >> 4) & 15, c = k_pick[row][r];
    if (c == m[SC_LAST]) {
        if (++m[SC_REPEAT] == 2) { while (c == m[SC_LAST]) c = k_pick[row][r = (r + 5) & 15]; m[SC_REPEAT] = 0; }
    } else m[SC_REPEAT] = 0;
    if (m[SC_LAST] == CM_SHOOT && c == CM_SHOOT) { while (c == CM_SHOOT) c = k_pick[row][r = (r + 5) & 15]; m[SC_REPEAT] = 0; }
    if (c == CM_SHOOT) m[SC_OTHERS] = 0;
    else if (++m[SC_OTHERS] == 4) { m[SC_OTHERS] = 0; c = CM_SHOOT; }
    m[SC_LAST] = (uint8_t)c;
    o->phase = c << 4; o->timer = 0; o->vx = o->vy = 0;
    CTRACE("move %d at dx %d\n", c, d);
}
static int con_wall(Obj *o, int reach)                       /* a wall ahead (side of vx): out of it */
{
    int e = px(o->x) + (o->vx < 0 ? -reach : reach);
    if (!con_solid(o, e, feet(o) - 4) && !con_solid(o, e, feet(o) - 28)) return 0;
    o->x = (int32_t)(o->vx < 0 ? (e & ~15) + 16 + reach : (e & ~15) - reach - 1) * 256;
    return 1;
}
static void ai_con_body(Obj *o)
{
    uint8_t *m = sram();
    int x, y; en_player_pos(&x, &y); (void)y;
    if (m[SC_STUN]) {                                        /* the stun: until it is over or he is hit */
        if (!pl_alive() || (R(O_HP) < m[SC_HP] && !mm6_coop_ready()) || m[SC_HELD]) m[SC_STUN] = 0;
        else no_input(--m[SC_STUN] == 0);
        if (!m[SC_STUN]) CTRACE("stun over\n");
    }
    int big = 0;
    if (en_boss_hits(o) == 2) { m[SC_STUN] = 0; con_free(); W(SHAKE_Y, 0); return; }
    switch (o->phase) {
    case CM_INIT << 4:
        m[SC_LAST] = 0xFF; m[SC_REPEAT] = m[SC_OTHERS] = m[SC_STUN] = m[SC_HELD] = 0;
        settle(o); en_face_player(o); en_hold(o, 0);
        con_choose(o);
        break;

    case CM_SHOOT << 4:
        en_face_player(o); o->timer = 10; o->phase++; m[SC_LANDED] = 0;
        /* fallthrough */
    case CM_SHOOT << 4 | 1:
        en_hold(o, o->timer > 6 ? 1 : 2);
        if (o->timer) { --o->timer; break; }
        m[SC_SHOTS] = 2; o->phase++;
        break;
    case CM_SHOOT << 4 | 2: {
        int n = m[SC_SHOTS], ahead = o->right ? x - (px(o->x) + 24) : px(o->x) - 24 - x;
        en_hold(o, 2);
        if (n == 2 && ahead <= 32) { con_shot(o, 2); n = 0; } else con_shot(o, n == 2 ? 1 : n ? 0 : 3);
        if (n) { m[SC_SHOTS] = (uint8_t)(n - 1); break; }
        o->timer = 16; o->phase++;
        break; }
    case CM_SHOOT << 4 | 3:
        en_hold(o, 2);
        if (o->timer) { --o->timer; break; }
        o->timer = 60; o->phase++;
        /* fallthrough */
    case CM_SHOOT << 4 | 4:
        en_hold(o, 0);
        if (!o->timer || (--o->timer < 30 && m[SC_LANDED] == 3)) con_choose(o);
        break;

    case CM_RUN << 4:
        en_face_player(o); o->timer = 16; o->phase++;
        /* fallthrough */
    case CM_RUN << 4 | 1:
        en_hold(o, 8 + (o->timer >> 1 & 1));
        if (o->timer) { --o->timer; break; }
        o->vx = o->right ? 0x400 : -0x400; o->phase++;
        break;
    case CM_RUN << 4 | 2:
        en_hold(o, 8 + (R(0xF3) >> 1 & 1));
        o->x += o->vx;
        if (!con_wall(o, 14)) break;
        SFX9(SE9_BODY, 0x3B); o->vy = -0x500; o->vx = o->right ? -0x80 : 0x80; o->phase++;
        break;
    case CM_RUN << 4 | 3:
        o->y += o->vy; o->x += o->vx; o->vy += 0x40;
        if (o->vy > 0) { o->right = o->vx > 0; en_hold(o, 4); } else en_hold(o, 8);
        if (o->vy <= 0 || !floor_at(o, px(o->x))) break;
        o->timer = 16; o->phase++; en_hold(o, 0); o->vx = o->vy = 0;
        break;
    case CM_RUN << 4 | 4:
        en_hold(o, 0);
        if (o->timer) --o->timer; else con_choose(o);
        break;

    case CM_JUMP << 4:
        o->timer = 10; o->phase++;
        /* fallthrough */
    case CM_JUMP << 4 | 1:
        en_face_player(o); en_hold(o, o->timer > 6 ? 1 : 3);
        if (o->timer) { --o->timer; break; }
        { int t; o->vy = -rise(0x7000, &t); o->vx = (int)((x * 256 - o->x) * 256 / t); }
        o->phase++;
        break;
    case CM_JUMP << 4 | 2:
        en_hold(o, 3);
        o->x += o->vx;
        if (o->vx) con_wall(o, 20);
        o->y += o->vy + 0x20; o->vy += 0x40;
        if (o->vy > 0) { o->timer = 20; o->phase++; }
        break;
    case CM_JUMP << 4 | 3:
        big = 1; en_hold(o, 4);
        if (o->timer) { --o->timer; break; }
        o->vy = 0x400; o->phase++;
        break;
    case CM_JUMP << 4 | 4:
        big = 1; en_hold(o, 4);
        o->y += o->vy; o->vy += 0x40;
        if (!floor_at(o, px(o->x))) break;
        SFX9(SE9_BODY, 0x3B); o->vy = 0; o->timer = 48; o->phase++;
        /* fallthrough */
    case CM_JUMP << 4 | 5:
        big = 1; en_hold(o, o->timer > 45 ? 6 : o->timer > 42 ? 5 : o->timer > 39 ? 7 : 5);
        if (o->timer >= 32 && !m[SC_STUN] && !m[SC_HELD] && floor_stun()) { m[SC_STUN] = 70; m[SC_HP] = R(O_HP); no_input(0); CTRACE("stun\n"); }
        W(SHAKE_Y, o->timer >= 32 && (o->timer & 2) ? 2 : 0);
        if (o->timer) { --o->timer; break; }
        en_face_player(o); o->timer = 8; o->phase++;
        break;
    default:
        en_hold(o, 0);
        if (o->timer) --o->timer; else con_choose(o);
        break;
    }
    if (big) box(o, 1, 5, 30, 28); else box(o, 1, 5, 22, 33);
}
/* his run and his landing break concrete they touch */
static int con_smashed(const Obj *o)
{
    int p = R(O_PHASE + 8);
    if (!((p >= (CM_RUN << 4 | 2) && p <= (CM_RUN << 4 | 4)) || (p >= (CM_JUMP << 4 | 4) && p <= (CM_JUMP << 4 | 6)))) return 0;
    return abs(px(en_get_x(8)) - px(o->x)) < 12 + 8 && abs(px(en_get_y(8)) - px(o->y)) < 16 + 8;
}
/* the block stops buster shots (types $09-$0F in slots 1-3), as MM9's does */
static void con_stop_shots(const Obj *o)
{
    for (int s = 1; s <= 3; ++s) {
        uint8_t t = R(O_TYPE + s);
        if (t < 0x09 || t > 0x0F || abs(px(en_get_x(s)) - px(o->x)) > 11 || abs(px(en_get_y(s)) - px(o->y)) > 10) continue;
        W(O_TYPE + s, 0); W(O_INDEX + s, 0xFF); W(O_HP + s, 0xFF); SFX9(SE9_REFLECT, 0x27);
        CTRACE("block stops shot\n");
    }
}
static void ai_con_shot(Obj *o)
{
    uint8_t *m = sram();
    W(O_INBOX + o->slot, 0);
    if (!con_alive()) { if (o->phase == C_HOLD) con_free(); o->fate = 2; return; }
    int x, y; en_player_pos(&x, &y);
    switch (o->phase) {
    case C_AIR: {
        box(o, 0xD, 4, 14, 10);
        if (++o->timer == 12) o->timer = 0;
        en_hold(o, 13 + (o->timer >= 6));
        int hit = 0, e;
        o->x += o->vx; e = px(o->x) + (o->vx < 0 ? -7 : 7);
        if (o->vx && con_solid(o, e, px(o->y))) { hit = 1; o->x = (int32_t)(o->vx < 0 ? (e & ~15) + 16 + 8 : (e & ~15) - 8) * 256; }
        o->y += o->vy + 0x20; o->vy += 0x40;
        e = px(o->y) + (o->vy < 0 ? -7 : 7);
        if (e < 240 && wall(o, px(o->x), e)) { hit = 1; o->y = (int32_t)(o->vy < 0 ? (e & ~15) + 16 + 8 : (e & ~15) - 8) * 256; }
        if (!hit) break;
        o->vx = o->vy = 0; o->right = 0; o->phase = C_HARDEN; o->timer = 8; SFX9(SE9_CONGEAL, 0x3B); ++m[SC_LANDED];
        CTRACE("block at %d,%d\n", px(o->x) & 255, px(o->y));
        break; }
    case C_HOLD:
        o->cls = 0; o->hidden = 1; en_hold(o, 16);
        o->x = en_get_x(0); o->y = en_get_y(0);
        if (!pl_alive() || !mm6_coop_keep()) { m[SC_HELD] = 0; grey(0); o->fate = 2; break; }
        /* (not $42: no_input clears $40, so a button kept down would be new every frame) */
        for (int b = R(0x40) & ~o->aux & 0xCF; b && m[SC_HELD]; b &= b - 1) --m[SC_HELD];
        o->aux = R(0x40);
        if (!m[SC_HELD] || con_smashed(o)) { if (!m[SC_HELD]) m[SC_HELD] = 1; con_free(); SOUND(0x35); o->fate = 5; break; }
        grey(1); held_input(0);
        break;
    case C_HARDEN:
        o->cls = 0; en_hold(o, o->timer > 1 ? 15 : 16);
        if (!--o->timer) { o->phase = C_WET; o->timer = 120; }
        break;
    case C_WET: case C_BLOCK:
        en_hold(o, 16);
        if (o->phase == C_WET && !touches_player(o, 16, 16)) o->phase = C_BLOCK;   /* solid once Mega Man is out of it */
        if (o->phase == C_BLOCK) { box(o, 5, 0, 16, 16); con_stop_shots(o); } else o->cls = 0;
        if (!con_smashed(o) && o->timer) { --o->timer; break; }
        o->phase = C_CRACK; o->timer = 8; o->cls = 0; SOUND(0x35);
        break;
    default:
        o->cls = 0; en_hold(o, o->phase == C_CRACK ? 17 : 18);
        if (o->timer) { --o->timer; break; }
        if (o->phase == C_CRACK) { o->phase = C_RUBBLE; o->timer = 4; } else o->fate = 2;
        break;
    }
}
/* Wet concrete in the air holds whom it hurts (MM9 reads the hit's own result too, $8001D8A4). MM6 looks for the hit after the shot
 * has moved: a test of our own before that came too late for all that falls on him from above, which hurt and did not hold (issue 96) */
void mm6_en9x_hurt(int slot)
{
    uint8_t *m = sram();
    if (en_slot_kind(slot) != T_CONC || R(O_PHASE + slot) != C_AIR || m[SC_HELD] || !pl_alive()) return;
    m[SC_HELD] = 40; m[SC_STUN] = 0; W(O_PHASE + slot, C_HOLD); W(O_AUX + slot, R(0x40));
    CTRACE("stuck\n");
}
static void ai_concrete(Obj *o)
{
    if (o->phase < C_AIR && o->slot == 8) ai_con_body(o); else ai_con_shot(o);
}
/* MM6's side of him: his kind, the intro's pose (the last of anim 1), the colours of sprite rows 2 and 3 */
int mm6_en9x_boss(int k, uint16_t *body, uint8_t *intro, uint8_t *pose, uint8_t pal[2][3], uint8_t *probe_y)
{
    const int s = mm6x_x9_stage(k);
    int t = 0, b = 0;
    if (s < 0 || !mm6_en9x_ready(k)) return 0;
    while (b < NMASTER && (k_master[b].stage != s || !k_master[b].nintro)) ++b;
    while (k_type[t].type != (b < NMASTER ? k_master[b].type : T_CONC)) ++t;
    uint8_t have[2] = {0, 0};
    memset(pal, 0x0F, 6);
    *body = k_type[t].type; *intro = 1; *pose = (uint8_t)((b < NMASTER ? k_master[b].nintro : CF_INTRO) - 1);
    if (b < NMASTER) *probe_y = (uint8_t)k_master[b].probe;
    return want_rows(s, t, pal, have);
}
/* The entrance's picture (its number in the intro's table) at a step of the bar, which MM6 draws once in 4 frames; the tables
 * hold MM9's ticks. Each picture gets a step at least, but Fake Man's flicker (2 ticks) skips some. (The tables themselves are in
 * the cartridge's banks and must stay: a savestate only loads with the same cartridge. MM10's hold steps already.) */
int mm6_en9x_pose(int k, int step)
{
    const int s = mm6x_x9_stage(k);
    int b = 0, ticks = 0, end = 0;
    if (!mm6x_is_mm9(k)) return -1;
    while (b < NMASTER && (k_master[b].stage != s || !k_master[b].nintro)) ++b;
    if (b == NMASTER && s != 7) return -1;
    const int n = b < NMASTER ? k_master[b].nintro : CF_INTRO;
    for (int i = 1; i < n; ++i) {
        const int d = b < NMASTER ? k_master[b].intro[i].dur : k_con_intro[i].dur, to = ((ticks += d) + 2) / 4;
        end = to > end ? to : b < NMASTER && k_master[b].type == T_FAKE && d == 2 ? end : end + 1;
        if (step < end) return i;
    }
    return n - 1;
}
int mm6_en9x_boss_tiles(int k) { return mm6x_x9_stage(k) == 7; }
/* The sprite pass: f = the frame of his kind it draws, -1 none. The tiles go in with those sprites, at their DMA in the
 * NMI (the pass itself can come after the picture has started, on a busy frame). */
void mm6_en9x_boss_drawn(int f) { en_stage_ram()[SC_DRAWN] = (uint8_t)(f + 1); }
void mm6_en9x_boss_dma(void)
{
    int f = en_stage_ram()[SC_DRAWN] - 1;
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (f >= CF_N && f < CF_N + CF_INTRO) f = k_con_intro[f - CF_N].pic;
    if (!chr || len < 0x2000 || f < 0 || f >= CF_BODY) return;
    for (int i = 0; i < s_con.n[f]; ++i) {
        unsigned at = 0x1000u + (unsigned)(s_con.base + i) * 16u;
        const uint8_t *src = s_chr + s_con.ids[f][i] * 16;
        if (memcmp(chr + at, src, 16)) for (unsigned b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(at + b), src[b]);
    }
}

#include "mm6_robots9x.h"
#include "mm6_castle9x.h"
/* The wishes (WISH): the row that nothing in view needs gets their colours, and has the room's back when something does */
static void wish_colours(int s, int room)
{
    const int cam = R(0x57) << 8 | R(0x56), side = mm6_wide_drawn() ? 104 : 16;
    unsigned used = 0, seen = 0;
    if (!s_st[s].nwish || room < 0 || room >= s_st[s].def.nrooms || R(0x0376) != 0x20) return;   /* (not in a fade) */
    const Mm2Room *rm = &s_st[s].room[room];
    for (int slot = FIRST_SLOT; slot <= LAST_SLOT; ++slot) {
        const int type = en_slot_kind(slot), sx = px(en_get_x(slot)) - cam;
        int t = 0;
        if (type < 0 || sx < -side || sx > 256 + side) continue;
        while (t < NTYPE && k_type[t].type != type) ++t;
        if (t == NTYPE) continue;
        for (int g = 0; g < 4; ++g) used |= 1u << row_of(s, t, g);
        const int o = wish_no(s, t, 0);
        if (o >= 0) seen |= 1u << o;
    }
    for (int o = 0; o < s_st[s].nwish; ++o) {
        uint8_t c[3];
        int has = 0;
        if (!wish_set(s, o, c)) continue;
        for (int r = 3; r >= 2; --r) {
            if (!row_shows(r, c)) continue;
            if (used >> r & 1 && memcmp(c, rm->pal[r - 2], 3)) { for (int i = 0; i < 3; ++i) W(0x0371 + 4 * r + i, rm->pal[r - 2][i]); W(0x46, 1); }
            else { has = 1; if (seen >> o & 1) used |= 1u << r; }
        }
        for (int r = 3; r >= 2 && !has && seen >> o & 1; --r) {
            if (used >> r & 1) continue;
            for (int i = 0; i < 3; ++i) W(0x0371 + 4 * r + i, c[i]);
            W(0x46, 1); used |= 1u << r; has = 1;
        }
    }
}
/* The castle: two kinds of a page (or of neighbours) that want sprite row 2 or 3 in different colours. The room has one kind's;
 * while only others are in view the row gets theirs. (Leaves the row alone unless it shows one of the page's kinds: fades) */
static void view_colours(int k, int s)
{
    const int cam = R(0x57) << 8 | R(0x56);
    uint8_t have[2] = {0, 0}, want[2][3];
    s_vpal = s_st[s].vpal;
    for (int slot = FIRST_SLOT; slot <= LAST_SLOT; ++slot) {
        const int type = en_slot_kind(slot), sx = px(en_get_x(slot)) - cam;
        int t = 0;
        if (type < 0 || sx < -16 || sx > 272) continue;
        if (mm6_bass_selected() && (type == T_W1_FORTE7 || type == T_W1_FSHOT7 || type == T_W2_SUPER7 || type == T_W2_SGOS7 || type == T_W2_SSHOT7 || (type == T_W4_WILY7 && R(O_PHASE + slot) == 3))) return;   /* [RIVAL] he is Mega Man now, and Treble Rush: their own code sets the rows (mm6_b7_forte.h, _super.h, _capsule.h) */
        while (t < NTYPE && k_type[t].type != type) ++t;
        for (int g = 0; t < NTYPE && g < 4; ++g) {
            const int r = row_of(s, t, g) - 2;
            uint8_t c[3];
            if (!(k_type[t].row[g] & OWN) || r < 0 || (have[r] == 2 && type != T_SENSOR10) || have[r] == 3 || !set_colours(t, g, c)) continue;
            int same = 1;
            for (int i = 0; i < 3; ++i) same &= R(0x0379 + r * 4 + i) == c[i];
            if (type == T_SENSOR10) { memcpy(want[r], c, 3); have[r] = same ? 2 : 3; if (same) break; }   /* ([MM10] it comes first: of the pusher's only the lamp is in this row) */
            else if (same) have[r] = 2;                  /* somebody in view has the colours that are there */
            else if (!have[r]) { memcpy(want[r], c, 3); have[r] = 1; }
        }
    }
    for (int r = 0; r < 2; ++r) {
        int planned = 0;
        for (int t = 0; (have[r] & 1) && t < NTYPE && !planned; ++t)
            for (int g = 0; g < 4 && !planned; ++g) {
                uint8_t c[3];
                if (!(k_type[t].row[g] & OWN) || row_of(s, t, g) - 2 != r || !set_colours(t, g, c)) continue;
                planned = 1;
                for (int i = 0; i < 3; ++i) planned &= R(0x0379 + r * 4 + i) == c[i];
            }
        if (!planned) continue;
        for (int i = 0; i < 3; ++i) W(0x0379 + r * 4 + i, want[r][i]);
        W(0x46, 1);
    }
    (void)k;
}
#include "mm6_masters9x.h"
#include "mm6_castleboss9x.h"
#include "mm6_blade10x.h"                               /* [MM10] */
#define E10_CODE
#include "mm6_e10_all.h"
#undef E10_CODE
static int child_as(const Obj *o, unsigned type, int x, int y, int right, int phase)   /* child() of another kind (k_mate10) */
{
    int s = en_spawn(o->stage, type, x, y, right);
    if (s >= 0) W(O_PHASE + s, phase);
    return s;
}
#define B10_CODE
#include "mm6_b10_all.h"
#undef B10_CODE
#define E7_CODE
#include "mm6_e7.h"                                      /* [MM7] */
#undef E7_CODE
static void e10_tick(int k, int st)
{
    mini_tick(k, st);
    switch (st) {
#define E10_TICK
#include "mm6_e10_all.h"
#undef E10_TICK
    default: break;
    }
}

AiFn mm6_ai9(unsigned type)
{
    switch (type) {
    case T_MET: case T_MET_UP: return ai_met;
    case T_POLICE: case T_POLICE_G: return ai_police;
    case T_PROP: return ai_propeller;
    case T_BRICK: return ai_brick;
    case T_PAINTER: return ai_painter;
    case T_BEAM: return ai_beam;
    case T_GATE: return ai_gate;
    case T_FLOW: return ai_flow;
    case T_SHIELD: return ai_shield;
    case T_TELLY: return ai_telly;
    case T_DISC: return ai_disc;
    case T_WELDER: return ai_welder;
    case T_JOE: return ai_joe;
    case T_WALLC: return ai_wallcannon;
    case T_SHADOW: return ai_shadow;
    case T_NINJA: return ai_ninja;
    case T_OCTOPUS: return ai_octopus;
    case T_MINE: return ai_mine;
    case T_SCISSORS: return ai_scissors;
    case T_BIGEYE: return ai_bigeye;
    case T_JET: return ai_jet;
    case T_EYE: case T_EYE_Y: return ai_eye;
    case T_SAUCER: return ai_saucer;
    case T_BALLOON: return ai_balloon;
    case T_BOMBPOT: return ai_bombpot;
    case T_UMBRELLA: return ai_umbrella;
    case T_PLANT: case T_PLANTC: return ai_rocketplant;
    case T_FISH: return ai_fish;
    case T_PLASMA: return ai_plasma;
    case T_WHEEL: return ai_wheel;
    case T_TOTEM: case T_TOTEM_G: return ai_totem;
    case T_BUWN0: case T_BUWN1: case T_BUWN2: case T_BUWN3: return ai_buwn;
    case T_WARP: return ai_warp;
    case T_LAVA: return ai_lava;
    case T_UTU: return ai_plant;
    case T_PIERO: return ai_piero;
    case T_HORN: return ai_horn;
    case T_SWING: return ai_swing;
    case T_MOVE: return ai_move;
    case T_ROLL: return ai_roll;
    case T_BUB_A: case T_BUB_B: case T_BUB_G: return ai_bubble;
    case T_UP: case T_DOWN: return ai_block;
    case T_GAB: return ai_gab;
    case T_SPIDER: return ai_spider;
    case T_CANNON_L: case T_CANNON_R: return ai_cannon;
    case T_JUMP: return ai_jump;
    case T_HOLE: return ai_hole;
    case T_BARD: return ai_bard;
    case T_ELE: case T_ELE_B: return ai_elephant;
    case T_CONC: return ai_concrete;
    case T_MAGMA: return ai_magma;
    case T_HORNET: return ai_hornet;
    case T_GALAXY: return ai_galaxy;
    case T_TORNADO: return ai_tornado;
    case T_JEWEL: return ai_jewel;
    case T_SPLASH: return ai_splash;
    case T_PLUG: return ai_plug;
    case T_FAKE: return ai_fake;
    case T_DRAGON: return ai_dragon;
    case T_STONE: return ai_stone;
    case T_PUSHER: return ai_pusher;
    case T_SHARK: return ai_shark;
    case T_TWIN: return ai_twin;
    case T_WILY: return ai_wily;
    case T_AXE10: return ai_axe10;
    case T_CANNON10: return ai_cannon10;
    case T_PROP10: return ai_prop10;
    case T_SPRING10: return ai_spring10;
    case T_SPIDER10: case T_SPIDER10L: return ai_spider10;
    case T_SEESAW10: return ai_seesaw10;
    case T_WAVE10: case T_WAVE10L: return ai_wave10;
#define E7_CASES
#include "mm6_e7.h"                                      /* [MM7] */
#undef E7_CASES
#define E10_CASES
#include "mm6_e10_all.h"
#undef E10_CASES
#define B10_CASES
#include "mm6_b10_all.h"
#undef B10_CASES
    case T_FORT10: return ai_fort10;
    case T_BLADE10: return ai_blade10;
    case T_CBLOCK10: return ai_cblock10;
    default: return NULL;
    }
}
/* (in every save state: mm6_keep.h) */
NES_MOD_CONSTRUCTOR(keep_mm6_enemies9x)
{
    MM6_KEEP("en9.tiles", s_dma);
    MM6_KEEP("en7.own", s_own7);
    MM6_KEEP("en7.ram", s_ram7);                                         /* mm6_e7.h */
    MM6_KEEP("en9.sky", s_sky);
    MM6_KEEP("en9.up94", s_up94);                                        /* mm6_gimmicks9x.h */
    MM6_KEEP("en9.fort.tiles", s_fslot); MM6_KEEP("en9.fort.ntiles", s_fnslot); MM6_KEEP("en9.fort.tiles-of", s_fslot_at);   /* mm6_blade10x.h */
    MM6_KEEP("en9.fort.dirty", s_fdirty); MM6_KEEP("en9.fort.page", s_fpage); MM6_KEEP("en9.fort.stage", s_fk);
    MM6_KEEP("en9.fort.x", s_fx); MM6_KEEP("en9.fort.y", s_fy); MM6_KEEP("en9.fort.gate", s_fg); MM6_KEEP("en9.fort.bulb", s_fbulb);
    MM6_KEEP("en9.bulb.want", s_bwant);                                  /* mm6_e10_mini.h */
    MM6_KEEP("en9.nitro.where", s_nwhere); MM6_KEEP("en9.nitro.wait", s_nwait);   /* mm6_e10_nitro.h */
}
int mm6_en9x_boss_side(int *floor, int *drawn)
{
    const int k = mm6_crossover_current();
    if (mm6x_is_mm7(k)) return *drawn = e7_side(k);
    if (!mm6x_is_mm9(k) && !mm6x_is_mm10(k) && !mm6x_is_end9(k) && !mm6x_is_end10(k)) { *drawn = 0; return 0; }   /* (another game's kinds have the same numbers: Gemini Man, Dark Man 4) */
    const int kind = en_slot_kind(8);
    *drawn = kind == T_TWIN || kind == T_CAPSULE10 || kind == T_CRAB10 || kind == T_SHARK || kind == T_MACHINE10;
    if (crab_phase10() >= 0) { *floor = CRAB_FLOOR; return 1; }
    if (sk_phase() >= 0) { const int part = sram()[SM_PART]; return part == 3 ? 1 : part ? -1 : 0; }   /* the shark: its tail and body are cut at the left, its head at the right */
    if (mw_phase() >= 0) return 1;                       /* MM10's Wily machine comes in at the right and reaches the edge */
    return 0;
}

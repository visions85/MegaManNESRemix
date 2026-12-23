/* [PM] Mega Man or Proto Man, chosen on the stage select (mm6_select.c), with clears kept per character.
 *
 * The game's clear state (every boss beaten, castle progress, rematches, MM9's versions, Fake Man, the
 * Endless record) always describes the character playing; the other one's sits here as a blob, in the
 * same getters' and setters' terms as the save (mm6_save.c). A swap (only on the stage select) captures
 * the live state, applies the blob and keeps the captured one. Shared, never swapped: weapons and their
 * energy, MM6's Beat parts and Energy Balancer, the MM5 letters, the Magnet Beam, tanks, lives, screws
 * and the shop's items.
 *
 * Weapons are shared: a crossover weapon is owned when either character beat its boss (mm6_weapons.c
 * asks mm6_char_other_beaten), MM9's through its own mask (mm6_weapons_mm9, kept apart from the clears).
 * MM6's own weapons follow its $0692-$0695 bits at every stage entry (3B:BA3F: for each of 12 entries,
 * $0692 + BA79[y] & BA85[y] set -> $0688 + BA91[y] = $1B); only the Robot Master bits (0-1 of each byte,
 * 3F:F4E7's F6B7) are per character, so before MM6's own refill the weapons the other character won are
 * filled the same way (mm6_char_mm6_weapons).
 *
 * Machine-side state: savestate record "mm6.char" (the character, the other's blob). */
#include "mm6_char.h"
#include "mm6_bosses.h"
#include "mm6_crossover.h"
#include "mm6_end9.h"
#include "mm6_exit.h"
#include "mm6_hub.h"
#include "mm6_weapons.h"
#include "mm6_wily1.h"
#include "mm6_wily2.h"
#include "mm6_wily3.h"
#include "mm6_wily4.h"
#include "mm6_wily5.h"
#include "mm6_wily9.h"
#include "mm6_wily10.h"   /* [MM10] */
#include "cyc_mod.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define RM_BITS 0x03   /* $0692-$0695: bits 0-1 the Robot Masters (3F:F6AF / F6B7), the rest items */

static uint8_t s_proto;
static uint8_t s_other[MM6_CHAR_BLOB], s_other10[MM6_CHAR_BLOB10];

/* Blob: 0-3 MM6's Robot Master bits ($0692-$0695 & 3), 4-11 the crossover mask (low byte first), 12 MM2
 * Wily stage, 13 its capsules, 14 MM6's fortress stage, 15-18 MM6 Wily 3's capsules, 19-20 MM3 castle and
 * refights, 21-23 MM4's, 24 MM1's, 25-31 the rematch room, 32-34 MM5's, 35-37 MM9's bosses per version,
 * 38-46 MM9's castle per version (cleared, flags, rematches), 47 Fake Man, 48-50 the Endless record. */
static void capture(uint8_t b[MM6_CHAR_BLOB])
{
    memset(b, 0, MM6_CHAR_BLOB);
    for (int i = 0; i < 4; ++i) b[i] = (uint8_t)(R(0x0692 + i) & RM_BITS);
    const uint64_t k = mm6_bosses_beaten();
    for (int i = 0; i < 8; ++i) b[4 + i] = (uint8_t)(k >> (8 * i));
    b[12] = mm6_wily2_progress(); b[13] = mm6_wily2_hub_done();
    b[14] = mm6_exit_fortress(); mm6_exit_caps(b + 15);
    b[19] = mm6_wily3_progress(); b[20] = mm6_wily3_refights();
    b[21] = mm6_wily4_beaten(); b[22] = mm6_wily4_flags(); b[23] = mm6_wily4_refights();
    b[24] = mm6_wily1_progress();
    mm6_hub_save(b + 25);
    b[32] = mm6_wily5_beaten(); b[33] = mm6_wily5_flags(); b[34] = mm6_wily5_refights();
    for (int m = 0; m < 3; ++m) {
        b[35 + m] = mm6_bosses_clears9(m);
        b[38 + 3 * m] = mm6_wily9_beaten(m); b[39 + 3 * m] = mm6_wily9_flags(m); b[40 + 3 * m] = mm6_wily9_refights_of(m);
    }
    b[47] = (uint8_t)mm6_bosses_special9();
    const uint32_t n = mm6_end9_best();
    b[48] = (uint8_t)n; b[49] = (uint8_t)(n >> 8); b[50] = (uint8_t)(n >> 16);
}
static void apply(const uint8_t b[MM6_CHAR_BLOB])
{
    for (int i = 0; i < 4; ++i) W(0x0692 + i, (R(0x0692 + i) & ~RM_BITS) | (b[i] & RM_BITS));
    uint64_t k = 0;
    for (int i = 0; i < 8; ++i) k |= (uint64_t)b[4 + i] << (8 * i);
    mm6_bosses_set_beaten(k);
    mm6_wily2_set_progress(b[12]); mm6_wily2_set_hub(b[13]);
    mm6_exit_set_fortress(b[14]); mm6_exit_set_caps(b + 15);   /* (set_fortress forgets the capsules: caps after it) */
    mm6_wily3_set_progress(b[19]); mm6_wily3_set_refights(b[20]);
    mm6_wily4_set(b[21], b[22], b[23]);
    mm6_wily1_set_progress(b[24]);
    mm6_hub_load(b + 25);
    mm6_wily5_set_progress(b[32], b[33], b[34]);
    for (int m = 0; m < 3; ++m) {
        mm6_bosses_set_clears9(m, b[35 + m]);
        mm6_wily9_set_progress(m, b[38 + 3 * m], b[39 + 3 * m], b[40 + 3 * m]);
    }
    mm6_bosses_set_special9(b[47] & 1);
    mm6_end9_set_best((uint32_t)b[48] | (uint32_t)b[49] << 8 | (uint32_t)b[50] << 16);
}

/* [PM] Hero / Superhero, the special stage and Endless Attack are Mega Man's alone (as MM9: Proto Man is not in
 * them), so their records are one set, whoever is chosen: MM9's bosses and castle in versions 1-2, Fake Man, Endless */
static int shared(int i) { return i == 36 || i == 37 || (i >= 41 && i <= 50); }
int mm6_char_proto(void) { return s_proto; }
void mm6_char_set_proto(int proto)
{
    proto = proto != 0;
    if (proto == s_proto) return;
    uint8_t live[MM6_CHAR_BLOB], next[MM6_CHAR_BLOB];
    capture(live);
    memcpy(next, s_other, sizeof next);
    for (int i = 0; i < MM6_CHAR_BLOB; ++i) if (shared(i)) next[i] = live[i];
    apply(next);
    memcpy(s_other, live, sizeof live);
    const uint8_t live10[MM6_CHAR_BLOB10] = {mm6_wily10_beaten(), mm6_wily10_flags(), mm6_wily10_refights()};   /* [MM10] */
    mm6_wily10_set_progress(s_other10[0], s_other10[1], s_other10[2]);
    memcpy(s_other10, live10, sizeof live10);
    s_proto = (uint8_t)proto;
    mm6_weapons_set_mm9(mm6_weapons_mm9() | mm6_bosses_beaten9());   /* (shared: already a union; kept so) */
    fprintf(stderr, "[char] now %s\n", proto ? "Proto Man" : "Mega Man");
}
uint64_t mm6_char_other_beaten(void)
{
    uint64_t k = 0;
    for (int i = 0; i < 8; ++i) k |= (uint64_t)s_other[4 + i] << (8 * i);
    return k;
}
uint8_t mm6_char_other_beaten9(void) { return (uint8_t)(s_other[35] | s_other[36] | s_other[37]); }

void mm6_char_mm6_weapons(void)
{
    if (R(0x51) >= 9) return;                                   /* as BA41: MM6's stages 0-8 only */
    for (int y = 0; y < 12; ++y) {
        const int x = cyc_mod_prg_bank_read(0x3B, (uint16_t)(0xBA79 + y));
        const int m = cyc_mod_prg_bank_read(0x3B, (uint16_t)(0xBA85 + y));
        const int w = cyc_mod_prg_bank_read(0x3B, (uint16_t)(0xBA91 + y));
        if (x < 0 || x > 3 || m < 0 || w < 0) continue;
        if (s_other[x] & m & RM_BITS) W(0x0688 + w, 0x1B);
    }
}

void mm6_char_save(uint8_t out[MM6_CHAR_SAVE])
{
    out[0] = s_proto;
    memcpy(out + 1, s_other, MM6_CHAR_BLOB);
}
void mm6_char_load(const uint8_t *in)
{
    s_proto = in ? in[0] & 1 : getenv("MM6_PROTO") != NULL;   /* QA: MM6_PROTO=1 starts a new game as Proto Man */
    if (in) memcpy(s_other, in + 1, MM6_CHAR_BLOB);
    else memset(s_other, 0, sizeof s_other);
}

void mm6_char_save10(uint8_t out[MM6_CHAR_BLOB10]) { memcpy(out, s_other10, sizeof s_other10); }
void mm6_char_load10(const uint8_t *in) { if (in) memcpy(s_other10, in, sizeof s_other10); else memset(s_other10, 0, sizeof s_other10); }

enum { SS_LEN = MM6_CHAR_SAVE + MM6_CHAR_BLOB10 };          /* ([MM10] states from before its castle: MM6_CHAR_SAVE) */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < SS_LEN) return -1;
    mm6_char_save(out);
    mm6_char_save10(out + MM6_CHAR_SAVE);
    return SS_LEN;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && (len == MM6_CHAR_SAVE || len == SS_LEN) && in[0] <= 1); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    mm6_char_load(len ? in : NULL);
    mm6_char_load10(len == SS_LEN ? in + MM6_CHAR_SAVE : NULL);
    return 1;
}
void mm6_char_register(void)
{
    nes_mod_register_savestate_hook("mm6.char", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.char", ss_valid);
    s_proto = getenv("MM6_PROTO") != NULL;
}

/* [PM] Mega Man, Proto Man or [BASS] Bass, chosen on PLAYER SELECT (mm6_psel.c), with clears kept per character.
 *
 * The game's clear state (every boss beaten, castle progress, rematches, MM9's versions, Fake Man, the
 * Endless record) always describes the character playing; the others' sit here as blobs, in the
 * same getters' and setters' terms as the save (mm6_save.c). A swap (only as the stage select begins) captures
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
 * Proto Man and Bass are bought in the shop first (user, 2026-12-22), in any save slot (2026-12-23), or OPTIONS' cheat
 * offers them at once (2026-12-27); who already plays, or has cleared something in a save, is not taken away
 * (mm6_char_played; mm6_save.c's players_earned).
 *
 * Saves and states: the character, then the first of the other two in order (Mega Man, Proto Man, Bass) where
 * files from before Bass kept "the other one", then the second. An older file's second is empty: Bass's.
 * Machine-side state: savestate record "mm6.char". */
#include "mm6_char.h"
#include "mm6_bass.h"
#include "mm6_bosses.h"
#include "mm6_shop.h"
#include "mm6_crossover.h"
#include "mm6_end9.h"
#include "mm6_end10.h"
#include "mm6_endnes.h"
#include "mm6_endsup.h"
#include "mm6_exit.h"
#include "mm6_hub.h"
#include "mm6_stats.h"
#include "mm6_weapons.h"
#include "mm6_wily1.h"
#include "mm6_wily2.h"
#include "mm6_wily3.h"
#include "mm6_wily4.h"
#include "mm6_wily5.h"
#include "mm6_wily9.h"
#include "mm6_wily7.h"
#include "mm6_wily10.h"   /* [MM10] */
#include "cyc_mod.h"
#include "mod_savestate.h"
#include "mod_function_hooks.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define RM_BITS 0x03   /* $0692-$0695: bits 0-1 the Robot Masters (3F:F6AF / F6B7), the rest items */

static uint8_t s_who;
static uint8_t s_blob[MM6_CHARS][MM6_CHAR_BLOB], s_blob10[MM6_CHARS][MM6_CHAR_BLOB10], s_blob7[MM6_CHARS][MM6_CHAR_BLOB7];   /* (the playing one's: not used) */
static uint8_t s_rec10[MM6_CHARS][3];                                                    /* [E10] MM10's Endless records, likewise */
static uint8_t s_hub10[MM6_CHARS][MM6_HUB_SAVE10];                                       /* [MM10] MM10's in the rematch room, likewise */
static uint8_t s_hub7[MM6_CHARS];                                                        /* [MM7] MM7's there, likewise */
static uint8_t s_mm2[MM6_CHARS][2];                                                      /* [M2] MM2's stages completed in Normal and Difficult, likewise */
static uint8_t s_710[MM6_CHARS][2];                                                      /* [MM7] [MM10] their Robot Masters beaten, likewise */
static uint8_t s_old_state;                                                              /* a state from before: 1 the clears of MM7 and MM10, 2 the records too were each his own */
static int other(int n) { return n < s_who ? n : n + 1; }                                /* the first, second, third of the others, in order */
enum { OTHERS = MM6_CHARS - 1 };

/* Blob: 0-3 MM6's Robot Master bits ($0692-$0695 & 3), 4-11 the crossover mask (low byte first), 12 MM2
 * Wily stage, 13 its capsules, 14 MM6's fortress stage, 15-18 MM6 Wily 3's capsules, 19-20 MM3 castle and
 * refights, 21-23 MM4's, 24 MM1's, 25-31 the rematch room, 32-34 MM5's, 35-37 MM9's bosses per version,
 * 38-46 MM9's castle per version (cleared, flags, rematches), 47 Fake Man (and MM10's special stages), 48-50 the Endless record. */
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
    b[47] = (uint8_t)mm6_bosses_specials();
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
    mm6_bosses_set_specials(b[47]);
    mm6_end9_set_best((uint32_t)b[48] | (uint32_t)b[49] << 8 | (uint32_t)b[50] << 16);
}

/* [PM] Hero / Superhero and the special stage are Mega Man's alone (as MM9: Proto Man is not in them), so their
 * records are one set, whoever is chosen: MM9's bosses and castle in versions 1-2, Fake Man.
 * Byte 47 is Fake Man's bit alone: bits 1-3, MM10's special stages, are per character (everyone may play them).
 * Both Endless Attacks are everyone's, with a record each (user, 2026-12-23): MM9's in the blob, MM10's in s_rec10. */
static int shared(int i) { return i == 36 || i == 37 || (i >= 41 && i <= 47); }
/* a character's clears hold something of his own */
static int played(const uint8_t *blob, const uint8_t *blob10, const uint8_t *rec10, const uint8_t *blob7, const uint8_t *m710)
{
    if (m710[0] || m710[1]) return 1;
    for (int i = 0; i < MM6_CHAR_BLOB; ++i) if ((!shared(i) && blob[i]) || (i == 47 && blob[i] & 0x0E)) return 1;
    for (int i = 0; i < MM6_CHAR_BLOB10; ++i) if (blob10[i]) return 1;
    for (int i = 0; i < 3; ++i) if (rec10[i]) return 1;
    for (int i = 0; i < MM6_CHAR_BLOB7; ++i) if (blob7[i]) return 1;
    return 0;
}
/* [PSEL] the characters a save has played: bit n; its parts as mm6_char_save, _save10, _save3, _save_e10, _save7 and _save_710 wrote them */
int mm6_char_played(const uint8_t *save, const uint8_t *save10, const uint8_t *save3, const uint8_t *save_e10, const uint8_t *save7, const uint8_t *save_710, int old_records)
{
    const int who = save[0] < MM6_CHARS ? save[0] : 0;
    int m = 1 << MM6_CHAR_MEGA | 1 << who;
    for (int n = 0, c = 0; c < MM6_CHAR_ZERO; ++c) {        /* (Zero's clears are their own block: mm6_save.c) */
        if (c == who) continue;
        uint8_t blob[MM6_CHAR_BLOB];
        memcpy(blob, n ? save3 : save + 1, sizeof blob);
        if (old_records) memset(blob + 48, 0, 3);             /* (Mega Man's then, whoever's place it has) */
        if (played(blob, n ? save3 + MM6_CHAR_BLOB : save10, save_e10 + 3 * n, save7 + MM6_CHAR_BLOB7 * n, save_710 + 2 * n)) m |= 1 << c;
        ++n;
    }
    return m;
}
static void put24(uint8_t *b, uint32_t n) { b[0] = (uint8_t)n; b[1] = (uint8_t)(n >> 8); b[2] = (uint8_t)(n >> 16); }
static uint32_t get24(const uint8_t *b) { return (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16; }
/* From before each had his own: MM9's record was Mega Man's, whoever is chosen (saves up to version 26, older states) */
void mm6_char_old_records(void)
{
    if (s_who != MM6_CHAR_MEGA) { put24(s_blob[MM6_CHAR_MEGA] + 48, mm6_end9_best()); mm6_end9_set_best(0); }
    for (int c = 1; c < MM6_CHARS; ++c) put24(s_blob[c] + 48, 0);
}
/* [MM7] [MM10] Up to version 36 their Robot Masters beaten were one set, the weapons won, whoever had beaten them (F9 report 18ff65). Whose they were a save does not
 * say, and nobody is to lose one: they stay Mega Man's and everyone's who has cleared anything in this save or died in it (the stats), and the one's who plays unless
 * somebody is in that castle already. Another one begins with none. */
void mm6_char_old_clears(void)
{
    const uint8_t won[2] = {(uint8_t)mm6_weapons_mm7(), (uint8_t)mm6_weapons_mm10()};
    const uint8_t none[2] = {0}, here10[MM6_CHAR_BLOB10] = {mm6_wily10_beaten(), mm6_wily10_flags(), mm6_wily10_refights()}, here7[MM6_CHAR_BLOB7] = {mm6_wily7_beaten(), mm6_wily7_flags(), mm6_wily7_refights()};
    uint8_t here[MM6_CHAR_BLOB], rec[3];
    int who = 1 << MM6_CHAR_MEGA, castle[2] = {0};
    capture(here); put24(rec, mm6_end10_best());
    for (int c = 0; c < MM6_CHARS; ++c) {
        const int me = c == s_who;
        const uint8_t *b7 = me ? here7 : s_blob7[c], *b10 = me ? here10 : s_blob10[c];
        if (played(me ? here : s_blob[c], b10, me ? rec : s_rec10[c], b7, none) || mm6_stats_died(c)) who |= 1 << c;
        for (int i = 0; i < 3; ++i) { castle[0] |= b7[i]; castle[1] |= b10[i]; }
    }
    for (int c = 0; c < MM6_CHARS; ++c) for (int g = 0; g < 2; ++g) s_710[c][g] = who >> c & 1 || (c == s_who && !castle[g]) ? won[g] : 0;
    mm6_bosses_set_clears7(s_710[s_who][0]); mm6_bosses_set_clears10(s_710[s_who][1]);
}
void mm6_char_frame(void)                                    /* (every record of the state is in by now) */
{
    if (s_old_state > 1) mm6_char_old_records();
    if (s_old_state) mm6_char_old_clears();
    s_old_state = 0;
}
int mm6_char_who(void) { return s_who; }
int mm6_char_completed(int g)
{
    static const uint8_t at[6] = {0, 24, 12, 19, 22, 33};       /* the castle's byte in a blob, bit 7: cleared (MM9: any version) */
    const int now = g == 1 ? mm6_wily1_cleared() : g == 2 ? mm6_wily2_cleared() : g == 3 ? mm6_wily3_cleared() : g == 4 ? mm6_wily4_cleared() : g == 5 ? mm6_wily5_cleared() :
                    g == 6 ? mm6_endsup_mm6_completed() : g == 9 ? mm6_wily9_cleared() : g == 10 ? mm6_wily10_cleared() : g == 7 ? mm6_wily7_cleared() : 0;
    if (now) return 1;
    for (int i = 0; i < OTHERS; ++i) {
        const uint8_t *b = s_blob[other(i)];
        if (g >= 1 && g <= 5 && b[at[g]] & 0x80) return 1;
        if (g == 9 && (b[39] | b[42] | b[45]) & 0x80) return 1;
        if (g == 10 && s_blob10[other(i)][1] & 0x80) return 1;
        if (g == 7 && s_blob7[other(i)][1] & 0x80) return 1;
    }
    return 0;
}
int mm6_char_any_end(int g)
{
    if (g == 9 ? mm6_end9_best() : mm6_end10_best()) return 1;
    for (int i = 0; i < OTHERS; ++i) if (get24(g == 9 ? s_blob[other(i)] + 48 : s_rec10[other(i)])) return 1;
    return 0;
}
int mm6_char_proto(void) { return s_who == MM6_CHAR_PROTO; }
int mm6_char_bass(void) { return s_who == MM6_CHAR_BASS; }
int mm6_char_zero(void) { return s_who == MM6_CHAR_ZERO; }
void mm6_char_set(int who)
{
    static const char *const k_name[MM6_CHARS] = {"Mega Man", "Proto Man", "Bass", "Zero"};
    if (who < 0 || who >= MM6_CHARS || who == s_who) return;
    uint8_t *live = s_blob[s_who], *live10 = s_blob10[s_who], next[MM6_CHAR_BLOB];
    capture(live);
    memcpy(next, s_blob[who], sizeof next);
    for (int i = 0; i < MM6_CHAR_BLOB; ++i) if (shared(i)) next[i] = i == 47 ? (uint8_t)((live[i] & 1) | (next[i] & 0x0E)) : live[i];
    apply(next);
    live10[0] = mm6_wily10_beaten(); live10[1] = mm6_wily10_flags(); live10[2] = mm6_wily10_refights();   /* [MM10] */
    mm6_wily10_set_progress(s_blob10[who][0], s_blob10[who][1], s_blob10[who][2]);
    mm6_hub_save10(s_hub10[s_who]); mm6_hub_load10(s_hub10[who]);     /* [MM10] */
    s_hub7[s_who] = (uint8_t)mm6_hub_won7(); mm6_hub_set_won7(s_hub7[who]);   /* [MM7] */
    { uint8_t *l7 = s_blob7[s_who]; l7[0] = mm6_wily7_beaten(); l7[1] = mm6_wily7_flags(); l7[2] = mm6_wily7_refights(); }   /* [MM7] */
    mm6_wily7_set_progress(s_blob7[who][0], s_blob7[who][1], s_blob7[who][2]);
    for (int m = 0; m < 2; ++m) { s_mm2[s_who][m] = mm6_bosses_clears2(m); mm6_bosses_set_clears2(m, s_mm2[who][m]); }   /* [M2] */
    s_710[s_who][0] = mm6_bosses_clears7(); s_710[s_who][1] = mm6_bosses_clears10();   /* [MM7] [MM10] */
    mm6_bosses_set_clears7(s_710[who][0]); mm6_bosses_set_clears10(s_710[who][1]);
    put24(s_rec10[s_who], mm6_end10_best()); mm6_end10_set_best(get24(s_rec10[who]));   /* [E10] */
    mm6_end9_forget_last(); mm6_end10_forget_last(); mm6_endnes_forget_last(); mm6_endsup_forget_last();
    s_who = (uint8_t)who;
    mm6_weapons_set_mm9(mm6_weapons_mm9() | mm6_bosses_beaten9());   /* (shared: already a union; kept so) */
    fprintf(stderr, "[char] now %s\n", k_name[who]);
}
uint64_t mm6_char_other_beaten(void)
{
    uint64_t k = 0;
    for (int n = 0; n < OTHERS; ++n)
        for (int i = 0; i < 8; ++i) k |= (uint64_t)s_blob[other(n)][4 + i] << (8 * i);
    return k;
}
uint8_t mm6_char_other_beaten9(void)
{
    uint8_t k = 0;
    for (int n = 0; n < OTHERS; ++n) for (int i = 35; i < 38; ++i) k |= s_blob[other(n)][i];
    return k;
}

int mm6_char_other_special10(void) { return (s_blob[other(0)][47] | s_blob[other(1)][47] | s_blob[other(2)][47]) >> 1 & 7; }   /* [MM10] */

void mm6_char_mm6_weapons(void)
{
    if (R(0x51) >= 9) return;                                   /* as BA41: MM6's stages 0-8 only */
    for (int y = 0; y < 12; ++y) {
        const int x = cyc_mod_prg_bank_read(0x3B, (uint16_t)(0xBA79 + y));
        const int m = cyc_mod_prg_bank_read(0x3B, (uint16_t)(0xBA85 + y));
        const int w = cyc_mod_prg_bank_read(0x3B, (uint16_t)(0xBA91 + y));
        if (x < 0 || x > 3 || m < 0 || w < 0) continue;
        if ((s_blob[other(0)][x] | s_blob[other(1)][x] | s_blob[other(2)][x]) & m & RM_BITS) W(0x0688 + w, 0x1B);
    }
}

static uint8_t qa_who(void)                                  /* QA: MM6_PROTO=1 / MM6_BASS=1: a new game starts as him */
{
    return getenv("MM6_ZERO") ? MM6_CHAR_ZERO : getenv("MM6_BASS") ? MM6_CHAR_BASS : getenv("MM6_PROTO") ? MM6_CHAR_PROTO : MM6_CHAR_MEGA;
}
void mm6_char_save(uint8_t out[MM6_CHAR_SAVE])
{
    out[0] = s_who;
    memcpy(out + 1, s_blob[other(0)], MM6_CHAR_BLOB);
}
void mm6_char_load(const uint8_t *in)
{
    memset(s_blob, 0, sizeof s_blob);
    memset(s_blob10, 0, sizeof s_blob10);
    memset(s_blob7, 0, sizeof s_blob7);
    memset(s_rec10, 0, sizeof s_rec10);
    memset(s_hub10, 0, sizeof s_hub10);
    memset(s_hub7, 0, sizeof s_hub7);
    memset(s_mm2, 0, sizeof s_mm2);
    memset(s_710, 0, sizeof s_710);
    s_old_state = 0;
    s_who = in ? in[0] < MM6_CHARS ? in[0] : 0 : qa_who();
    if (in) memcpy(s_blob[other(0)], in + 1, MM6_CHAR_BLOB);
}

void mm6_char_save10(uint8_t out[MM6_CHAR_BLOB10]) { memcpy(out, s_blob10[other(0)], MM6_CHAR_BLOB10); }
void mm6_char_load10(const uint8_t *in) { if (in) memcpy(s_blob10[other(0)], in, MM6_CHAR_BLOB10); else memset(s_blob10[other(0)], 0, MM6_CHAR_BLOB10); }

void mm6_char_save3(uint8_t out[MM6_CHAR_SAVE3])
{
    memcpy(out, s_blob[other(1)], MM6_CHAR_BLOB);
    memcpy(out + MM6_CHAR_BLOB, s_blob10[other(1)], MM6_CHAR_BLOB10);
}
void mm6_char_load3(const uint8_t *in)
{
    static const uint8_t none[MM6_CHAR_SAVE3];
    if (!in) in = none;
    memcpy(s_blob[other(1)], in, MM6_CHAR_BLOB);
    memcpy(s_blob10[other(1)], in + MM6_CHAR_BLOB, MM6_CHAR_BLOB10);
}

/* [ZERO] version 38: the third other's, everything in one block. A save from before has nothing here, and whoever is third then is Zero (the
 * others stand in order) */
void mm6_char_save4(uint8_t out[MM6_CHAR_SAVE_4])
{
    const int c = other(2);
    uint8_t *q = out;
    memcpy(q, s_blob[c], MM6_CHAR_BLOB); q += MM6_CHAR_BLOB;
    memcpy(q, s_blob10[c], MM6_CHAR_BLOB10); q += MM6_CHAR_BLOB10;
    memcpy(q, s_rec10[c], 3); q += 3;
    memcpy(q, s_hub10[c], 2); q += 2;
    memcpy(q, s_blob7[c], MM6_CHAR_BLOB7); q += MM6_CHAR_BLOB7;
    *q++ = s_hub7[c];
    memcpy(q, s_mm2[c], 2); q += 2;
    memcpy(q, s_710[c], 2);
}
void mm6_char_load4(const uint8_t *in)
{
    static const uint8_t none[MM6_CHAR_SAVE_4];
    const uint8_t *q = in ? in : none;
    const int c = other(2);
    memcpy(s_blob[c], q, MM6_CHAR_BLOB); q += MM6_CHAR_BLOB;
    memcpy(s_blob10[c], q, MM6_CHAR_BLOB10); q += MM6_CHAR_BLOB10;
    memcpy(s_rec10[c], q, 3); q += 3;
    memcpy(s_hub10[c], q, 2); q += 2;
    memcpy(s_blob7[c], q, MM6_CHAR_BLOB7); q += MM6_CHAR_BLOB7;
    s_hub7[c] = *q++;
    memcpy(s_mm2[c], q, 2); q += 2;
    memcpy(s_710[c], q, 2);
}

void mm6_char_save_e10(uint8_t out[MM6_CHAR_SAVE_E10]) { memcpy(out, s_rec10[other(0)], 3); memcpy(out + 3, s_rec10[other(1)], 3); }
void mm6_char_load_e10(const uint8_t *in) { memcpy(s_rec10[other(0)], in, 3); memcpy(s_rec10[other(1)], in + 3, 3); }
void mm6_char_save_hub10(uint8_t out[MM6_CHAR_SAVE_HUB10]) { for (int i = 0; i < 2; ++i) memcpy(out + 2 * i, s_hub10[other(i)], 2); }
void mm6_char_load_hub10(const uint8_t *in) { for (int i = 0; i < 2; ++i) memcpy(s_hub10[other(i)], in + 2 * i, 2); }

void mm6_char_save7(uint8_t out[MM6_CHAR_SAVE_7]) { for (int i = 0; i < 2; ++i) memcpy(out + MM6_CHAR_BLOB7 * i, s_blob7[other(i)], MM6_CHAR_BLOB7); }
void mm6_char_load7(const uint8_t *in) { for (int i = 0; i < 2; ++i) memcpy(s_blob7[other(i)], in + MM6_CHAR_BLOB7 * i, MM6_CHAR_BLOB7); }

void mm6_char_save_hub7(uint8_t out[MM6_CHAR_SAVE_HUB7]) { for (int i = 0; i < 2; ++i) out[i] = s_hub7[other(i)]; }
void mm6_char_load_hub7(const uint8_t *in) { for (int i = 0; i < 2; ++i) s_hub7[other(i)] = in[i]; }

void mm6_char_save_710(uint8_t out[MM6_CHAR_SAVE_710]) { for (int i = 0; i < 2; ++i) memcpy(out + 2 * i, s_710[other(i)], 2); }
void mm6_char_load_710(const uint8_t *in) { for (int i = 0; i < 2; ++i) for (int g = 0; g < 2; ++g) s_710[other(i)][g] = in ? in[2 * i + g] : 0; }

void mm6_char_save_mm2(uint8_t out[MM6_CHAR_SAVE_MM2]) { for (int i = 0; i < 2; ++i) memcpy(out + 2 * i, s_mm2[other(i)], 2); }
void mm6_char_load_mm2(const uint8_t *in)                /* NULL: from before there were two, what they beat is Normal's (their blobs are in) */
{
    for (int i = 0; i < 2; ++i) {
        uint8_t *to = s_mm2[other(i)];
        to[0] = in ? in[2 * i] : s_blob[other(i)][4]; to[1] = in ? in[2 * i + 1] : 0;
    }
}

/* (states from before MM10's castle: MM6_CHAR_SAVE; from before Bass: SS_OLD; from before the Endless records were each his own: SS_3;
 * from before MM10's were in the rematch room: SS_4; from before MM7's castle: SS_5; from before MM7's were in the rematch room: SS_6; from before MM2's two versions: SS_7; from before
 * MM7's and MM10's Robot Masters beaten were each his own: SS_8) */
enum { SS_OLD = MM6_CHAR_SAVE + MM6_CHAR_BLOB10, SS_3 = SS_OLD + MM6_CHAR_SAVE3, SS_4 = SS_3 + MM6_CHAR_SAVE_E10, SS_5 = SS_4 + MM6_CHAR_SAVE_HUB10, SS_6 = SS_5 + MM6_CHAR_SAVE_7, SS_7 = SS_6 + MM6_CHAR_SAVE_HUB7, SS_8 = SS_7 + MM6_CHAR_SAVE_MM2, SS_9 = SS_8 + MM6_CHAR_SAVE_710, SS_LEN = SS_9 + MM6_CHAR_SAVE_4 };
static int ss_get(uint8_t *out, int cap)
{
    if (cap < SS_LEN) return -1;
    mm6_char_save(out);
    mm6_char_save10(out + MM6_CHAR_SAVE);
    mm6_char_save3(out + SS_OLD);
    mm6_char_save_e10(out + SS_3);
    mm6_char_save_hub10(out + SS_4);
    mm6_char_save7(out + SS_5);
    mm6_char_save_hub7(out + SS_6);
    mm6_char_save_mm2(out + SS_7);
    mm6_char_save_710(out + SS_8);
    mm6_char_save4(out + SS_9);
    return SS_LEN;
}
static int ss_valid(const uint8_t *in, int len)
{
    return !len || (in && (((len == MM6_CHAR_SAVE || len == SS_OLD) && in[0] <= 1) || ((len == SS_3 || len == SS_4 || len == SS_5 || len == SS_6 || len == SS_7 || len == SS_8 || len == SS_9) && in[0] < MM6_CHAR_ZERO) || (len == SS_LEN && in[0] < MM6_CHARS)));
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    mm6_char_load(len ? in : NULL);
    if (len >= SS_OLD) mm6_char_load10(in + MM6_CHAR_SAVE);
    if (len >= SS_3) mm6_char_load3(in + SS_OLD);
    if (len >= SS_4) mm6_char_load_e10(in + SS_3);
    if (len >= SS_5) mm6_char_load_hub10(in + SS_4);
    if (len >= SS_6) mm6_char_load7(in + SS_5);
    if (len >= SS_7) mm6_char_load_hub7(in + SS_6);
    mm6_char_load_mm2(len >= SS_8 ? in + SS_7 : NULL);
    mm6_char_load_710(len >= SS_9 ? in + SS_8 : NULL);
    mm6_char_load4(len >= SS_LEN ? in + SS_9 : NULL);
    s_old_state = !len || len >= SS_9 ? 0 : len < SS_4 ? 2 : 1;
    return 1;
}
/* A jump out of a slide (Bass: his dash), as in MM3, MM4, MM5 and MM10 (issue 26): in MM6 the press only stops it, and the jump takes a
 * second one. 38:8343: it is over, and there is room to stand; MM6 goes on in the air if $05B1 is not 0 (80EA, which gives it a jump's
 * fraction), else on his feet. So: the press ($9A) without DOWN (MM6 slides on with it), on the ground, and a jump's speed (80D7). A dash's
 * speed stays with the jump (mm6_bass.c: air). MM6_SLIDE_STOPS=1: MM6's way, for recorded routes. */
static int slide_jump(uint16_t addr)
{
    static int stops = -1;
    (void)addr;
    if (stops < 0) stops = getenv("MM6_SLIDE_STOPS") != NULL;
    if (stops || cyc_mod_isolated() || !R(0x9A) || R(0x40) & 4 || R(0x5B1) >= 0x41 || R(0x5C8)) return 0;
    W(0x05C8, R(0x64B) == 9 ? 0xFB : 0xFA); W(0x05B1, 0xCC);
    mm6_stats_jump();
    return 0;
}
void mm6_char_register(void)
{
    nes_mod_register_function_entry_plugin("mm6.char.slide-jump", 0x8343, slide_jump);
    nes_mod_set_function_hook_enabled("mm6.char.slide-jump", 1);
    nes_mod_register_savestate_hook("mm6.char", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.char", ss_valid);
    s_who = qa_who();
}

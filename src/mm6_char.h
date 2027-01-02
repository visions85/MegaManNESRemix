#pragma once
/* [PM] Mega Man, Proto Man or [BASS] Bass (mm6_char.c): which one plays, and the others' clears.
 * Clears are kept per character; weapons, items, tanks and screws are shared. */
#include <stdint.h>

#define MM6_CHAR_BLOB 51          /* one character's clears (mm6_char.c: capture / apply) */
#define MM6_CHAR_BLOB10 3        /* [MM10] and its castle in MM10 (stages cleared, flags, rematches) */
#define MM6_CHAR_SAVE (1 + MM6_CHAR_BLOB)   /* save bytes: the character playing, the other's clears */

enum { MM6_CHAR_MEGA, MM6_CHAR_PROTO, MM6_CHAR_BASS, MM6_CHAR_ZERO, MM6_CHARS };
/* [ES] some character has completed the game (its castle; MM6: its ending) / has a record in MM9's or MM10's Endless */
int mm6_char_completed(int game);
int mm6_char_any_end(int game);
int mm6_char_who(void);                   /* MM6_CHAR_*: who plays */
int mm6_char_proto(void);                 /* 1: Proto Man plays */
int mm6_char_bass(void);                  /* 1: Bass plays */
int mm6_char_zero(void);                  /* [ZERO] 1: Zero plays */
int mm6_char_played(const uint8_t *save, const uint8_t *save10, const uint8_t *save3, const uint8_t *save_e10, const uint8_t *save7, const uint8_t *save_710, int old_records);   /* [PSEL] a save's bytes: bit n = character n has played in it */
void mm6_char_set(int who);               /* swaps the clears when it changes (between stages only) */
uint64_t mm6_char_other_beaten(void);     /* the other characters' crossover bosses beaten (mm6_bosses mask) */
uint8_t mm6_char_other_beaten9(void);     /* ...and MM9's, all versions */
int mm6_char_other_special10(void);              /* [MM10] its special stages the others beat, bits 0-2 */
void mm6_char_mm6_weapons(void);          /* stage entry (3B:BA3F): MM6's own weapons the other characters won */
void mm6_char_save(uint8_t out[MM6_CHAR_SAVE]);
void mm6_char_save10(uint8_t out[MM6_CHAR_BLOB10]);   /* the other character's */
void mm6_char_load10(const uint8_t *in);  /* after mm6_char_load; NULL: nothing */
#define MM6_CHAR_SAVE3 (MM6_CHAR_BLOB + MM6_CHAR_BLOB10)   /* [BASS] save version 25: the second other character's clears */
void mm6_char_save3(uint8_t out[MM6_CHAR_SAVE3]);
void mm6_char_load3(const uint8_t *in);   /* after mm6_char_load; NULL: nothing */
#define MM6_CHAR_SAVE_E10 6   /* [E10] save version 27: the other two's records in MM10's Endless Attack */
void mm6_char_save_e10(uint8_t out[MM6_CHAR_SAVE_E10]);
void mm6_char_load_e10(const uint8_t *in);   /* after mm6_char_load */
#define MM6_CHAR_BLOB7 3         /* [MM7] its castle in MM7 (stages cleared, flags, rematches) */
#define MM6_CHAR_SAVE_7 (2 * MM6_CHAR_BLOB7)   /* [MM7] save version 33: the other two's */
void mm6_char_save7(uint8_t out[MM6_CHAR_SAVE_7]);
void mm6_char_load7(const uint8_t *in);
#define MM6_CHAR_SAVE_HUB7 2  /* [MM7] save version 34: the other two's rematches won against MM7's (mm6_hub_won7) */
#define MM6_CHAR_SAVE_MM2 4   /* [M2] save version 36: the other two's stages of MM2 completed in Normal and Difficult (mm6_bosses_clears2) */
void mm6_char_save_mm2(uint8_t out[MM6_CHAR_SAVE_MM2]);
void mm6_char_load_mm2(const uint8_t *in);   /* after the others' blobs; NULL: from before the two versions */
#define MM6_CHAR_SAVE_710 4   /* [MM7] [MM10] save version 37: the other two's Robot Masters beaten (mm6_bosses_clears7, _clears10) */
void mm6_char_save_710(uint8_t out[MM6_CHAR_SAVE_710]);
void mm6_char_load_710(const uint8_t *in);   /* NULL: nothing */
/* [ZERO] save version 38: everything of the third other character, in the order of the blocks above */
#define MM6_CHAR_SAVE_4 (MM6_CHAR_BLOB + MM6_CHAR_BLOB10 + 3 + 2 + MM6_CHAR_BLOB7 + 1 + 2 + 2)
void mm6_char_save4(uint8_t out[MM6_CHAR_SAVE_4]);
void mm6_char_load4(const uint8_t *in);   /* after the others'; NULL: nothing */
void mm6_char_old_clears(void);           /* after loading a save up to version 36, its stats too: whose MM7's and MM10's beaten Robot Masters are */
void mm6_char_save_hub7(uint8_t out[MM6_CHAR_SAVE_HUB7]);
void mm6_char_load_hub7(const uint8_t *in);
#define MM6_CHAR_SAVE_HUB10 4 /* [MM10] save version 30: the other two's rematches won against MM10's (mm6_hub_save10) */
void mm6_char_save_hub10(uint8_t out[MM6_CHAR_SAVE_HUB10]);
void mm6_char_load_hub10(const uint8_t *in);   /* after mm6_char_load */
void mm6_char_old_records(void);          /* after loading a save up to version 26: MM9's Endless record is Mega Man's */
void mm6_char_frame(void);
void mm6_char_load(const uint8_t *in);    /* NULL: Mega Man, Proto Man with nothing cleared (older saves, new game) */
void mm6_char_register(void);

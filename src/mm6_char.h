#pragma once
/* [PM] Mega Man or Proto Man (mm6_char.c): which one plays, and the other one's clears.
 * Clears are kept per character; weapons, items, tanks and screws are shared. */
#include <stdint.h>

#define MM6_CHAR_BLOB 51          /* one character's clears (mm6_char.c: capture / apply) */
#define MM6_CHAR_BLOB10 3        /* [MM10] and its castle in MM10 (stages cleared, flags, rematches) */
#define MM6_CHAR_SAVE (1 + MM6_CHAR_BLOB)   /* save bytes: the character playing, the other's clears */

int mm6_char_proto(void);                 /* 1: Proto Man plays */
void mm6_char_set_proto(int proto);       /* swaps the clears when it changes (between stages only) */
uint64_t mm6_char_other_beaten(void);     /* the other character's crossover bosses beaten (mm6_bosses mask) */
uint8_t mm6_char_other_beaten9(void);     /* ...and MM9's, all versions */
void mm6_char_mm6_weapons(void);          /* stage entry (3B:BA3F): MM6's own weapons the other character won */
void mm6_char_save(uint8_t out[MM6_CHAR_SAVE]);
void mm6_char_save10(uint8_t out[MM6_CHAR_BLOB10]);   /* the other character's */
void mm6_char_load10(const uint8_t *in);  /* after mm6_char_load; NULL: nothing */
void mm6_char_load(const uint8_t *in);    /* NULL: Mega Man, Proto Man with nothing cleared (older saves, new game) */
void mm6_char_register(void);

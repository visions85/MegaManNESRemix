/* Mega Man 2 Robot Master fights in the converted MM2 stages (mm6_bosses.c). */
#ifndef MM6_BOSSES_H
#define MM6_BOSSES_H
#include <stdint.h>
/* bit k set: crossover boss k beaten (64 bits, 0-37 used): MM2 0-7 (heat air
 * wood bubble quick flash metal crash), MM3 8-15 (needle .. shadow), MM4 16-23
 * (bright toad drill pharaoh ring dust dive skull), MM5 24-31 (gravity wave
 * stone gyro star charge napalm crystal), MM1 32-37 (cut ice bomb fire elec guts) */
uint64_t mm6_bosses_beaten(void);
void mm6_bosses_set_beaten(uint64_t mask);   /* a loaded save (mm6_save.c) */
/* [MM9] its own mask: bit s = the boss of MM9 stage s (0 magma .. 7 concrete, stage MM6X_MM9_FIRST + s) */
uint8_t mm6_bosses_beaten9(void);                /* in any version (normal, Hero, Superhero) */
uint8_t mm6_bosses_clears9(int mode);            /* in this one */
/* [M2] MM2's stages completed in Normal (0) and in Difficult (1): bit k. mm6_bosses_beaten has both */
uint8_t mm6_bosses_clears2(int mode);
void mm6_bosses_set_clears2(int mode, uint8_t mask);
/* [MM7] [MM10] their Robot Masters beaten by the character playing, by stage slot (bit 0 Burst Man / Triple Blade). Their weapons are everyone's: mm6_weapons_mm7, _mm10 */
uint8_t mm6_bosses_clears7(void);
uint8_t mm6_bosses_clears10(void);
void mm6_bosses_set_clears7(int mask);
void mm6_bosses_set_clears10(int mask);
int mm6_bosses_special9(void);                   /* Fake Man (the special stage) */
int mm6_bosses_special10(void);                  /* [MM10] its special stages' bosses beaten, bits 0-2 */
int mm6_bosses_specials(void);                   /* both as the save keeps them: bit 0 Fake Man, bits 1-3 MM10's */
void mm6_bosses_set_specials(int bits);
void mm6_bosses_set_clears9(int mode, uint8_t mask);
/* The weapon crossover boss k gives (mm6_weapons.c numbering), 0 = none (yet). */
int mm6_bosses_weapon(int k);
void mm6_bosses_register(void);
void mm6_bosses_enable(int on);
#endif

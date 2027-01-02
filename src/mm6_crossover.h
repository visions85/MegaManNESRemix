/* MM2 x MM6 crossover: cartridge expansion and the Mega Man 2 data source. */
#ifndef MM6_CROSSOVER_H
#define MM6_CROSSOVER_H
#include <stddef.h>
#include <stdint.h>

/* The expanded cartridge: MM6's 512 KB stock PRG plus 4.5 MB appended = 5 MB
 * (640 8 KB banks). Physical bank layout of the appended region: */
#define MM6X_STOCK_BANKS 64u
#define MM6X_TOTAL_BANKS 850u   /* [S4] was 640: banks 640-676 the MM4 castle (below), 677-679 the rematch room's (MM6X_HUB_HID); [S1] 680-698 the MM1 castle, 699 free;
                                   [HUB] 700-703 the boss rematch room; [S5] 704-740 the MM5 castle, 741-743 free; [MM9] 744-806, its castle 807-849 */
#define MM6X_MM2_FIRST   64u   /* MM2 (USA) PRG, 32 banks: MM2 16 KB bank n = 64+2n, 65+2n */
#define MM6X_MM2_BANKS   32u
#define MM6X_MM3_FIRST   160u  /* MM3 (USA) PRG (32 banks) then CHR-ROM (16 banks): 160-207 */
#define MM6X_MM3_TSA_FIRST 208u /* MM3 stage j: TSA 208+2j, map 209+2j */
#define MM6X_MM3_CHR_FIRST 224u /* MM3 stage BG CHR, 4 KB per stage: 224-227 */
#define MM6X_MM3_LISTS   228u  /* MM3 object lists, 1 KB per stage */
/* Mega Man 4 (USA, Rev 1 or Rev 0; CHR-RAM, PRG only). Aliases: $B0-$BF
 * stage TSA/map (stage j: $B0+2j TSA, $B1+2j map); $78-$7B music (worker P,
 * mm6_music.c: MM4 PRG bank n = physical MM6X_MM4_FIRST + n); reserved for
 * later steps: $C0-$CF enemies, $D0-$DF intro. */
#define MM6X_MM4_FIRST   262u  /* MM4 PRG, 64 banks: MM4 8 KB bank n = 262+n (262-325) */
#define MM6X_MM4_BANKS   64u
#define MM6X_MM4_TSA_FIRST 326u /* MM4 stage j: TSA 326+2j, map 327+2j (326-341) */
#define MM6X_MM4_CHR_FIRST 342u /* MM4 stage j BG CHR at the start, 4 KB each: 342-345 (other rooms: mm6_crossover4.c) */
#define MM6X_MM4_CHR_BANKS 4u
#define MM6X_MM4_LISTS   346u  /* MM4 per stage 1 KB: object list, scroll config pointers + configs */
#define MM6X_MM4_ENEMIES 347u  /* reserved: MM4 enemies, 16 banks (347-362) */
#define MM6X_MM4_INTRO   363u  /* MM4 boss intro (mm6_intro.c): boss j bank pair 363+2j/364+2j, aliases $D0+2j/$D1+2j */
#define MM6X_WEAPONS4    379u  /* MM4 weapons (mm6_weapons.c): sprite bank pair 379/380, aliases $E0/$E1 */
/* Mega Man 5 (USA; PRG + CHR-ROM, mm6_crossover5.c), worker S's side:
 *   381-412 MM5 PRG (32 banks), 413-444 MM5 CHR-ROM (32 x 8 KB = 1 KB bank b
 *   at physical 413 + b / 8), 445-460 stage TSA/map (stage j: TSA 445+2j,
 *   map 446+2j), 461-464 stage BG CHR at the start (4 KB each), 465 lists (1 KB
 *   per stage: object list, scroll config pointers + configs, as MM4's),
 *   466-481 reserved: MM5 enemies, 482-497 reserved: MM5 intro; 498/499 weapons.
 * Aliases: the stage TSA/map aliases $B0-$BF are MM4's or MM5's by the stage
 * chosen: mm6_crossover_choose(k) points all 16 at MM4 stage j's banks for k
 * 16-23 and at MM5 stage j's for k 24-31 ($B0+2j TSA, $B1+2j map), only when
 * the game changes; savestates re-choose (mm6.crossover record) and so remap.
 * The later MM5 enemy / intro steps can do the same with $C0-$CF / $D0-$DF
 * (MM4's enemies / intro) from their own stage-entry code. */
#define MM6X_MM5_CHR_FIRST 413u
#define MM6X_MM5_TSA_FIRST 445u
#define MM6X_MM5_STCHR_FIRST 461u
#define MM6X_MM5_LISTS   465u
#define MM6X_MM5_ENEMIES 466u  /* reserved, 16 banks */
#define MM6X_MM5_INTRO   482u  /* reserved, 16 banks */
#define MM6X_WEAPONS5    498u  /* MM5 weapons (mm6_weapons.c): sprite bank pair 498/499, aliases $E2/$E3 */
/* Mega Man 1 (USA; UNROM, CHR-RAM, PRG only; MM1_FRAMEWORK.md section 2; the
 * PRG, stage TSA/map, BG CHR and lists are written, the rest is reserved):
 *   500-515 MM1 PRG (MM1 16 KB bank n = 500+2n, 501+2n), 516-527 stage TSA/map
 *   (stage j: TSA 516+2j, map 517+2j), 528-530 stage BG CHR at the start (4 KB
 *   each), 531 lists (1 KB per stage, as MM4's), 532-543 enemies (stage j: pair
 *   532+2j), 544-555 intro (boss j: pair 544+2j), 556/557 weapons.
 * Aliases: MM1 stage j joins the three game-switched ranges ($B0+2j TSA/map,
 * $C0+2j enemies, $D0+2j intro, j = 0-5); fixed $E4/$E5 weapons, $E6/$E7 music. */
#define MM6X_MM1_FIRST   500u
#define MM6X_MM1_BANKS   16u
#define MM6X_MM1_TSA_FIRST 516u
#define MM6X_MM1_STCHR_FIRST 528u
#define MM6X_MM1_LISTS   531u
#define MM6X_MM1_ENEMIES 532u
#define MM6X_MM1_INTRO   544u
#define MM6X_WEAPONS1    556u  /* MM1 weapons: sprite bank pair 556/557, aliases $E4/$E5 */
#define MM6X_MM1_STAGES  6     /* crossover stages 32-37: cut ice bomb fire elec guts */
/* Mega Man 2's Wily Castle (crossover stages 38-43 = Wily 1-6 = MM2 stages $08-$0D; their
 * data shares MM2 bank (stage & 7) with Heat..Flash and is read from the MM2 PRG at 64-95):
 *   558-569 stage TSA/map (Wily w: TSA 558+2w, map 559+2w), 570-581 enemy sprite banks (pair
 *   570+2w), 582-584 stage BG CHR (4 KB each), 585 lists (1 KB per stage, as MM4's: object
 *   list, scroll config pointers + configs); 586-639 free.
 * Aliases: none of their own. The Wily stages are a fourth set of the game-switched ranges
 * ($B0+2w TSA/map, $C0+2w enemies; no intro yet), re-pointed by mm6_crossover_choose. */
#define MM6X_WILY2_FIRST 38    /* crossover stage of Wily 1 */
#define MM6X_WILY2_STAGES 6
#define MM6X_WILY2_TSA   558u
#define MM6X_WILY2_ENEMIES 570u
#define MM6X_WILY2_CHR   582u
#define MM6X_WILY2_LISTS 585u
/* [S3] Mega Man 3's endgame (crossover stages 44-54; tools/crossover/mm3/WILY3_DESIGN.md): 44-47 Doc Needle /
 * Gemini / Spark / Shadow (MM3 stages $08-$0B), 48 Break Man (MM3 stage $03, Hard Man's bank, from room 13 =
 * screen 24 only), 49-54 Wily 1-6 (MM3 stages $0C-$11; Wily 3 / 5 read their tables from their own bank and
 * their geometry from bank $0D). Read from the MM3 PRG at 160-191 like the Robot Master stages:
 *   586-607 stage TSA/map (stage k: TSA 586+2(k-44), map +1), 608-629 enemy sprite banks (pair 608+2(k-44)),
 *   630-631 lists (1 KB per stage, as MM4's), 632-637 stage BG CHR (4 KB each); 638-639 free.
 * Aliases: two game-switched sets ($B0+2j TSA/map, $C0+2j enemies): set 7 = the Docs and Break Man (j 0-4),
 * set 8 = Wily 1-6 (j 0-5). */
#define MM6X_DOC3_FIRST  44
/* Gemini Man's stage (10) and Doc Gemini's: pages 0 .. MM6X_GEMINI_SKY - 1 are under MM3's scrolling stars (game mode 2) */
#define MM6X_GEMINI_SKY  9
#define MM6X_GEMINI_LINE 0xA0
static inline int mm6x_gemini_stars(int k) { return k == 10 || k == MM6X_DOC3_FIRST + 1; }
/* mm6_crossover.c: screen 0 as a nametable, with the ringed planet's columns that the picture shows when its left edge is px `sky` of the
 * sky (a quarter of the camera's x); 0 without the ROM */
int mm6x_mm3_sky_nt(int k, int sky, uint8_t nt[0x400]);
int mm6x_gemini_planet(int sky);                 /* those columns, a bit each: 0 = none of them, it is out of the picture */
/* what is at px x of the sky (the planet once, the stars every 256 px), line y < MM6X_GEMINI_LINE; 0: nothing known */
int mm6x_gemini_sky(int k, int x, int y, uint8_t *tile, uint8_t *pal);
const uint8_t *mm6x_gemini_tile(int tile);       /* Gemini Man's tile $80-$FF as it is before the barrier's are loaded (16 bytes) */
static inline int mm6x_gemini_near(int cam, int x8) { const int sky = cam >> 2; return sky + (int8_t)(x8 - sky); }   /* the sky's px of scroll x8 at camera cam */
#define MM6X_DOC3_STAGES 4
#define MM6X_BREAK3      48
#define MM6X_WILY3_FIRST 49
#define MM6X_WILY3_STAGES 6
#define MM6X_MM3X_FIRST  44    /* first MM3 endgame stage */
#define MM6X_MM3X_STAGES 11
#define MM6X_MM3X_TSA    586u
#define MM6X_MM3X_ENEMIES 608u
#define MM6X_MM3X_LISTS  630u
#define MM6X_MM3X_CHR    632u
/* [S4] Mega Man 4's endgame (crossover stages 55-62; tools/crossover/mm4/WILY4_DESIGN.md): 55-58 Cossack 1-4
 * (MM4 stages $08-$0B, banks $28-$2B), 59-62 Wily 1-4 ($0C-$0F, banks $2C-$2F), read from the MM4 PRG at
 * 262-325 like the Robot Master stages (mm6_crossover4.c: MM4 stage s = mm6x_mm4_stage(k), 0-15):
 *   640-655 stage TSA/map (stage k: TSA 640+2(k-55), map +1), 656-671 enemy sprite banks (pair 656+2(k-55)),
 *   672 lists (1 KB per stage, as MM4's), 673-676 stage BG CHR at the start (4 KB each).
 * Aliases: game-switched set 9 ($B0+2j TSA/map, $C0+2j enemies, j 0-7). */
#define MM6X_MM4X_FIRST  55
#define MM6X_COSSACK4_FIRST 55
#define MM6X_WILY4_FIRST 59
#define MM6X_MM4X_STAGES 8
#define MM6X_MM4X_TSA    640u
#define MM6X_MM4X_ENEMIES 656u
#define MM6X_MM4X_LISTS  672u
#define MM6X_MM4X_CHR    673u
/* [S1] Mega Man 1's Wily Castle (crossover stages 63-66 = Wily 1-4 = MM1 stages 6-9; tools/crossover/mm1/
 * WILY1_DESIGN.md): MM1 stage s >= 6 keeps its data in the second-stage slots of MM1 bank s - 6 (rooms from
 * 05:$93A0[s], screens from 7:$C2EB[s]; mm6_crossover1.c), read from the MM1 PRG at 500-515:
 *   680-687 stage TSA/map (stage k: TSA 680+2(k-63), map +1), 688-695 enemy sprite banks (pair 688+2(k-63)),
 *   696 lists (1 KB per stage, as MM4's), 697-698 stage BG CHR (4 KB each); 699 free.
 * Aliases: game-switched set 10 ($B0+2j TSA/map, $C0+2j enemies, j 0-3). */
#define MM6X_WILY1_FIRST 63
#define MM6X_WILY1_STAGES 4
#define MM6X_WILY1_TSA   680u
#define MM6X_WILY1_ENEMIES 688u
#define MM6X_WILY1_LISTS 696u
#define MM6X_WILY1_CHR   697u
/* [HUB] The boss rematch room (mm6_hub.c): a tower of one-page floors built from MM6's own Wily 3 art, with a
 * teleporter capsule per Robot Master of all six games. TSA / map, scroll configs + object list, BG CHR. */
#define MM6X_HUB         67
#define MM6X_HUB_TSA     700u
#define MM6X_HUB_LISTS   702u
#define MM6X_HUB_CHR     703u
#define MM6X_HUB_HID     677u   /* 677-679: its metatile planes ($500) with the cubicles of guests not beaten drawn empty, one per mask (0-15) */
/* [S5] Mega Man 5's endgame (crossover stages 68-75; tools/crossover/mm5/WILY5_DESIGN.md): 68-71 Dark Man 1-4 (MM5
 * stages $08-$0B), 72-75 Wily 1-4 ($0C-$0F), read from the MM5 PRG / CHR-ROM at 381-444 like the Robot Master stages
 * (mm6_crossover5.c, indexed by the MM5 stage s = mm6x_mm5_stage(k), 0-15). Each stage reads its rooms, layouts and
 * spawns from its own bank and its blocks / metatiles / tiles from bank F:$D4C2[s] (DM4: 8, W4: $0E; W3's arena
 * screens 8-15: banks 0-7 by F:$D793[screen]):
 *   704-719 stage TSA/map (stage k: TSA 704+2(k-68), map +1), 720 lists (1 KB per stage, as MM4's),
 *   721-724 stage BG CHR at the start (4 KB each), 725-740 reserved: enemy sprite banks (pair 725+2(k-68)).
 * Aliases: game-switched set 12 ($B0+2j TSA/map, $C0+2j enemies, j 0-7). The rematch room keeps k 67. */
#define MM6X_MM5X_FIRST  68
#define MM6X_DARK5_FIRST 68
#define MM6X_WILY5X_FIRST 72   /* (MM6X_WILY5 is MM2's Wily 5) */
#define MM6X_MM5X_STAGES 8
#define MM6X_MM5X_TSA    704u
#define MM6X_MM5X_LISTS  720u
#define MM6X_MM5X_CHR    721u
#define MM6X_MM5X_ENEMIES 725u
/* [MM9] Mega Man 9's Robot Master stages (crossover stages 76-83 = MM9 st01-st08: magma hornet galaxy tornado jewel
 * splash plug concrete), converted from the player's own unpacked files at start (--mm9-dir, mm6_crossover9.c; those
 * that have a route there). Optional: the game starts without them. No MM9 data goes into the
 * cartridge but the converted terrain:
 *   744-775 stage TSA/map (stage k: TSA 744+4(k-76), map +1; its second part, M4Layout.split: +2, +3),
 *   776 lists (1 KB per stage, as MM4's), 777-780 stage BG CHR (4 KB each),
 *   781-796 the objects' sprite banks (2 per stage),
 *   797-806 TSA/map pairs of third and fourth parts (mm9_part_bank, mm6_crossover.c: magma, galaxy, tornado 2, plug).
 * Aliases: game-switched set 13 ($B0+2j TSA/map, $C0+2j sprite banks, j 0-7). */
/* Hero / Superhero Mode (MM9's DLC: other placements) have a copy of all of MM9's banks (744-849) each, after them: 850-955, 956-1061.
 * mm6x9_bank0 is the chosen mode's offset. */
#define MM6X_MM9_BANKS   106u
#define MM6X_MM9_MODES   3
extern unsigned mm6x9_bank0;
int mm6_crossover_mm9_modes(void);               /* bit m: mode m can be chosen (0 normal, 1 Hero, 2 Superhero) */
int mm6_crossover_mm9_mode(void);
/* [M2] Mega Man 2's Robot Master stages in Normal (0) or Difficult (1), asked on its select page (issue 131): the version chosen last. Difficult: its
 * enemies take twice the hits (mm6_enemies.c hits2), its bosses are the same in both (they have Difficult's damage tables since ever) */
int mm6_crossover_mm2_mode(void);
void mm6_crossover_set_mm2_mode(int mode);
int mm6_crossover_mm2_fixed(void);               /* QA: MM6_MM2_MODE=0 / 1 is the version, and nobody asks (routes and reports from before) */
int mm6_crossover_mm2_difficult(void);           /* this stage is one of them, in Difficult; never in an Endless, the Megalopolis or a rematch */
int mm6_crossover_mm2_boss(int dmg);      /* what a hit of table damage dmg takes from one of its bosses: twice that on Normal */
int mm6_crossover_set_mm9_mode(int mode);        /* 0 = not there; between stages only */
#define MM6X_MM9_FIRST   76
#define MM6X_MM9_STAGES  55    /* the Robot Masters', then Wily 1-4 (84-87 = st09-st0c), the special stage (88 = st0e), Endless Attack (89-130, st0d) */
#define MM6X_MM9_RMS     8
#define MM6X_MM9_TSA     (744u + mm6x9_bank0)
#define MM6X_MM9_LISTS   (776u + mm6x9_bank0)
#define MM6X_MM9_CHR     (777u + mm6x9_bank0)
#define MM6X_MM9_ENEMIES (781u + mm6x9_bank0)
#define MM6X_MM9_PARTS   (797u + mm6x9_bank0)
/* MM9's Wily Castle 1-4 (84-87): 807-838 TSA/map pairs (four parts a stage: 807+8(k-84), +2 a part), 839 lists (1 KB per
 * stage), 840-841 stage BG CHR (4 KB each), 842-849 the objects' sprite banks (2 per stage). Game-switched set 14. */
#define MM6X_WILY9_FIRST 84
#define MM6X_WILY9_STAGES 4
#define MM6X_WILY9_TSA   (807u + mm6x9_bank0)
#define MM6X_WILY9_LISTS (839u + mm6x9_bank0)
#define MM6X_WILY9_CHR   (840u + mm6x9_bank0)
#define MM6X_WILY9_ENEMIES (842u + mm6x9_bank0)
/* MM9's special stage (88 = the DLC's st0e, Fake Man; optional). It is the same in every mode, so its banks are fixed, after the modes':
 * 1062-1069 TSA/map pairs of its four parts, 1070 list, 1071 stage BG CHR, 1072-1075 the objects' sprite banks (two pairs: its 20 kinds are too many for one). Game-switched set 15. */
#define MM6X_SPEC9       88
#define MM6X_SPEC9_TSA   1062u
#define MM6X_SPEC9_LISTS 1070u
#define MM6X_SPEC9_CHR   1071u
#define MM6X_SPEC9_ENEMIES 1072u
#define MM6X_SPEC9_END   1076u
/* [E9] MM9's Endless Attack (the DLC's st0d, optional): its 34 segments and 8 boss arenas are crossover stages of their own, 89-130
 * (MM9 stages 13-54 for mm6_crossover9.c), one after another by teleporter (mm6_end9.c). The same in every mode: fixed banks after the
 * special stage's: 1076-1243 TSA/map pairs (two parts a stage: 1076+4e, +2 the second), 1244-1249 lists (1 KB each), 1250-1270 stage BG
 * CHR (4 KB each), 1271-1354 the objects' sprite banks (2 per stage). Each is its own alias set (MM6X_SET_END9 + e: $B0/$B1, $C0/$C1),
 * so that the next one's are set again at each teleport. */
#define MM6X_END9_FIRST  89
#define MM6X_END9_SEGS   34
#define MM6X_END9_STAGES 42
#define MM6X_END9_TSA    1076u
#define MM6X_END9_LISTS  1244u
#define MM6X_END9_CHR    1250u
#define MM6X_END9_ENEMIES 1271u
#define MM6X_END9_END    1355u
/* [MM10] Mega Man 10's stages (game 10), 131-138: the Robot Masters' (st01-st08: blade pump chill commando sheep strike nitro solar).
 * MM10 runs on MM9's engine and its stage files have MM9's format, so mm6_crossover9.c converts them as its stages 55 up
 * (MM6X_X9_MM10 + i; mm6x_x9_stage). Banks after Endless Attack's (whether it is there or not): 1355-1418 TSA/map pairs (four
 * parts a stage: 1355 + 8i, +2 a part), then lists (1 KB per stage), stage BG CHR (4 KB each), the objects' sprite banks (2 per
 * stage), the fifth parts. Game-switched set MM6X_SET_MM10. Wily's castle, 139-143 (st09-st0d), are its stages 8-12 (set MM6X_SET_WILY10). */
#define MM6X_MM10_FIRST  131
#define MM6X_MM10_STAGES 58    /* the Robot Masters', then Wily 1-5, then the DLC's three special stages, then its Endless Attack's 42 */
#define MM6X_MM10_RMS    8
#define MM6X_WILY10_FIRST 139
#define MM6X_WILY10_STAGES 5
#define MM6X_MM10_TSA    1355u
#define MM6X_MM10_LISTS  1459u
#define MM6X_MM10_CHR    1461u
#define MM6X_MM10_ENEMIES 1468u
#define MM6X_WILY10_ENEMIES 1484u   /* Wily's castle: 4 banks a stage (two pairs) */
#define MM6X_MM10_PART5  1504u   /* the fifth part of a stage's TSA / map: 2 banks a stage */
/* The DLC's special stages (st0e, st0f, st10), 144-146, are its stages 13-15 (set MM6X_SET_SPEC10). Their banks come after all the
 * others, so that no bank of an older save state moves: the functions below take MM10's stage index. */
#define MM6X_SPEC10_FIRST 144
#define MM6X_SPEC10_STAGES 3
#define MM6X_SPEC10_TSA  1530u   /* 8 a stage */
#define MM6X_SPEC10_LISTS 1554u
#define MM6X_SPEC10_CHR  1555u
#define MM6X_SPEC10_ENEMIES 1557u   /* 4 a stage (two pairs) */
#define MM6X_SPEC10_PART5 1569u
#define MM6X_MM10_END    1575u
/* [E10] MM10's Endless Attack (the DLC's st11, optional): as MM9's, 34 segments and 8 boss arenas, 147-188, its stages 16-57, one after another
 * by teleporter (mm6_end10.c). Banks: two TSA/map parts a stage, lists, CHR, 2 sprite banks a stage. A set of one each (MM6X_SET_END10 + e). */
#define MM6X_END10_FIRST 147
#define MM6X_END10_SEGS  34
#define MM6X_END10_STAGES 42
#define MM6X_END10_TSA   1575u
#define MM6X_END10_LISTS 1743u
#define MM6X_END10_CHR   1749u
#define MM6X_END10_ENEMIES 1770u
#define MM6X_END10_END   1854u
static inline unsigned mm6x_mm10_tsa(int i) { return i >= 16 ? MM6X_END10_TSA + 4u * (unsigned)(i - 16) : i < 13 ? MM6X_MM10_TSA + 8u * (unsigned)i : MM6X_SPEC10_TSA + 8u * (unsigned)(i - 13); }
static inline unsigned mm6x_mm10_part5(int i) { return i < 13 ? MM6X_MM10_PART5 + 2u * (unsigned)i : MM6X_SPEC10_PART5 + 2u * (unsigned)(i - 13); }
static inline unsigned mm6x_mm10_list(int i) { return i >= 16 ? MM6X_END10_LISTS * 0x2000u + 0x400u * (unsigned)(i - 16) : i < 13 ? MM6X_MM10_LISTS * 0x2000u + 0x400u * (unsigned)i : MM6X_SPEC10_LISTS * 0x2000u + 0x400u * (unsigned)(i - 13); }   /* offsets, not banks */
static inline unsigned mm6x_mm10_chr(int i) { return i >= 16 ? MM6X_END10_CHR * 0x2000u + 0x1000u * (unsigned)(i - 16) : i < 13 ? MM6X_MM10_CHR * 0x2000u + 0x1000u * (unsigned)i : MM6X_SPEC10_CHR * 0x2000u + 0x1000u * (unsigned)(i - 13); }
#define MM6X_X9_MM10     55     /* mm6_crossover9.c's index of MM10's first stage (after MM9's 55) */
/* [MM7] Mega Man 7's stages (game 7), 189-200: the Robot Masters' (burst first), then room for Wily 1-4. Their source is
 * Rockman 7 FC (mm6_rm7fc.h), converted by mm6_crossover9.c as its stages 113 up (mm6_stage7.h). Banks after all the others, so that no bank of
 * an older save state moves; a stage has a run of its own: twenty of TSA / map (ten parts), one for the list (1 KB) and the BG CHR (4 KB) and eight of
 * sprites (four pairs). A set of one each (MM6X_SET_MM7 + i). */
#define MM6X_MM7_FIRST   189
#define MM6X_MM7_STAGES  12
#define MM6X_WILY7_FIRST (MM6X_MM7_FIRST + 8)   /* [MM7] its castle, Rockman 7 FC's wily1-wily4: 197-200 (mm6_wily7.h) */
#define MM6X_WILY7_STAGES 4
#define MM6X_MM7_RMS     8
#define MM6X_X9_MM7      (MM6X_X9_MM10 + MM6X_MM10_STAGES)
#define MM6X_MM7_BANKS   29u
#define MM6X_MM7_BANK(i) (MM6X_END10_END + MM6X_MM7_BANKS * (unsigned)(i))
#define MM6X_MM7_TSA(i)  MM6X_MM7_BANK(i)
#define MM6X_MM7_LIST(i) ((MM6X_MM7_BANK(i) + 20u) * 0x2000u)          /* (offsets) */
#define MM6X_MM7_CHR(i)  (MM6X_MM7_LIST(i) + 0x1000u)
#define MM6X_MM7_ENEMIES(i) (MM6X_MM7_BANK(i) + 21u)
#define MM6X_WEAPONS7    MM6X_MM7_BANK(MM6X_MM7_STAGES)   /* its weapons (mm6_weapons.c): sprite bank pair, aliases $E8/$E9 */
#define MM6X_MM7_END     (MM6X_WEAPONS7 + 2u)
#define MM6X_PARTS45     MM6X_MM7_END                     /* the second TSA / map pairs of Pharaoh Man's (19) and Stone Man's (26) stages, 33 and 34 pages, and of Gyro Man's (27), Drill Man's (18) and Dust Man's (21), whose falling, hidden and breakable blocks need more ids */
#define MM6X_ALL_END     (MM6X_PARTS45 + 10u)
#define MM6X_STAGES      201    /* crossover stages: 0-7 MM2, 8-15 MM3, 16-23 MM4, 24-31 MM5, 32-37 MM1, 38-43 MM2 Wily 1-6,
                                  44-54 MM3 Doc 1-4, Break Man, Wily 1-6, 55-62 MM4 Cossack 1-4, Wily 1-4, 63-66 MM1 Wily 1-4,
                                  67 the boss rematch room, [S5] 68-75 MM5 Dark Man 1-4, Wily 1-4, [MM9] 76-83 MM9, 84-87 MM9 Wily 1-4, 88 its special stage,
                                  [E9] 89-130 its Endless Attack, [MM10] 131-138 MM10, 139-143 its Wily 1-5, 144-146 its special stages, [E10] 147-188 its Endless Attack, [MM7] 189-200 MM7 */
/* Mega Man 5 (USA) (worker P's side of the MM5 API, agreed with worker S):
 * - PRG: MM5 8 KB bank n = physical MM6X_MM5_FIRST + n (381-412);
 * - aliases $7C ($18 code), $7D ($19 data), $7E ($1A extra): MM5's sound
 *   driver (mm6_music.c), set once at enable like the MM2-MM4 drivers' ($7F free);
 * - stages 24-31 = MM5 stage k - 24 (gravity wave stone gyro star charge
 *   napalm crystal), chosen with mm6_crossover_choose(k), ready when
 *   mm6_crossover_stage_ready(k); boss k beaten = mm6_bosses bit k;
 * - mm6_select.c: --mm-rom-dir calls mm6_crossover_set_mm5_rom for an MM5 (USA) file. */
#ifndef MM6X_MM5_FIRST
#define MM6X_MM5_FIRST   381u
#endif
/* Crossover stage k is one of MM2's Wily Castle stages (38-43). */
static inline int mm6x_is_wily2(int k) { return k >= MM6X_WILY2_FIRST && k < MM6X_WILY2_FIRST + MM6X_WILY2_STAGES; }
/* [S3] MM3's endgame stages: Doc Robot stages (44-47), Break Man (48), Wily 1-6 (49-54), any of them */
static inline int mm6x_is_doc3(int k) { return k >= MM6X_DOC3_FIRST && k < MM6X_DOC3_FIRST + MM6X_DOC3_STAGES; }
static inline int mm6x_is_break3(int k) { return k == MM6X_BREAK3; }
static inline int mm6x_is_wily3(int k) { return k >= MM6X_WILY3_FIRST && k < MM6X_WILY3_FIRST + MM6X_WILY3_STAGES; }
static inline int mm6x_is_mm3x(int k) { return k >= MM6X_MM3X_FIRST && k < MM6X_MM3X_FIRST + MM6X_MM3X_STAGES; }
/* MM3's own stage number (its stage_id) of crossover stage k: 0-7 the Robot Masters, 8-11 the Docs, 3 Break Man
 * (Hard Man's bank), 12-17 Wily 1-6; -1 for the other games. The stage's table bank is this number. */
static inline int mm6x_mm3_stage(int k)
{
    return k >= 8 && k < 16 ? k - 8 : mm6x_is_doc3(k) ? 8 + k - MM6X_DOC3_FIRST : mm6x_is_break3(k) ? 3 :
           mm6x_is_wily3(k) ? 12 + k - MM6X_WILY3_FIRST : -1;
}
/* the Robot Master stage a Doc stage copies (Needle 8, Gemini 10, Spark 14, Shadow 15), else k */
static inline int mm6x_doc3_rm(int k) { static const int8_t rm[4] = {8, 10, 14, 15}; return mm6x_is_doc3(k) ? rm[k - MM6X_DOC3_FIRST] : k; }
/* Source game g (1 MM1, 2-5 MM2-MM5) of crossover stage k (the Wily stages are MM2's / MM3's). */
/* [S4] MM4's endgame: Cossack 1-4 (55-58), Wily 1-4 (59-62), any of them; MM4's own stage number (its stage_id,
 * the table bank is stage | $20) of crossover stage k: 0-7 the Robot Masters (16-23), 8-15 the castle; else -1 */
static inline int mm6x_is_cossack4(int k) { return k >= MM6X_COSSACK4_FIRST && k < MM6X_COSSACK4_FIRST + 4; }
static inline int mm6x_is_wily4(int k) { return k >= MM6X_WILY4_FIRST && k < MM6X_WILY4_FIRST + 4; }
static inline int mm6x_is_mm4x(int k) { return k >= MM6X_MM4X_FIRST && k < MM6X_MM4X_FIRST + MM6X_MM4X_STAGES; }
static inline int mm6x_mm4_stage(int k) { return k >= 16 && k < 24 ? k - 16 : mm6x_is_mm4x(k) ? 8 + k - MM6X_MM4X_FIRST : -1; }
/* [S1] MM1's Wily 1-4 (63-66); any MM1 stage (Robot Masters 32-37 or the castle); MM1's own stage number
 * (current_stage $31) of crossover stage k: 0-5 the Robot Masters, 6-9 Wily 1-4; else -1. Index the MM1
 * converter's per-stage arrays (mm6_crossover1.c, NST1 10) by this, never by k - 32. */
static inline int mm6x_is_wily1(int k) { return k >= MM6X_WILY1_FIRST && k < MM6X_WILY1_FIRST + MM6X_WILY1_STAGES; }
static inline int mm6x_is_mm1(int k) { return (k >= 32 && k < 38) || mm6x_is_wily1(k); }
static inline int mm6x_mm1_stage(int k) { return k >= 32 && k < 38 ? k - 32 : mm6x_is_wily1(k) ? 6 + k - MM6X_WILY1_FIRST : -1; }
static inline int mm6x_mm1_k(int s) { return s >= 0 && s < 6 ? 32 + s : s >= 6 && s < 10 ? MM6X_WILY1_FIRST + s - 6 : -1; }
/* [S5] MM5's endgame: Dark Man 1-4 (68-71), Wily 1-4 (72-75), any of them; MM5's own stage number ($26, its stage
 * bank) of crossover stage k: 0-7 the Robot Masters (24-31), 8-15 the castle; else -1. Index the MM5 converter's
 * per-stage arrays (mm6_crossover5.c, 16 stages) by this, never by k - 24. */
static inline int mm6x_is_dark5(int k) { return k >= MM6X_DARK5_FIRST && k < MM6X_DARK5_FIRST + 4; }
static inline int mm6x_is_wily5(int k) { return k >= MM6X_WILY5X_FIRST && k < MM6X_WILY5X_FIRST + 4; }
static inline int mm6x_is_mm5x(int k) { return k >= MM6X_MM5X_FIRST && k < MM6X_MM5X_FIRST + MM6X_MM5X_STAGES; }
static inline int mm6x_mm5_stage(int k) { return k >= 24 && k < 32 ? k - 24 : mm6x_is_mm5x(k) ? 8 + k - MM6X_MM5X_FIRST : -1; }
/* [MM9] MM9's stages (game 9); the index 0-54 (st01-st0c; 8 up: Wily 1-4; 12 the special stage, st0e; 13 up: Endless Attack, st0d) of crossover stage k, else -1 */
static inline int mm6x_is_mm9(int k) { return k >= MM6X_MM9_FIRST && k < MM6X_MM9_FIRST + MM6X_MM9_STAGES; }
static inline int mm6x_is_wily9(int k) { return k >= MM6X_WILY9_FIRST && k < MM6X_WILY9_FIRST + MM6X_WILY9_STAGES; }
static inline int mm6x_is_spec9(int k) { return k == MM6X_SPEC9; }
static inline int mm6x_is_end9(int k) { return k >= MM6X_END9_FIRST && k < MM6X_END9_FIRST + MM6X_END9_STAGES; }   /* [E9] */
static inline int mm6x_mm9_stage(int k) { return mm6x_is_mm9(k) ? k - MM6X_MM9_FIRST : -1; }
/* [MM10] MM10's stages (game 10) */
static inline int mm6x_is_mm10(int k) { return k >= MM6X_MM10_FIRST && k < MM6X_MM10_FIRST + MM6X_MM10_STAGES; }
static inline int mm6x_is_spec10(int k) { return k >= MM6X_SPEC10_FIRST && k < MM6X_SPEC10_FIRST + MM6X_SPEC10_STAGES; }
static inline int mm6x_is_end10(int k) { return k >= MM6X_END10_FIRST && k < MM6X_END10_FIRST + MM6X_END10_STAGES; }   /* [E10] */
static inline int mm6x_is_wily10(int k) { return k >= MM6X_WILY10_FIRST && k < MM6X_WILY10_FIRST + MM6X_WILY10_STAGES; }
/* [MM10] the stage index of mm6_crossover9.c (MM9's and MM10's terrain): MM9 0-54 (mm6x_mm9_stage), MM10 55 up (63-67 its castle, 68-70 its special stages); else -1.
 * Only mm6_crossover.c and mm6_crossover9.c take it: the rest of MM9's modules take mm6x_mm9_stage, MM9's alone. */
static inline int mm6x_is_wily7(int k) { return k >= MM6X_WILY7_FIRST && k < MM6X_WILY7_FIRST + MM6X_WILY7_STAGES; }
static inline int mm6x_is_mm7(int k) { return k >= MM6X_MM7_FIRST && k < MM6X_MM7_FIRST + MM6X_MM7_STAGES; }   /* [MM7] (113 up) */
static inline int mm6x_x9_stage(int k) { return mm6x_is_mm7(k) ? MM6X_X9_MM7 + k - MM6X_MM7_FIRST : mm6x_is_mm9(k) ? k - MM6X_MM9_FIRST : mm6x_is_mm10(k) ? MM6X_X9_MM10 + k - MM6X_MM10_FIRST : -1; }
static inline int mm6x_is_x9(int k) { return mm6x_x9_stage(k) >= 0; }
/* [HUB] the rematch room is "game 6": it is built from MM6's own data */
static inline int mm6x_is_hub(int k) { return k == MM6X_HUB; }
static inline int mm6x_game_of(int k) { return mm6x_is_hub(k) ? 6 : mm6x_is_mm7(k) ? 7 : mm6x_is_mm10(k) ? 10 : mm6x_is_mm9(k) ? 9 : mm6x_is_wily2(k) ? 2 : mm6x_is_mm3x(k) ? 3 : mm6x_is_mm4x(k) ? 4 : mm6x_is_mm5x(k) ? 5 : mm6x_is_mm1(k) ? 1 : k >= 32 ? 1 : 2 + k / 8; }
/* k is a stage of game g */
static inline int mm6x_is_game(int k, int g) { return k >= 0 && k < MM6X_STAGES && mm6x_game_of(k) == g; }
/* MM2's own stage number (its current_stage) of crossover stage k: 0-7 the Robot Masters,
 * 8-13 Wily 1-6; -1 for the other games. MM2's stage data bank is this & 7. */
static inline int mm6x_mm2_stage(int k) { return k >= 0 && k < 8 ? k : mm6x_is_wily2(k) ? k - MM6X_WILY2_FIRST + 8 : -1; }
/* [H] Wily 5 (MM2 stage $0C, MM2_WILY.md 2.5): MM6 page 0 is its hub (screen chk_screen[3],
 * room $12); pages 1-3 are the Wily Machine screens MM2 reaches by teleport only: page 1 the
 * gate room (chk_screen[4] = $28, overlay room $14: wily_gate_mark_beaten 0E:680), pages 2-3
 * screens $29 / $2A (overlay room $15: wily_gate_enter_final 0E:742; the fight is on $29, $2A
 * is the nametable beside it). Each page is its own locked room. [H2] Page 4 is the refight
 * arena every capsule teleports to: screen chk_screen[3] + 1 = $19, room $13
 * (wily_gate_enter_boss 0E:607 increments screen and room from the hub's). */
#define MM6X_WILY5 (MM6X_WILY2_FIRST + 4)
#define MM6X_WILY5_PAGES 5
#define MM6X_WILY5_ARENA 4
/* MM2 screen of MM6 page `page` of MM2 crossover stage k; mm2 = the MM2 PRG (256 KB) */
static inline int mm6x_mm2_screen(const uint8_t *mm2, int k, int page)
{
    if (!mm6x_is_wily2(k)) return page;
    const uint8_t *chk = mm2 + (unsigned)(mm6x_mm2_stage(k) & 7) * 0x4000u + (0xBB06u - 0x8000u);   /* chk_screen */
    if (k == MM6X_WILY5 && page == MM6X_WILY5_ARENA) return chk[3] + 1;
    return k == MM6X_WILY5 && page >= 1 ? chk[4] + page - 1 : chk[3] + page;
}
/* MM2 room (overlay record index, $B42C) of an extra Wily 5 page (1-4), else -1 */
static inline int mm6x_wily5_room(int k, int page)
{
    return k != MM6X_WILY5 || page < 1 || page > MM6X_WILY5_ARENA ? -1 : page == MM6X_WILY5_ARENA ? 0x13 : page == 1 ? 0x14 : 0x15;
}
/* A game's Robot Master stages first .. first + count - 1. */
static inline int mm6x_game_first(int g) { return g == 1 ? 32 : 8 * (g - 2); }
static inline int mm6x_game_count(int g) { return g == 1 ? MM6X_MM1_STAGES : 8; }
/* The game-switched alias ranges ($B0-$BF stage TSA/map, $C0-$CF enemies, $D0-$DF intro):
 * set of stage k (1 MM1, 4 MM4, 5 MM5, 6 MM2 Wily; 0 = stages with fixed aliases), the set's
 * stages first .. first + count - 1, and k's index in its set (the pair $B0 + 2 * index ...). */
#define MM6X_SET_WILY2 6
#define MM6X_SET_DOC3 7      /* [S3] Doc Robot stages and Break Man (44-48) */
#define MM6X_SET_WILY3 8     /* [S3] MM3 Wily 1-6 (49-54) */
#define MM6X_SET_MM4X 9      /* [S4] MM4 Cossack 1-4, Wily 1-4 (55-62) */
#define MM6X_SET_WILY1 10    /* [S1] MM1 Wily 1-4 (63-66) */
#define MM6X_SET_HUB 11      /* [HUB] the rematch room (67) */
#define MM6X_SET_MM9 13      /* [MM9] (76-83) */
#define MM6X_SET_WILY9 14    /* [MM9] Wily 1-4 (84-87) */
#define MM6X_SET_SPEC9 15    /* [MM9] its special stage (88) */
#define MM6X_SET_END9 16     /* [E9] Endless Attack stage e (89 + e) is set 16 + e: a set of one */
#define MM6X_SET_MM5X 12     /* [S5] MM5 Dark Man 1-4, Wily 1-4 (68-75) */
#define MM6X_SET_MM10 (MM6X_SET_END9 + MM6X_END9_STAGES)   /* [MM10] (131-138), after Endless Attack's sets */
#define MM6X_SET_WILY10 (MM6X_SET_MM10 + 1)   /* [MM10] Wily 1-5 (139-143) */
#define MM6X_SET_SPEC10 (MM6X_SET_MM10 + 2)   /* [MM10] the special stages (144-146) */
#define MM6X_SET_END10 (MM6X_SET_MM10 + 3)    /* [E10] Endless Attack stage e (147 + e) is set this + e */
#define MM6X_SET_MM7 (MM6X_SET_END10 + MM6X_END10_STAGES)   /* [MM7] stage i (189 + i) is set this + i */
static inline int mm6x_alias_set(int k)
{
    if (mm6x_is_mm7(k)) return MM6X_SET_MM7 + k - MM6X_MM7_FIRST;
    return mm6x_is_end10(k) ? MM6X_SET_END10 + k - MM6X_END10_FIRST : mm6x_is_spec10(k) ? MM6X_SET_SPEC10 : mm6x_is_wily10(k) ? MM6X_SET_WILY10 : mm6x_is_mm10(k) ? MM6X_SET_MM10 : mm6x_is_end9(k) ? MM6X_SET_END9 + k - MM6X_END9_FIRST : mm6x_is_spec9(k) ? MM6X_SET_SPEC9 : mm6x_is_wily9(k) ? MM6X_SET_WILY9 : mm6x_is_mm9(k) ? MM6X_SET_MM9 : mm6x_is_wily2(k) ? MM6X_SET_WILY2 : mm6x_is_wily3(k) ? MM6X_SET_WILY3 : mm6x_is_mm3x(k) ? MM6X_SET_DOC3 :
           mm6x_is_mm4x(k) ? MM6X_SET_MM4X : mm6x_is_wily1(k) ? MM6X_SET_WILY1 : mm6x_is_hub(k) ? MM6X_SET_HUB : mm6x_is_mm5x(k) ? MM6X_SET_MM5X : k >= 32 && k < 38 ? 1 : k >= 16 && k < 32 ? 2 + k / 8 : 0;
}
static inline int mm6x_set_first(int set)
{
    if (set >= MM6X_SET_MM7) return MM6X_MM7_FIRST + set - MM6X_SET_MM7;
    return set >= MM6X_SET_END10 ? MM6X_END10_FIRST + set - MM6X_SET_END10 : set == MM6X_SET_SPEC10 ? MM6X_SPEC10_FIRST : set == MM6X_SET_WILY10 ? MM6X_WILY10_FIRST : set == MM6X_SET_MM10 ? MM6X_MM10_FIRST : set >= MM6X_SET_END9 ? MM6X_END9_FIRST + set - MM6X_SET_END9 : set == MM6X_SET_SPEC9 ? MM6X_SPEC9 : set == MM6X_SET_WILY9 ? MM6X_WILY9_FIRST : set == MM6X_SET_MM9 ? MM6X_MM9_FIRST : set == MM6X_SET_WILY2 ? MM6X_WILY2_FIRST : set == MM6X_SET_DOC3 ? MM6X_DOC3_FIRST : set == MM6X_SET_WILY3 ? MM6X_WILY3_FIRST :
           set == MM6X_SET_MM4X ? MM6X_MM4X_FIRST : set == MM6X_SET_WILY1 ? MM6X_WILY1_FIRST : set == MM6X_SET_HUB ? MM6X_HUB :
           set == MM6X_SET_MM5X ? MM6X_MM5X_FIRST : mm6x_game_first(set);
}
static inline int mm6x_set_count(int set)
{
    return set >= MM6X_SET_END10 ? 1 : set == MM6X_SET_SPEC10 ? MM6X_SPEC10_STAGES : set == MM6X_SET_WILY10 ? MM6X_WILY10_STAGES : set == MM6X_SET_MM10 ? MM6X_MM10_RMS : set >= MM6X_SET_END9 || set == MM6X_SET_SPEC9 ? 1 : set == MM6X_SET_WILY9 ? MM6X_WILY9_STAGES : set == MM6X_SET_MM9 ? MM6X_MM9_RMS : set == MM6X_SET_WILY2 ? MM6X_WILY2_STAGES : set == MM6X_SET_DOC3 ? MM6X_DOC3_STAGES + 1 : set == MM6X_SET_WILY3 ? MM6X_WILY3_STAGES :
           set == MM6X_SET_MM4X ? MM6X_MM4X_STAGES : set == MM6X_SET_WILY1 ? MM6X_WILY1_STAGES : set == MM6X_SET_HUB ? 1 :
           set == MM6X_SET_MM5X ? MM6X_MM5X_STAGES : mm6x_game_count(set);
}
static inline int mm6x_set_index(int k) { return k - mm6x_set_first(mm6x_alias_set(k)); }
int mm6_crossover_set_mm5_rom(const char *path);
int mm6_crossover_has_mm5(void);

/* --mm2-rom FILE: validated Mega Man 2 (USA). Returns 0 when it is not. */
int mm6_crossover_set_mm2_rom(const char *path);
/* Called from power-on: expands once per cartridge load. */
void mm6_crossover_power(void);
int mm6_crossover_has_mm2(void);
const uint8_t *mm6_crossover_mm2(void);   /* 256 KB MM2 PRG, or NULL */
/* --mm3-rom FILE: validated Mega Man 3 (USA) (PRG + CHR). */
int mm6_crossover_set_mm3_rom(const char *path);
int mm6_crossover_has_mm3(void);
const uint8_t *mm6_crossover_mm3(void);   /* 256 KB PRG then 128 KB CHR, or NULL */
/* [S3] MM3 endgame helpers (mm6_crossover.c; also valid for the Robot Master stages 8-15): the MM3 room
 * ($AA40 index) of MM6 page `page` of stage k (-1 none); that page's 16 BG colours; the MM6 pages of each
 * room (first[i]..last[i], returns the count, as converted) */
int mm6x_mm3_room_of(int k, int page);
const uint8_t *mm6x_mm3_bg_palette(int k, int page);
void mm6_beam_keep(void);      /* each frame while a teleport out written at a picture's end runs */
int mm6x_mm3_proto_block(int k, int i, int *x, int *y);   /* where the i-th block Proto Man opens explodes (screen px); 0 = no more */
int mm6x_mm3_rooms_for(int k, int *first, int *last, int cap);
/* --mm4-rom FILE (and --mm-rom-dir): Mega Man 4 (USA) Rev 1 or Rev 0 (mm6_crossover4.c). */
int mm6_crossover_is_mm4(const unsigned char *file, size_t n);   /* a whole file: Mega Man 4 (USA), Rev 1 or Rev 0 */
int mm6_crossover_set_mm4_rom(const char *path);
int mm6_crossover_has_mm4(void);
const uint8_t *mm6_crossover_mm4(void);   /* 512 KB PRG, or NULL */
/* --mm1-rom FILE (and --mm-rom-dir): Mega Man (USA) (mm6_crossover1.c). */
int mm6_crossover_set_mm1_rom(const char *path);
int mm6_crossover_has_mm1(void);
const uint8_t *mm6_crossover_mm1(void);   /* 128 KB PRG, or NULL */
/* --mm2-stage NAME (heat|air|wood|... cut|ice|... wily1..wily6): converted crossover stage in MM6's stage 0 slot. */
int mm6_crossover_set_stage(const char *name);
/* QA: --mm2-checkpoint FRAME:PAGE, respawn page after the next death. */
int mm6_crossover_set_checkpoint(const char *value);
void mm6_crossover_frame(uint32_t frame);
/* QA: --mm2-dump FILE writes the patched PRG (local checks only: it holds ROM data). */
int mm6_crossover_set_dump(const char *path);
/* MM6's stage 0 slot reads crossover stage k (0-7 MM2 heat..crash, 8-15 MM3
 * needle..shadow, 16-23 MM4 bright toad drill pharaoh ring dust dive skull =
 * MM4 stage k - 16, 24-31 MM5 gravity wave stone gyro star charge napalm
 * crystal = MM5 stage k - 24, 32-37 MM1 cut ice bomb fire elec guts = MM1 stage
 * k - 32, 38-43 MM2 Wily 1-6) or stock Blizzard Man (-1). The select page calls this. */
int mm6_crossover_choose(int k);
int mm6_crossover_current(void);
int mm6_crossover_exit_beside(int page);   /* 1: the way out to the side that MM6 asks about now (3E:D441, D64F, D6AF) is another page's, not that of a player on this one */
int mm6_crossover_list_from(int k, int page, int x);
void mm6_crossover_part(int page);
int mm6_crossover_part_lend(int page);   /* to read a page of another part; then mm6_crossover_part_back(what it gave) */
void mm6_crossover_part_back(int part);
int mm6_crossover_beam_from(int x);      /* the Y from which the teleport tests the floor at this x (3F:E083-E093 as the game reads them now) */
const char *mm6_crossover_stage_name(int k);   /* "wood", "wily3-1" (as --mm2-stage takes it) */
int mm6_crossover_menu(void);               /* the pause menu's colours are loaded: the stages' own wait (mm6x*_frame) */
/* 1 while MM6's stage slot holds an MM1 or MM2 crossover stage: those games show the left 8 px, MM3-MM6 clip them */
int mm6_crossover_left_column(void);
void mm6x2_air_sprites(void);   /* the object pass ended: its sprites behind Air Man's clouds */
int mm6x2_air_behind(int x, int y);   /* that rule for one sprite (its left column and top line on the screen) */
/* what a stage does to an object's sprite after MM6's sprite pass (mm6_crossover4.c): 0 or one of these */
enum { MM6X_SPRITE_BEHIND = 1, MM6X_SPRITE_HIDDEN = 2 };
int mm6x_sprite_rule(int slot, int x, int y);
int mm6x_player_upside(void);   /* MM5's reversed gravity: the player is drawn upside down (mm6_gravity5.c) */
int mm6_crossover_tsa_bank(int k);       /* [H2] physical TSA bank of stage k (the map is the next) */
void mm6_crossover_guest_boss(int g);   /* [H2] the stage slot's boss bytes as stage g's (-1: the current's) */
/* MM6 pages of crossover stage k (0 when not converted); the MM2 PRG (256 KB) or NULL. */
int mm6_crossover_pages(int k);
const uint8_t *mm6_crossover_mm2_prg(void);
/* The current stage when it is an MM2 Robot Master one (0-7), else -1: for the MM2 modules
 * (Robot Master weapons and bosses; the Wily stages are not included). */
int mm6_crossover_mm2_current(void);
int mm6_crossover_installed(void);
int mm6_crossover_stage_ready(int k);
/* The background tiles (4 KB) and colours (16) the stage being played starts with; its number, -1 = a stage of MM6's own. */
int mm6_crossover_stage_art(uint8_t *tiles, uint8_t *colors);
/* --mm2-stage (QA), or -1: the stage Blizzard Man's cell starts on. */
int mm6_crossover_qa_stage(void);
/* Collision at world pixel (x, y) of crossover stage k (0 air, 1 solid, 3 ladder
 * top (MM3), 4 ladder, 5 ice, 8 water, 15 spikes / damage), for the enemy AIs. */
int mm6_crossover_mm2_tile(int stage, int x, int y);
/* Cells that change at run time (MM3: Proto Man's walls = group 1, Gemini's
 * breakable blocks = group 2). switch_at: the unswitched cell at world px
 * (x, y) of stage k in that group (0 = any), or -1; switch: make it air and
 * blank (MM6's $0340 bit: kept until the stage is entered again). */
int mm6_crossover_switch_at(int k, int x, int y, int group);
int mm6_crossover_boss_corridor(int k);   /* [HUB] the page before stage k's boss room */
void mm6_crossover_own_sets(int stage, int page);   /* MM6's own stage 0-7 is to start at `page`: the tiles and colours that part has */
int mm6_crossover_switch_id(int k, int page, int x16, int y16);   /* [HUB] a switch cell's $0340 id, or -1 */
void mm6_crossover_hub_hide(int mask);   /* [MM9] the rematch room: guest g's cubicle drawn empty (bit g) or as it is */
void mm6_crossover_switch_set(int k, int x, int y, int group, int on);   /* [MM10] the cell's bit alone */
void mm6_crossover_switch(int k, int cell);
void mm6_crossover_switch_group(int k, int group);
int mm6_crossover_switch_page(int k, int group, int page);     /* those of one page: how many were not on yet */
/* [E3] The inverse of mm6_crossover_switch (MM4 Ring Man's bridges, group 5: cells
 * $09 / $8C, ids shared by (picture, x16, y16) across pages): clear the cell's $0340
 * bit (solid and drawn again) and redraw it where its page is in a nametable now. */
void mm6_crossover_unswitch(int k, int cell);
void mm6_crossover_unswitch_group(int k, int group);
/* MM1 Elec Man's boss-room floor cells: a ladder, switched = solid (mm6_crossover1.c) */
#define SW_ELEC_FLOOR 8
/* [D3] MM3 shutters of the Doc stages (column 15 of the page before a room change): solid, switched =
 * air with the same picture (mm6_boss3d_door.c draws MM3's animation) */
#define SW_SHUT3 9
/* [S1] MM1 Wily 2 / Wily 4 refight rooms: the room's solid override record (W2: the floor over the way on, W4:
 * the left wall), switched = air with the same picture once the refight is won (MM1 F:$C14E[mode] -> type 0;
 * mm6x1_refight_won in mm6_crossover1.c) */
#define SW_MM1_GONE 11
/* [D5b] MM5 Dark Man 4's room (stage $0B screen 3): the ledge cells of 1B:$8F7F (switched = air; mm6_set5_crusher.c) */
#define SW_DM4_LEDGE 12
/* MM4 Ring Man screen $0A: the hive's machine and the floor under it, switched = air and blank once the hive
 * is destroyed (3D:$A877; mm6_enemies4_ring.c) */
#define SW_RING_HIVE 13
/* MM5 Gyro Man's falling blocks (collision type 3; 1B:$97DF), switched = air and blank until it is off the screen (mm6_enemies5_gyro.c) */
#define SW_GYRO_FALL 14
int mm6_crossover_group_back(int k, int group, int x0, int x1);   /* the group's switched cells left of x0 or right of x1 are whole again; how many */
int mm6x5_switch_kind(int s, int page, int x16, int y16);   /* [D5b] MM5 switch cells (0 none) */
/* [E3] The cell of the group (0 = any) at world px (x, y) of stage k, switched or
 * not, or -1; *on (may be NULL) = 1 while it is switched. */
int mm6_crossover_cell_at(int k, int x, int y, int group, int *on);
void mm6_crossover_group_pal(int k, int group, int page, int pal);   /* the group's switched cells on a page in BG colours pal, where the camera's nametable has them */
int mm6_crossover_cell_on(int k, int page, int x16, int y16, int *on);
/* MM2 Crash Bomber walls ($57 16x32, $2D 16x64; Flash Man's stage): their
 * cells are solid terrain until broken. crash_blast: break every standing wall
 * with a cell overlapping the world box [x0,x1) x [y0,y1) of the current
 * stage (any explosive weapon: Crash Bomber, Hyper Bomb, Drill Bomb, Dive
 * Missile, Napalm Bomb; user's choice 2026-12-15), returns how many cells
 * were hit. crash_wall_closed: 1 while a standing wall cell of stage k lies in
 * column x between y0 and y1 (the wall sprite's AI). */
int mm6_crossover_crash_blast(int x0, int y0, int x1, int y1);
int mm6_crossover_crash2_blast(int cx, int cy);   /* MM2's own bomb: the walls as far as MM2's blast reaches */
/* MM3's Hard Knuckle: only the Crash Bomber walls and MM3's own walls for it ($5D, mm6_set3.h; crash_blast breaks them too) */
int mm6_crossover_fist_blast(int x0, int y0, int x1, int y1);
int mm6_crossover_crash_wall_closed(int k, int x, int y0, int y1);
void mm6_crossover_register(void);
/* JSON fields (no braces) for the TCP command. */
int mm6_crossover_json(char *out, size_t cap);
void mm6_crossover_free_palette(void);         /* on the stage select: the palette of the stage left, off until one is chosen */
void mm6_crossover_lend_overrides(int lend);   /* for a foreign sound driver's call (mm6_music.c) */
#endif

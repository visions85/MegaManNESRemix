/* [MM9] Objects of the Mega Man 9 stages (crossover 76-83), built at install from the player's own unpacked files
 * and read by mm6_enemies.c through its KIND / FRAME / SPR / ANIM / TILE accessors (absolute indices above every
 * other set). See mm6_enemies9x.c. */
#ifndef MM6_ENEMIES9X_H
#define MM6_ENEMIES9X_H
#include "mm6_enemies_ai.h"

#define MM6_EN9X_KBASE 0x0900u
#define MM6_EN9X_FBASE 0x9800u
#define MM6_EN9X_SBASE 0x20000u
#define MM6_EN9X_ABASE 0x9800u
#define MM6_EN9X_TBASE 0xE000u

int mm6_en10x_load(void);                       /* [MM10] its object files (the same format) */
#define MM6_EN9X_SET10 0x10000u                  /* [MM10] mm6_en9x_part(fnt, MM6_EN9X_SET10 | set): MM10's set */
void mm6_en9x_forget(void);                     /* before another folder is loaded (mm6_crossover_forget_wii) */
void mm6_en10x_forget(void);
int mm6_en9x_load(void);                        /* wsc_nrm.bin, obj_dat.bin, obj_fnt.bin of the folder opened (mm6_wii_open), and the DLC's; 0 = not usable */
#define MM6_EN9X_PROTO 0x180u                   /* Proto Man's own set, in MM9's download 01: there or not */
const uint8_t *mm6_en9x_part(int fnt, unsigned set, uint32_t *len);   /* obj_dat.bin (0) / obj_fnt.bin (1): a sprite set ([MM10] its: | MM6_EN9X_SET10) */
int mm6_en9x_boss_side(int *floor, int *drawn);              /* a boss at one side of the console's picture, cut there: -1 left, 1 right (0: none); *floor: the line from which the floor goes on to the picture's edges, if it is only in the nametables; *drawn: a boss drawn in the background is in the 8 px the console hides, too */
int mm6_en9x_mirror(int slot);               /* [MM10] the Mirror Buster: 1 throws the object in that enemy slot back, 0 does not, -1 no word on it */
const uint8_t *mm6_en9x_weapon_chr(void);
const uint8_t *mm6_en9x_weapon_hues(unsigned tile);    /* the 64 pixels of a tile of it: the NES colour of those that are not in the weapon's own, 0 the others; NULL all are */   /* Concrete Shot's 24 tiles as NES 2bpp, NULL without the files (mm6_weapons.c) */
int mm6_en9x_item(unsigned type);          /* the MM6 item a placed MM9 item becomes, -1 not an item */
void mm6_en10x_vent(unsigned v, int k, int x, int y, int *vx, int *vy, int *dir);   /* [MM10] Solar Man's flame vents, a pair placed at x, y: vent k's middle, on the surface; dir: it looks 0 up, 1 down, 2 right, 3 left */
int mm6_en10x_bomb_blast(int k, int x0, int y0, int x1, int y1);   /* [MM10] an explosion in that box: the bomb blocks it sets off */
int mm6_en10x_bomb_picture(unsigned frame, uint8_t c[16][32], uint8_t pal[32]);   /* [MM10] a bomb block's picture (colours 0-15) and its palette as in the file */
int mm6_en10x_vent_picture(int dir, uint8_t c[32][32]);  /* [MM10] its picture in NES colours (0 nothing) */
int mm6_en9x_build(void);                        /* after mm6x9_build; returns the stages built */
int mm6_en10x_portrait(int i, uint8_t img[32][32]);      /* [MM10] Enker, Punk, Ballade likewise */
int mm6_en9x_fake_portrait(uint8_t img[32][32]);         /* Fake Man for the stage select, NES colours; 0 = not there */
int mm6_en9x_has_special(void);                         /* the DLC's special stage (wsc_sp0.bin, o182.bin, f182.bin) is there */
int mm6_en10x_has_endless(void);                         /* [E10] MM10's Endless Attack (wsc_ato.bin) is */
int mm6_en10x_has_special(int i);                        /* [MM10] its special stage i's files (0-2: wsc_spN.bin and its boss's) are */
int mm6_en9x_has_endless(void);                          /* [E9] Endless Attack's wsc_ato.bin is */
int mm6_en9x_modes(void);                        /* bit m: the placements of mode m are loaded (0 normal, 1 Hero, 2 Superhero) */
void mm6_en9x_set_mode(int mode);                /* whose placements the next build (terrain too) takes */
int mm6_en9x_ready(int k);
const Mm2Stage *mm6_en9x_stage(int k);
const Mm2Obj *mm6_en9x_obj(int k, unsigned i);
const Mm2Room *mm6_en9x_room(int k, unsigned r); /* only rooms with objects of ours: page ranges */
unsigned mm6_en9x_stage_kind(int k, unsigned i);
const Mm2Kind *mm6_en9x_kind(unsigned i);
const Mm2Frame *mm6_en9x_frame(unsigned i);
const Mm2Spr *mm6_en9x_spr(unsigned i);
const Mm2Anim *mm6_en9x_anim(unsigned i);
const Mm2Tile *mm6_en9x_tile(unsigned i);        /* off = offset in mm6_en9x_chr() */
const uint8_t *mm6_en9x_chr(void);               /* the sprite tiles, converted to NES 2bpp */
int mm6_en9x_boss(int k, uint16_t *body, uint8_t *intro, uint8_t *pose, uint8_t pal[2][3], uint8_t *probe_y);   /* the Robot Master; 0 = none */
int mm6_en9x_pose(int k, int step);   /* the entrance's picture at a step of his energy bar (28, 4 frames each); -1: not one of MM9's */
int mm6_en9x_fall_pic(int k, int y);             /* [MM10] the Robot Master's picture while he falls into the intro, -1 k_master's (Punk: mm6_b10_punk.h) */
int mm6_en7x_intro(int k, int *pic);             /* [MM7] 1: the Robot Master has an entrance before MM6's falling and is still in it (mm6_b7_burst.h) */
int mm6_en7x_seized(void);                       /* [MM7] the player whose state is in RAM is in ice, or on fire (mm6_b7_freeze.h) */
int mm6_en7x_melt(int x0, int y0, int x1, int y1);   /* [MM7] fire in that box (world x, screen y): the ice of Freeze Man's stage it melts (mm6_e7_freeze.h) */
int mm6_en9x_boss_tiles(int k);                  /* 1: the Robot Master of crossover stage k loads his own tiles (Concrete Man; the next two) */
int mm6_en10x_intro_form(int k, int f);          /* [MM10] Ballade's two looks: f -1 his intro starts, else the frame to draw for f in it, -1 as it is */
void mm6_en9x_boss_drawn(int f);                 /* the sprite pass: his frame in it, -1 none */
void mm6_en9x_dma(int k, int room);               /* the same moment: the tiles of all other sprites; room: the index in mm6_en9x_room, -1 none */
int mm6_en9x_shows(int id);                       /* has an enemy or its shot (or his splash, mm6_water.c) that place, $A0 to $FF, on the screen now or the picture before? */
const uint8_t *mm6_en9x_vtile(int k, uint8_t *attr, int tile);   /* the 16 bytes of a tile mm6_en9x_dma has not placed yet; NULL: a real tile number. *attr: without the number's bit 7 */
int mm6_en9x_own(int k, int slot, int attr, int tile, uint8_t c[4], uint8_t px[64]);   /* its own colours, 0: its row's will do, 2: each pixel's, 64 + colour (mm6_sprites_extra) */
int mm6_en9x_vrow(int k, int attr, int tile);    /* the sprite's colour row there */
void mm6_en9x_boss_dma(void);                    /* the sprite DMA: that frame's tiles into CHR-RAM */
int mm6_en9x_place(int s, uint32_t id, int n, int *x, int *y);   /* MM9 stage s (0-7): where the n-th object with this id is (stage px); 0 = no more */
int mm6_en9x_platform(unsigned type, int slot, int *hw, int *hh);   /* 1 = a one-way platform with a box of its own */
void mm6_en9x_hurt(int slot);                       /* it hurts Mega Man now (what it does to him besides) */
int mm6_en9x_no_hurt(unsigned type);                /* 1 = Mega Man touching it is no hit, shots do hit it */
int mm6_en9x_lands(unsigned type);                         /* 1 = a solid he lands on by however little of its edge (MM9's moving blocks) */
int mm6_en9x_over(unsigned type);                          /* 1 = a solid that floats over him and must not press him into the floor (MM10's rocket balls) */
int mm6_en9x_side(unsigned type);
int mm6_en9x_bar(uint8_t c[2]);                          /* the boss in this fight is one of MM9's or MM10's: his bar's colours, the middle and the sides; 0 no */
int mm6_en9x_alone(unsigned type);                         /* 1 = makes no other objects */
int mm6_en9x_proof(int type, int child);      /* turns every shot away and has no open pose (mm6_enemies_proof) */
int mm6_en9x_cell(int k, int page, int x16, int y16, uint8_t t[4], uint8_t *pal);   /* [MM7] what a cell shows now, 0: as the map (mm6_e7.h, .cell) */
int mm6_en9x_lit(int k, int page, int x16, int y16, uint8_t t[4], uint8_t *pal);        /* [MM10] a block that is about to vanish shows its white picture now (mm6_e10_sheep.h) */
void mm6_en9x_fire(int x, int y);                         /* [MM7] a shot of fire is there: Slash Man's trees */
void mm6_en9x_sent(int k);                                /* [MM7] after the NMI's uploads (mm6_e7.h) */
int mm6_en9x_pit_cam(void); int mm6_en9x_cam_held(void); int mm6x9_down(int s, int p); int mm6x7_ways(int s, int p);   /* mm6_gimmicks9x.h, mm6_crossover9.c */
int mm6_en9x_used(unsigned type, int phase); int mm6_en9x_placed(unsigned type); int mm6_en9x_margin(unsigned type); int mm6_en9x_owned(unsigned type, int slot);               /* how far outside the picture (px) a kind is kept, -1 = as MM6 */
void mm6_en9x_tick(int k);                       /* once a frame: the warp flight (mm6_gimmicks9x.h) */
void mm6_en9x_draw(int k, int room);             /* the sprite pass: Mega Man is not drawn in that flight; the colour rows of what is in view */
void mm6_en7x_fresh(void);                       /* [MM7] a rematch in Wily 4 begins: the memory of the stages' rules is empty */
int mm6_en7x_over(int k, void (*px)(int page, int x, int y, int colour));   /* [MM7] a tall room's picture (mm6_tall.h): what stage k has over its background */
void mm6_en7x_late(int k);                       /* [MM7] its end: what a stage draws after the objects */
AiFn mm6_ai9(unsigned type);
/* [MM10] an explosion at world px x0-x1, y0-y1 in stage k: how many of Chill Man's ice blocks it broke (mm6_e10_chill.h) */
int mm6_en10x_ice_blast(int k, int x0, int y0, int x1, int y1);
#endif

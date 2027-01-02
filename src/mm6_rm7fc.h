/* [MM7] "Rockman 7 FC" (Mend, 2008): a fan game, Mega Man 7 redrawn for the NES, the source of the remix's Mega Man 7 stages.
 * Its files are the player's (user, 2026-12-28: they are not in the repository): a folder with the download, Rockman7FC.zip as it is or unpacked. They
 * are known by their contents (mm6_rm7fc.inc, from tools/crossover/mm7/files.py), so everybody has the same ones: version final2. */
#ifndef MM6_RM7FC_H
#define MM6_RM7FC_H
#include <stddef.h>
#include <stdint.h>

/* DIR is searched, and the folders in it. What an earlier folder had is forgotten. 1: every file is there */
int mm6_rm7_set_dir(const char *dir);
int mm6_inflate(const uint8_t *in, size_t n, uint8_t *out, size_t size);   /* a .zip's or .gz's packed bytes; 1: they were SIZE bytes (mm6_selfupdate.c) */
int mm6_rm7_ready(void);                   /* every file is there; if not, nothing below finds anything */
enum { RM7_NOTHING, RM7_PART, RM7_PACKED, RM7_HUGE };
int mm6_rm7_found(void);                   /* why not: some of its files, or changed ones, or another version's; a .7z, .rar or .lzh; too many files to look through */
/* One file by its name in there ("stg/burst.dat"), malloc'd, a 0 behind it; NULL: not there */
uint8_t *mm6_rm7_file(const char *name, size_t *size);
/* stg's texts, unscrambled, their lines ended by 0; *end behind the last one */
const char *mm6_rm7_text(int scenes, const char **end);

/* A stage's map: 16 x 16 px cells, two layers of chips over each other, and what each cell is */
enum { RM7_AIR = 0, RM7_WATER = 1, RM7_SPIKE = 2, RM7_LADDER = 3, RM7_ICE = 4, RM7_WALL = 15 };
enum { RM7_FRAMES = 16, RM7_ANIMS = 64, RM7_NONE = 0xFFFF };
typedef struct {
    const char *name;
    int w, h;                              /* cells */
    uint16_t *chip[2];
    uint8_t *hit;
    uint8_t *pic; int pw, ph;              /* the chips: 16 a row, a byte per px: an NES colour in bits 0-5, bit 7 one that moves, 255 nothing */
    struct { uint16_t chip, n, to[RM7_FRAMES]; } anim[RM7_ANIMS];   /* a chip that moves, and what it shows in turn (itself first: rm7fc.exe $4CC9F4) */
    int nanim;
} Rm7Map;
const Rm7Map *mm6_rm7_map(int stage);      /* 0 Burst Man; NULL: none */
/* The cell's 16 x 16 px as they are drawn (0x0F black), in step `frame` of the chips that move. chip: RM7_BOTH what the map has there, RM7_BACK
 * without layer 1, or this one chip in its place */
enum { RM7_BOTH = -1, RM7_BACK = -2 };
void mm6_rm7_cell(const Rm7Map *m, int x, int y, int frame, int chip, uint8_t px[16][16]);
int mm6_rm7_steps(const Rm7Map *m, int x, int y, int chip);   /* how many steps the cell's chips have, 1: it stands still */
const uint8_t *mm6_rm7_sheet(const char *name, int *w, int *h);   /* image/NAME.bmp, or one made from them (mm6_rm7fc.c, made()), a byte per px as Rm7Map.pic; kept, not to be freed; NULL: not there */
/* A palette cycle (pc/NAME.pc): colour `from`'s n steps, from[i][0] the colour itself; frames for the whole way */
enum { RM7_CYCROWS = 64, RM7_CYCSTEPS = 32 };
typedef struct { int frames, rows, n; uint8_t c[RM7_CYCROWS][RM7_CYCSTEPS]; } Rm7Cycle;
int mm6_rm7_cycle(const char *name, Rm7Cycle *c);
#endif

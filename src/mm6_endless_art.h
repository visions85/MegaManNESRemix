/* [EN] The picture of the ENDLESS page (user, 2026-12-28: every game on one page): mm6_endless_art.c. */
#pragma once
#include <stdint.h>

enum { MM6_ENDLESS_MAX = 11 };             /* games 1-10, and Super Endless */
typedef struct {
    int game;                              /* 1-10; 0: Super Endless */
    int open;                              /* else what opens it: his game completed, or `done` of `of` games played */
    int done, of;
    uint32_t best;
    int32_t last;                          /* -1: none since the title */
    const uint8_t *face;                   /* 32x32 NES colours, or none */
} EndlessRow;
typedef struct {
    int t, level;                          /* level: 4 dark .. 0 */
    int n, left, at;                       /* rows, those in the left column, the chosen one; Super Endless is the last, across both */
    EndlessRow row[MM6_ENDLESS_MAX];
    const uint8_t *big[2];                 /* the portraits inside the loop, there for `fresh` frames */
    int fresh;
} EndlessPage;
void mm6_endless_art_page(uint32_t *out, int width, int origin, const EndlessPage *p);

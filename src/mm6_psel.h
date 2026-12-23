/* [PSEL] Mega Man 10's PLAYER SELECT, after the title's save slot screen (mm6_psel.c; tools/crossover/mm10/PLAYER_SELECT.md) */
#pragma once
#include <stdint.h>
void mm6_psel_register(void);
void mm6_psel_power(void);
void mm6_psel_load(const char *dir);          /* MM10's folder: game_lv_en.bin (without it mm6_options.c's list stands in) */
int mm6_psel_wanted(void);                    /* the title asks who plays (not in co-op or a net game; headless runs: MM6_SLOT_SCREEN=1) */
int mm6_psel_ready(void);                     /* MM10's screen can be drawn */
void mm6_psel_open(int who, int mask);        /* who it starts on (MM6_CHAR_*); bit n: character n can be chosen */
int mm6_psel_is_open(void);                   /* also while its last black picture hides the title */
int mm6_psel_frame(uint8_t pressed);          /* each title frame: 1 OK (mm6_psel_pick holds him), -1 BACK, 0 not yet */
void mm6_psel_pick(int who);                  /* the character the game starts with, taken once at the stage select */
int mm6_psel_take(void);                      /* -1: none */
void mm6_psel_overlay(void);                  /* its picture is painted again, after something turned that off */
void mm6_psel_frame_end(void);                /* host frame end */
int mm6_psel_draw(void);                      /* mm6_scene9.c's picture; 0: not up */

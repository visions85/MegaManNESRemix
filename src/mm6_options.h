/* The title screen's OPTIONS screen (mm6_options.c): the launcher's gameplay mod settings, changed in
 * the game. mm6_save.c's title menu opens it and hands it the title's input while it is up. */
#ifndef MM6_OPTIONS_H
#define MM6_OPTIONS_H
#include <stdint.h>

void mm6_options_register(void);
/* 1 while the OPTIONS screen covers the title */
int mm6_options_open(void);
/* the title menu's OPTIONS was chosen: draw the screen over the title */
void mm6_options_show(void);
/* SELECT in the pause menu: over the menu. mm6_options_game_input: every frame, the pad as the host has it (taken from the game
 * while the screen is up); 1 once when it closed with another weapon order */
void mm6_options_show_game(void);
int mm6_options_game_input(uint8_t *pad);
/* the title's NEW GAME / CONTINUE: the save slot screen over the title. text: each slot's line; used: bit
 * n-1 = slot n holds a save (CONTINUE can pick only those); row: the slot the cursor starts on */
void mm6_options_show_slots(int from_continue, const char *const text[3], unsigned used, int row);
/* the slot the slot screen took (1-3) once, then 0; 0 while open or after BACK */
int mm6_options_slot_taken(void);
/* [PSEL] who plays, as a list on the same screen: bit n of mask = character n (MM6_CHAR_*); then once: 1-3 the character + 1, 4 back */
void mm6_options_show_players(int mask, int who);
int mm6_options_player_taken(void);
/* every title frame while open, with the buttons newly pressed ($42); the title sees none of them */
void mm6_options_title_frame(uint8_t pressed);
/* the host's frame_end: apply a change the player made (the mod runtime commits it between frames) */
void mm6_options_frame_end(void);
/* [THEME] the menu colour's preview, over the native picture at origin; 1 while it shows (out NULL: only asks) */
int mm6_options_paint(uint32_t *out, int width, int origin);
#endif

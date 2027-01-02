/* Progress saves for the crossover (mm6_save.c): replaces MM6's passwords.
 * The password screen (shown after a boss or a game over) also writes the
 * save; the title's PASS WORD becomes CONTINUE when a save exists and loads
 * it. Without a save the stock password entry stays. */
#ifndef MM6_SAVE_H
#define MM6_SAVE_H
/* --progress-file FILE: where saves go (required for headless runs, which
 * otherwise never read or write one). Windowed default:
 * <executable dir>/saves/mega-man-nes-remix.progress */
int mm6_save_set_path(const char *path);
/* save slots: slot 1 is that file, slots 2 and 3 add "-2" / "-3" before ".progress" */
#define MM6_SAVE_SLOTS 3
const char *mm6_save_slot_path(int slot);   /* its file; NULL without one (a headless run). The stats are beside it */
/* online: the host's saves, which both play on (mm6_net.c sends them before the first frame) */
int mm6_save_room_get(unsigned char *out, int cap);          /* the host: its length, -1 no room */
int mm6_save_room_set(const unsigned char *in, int len, int host);   /* every peer; 0: not readable */
void mm6_save_room_end(void);
void mm6_save_room_frame(void);
int mm6_save_guest(void);                                    /* this player is a guest: nothing of the game goes into files */
int mm6_save_slot(void);                    /* the slot in play, 1-3 */
int mm6_save_newest(void);                  /* the slot saved last, 1 without a save */
void mm6_save_register(void);
void mm6_save_enable(int on);
/* write the save now (no-op when saves are off or have no path) */
void mm6_save_write(void);
/* the settings every slot shares (the pause menu's weapon order) */
void mm6_save_settings_load(void);
void mm6_save_settings_store(void);
int mm6_save_setting(const char *key);                /* one number of the settings file, before the game has read it (the launcher); 0: not there */
void mm6_save_setting_put(const char *key, int value);   /* the same, written; the other lines stay as they are */
/* OPTIONS' cheats, for every slot. on < 0: only asks; always 0 online. PLAYERS: Proto Man and Bass can be chosen without
 * the shop; HEALTH, AMMO, LIVES, ENEMIES, BOSSES, JUMP: mm6_cheats.c; SCREWS: mm6_shop.c */
enum { MM6_CHEAT_PLAYERS, MM6_CHEAT_HEALTH, MM6_CHEAT_AMMO, MM6_CHEAT_LIVES, MM6_CHEAT_SCREWS, MM6_CHEAT_ENEMIES, MM6_CHEAT_BOSSES, MM6_CHEAT_JUMP, MM6_CHEATS };
int mm6_save_cheat(int which, int on);
int mm6_save_intro_seen(void);           /* [INTRO] the remix's intro has played on this install */
void mm6_save_intro_mark(void);
void mm6_save_cover_grid(void);           /* MM6's SAVE / RETRY STAGE screen: no password grid on it (nothing to do: nothing happens) */
#endif

/* MM9's music and sound effects, played from the player's own rockman9.brsar (mm6_music9.c). */
#ifndef MM6_MUSIC9_H
#define MM6_MUSIC9_H
#include <stddef.h>
#include <stdint.h>
/* MM9's music ids */
enum { M9_GAMESTART = 0x01, M9_GETWEAPON = 0x04, M9_STAGECLEAR = 0x05, M9_GAMEOVER = 0x08, M9_SHOP = 0x09, M9_BOSS = 0x0A, M9_CONCRETEMAN = 0x0B };
/* MM9's sound effect ids (those used) */
enum { SE9_CURSOR = 0x00, SE9_SELECT = 0x01, SE9_ERROR = 0x02, SE9_BUY = 0x09, SE9_CANCEL = 0x0A, SE9_GET_SCREW = 0x0B, SE9_EXPLOSION = 0x13,
       SE9_HIT = 0x14, SE9_CONGEAL = 0x15, SE9_CEMENT_SHOT = 0x2E, SE9_BLOCK_UP = 0x38, SE9_BLOCK_DOWN = 0x39, SE9_REFLECT = 0x3E,
       SE9_CANNON = 0x3F, SE9_LANDING = 0x41, SE9_ELEPHANT = 0x46, SE9_BIRD = 0x49, SE9_FOE_CEMENT = 0x56, SE9_BODY = 0x57 };
int mm6_music9_load(const char *dir);                   /* the folder with rockman9.brsar; 1 = usable */
int mm6_music9_ready(void);
int mm6_music9_sfx(int id);                             /* 0 = no MM9 sounds: the caller plays its MM6 one */
/* mm6_music.c only */
void mm6_music9_start(int song);
void mm6_music9_stop(void);
void mm6_music9_pause(int on);
void mm6_music9_fade(void);
int mm6_music9_song(void);                              /* the song on, -1 none */
uint8_t mm6_music9_channels(void);                      /* NES channels MM9 effects hold: bit 0 pulse 1, 1 pulse 2, 2 triangle, 3 noise */
void mm6_music9_frame(uint8_t audible);                 /* same bits: the music channels no MM6 effect holds */
void mm6_music9_mix(int16_t *samples, size_t count);
void mm6_music9_register(void);
#endif

/* MM9's music and sound effects, played from the player's own rockman9.brsar (mm6_music9.c). */
#ifndef MM6_MUSIC9_H
#define MM6_MUSIC9_H
#include <stddef.h>
#include <stdint.h>
/* MM9's music ids */
enum { M9_STAGESELECT = 0x00, M9_GAMESTART = 0x01, M9_GETWEAPON = 0x04, M9_STAGECLEAR = 0x05, M9_PASSWORD = 0x07, M9_GAMEOVER = 0x08, M9_SHOP = 0x09, M9_BOSS = 0x0A, M9_CONCRETEMAN = 0x0B,
       M9_SPLASHWOMAN = 0x0C, M9_GALAXYMAN = 0x0D, M9_PLUGMAN = 0x0E, M9_HORNETMAN = 0x14, M9_MAGMAMAN = 0x15, M9_TORNADOMAN = 0x16, M9_JEWELMAN = 0x17,
       M9_WILY1 = 0x11, M9_WILY2 = 0x02, M9_WILY3 = 0x12, M9_WILY4 = 0x13, M9_LASTBOSS = 0x19, M9_SPECIAL = 0x1C, M9_ENDLESS = 0x1B,
       M9_WILYMAP = 0x06, M9_STAFFROLL = 0x1A, M9_EPILOGUE = 0x1D, M9_WILYBEGS = 0x1E };
/* MM9's sound effect ids (those used) */
enum { SE9_CURSOR = 0x00, SE9_SELECT = 0x01, SE9_ERROR = 0x02, SE9_BUY = 0x09, SE9_CANCEL = 0x0A, SE9_GET_SCREW = 0x0B, SE9_EXPLOSION = 0x13,
       SE9_HIT = 0x14, SE9_CONGEAL = 0x15, SE9_CEMENT_SHOT = 0x2E, SE9_BLOCK_UP = 0x38, SE9_BLOCK_DOWN = 0x39, SE9_REFLECT = 0x3E,
       SE9_CANNON = 0x3F, SE9_LANDING = 0x41, SE9_ELEPHANT = 0x46, SE9_BIRD = 0x49, SE9_FOE_CEMENT = 0x56, SE9_BODY = 0x57,
       SE9_SHUTTER = 0x05, SE9_IN_WATER = 0x10, SE9_COLLAPSE = 0x1C, SE9_APPEAR_BLOCK = 0x34, SE9_WARP = 0x35, SE9_EXTEND = 0x36, SE9_SWING = 0x37,
       SE9_BLUES = 0x08, SE9_BLUES_CHARGE = 0x32, SE9_BLUES_SHOT = 0x33,   /* [PM] Proto Man's whistle, charge, full shot */
       SE9_THUNDER = 0x3A, SE9_LAVA = 0x3B, SE9_QUAKE = 0x45,
       SE9_CHARGE = 0x22, SE9_BAZOOKA = 0x26, SE9_HORNET = 0x27, SE9_JEWEL = 0x2A, SE9_TORNADO = 0x2B, SE9_TRIDENT = 0x2C, SE9_PLUG = 0x2D,
       SE9_PATH = 0x06, SE9_SAUCER = 0x07, SE9_WHISTLE = 0x08, SE9_BEAM_IN = 0x11, SE9_BEAM_OUT = 0x12, SE9_SHOCK = 0x18, SE9_SWITCH = 0x1B, SE9_ALARM = 0x1D, SE9_SHOT = 0x21 };
int mm6_music9_load(const char *dir);                   /* the folder with rockman9.brsar; 1 = usable */
int mm6_music9_ready(void);
int mm6_music9_sfx(int id);                             /* 0 = no MM9 sounds: the caller plays its MM6 one */
int mm6_music9_sfx_on(int id);                          /* it is playing */
void mm6_music9_sfx_stop(int id);
/* mm6_music.c only */
void mm6_music9_start(int song);
void mm6_music9_stop(void);
void mm6_music9_pause(int on);
void mm6_music9_fade(void);
void mm6_music9_fade_frames(int frames);                /* [T9] a fade-out over that many frames (MM9's story) */
int mm6_music9_song(void);                              /* the song on, -1 none */
int mm6_music9_song_over(void);                        /* [T10] none, or it has played to its end */
uint8_t mm6_music9_channels(void);                      /* NES channels MM9 effects hold: bit 0 pulse 1, 1 pulse 2, 2 triangle, 3 noise */
void mm6_music9_frame(uint8_t audible);                 /* same bits: the music channels no MM6 effect holds */
void mm6_music9_mix(int16_t *samples, size_t count);
void mm6_music9_register(void);
#endif

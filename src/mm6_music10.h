/* [MM10] MM10's music and sound effects, played from the player's own rockman10.brsar: mm6_music9.c built again
 * (mm6_music10.c). Same calls as mm6_music9.h, named mm6_music10_*. */
#ifndef MM6_MUSIC10_H
#define MM6_MUSIC10_H
#include <stddef.h>
#include <stdint.h>
/* MM10's songs: their sound numbers in the archive (SEQ_R10_* by its own names) */
enum { M10_MENU = 210, M10_STAGESELECT = 211, M10_GAMESTART = 212, M10_STAGECLEAR = 213, M10_GETWEAPON = 214, M10_GAMEOVER = 215,
       M10_BLADEMAN = 216, M10_PUMPMAN = 217, M10_CHILLMAN = 218, M10_COMMANDOMAN = 219, M10_SHEEPMAN = 220, M10_STRIKEMAN = 221,
       M10_NITROMAN = 222, M10_SOLARMAN = 223, M10_BOSS = 224, M10_TITLE = 225, M10_WILY1_1 = 226, M10_WILY1_2 = 227, M10_WILY2 = 228,
       M10_WILY3 = 229, M10_WILY4 = 230, M10_WILY5 = 231, M10_WILYBOSS = 232, M10_SHOP = 233, M10_SHOP_PROTO = 234, M10_SHOP_BASS = 235,
       M10_ENDLESS = 236, M10_SPECIAL1 = 237, M10_SPECIAL2 = 238, M10_SPECIAL3 = 239, M10_WILYMACHINE = 240, M10_WILYCAPSULE = 241,
       M10_WILYCASTLE_S = 249, M10_WILYCASTLE_L = 250, M10_ENDING = 251, M10_STAFFROLL = 252, M10_CHALLENGE = 253, M10_ALLSTAGECLEAR = 254 };
#define M10_FIRST_SONG 210
#define M10_LAST_SONG 254
/* MM10's effect ids (its table $802E77E0; the names are the archive's sounds) */
enum { SE10_BUSTER = 0x00, SE10_LANDING = 0x01, SE10_T_BLADE = 0x02, SE10_OUT = 0x1A, SE10_DAMAGE = 0x1B, SE10_APPEAR = 0x1D, SE10_EXIT = 0x1E,
       SE10_EXPLOSION = 0x1F, SE10_HIT = 0x20, SE10_ENERGY = 0x23, SE10_RECOVERY = 0x27, SE10_CURSOR = 0x2E, SE10_SELECT = 0x2F,
       SE10_WEAPON_MENU = 0x30, SE10_ERROR = 0x31, SE10_GET_ITEM = 0x32, SE10_SHUTTER = 0x33, SE10_GAGE = 0x34, SE10_GET_SCREW = 0x39,
       SE10_CHECKPOINT = 0x3C, SE10_EM_SHOT = 0x3D, SE10_REFLECT = 0x3E, SE10_EM_T_BLADE = 0x3F, SE10_EM_AXE = 0x4C, SE10_EM_WALLLAND = 0x4E,
       SE10_EM_CANNON = 0x4F, SE10_EM_SPRINGER = 0x64, SE10_EM_LAND_S = 0x65, SE10_EM_LAND_L = 0x66, SE10_EM_SHUTTER = 0xAC,
       SE10_SEESAW = 0xB2, SE10_SIGNAL = 0xB3, SE10_SEESAW_BACK = 0xB4, SE10_EM_COLLAPSE = 0xA7, SE10_WAVE = 0xBA,
       SE10_EM_BOMB_LAND = 0x68, SE10_STORM = 0xB7, SE10_STORM_END = 0xB8, SE10_STORM_LOOP = 0xBF,
       SE10_EM_PITCH = 0x63, SE10_EM_SUN = 0x69, SE10_EM_SPLIT = 0x6A, SE10_EM_BOUNCE = 0x6C, SE10_EM_MISSILE = 0xA5, SE10_EM_FLAME = 0xBB,
       SE10_EM_CHICK = 0x5D, SE10_EM_THROW = 0x67, SE10_ICE_CRACK = 0xB5, SE10_ICE_BREAK = 0xB6,
       SE10_BOMB = 0x2D, SE10_CAR_HORN = 0xB0, SE10_COUNT = 0xC0,
       SE10_CYBER = 0xB9, SE10_BOONE = 0xAF, SE10_RUNNER = 0xBE, SE10_EM_WAVE = 0x61, SE10_EM_RIDE = 0x62, SE10_EM_PARTS = 0x5C, SE10_EM_POINTER = 0x5F,
       SE10_EM_WINDOW = 0x60, SE10_EM_W_CUTTER = 0x49, SE10_EM_BIKE = 0x54, SE10_EM_BIKE_BRAKE = 0x55, SE10_EM_W_CUTTER_ROLL = 0x56, SE10_EM_W_SHIELD_OP = 0x40, SE10_EM_W_SHIELD_ST = 0x41,
       SE10_EM_ATTACKER = 0x48, SE10_EM_B_THROW = 0x52, SE10_EM_BOUND = 0x53, SE10_EM_STRIKE_SPIN = 0xA1, SE10_EM_GROGGY = 0xA2, SE10_COM_BURST = 0x44, SE10_COM_TURN = 0x45,
       SE10_COM_FIRE = 0x4D, SE10_COM_LAND = 0x58, SE10_COM_FLAME = 0x9E, SE10_EM_WOOL = 0x46, SE10_EM_WOOL_ELEC = 0x47, SE10_EM_ELECBALL = 0x50, SE10_EM_DISCHARGE = 0x51,
       SE10_EM_ICE_BREAK = 0x21, SE10_FREEZE = 0x29, SE10_EM_ICE_THROW = 0x42, SE10_EM_ICE_STICK = 0x43, SE10_EM_ICE_HIGH = 0xA3, SE10_EM_SOLAR = 0x57, SE10_EM_BLAZE = 0x4A,
       SE10_EM_BLAZE_LAND = 0x4B, SE10_EM_BLAZE_S = 0x9A, SE10_EM_BLAZE_L = 0x9B, SE10_EM_BLAZE_LAND_S = 0x9C, SE10_EM_BLAZE_LAND_L = 0x9D, SE10_EM_BLAZE_UP = 0xAD, SE10_EM_PUMPSLUGGER = 0xA0,
       SE10_W_SHIELD = 0x03, SE10_W_SHIELD_THROW = 0x04, SE10_C_SPIKE = 0x05, SE10_C_SPIKE_STICK = 0x06, SE10_C_BOMB_BLAST = 0x07, SE10_C_BOMB_TURN = 0x08, SE10_T_WOOL = 0x09,
       SE10_T_WOOL_BOLT = 0x0A, SE10_R_STRIKER = 0x0B, SE10_W_CUTTER = 0x0C, SE10_S_BLAZE = 0x0D, SE10_S_BLAZE_SPLIT = 0x0E, SE10_C_BOMB = 0x16, SE10_W_CUTTER_LAND = 0x17,
       SE10_EM_W2_BUBBLE = 0x7E, SE10_EM_W2_SIGN = 0x7F, SE10_EM_W2_CLAW = 0x80, SE10_EM_W2_BREAK = 0xAE, SE10_EM_CAPSULE_LAUGH = 0x25, SE10_EM_CAPSULE_BALLS = 0x8D, SE10_EM_CAPSULE_SHOT = 0x8E,
       SE10_EM_CAPSULE_LARGE = 0x8F, SE10_EM_CAPSULE_DROP = 0x90, SE10_BD_BEAM = 0x81, SE10_BD_SHOT = 0x82, SE10_BD_BREAK = 0x83, SE10_BD_WHOLE = 0xA8, SE10_BD_THROW = 0xA9,
       SE10_EM_TORPEDO = 0x91, SE10_EM_BULB = 0x92, SE10_EM_BULB_OPEN = 0x93, SE10_EM_AIMBALL = 0x94, SE10_EM_ELEC_MAKE = 0x95, SE10_EM_ELEC_FLY = 0x96, SE10_EM_ELEC_WALL = 0x97,
       SE10_EM_TORPEDO_L = 0xAB };
int mm6_music10_load(const char *dir);                  /* the folder with rockman10.brsar; 1 = usable */
int mm6_music10_ready(void);
int mm6_music10_sfx(int id);                            /* 0 = no MM10 sounds */
int mm6_music10_sfx_on(int id);
void mm6_music10_sfx_stop(int id);
void mm6_music10_start(int song);
void mm6_music10_stop(void);
void mm6_music10_pause(int on);
void mm6_music10_fade(void);
void mm6_music10_fade_frames(int frames);
int mm6_music10_song(void);                             /* the song on (its sound number), -1 none */
int mm6_music10_song_over(void);                        /* [T10] none, or it has played to its end */
uint8_t mm6_music10_channels(void);                     /* always 0: MM10's effects silence nothing */
void mm6_music10_frame(uint8_t audible);
void mm6_music10_mix(int16_t *samples, size_t count);
void mm6_music10_register(void);
#endif

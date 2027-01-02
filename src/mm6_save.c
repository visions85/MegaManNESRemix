/* Progress saves (replace MM6's passwords, which are gone; mm6_save.h).
 *
 * MM6's whole password is 5 bytes of RAM: $0692-$0695 (Robot Masters beaten,
 * Beat parts, the Energy Balancer: the bits 3F:F3CC decodes) and $0696 (the
 * password variant). A save holds those, the E-tank count $06A1 (which a
 * password cannot keep) and the crossover bosses beaten (mm6_bosses.c, which
 * also gives the MM2 weapons): MM2 bits 0-7, MM3 bits 8-15, MM4 bits 16-23,
 * MM5 bits 24-31, MM1 bits 32-37, the MM5 Beat letter plates picked up and
 * MM1's Magnet Beam (mm6_weapons.c).
 *
 *   3F:F2B4  the password screen (after a boss, after a game over): write the save
 *   3E:CEB3  the title menu, every frame: NEW GAME, or CONTINUE over NEW GAME when a save exists; OPTIONS last
 *   3E:CEB9  the title menu's input, every frame: its cursor, and the OPTIONS screen (mm6_options.c)
 *   3F:F2C2  password entry (the title's CONTINUE): load the save instead; never the stock entry
 *   3F:F473  the password's dots (after a boss, after a game over): none, and the grid drawn over
 *   3E:CD24  new game set-up (after the title): GAME START clears the MM2 progress
 *   3E:CD41  first stage select after a load: the E-tanks back ($CD3A cleared them)
 *
 * File: "MM6X", 1 version byte, the 13 bytes (5 password, E-tanks, the 32-bit
 * beaten mask low byte first, the MM5 letters, W-tanks, M-tanks), a checksum byte.
 * Written atomically. Tanks of each kind load clamped to 9 (was 4 until 2026-12-21; the user raised every tank limit).
 * Version 7 then adds the placed tanks collected (mm6_tanks.c): a count byte
 * and that many 16-bit keys, low byte first, before the checksum.
 * Version 8 inserts the MM1 byte after the M-tanks (file byte 18, before the
 * count): bits 0-5 MM1 bosses 32-37 beaten, bit 7 the Magnet Beam picked up.
 * Version 9 inserts the Wily byte after it (file byte 19, mm6_wily2.c): bits 0-2 the MM2 Wily
 * stage reached (0-5), bit 7 the castle cleared.
 * Version 10 adds two bytes after it (file bytes 20-21): the Wily 5 capsules done (mm6_wily2.c's hub
 * mask) and the MM6 fortress stage reached ($51 8-15 or 0, mm6_exit.c), kept for EXIT STAGE.
 * Version 11 adds four bytes after them (file bytes 22-25): MM6 Wily 3's capsules done as left by EXIT STAGE
 * ($0348-$034B, mm6_exit.c).
 * [S3] Version 12 adds three bytes after them (file bytes 26-28, mm6_wily3.c): MM3's endgame bosses beaten
 * (bits 0-3 the Doc stages 44-47, bit 4 Break Man 48: mm6_bosses.c bits 44-48), MM3's Wily stage reached
 * (bits 0-2, 0-5) with bit 7 the castle cleared, Wily 4's refights done.
 * [S4] Version 13 adds three bytes after them (file bytes 29-31, mm6_wily4.c): MM4's castle stages cleared
 * (its $AA: Cossack 1-4 bits 0-3, Wily 1-4 bits 4-7), the castle flags (bits 0-2 the stage reached 0-7,
 * bit 6 the centre's reveal seen, bit 7 the castle cleared), MM4 Wily 3's refights done.
 * [S1] Version 14 adds one byte after them (file byte 32, mm6_wily1.c): MM1's Wily stage reached (bits 0-1,
 * Wily 1-4) with bit 7 the castle cleared.
 * [HUB] Version 15 adds seven bytes after it (file bytes 33-39, mm6_hub.c): the rematch room's won capsules
 * (46 bits, low byte first) and its flags (bit 0 cleared).
 * [S5] Version 16 adds three bytes after them (file bytes 40-42, mm6_wily5.c): MM5's castle stages cleared (its
 * $6F: Dark Man 1-4 bits 0-3, Wily 1-4 bits 4-7), the castle flags (bits 0-2 the stage reached 0-7, bit 6 the
 * centre flash seen, bit 7 the castle cleared) and Wily 3's refights won (its $6B; kept through game over).
 * [MM9] Version 17 adds eight bytes after them (file bytes 43-50, mm6_shop.c): screws (2, low byte first), Eddie
 * calls, Beat calls, guard power ups, shock guards, looks (bit 0 Roll's costume, bit 1 no helmet), 0.
 * [MM9] Version 18 adds three bytes after them (file bytes 51-53, mm6_wily9.c): castle stages cleared, flags, rematches won.
 * [MM9] Version 19 adds six after them (file bytes 54-59): for Hero, then Superhero Mode: the eight bosses beaten (bits as
 * byte 50, which is the normal version's), castle stages cleared with the flags in bits 4-5 and 7 (stage reached, cleared), rematches won.
 * [MM9] Version 20 adds one after them (file byte 60): bit 0 Fake Man beaten (the special stage); [MM10] bits 1-3 its special stages' bosses (older files: 0).
 * Save slots: three files, slot 1 the base name (the single save from before slots), slots 2 and 3 with
 * "-2" / "-3" before ".progress". The title's CONTINUE (shown when any slot holds a save) and NEW GAME open
 * mm6_options.c's slot screen: each slot's bosses beaten (of all) or EMPTY; CONTINUE starts on the newest
 * save and skips empty slots, NEW GAME on the first empty slot and asks before overwriting a used one.
 * [PSEL] After the slot MM10's PLAYER SELECT asks who plays (mm6_psel.c); BACK there: the slots again.
 * Headless runs (QA routes) skip both and use slot MM6_SLOT (default 1); MM6_SLOT_SCREEN=1 shows them.
 * Older files still load: version 1 (one mask byte: MM2 bosses only),
 * version 2 (two mask bytes: MM2 + MM3), version 3 (three: + MM4) and
 * version 4 (four, no letters), version 5 (no W / M tanks), version 6 (no collected tanks),
 * version 7 (no MM1 byte), version 8 (no Wily byte), version 9 (no hub / fortress bytes), version 10 (no capsules),
 * version 11 (no MM3 endgame bytes), version 12 (no MM4 endgame bytes), version 13 (no MM1 Wily byte), version 14 (no rematch room bytes), version 15 (no MM5 endgame bytes), version 16 (no shop bytes),
 * version 17 (no MM9 castle bytes), version 18 (no Hero / Superhero bytes), version 19 (no special stage byte), version 20 (no Endless Attack record),
 * version 21 (no character bytes), version 24 (no third character), version 31 (no MM7), version 32 (no castle in it), version 33 (no MM7 in the rematch room and Endless), version 34 (no RUSH plates), version 35 (one version of MM2's stages), version 36 (MM7's and MM10's Robot Masters beaten by anyone).
 * [PM] Version 22 adds 52 bytes after them (file bytes 64-115, mm6_char.c): bit 0 Proto Man plays, then the other character's clears.
 * [E10] Version 27 adds nine before the collected tanks (file bytes 178-186): MM10's Endless Attack record, then the other two characters'. From it on MM9's (61-63) is the character's too.
 * [MM10] Version 23 adds one after them (file byte 116): MM10's weapons won (mm6_weapons_mm10: bit 0 Triple Blade).
 * [MM10] Version 24 adds six after it (file bytes 117-122, mm6_wily10.c): its castle's stages cleared, flags, rematches won, then the other character's.
 * [MM10] Version 30 adds six after Super Endless's (file bytes 251-256, mm6_hub.c): the rematches won against MM10's Robot Masters
 * (bits 0-7) and Enker, Punk and Ballade (8-10), then the other two characters'.
 * [MM7] Version 32 adds one after WILY'S MEGALOPOLIS (file byte 392): MM7's bosses beaten and weapons won (mm6_weapons_mm7: bit 0 Burst Man).
 * [MM7] Version 33 adds nine after it (file bytes 393-401, mm6_wily7.c): its castle's stages cleared, flags, rematches won, then the other two characters'.
 * [MM7] Version 34 adds twelve after them (file bytes 402-413): the rematches won against its Robot Masters (mm6_hub.c: bit 0 Burst Man), the other two
 * characters'; the records in its Endless (mm6_endnes.c), Mega Man's, Proto Man's, Bass's.
 * [MM7] Version 35 adds one after them (file byte 414): its letter plates R, U, S, H (bits 0-3), every character's.
 * [M2] Version 36 adds six after it (file bytes 415-420): MM2's stages completed in Normal and in Difficult (bit 0 Heat Man), then the other two characters'.
 * In older ones what is beaten is Normal's.
 * [ZERO] Version 38 adds ZERO_BYTES at file byte 427: the third other character's (Zero's in a save from before: nothing), then Zero's own records of the Endless modes, Super Endless and the Megalopolis.
 * [MM7] [MM10] Version 37 adds six after them (file bytes 421-426): the Robot Masters of MM7 and of MM10 beaten by who plays (by stage slot), then by the other two. Older ones have
 * only the weapons won (392, 116), by whomever: mm6_char_old_clears.
 * [MG] Version 31 adds 135 after them (file bytes 257-391, mm6_megal.c): WILY'S MEGALOPOLIS, for each character and each difficulty 15:
 * stages won, lives, the order's seed (3), deaths (2), game overs, seconds (3); the most stages won, the fastest clear in seconds (3). */
#include "mm6_words.h"
#include "mm6_jukebox.h"
#include "mm6_upscreen.h"
#include "mm6_post.h"
#include "mm6_stats.h"
#include "mm6_wget.h"
#include "mm6_hud.h"
#include "mm6_sellook.h"
#include "mm6_end9.h"
#include "mm6_end10.h"
#include "mm6_endnes.h"
#include "mm6_endsup.h"
#include "mm6_megal.h"   /* [MG] */
#include "mm6_char.h"
#include "mm6_wily9.h"   /* [MM9] */
#include "mm6_wily10.h"  /* [MM10] */
#include "mm6_wily7.h"   /* [MM7] */
#include "mm6_wily5.h"   /* [S5] */
#include "mm6_hub.h"   /* [HUB] */
#include "mm6_wheel.h"
#include "mm6_save.h"
#include "mm6_lang.h"
#include "mm6_net.h"
#include "mm6_options.h"
#include "mm6_bass.h"
#include "mm6_psel.h"
#include "mm6_bosses.h"
#include "mm6_weapons.h"
#include "mm6_menu_theme.h"
#include "mm6_tanks.h"
#include "mm6_shop.h"
#include "mm6_wily2.h"
#include "mm6_wily3.h"
#include "mm6_wily4.h"
#include "mm6_wily1.h"
#include "mm6_crossover.h"
#include "mm6_exit.h"
#include "mm6_retry.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "cyc_ring.h"   /* cyc_ring_frame */
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include "recomp_persistence/atomic_file.h"
#include "mm6_keep.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#define save_mkdir(p) _mkdir(p)
#else
#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>
#define save_mkdir(p) mkdir((p), 0755)
#endif

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

enum { ZERO_BYTES = MM6_CHAR_SAVE_4 + MM6_ENDNES_ZERO + 3 + MM6_MEGAL_ZERO };   /* [ZERO] version 38 */
enum { SAVE_BYTES = 422 + ZERO_BYTES, FILE_MAX = 4 + 1 + SAVE_BYTES + 1 + 2 * MM6_TANKS_GOT_MAX + 1, VERSION = 38 };
/* the collected-tank count's file byte (versions 7-21) */
static int got_at(int v) { return v > 37 ? 427 + ZERO_BYTES : v > 36 ? 427 : v > 35 ? 421 : v > 34 ? 415 : v > 33 ? 414 : v > 32 ? 402 : v > 31 ? 393 : v > 30 ? 392 : v > 29 ? 257 : v > 28 ? 251 : v > 27 ? 241 : v > 26 ? 187 : v > 25 ? 178 : v > 24 ? 177 : v > 23 ? 123 : v > 22 ? 117 : v > 21 ? 116 : v > 20 ? 64 : v > 19 ? 61 : v > 18 ? 60 : v > 17 ? 54 : v > 16 ? 51 : v > 15 ? 43 : v > 14 ? 40 : v > 13 ? 33 : v > 12 ? 32 : v > 11 ? 29 : v > 10 ? 26 : v > 9 ? 22 : v > 8 ? 20 : v > 7 ? 19 : 18; }
/* file size of version v (1-11): the mask has v bytes (1-4), version 5 adds the letters, 6 the W / M tanks,
 * 7 the collected tanks (got = their count), 8 the MM1 byte, 9 the Wily byte, 10 the hub and fortress bytes,
 * 11 MM6 Wily 3's capsules (4 bytes), 12-14 the MM3 / MM4 / MM1 endgames, 15 the rematch room (7 bytes), 16 [S5] MM5's endgame (3), 17 [MM9] the shop (8), 18 [MM9] its castle (3), 19 [MM9] Hero / Superhero (6), 20 [MM9] the special stage (1), 21 [E9] the Endless Attack record (3), 22 [PM] the character and the other one's clears (52), 23 [MM10] its weapons (1), 24 [MM10] its castle (6), 29 [ES] Super Endless and MM6 completed (10), 30 [MM10] MM10's in the rematch room (6), 31 [MG] the Megalopolis (135) */
static size_t file_bytes(int v, int got)
{
    return (size_t)(4 + 1 + 6 + (v > 37 ? 416 + ZERO_BYTES : v > 36 ? 416 : v > 35 ? 410 : v > 34 ? 404 : v > 33 ? 403 : v > 32 ? 391 : v > 31 ? 382 : v > 30 ? 381 : v > 29 ? 246 : v > 28 ? 240 : v > 27 ? 230 : v > 26 ? 176 : v > 25 ? 167 : v > 24 ? 166 : v > 23 ? 112 : v > 22 ? 106 : v > 21 ? 105 : v > 20 ? 53 : v > 19 ? 50 : v > 18 ? 49 : v > 17 ? 43 : v > 16 ? 40 : v > 15 ? 32 : v > 14 ? 29 : v > 13 ? 22 : v > 12 ? 21 : v > 11 ? 18 : v > 10 ? 15 : v > 9 ? 11 : v > 8 ? 9 : v > 7 ? 8 : v > 5 ? 7 : v > 4 ? 5 : v) + (v > 6 ? 1 + 2 * got : 0) + 1);
}
static char s_path[1024];
static int s_explicit, s_on;
static int s_file_version;   /* of the save read last */
static int s_slot = 1;   /* the save slot in play (1-3): chosen on the title's slot screen */
static uint8_t s_pending, s_etanks, s_wtanks, s_mtanks;   /* a save was loaded: tanks wait for CD41 */

int mm6_save_set_path(const char *path)
{
    if (!path || !path[0] || strlen(path) >= sizeof s_path) return 0;
    snprintf(s_path, sizeof s_path, "%s", path);
    s_explicit = 1;
    return 1;
}
/* <executable dir>/saves/mega-man-nes-remix.progress, as the runner's
 * cartridge saves (cyc_save.inc). Headless runs only use --progress-file. */
static const char *base_path(void)
{
    if (s_explicit) return s_path;
    if (cyc_mod_headless()) return NULL;
    if (s_path[0]) return s_path;
    char dir[900] = ".";
#ifdef _WIN32
    DWORD n = GetModuleFileNameA(NULL, dir, sizeof dir);
    if (n == 0 || n >= sizeof dir) strcpy(dir, ".");
#else
    const char *image = getenv("APPIMAGE");
    if (image && image[0] == '/' && strlen(image) < sizeof dir) snprintf(dir, sizeof dir, "%s", image);
    else {
        ssize_t n = readlink("/proc/self/exe", dir, sizeof dir - 1);
        if (n > 0) dir[n] = 0; else strcpy(dir, ".");
    }
#endif
    char *cut = strrchr(dir, '/'), *bcut = strrchr(dir, '\\');
    if (bcut > cut) cut = bcut;
    if (cut) *cut = 0;
    char saves[960];
    snprintf(saves, sizeof saves, "%s/saves", dir);
    save_mkdir(saves);
    snprintf(s_path, sizeof s_path, "%s/mega-man-nes-remix.progress", saves);
    char old[1000];   /* the file's name before the rename: adopt it once */
    snprintf(old, sizeof old, "%s/mega-man-6-crossover.progress", saves);
    FILE *f = fopen(s_path, "rb");
    if (f) fclose(f); else rename(old, s_path);
    return s_path;
}
/* Slot n's file: slot 1 is the base path (the one save before slots), slot 2 / 3 add "-2" / "-3"
 * before ".progress" (or at the end of a --progress-file name without it). */
static const char *slot_path(int n)
{
    static char out[1100];
    const char *p = base_path();
    if (!p || n <= 1) return p;
    size_t len = strlen(p);
    const char *ext = ".progress";
    if (len > strlen(ext) && !strcmp(p + len - strlen(ext), ext))
        snprintf(out, sizeof out, "%.*s-%d%s", (int)(len - strlen(ext)), p, n, ext);
    else snprintf(out, sizeof out, "%s-%d", p, n);
    return out;
}
static const char *path(void) { return slot_path(s_slot); }
/* [NET] An online match plays on the host's saves: the three slots' files as they were at its start, and what the match
 * writes into them (savestate record "mm6.save.room": a frame played again must find them as they were). The guest's
 * own files are neither read nor written; the host's own get a slot once it has stood for ROOM_SETTLE frames, so that a
 * save from a frame that is then undone never reaches the disk. */
enum { ROOM_SETTLE = 90 };
static struct { uint8_t on, newest; uint16_t len[MM6_SAVE_SLOTS]; uint8_t slot[MM6_SAVE_SLOTS][FILE_MAX]; } s_room;
static struct { int host; struct { uint32_t at; uint16_t len, disk_len; uint8_t now[FILE_MAX], disk[FILE_MAX]; } f[MM6_SAVE_SLOTS]; } s_room_disk;   /* (this computer's own) */
int mm6_save_guest(void) { return s_room.on && !s_room_disk.host; }
const char *mm6_save_slot_path(int slot) { return slot_path(slot); }
int mm6_save_slot(void) { return s_slot; }
static uint8_t s_players;    /* [PSEL] the characters unlocked in any slot so far: bit n (Mega Man's is not needed) */
static uint8_t s_cheat[MM6_CHEATS];   /* OPTIONS' CHEATS */
static const char *const k_cheat[MM6_CHEATS] = {"cheat-players", "cheat-health", "cheat-ammo", "cheat-lives", "cheat-screws", "cheat-enemies", "cheat-bosses", "cheat-moon-jump"};   /* (in the settings file) */
int mm6_save_cheat(int which, int on)
{
    static int qa = -1;                                    /* QA, and the replay of a report made with them: MM6_CHEATS=6 (1 << which) */
    if (qa < 0) qa = getenv("MM6_CHEATS") ? atoi(getenv("MM6_CHEATS")) : 0;
    if (on >= 0) s_cheat[which] = on != 0;
    return (s_cheat[which] || qa >> which & 1) && !s_room.on;                   /* (online the host's saves decide: both computers must agree) */
}
/* settings of the remix's own that hold for every slot ("weapon-sort 1", "players 3"), beside the save */
static const char *settings_path(void)
{
    static char out[1100];
    const char *p = base_path();
    if (!p) return NULL;
    snprintf(out, sizeof out, "%s.settings", p);
    return out;
}
static int s_room_sort = -1;                            /* [NET] online: the host's weapon order, whatever this computer's settings say */
static int s_intro_seen;                               /* [INTRO] the remix's intro has played on this install */
void mm6_save_settings_load(void)
{
    const char *p = settings_path();
    FILE *f = p ? fopen(p, "r") : NULL;
    char line[80];
    int v, c[3];
    if (s_room_sort >= 0) mm6_weapons_menu_view(s_room_sort);
    mm6_jukebox_settings_begin();
    if (!f) return;
    while (fgets(line, sizeof line, f)) {
        if (sscanf(line, "weapon-sort %d", &v) == 1) { if (s_room_sort < 0) mm6_weapons_menu_view(v < 0 ? 0 : v); }
        else if (sscanf(line, "language %d", &v) == 1) mm6_lang_restore(v < 0 ? 0 : v, -1);
        else if (sscanf(line, "localization %d", &v) == 1) mm6_lang_restore(-1, v == 1);
        else if (sscanf(line, "meters-original %d", &v) == 1) mm6_hud_remix(v != 1);
        else if (sscanf(line, "weapon-get %d", &v) == 1) mm6_wget_choice(v < 0 ? 0 : v);
        else if (sscanf(line, "players %d", &v) == 1) s_players = (uint8_t)(v & 15);
        else if (sscanf(line, "cheat-%*s %d", &v) == 1) { for (int i = 0; i < MM6_CHEATS; ++i) if (!strncmp(line, k_cheat[i], strlen(k_cheat[i]))) s_cheat[i] = v != 0; }
        else if (sscanf(line, "retry-tip-seen %d", &v) == 1) mm6_retry_tip_seen(v != 0);
        else if (sscanf(line, "intro-seen %d", &v) == 1) { if (s_room_sort < 0) s_intro_seen = v != 0; }
        else if (sscanf(line, "menu-color %d %d %d %d", &v, &c[0], &c[1], &c[2]) == 4) {
            mm6_menu_theme.on = v != 0;
            for (int i = 0; i < 3; ++i) mm6_menu_theme.rgb[i] = (uint8_t)(c[i] < 0 ? 0 : c[i] > 255 ? 255 : c[i]);
        } else if (!mm6_wheel_settings_line(line)) mm6_jukebox_settings_line(line);
    }
    fclose(f);
}
void mm6_save_settings_store(void)
{
    const char *p = mm6_save_guest() ? NULL : settings_path();
    FILE *f = p ? fopen(p, "w") : NULL;
    if (!f) return;
    fprintf(f, "weapon-sort %d\n", mm6_weapons_menu_view(-1));
    fprintf(f, "menu-color %d %d %d %d\n", mm6_menu_theme.on, mm6_menu_theme.rgb[0], mm6_menu_theme.rgb[1], mm6_menu_theme.rgb[2]);
    if (mm6_lang_setting(-1)) fprintf(f, "language %d\n", mm6_lang_setting(-1));
    if (mm6_lang_rockman_setting(-1)) fputs("localization 1\n", f);
    if (!mm6_hud_remix(-1)) fputs("meters-original 1\n", f);
    if (mm6_wget_choice(-1)) fprintf(f, "weapon-get %d\n", mm6_wget_choice(-1));
    if (s_players > 1) fprintf(f, "players %d\n", s_players);
    for (int i = 0; i < MM6_CHEATS; ++i) if (s_cheat[i]) fprintf(f, "%s 1\n", k_cheat[i]);
    if (s_intro_seen) fprintf(f, "intro-seen 1\n");
    if (mm6_retry_tip_seen(-1)) fputs("retry-tip-seen 1\n", f);
    mm6_wheel_settings_write(f);
    mm6_jukebox_settings_write(f);
    fclose(f);
}
/* [LANG] the launcher's rows, before the game has read the file and maybe before there is one */
int mm6_save_setting(const char *key)
{
    const char *p = settings_path();
    FILE *f = p ? fopen(p, "r") : NULL;
    const size_t k = strlen(key);
    char line[80];
    int v = 0;
    if (!f) return 0;
    while (fgets(line, sizeof line, f)) if (!strncmp(line, key, k) && line[k] == ' ') v = atoi(line + k);
    fclose(f);
    return v;
}
void mm6_save_setting_put(const char *key, int value)
{
    const char *p = settings_path();
    if (!p) return;
    FILE *f = fopen(p, "rb");
    const size_t k = strlen(key);
    long size = 0;
    if (f) { fseek(f, 0, SEEK_END); size = ftell(f); rewind(f); }
    char *in = calloc(1, (size_t)(size > 0 ? size : 0) + 1), *out = calloc(1, (size_t)(size > 0 ? size : 0) + k + 32);
    if (in && out) {
        size_t n = 0;
        if (f && size > 0) in[fread(in, 1, (size_t)size, f)] = 0;
        for (const char *s = in; *s;) {
            const char *end = strchr(s, '\n');
            const size_t len = end ? (size_t)(end - s) + 1 : strlen(s);
            if (strncmp(s, key, k) || s[k] != ' ') { memcpy(out + n, s, len); n += len; }
            s += len;
        }
        if (n && out[n - 1] != '\n') out[n++] = '\n';
        if (value) n += (size_t)sprintf(out + n, "%s %d\n", key, value);
        if (f) { fclose(f); f = NULL; }
        if (!recomp_atomic_file_store(p, (const uint8_t *)out, n)) fprintf(stderr, "[save] cannot write %s\n", p);
    }
    if (f) fclose(f);
    free(in); free(out);
}
/* [INTRO] has the remix's intro played on this install? (mm6_title.c: the first launch always shows it) From the file, not
 * the variable: the title's game is picked at power-on, whether or not the settings are loaded yet */
int mm6_save_intro_seen(void)
{
    const char *p = settings_path();
    FILE *f = p ? fopen(p, "r") : NULL;
    char line[80];
    int v, seen = 0;
    if (s_room.on) { if (f) fclose(f); return s_intro_seen; }
    if (!f) return 0;
    while (fgets(line, sizeof line, f)) if (sscanf(line, "intro-seen %d", &v) == 1) seen = v != 0;
    fclose(f);
    return seen;
}
void mm6_save_intro_mark(void)
{
    if (s_intro_seen) return;
    s_intro_seen = 1;
    mm6_save_settings_store();
}
static uint8_t sum(const uint8_t *b, int n)
{
    uint8_t s = 0x5A;
    for (int i = 0; i < n; ++i) s = (uint8_t)((s << 1 | s >> 7) + b[i]);
    return s;
}
/* the save's SAVE_BYTES bytes into out (older versions: the missing ones 0); its collected tanks into got (if not NULL, MM6_TANKS_GOT_MAX keys), count in *ngot */
static int read_slot(int slot, uint8_t out[SAVE_BYTES], uint16_t *got, int *ngot)
{
    uint8_t b[FILE_MAX + 1];
    size_t n = 0;
    if (s_room.on) memcpy(b, s_room.slot[slot - 1], n = s_room.len[slot - 1]);
    else {
        const char *p = slot_path(slot);
        FILE *f = p ? fopen(p, "rb") : NULL;
        if (!f) return 0;
        n = fread(b, 1, sizeof b, f);
        fclose(f);
    }
    if (n < 5 || memcmp(b, "MM6X", 4) || b[4] < 1 || b[4] > VERSION) return 0;
    int count = 0, at = got_at(b[4]);
    if (b[4] > 6) {
        if (n <= (size_t)at || b[at] > MM6_TANKS_GOT_MAX) return 0;
        count = b[at];
    }
    size_t want = file_bytes(b[4], count);
    if (n != want || b[want - 1] != sum(b, (int)want - 1)) return 0;
    s_file_version = b[4];
    memset(out, 0, SAVE_BYTES);
    memcpy(out, b + 5, (b[4] > 6 ? (size_t)at : want - 1) - 5);
    if (got) for (int i = 0; i < count; ++i) got[i] = (uint16_t)(b[at + 1 + 2 * i] | b[at + 2 + 2 * i] << 8);
    if (ngot) *ngot = count;
    return 1;
}
static int read_save(uint8_t out[SAVE_BYTES], uint16_t *got, int *ngot) { return read_slot(s_slot, out, got, ngot); }
static int have_save(void)
{
    uint8_t b[SAVE_BYTES];
    for (int n = 1; n <= MM6_SAVE_SLOTS; ++n) if (read_slot(n, b, NULL, NULL)) return 1;
    return 0;
}
static uint8_t flip8(uint8_t v) { uint8_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint8_t)((v >> i & 1) << (7 - i)); return r; }
/* the slot screen's line for slot n: "EMPTY", or the Robot Masters beaten of all there are, counted as the rematch room does
 * (mm6_hub_total): MM6's 8 (from the password bytes as 3F:F4E7 reads them) and MM1-MM5's 38 (the crossover mask), 8 each of
 * MM7, MM9 and MM10 where their files are, and Fake Man, Enker, Punk and Ballade once beaten in their special stages (issue 104) */
static int slot_line(int n, char *out, size_t cap)
{
    uint8_t b[SAVE_BYTES];
    if (!read_slot(n, b, NULL, NULL)) { snprintf(out, cap, "EMPTY"); return 0; }
    static const uint8_t x[8] = {0, 1, 3, 2, 1, 0, 3, 2}, bit[8] = {1, 1, 1, 1, 2, 2, 2, 2};
    int count = 0, total = 46;
    for (int i = 0; i < 8; ++i) count += (b[x[i]] & bit[i]) != 0;
    const uint64_t mask = (uint64_t)b[6] | (uint64_t)b[7] << 8 | (uint64_t)b[8] << 16 | (uint64_t)b[9] << 24 | (uint64_t)(b[13] & 0x3F) << 32;
    for (int i = 0; i < 38; ++i) count += (int)(mask >> i & 1);
    const struct { int first; uint8_t won; } later[3] = {{MM6X_MM7_FIRST, s_file_version > 36 ? b[416] : b[387]}, {MM6X_MM9_FIRST, flip8(b[45] | b[49] | b[52])}, {MM6X_MM10_FIRST, s_file_version > 36 ? b[417] : b[111]}};
    for (int g = 0; g < 3; ++g)
        for (int i = 0; i < 8; ++i) if (mm6_crossover_stage_ready(later[g].first + i)) { ++total; count += later[g].won >> i & 1; }
    for (int i = 0; i < 4; ++i)                                             /* (b[55]: bit 0 Fake Man, 1-3 MM10's) */
        if (b[55] >> i & 1 && mm6_crossover_stage_ready(i ? MM6X_SPEC10_FIRST + i - 1 : MM6X_SPEC9)) { ++total; ++count; }
    snprintf(out, cap, "%d/%d BOSSES", count, total);
    return 1;
}
/* [PSEL] Mega Man, and who was bought in the shop or has played in any slot (user, 2026-12-23); kept in the settings, so a
 * slot begun anew takes nobody away. */
static int players_earned(void)
{
    uint8_t b[SAVE_BYTES];
    int m = s_players | 1 << MM6_CHAR_MEGA;
    for (int n = 1; n <= MM6_SAVE_SLOTS; ++n) {
        if (!read_slot(n, b, NULL, NULL)) continue;
        if (b[172] & MM6_SHOP_PROTO) m |= 1 << MM6_CHAR_PROTO;
        if (b[172] & MM6_SHOP_BASS) m |= 1 << MM6_CHAR_BASS;
        if (b[40] & 128) m |= 1 << MM6_CHAR_ZERO;           /* (the shop's third byte: mm6_shop_save) */
        if (b[59] == MM6_CHAR_ZERO) m |= 1 << MM6_CHAR_ZERO;
        m |= mm6_char_played(b + 59, b + 115, b + 118, b + 176, b + 391, b + 418, s_file_version < 27);
    }
    if (m != 1 && m != s_players) { s_players = (uint8_t)m; mm6_save_settings_store(); }
    return mm6_bass_ready() ? m : m & ~(1 << MM6_CHAR_BASS);
}
/* .. whom PLAYER SELECT offers: them, and everyone with the cheat or without the shop (MM9's files) */
static int players_open(void)
{
    const int all = 1 << MM6_CHAR_PROTO | (mm6_bass_ready() ? 1 << MM6_CHAR_BASS : 0) | 1 << MM6_CHAR_ZERO;
    return players_earned() | (mm6_save_cheat(MM6_CHEAT_PLAYERS, -1) || !mm6_shop_ready() ? all : 0);
}
#ifdef _WIN32
#define slot_mtime(p) 0
#else
static long slot_mtime(const char *p) { struct stat st; return p && !stat(p, &st) ? (long)st.st_mtime : 0; }
#endif
int mm6_save_newest(void)
{
    if (s_room.on) return s_room.newest;
    uint8_t b[SAVE_BYTES];
    long newest = -1;
    int slot = 1;
    for (int n = 1; n <= MM6_SAVE_SLOTS; ++n)
        if (read_slot(n, b, NULL, NULL) && slot_mtime(slot_path(n)) > newest) { newest = slot_mtime(slot_path(n)); slot = n; }
    return slot;
}
static void write_save(void)
{
    const char *p = s_room.on ? NULL : path();
    if (!p && !s_room.on) return;
    uint8_t b[FILE_MAX];
    uint16_t got[MM6_TANKS_GOT_MAX];
    int count = mm6_tanks_collected(got, MM6_TANKS_GOT_MAX);
    size_t len = file_bytes(VERSION, count);
    memcpy(b, "MM6X", 4);
    b[4] = VERSION;
    for (int i = 0; i < 5; ++i) b[5 + i] = R(0x0692 + i);
    b[10] = R(0x06A1);
    const uint64_t beaten = mm6_bosses_beaten();
    for (int i = 0; i < 4; ++i) b[11 + i] = (uint8_t)(beaten >> (8 * i));
    b[15] = (uint8_t)mm6_weapons_mm5_letters();
    b[16] = (uint8_t)mm6_tanks_w();
    b[17] = (uint8_t)mm6_tanks_m();
    b[18] = (uint8_t)((beaten >> 32 & 0x3F) | (mm6_weapons_mm1_magnet() ? 0x80 : 0));
    b[19] = mm6_wily2_progress();
    b[20] = mm6_wily2_hub_done();
    b[21] = mm6_exit_fortress();
    mm6_exit_caps(b + 22);
    b[26] = (uint8_t)(beaten >> MM6X_DOC3_FIRST & 0x1F);                    /* [S3] Docs, Break Man */
    b[27] = mm6_wily3_progress();
    b[28] = mm6_wily3_refights();
    b[29] = mm6_wily4_beaten(); b[30] = mm6_wily4_flags(); b[31] = mm6_wily4_refights();   /* [S4] */
    b[32] = mm6_wily1_progress();                                           /* [S1] */
    mm6_hub_save(b + 33);                                                   /* [HUB] version 15: won mask, flags */
    b[40] = mm6_wily5_beaten(); b[41] = mm6_wily5_flags(); b[42] = mm6_wily5_refights();   /* [S5] version 16 */
    mm6_shop_save(b + 43);                                                  /* [MM9] version 17 */
    b[50] = flip8((uint8_t)(mm6_bosses_clears9(0) | (mm6_weapons_mm9() & ~mm6_bosses_beaten9() & ~mm6_char_other_beaten9())));   /* [PM] (the other's own wins stay its) */   /* its spare byte: MM9's bosses, bit 0 Concrete Man .. 7 Magma Man */
    b[51] = mm6_wily9_beaten(0); b[52] = mm6_wily9_flags(0); b[53] = mm6_wily9_refights_of(0);   /* [MM9] version 18 */
    for (int m = 1; m < 3; ++m) {                                           /* [MM9] version 19 */
        uint8_t *q = b + 51 + 3 * m;
        q[0] = flip8(mm6_bosses_clears9(m));
        q[1] = (uint8_t)(mm6_wily9_beaten(m) | (mm6_wily9_flags(m) & 3) << 4 | (mm6_wily9_flags(m) & 0x80));
        q[2] = mm6_wily9_refights_of(m);
    }
    b[60] = (uint8_t)mm6_bosses_specials();                                 /* [MM9] version 20 */
    { const uint32_t n = mm6_end9_best(); b[61] = (uint8_t)n; b[62] = (uint8_t)(n >> 8); b[63] = (uint8_t)(n >> 16); }   /* [E9] version 21 */
    mm6_char_save(b + 64);                                                  /* [PM] version 22 */
    b[116] = (uint8_t)mm6_weapons_mm10();                                   /* [MM10] version 23 */
    b[117] = mm6_wily10_beaten(); b[118] = mm6_wily10_flags(); b[119] = mm6_wily10_refights(); mm6_char_save10(b + 120);   /* [MM10] version 24 */
    mm6_char_save3(b + 123);                                                /* [BASS] version 25: the third character */
    b[177] = (uint8_t)mm6_shop_owned();                                     /* version 26: what the shop sold for good */
    { const uint32_t n = mm6_end10_best(); b[178] = (uint8_t)n; b[179] = (uint8_t)(n >> 8); b[180] = (uint8_t)(n >> 16); mm6_char_save_e10(b + 181); }   /* [E10] version 27 */
    mm6_endnes_save(b + 187);                                               /* [EN] version 28: MM1-6's Endless */
    mm6_endsup_save(b + 241);                                               /* [ES] version 29: Super Endless, MM6 completed */
    mm6_hub_save10(b + 251); mm6_char_save_hub10(b + 253);                  /* [MM10] version 30: its bosses in the rematch room */
    mm6_megal_save(b + 257);                                                /* [MG] version 31 */
    b[392] = (uint8_t)mm6_weapons_mm7();                                    /* [MM7] version 32 */
    b[393] = mm6_wily7_beaten(); b[394] = mm6_wily7_flags(); b[395] = mm6_wily7_refights(); mm6_char_save7(b + 396);   /* [MM7] version 33: its castle */
    b[402] = (uint8_t)mm6_hub_won7(); mm6_char_save_hub7(b + 403); mm6_endnes_save7(b + 405);   /* [MM7] version 34 */
    b[414] = (uint8_t)mm6_weapons_mm7_plates();                             /* [MM7] version 35 */
    b[415] = mm6_bosses_clears2(0); b[416] = mm6_bosses_clears2(1); mm6_char_save_mm2(b + 417);   /* [M2] version 36 */
    b[421] = mm6_bosses_clears7(); b[422] = mm6_bosses_clears10(); mm6_char_save_710(b + 423);   /* [MM7] [MM10] version 37 */
    { uint8_t *q = b + 427; mm6_char_save4(q); q += MM6_CHAR_SAVE_4; mm6_endnes_save_zero(q); q += MM6_ENDNES_ZERO; mm6_endsup_save_zero(q); mm6_megal_save_zero(q + 3); }   /* [ZERO] version 38 */
    mm6_megal_real(b);                                                      /* (during a run: the castles as they were before it) */
    const int at = got_at(VERSION);
    b[at] = (uint8_t)count;
    for (int i = 0; i < count; ++i) { b[at + 1 + 2 * i] = (uint8_t)got[i]; b[at + 2 + 2 * i] = (uint8_t)(got[i] >> 8); }
    b[len - 1] = sum(b, (int)len - 1);
    if (s_room.on) {
        const int i = s_slot - 1;
        memset(s_room.slot[i], 0, FILE_MAX);
        memcpy(s_room.slot[i], b, len); s_room.len[i] = (uint16_t)len;
        s_room.newest = (uint8_t)s_slot;
    } else if (!recomp_atomic_file_store(p, b, len)) fprintf(stderr, "[save] cannot write %s\n", p);
    mm6_stats_saved(s_slot);                                                /* [ST] */
    if (mm6_wheel_unsaved()) mm6_save_settings_store();
}

/* [NET] the host's: "weapon order", whether the remix's intro was seen, the slot saved last, then each slot's length (16 bits, low first) and file */
int mm6_save_room_get(uint8_t *out, int cap)
{
    int n = 3;
    if (cap < 3 + MM6_SAVE_SLOTS * (2 + FILE_MAX)) return -1;
    out[0] = (uint8_t)mm6_weapons_menu_view(-1); out[1] = (uint8_t)(mm6_save_intro_seen() != 0); out[2] = (uint8_t)mm6_save_newest();
    for (int i = 1; i <= MM6_SAVE_SLOTS; ++i) {
        uint8_t b[SAVE_BYTES];
        size_t len = 0;
        FILE *f = read_slot(i, b, NULL, NULL) ? fopen(slot_path(i), "rb") : NULL;
        if (f) { len = fread(out + n + 2, 1, FILE_MAX, f); fclose(f); }
        out[n] = (uint8_t)len; out[n + 1] = (uint8_t)(len >> 8);
        n += 2 + (int)len;
    }
    return n;
}
int mm6_save_room_set(const uint8_t *in, int len, int host)
{
    int at = 3;
    mm6_save_room_end();
    if (len < 3 || in[2] < 1 || in[2] > MM6_SAVE_SLOTS) return 0;
    memset(&s_room, 0, sizeof s_room); memset(&s_room_disk, 0, sizeof s_room_disk);
    for (int i = 0; i < MM6_SAVE_SLOTS; ++i) {
        const int n = at + 2 <= len ? in[at] | in[at + 1] << 8 : -1;
        if (n < 0 || n > FILE_MAX || at + 2 + n > len) return 0;
        s_room.len[i] = (uint16_t)n;
        if (n) memcpy(s_room.slot[i], in + at + 2, (size_t)n);
        s_room_disk.f[i].len = s_room_disk.f[i].disk_len = (uint16_t)n;
        memcpy(s_room_disk.f[i].now, s_room.slot[i], FILE_MAX); memcpy(s_room_disk.f[i].disk, s_room.slot[i], FILE_MAX);
        at += 2 + n;
    }
    s_room_sort = in[0];
    s_intro_seen = in[1] != 0;
    s_room.newest = in[2]; s_room.on = 1; s_room_disk.host = host;
    return at == len;
}
static void room_store(int i)
{
    if (s_room_disk.f[i].len == s_room_disk.f[i].disk_len && !memcmp(s_room_disk.f[i].now, s_room_disk.f[i].disk, FILE_MAX)) return;
    const char *p = slot_path(i + 1);
    s_room_disk.f[i].disk_len = s_room_disk.f[i].len; memcpy(s_room_disk.f[i].disk, s_room_disk.f[i].now, FILE_MAX);
    if (p && s_room_disk.f[i].len && !recomp_atomic_file_store(p, s_room_disk.f[i].now, s_room_disk.f[i].len)) fprintf(stderr, "[save] cannot write %s\n", p);
}
void mm6_save_room_frame(void)
{
    if (!s_room.on || !s_room_disk.host || cyc_mod_isolated()) return;
    for (int i = 0; i < MM6_SAVE_SLOTS; ++i) {
        if (s_room_disk.f[i].len != s_room.len[i] || memcmp(s_room_disk.f[i].now, s_room.slot[i], FILE_MAX)) {
            s_room_disk.f[i].len = s_room.len[i]; memcpy(s_room_disk.f[i].now, s_room.slot[i], FILE_MAX);
            s_room_disk.f[i].at = (uint32_t)cyc_ring_frame;
        } else if ((uint32_t)cyc_ring_frame - s_room_disk.f[i].at >= ROOM_SETTLE) room_store(i);
    }
}
void mm6_save_room_end(void)
{
    if (!s_room.on) return;
    for (int i = 0; s_room_disk.host && i < MM6_SAVE_SLOTS; ++i) room_store(i);
    memset(&s_room, 0, sizeof s_room);
    s_intro_seen = 0; s_room_sort = -1;
    mm6_weapons_menu_view(0);
    mm6_save_settings_load();
}
static int room_get(uint8_t *out, int cap)
{
    if (!s_room.on) return 0;
    int n = 2 + (int)sizeof s_room.len;
    for (int i = 0; i < MM6_SAVE_SLOTS; ++i) n += s_room.len[i];
    if (cap < n) return -1;
    out[0] = 1; out[1] = s_room.newest;
    uint8_t *p = out + 2;
    for (int i = 0; i < MM6_SAVE_SLOTS; ++i) { *p++ = (uint8_t)s_room.len[i]; *p++ = (uint8_t)(s_room.len[i] >> 8); }
    for (int i = 0; i < MM6_SAVE_SLOTS; ++i) { memcpy(p, s_room.slot[i], s_room.len[i]); p += s_room.len[i]; }
    return n;
}
static int room_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len < 2 + 2 * MM6_SAVE_SLOTS || in[0] != 1 || in[1] < 1 || in[1] > MM6_SAVE_SLOTS) return 0;
    int n = 2 + 2 * MM6_SAVE_SLOTS;
    for (int i = 0; i < MM6_SAVE_SLOTS; ++i) {
        const int l = in[2 + 2 * i] | in[3 + 2 * i] << 8;
        if (l > FILE_MAX) return 0;
        n += l;
    }
    return n == len;
}
static int room_set(const uint8_t *in, int len)
{
    if (!room_valid(in, len)) return 0;
    if (!s_room.on || !len) return 1;                      /* (a state of a match, loaded without one: this computer's own saves) */
    s_room.newest = in[1];
    const uint8_t *p = in + 2 + 2 * MM6_SAVE_SLOTS;
    for (int i = 0; i < MM6_SAVE_SLOTS; ++i) {
        s_room.len[i] = (uint16_t)(in[2 + 2 * i] | in[3 + 2 * i] << 8);
        memset(s_room.slot[i], 0, FILE_MAX);
        memcpy(s_room.slot[i], p, s_room.len[i]); p += s_room.len[i];
    }
    return 1;
}

/* Write the save now (mm6_wily2.c: a Wily stage reached), when saves are on. */
void mm6_save_write(void) { if (s_on) write_save(); }

/* ---- hooks ---------------------------------------------------------------- */
static int on_password_shown(uint16_t addr) { (void)addr; if (mm6_exit_retry_screen()) return 1; write_save(); mm6_wget_done(); mm6_post_arm(); return 0; }

/* The title menu has no passwords. Without a save it starts with NEW GAME; with one, with CONTINUE
 * (the cursor's start) over it. MM6's lines are P R E S S _ S T A R T (cursor
 * $05B1 = 0: a new game) and P A S S _ W O R D ($05B1 = 1: 3F:F2C2, which on_password_entry turns
 * into loading the save). The title has its own small letter set (A $04, C $05, D $06, E $07, M $08,
 * O $09, P $0A, R $0B, S $0C, T $0D, W $0E) without N, I, U, G: those are drawn (in the same 7x7
 * colour-2 style) into BG tiles the title screen does not show.
 * [JB] The rows: CONTINUE (with a save), NEW GAME, JUKEBOX, OPTIONS. NEW GAME and JUKEBOX stand on MM6's two lines, CONTINUE two rows
 * above them (row 19), OPTIONS two below (row 25). J, K, B, X are drawn too.
 * The rows are this file's, not MM6's (whose cursor only toggles between two): the hook at 3E:CEB9
 * (after the frame's input, before the loop tests it) reads the newly pressed buttons $42, moves the
 * cursor ($04CD: Y $AB + 16 per row, $9B with four rows), and on START / A either sets $05B1 for the row and lets MM6 go
 * on, or (OPTIONS) clears them and opens mm6_options.c's screen, which then gets every press. */
static const uint8_t k_glyph[8][8] = {
    {0x63, 0x73, 0x7B, 0x6F, 0x67, 0x63, 0x63, 0x00},   /* N */
    {0x7E, 0x18, 0x18, 0x18, 0x18, 0x18, 0x7E, 0x00},   /* I */
    {0x63, 0x63, 0x63, 0x63, 0x63, 0x63, 0x3E, 0x00},   /* U */
    {0x3F, 0x60, 0x60, 0x67, 0x63, 0x63, 0x3F, 0x00},   /* G */
    {0x03, 0x03, 0x03, 0x03, 0x63, 0x63, 0x3E, 0x00},   /* J */
    {0x63, 0x66, 0x6C, 0x78, 0x7C, 0x6E, 0x67, 0x00},   /* K */
    {0x7E, 0x63, 0x63, 0x7E, 0x63, 0x63, 0x7E, 0x00},   /* B */
    {0x63, 0x77, 0x3E, 0x1C, 0x3E, 0x77, 0x63, 0x00},   /* X */
};
enum { ROW_TOP = 0xAB, ROW_STEP = 0x10, SFX_CURSOR = 0x32,
       PAD_A = 0x80, PAD_START = 0x10, PAD_UP = 0x08, PAD_DOWN = 0x04 };
static int s_menu = -1;   /* this title's menu: -1 not drawn yet, 0 NEW GAME + JUKEBOX + OPTIONS, 1 CONTINUE before them */
#define MENU_ROWS (s_menu > 0 ? 4 : 3)
#define MENU_TOP (ROW_TOP - (s_menu > 0 ? ROW_STEP : 0))   /* the cursor's Y on the first row */
static int s_row;         /* the cursor's row, 0 at the top */
static uint8_t s_slot_continue;   /* the slot screen was opened by CONTINUE (1) or NEW GAME (0) */

static uint8_t s_ja[4];                                  /* (this drawing's rows that are in another language) */
static uint8_t no_letter(char c) { (void)c; return 0; }
static void draw_menu(void)
{
    static const uint8_t start[11] = {0x0A, 0x0B, 0x07, 0x0C, 0x0C, 0x00, 0x0C, 0x0D, 0x04, 0x0B, 0x0D};   /* PRESS START */
    static const uint8_t pass[9] = {0x0A, 0x04, 0x0C, 0x0C, 0x00, 0x0E, 0x09, 0x0B, 0x06};               /* PASS WORD */
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    if (!ci || len < 0x400) return;
    size_t at1 = 0, at2 = 0;
    for (size_t i = 0; i + sizeof start <= 0x3C0 && !at1; ++i) if (!memcmp(ci + i, start, sizeof start)) at1 = i;
    for (size_t i = 0; i + sizeof pass <= 0x3C0 && !at2; ++i) if (!memcmp(ci + i, pass, sizeof pass)) at2 = i;
    if (!at1 || !at2) return;                            /* the title was just drawn: write the menu */
    const int save = have_save();
    uint8_t used[256] = {0}, tile[8];
    for (size_t i = 0; i < 0x3C0; ++i)
        if ((i < at1 || i >= at1 + sizeof start) && (i < at2 || i >= at2 + sizeof pass)) used[ci[i]] = 1;
    for (int t = 0x61; t <= 0x7C; ++t) used[t] = 1;        /* mm6_title.c's NES REMIX strip */
    int n = 0;
    for (int t = 0xFF; t > 0x10 && n < 8; --t) if (!used[t]) tile[n++] = (uint8_t)t;
    if (n < 8) { fprintf(stderr, "[save] title: no free tiles for the menu\n"); return; }
    for (int g = 0; g < 8; ++g)
        for (int y = 0; y < 8; ++y) {
            cyc_mod_chr_poke((uint16_t)(tile[g] * 16 + y), 0);              /* colour 2: plane 1 only */
            cyc_mod_chr_poke((uint16_t)(tile[g] * 16 + 8 + y), k_glyph[g][y]);
        }
    const uint8_t N = tile[0], I = tile[1], U = tile[2], G = tile[3], J = tile[4], K = tile[5], B = tile[6], X = tile[7];
    const uint8_t cont[11] = {0x05, 0x09, N, 0x0D, I, N, U, 0x07, 0, 0, 0};              /* CONTINUE */
    const uint8_t newg[11] = {N, 0x07, 0x0E, 0x00, G, 0x04, 0x08, 0x07, 0, 0, 0};       /* NEW GAME */
    const uint8_t juke[9] = {J, U, K, 0x07, B, 0x09, X, 0, 0};                          /* JUKEBOX */
    const uint8_t opts[9] = {0x09, 0x0A, 0x0D, I, 0x09, N, 0x0C, 0, 0};                 /* OPTIONS */
    if (mm6_lang() != MM6_LANG_ENGLISH) {                   /* the letters over blanks (mm6_words.c), an N's colour */
        const size_t at[4] = {at1 - 64, at1, at2, at2 + 64};
        for (int i = save ? 0 : 1; i < 4; ++i) {
            uint8_t t[11] = {0};
            static const char *const k[4] = {"CONTINUE", "NEW GAME", "JUKEBOX", "OPTIONS"};
            (void)mm6_words_put((int)at[i], mm6_tr(k[i]), sizeof t, 0, 2, no_letter, t);
            s_ja[i] = 1;
        }
    } else memset(s_ja, 0, sizeof s_ja);
    static const uint8_t none[11] = {0};
    cyc_mod_ciram_upload(at1, s_ja[1] ? none : newg, sizeof newg);
    cyc_mod_ciram_upload(at2, s_ja[2] ? none : juke, sizeof juke);
    /* OPTIONS two rows under them; CONTINUE two above */
    for (int k = 0; k <= save; ++k) {
        const uint8_t *const words = k ? cont : opts;
        const size_t n = k ? sizeof cont : sizeof opts, beside = k ? at1 : at2, row = k ? at1 - 64 : at2 + 64;
        int blank = row + n <= 0x3C0;
        for (size_t c = 0; blank && c < n; ++c) blank = ci[row + c] == 0;
        if (!blank) { fprintf(stderr, "[save] title: no room for a row of the menu\n"); continue; }
        cyc_mod_ciram_upload(row, s_ja[k ? 0 : 3] ? none : words, n);
        /* its attribute quadrants (under OPTIONS shared with the Earth's palette) take the palette of the row beside */
        const int r2 = (int)(beside / 32), r3 = (int)(row / 32), c0 = (int)(beside % 32);
        for (int c = c0; c < c0 + (int)n && c < 32; c += 2) {
            size_t src = 0x3C0 + (size_t)(r2 / 4) * 8 + (size_t)c / 4, dst = 0x3C0 + (size_t)(r3 / 4) * 8 + (size_t)c / 4;
            int ss = ((r2 % 4) / 2) * 4 + ((c % 4) / 2) * 2, ds = ((r3 % 4) / 2) * 4 + ((c % 4) / 2) * 2;
            uint8_t a = (uint8_t)((ci[dst] & ~(3 << ds)) | ((ci[src] >> ss & 3) << ds));
            cyc_mod_ciram_upload(dst, &a, 1);
        }
    }
    s_menu = save;
    s_row = 0;
    W(0x05B1, save);                                       /* the top row: CONTINUE ($05B1 1) or NEW GAME (0) */
    W(0x04CD, MENU_TOP);
}
static int on_title(uint16_t addr) { (void)addr; draw_menu(); return 0; }
void mm6_save_title_draw(void) { if (s_on) draw_menu(); }   /* mm6_title.c: before the title fades in */
/* the menu's rows (0 before it is drawn) and the cursor's row, for another game's title (mm6_title.c) */
void mm6_save_title_menu(int *rows, int *row)
{
    *rows = s_menu < 0 ? 0 : MENU_ROWS;
    *row = s_row;
}
int mm6_title_sfx(uint8_t id);        /* mm6_title.c: another game's title plays its own menu sounds */
void mm6_title_menu(void);             /* mm6_title.c: the menu is there */
int mm6_title_input_blocked(void);    /* mm6_title.c: another game's intro is playing */
/* [JB] its i-th row's words */
const char *mm6_save_title_label(int i)
{
    static const char *const k[4] = {"CONTINUE", "NEW GAME", "JUKEBOX", "OPTIONS"};
    i += s_menu > 0 ? 0 : 1;
    return s_menu >= 0 && i >= 0 && i < 4 ? k[i] : "";
}
static void title_sfx(uint8_t id) { if (!mm6_title_sfx(id)) W(0x00DC, id); }
static void start_game(void)
{
    W(0x05B1, s_slot_continue);                            /* CONTINUE: the password entry (3F:F2C2) */
    W(0x0042, PAD_START);
}
/* the slot screen (mm6_options.c), the cursor on slot `at` (0: CONTINUE the latest save, NEW GAME the first empty slot) */
static void show_slots(int at)
{
    char lines[MM6_SAVE_SLOTS][24];
    unsigned used = 0;
    long newest = -1;
    int start = 0;
    for (int n = 1; n <= MM6_SAVE_SLOTS; ++n) {
        if (slot_line(n, lines[n - 1], sizeof lines[0])) {
            used |= 1u << (n - 1);
            long t = s_room.on ? n == s_room.newest : slot_mtime(slot_path(n));
            if (s_slot_continue && t > newest) { newest = t; start = n; }
        } else if (!s_slot_continue && !start) start = n;
    }
    const char *texts[MM6_SAVE_SLOTS] = {lines[0], lines[1], lines[2]};
    W(0x0042, 0);
    mm6_options_show_slots(s_slot_continue, texts, used, at ? at : start ? start : 1);
}
/* [PSEL] the slot is chosen: who plays? (mm6_psel.c; user, 2026-12-23: each time, for NEW GAME and CONTINUE) 0: not asked */
static int show_players(void)
{
    uint8_t b[SAVE_BYTES];
    if (!mm6_psel_wanted()) return 0;
    const int mask = players_open(), who = s_slot_continue && read_slot(s_slot, b, NULL, NULL) ? b[59] : MM6_CHAR_MEGA;
    if (mm6_psel_ready()) { mm6_psel_open(who, mask); return 1; }
    if (!(mask & ~(1 << MM6_CHAR_MEGA))) return 0;         /* a list of one */
    mm6_options_show_players(mask, who < MM6_CHARS && mask >> who & 1 ? who : MM6_CHAR_MEGA);
    return mm6_options_open();
}
/* 3E:CEB9, every title frame after the input is read: the menu's own cursor, and the OPTIONS screen */
static int on_title_input(uint16_t addr)
{
    (void)addr;
    if (mm6_title_input_blocked()) { W(0x0042, 0); return 0; }
    if (mm6_upscreen_is_open()) {                          /* a newer version (mm6_upscreen.c) */
        const uint8_t b = R(0x0042);
        W(0x0042, 0);
        mm6_upscreen_title_frame(b);
        if (!mm6_upscreen_is_open() && s_menu >= 0) W(0x04CD, MENU_TOP + ROW_STEP * s_row);
        return 0;
    }
    if (s_menu < 0) return 0;
    mm6_stats_title();
    uint8_t pressed = R(0x0042);
    if (mm6_jukebox_is_open()) {                           /* [JB] */
        W(0x0042, 0);
        mm6_jukebox_title_frame(pressed);
        if (!mm6_jukebox_is_open()) W(0x04CD, MENU_TOP + ROW_STEP * s_row);
        return 0;
    }
    if (mm6_options_open()) {
        W(0x0042, 0);
        mm6_options_title_frame(pressed);
        if (!mm6_options_open()) W(0x04CD, MENU_TOP + ROW_STEP * s_row);   /* back on the title */
        const int picked = mm6_options_slot_taken();
        const int player = mm6_options_player_taken();
        if (picked) {                                      /* the slot screen chose: who plays, then MM6 starts the game */
            s_slot = picked;
            if (!show_players()) start_game();
        } else if (player > MM6_CHAR_ZERO) show_slots(s_slot); /* [PSEL] BACK */
        else if (player) { mm6_psel_pick(player - 1); start_game(); }
        return 0;
    }
    if (mm6_psel_is_open()) {                              /* [PSEL] */
        W(0x0042, 0);
        const int done = mm6_psel_frame(pressed);
        if (done > 0) start_game();
        else if (done < 0) show_slots(s_slot);
        return 0;
    }
    mm6_title_menu();
    const int rows = MENU_ROWS, options = rows - 1, jukebox = rows - 2;
    if (pressed & (PAD_START | PAD_A)) {
        if (s_row >= jukebox && mm6_net_locked()) { W(0x0042, 0); return 0; }   /* (not online: mm6_options.c) */
        if (s_row == jukebox) {                            /* [JB] (MM6's sound: the title's own waits with its music) */
            W(0x00DC, 0x33);
            W(0x0042, 0);
            mm6_jukebox_show();
            return 0;
        }
        title_sfx(0x33);
        if (s_row == options) {
            W(0x0042, 0);
            mm6_options_show();
            return 0;
        }
        s_slot_continue = s_menu && s_row == 0;
        if ((!s_room.on && !base_path()) || (cyc_mod_headless() && !getenv("MM6_SLOT_SCREEN"))) {
            /* no save file, or a headless run (QA routes): no slot screen; slot MM6_SLOT (default 1) */
            const char *e = getenv("MM6_SLOT");
            s_slot = e && atoi(e) >= 1 && atoi(e) <= MM6_SAVE_SLOTS ? atoi(e) : 1;
            W(0x05B1, s_slot_continue);
            return 0;                                      /* MM6 starts it */
        }
        show_slots(0);
        return 0;
    }
    if (pressed & (PAD_UP | PAD_DOWN)) {
        s_row = (s_row + (pressed & PAD_UP ? rows - 1 : 1)) % rows;
        title_sfx(SFX_CURSOR);
        W(0x0042, pressed & (uint8_t)~(PAD_UP | PAD_DOWN));
    }
    W(0x04CD, MENU_TOP + ROW_STEP * s_row);
    return 0;
}
static int on_password_entry(uint16_t addr)
{
    (void)addr;
    uint8_t b[SAVE_BYTES];
    uint16_t got[MM6_TANKS_GOT_MAX];
    int count = 0;
    s_menu = -1;
    if (!read_save(b, got, &count)) return 1;                              /* no passwords: a new game (CD24) */
    mm6_tanks_set_collected(got, count);                                   /* GAME START's CD24 leaves them */
    { uint8_t t[MM6_SHOP_SAVE]; memcpy(t, b + 38, sizeof t); t[7] = b[172]; mm6_shop_restore(t); }   /* [MM9] version 17; older: 0; version 26 (its last byte is not the shop's in the file) */
    mm6_bosses_set_clears9(0, flip8(b[45])); mm6_bosses_set_clears9(1, flip8(b[49])); mm6_bosses_set_clears9(2, flip8(b[52]));
    mm6_char_load(b + 59);                                                 /* [PM] version 22; older: Mega Man, Proto Man with nothing */
    mm6_weapons_set_mm9(mm6_bosses_beaten9() | mm6_char_other_beaten9());           /* (each boss gave its weapon, to either character) */
    mm6_weapons_set_mm10(b[111]);                                          /* [MM10] version 23; older: none */
    mm6_wily10_set_progress(b[112], b[113], b[114]); mm6_char_load10(b + 115);   /* [MM10] version 24; older: 0 */
    mm6_char_load3(b + 118);                                               /* [BASS] version 25; older: 0 */
    for (int i = 0; i < 5; ++i) W(0x0692 + i, b[i]);
    s_etanks = b[5] > 9 ? 9 : b[5];
    s_wtanks = b[11] > 9 ? 9 : b[11];
    s_mtanks = b[12] > 9 ? 9 : b[12];
    mm6_bosses_set_beaten((uint64_t)b[6] | (uint64_t)b[7] << 8 | (uint64_t)b[8] << 16 | (uint64_t)b[9] << 24 |
                          (uint64_t)(b[13] & 0x3F) << 32 | (uint64_t)(b[21] & 0x1F) << MM6X_DOC3_FIRST);   /* [S3] version 12 */
    mm6_weapons_mm5_set_letters(b[10]);
    mm6_weapons_mm1_set_magnet(b[13] >> 7);
    mm6_wily2_set_progress(b[14]);                                         /* version 9; older: 0 */
    mm6_wily2_set_hub(b[15]);                                              /* version 10; older: 0 */
    mm6_exit_set_fortress(b[16]);
    mm6_exit_set_caps(b + 17);                                             /* version 11; older: 0 */
    mm6_wily3_set_progress(b[22]); mm6_wily3_set_refights(b[23]);         /* [S3] version 12; older: 0 */
    mm6_wily4_set(b[24], b[25], b[26]);                                     /* [S4] version 13; older: 0 */
    mm6_wily1_set_progress(b[27]);                                         /* [S1] version 14; older: 0 */
    mm6_hub_load(b + 28);                                                  /* [HUB] version 15; older: 0 */
    mm6_wily5_set_progress(b[35], b[36], b[37]);                           /* [S5] version 16; older: 0 */
    mm6_wily9_set_progress(0, b[46], b[47], b[48]);                        /* [MM9] version 18; older: 0 */
    for (int m = 1; m < 3; ++m) {                                          /* [MM9] version 19; older: 0 */
        const uint8_t *q = b + 46 + 3 * m;
        mm6_wily9_set_progress(m, q[1] & 15, (uint8_t)((q[1] >> 4 & 3) | (q[1] & 0x80)), q[2]);
    }
    mm6_bosses_set_specials(b[55]);                                    /* [MM9] version 20; older: 0 */
    mm6_end9_set_best((uint32_t)b[56] | (uint32_t)b[57] << 8 | (uint32_t)b[58] << 16);   /* [E9] version 21; older: 0 */
    mm6_end10_set_best((uint32_t)b[173] | (uint32_t)b[174] << 8 | (uint32_t)b[175] << 16); mm6_char_load_e10(b + 176);   /* [E10] version 27; older: 0 */
    if (s_file_version < 27) mm6_char_old_records();
    mm6_endnes_load(b + 182);                                          /* [EN] version 28; older: 0 */
    mm6_endsup_load(b + 236);                                          /* [ES] version 29; older: 0 */
    mm6_hub_load10(b + 246); mm6_char_load_hub10(b + 248);             /* [MM10] version 30; older: 0 */
    mm6_megal_load(b + 252);                                           /* [MG] version 31; older: 0 */
    mm6_weapons_set_mm7(b[387]);                                       /* [MM7] version 32; older: none */
    mm6_wily7_set_progress(b[388], b[389], b[390]); mm6_char_load7(b + 391);   /* [MM7] version 33; older: 0 */
    mm6_hub_set_won7(b[397]); mm6_char_load_hub7(b + 398); mm6_endnes_load7(b + 400);   /* [MM7] version 34; older: 0 */
    mm6_weapons_set_mm7_plates(b[409]);                                /* [MM7] version 35; older: 0 */
    const int v2 = s_file_version > 35;                                 /* [M2] version 36; older: beaten is Normal's */
    mm6_bosses_set_clears2(0, v2 ? b[410] : b[6]); mm6_bosses_set_clears2(1, v2 ? b[411] : 0); mm6_char_load_mm2(v2 ? b + 412 : NULL);
    mm6_crossover_set_mm9_mode(0); mm6_crossover_set_mm2_mode(0);
    mm6_stats_load(s_slot);                                            /* [ST] */
    mm6_bosses_set_clears7(b[416]); mm6_bosses_set_clears10(b[417]); mm6_char_load_710(b + 418);   /* [MM7] [MM10] version 37 */
    { const uint8_t *q = b + 422; const int z = s_file_version > 37; mm6_char_load4(z ? q : NULL); q += MM6_CHAR_SAVE_4; mm6_endnes_load_zero(z ? q : NULL); q += MM6_ENDNES_ZERO; mm6_endsup_load_zero(z ? q : NULL); mm6_megal_load_zero(z ? q + 3 : NULL); }   /* [ZERO] version 38 */
    if (s_file_version < 37) mm6_char_old_clears();
    s_pending = 1;
    return 1;                                                              /* RTS: start from the save */
}
/* The screen after a boss or a game over keeps its menu (read SAVE / RETRY STAGE), but shows no password:
 * the dots are never placed (3F:F473 returns at once) and the grid with its 1-6 / A-F labels and the END
 * box are covered with the circuit-board background. That background is made of 4x4-tile blocks laid on
 * a 4-tile grid; every block the grid or END box touches is replaced by a block the screen still shows
 * elsewhere: the one whose tiles agree with the block's own visible part, or else (wholly covered) one
 * from a position with the same row / column parity. Nametable layout: grid rows 3-18 columns 4-19,
 * END box rows 9-13 columns 23-29 (E N D at row 11 columns 25-27), menu box rows 21-27. */
enum { PW_GRID_R0 = 3, PW_GRID_R1 = 18, PW_GRID_C0 = 4, PW_GRID_C1 = 19,
       PW_END_R0 = 9, PW_END_R1 = 13, PW_END_C0 = 23, PW_END_C1 = 29, PW_MENU_R0 = 21, PW_MENU_R1 = 27 };
static int pw_hidden(int r, int c)
{
    return (r >= PW_GRID_R0 && r <= PW_GRID_R1 && c >= PW_GRID_C0 && c <= PW_GRID_C1) ||
           (r >= PW_END_R0 && r <= PW_END_R1 && c >= PW_END_C0 && c <= PW_END_C1);
}
static int pw_box(int r, int c) { return pw_hidden(r, c) || (r >= PW_MENU_R0 && r <= PW_MENU_R1 && c >= 5); }
/* The menu's lines read CONTINUE (MM6's STAGE SELECT: the save is written on this screen, then the stage
 * select), RETRY STAGE (MM6's CONTINUE: the stage again) and SAVE AND QUIT (a third row, mm6_post.c: a game
 * over screen, then the title). MM6 queues its two lines as records of its PPU upload buffer ($0780: length,
 * address hi, lo, tiles; $47 = bytes used), which the NMI sends at 3E:C6D7; hook mm6.save.menu-text rewrites
 * those records there, one row higher each (nametable rows 23 / 25 -> 22 / 24), and adds the third line two
 * rows under the second (row 26, inside the box, rows 21-27), so the new lines are the first drawn. When only
 * CONTINUE is queued (3C:80A8, MM6's one-line menu) it just becomes RETRY STAGE, in place. Armed from 3F:F473
 * for PW_LABEL_FRAMES (after a game over MM6 shows GAME OVER in the box first, for about 300 frames).
 * Menu font: A = $0B ... Z = $24 (E N D = $0F $18 $0E), blank $00. */
enum { PW_LABEL_FRAMES = 900, PPU_BUF = 0x0780, PPU_BUF_END = 0x0800 };
static uint8_t s_pw_armed;   /* lines still to rewrite: 1 STAGE SELECT, 2 CONTINUE */
static uint32_t s_pw_frame;
static int pw_text(uint8_t *t, const char *text, int width)
{
    for (int j = 0; j < width; ++j) t[j] = j < (int)strlen(text) && text[j] != ' ' ? (uint8_t)(0x0B + (text[j] - 'A')) : 0x00;
    return width;
}
static uint8_t pw_font(char c) { return (uint8_t)(0x0B + (c - 'A')); }
static int pw_is(const uint8_t *b, int n, const char *text)
{
    if (n != (int)strlen(text)) return 0;
    for (int i = 0; i < n; ++i) if (b[i] != (text[i] == ' ' ? 0x00 : 0x0B + (text[i] - 'A'))) return 0;
    return 1;
}
static int menu_text(void)
{
    if (!s_pw_armed) return 0;
    if (cyc_ring_frame - s_pw_frame > PW_LABEL_FRAMES) { s_pw_armed = 0; return 0; }
    const int used = R(0x47);
    if (!used || used > PPU_BUF_END - PPU_BUF) return 0;
    uint8_t in[128], out[192];
    for (int i = 0; i < used; ++i) in[i] = R(PPU_BUF + i);
    int both = 0;                                                   /* MM6's two-line menu: the three-line layout */
    for (int x = 0, seen = 0; x < used;) {
        const int n = in[x] & 0x7F;
        if (!n || x + 3 + n > used) return 0;                       /* not a buffer this hook knows */
        if (!(in[x] & 0x80) && pw_is(in + x + 3, n, "STAGE SELECT")) seen |= 1;
        if (!(in[x] & 0x80) && pw_is(in + x + 3, n, "CONTINUE")) seen |= 2;
        both = seen == 3;
        x += 3 + n;
    }
    int o = 0, hit = 0;
    uint16_t third = 0;
    for (int x = 0; x < used;) {
        const int n = in[x] & 0x7F;
        const uint16_t at = (uint16_t)(in[x + 1] << 8 | in[x + 2]), up = (uint16_t)(both ? at - 32 : at);
        out[o] = in[x]; out[o + 1] = (uint8_t)(up >> 8); out[o + 2] = (uint8_t)up;
        if (!(in[x] & 0x80) && pw_is(in + x + 3, n, "STAGE SELECT")) {
            out[o] = 13; o += 3 + pw_text(out + o + 3, "CONTINUE", 13); hit |= 1;
        } else if (!(in[x] & 0x80) && pw_is(in + x + 3, n, "CONTINUE")) {
            out[o] = 13; o += 3 + pw_text(out + o + 3, "RETRY STAGE", 13); hit |= 2;
            third = (uint16_t)(at + 32);
        } else { out[o + 1] = in[x + 1]; out[o + 2] = in[x + 2]; memcpy(out + o + 3, in + x + 3, (size_t)n); o += 3 + n; }
        x += 3 + n;
    }
    if (both && third) { out[o] = 13; out[o + 1] = (uint8_t)(third >> 8); out[o + 2] = (uint8_t)third; o += 3 + pw_text(out + o + 3, "SAVE AND QUIT", 13); }
    if (!hit || o > PPU_BUF_END - PPU_BUF) return 0;
    for (int i = 0; i < o; ++i) cyc_mod_poke((uint16_t)(PPU_BUF + i), out[i]);
    cyc_mod_poke(0x47, (uint8_t)o);
    for (int x = 0; x + 3 < o; x += 3 + (out[x] & 0x7F))            /* (in Japanese: mm6_words.c) */
        for (int i = 0; i < 3; ++i) {
            static const char *const k[3] = {"CONTINUE", "RETRY STAGE", "SAVE AND QUIT"};
            const int at = mm6_words_cell((uint16_t)(out[x + 1] << 8 | out[x + 2]));
            if (out[x + 3] == 0x0B + k[i][0] - 'A') mm6_words_watch_text(at, k[i], 0, pw_font, NULL, 0);
        }
    s_pw_armed &= (uint8_t)~hit;
    return 0;
}
static int on_menu_text(uint16_t addr) { (void)addr; (void)menu_text(); mm6_story6_buffer(); mm6_words_buffer(); return 0; }
void mm6_save_cover_grid(void)
{
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    static const uint8_t end[3] = {0x0F, 0x18, 0x0E};
    if (!ci || len < 0x400 || memcmp(ci + 11 * 32 + 25, end, 3)) return;       /* not the expected screen, or covered already */
    uint8_t nt[30][32];
    memcpy(nt, ci, sizeof nt);
    /* the library: blocks clear of every box (rows 0-27, so all 16 tiles exist) */
    uint8_t lib[64][16], par[64];
    int nlib = 0;
    for (int br = 0; br < 7; ++br)
        for (int bc = 0; bc < 8; ++bc) {
            int clear = 1;
            for (int i = 0; i < 16 && clear; ++i) clear = !pw_box(br * 4 + i / 4, bc * 4 + i % 4);
            if (!clear) continue;
            for (int i = 0; i < 16; ++i) lib[nlib][i] = nt[br * 4 + i / 4][bc * 4 + i % 4];
            par[nlib++] = (uint8_t)((br & 1) << 1 | (bc & 1));
        }
    if (!nlib) return;
    for (int br = 0; br < 5; ++br)
        for (int bc = 0; bc < 8; ++bc) {
            int touched = 0, seen = 0;
            for (int i = 0; i < 16; ++i) {
                const int r = br * 4 + i / 4, c = bc * 4 + i % 4;
                touched |= pw_hidden(r, c);
                seen |= !pw_box(r, c);
            }
            if (!touched) continue;
            int pick = -1;
            for (int k = 0; k < nlib && pick < 0; ++k) {
                if (seen) {
                    int ok = 1;
                    for (int i = 0; i < 16 && ok; ++i) {
                        const int r = br * 4 + i / 4, c = bc * 4 + i % 4;
                        if (!pw_box(r, c)) ok = nt[r][c] == lib[k][i];
                    }
                    if (ok) pick = k;
                } else if (par[k] == ((br & 1) << 1 | (bc & 1))) pick = k;
            }
            if (pick < 0) for (int k = 0; k < nlib && pick < 0; ++k) if (par[k] == ((br & 1) << 1 | (bc & 1))) pick = k;
            if (pick < 0) pick = 0;
            for (int i = 0; i < 16; ++i) {
                const int r = br * 4 + i / 4, c = bc * 4 + i % 4;
                if (pw_box(r, c) && !pw_hidden(r, c)) continue;     /* the menu box stays */
                cyc_mod_ciram_upload((size_t)r * 32 + c, &lib[pick][i], 1);
            }
        }
}
static int on_password_grid(uint16_t addr)
{
    (void)addr;
    s_pw_armed = 3; s_pw_frame = cyc_ring_frame;
    mm6_post_begin();                                                      /* [POST] another game's look over it */
    if (!mm6_post_running()) mm6_words_watch_text(24 * 32 + 12, "GAME OVER", 0, pw_font, NULL, 0);
    mm6_save_cover_grid();
    return 1;                                                      /* RTS: no password dots */
}
static int on_new_game(uint16_t addr)
{
    (void)addr;
    s_menu = -1;
    if (!s_pending) {
        mm6_bosses_set_specials(0);
        mm6_end10_set_best(0); mm6_endnes_load(NULL); mm6_endsup_load(NULL); mm6_megal_load(NULL);
        mm6_end9_set_best(0);                                               /* [E9] */
        mm6_bosses_set_beaten(0); for (int m = 0; m < 3; ++m) { mm6_bosses_set_clears9(m, 0); mm6_wily9_set_progress(m, 0, 0, 0); } mm6_weapons_mm5_set_letters(0); mm6_weapons_mm1_set_magnet(0); mm6_weapons_set_mm9(0); mm6_weapons_set_mm10(0); mm6_weapons_set_mm7(0); mm6_weapons_set_mm7_plates(0); mm6_wily10_set_progress(0, 0, 0); mm6_wily7_set_progress(0, 0, 0);
        mm6_tanks_set_counts(0, 0); mm6_tanks_set_collected(NULL, 0); mm6_wily2_set_progress(0);
        mm6_wily2_set_hub(0); mm6_exit_set_fortress(0);
        mm6_wily3_set_progress(0); mm6_wily3_set_refights(0);               /* [S3] */
        mm6_wily4_set(0, 0, 0);                                             /* [S4] */
        mm6_wily1_set_progress(0);                                          /* [S1] */
        { static const uint8_t none[7]; mm6_hub_load(none); mm6_hub_load10(none); mm6_hub_set_won7(0); }               /* [HUB] */
        { static const uint8_t none[MM6_SHOP_SAVE]; mm6_shop_restore(none);}   /* [MM9] */
        mm6_crossover_set_mm9_mode(0);                                      /* [MM9] */
        mm6_crossover_set_mm2_mode(0); mm6_bosses_set_clears2(0, 0); mm6_bosses_set_clears2(1, 0);   /* [M2] */
        mm6_bosses_set_clears7(0); mm6_bosses_set_clears10(0);
        mm6_wily5_set_progress(0, 0, 0);                                    /* [S5] */
        mm6_char_load(NULL);                                                /* [PM] */
        mm6_stats_new();                                                    /* [ST] */
        mm6_wheel_new_game();
    }
    return 0;
}
static int on_select(uint16_t addr)
{
    (void)addr;
    if (s_pending) { W(0x06A1, s_etanks); mm6_tanks_set_counts(s_wtanks, s_mtanks); s_pending = 0; }
    const int who = mm6_psel_take();                       /* [PSEL] the save is loaded, or the new game's state is clear */
    if (who >= 0) {
        mm6_char_set(who);
        const int open = mm6_shop_ready() ? players_earned() : 0;   /* (the cheat alone does not buy him) */
        for (int c = 1; c < MM6_CHARS; ++c)                /* bought once is bought in every slot: the shop does not sell them again */
            if (open >> c & 1) mm6_shop_give(c == MM6_CHAR_ZERO ? MM6_SHOP_ZERO : c == MM6_CHAR_BASS ? MM6_SHOP_BASS : MM6_SHOP_PROTO);
    }
    return 0;
}

/* ---- savestate: the pending tanks (2 bytes in older states: no W / M), the slot, the title's menu ---------- */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < 8) return -1;
    out[0] = s_pending; out[1] = s_etanks; out[2] = s_wtanks; out[3] = s_mtanks;
    out[4] = (uint8_t)s_slot; out[5] = s_slot_continue;
    out[6] = (uint8_t)(s_menu + 1); out[7] = (uint8_t)s_row;   /* the title's menu (8 bytes since [T]) */
    return 8;
}
static int ss_valid(const uint8_t *in, int len)
{
    return !len || (in && (len == 2 || len == 4 || ((len == 6 || len == 8) && in[4] >= 1 && in[4] <= MM6_SAVE_SLOTS && in[5] <= 1))
                    && in[0] <= 1 && (len < 8 || (in[6] <= 2 && in[7] <= 3)));
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    s_pending = len ? in[0] : 0; s_etanks = len ? in[1] : 0;
    s_wtanks = len >= 4 ? in[2] : 0; s_mtanks = len >= 4 ? in[3] : 0;
    s_slot = len >= 6 ? in[4] : 1; s_slot_continue = len >= 6 ? in[5] : 0;
    s_menu = len == 8 ? in[6] - 1 : -1; s_row = len == 8 ? in[7] : 0;
    return 1;
}

static const char *const k_hooks[] = {"mm6.save.password-shown", "mm6.save.title", "mm6.save.title-input", "mm6.save.password-entry",
                                      "mm6.save.password-grid", "mm6.save.new-game", "mm6.save.select",
                                      "mm6.save.menu-text"};
void mm6_save_enable(int on)
{
    if (on) mm6_save_settings_load();
    s_on = on;
    s_pending = 0;
    for (unsigned i = 0; i < sizeof k_hooks / sizeof k_hooks[0]; ++i) nes_mod_set_function_hook_enabled(k_hooks[i], on);
    mm6_post_enable(on);                                                   /* [POST] */
    mm6_wget_enable(on);                                                   /* [WGET] */
    mm6_sellook_enable(on);                                                /* [SL] */
}
void mm6_save_register(void)
{
    mm6_post_register();                                                   /* [POST] */
    mm6_wget_register();                                                   /* [WGET] */
    mm6_sellook_register();                                                /* [SL] */
    nes_mod_register_function_entry_plugin("mm6.save.password-shown", 0xF2B4, on_password_shown);
    nes_mod_register_function_entry_plugin("mm6.save.title", 0xCEB3, on_title);
    nes_mod_register_function_entry_plugin("mm6.save.title-input", 0xCEB9, on_title_input);
    nes_mod_register_function_entry_plugin("mm6.save.password-entry", 0xF2C2, on_password_entry);
    nes_mod_register_function_entry_plugin("mm6.save.password-grid", 0xF473, on_password_grid);
    nes_mod_register_function_entry_plugin("mm6.save.new-game", 0xCD24, on_new_game);
    nes_mod_register_function_entry_plugin("mm6.save.select", 0xCD41, on_select);
    nes_mod_register_function_entry_plugin("mm6.save.menu-text", 0xC6D7, on_menu_text);
    nes_mod_register_savestate_hook("mm6.save", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.save", ss_valid);
    nes_mod_register_savestate_hook("mm6.save.room", room_get, room_set);
    nes_mod_register_savestate_validator("mm6.save.room", room_valid);
}
/* (in every save state: mm6_keep.h) */
NES_MOD_CONSTRUCTOR(keep_mm6_save)
{
    MM6_KEEP("save.menu-armed", s_pw_armed);
    MM6_KEEP("save.menu-frame", s_pw_frame);
}

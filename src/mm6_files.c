/* mm6_files.c - where the nine games come from.
 *
 * Mega Man NES Remix needs them all (user, 2026-12-25): the six NES games, of which Mega Man 6 is the cartridge that runs, the
 * unpacked Mega Man 9 and 10 with their downloads, and the fan game Rockman 7 FC, which the Mega Man 7 stages are made from (user, 2026-12-28:
 * the player's own download, no longer a part of the program). In a window each game is looked up in this order:
 *   1. the file the command line names: the image itself, --mm1-rom ... --mm5-rom. It has to be that game;
 *   2. the file or folder picked in the launcher's Games card (user, 2026-12-26), kept in config.ini [Game] as MegaMan1 ...
 *      MegaMan10 (Rockman 7 FC: MegaMan7). A pick that is gone or has changed is kept there, and the next step looks for the game;
 *   3. a folder: --mm-rom-dir, --mm7-dir, --mm9-dir, --mm10-dir; not named: roms, mm7, mm9 and mm10 beside the program.
 * The six Japanese NES games are extra (mm6_lang.c; user, 2026-12-31: "optional in the launcher"): OPTIONS' LANGUAGE needs them all and is grey
 * without them, the game itself needs none. One row for their folder, which PLAY does not wait for (config.ini: Rockman); else they are looked
 * for in --rockman-dir (not named: rockman beside the program) and in the folder of the USA ones.
 * Every file is known by its contents, never by its name (mm6_versions.c, with the other releases that are taken), so two files that are
 * taken for the same game hold the same data. Mega Man 6 goes to the engine as a file: one that is not the plain USA image gets a plain
 * copy in the saves folder, for the engine, its mods and the online lobby.
 * While a game is missing the launcher opens and does not start the game; without the launcher a message says what is missing.
 * A headless run takes what the command line names and nothing else, except that Mega Man 6 itself is looked up in the folders. The
 * QA routes of Mega Man 1-6 run without Rockman 7 FC and Mega Man 9 and 10. QA: MM6_MM7_DIR stands in for --mm7-dir there, for the
 * scripts from the time when Rockman 7 FC was in the program. */
#include "mm6_files.h"
#include "mm6_crossover.h"
#include "mm6_crossover9.h"
#include "mm6_select.h"
#include "mm6_save.h"
#include "mm6_rm7fc.h"
#include "mm6_versions.h"
#include "mm6_lang.h"
#include "cyc_host.h"
#include "cyc_mod.h"
#include "cyc_session.h"
#ifdef CYC_WITH_RECOMP_UI
#include "recomp_launcher.h"
#endif
#ifdef __ANDROID__
#include "mm6_android.h"
#endif
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
extern char *SDL_GetBasePath(void);                  /* (mm6_macos.c: the Mac app's and the AppImage's own folder) */
extern void SDL_free(void *);
#endif

enum { NES = 6, MM6 = 5, FC7 = 6, WII9, WII10, ROWS, ROCK = ROWS, ALL };   /* row 0-5: Mega Man 1-6; from FC7 on a folder each; ROCK: optional, the Japanese 1-6 */
enum { DIR_ROMS, DIR_MM7, DIR_MM9, DIR_MM10, DIR_ROCK, DIRS };    /* (a row's: dir_of) */
enum { PATH_CAP = 1000 };                               /* (config.ini is read in lines of 1023 bytes) */
static const struct { const char *label, *full, *key, *option; } k_row[ALL] = {
    {"Mega Man", "Mega Man (USA)", "MegaMan1", "--mm1-rom"},
    {"Mega Man 2", "Mega Man 2 (USA)", "MegaMan2", "--mm2-rom"},
    {"Mega Man 3", "Mega Man 3 (USA)", "MegaMan3", "--mm3-rom"},
    {"Mega Man 4", "Mega Man 4 (USA) (Rev 1 or Rev 0)", "MegaMan4", "--mm4-rom"},
    {"Mega Man 5", "Mega Man 5 (USA)", "MegaMan5", "--mm5-rom"},
    {"Mega Man 6", "Mega Man 6 (USA)", "MegaMan6", NULL},   /* (the command line's own image) */
    {"Rockman 7 FC", "Rockman 7 FC (the free fan game by Mend, version final2)", "MegaMan7", NULL},
    {"Mega Man 9", "Mega Man 9 (WiiWare)", "MegaMan9", NULL},
    {"Mega Man 10", "Mega Man 10 (WiiWare)", "MegaMan10", NULL},
    {"Rockman 1-6", "Rockman 1 to 6 (Japan)", "Rockman", NULL}};
static const struct { const char *option, *name; } k_dir[DIRS] = {{"--mm-rom-dir", "roms"}, {"--mm7-dir", "mm7"}, {"--mm9-dir", "mm9"}, {"--mm10-dir", "mm10"}, {"--rockman-dir", "rockman"}};
static struct { char pick[PATH_CAP], path[1100], release[24]; signed char ok, refused; } s_row[ALL];   /* refused: the command line's file is another one */
static char s_dir[DIRS][1100];
static signed char s_dir_ok[DIRS];                      /* (headless) the folder's answer + 1; 0: not read yet */
static int s_window, s_running, s_no_mm6;
static const char *s_other[NES];                        /* the folder has this release of it: "European" */

static int dir_of(int row) { return row < NES ? DIR_ROMS : DIR_MM7 + row - FC7; }
static int wii_game(int row) { return row == WII9 ? 9 : 10; }
static void set_path(int row, const char *path) { snprintf(s_row[row].path, sizeof s_row[row].path, "%s", path); }

/* ---- one game ------------------------------------------------------------- */
static char s_boot[1100];                               /* Mega Man 6 as the engine opens it: the player's file, or its plain copy */
static int boot_file(const char *path)
{
    size_t n;
    Mm6RomFact fact;
    uint8_t *d = mm6_rom_read(path, &n, &fact);
    int ok = d && fact.kind == MM6_ROM_USA && fact.game == 6;
    if (ok && fact.plain) snprintf(s_boot, sizeof s_boot, "%s", path);
    else if (ok) {
        const char *save = cyc_session_option_value("--progress-file");   /* (mm6_save.c has not been given it yet) */
        if (!save) save = mm6_save_slot_path(1);        /* (NULL: a headless run without it) */
        const char *cut = save ? strrchr(save, '/') : NULL, *bcut = save ? strrchr(save, '\\') : NULL;
        if (bcut > cut) cut = bcut;
        snprintf(s_boot, sizeof s_boot, "%.*sMega Man 6 (USA).nes", cut ? (int)(cut - save) + 1 : 0, cut ? save : "");
        size_t have = 0;
        Mm6RomFact old;
        uint8_t *there = save ? mm6_rom_read(s_boot, &have, &old) : NULL;
        ok = there && old.plain && old.game == 6;
        free(there);
        if (!ok && save) {
            FILE *f = fopen(s_boot, "wb");
            ok = f && fwrite(d, 1, n, f) == n;
            if (f && fclose(f)) ok = 0;
        }
        if (!ok) fprintf(stderr, "[remix] a plain copy of %s could not be written to %s\n", path, s_boot);
    }
    free(d);
    return ok;
}
static int use_rom(int row, const char *path)
{
    static int (*const set[NES - 1])(const char *) = {mm6_crossover_set_mm1_rom, mm6_crossover_set_mm2_rom, mm6_crossover_set_mm3_rom,
                                                      mm6_crossover_set_mm4_rom, mm6_crossover_set_mm5_rom};
    if (row == MM6 ? mm6_select_identify(path) != 6 || !boot_file(path) : !mm6_select_add_rom(path, row + 1) || !set[row](path)) return 0;
    set_path(row, path);
    size_t n;
    Mm6RomFact fact;
    free(mm6_rom_read(path, &n, &fact));
    snprintf(s_row[row].release, sizeof s_row[row].release, "%s", fact.label);
    return s_row[row].ok = 1;
}
/* 1: the whole game with its downloads is there. Nothing of a folder read before stays: the answer is this folder's. */
static int use_folder(int row, const char *dir)
{
    if (row == FC7) { set_path(row, dir); return s_row[row].ok = mm6_rm7_set_dir(dir) != 0; }
    const int game = wii_game(row);
    mm6_crossover_forget_wii(game);
    set_path(row, dir);
    if (game == 9) mm6_crossover_set_mm9_dir(dir); else mm6_crossover_set_mm10_dir(dir);
    return s_row[row].ok = mm6_crossover_has_wii(game) > 0;
}

/* ---- the folders ---------------------------------------------------------- */
static void beside_program(char *out, size_t cap, const char *name)
{
#ifdef _WIN32
    /* relative to the program's folder when that is the current one, as from Play.bat or the Explorer: a path with letters
     * outside the computer's code page cannot be opened by its full name on an older Windows */
    char exe[900]; DWORD n = GetModuleFileNameA(NULL, exe, sizeof exe); char *cut = n && n < sizeof exe ? strrchr(exe, '\\') : NULL;
    if (cut) *cut = 0;
    const DWORD here = GetFileAttributesA(name);
    if (!cut || (here != INVALID_FILE_ATTRIBUTES && (here & FILE_ATTRIBUTE_DIRECTORY))) snprintf(out, cap, "%s", name);
    else snprintf(out, cap, "%s\\%s", exe, name);
#else
    char *base = SDL_GetBasePath();
    snprintf(out, cap, "%s%s", base ? base : "", name);
    SDL_free(base);
#endif
}
static void name_dirs(void)
{
    for (int i = 0; i < DIRS; ++i) {
        const char *given = cyc_session_option_value(k_dir[i].option);
        if (given) snprintf(s_dir[i], sizeof s_dir[i], "%s", given);
        else beside_program(s_dir[i], sizeof s_dir[i], k_dir[i].name);
    }
}
static int headless_dir(int which, const char *dir)
{
    if (s_dir_ok[which] && !strcmp(s_dir[which], dir)) return s_dir_ok[which] - 1;
    snprintf(s_dir[which], sizeof s_dir[which], "%s", dir);
    const int ok = which == DIR_ROMS ? mm6_select_add_dir(dir) : which == DIR_MM7 ? mm6_rm7_set_dir(dir) : which == DIR_MM9 ? mm6_crossover_set_mm9_dir(dir) : mm6_crossover_set_mm10_dir(dir);
    s_dir_ok[which] = (signed char)(!!ok + 1);
    return ok;
}

/* ---- the search ----------------------------------------------------------- */
static void find_rockman(void)
{
    const char *dir[] = {s_row[ROCK].pick, s_dir[DIR_ROCK], s_dir[DIR_ROMS]};
    mm6_lang_forget_roms();
    for (int i = 0; i < 3 && mm6_lang_missing(); ++i) if (dir[i][0]) mm6_select_scan_rockman(dir[i]);
    s_row[ROCK].ok = !mm6_lang_missing();
    set_path(ROCK, s_row[ROCK].pick);
    if (s_row[ROCK].ok && !s_row[ROCK].pick[0]) {       /* found in a folder: that one */
        set_path(ROCK, mm6_lang_rom(1));
        char *path = s_row[ROCK].path, *end = path + strlen(path);
        while (end > path && *end != '/' && *end != '\\') --end;
        *end = 0;
    }
}
const char *mm6_files_find(void *ctx, const char *given)
{
    static Mm6RomPaths found;
    (void)ctx;
    if (cyc_mod_headless()) {                           /* (no image named) */
        name_dirs();
        for (int i = 0; i < DIR_ROCK; ++i) { char dir[sizeof s_dir[0]]; memcpy(dir, s_dir[i], sizeof dir); headless_dir(i, dir); }
        mm6_select_scan_dir(s_dir[DIR_ROMS], found);
        find_rockman();
        s_no_mm6 = !found[6][0];
        if (s_no_mm6 && !mm6_files_ready(NULL, true)) exit(1);
        if (s_no_mm6 || !boot_file(found[6])) exit(1);
        return s_boot;
    }
    s_window = 1;
    name_dirs();
    int want = 0;
    for (int row = 0; row < NES; ++row) {
        const char *named = row == MM6 ? given : cyc_session_option_value(k_row[row].option);
        if (named) { s_row[row].refused = !use_rom(row, named); continue; }
        if (s_row[row].pick[0] && use_rom(row, s_row[row].pick)) continue;
        want = 1;
    }
    if (want) {
        mm6_select_scan_dir(s_dir[DIR_ROMS], found);
        mm6_select_scan_other(s_dir[DIR_ROMS], s_other);
        for (int row = 0; row < NES; ++row) if (!s_row[row].ok && !s_row[row].refused && found[row + 1][0]) use_rom(row, found[row + 1]);
    }
    find_rockman();
    for (int row = FC7; row < ROWS; ++row)
        if (!s_row[row].pick[0] || !use_folder(row, s_row[row].pick)) {
            const char *dir = s_dir[dir_of(row)];
            if (!use_folder(row, dir) && (row == FC7 ? mm6_rm7_found() == RM7_NOTHING : mm6_crossover_has_wii(wii_game(row)) == -1) && s_row[row].pick[0]) use_folder(row, s_row[row].pick);   /* neither: speak of the pick */
        }
    return s_row[MM6].ok ? s_boot : given;
}
int mm6_files_option(const char *name, const char *value)
{
    for (int row = 0; row < MM6; ++row)
        if (!strcmp(name, k_row[row].option)) return s_window || use_rom(row, value);   /* (in a window mm6_files_find took it) */
    for (int i = 0; i < DIRS; ++i)
        if (!strcmp(name, k_dir[i].option)) {
            if (i != DIR_ROCK) return s_window || headless_dir(i, value);
            if (!s_window) mm6_select_scan_rockman(value);
            return 1;
        }
    return -1;
}

/* ---- what is missing ------------------------------------------------------ */
static int have(int row)
{
    if (s_window) return s_row[row].ok;
    switch (row) {
    case 0: return mm6_crossover_has_mm1();
    case 1: return mm6_crossover_has_mm2();
    case 2: return mm6_crossover_has_mm3();
    case 3: return mm6_crossover_has_mm4();
    case 4: return mm6_crossover_has_mm5();
    case MM6: return !s_no_mm6;                         /* (an image that is named was checked by the engine) */
    default: return 1;                                  /* (Rockman 7 FC, Mega Man 9 and 10 are not asked for) */
    }
}
/* the downloads that are not in the folder, by name: "Hero Mode, Endless Attack" */
static const char *missing_dlc(int row)
{
    static char text[160];
    int n = 0;
    text[0] = 0;
    for (int i = 0; i < MM6X_WII_DLC; ++i) {
        const char *name;
        if (!mm6_crossover_wii_dlc(wii_game(row), i, &name)) n += snprintf(text + n, sizeof text - (size_t)n, "%s%s", n ? ", " : "", name);
    }
    return text;
}
/* a game that is missing, while the folder has a release of it that cannot be used: "The European version can't be used" */
static const char *other_release(int row)
{
    static char text[80];
    if (!s_other[row]) return NULL;
    snprintf(text, sizeof text, "The %s version can't be used", s_other[row]);
    return text;
}
/* why a game of the list is not there, for the player */
static const char *why_not(int row)
{
    if (row == ROCK) {
        static char some[64];
        const unsigned missing = mm6_lang_missing();
        int n = snprintf(some, sizeof some, "Optional. Missing: Rockman");
        for (int g = 0; g < NES; ++g) if (missing >> g & 1) n += snprintf(some + n, sizeof some - (size_t)n, "%s%d", n > 26 ? ", " : " ", g + 1);
        return missing == (1u << NES) - 1 ? "Optional: for Japanese and Rockman names" : some;
    }
    static char text[200];
    if (s_row[row].refused) return "The file on the command line is not this game";
    if (row < NES) return s_row[row].pick[0] ? "The picked file is gone or has changed" : other_release(row) ? other_release(row) : "Not found";
    if (row == FC7) switch (mm6_rm7_found()) {
        case RM7_PART: return "Files are missing or changed, or not version final2";
        case RM7_PACKED: return "Still packed: unpack it, or use the .zip";
        default: return s_row[row].pick[0] ? "The picked folder is gone or has changed" : "Not found";
    }
    switch (mm6_crossover_has_wii(wii_game(row))) {
    case -2: snprintf(text, sizeof text, "DLC missing: %s", missing_dlc(row)); return text;
    case -1:
        switch (mm6_wii_found(wii_game(row))) {
        case MM6_WII_PART: return "Files are missing or changed";
        case MM6_WII_SWAPPED: return row == WII9 ? "The folder holds Mega Man 10" : "The folder holds Mega Man 9";
        case MM6_WII_WAD: return "Still a .wad: unpack it first";
        case MM6_WII_ZIP: return "Still zipped: unpack it first";
        case MM6_WII_CRYPT: return "The files are still encrypted";
        default: return s_row[row].pick[0] ? "The picked folder is gone or has changed" : "Not found";
        }
    default: return "Not found";
    }
}
bool mm6_files_ready(void *ctx, bool tell)
{
    (void)ctx;
    char text[8192];
    int n = snprintf(text, sizeof text, "Mega Man NES Remix needs Mega Man 1 to 6 (USA), 9 and 10 with their downloads (DLC), and the free fan game Rockman 7 FC.\n\nMissing:\n");
    unsigned missing = 0;
    for (int row = 0; row < ROWS; ++row) {
        if (have(row)) continue;
        missing |= 1u << row;
        const char *why = s_window ? why_not(row) : "Not found";
        n += snprintf(text + n, sizeof text - (size_t)n, "  %s%s%s\n", k_row[row].full, strcmp(why, "Not found") ? ": " : "", strcmp(why, "Not found") ? why : "");
    }
    if (!missing || !tell) return !missing;
    if (!s_dir[DIR_ROMS][0]) beside_program(s_dir[DIR_ROMS], sizeof s_dir[0], k_dir[DIR_ROMS].name);
    if (missing & ((1u << NES) - 1)) n += snprintf(text + n, sizeof text - (size_t)n, "\nPut the .nes files, under any name, in this folder:\n%s\n", s_dir[DIR_ROMS]);
    if (missing >> FC7 & 1) n += snprintf(text + n, sizeof text - (size_t)n, "\nPut your download of Rockman 7 FC, the .zip or its files, in this folder (the README says where to get it):\n%s\n", s_dir[DIR_MM7]);
    for (int row = WII9; row <= WII10; ++row)
        if (missing >> row & 1) n += snprintf(text + n, sizeof text - (size_t)n, "\nPut your unpacked %s, with its DLC, in this folder:\n%s\n", k_row[row].label, s_dir[dir_of(row)]);
    if (s_window) snprintf(text + n, sizeof text - (size_t)n, "\nOr pick them in the launcher.\n");
    fprintf(stderr, "[remix] %s\n", text);
    if (!cyc_mod_headless()) cyc_sdl_error_box("Mega Man NES Remix: games missing", text);
    return false;
}
void mm6_files_power(void)
{
    const char *seven = cyc_mod_headless() && !s_running && !mm6_rm7_ready() ? getenv("MM6_MM7_DIR") : NULL;
    if (seven) headless_dir(DIR_MM7, seven);
    if (!s_running++ && !mm6_files_ready(NULL, true)) exit(1);
}

/* ---- config.ini [Game] ---------------------------------------------------- */
void mm6_files_load_setting(void *ctx, const char *key, const char *value)
{
    (void)ctx;
    for (int row = 0; row < ALL; ++row)
        if (!strcmp(key, k_row[row].key)) snprintf(s_row[row].pick, sizeof s_row[row].pick, "%s", value);
}
void mm6_files_save_settings(void *ctx, FILE *f)
{
    (void)ctx;
    int any = 0;
    for (int row = 0; row < ALL; ++row) any |= s_row[row].pick[0];
    if (any) fprintf(f, "# the games picked in the launcher; one that is not here is looked for in the folders\n");
    for (int row = 0; row < ALL; ++row) if (s_row[row].pick[0]) fprintf(f, "%s = %s\n", k_row[row].key, s_row[row].pick);
}

/* ---- the launcher --------------------------------------------------------- */
#ifdef CYC_WITH_RECOMP_UI
static int row_get(void *ctx, int row, RecompLauncherCGameFile *out)
{
    (void)ctx;
    snprintf(out->label, sizeof out->label, "%s", k_row[row].label);
    out->ok = s_row[row].ok;
    out->folder = row >= NES;
    out->boot = row == MM6;
    snprintf(out->status, sizeof out->status, "%s", !out->ok ? why_not(row) : row == FC7 || row == ROCK ? "" : row >= NES ? "+ DLC" : s_row[row].release);   /* (a folder is ok with all its downloads) */
    out->optional = row == ROCK;
    const char *path = out->ok && row == MM6 ? s_boot : out->ok || row >= NES ? s_row[row].path : s_row[row].pick;   /* (the launcher starts this one) */
#ifdef _WIN32
    const DWORD n = row >= NES && path[0] ? GetFullPathNameA(path, sizeof out->path, out->path, NULL) : 0;   /* ("mm9" beside the program) its dialog opens there only by the full name */
    if (n && n < sizeof out->path) return 0;
#endif
    snprintf(out->path, sizeof out->path, "%s", path);
    return 0;
}
static int choose(int row, const char *path, char *error, size_t cap)
{
    if (strlen(path) >= PATH_CAP || strpbrk(path, "\r\n")) { snprintf(error, cap, "The path of this file is too long to be remembered."); return 1; }
    if (row == ROCK) {
        mm6_lang_forget_roms();
        const unsigned there = mm6_select_scan_rockman(path);
        if (!there) {
            find_rockman();                             /* what was there stays */
            snprintf(error, cap, "No Japanese version of Mega Man 1 to 6 is in that folder. (Zipped ones have to be unpacked.)");
            return 1;
        }
    } else if (row < NES) {
        size_t n;
        Mm6RomFact is;
        uint8_t *d = mm6_rom_read(path, &n, &is);
        free(d);
        if (is.kind != MM6_ROM_USA || is.game != row + 1 || !use_rom(row, path)) {
            const char *full = k_row[row].full;
            if (!d) snprintf(error, cap, "That file can't be read, or is no NES game. This row needs %s.", full);
            else if (is.kind == MM6_ROM_PACKED) snprintf(error, cap, "That file is still zipped. Unpack it first, then pick the .nes file in it.");
            else if (is.kind == MM6_ROM_OTHER) snprintf(error, cap, "That is the %s version of %s. The remix plays the USA version of the NES games.%s", is.label, k_row[is.game - 1].label, strcmp(is.label, "Japanese") ? "" : " The Japanese ones go in the last row.");
            else if (is.kind == MM6_ROM_USA && is.game != row + 1) snprintf(error, cap, "That file is %s. This row needs %s.", k_row[is.game - 1].label, full);
            else if (is.kind == MM6_ROM_USA) snprintf(error, cap, "The folder of the saves can't be written to:\n%s", s_boot);
            else snprintf(error, cap, "That file is not %s, or its data was changed: a hack, a translation or a bad copy. (%lu bytes)", full, (unsigned long)n);
            return 1;
        }
    } else {
        char before[sizeof s_row[row].path];
        memcpy(before, s_row[row].path, sizeof before);
        if (!use_folder(row, path)) {
            const char *name = k_row[row].label, *other = k_row[row == WII9 ? WII10 : WII9].label;
            if (row == FC7) switch (mm6_rm7_found()) {
            case RM7_PART: snprintf(error, cap, "%s is there, but some of its files are missing or changed, or it is not version final2. Download it again: the README says where.", name); break;
            case RM7_PACKED: snprintf(error, cap, "The game in that folder is still packed. Unpack it first, or use the .zip: that one can stay as it is."); break;
            case RM7_HUGE: snprintf(error, cap, "%s was not found: that folder holds too many files to look through. Put the .zip in a folder of its own and pick that.", name); break;
            default: snprintf(error, cap, "%s is not in that folder, nor in the folders inside it. Pick the folder that holds Rockman7FC.zip or the unpacked game.", name); break;
            }
            else if (mm6_crossover_has_wii(wii_game(row)) == -2) snprintf(error, cap, "%s is there, but not all of its DLC. Missing: %s. Put the DLC in the same folder.", name, missing_dlc(row));
            else switch (mm6_wii_found(wii_game(row))) {
            case MM6_WII_PART: snprintf(error, cap, "Some files of %s are missing in that folder, or were changed. Unpack the game again.", name); break;
            case MM6_WII_SWAPPED: snprintf(error, cap, "That folder holds %s. This row needs %s.", other, name); break;
            case MM6_WII_WAD: snprintf(error, cap, "That folder holds .wad files, which the remix can't read. Unpack them first: the README says how."); break;
            case MM6_WII_ZIP: snprintf(error, cap, "The files in that folder are still zipped. Unpack them first."); break;
            case MM6_WII_CRYPT: snprintf(error, cap, "The files in that folder are still encrypted. Unpack the .wad with a tool that also decrypts it: the README says how."); break;
            case MM6_WII_HUGE: snprintf(error, cap, "%s was not found: that folder holds too many files to look through. Pick the folder of the game itself.", name); break;
            default: snprintf(error, cap, "%s is not in that folder, nor in the folders inside it.", name); break;
            }
            use_folder(row, before);                    /* what was there stays */
            return 1;
        }
    }
#ifdef __ANDROID__
    /* The picker made a copy, for this look only: the right game moves to its place in the app's folder. */
    static char kept[PATH_CAP];
    char name[64];                                      /* (its own name could be another game's too) */
    snprintf(name, sizeof name, "%s.nes", k_row[row].label);
    if (!mm6_android_keep(path, k_dir[dir_of(row)].name, row < NES ? name : NULL, kept, sizeof kept) ||
        !(row == ROCK || (row < NES ? use_rom(row, kept) : use_folder(row, kept)))) {
        snprintf(error, cap, "The game could not be copied. Is the storage full?");
        s_row[row].ok = 0;
        return 1;
    }
    path = kept;
#endif
    snprintf(s_row[row].pick, sizeof s_row[row].pick, "%s", path);
    s_row[row].refused = 0;
    if (row == ROCK) find_rockman();
    return 0;
}
static int row_choose(void *ctx, int row, const char *path, char *error, size_t cap)
{
    (void)ctx;
    int refused = choose(row, path, error, cap);
#ifdef __ANDROID__
    mm6_android_clean();
#endif
    return refused;
}
static const char *rows_locked(void *ctx) { (void)ctx; return s_running ? "To change the games, quit and start again." : NULL; }
/* the two settings of OPTIONS -> GAMEPLAY about the texts (user, 2026-12-31: in the launcher too); Rockman's names and Japanese need the Japanese
 * games. One place keeps them, the remix's settings file: here before the game has read it */
#define JAPANESE "Japanese"
static const char *const k_names[] = {"Mega Man", "Rockman"}, *s_language[MM6_LANGS] = {"English", JAPANESE, "Spanish (Latin America)", "Spanish (Spain)"};
static const RecompLauncherCGameChoice k_choice[] = {
    {"Localization", k_names, 2, "Whose names and titles: Mega Man, Proto Man and Bass, or Rockman, Blues and Forte. Online matches always have Mega Man's."},
    {"Language", s_language, MM6_LANGS, "The language of the game's texts. All but English are machine translations. Online matches are always in English."}};
static const char *const k_choice_key[] = {"localization", "language"};
static int choice_get(void *ctx, int i)
{
    static int s_read;
    (void)ctx;
    if (!s_read && !s_running) { s_read = 1; mm6_lang_restore(mm6_save_setting(k_choice_key[1]), mm6_save_setting(k_choice_key[0])); }
    const int value = i ? mm6_lang_setting(-1) : mm6_lang_rockman_setting(-1);
    s_language[MM6_LANG_JAPANESE] = mm6_lang_missing() ? JAPANESE " (needs Rockman 1-6)" : JAPANESE;
    return mm6_lang_missing() && (!i || value == MM6_LANG_JAPANESE) ? 0 : value;
}
static void choice_set(void *ctx, int i, int value)
{
    (void)ctx;
    if (i && value == MM6_LANG_JAPANESE && mm6_lang_missing()) return;      /* (the choice says why) */
    mm6_lang_restore(i ? value : -1, i ? -1 : value);
    mm6_save_setting_put(k_choice_key[i], value);
}
static const char *choice_locked(void *ctx, int i)
{
    (void)ctx;
    return !i && mm6_lang_missing() ? "This needs the Japanese versions of Mega Man 1 to 6 as well: the row Rockman 1-6 under GAMES." :
           s_running ? "Change this in the game: OPTIONS, GAMEPLAY." : NULL;
}
static const char *const k_nes[] = {"*.nes", "*.NES"};
const RecompLauncherCGameFiles mm6_files_list = {.heading = "GAMES", .count = ALL, .patterns = k_nes, .pattern_count = 2, .filter_description = "NES game",
    .get = row_get, .choose = row_choose, .locked = rows_locked, .choices = k_choice, .choice_count = 2, .choice_get = choice_get, .choice_set = choice_set, .choice_locked = choice_locked, .hint =
#ifdef __ANDROID__
    "Pick each game. The app keeps its own copy. Rockman 7 FC is a free download: the README has the link."
#else
    "Pick each game. Rockman 7 FC is a free download: the README has the link."
#endif
    };
#endif

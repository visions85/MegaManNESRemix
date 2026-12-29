/* mm6_versions.c: which game a file is, whatever its header, release or place. */
#ifndef MM6_VERSIONS_H
#define MM6_VERSIONS_H
#include <stddef.h>
#include <stdint.h>

/* A NES file: malloc'd, or NULL when it cannot be read. One the remix can use comes back as the plain USA image, whatever its header
 * was and also when it is the Virtual Console's or the Legacy Collection's; any other as it is. fact (may be NULL): */
enum { MM6_ROM_UNKNOWN, MM6_ROM_USA, MM6_ROM_OTHER, MM6_ROM_PACKED };   /* OTHER: known, not usable (label: "European"); PACKED: a .zip, .7z or .rar */
typedef struct { int kind, game; const char *label; int plain; } Mm6RomFact;   /* game 1-6, 0 unknown; label: the release, "" plain USA; plain: the file is the image, byte for byte */
uint8_t *mm6_rom_read(const char *path, size_t *size, Mm6RomFact *fact);
uint8_t *mm6_rom_payload(const char *path, int game, size_t size);   /* that game's data without the header, NULL: another file */

/* Mega Man 9 / 10: a folder is searched, with the folders in it, for the files the remix reads: on their own or inside the .app archives,
 * of any region. They are known by their contents. */
void mm6_wii_open(int game, const char *dir);          /* what an earlier folder had is forgotten */
void mm6_wii_close(int game);
uint8_t *mm6_wii_file(int game, uint32_t size, uint32_t fnv, uint32_t *got);   /* malloc'd, the USA file's bytes; NULL not there. size 0: any */
enum { MM6_WII_NOTHING, MM6_WII_PART, MM6_WII_SWAPPED, MM6_WII_WAD, MM6_WII_ZIP, MM6_WII_CRYPT, MM6_WII_HUGE };
int mm6_wii_found(int game);                           /* why the game is not complete: some of its files or changed ones, the other game's, still packed, still encrypted, too many files to look through */
/* Every file in a folder and the folders in it (six deep, 20000 entries: *looks counts them on) */
void mm6_files_walk(const char *dir, int depth, int *looks, void (*file)(void *ctx, const char *path, const char *name, uint32_t size), void *ctx);
#endif

/* mm6_selfupdate.c - the game updates itself (user, 2026-12-30: "Update now"; since 2027-01-01 on a screen of the game's, mm6_upscreen.c)
 *
 * What is downloaded: the release's own files, the ones players download. SHA256SUMS.txt names each with its hash, and SHA256SUMS.txt.sig
 * is its signature with the key whose public half is below (tools/crossover/sign_release.sh). The names hold the version, so an old release
 * under a new number is refused too. Nothing is unpacked before both are right.
 *
 * Windows and Linux: the program's folder also holds the player's saves, settings and games. So a packed release has a list of its own files,
 * program-files.txt (hash, name), and only those are touched. Everything happens in the folder "update" beside the program, on one disk:
 *   new/      the new version, unpacked, each file read back and compared with its list, and its program started once (MM6_UPDATE_TRY)
 *   journal   what is about to be done, a line a file: R replace, N new, D no longer there. The program itself comes last.
 *   old/      what was replaced
 *   done      the journal when everything is in place; the next start removes the folder
 *   again     the new version is started by this one: it goes straight to the game, without the launcher (mm6_selfupdate_again)
 * A program that finds a journal at its start was cut off in between, and undoes it. On Linux each step leaves the old or the new file, never
 * none. On Windows, where a running program can be renamed but not replaced, there is a moment without; Play.bat brings back what is missing.
 * Without program-files.txt (somebody's own build) or in a folder that cannot be written, the launcher shows the download page as before.
 *
 * Linux, as an AppImage: one file, with nothing of the player's in it. The new one is downloaded beside it, started once, and takes its place in
 * one step, under the name the player's file has. The start script says where the file is (MM6_APPIMAGE, tools/appimage/AppRun).
 *
 * Mac: the app holds nothing of the player's. The new one is copied beside it and the two change places in one step.
 * Android: the app hands the .apk to Android's own installer, which asks the player and compares the signing keys. */
#include "mm6_selfupdate.h"

#ifdef CYC_WITH_RECOMP_UI
#include "launcher_cover.h"
#include "mm6_ed25519.h"
#include "mm6_rm7fc.h"
#include "mod_runtime.h"
#include "netplay/nes_netplay_identity.h"
#include "recomp_launcher.h"
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
#endif
#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <sys/sysctl.h>
#endif
#ifdef __ANDROID__
#include "mm6_android.h"
#endif

/* the public half of the key; the private one is on the maker's computer alone */
static const uint8_t k_key[32] = {
#include "mm6_update_key.inc"
};
#define FROM "https://github.com/visions85/MegaManNESRemix/releases/download"
#define LIST "program-files.txt"
#if defined(_WIN32)
#define PROGRAM "MegaManNESRemix.exe"
#else
#define PROGRAM "MegaManNESRemix"
#endif
enum { P = 1400, NAME = 260, VERSION = 24 };

static char s_home[P];                                  /* the program's folder, ends in '/'; on a Mac the app, as an AppImage its file: they do not */
static char s_work[P];                                  /* the folder for all this, ends in '/' */
static char s_cwd[P];                                   /* where the program was started */
#if defined(__linux__) && !defined(__ANDROID__)
static int s_image;                                     /* this is an AppImage */
#else
enum { s_image = 0 };
#endif
static char s_version[VERSION];
static double s_size;
static SDL_Thread *s_thread;
static SDL_atomic_t s_stop, s_running, s_restart;
static int s_again;                                     /* this start comes from an update */
static SDL_SpinLock s_lock;
static struct { int state, can_stop; float fraction; char text[256]; } s_now;

static void say(int state, float fraction, int can_stop, const char *text)
{
    SDL_AtomicLock(&s_lock);
    s_now.state = state;
    s_now.fraction = fraction;
    s_now.can_stop = can_stop;
    snprintf(s_now.text, sizeof s_now.text, "%s", text);
    SDL_AtomicUnlock(&s_lock);
}
static void busy(const char *text) { say(RECOMP_LAUNCHER_UPDATE_BUSY, -1, 0, text); }
void mm6_selfupdate_status(RecompLauncherCUpdateStatus *out)
{
    static char text[sizeof s_now.text];                /* (the launcher's thread alone comes here) */
    SDL_AtomicLock(&s_lock);
    out->state = s_now.state;
    out->fraction = s_now.fraction;
    out->can_stop = s_now.can_stop;
    memcpy(text, s_now.text, sizeof text);
    SDL_AtomicUnlock(&s_lock);
    out->text = text;
}
int mm6_selfupdate_now(char *text, size_t cap, float *fraction)
{
    SDL_AtomicLock(&s_lock);
    const int state = s_now.state;
    *fraction = s_now.fraction;
    snprintf(text, cap, "%s", s_now.text);
    SDL_AtomicUnlock(&s_lock);
    return state;
}
int mm6_selfupdate_can_stop(void) { SDL_AtomicLock(&s_lock); const int v = s_now.state == RECOMP_LAUNCHER_UPDATE_BUSY && s_now.can_stop; SDL_AtomicUnlock(&s_lock); return v; }
_Static_assert((int)MM6_UP_BUSY == RECOMP_LAUNCHER_UPDATE_BUSY && (int)MM6_UP_FAILED == RECOMP_LAUNCHER_UPDATE_FAILED && (int)MM6_UP_CLOSE == RECOMP_LAUNCHER_UPDATE_CLOSE && (int)MM6_UP_DONE == RECOMP_LAUNCHER_UPDATE_DONE, "the same numbers");

#if !defined(_WIN32) && !defined(__ANDROID__)
static int spawn(const char *const *argv, const char *version, int seconds);
#endif

/* ---- files: names are UTF-8 with '/' on every system ---------------------------------------------------------------------------------- */
static int join(char out[P], const char *a, const char *b) { return snprintf(out, P, "%s%s", a, b) < P; }
#ifdef _WIN32
static int wide(const char *path, wchar_t out[P])
{
    if (!MultiByteToWideChar(CP_UTF8, 0, path, -1, out, P)) return 0;
    for (wchar_t *w = out; *w; ++w) if (*w == L'/') *w = L'\\';
    return 1;
}
static int is_there(const char *path) { wchar_t w[P]; return wide(path, w) && GetFileAttributesW(w) != INVALID_FILE_ATTRIBUTES; }
static double size_of(const char *path)                 /* (also of a file another program is writing) */
{
    wchar_t w[P];
    LARGE_INTEGER n = {0};
    HANDLE f = wide(path, w) ? CreateFileW(w, FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, 0, NULL) : INVALID_HANDLE_VALUE;
    if (f == INVALID_HANDLE_VALUE) return 0;
    GetFileSizeEx(f, &n);
    CloseHandle(f);
    return (double)n.QuadPart;
}
static int make_dir(const char *path) { wchar_t w[P]; return wide(path, w) && (CreateDirectoryW(w, NULL) || GetLastError() == ERROR_ALREADY_EXISTS); }
/* A virus scanner holds a new file for a moment. */
static int move_file(const char *from, const char *to)
{
    wchar_t a[P], b[P];
    if (!wide(from, a) || !wide(to, b)) return 0;
    for (int i = 0; i < 50; ++i) {
        if (MoveFileExW(a, b, MOVEFILE_WRITE_THROUGH)) return 1;
        const DWORD e = GetLastError();
        if (e != ERROR_ACCESS_DENIED && e != ERROR_SHARING_VIOLATION && e != ERROR_LOCK_VIOLATION) return 0;
        Sleep(100);
    }
    return 0;
}
static int remove_file(const char *path)
{
    wchar_t w[P];
    if (!wide(path, w)) return 0;
    SetFileAttributesW(w, FILE_ATTRIBUTE_NORMAL);
    return DeleteFileW(w) || GetLastError() == ERROR_FILE_NOT_FOUND || GetLastError() == ERROR_PATH_NOT_FOUND;
}
static int settle(const char *path)                     /* on the disk now, not only in memory */
{
    wchar_t w[P];
    HANDLE f = wide(path, w) ? CreateFileW(w, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL) : INVALID_HANDLE_VALUE;
    if (f == INVALID_HANDLE_VALUE) return 0;
    const int ok = FlushFileBuffers(f) != 0;
    CloseHandle(f);
    return ok;
}
static int remove_tree(const char *path)
{
    wchar_t w[P];
    char all[P];
    WIN32_FIND_DATAW e;
    if (!is_there(path)) return 1;
    if (wide(path, w) && !(GetFileAttributesW(w) & FILE_ATTRIBUTE_DIRECTORY)) return remove_file(path);
    int ok = 1;
    HANDLE d = join(all, path, "/*") && wide(all, w) ? FindFirstFileW(w, &e) : INVALID_HANDLE_VALUE;
    if (d != INVALID_HANDLE_VALUE) {
        do {
            char name[NAME * 3], sub[P];
            if (!wcscmp(e.cFileName, L".") || !wcscmp(e.cFileName, L"..")) continue;
            if (!WideCharToMultiByte(CP_UTF8, 0, e.cFileName, -1, name, sizeof name, NULL, NULL) || snprintf(sub, P, "%s/%s", path, name) >= P) { ok = 0; continue; }
            const int dir = (e.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && !(e.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT);
            if (!(dir ? remove_tree(sub) : remove_file(sub))) ok = 0;
        } while (FindNextFileW(d, &e));
        FindClose(d);
    }
    return wide(path, w) && RemoveDirectoryW(w) && ok;
}
static HANDLE s_guard = INVALID_HANDLE_VALUE;
static int guard(const char *path)                      /* one copy of the game at a time */
{
    wchar_t w[P];
    s_guard = wide(path, w) ? CreateFileW(w, GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL) : INVALID_HANDLE_VALUE;
    return s_guard != INVALID_HANDLE_VALUE;
}
static void unguard(void) { if (s_guard != INVALID_HANDLE_VALUE) CloseHandle(s_guard); s_guard = INVALID_HANDLE_VALUE; }
static int can_write_here(void)
{
    wchar_t w[P];
    char path[P];
    HANDLE f = join(path, s_home, "update-test.tmp") && wide(path, w)
        ? CreateFileW(w, GENERIC_WRITE | DELETE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, NULL) : INVALID_HANDLE_VALUE;
    if (f == INVALID_HANDLE_VALUE) return 0;
    CloseHandle(f);
    return 1;
}
#else
static int is_there(const char *path) { struct stat st; return lstat(path, &st) == 0; }
static double size_of(const char *path) { struct stat st; return stat(path, &st) ? 0 : (double)st.st_size; }
static int make_dir(const char *path) { return mkdir(path, 0755) == 0 || errno == EEXIST; }
static int move_file(const char *from, const char *to) { return rename(from, to) == 0; }
static int remove_file(const char *path) { return unlink(path) == 0 || errno == ENOENT; }
static int settle(const char *path)
{
    const int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return 0;
    const int ok = fsync(fd) == 0;
    close(fd);
    return ok;
}
static int remove_tree(const char *path)
{
    struct stat st;
    if (lstat(path, &st)) return 1;
    DIR *d = S_ISDIR(st.st_mode) ? opendir(path) : NULL;
    if (!d) return remove(path) == 0;
    int ok = 1;
    for (struct dirent *e; (e = readdir(d));) {
        char sub[P];
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        if (snprintf(sub, P, "%s/%s", path, e->d_name) >= P || !remove_tree(sub)) ok = 0;
    }
    closedir(d);
    return rmdir(path) == 0 && ok;
}
static int s_guard = -1;
static int guard(const char *path)
{
    s_guard = open(path, O_WRONLY | O_CREAT | O_CLOEXEC, 0644);
    if (s_guard >= 0 && flock(s_guard, LOCK_EX | LOCK_NB)) { close(s_guard); s_guard = -1; }
    return s_guard >= 0;
}
static void unguard(void) { if (s_guard >= 0) close(s_guard); s_guard = -1; }
static int can_write_beside(const char *path)           /* the folder PATH is in */
{
    char folder[P];
    snprintf(folder, P, "%s", path);
    char *cut = strrchr(folder, '/');
    if (!cut) return 0;
    cut[cut == folder] = 0;                             /* ("/" itself stays) */
    return access(folder, W_OK) == 0;
}
#ifndef __APPLE__
static int can_write_here(void) { return s_image ? can_write_beside(s_home) : access(s_home, W_OK) == 0; }
#endif
#endif

static uint8_t *load(const char *path, size_t *n) { return SDL_LoadFile(path, n); }   /* a 0 behind it; SDL_free */
static int save(const char *path, const void *data, size_t n)
{
    SDL_RWops *f = SDL_RWFromFile(path, "wb");
    if (!f) return 0;
    const int all = !n || SDL_RWwrite(f, data, 1, n) == n;
    return !SDL_RWclose(f) && all;
}
static int make_parents(const char *base, const char *name)   /* the folders of NAME below BASE */
{
    char path[P];
    for (const char *s = name; (s = strchr(s, '/')); ++s)
        if (snprintf(path, P, "%s%.*s", base, (int)(s - name), name) >= P || !make_dir(path)) return 0;
    return 1;
}
static void hash_text(const uint8_t *data, size_t n, char out[65])
{
    uint8_t h[32];
    nes_sha256(data, n, h);
    for (int i = 0; i < 32; ++i) snprintf(out + 2 * i, 3, "%02x", h[i]);
}
static int has_hash(const char *path, const char *hash)
{
    size_t n = 0;
    char is[65];
    uint8_t *d = load(path, &n);
    if (!d) return 0;
    hash_text(d, n, is);
    SDL_free(d);
    return !strcmp(is, hash);
}
/* The next line of a list as sha256sum writes it: 64 digits, two spaces, a name. NULL at the end or at anything else. */
static const char *next_line(const char *s, char hash[65], char name[NAME])
{
    if (strspn(s, "0123456789abcdef") != 64 || s[64] != ' ' || (s[65] != ' ' && s[65] != '*')) return NULL;
    memcpy(hash, s, 64);
    hash[64] = 0;
    s += 66;
    const size_t n = strcspn(s, "\r\n");
    if (!n || n >= NAME) return NULL;
    memcpy(name, s, n);
    name[n] = 0;
    s += n;
    return s + strspn(s, "\r\n");
}
/* A name that stays below the folder it is put in. */
static int is_plain(const char *name)
{
    for (const char *s = name;; ) {
        const size_t n = strcspn(s, "/");
        if (!n || (s[0] == '.' && (n == 1 || (n == 2 && s[1] == '.')))) return 0;
        for (size_t i = 0; i < n; ++i) if ((unsigned char)s[i] < 32 || strchr("\\:*?\"<>|", s[i])) return 0;
        if (!s[n]) return 1;
        s += n + 1;
    }
}

/* ---- the download --------------------------------------------------------------------------------------------------------------------- */
static const char *s_loading;                           /* the file that grows, when there is something to tell about it */
static int stopped(void *unused)
{
    (void)unused;
    if (s_loading) {
        const double mb = 1024 * 1024, have = size_of(s_loading);
        char text[200];
        if (s_size > 0) snprintf(text, sizeof text, "Downloading version %s: %.1f of %.1f MB", s_version, have / mb, s_size / mb);
        else snprintf(text, sizeof text, "Downloading version %s: %.1f MB", s_version, have / mb);
        say(RECOMP_LAUNCHER_UPDATE_BUSY, s_size > 0 ? (float)(have / s_size) : -1, 1, text);
    }
    return SDL_AtomicGet(&s_stop);
}
/* 0: it is there. Else as launcher_cover_download_curl: 1 the server has no such file, 2 no luck, 3 no curl on this system. */
static int fetch(const char *name, const char *to)
{
    char url[400];
    const char *test = mm6_update_test();
    if (snprintf(url, sizeof url, "%s/v%s/%s", test ? test : FROM, s_version, name) >= (int)sizeof url) return 2;
#ifdef __ANDROID__
    return mm6_android_download(url, to, stopped);
#else
    return launcher_cover_download_curl(url, to, stopped, NULL);
#endif
}
/* The release's file for this system, checked, in PATH. */
static int get_release(char path[P], char *why, size_t cap)
{
    char file[NAME], sums[P], sig[P], hash[65], name[NAME];
    size_t n = 0, ns = 0;
    if (!mm6_selfupdate_file(s_version, file, sizeof file) || !join(path, s_work, file) || !join(sums, s_work, MM6_UPDATE_SIGNED) || !join(sig, s_work, MM6_UPDATE_SIGNED ".sig")) return 0;
    say(RECOMP_LAUNCHER_UPDATE_BUSY, -1, 1, "Asking for the new version...");
    int r = fetch(MM6_UPDATE_SIGNED, sums);
    if (!r) r = fetch(MM6_UPDATE_SIGNED ".sig", sig);
    if (r) {
        snprintf(why, cap, "%s", r == 3 ? "This system has no curl, which the download needs." : "The download did not work. Try again later.");
        return 0;
    }
    char *text = (char *)load(sums, &n);
    uint8_t *mark = load(sig, &ns);
    int ok = text && mark && ns == 64 && mm6_ed25519_ok(mark, text, n, k_key);
    if (ok) {
        const char *s = text;
        for (ok = 0; !ok && (s = next_line(s, hash, name));) ok = !strcmp(name, file);
    }
    SDL_free(text);
    SDL_free(mark);
    if (!ok) {
        snprintf(why, cap, "The new version is not signed by the maker of the game. Nothing was changed.");
        return 0;
    }
    if (has_hash(path, hash)) return 1;                 /* (from an earlier try) */
    s_loading = path;
    r = fetch(file, path);
    s_loading = NULL;
    if (r) { snprintf(why, cap, "The download did not work. Try again later."); return 0; }
    busy("Checking the new version...");
    if (has_hash(path, hash)) return 1;
    remove_file(path);
    snprintf(why, cap, "The download arrived damaged. Try again.");
    return 0;
}

/* ---- Windows and Linux ---------------------------------------------------------------------------------------------------------------- */
#if !defined(__APPLE__) && !defined(__ANDROID__)
static unsigned le16(const uint8_t *p) { return p[0] | (unsigned)p[1] << 8; }
static uint32_t le32(const uint8_t *p) { return le16(p) | (uint32_t)le16(p + 2) << 16; }

/* One file of the archive, below its one top folder, into new/ */
static int unpack_file(const char *name, const uint8_t *data, size_t n, int program)
{
    char base[P], path[P];
    const char *in = strchr(name, '/');
    if (!in || !in[1]) return 1;                        /* the top folder itself */
    ++in;
    if (in[strlen(in) - 1] == '/') return 1;            /* a folder: made with its files */
    if (!is_plain(in) || !join(base, s_work, "new/") || !join(path, base, in) || !make_parents(base, in) || !save(path, data, n)) return 0;
#ifdef _WIN32
    (void)program;
#else
    if (program && chmod(path, 0755)) return 0;
#endif
    return settle(path);
}
#ifdef _WIN32
static int unpack(const uint8_t *d, size_t size)        /* a .zip: mm6_rm7fc.c's zip() has the layout */
{
    size_t end = size >= 22 ? size - 22 : 0;
    while (end && le32(d + end) != 0x06054B50u) --end;
    if (!end) return 0;
    size_t p = le32(d + end + 16);
    const size_t stop = p + le32(d + end + 12);
    int count = 0;
    for (; p + 46 <= stop && stop <= end && le32(d + p) == 0x02014B50u; p += 46 + le16(d + p + 28) + le16(d + p + 30) + le16(d + p + 32)) {
        const unsigned how = le16(d + p + 10), len = le16(d + p + 28);
        const size_t in = le32(d + p + 20), out = le32(d + p + 24), at = le32(d + p + 42);
        char name[NAME + 80];
        if ((how && how != 8) || len >= sizeof name || p + 46 + len > stop || at + 30 > size || le32(d + at) != 0x04034B50u) return 0;
        memcpy(name, d + p + 46, len);
        name[len] = 0;
        const size_t from = at + 30 + le16(d + at + 26) + le16(d + at + 28);
        if (from + in > size || out > 1u << 29) return 0;
        uint8_t *plain = how ? malloc(out + 1) : NULL;
        int ok = how ? plain && (!out || mm6_inflate(d + from, in, plain, out)) : in == out;
        ok = ok && unpack_file(name, how ? plain : d + from, out, 0);
        free(plain);
        if (!ok) return 0;
        ++count;
    }
    return count > 0;
}
#else
static size_t octal(const uint8_t *s, int n)
{
    size_t v = 0;
    for (; n > 0 && *s == ' '; --n) ++s;
    for (; n > 0 && *s >= '0' && *s <= '7'; --n) v = v * 8 + (size_t)(*s++ - '0');
    return v;
}
static int unpack(const uint8_t *z, size_t size)        /* a .tar.gz as GNU tar and gzip write it */
{
    if (size < 18 || z[0] != 0x1F || z[1] != 0x8B || z[2] != 8 || z[3] & ~8) return 0;
    size_t from = 10;
    if (z[3] & 8) { while (from < size && z[from]) ++from; ++from; }   /* its name */
    const size_t out = le32(z + size - 4);
    uint8_t *d = from + 8 < size && out && out < 1u << 29 ? malloc(out) : NULL;
    int ok = d && mm6_inflate(z + from, size - from - 8, d, out), count = 0;
    char longer[NAME + 80] = "";
    for (size_t p = 0; ok && p + 512 <= out && d[p];) {
        const uint8_t *h = d + p;
        const size_t n = octal(h + 124, 12);
        char name[NAME + 80];
        p += 512;
        if (n > out - p) { ok = 0; break; }
        if (h[156] == 'L') {                            /* the next one's name, over 100 letters */
            if (n >= sizeof longer) ok = 0;
            else { memcpy(longer, d + p, n); longer[n] = 0; }
        } else {
            if (longer[0]) snprintf(name, sizeof name, "%s", longer);
            else snprintf(name, sizeof name, "%.100s", (const char *)h);
            longer[0] = 0;
            if (h[156] == '0' || !h[156]) { ok = unpack_file(name, d + p, n, (octal(h + 100, 8) & 0111) != 0); ++count; }
        }
        p += (n + 511) & ~(size_t)511;
    }
    free(d);
    return ok && count;
}
#endif

/* Does the new program start on this computer? It says so and ends (attempt(), below). A library that is missing here would show now. */
static int starts(const char *path)
{
#ifdef _WIN32
    wchar_t w[P], line[P + 4], version[VERSION];
    STARTUPINFOW si = {.cb = sizeof si};
    PROCESS_INFORMATION pi;
    DWORD code = 1;
    if (!wide(path, w) || !wide(s_version, version)) return 0;
    swprintf(line, P + 4, L"\"%ls\"", w);
    const UINT mode = SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);   /* (no box about it: the child has the same) */
    SetEnvironmentVariableW(L"MM6_UPDATE_TRY", version);
    const BOOL ran = CreateProcessW(w, line, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi);
    SetEnvironmentVariableW(L"MM6_UPDATE_TRY", NULL);
    SetErrorMode(mode);
    if (!ran) return 0;
    if (WaitForSingleObject(pi.hProcess, 60000) == WAIT_OBJECT_0) GetExitCodeProcess(pi.hProcess, &code);   /* (a virus scanner takes its time) */
    else { TerminateProcess(pi.hProcess, 1); WaitForSingleObject(pi.hProcess, 5000); }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return code == 0;
#else
    const char *const argv[] = {path, NULL};
    return spawn(argv, s_version, 60) == 0;
#endif
}

typedef struct { char op, name[NAME]; } Step;
typedef struct { Step *step; int n, cap; } Plan;
static int plan(Plan *p, char op, const char *name)
{
    if (p->n == p->cap) {
        const int cap = p->cap ? p->cap * 2 : 128;
        Step *more = realloc(p->step, (size_t)cap * sizeof *more);
        if (!more) return 0;
        p->step = more;
        p->cap = cap;
    }
    p->step[p->n].op = op;
    snprintf(p->step[p->n++].name, NAME, "%s", name);
    return 1;
}
static int in_list(const char *list, const char *wanted)
{
    char hash[65], name[NAME];
    while (list && (list = next_line(list, hash, name))) if (!strcmp(name, wanted)) return 1;
    return 0;
}
/* What must change here. 0: the new version is not whole. */
static int make_plan(Plan *p)
{
    char path[P], here[P], keep[P], hash[65], name[NAME];
    size_t n;
    if (!join(path, s_work, "new/" LIST) || !join(here, s_home, LIST)) return 0;
    char *list = (char *)load(path, &n), *old = (char *)load(here, &n);
    const char *s = list;
    int program = 0, ok = list && old;
    while (ok && *s) {
        if (!(s = next_line(s, hash, name)) || !is_plain(name)) { ok = 0; break; }
        ok = snprintf(path, P, "%snew/%s", s_work, name) < P && join(here, s_home, name) && has_hash(path, hash);
        if (!strcmp(name, PROGRAM)) { program = 1; continue; }
        if (ok && !has_hash(here, hash)) ok = plan(p, is_there(here) ? 'R' : 'N', name);
    }
    ok = ok && program;
    for (s = old; ok && *s && (s = next_line(s, hash, name));) {
        if (!is_plain(name) || !join(here, s_home, name) || !is_there(here)) continue;
        /* A file of ours that the player has changed (play.sh, a filter): theirs stays beside it. */
        if (strcmp(name, PROGRAM) && !has_hash(here, hash)) {
            uint8_t *d = join(keep, here, ".old") ? load(here, &n) : NULL;
            if (d) save(keep, d, n);
            SDL_free(d);
        }
        if (!in_list(list, name)) ok = plan(p, 'D', name);
    }
    SDL_free(list);
    SDL_free(old);
    return ok && plan(p, 'R', LIST) && plan(p, 'R', PROGRAM);
}

typedef struct { char here[P], old[P], new[P]; } Places;
static int places(Places *x, const char *name)
{
    return join(x->here, s_home, name) && snprintf(x->old, P, "%sold/%s", s_work, name) < P && snprintf(x->new, P, "%snew/%s", s_work, name) < P;
}
static int do_step(const Step *s)
{
    Places x;
    char base[P];
    if (!places(&x, s->name)) return 0;
    if (s->op == 'N') return make_parents(s_home, s->name) && move_file(x.new, x.here);
    if (!join(base, s_work, "old/") || !make_parents(base, s->name)) return 0;
#ifndef _WIN32
    /* The old one gets a second name, or a copy on a disk that knows no second names; then the new one takes its place in one step. */
    if (s->op == 'R') {
        if (link(x.here, x.old)) {
            struct stat st;
            size_t n = 0;
            uint8_t *d = load(x.here, &n);
            const int ok = d && !stat(x.here, &st) && save(x.old, d, n) && !chmod(x.old, st.st_mode & 0777) && settle(x.old);
            SDL_free(d);
            if (!ok) return 0;
        }
        return move_file(x.new, x.here);
    }
#endif
    return move_file(x.here, x.old) && (s->op == 'D' || move_file(x.new, x.here));
}
#ifdef _WIN32
static int same(const char *a, const char *b)
{
    size_t n = 0, m = 0;
    uint8_t *x = load(a, &n), *y = load(b, &m);
    const int is = x && y && n == m && !memcmp(x, y, n);
    SDL_free(x);
    SDL_free(y);
    return is;
}
#endif
/* Back to how it was, from any point: what the folders hold says how far it came. */
static int undo_step(const Step *s)
{
    Places x;
    if (!places(&x, s->name)) return 0;
    if (s->op == 'N') return is_there(x.new) || remove_file(x.here);
    if (!is_there(x.old)) return 1;
#ifdef _WIN32
    if (is_there(x.here) && is_there(x.new) && same(x.here, x.old)) return remove_file(x.old);   /* Play.bat brought it back; it may be what runs now */
    if (is_there(x.here) && !(is_there(x.new) ? remove_file(x.here) : move_file(x.here, x.new))) return 0;
#endif
    return move_file(x.old, x.here);
}
static int undo(const Plan *p)
{
    int ok = 1;
    for (int i = p->n; i-- > 0;) ok = undo_step(&p->step[i]) && ok;
    return ok;
}
static int is_finished(const Plan *p)
{
    Places x;
    for (int i = 0; i < p->n; ++i) if (!places(&x, p->step[i].name) || is_there(p->step[i].op == 'D' ? x.here : x.new)) return 0;
    return 1;
}
static int write_journal(const Plan *p)
{
    char part[P], path[P];
    const size_t cap = (size_t)p->n * (NAME + 3) + 64;
    char *text = malloc(cap);
    if (!text) return 0;
    size_t n = (size_t)snprintf(text, cap, "version %s\n", s_version);
    for (int i = 0; i < p->n; ++i) n += (size_t)snprintf(text + n, cap - n, "%c %s\n", p->step[i].op, p->step[i].name);
    const int ok = join(part, s_work, "journal.part") && join(path, s_work, "journal") && save(part, text, n) && settle(part) && move_file(part, path);
    free(text);
    return ok;
}
static int read_journal(const char *path, Plan *p)
{
    size_t n;
    char *text = (char *)load(path, &n), *s = text;
    int ok = text != NULL;
    for (int line = 0; ok && *s; ++line) {
        char *end = s + strcspn(s, "\n");
        if (*end) *end++ = 0;
        if (line) ok = strchr("RND", s[0]) && s[0] && s[1] == ' ' && strlen(s + 2) < NAME && is_plain(s + 2) && plan(p, s[0], s + 2);
        s = end;
    }
    SDL_free(text);
    return ok;
}

#ifndef _WIN32
/* The AppImage that was downloaded, in the place of this one. What runs now keeps its own file open until it ends. */
static int install_image(const char *image, char *why, size_t cap)
{
    char done[P], mark[VERSION + 12];
    struct stat st;
    snprintf(why, cap, "The new version could not be put in place. This one stays.");
    if (stat(s_home, &st) || chmod(image, (st.st_mode & 0777) | S_IRUSR | S_IXUSR) || !settle(image)) return 0;
    busy("Trying the new version...");
    if (!starts(image)) { snprintf(why, cap, "The new version does not start on this computer. This one stays."); return 0; }
    busy("Putting the new version in place...");
    snprintf(mark, sizeof mark, "version %s\n", s_version);
    return join(done, s_work, "done") && save(done, mark, strlen(mark)) && move_file(image, s_home);
}
#endif
static int install(const char *archive, char *why, size_t cap)
{
#ifndef _WIN32
    if (s_image) return install_image(archive, why, cap);
#endif
    Plan p = {0};
    size_t n = 0;
    char path[P], journal[P], done[P];
    snprintf(why, cap, "The new version could not be unpacked. Is the disk full?");
    if (!join(path, s_work, "new") || !join(journal, s_work, "journal") || !join(done, s_work, "done") || !make_dir(path)) return 0;
    busy("Unpacking the new version...");
    uint8_t *d = load(archive, &n);
    int ok = d && unpack(d, n);
    SDL_free(d);
    if (ok) {
        busy("Trying the new version...");
        snprintf(why, cap, "The new version does not start on this computer. This one stays.");
        ok = join(path, s_work, "new/" PROGRAM) && starts(path);
    }
    if (ok) {
        snprintf(why, cap, "The new version is not complete. This one stays.");
        ok = make_plan(&p);
    }
    if (ok) {
        busy("Putting the new version in place...");
        snprintf(why, cap, "The new version could not be put in place. This one stays.");
#ifndef _WIN32
        sync();
#endif
        ok = join(path, s_work, "old") && make_dir(path) && write_journal(&p);
        if (ok) {
            for (int i = 0; ok && i < p.n; ++i) ok = do_step(&p.step[i]);
            if (ok) ok = move_file(journal, done);
            if (!ok && undo(&p)) remove_file(journal);   /* (else the next start tries again) */
        }
    }
    free(p.step);
    return ok;
}
#endif

/* ---- another program: macOS's tools, and the new version on its trial (Linux, Mac) ------------------------------------------------------ */
#if !defined(_WIN32) && !defined(__ANDROID__)
/* Its exit status, -1 when it did not start or took too long. VERSION: MM6_UPDATE_TRY for it. */
static int spawn(const char *const *argv, const char *version, int seconds)
{
    size_t n = 0;
    char mark[VERSION + 20];
    while (environ[n]) ++n;
    char **env = malloc((n + 2) * sizeof *env);
    posix_spawn_file_actions_t files;
    posix_spawnattr_t how;
    sigset_t none;
    pid_t pid = 0;
    int status = 0;
    if (!env) return -1;
    memcpy(env, environ, n * sizeof *env);
    if (version) { snprintf(mark, sizeof mark, "MM6_UPDATE_TRY=%s", version); env[n++] = mark; }
    env[n] = NULL;
    posix_spawn_file_actions_init(&files);
    posix_spawn_file_actions_addopen(&files, 0, "/dev/null", O_RDONLY, 0);
    posix_spawn_file_actions_addopen(&files, 1, "/dev/null", O_WRONLY, 0);
    posix_spawn_file_actions_addopen(&files, 2, "/dev/null", O_WRONLY, 0);
    /* SDL's threads hold signals back, and a new program would too: an AppImage on its trial could not be told to end its folder. */
    sigemptyset(&none);
    posix_spawnattr_init(&how);
    posix_spawnattr_setsigmask(&how, &none);
    posix_spawnattr_setflags(&how, POSIX_SPAWN_SETSIGMASK);
    const int failed = posix_spawn(&pid, argv[0], &files, &how, (char *const *)argv, env);
    posix_spawnattr_destroy(&how);
    posix_spawn_file_actions_destroy(&files);
    free(env);
    if (failed) return -1;
    for (int ms = 0;; ms += 20) {
        const pid_t r = waitpid(pid, &status, WNOHANG);
        if (r == pid) return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
        if (r < 0 && errno != EINTR) return -1;
        if (ms > seconds * 1000) { kill(pid, SIGKILL); waitpid(pid, &status, 0); return -1; }
        SDL_Delay(20);
    }
}
#endif

/* ---- Mac ------------------------------------------------------------------------------------------------------------------------------- */
#ifdef __APPLE__
static int run(const char *a, const char *b, const char *c, const char *d, const char *e, const char *f, const char *g, const char *h, int seconds)
{
    const char *const argv[] = {a, b, c, d, e, f, g, h, NULL};
    return spawn(argv, NULL, seconds) == 0;
}
/* The version of macOS the app asks for (package_macos.sh writes the file, one key a line) is not above this one's. */
static int fits_this_mac(const char *app)
{
    static const char key[] = "<key>LSMinimumSystemVersion</key><string>";
    char path[P], needs[VERSION] = "", has[VERSION] = "";
    size_t n = sizeof has - 1, len;
    if (!join(path, app, "/Contents/Info.plist")) return 0;
    char *text = (char *)load(path, &len);
    const char *s = text ? strstr(text, key) : NULL;
    if (s) { s += sizeof key - 1; snprintf(needs, sizeof needs, "%.*s", (int)strcspn(s, "<"), s); }
    SDL_free(text);
    if (sysctlbyname("kern.osproductversion", has, &n, NULL, 0)) return 1;
    return needs[0] && !mm6_update_newer(needs, has);
}
static int install(const char *dmg, char *why, size_t cap)
{
    static const char app[] = "Mega Man NES Remix.app";
    char disk[P], from[P], to[P], program[P], done[P];
    snprintf(why, cap, "The new version could not be unpacked. Is the disk full?");
    if (!join(disk, s_work, "disk") || snprintf(from, P, "%s/%s", disk, app) >= P || !join(to, s_work, app) || !join(done, s_work, "done")
        || !join(program, to, "/Contents/MacOS/" PROGRAM) || !make_dir(disk)) return 0;
    busy("Unpacking the new version...");
    if (!run("/usr/bin/hdiutil", "attach", "-nobrowse", "-readonly", "-quiet", "-mountpoint", disk, dmg, 120)) return 0;
    int ok = run("/usr/bin/ditto", from, to, NULL, NULL, NULL, NULL, NULL, 300);
    run("/usr/bin/hdiutil", "detach", "-force", "-quiet", disk, NULL, NULL, NULL, 60);
    if (!ok) return 0;
    if (!fits_this_mac(to)) { snprintf(why, cap, "The new version needs a newer macOS. This one stays."); return 0; }
    busy("Trying the new version...");
    const char *const argv[] = {program, NULL};
    if (!run("/usr/bin/codesign", "--verify", "--deep", "--strict", to, NULL, NULL, NULL, 60) || spawn(argv, s_version, 60)) {
        snprintf(why, cap, "The new version does not start on this Mac. This one stays.");
        return 0;
    }
    busy("Putting the new version in place...");
    char mark[VERSION + 12];
    snprintf(mark, sizeof mark, "version %s\n", s_version);
    if (!save(done, mark, strlen(mark)) || renamex_np(to, s_home, RENAME_SWAP)) {
        snprintf(why, cap, errno == EPERM ? "macOS does not let the game replace its app. Take the new one from the download page." : "The new version could not be put in place. This one stays.");
        return 0;
    }
    return 1;
}
#endif

/* ---- Android ---------------------------------------------------------------------------------------------------------------------------- */
#ifdef __ANDROID__
static int install(const char *apk, char *why, size_t cap)
{
    char done[P], mark[VERSION + 12];
    snprintf(mark, sizeof mark, "version %s\n", s_version);
    if (join(done, s_work, "done")) save(done, mark, strlen(mark));
    if (mm6_android_install(apk)) return 1;             /* its own page is in front now */
    snprintf(why, cap, "Android's installer did not open. Take the new version from the download page.");
    return 0;
}
#endif

/* ---- from the button to the new start --------------------------------------------------------------------------------------------------- */
static int find_places(void)
{
#ifdef __APPLE__
    char path[P], real[4096];
    uint32_t n = sizeof path;
    static const char in[] = "/Contents/MacOS/" PROGRAM;
    if (_NSGetExecutablePath(path, &n) || !realpath(path, real)) return 0;
    const size_t len = strlen(real), tail = sizeof in - 1;
    if (len <= tail + 4 || len >= P - 40 || strcmp(real + len - tail, in) || strncmp(real + len - tail - 4, ".app", 4)) return 0;   /* (no app: a build's own folder) */
    real[len - tail] = 0;
    snprintf(s_home, sizeof s_home, "%s", real);
    *strrchr(real, '/') = 0;
    snprintf(s_work, sizeof s_work, "%s/.mega-man-nes-remix-update/", real);
#else
#if defined(__linux__) && !defined(__ANDROID__)
    const char *image = getenv("MM6_APPIMAGE");
    if (image && image[0] == '/' && strlen(image) < P - 40) {
        s_image = 1;
        snprintf(s_home, sizeof s_home, "%s", image);
        snprintf(s_work, sizeof s_work, "%.*s/.mega-man-nes-remix-update/", (int)(strrchr(image, '/') - image), image);
        return 1;
    }
#endif
    char *base = SDL_GetBasePath();
    const int fits = base && strlen(base) < P - 40;
    if (fits) {
        snprintf(s_home, sizeof s_home, "%s", base);
        for (char *s = s_home; *s; ++s) if (*s == '\\') *s = '/';
        snprintf(s_work, sizeof s_work, "%supdate/", s_home);
    }
    SDL_free(base);
    if (!fits) return 0;
#endif
    return 1;
}
int mm6_selfupdate_file(const char *version, char *out, size_t cap)
{
    const char *end =
#if defined(__ANDROID__)
        "android.apk";
#elif defined(_WIN32) && (defined(__x86_64__) || defined(_M_X64))
        "windows-x64.zip";
#elif defined(__APPLE__) && defined(__aarch64__)
        "mac-arm64.dmg";
#elif defined(__linux__) && defined(__x86_64__)
        s_image ? "linux-x64.AppImage" : "linux-x64.tar.gz";
#else
        NULL;
#endif
    return end && snprintf(out, cap, "MegaManNESRemix-%s-%s", version, end) < (int)cap;
}
int mm6_selfupdate_possible(void)
{
    char list[P];
    if (!s_home[0]) return 0;
#ifdef __APPLE__
    return join(list, s_home, "/Contents/Resources/" LIST) && is_there(list) && can_write_beside(s_home) && access(s_home, W_OK) == 0;
#elif defined(__ANDROID__)
    return join(list, s_home, LIST) && is_there(list);
#else
    if (s_image) return is_there(s_home) && can_write_here();
    return join(list, s_home, LIST) && is_there(list) && can_write_here();
#endif
}
static int clear(void)                                  /* everything in the folder but the guard and the download, and DONE when something else stays */
{
    static const char *const part[] = {"new", "old", "disk", "again", "journal", "journal.part", "Mega Man NES Remix.app", MM6_UPDATE_SIGNED, MM6_UPDATE_SIGNED ".code", MM6_UPDATE_SIGNED ".sig", MM6_UPDATE_SIGNED ".sig.code"};
    char path[P];
    int ok = 1;
#ifdef __APPLE__
    if (join(path, s_work, "disk") && is_there(path) && rmdir(path)) run("/usr/bin/hdiutil", "detach", "-force", "-quiet", path, NULL, NULL, NULL, 60);
#endif
    for (size_t i = 0; i < sizeof part / sizeof part[0]; ++i) if (join(path, s_work, part[i]) && !remove_tree(path)) ok = 0;
    if (ok && join(path, s_work, "done")) remove_file(path);
    return ok;
}
static int SDLCALL work(void *unused)
{
    char why[200] = "", path[P], archive[P];
    (void)unused;
    snprintf(why, sizeof why, "Nothing can be written in the game's folder.");
    int ok = 0;
    if (make_dir(s_work) && join(path, s_work, "guard")) {
        if (!guard(path)) snprintf(why, sizeof why, "Another copy of the game is updating.");
        else if (join(path, s_work, "journal") && is_there(path)) snprintf(why, sizeof why, "An earlier update was cut off. Close the game and start it again.");
        else if (!clear()) snprintf(why, sizeof why, "Close every other copy of the game first.");
        else {
            ok = get_release(archive, why, sizeof why) && !SDL_AtomicGet(&s_stop) && install(archive, why, sizeof why);
            if (!ok && !is_there(path)) clear();        /* (with a journal the next start puts it right) */
        }
    }
    unguard();
    SDL_AtomicSet(&s_running, 0);
    if (!ok) say(SDL_AtomicGet(&s_stop) ? RECOMP_LAUNCHER_UPDATE_IDLE : RECOMP_LAUNCHER_UPDATE_FAILED, -1, 0, why);
#ifdef __ANDROID__
    else say(RECOMP_LAUNCHER_UPDATE_IDLE, -1, 0, "");   /* (the player may say no there, and be back here) */
#else
    else { SDL_AtomicSet(&s_restart, 1); say(RECOMP_LAUNCHER_UPDATE_CLOSE, -1, 0, "Starting the new version..."); }
#endif
    return 0;
}
void mm6_selfupdate_run(const char *version, double size)
{
    if (SDL_AtomicGet(&s_running)) return;
    if (s_thread) SDL_WaitThread(s_thread, NULL);
    snprintf(s_version, sizeof s_version, "%s", version);
    s_size = size;
    SDL_AtomicSet(&s_stop, 0);
    SDL_AtomicSet(&s_running, 1);
    say(RECOMP_LAUNCHER_UPDATE_BUSY, -1, 1, "Asking for the new version...");
    s_thread = SDL_CreateThread(work, "update", NULL);
    if (s_thread) return;
    SDL_AtomicSet(&s_running, 0);
    say(RECOMP_LAUNCHER_UPDATE_FAILED, -1, 0, "The update could not start.");
}
void mm6_selfupdate_stop(void) { SDL_AtomicSet(&s_stop, 1); }

#if defined(__linux__) && !defined(__ANDROID__)
static void keep_files(void)                            /* no other program that is started from here gets the files that are open now */
{
    for (int fd = 3; fd < 1024; ++fd) { const int flags = fcntl(fd, F_GETFD); if (flags >= 0) fcntl(fd, F_SETFD, flags | FD_CLOEXEC); }
}
#endif
/* The end of this program, after everything else in it: an update that runs stops, or finishes when it is past stopping. When the launcher has
 * closed for the new version (its settings are saved by now), that one starts, with this one's options. */
static void at_exit(void)
{
    if (s_thread) {
        const int asked = SDL_AtomicGet(&s_restart);    /* (closed by the player while it ran: no new start) */
        SDL_AtomicSet(&s_stop, 1);
        SDL_WaitThread(s_thread, NULL);
        s_thread = NULL;
        if (!asked) return;
    }
    if (!SDL_AtomicGet(&s_restart)) return;
    fflush(NULL);
    char again[P];
    if (join(again, s_work, "again")) save(again, "", 0);
#if defined(_WIN32)
    wchar_t w[P], dir[P];
    char path[P];
    STARTUPINFOW si = {.cb = sizeof si};
    PROCESS_INFORMATION pi;
    wchar_t *line = _wcsdup(GetCommandLineW());
    if (line && join(path, s_home, PROGRAM) && wide(path, w) && wide(s_cwd, dir) && CreateProcessW(w, line, NULL, NULL, FALSE, 0, NULL, dir[0] ? dir : NULL, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
    free(line);
#elif defined(__APPLE__)
    run("/usr/bin/open", "-n", s_home, NULL, NULL, NULL, NULL, NULL, 20);
#elif defined(__linux__) && !defined(__ANDROID__)
    char path[P];
    static char line[1 << 16];
    char *argv[512];
    int n = 0;
    FILE *f = fopen("/proc/self/cmdline", "rb");
    const size_t len = f ? fread(line, 1, sizeof line - 1, f) : 0;
    if (f) fclose(f);
    for (size_t at = 0; at < len && n < 511; at += strlen(line + at) + 1) argv[n++] = line + at;
    if (!n) argv[n++] = (char *)PROGRAM;
    argv[n] = NULL;
    keep_files();
    sigset_t none;
    sigemptyset(&none);
    sigprocmask(SIG_SETMASK, &none, NULL);
    if (s_cwd[0] && chdir(s_cwd)) perror(s_cwd);
    if (join(path, s_home, s_image ? "" : PROGRAM)) execv(path, argv);
    perror(path);
#endif
}
int mm6_selfupdate_again(void) { const int v = s_again; s_again = 0; return v; }
/* Before main(): a program on its trial says that it starts, and which version it is. Else at_exit() is put in line first, so it comes last. */
NES_MOD_CONSTRUCTOR(attempt)
{
    const char *version = getenv("MM6_UPDATE_TRY");
    if (version && *version) _exit(strcmp(version, CYC_BUILD_VERSION) != 0);
    atexit(at_exit);
}

void mm6_selfupdate_start(void)
{
    char path[P], done[P], text[VERSION + 12];
#ifdef _WIN32
    wchar_t w[P];
    if (!GetCurrentDirectoryW(P, w) || !WideCharToMultiByte(CP_UTF8, 0, w, -1, s_cwd, P, NULL, NULL)) s_cwd[0] = 0;
#else
    if (!getcwd(s_cwd, sizeof s_cwd)) s_cwd[0] = 0;
#endif
    if (!find_places()) { s_home[0] = s_work[0] = 0; return; }
#if defined(__linux__) && !defined(__ANDROID__)
    if (s_image) keep_files();                          /* an AppImage's folder is there for as long as somebody has one of these: a browser we open would keep it */
#endif
    if (!is_there(s_work) || !join(path, s_work, "guard") || !guard(path)) return;   /* (nothing, mostly; or another copy is at it) */
    join(done, s_work, "done");
#if !defined(__APPLE__) && !defined(__ANDROID__)
    int whole = 1;
    if (join(path, s_work, "journal") && is_there(path)) {
        Plan p = {0};
        if (!read_journal(path, &p)) whole = 0;
        else if (is_finished(&p)) move_file(path, done);
        else if (undo(&p)) { remove_file(path); fprintf(stderr, "[update] a cut-off update was undone\n"); }
        else whole = 0;
        free(p.step);
    }
    if (!whole) { unguard(); fprintf(stderr, "[update] a cut-off update could not be undone\n"); return; }
#endif
    size_t n = 0;
    char *mark = is_there(done) ? (char *)load(done, &n) : NULL;
    snprintf(text, sizeof text, "version %s\n", CYC_BUILD_VERSION);
    const int fresh = mark && !strncmp(mark, text, strlen(text));
    SDL_free(mark);
    if (fresh) {
        s_again = join(path, s_work, "again") && is_there(path);
        char line[80];
        snprintf(line, sizeof line, "This is now version %s.", CYC_BUILD_VERSION);
        say(RECOMP_LAUNCHER_UPDATE_DONE, -1, 0, line);
    }
    /* The old program may need a moment to end (Windows does not remove one that runs). */
    int gone = clear();
    for (int i = 0; fresh && !gone && i < 30; ++i) { SDL_Delay(100); gone = clear(); }
    unguard();
    if (gone) remove_tree(s_work);
}
#else
void mm6_selfupdate_start(void) {}
int mm6_selfupdate_now(char *text, size_t cap, float *fraction) { if (cap) *text = 0; *fraction = -1; return MM6_UP_IDLE; }
int mm6_selfupdate_can_stop(void) { return 0; }
void mm6_selfupdate_stop(void) {}
int mm6_selfupdate_again(void) { return 0; }
#endif

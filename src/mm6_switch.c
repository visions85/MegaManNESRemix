/* mm6_switch.c - the program as Nintendo Switch homebrew (docs/SWITCH.md).
 *
 * The program reads and writes beside itself, as on a computer: in the folder of the .nro on the SD card. What the console does not have, or
 * does in another way, is answered here in front of the C library and SDL. The linker sends the calls here (CMakeLists.txt, --wrap): the
 * game, the engine and the launcher stay as they are everywhere else. */
#ifdef __SWITCH__
#include "mm6_switch.h"

#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <curl/curl.h>
#include <ifaddrs.h>
#include <netinet/in.h>
#include <switch.h>
#include <SDL.h>

#define NAME "MegaManNESRemix"
static char s_program[900] = "/switch/" NAME "/" NAME ".nro";   /* some starters do not say where it is */
static char s_base[900];                                /* its folder, ends in '/' */

/* ---- where the program is --------------------------------------------------------------------------------------------------------- */
ssize_t __real_readlink(const char *path, char *out, size_t cap);
ssize_t __wrap_readlink(const char *path, char *out, size_t cap)
{
    if (strcmp(path, "/proc/self/exe")) return __real_readlink(path, out, cap);
    const size_t n = strlen(s_program);
    memcpy(out, s_program, n < cap ? n : cap);          /* (as readlink: no 0 at the end) */
    return (ssize_t)(n < cap ? n : cap);
}
char *__wrap_SDL_GetBasePath(void) { return SDL_strdup(s_base); }
char *__wrap_SDL_GetPrefPath(const char *org, const char *app) { (void)org; (void)app; return SDL_strdup(s_base); }

/* ---- the start -------------------------------------------------------------------------------------------------------------------- */
/* For tests: test.txt beside the program stands in for the command line, an argument on each line, NAME=VALUE for the environment. */
static void read_test_file(int *argc, char ***argv)
{
    enum { MOST = 32 };
    static char *arg[MOST + 1], line[MOST][1000];
    char path[960];
    snprintf(path, sizeof path, "%stest.txt", s_base);
    FILE *f = fopen(path, "r");
    if (!f) return;
    int n = 0;
    arg[n++] = s_program;
    for (int i = 0; i < MOST && n < MOST && fgets(line[i], sizeof line[i], f); ++i) {
        char *equals = strchr(line[i], '=');
        line[i][strcspn(line[i], "\r\n")] = 0;
        if (line[i][0] >= 'A' && line[i][0] <= 'Z' && equals) { *equals = 0; setenv(line[i], equals + 1, 1); }
        else if (line[i][0]) arg[n++] = line[i];
    }
    fclose(f);
    *argc = n;
    *argv = arg;
}
static void unlock_exit(void) { appletUnlockExit(); }
int __real_main(int argc, char **argv);
int __wrap_main(int argc, char **argv)
{
    const char *path = argc > 0 && argv ? argv[0] : NULL;
    if (path && !strncmp(path, "sdmc:", 5)) path += 5;  /* the SD card is the root */
    if (path && path[0] == '/' && strlen(path) < sizeof s_program) snprintf(s_program, sizeof s_program, "%s", path);
    snprintf(s_base, sizeof s_base, "%s", s_program);
    *(strrchr(s_base, '/') + 1) = 0;
    chdir(s_base);
    setenv("APPIMAGE", s_program, 1);                   /* the engine's name for "the program file the player sees" */
    setenv("TMPDIR", s_base, 1);
    if (R_SUCCEEDED(appletLockExit())) atexit(unlock_exit);   /* closing the game from the HOME menu waits for its saves */
    read_test_file(&argc, &argv);
    mm6_switch_pads_start();
    return __real_main(argc, argv);
}

/* A crash: where it was, in the log. The addresses are from the start of the program, as addr2line wants them. */
u8 __nx_exception_stack[0x8000] __attribute__((aligned(16)));
u64 __nx_exception_stack_size = sizeof __nx_exception_stack;
void __libnx_exception_handler(ThreadExceptionDump *ctx)
{
    extern char __start__[];
    const u64 base = (u64)__start__;
    fprintf(stderr, "\n[diagnostics] CRASH 0x%x pc=+0x%lx lr=+0x%lx far=0x%lx\n", ctx->error_desc, ctx->pc.x - base, ctx->lr.x - base, ctx->far.x);
    const u64 *frame = (const u64 *)ctx->fp.x;
    for (int i = 0; i < 24 && frame && !((u64)frame & 7); ++i) {
        MemoryInfo info;
        u32 page;
        if (R_FAILED(svcQueryMemory(&info, &page, (u64)frame)) || !(info.perm & Perm_R)) break;
        fprintf(stderr, "  from +0x%lx\n", frame[1] - base);
        if (frame[0] <= (u64)frame) break;
        frame = (const u64 *)frame[0];
    }
    fflush(stderr);
    fsync(fileno(stderr));
}

/* ---- threads ---------------------------------------------------------------------------------------------------------------------- */
/* The console leaves a thread on the core it starts on, and that is the program's own core for all of them unless somebody says otherwise. The
 * picture's thread has core 0 to itself, the emulation's takes core 1 (cyc_affinity.c), everything else shares core 2. */
Result __real_threadCreate(Thread *t, ThreadFunc entry, void *arg, void *stack, size_t stack_size, int prio, int core);
Result __wrap_threadCreate(Thread *t, ThreadFunc entry, void *arg, void *stack, size_t stack_size, int prio, int core)
{
    enum { STACK = 0x100000 };                          /* libnx gives 128 KB where a computer gives 1 to 8 MB */
    if (!stack && stack_size < STACK) stack_size = STACK;
    return __real_threadCreate(t, entry, arg, stack, stack_size, prio, core == -2 ? 2 : core);
}
/* The sound must not wait for a save being packed on its core: a thread of its own priority would keep the core for 10 ms at a time. */
static SDL_AudioCallback s_sound;
static void SDLCALL sound(void *user, Uint8 *out, int len)
{
    static __thread bool asked;
    if (!asked) svcSetThreadPriority(CUR_THREAD_HANDLE, 0x2b);
    asked = true;
    s_sound(user, out, len);
}
SDL_AudioDeviceID __real_SDL_OpenAudioDevice(const char *name, int capture, const SDL_AudioSpec *want, SDL_AudioSpec *have, int changes);
SDL_AudioDeviceID __wrap_SDL_OpenAudioDevice(const char *name, int capture, const SDL_AudioSpec *want, SDL_AudioSpec *have, int changes)
{
    SDL_AudioSpec own = *want;
    if (own.callback) { s_sound = own.callback; own.callback = sound; }
    return __real_SDL_OpenAudioDevice(name, capture, &own, have, changes);
}

/* ---- the picture ------------------------------------------------------------------------------------------------------------------ */
/* One window, always the whole screen: 1080 lines in the dock, 720 on the console's own. SDL follows the dock from there. */
SDL_Window *__real_SDL_CreateWindow(const char *title, int x, int y, int w, int h, Uint32 flags);
SDL_Window *__wrap_SDL_CreateWindow(const char *title, int x, int y, int w, int h, Uint32 flags)
{
    const bool dock = appletGetOperationMode() == AppletOperationMode_Console;
    (void)x; (void)y; (void)w; (void)h;
    return __real_SDL_CreateWindow(title, 0, 0, dock ? 1920 : 1280, dock ? 1080 : 720, (flags & ~(Uint32)SDL_WINDOW_FULLSCREEN_DESKTOP) | SDL_WINDOW_RESIZABLE);
}
void __real_SDL_SetWindowSize(SDL_Window *w, int width, int height);
void __wrap_SDL_SetWindowSize(SDL_Window *w, int width, int height)
{
    const int wide = appletGetOperationMode() == AppletOperationMode_Console ? 1920 : 1280;
    SDL_GetWindowSize(w, &width, &height);              /* (whatever was asked for: SDL's own call comes here too, when the dock changes) */
    if (width != wide) __real_SDL_SetWindowSize(w, wide, wide * 9 / 16);
}
int __wrap_SDL_SetWindowFullscreen(SDL_Window *w, Uint32 flags) { (void)w; (void)flags; return 0; }

/* The processor runs at 1020 MHz for games, and at up to 1785 when asked. When more than one picture in ten comes late it goes a step up,
 * and stays there until the program ends: a fixed high speed would cost battery in all the places that do not need it. */
static const u32 k_hz[] = {1020000000, 1224000000, 1428000000, 1581000000, 1785000000};
static u32 s_hz;                                        /* 0: as the system set it */
static u32 clock_speed(u32 set)                         /* the speed after SET (0: only ask); 0: unknown */
{
    u32 hz = 0;
    if (!hosversionIsAtmosphere()) return 0;            /* (emulators stop at these calls) */
    if (hosversionBefore(8, 0, 0)) {
        if (R_FAILED(pcvInitialize())) return 0;
        if (set) pcvSetClockRate(PcvModule_CpuBus, set);
        if (R_FAILED(pcvGetClockRate(PcvModule_CpuBus, &hz))) hz = 0;
        pcvExit();
        return hz;
    }
    ClkrstSession session;
    if (R_FAILED(clkrstInitialize())) return 0;
    if (R_SUCCEEDED(clkrstOpenSession(&session, PcvModuleId_CpuBus, 3))) {
        if (set) clkrstSetClockRate(&session, set);
        if (R_FAILED(clkrstGetClockRate(&session, &hz))) hz = 0;
        clkrstCloseSession(&session);
    }
    clkrstExit();
    return hz;
}
static void normal_speed(void) { if (s_hz) clock_speed(k_hz[0]); }
static void picture_done(void)
{
    enum { WINDOW = 120, LATE_US = 18500, GAP_US = 250000 };
    static u64 before;
    static unsigned pictures, late;
    static bool first = true;
    const u64 now = armTicksToNs(armGetSystemTick()) / 1000, took = now - before;
    before = now;
    if (first || took > GAP_US) { first = false; return; }   /* (loading, the HOME menu, sleep) */
    late += took > LATE_US;
    if (++pictures < WINDOW) return;
    if (late * 10 > pictures || s_hz) {
        const u32 hz = clock_speed(0);
        if (late * 10 > pictures && hz && hz < k_hz[SDL_arraysize(k_hz) - 1]) {
            size_t step = 0;
            while (k_hz[step] <= hz) ++step;
            if (!s_hz) atexit(normal_speed);
            s_hz = clock_speed(k_hz[step]);
            fprintf(stderr, "[switch] %u of %u pictures late: processor %u -> %u MHz\n", late, pictures, hz / 1000000, s_hz / 1000000);
        } else if (s_hz && hz && hz < s_hz) clock_speed(s_hz);   /* the dock and sleep set it back */
    }
    pictures = late = 0;
}
void __real_SDL_RenderPresent(SDL_Renderer *r);
void __wrap_SDL_RenderPresent(SDL_Renderer *r) { __real_SDL_RenderPresent(r); picture_done(); }

/* ---- a message ---------------------------------------------------------------------------------------------------------------------- */
int __wrap_SDL_ShowSimpleMessageBox(Uint32 flags, const char *title, const char *text, SDL_Window *window)
{
    (void)flags; (void)window;
    ErrorApplicationConfig box;
    fprintf(stderr, "[switch] %s: %s\n", title ? title : "", text ? text : "");
    if (R_FAILED(errorApplicationCreate(&box, title ? title : NAME, text))) return -1;
    return R_SUCCEEDED(errorApplicationShow(&box)) ? 0 : -1;
}

/* ---- files -------------------------------------------------------------------------------------------------------------------------- */
/* The console refuses to rename a file over another. The old one steps aside first, so that a failure in between leaves one of the two. */
int __real_rename(const char *from, const char *to);
int __wrap_rename(const char *from, const char *to)
{
    struct stat st;
    char aside[1100];
    if (stat(to, &st) || S_ISDIR(st.st_mode) || stat(from, &st)) return __real_rename(from, to);
    if (snprintf(aside, sizeof aside, "%s.old", to) >= (int)sizeof aside) { errno = ENAMETOOLONG; return -1; }
    remove(aside);
    if (__real_rename(to, aside)) return -1;
    if (__real_rename(from, to)) {
        const int why = errno;
        __real_rename(aside, to);
        errno = why;
        return -1;
    }
    remove(aside);
    return 0;
}
/* No hard links on an SD card. The engine makes one to put a new file only where there is none yet, then removes the first name. */
int __wrap_link(const char *from, const char *to)
{
    struct stat st;
    if (!stat(to, &st)) { errno = EEXIST; return -1; }
    return __real_rename(from, to);
}
/* The folder comes back as "sdmc:/switch/...", which std::filesystem takes for a relative path. */
char *__real_getcwd(char *out, size_t cap);
char *__wrap_getcwd(char *out, size_t cap)
{
    char *at = __real_getcwd(out, cap), *root = at ? strstr(at, ":/") : NULL;
    if (root) memmove(at, root + 1, strlen(root));
    return at;
}
int __wrap_remove(const char *path)                     /* (the C library's own leaves folders alone) */
{
    struct stat st;
    return !stat(path, &st) && S_ISDIR(st.st_mode) ? rmdir(path) : unlink(path);
}
int flock(int fd, int how) { (void)fd; (void)how; return 0; }   /* (one program runs at a time) */

/* ---- no other programs, no signals --------------------------------------------------------------------------------------------------- */
static int none(void) { errno = ENOSYS; return -1; }
FILE *popen(const char *command, const char *mode) { (void)command; (void)mode; none(); return NULL; }
int pclose(FILE *f) { (void)f; return none(); }
int pipe(int fd[2]) { (void)fd; return none(); }
pid_t waitpid(pid_t pid, int *status, int options) { (void)pid; (void)status; (void)options; return none(); }
int execvp(const char *file, char *const argv[]) { (void)file; (void)argv; return none(); }
int posix_spawn(pid_t *pid, const char *path, const posix_spawn_file_actions_t *a, const posix_spawnattr_t *b, char *const argv[], char *const env[])
{
    (void)pid; (void)path; (void)a; (void)b; (void)argv; (void)env;
    return ENOSYS;
}
int posix_spawn_file_actions_init(posix_spawn_file_actions_t *a) { (void)a; return ENOSYS; }
int posix_spawn_file_actions_destroy(posix_spawn_file_actions_t *a) { (void)a; return 0; }
int posix_spawn_file_actions_addopen(posix_spawn_file_actions_t *a, int fd, const char *path, int flags, mode_t mode)
{
    (void)a; (void)fd; (void)path; (void)flags; (void)mode;
    return ENOSYS;
}
int sigaction(int sig, const struct sigaction *now, struct sigaction *before) { (void)sig; (void)now; (void)before; return 0; }

/* ---- the network ---------------------------------------------------------------------------------------------------------------------- */
static void network_off(void) { curl_global_cleanup(); socketExit(); }
static bool network(void)                               /* at the first use: it takes memory, and a console may be offline for good */
{
    static SDL_SpinLock lock;
    static int state;                                   /* 1: on, -1: there is none */
    SDL_AtomicLock(&lock);
    if (!state) {
        state = R_SUCCEEDED(socketInitializeDefault()) ? 1 : -1;
        if (state == 1 && curl_global_init(CURL_GLOBAL_DEFAULT)) { socketExit(); state = -1; }
        if (state == 1) atexit(network_off);
    }
    SDL_AtomicUnlock(&lock);
    return state == 1;
}
typedef struct { char *at; size_t room; } Answer;
static size_t keep(char *data, size_t one, size_t n, void *user)
{
    Answer *a = user;
    const size_t size = one * n, k = size < a->room ? size : a->room;
    memcpy(a->at, data, k);
    a->at += k;
    a->room -= k;
    return size;                                        /* (what is over the room is let go, no error) */
}
static CURL *ask(const char *url, Answer *answer)
{
    CURL *c = network() ? curl_easy_init() : NULL;
    if (!c) return NULL;
    curl_easy_setopt(c, CURLOPT_URL, url);
    curl_easy_setopt(c, CURLOPT_USERAGENT, NAME);
    curl_easy_setopt(c, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(c, CURLOPT_PROTOCOLS, (long)CURLPROTO_HTTPS);
    curl_easy_setopt(c, CURLOPT_REDIR_PROTOCOLS, (long)CURLPROTO_HTTPS);
    curl_easy_setopt(c, CURLOPT_CONNECTTIMEOUT, 10L);
    curl_easy_setopt(c, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, keep);
    curl_easy_setopt(c, CURLOPT_WRITEDATA, answer);
    return c;
}
/* The console's keyboard for the launcher's and the bug report's text fields (they name it: launcher_imgui.cpp, cyc_bug_ui.cpp). SDL's own way, a
 * keyboard under the game's picture, would take the buttons from the game for as long as SDL thinks it is there. */
bool recomp_switch_keyboard(const char *head, char *text, size_t cap)
{
    SwkbdConfig k;
    char out[1000] = "";
    if (cap > sizeof out) cap = sizeof out;
    if (R_FAILED(swkbdCreate(&k, 0))) return false;
    swkbdConfigMakePresetDefault(&k);
    swkbdConfigSetHeaderText(&k, head);
    swkbdConfigSetInitialText(&k, text);
    swkbdConfigSetStringLenMax(&k, (u32)(cap - 1 < 500 ? cap - 1 : 500));
    const bool done = R_SUCCEEDED(swkbdShow(&k, out, cap));
    swkbdClose(&k);
    if (done) memcpy(text, out, cap);
    return done;
}
bool mm6_switch_fetch(const char *url, char *out, size_t cap)
{
    Answer a = {out, cap - 1};
    long status = 0;
    CURL *c = ask(url, &a);
    if (!c) { out[0] = 0; return false; }
    curl_easy_setopt(c, CURLOPT_TIMEOUT, 20L);
    const CURLcode r = curl_easy_perform(c);
    curl_easy_getinfo(c, CURLINFO_RESPONSE_CODE, &status);
    curl_easy_cleanup(c);
    *a.at = 0;
    if (r || status != 200) { fprintf(stderr, "[switch] no answer: %s (%ld)\n", curl_easy_strerror(r), status); out[0] = 0; }
    return out[0] != 0;
}
int mm6_switch_post(const char *url, const char *zip, char *out, size_t cap)
{
    Answer a = {out, cap - 1};
    struct stat st;
    long status = 0;
    out[0] = 0;
    FILE *f = fopen(zip, "rb");
    if (!f || fstat(fileno(f), &st)) { if (f) fclose(f); return -1; }
    CURL *c = ask(url, &a);
    if (c) {
        struct curl_slist *head = curl_slist_append(NULL, "Content-Type: application/zip");
        head = curl_slist_append(head, "Expect:");
        curl_easy_setopt(c, CURLOPT_HTTPHEADER, head);
        curl_easy_setopt(c, CURLOPT_POST, 1L);
        curl_easy_setopt(c, CURLOPT_POSTFIELDSIZE_LARGE, (curl_off_t)st.st_size);
        curl_easy_setopt(c, CURLOPT_READDATA, f);       /* (libcurl's own reader is fread) */
        curl_easy_setopt(c, CURLOPT_TIMEOUT, 300L);
        if (!curl_easy_perform(c)) curl_easy_getinfo(c, CURLINFO_RESPONSE_CODE, &status);
        curl_slist_free_all(head);
        curl_easy_cleanup(c);
    }
    *a.at = 0;
    fclose(f);
    return (int)status;
}
/* The console's one address, for the libraries that look through a computer's. */
int getifaddrs(struct ifaddrs **out)
{
    struct one { struct ifaddrs i; struct sockaddr_in at, mask; } *one;
    u32 at = 0, mask = 0, gate, dns1, dns2;
    *out = NULL;
    if (R_FAILED(nifmInitialize(NifmServiceType_User))) return 0;
    const Result r = nifmGetCurrentIpConfigInfo(&at, &mask, &gate, &dns1, &dns2);
    nifmExit();
    if (R_FAILED(r) || !at || !(one = calloc(1, sizeof *one))) return 0;
    one->at.sin_family = one->mask.sin_family = AF_INET;
    one->at.sin_addr.s_addr = at;
    one->mask.sin_addr.s_addr = mask;
    one->i.ifa_name = "nx0";
    one->i.ifa_flags = IFF_UP;
    one->i.ifa_addr = (struct sockaddr *)&one->at;
    one->i.ifa_netmask = (struct sockaddr *)&one->mask;
    *out = &one->i;
    return 0;
}
void freeifaddrs(struct ifaddrs *list) { free(list); }
#endif

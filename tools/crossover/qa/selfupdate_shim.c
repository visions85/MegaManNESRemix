/* For selfupdate_test.py (Linux) and tools/appimage/test.py: cc -shared -fPIC -o shim.so selfupdate_shim.c -ldl, then LD_PRELOAD.
 * SHIM_KILL=N   the N-th file that is moved or linked in an update folder ends the program on the spot, before it happens: no power
 * SHIM_FAIL=N   that one does not work
 * SHIM_DEAD=1   the new version does not start on this computer */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static int s_count;
static int trouble(const char *a, const char *b)
{
    const char *kill_at = getenv("SHIM_KILL"), *fail_at = getenv("SHIM_FAIL");
    if (!strstr(a, "update/") && !strstr(b, "update/")) return 0;      /* (".mega-man-nes-remix-update/" beside an AppImage) */
    ++s_count;
    if (kill_at && atoi(kill_at) == s_count) kill(getpid(), SIGKILL);
    if (!fail_at || atoi(fail_at) != s_count) return 0;
    errno = EACCES;
    return 1;
}
int rename(const char *a, const char *b)
{
    int (*real)(const char *, const char *) = (int (*)(const char *, const char *))dlsym(RTLD_NEXT, "rename");
    return trouble(a, b) ? -1 : real(a, b);
}
int link(const char *a, const char *b)
{
    int (*real)(const char *, const char *) = (int (*)(const char *, const char *))dlsym(RTLD_NEXT, "link");
    return trouble(a, b) ? -1 : real(a, b);
}
__attribute__((constructor)) static void start(void) { if (getenv("MM6_UPDATE_TRY") && getenv("SHIM_DEAD")) _exit(127); }

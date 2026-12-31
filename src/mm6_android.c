/* mm6_android.c - the program as an Android app (docs/ANDROID.md).
 *
 * SDL's activity loads this library and calls SDL_main on a thread of its own. The program reads and writes beside itself on a computer;
 * here that is the app's own folder (GameActivity.java base()), which the activity fills with assets/ and mods/ before it starts. Two
 * ways lead there: SDL_GetBasePath, defined here in front of SDL's own, which has no answer on Android, and APPIMAGE, the engine's name
 * for "the program file the player sees" where /proc/self/exe is another one. */
#ifdef __ANDROID__
#include "mm6_android.h"
#include "launcher_files.h"
#include <SDL.h>
#include <SDL_system.h>
#include <android/log.h>
#include <dirent.h>
#include <jni.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static char s_base[900];                                /* ends in '/' */
extern int main(int argc, char **argv);

char *SDL_GetBasePath(void) { return s_base[0] ? SDL_strdup(s_base) : NULL; }

/* ---- the pickers: GameActivity.pick() shows Android's own, copies what was picked and returns the copy's path --------------------- */
static int pick(bool folder, const char *title, char *out, size_t cap)
{
    JNIEnv *env = (JNIEnv *)SDL_AndroidGetJNIEnv();
    jobject activity = (jobject)SDL_AndroidGetActivity();
    if (!env || !activity) return -1;
    int result = 0;
    jclass cls = (*env)->GetObjectClass(env, activity);
    jmethodID id = (*env)->GetMethodID(env, cls, "pick", "(ZLjava/lang/String;)Ljava/lang/String;");
    jstring text = (*env)->NewStringUTF(env, title ? title : "");
    jstring path = id ? (jstring)(*env)->CallObjectMethod(env, activity, id, (jboolean)folder, text) : NULL;
    if ((*env)->ExceptionCheck(env)) { (*env)->ExceptionDescribe(env); (*env)->ExceptionClear(env); path = NULL; }
    if (path) {
        const char *s = (*env)->GetStringUTFChars(env, path, NULL);
        if (s && *s && strlen(s) < cap) { snprintf(out, cap, "%s", s); result = 1; }
        if (s) (*env)->ReleaseStringUTFChars(env, path, s);
        (*env)->DeleteLocalRef(env, path);
    }
    (*env)->DeleteLocalRef(env, text);
    (*env)->DeleteLocalRef(env, cls);
    (*env)->DeleteLocalRef(env, activity);
    return result;
}
static int pick_file(const char *title, const char *const *patterns, int count, char *out, size_t cap)
{
    (void)patterns; (void)count;                        /* (the launcher checks the name; Android knows no .nes) */
    return pick(false, title, out, cap);
}
static int pick_folder(const char *title, char *out, size_t cap) { return pick(true, title, out, cap); }

static void remove_tree(const char *path)
{
    DIR *d = opendir(path);
    if (d) {
        for (struct dirent *e; (e = readdir(d));) {
            char sub[1200];
            if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..") || snprintf(sub, sizeof sub, "%s/%s", path, e->d_name) >= (int)sizeof sub) continue;
            remove_tree(sub);
        }
        closedir(d);
        rmdir(path);
    } else unlink(path);
}
bool mm6_android_keep(const char *path, const char *place, const char *name, char *out, size_t cap)
{
    char picked[960];
    snprintf(picked, sizeof picked, "%spicked/", s_base);
    if (strncmp(path, picked, strlen(picked))) return snprintf(out, cap, "%s", path) < (int)cap;
    if (snprintf(out, cap, name ? "%s%s/%s" : "%s%s", s_base, place, name) >= (int)cap) return false;
    if (name) { char dir[960]; snprintf(dir, sizeof dir, "%s%s", s_base, place); mkdir(dir, 0755); }
    else remove_tree(out);
    return rename(path, out) == 0;
}
void mm6_android_clean(void)
{
    char picked[960];
    snprintf(picked, sizeof picked, "%spicked", s_base);
    remove_tree(picked);
}

/* ---- the network: GameActivity.fetch(), which needs no library of ours for https (mm6_update.c) ------------------------------------- */
bool mm6_android_fetch(const char *url, char *out, size_t cap)
{
    JNIEnv *env = (JNIEnv *)SDL_AndroidGetJNIEnv();      /* (this thread's own: SDL lets go of it when the thread ends) */
    jobject activity = (jobject)SDL_AndroidGetActivity();
    if (!env || !activity) return false;
    bool got = false;
    jclass cls = (*env)->GetObjectClass(env, activity);
    jmethodID id = (*env)->GetMethodID(env, cls, "fetch", "(Ljava/lang/String;)Ljava/lang/String;");
    jstring ask = (*env)->NewStringUTF(env, url);
    jstring text = id && ask ? (jstring)(*env)->CallObjectMethod(env, activity, id, ask) : NULL;
    if ((*env)->ExceptionCheck(env)) { (*env)->ExceptionDescribe(env); (*env)->ExceptionClear(env); text = NULL; }
    if (text) {
        const char *s = (*env)->GetStringUTFChars(env, text, NULL);
        if (s) { snprintf(out, cap, "%s", s); got = out[0] != 0; (*env)->ReleaseStringUTFChars(env, text, s); }
        (*env)->DeleteLocalRef(env, text);
    }
    if (ask) (*env)->DeleteLocalRef(env, ask);
    (*env)->DeleteLocalRef(env, cls);
    (*env)->DeleteLocalRef(env, activity);
    return got;
}

/* GameActivity.download(null, null) reads the next piece of what download(url, path) opened. */
static int call(const char *method, const char *a, const char *b)
{
    JNIEnv *env = (JNIEnv *)SDL_AndroidGetJNIEnv();
    jobject activity = (jobject)SDL_AndroidGetActivity();
    if (!env || !activity) return -1;
    int result = -1;
    jclass cls = (*env)->GetObjectClass(env, activity);
    jmethodID id = (*env)->GetMethodID(env, cls, method, "(Ljava/lang/String;Ljava/lang/String;)I");
    jstring x = a ? (*env)->NewStringUTF(env, a) : NULL, y = b ? (*env)->NewStringUTF(env, b) : NULL;
    if (id) result = (*env)->CallIntMethod(env, activity, id, x, y);
    if ((*env)->ExceptionCheck(env)) { (*env)->ExceptionDescribe(env); (*env)->ExceptionClear(env); result = -1; }
    if (x) (*env)->DeleteLocalRef(env, x);
    if (y) (*env)->DeleteLocalRef(env, y);
    (*env)->DeleteLocalRef(env, cls);
    (*env)->DeleteLocalRef(env, activity);
    return result;
}
int mm6_android_download(const char *url, const char *path, int (*stop)(void *))
{
    int r = call("download", url, path);                /* 1: more to come, 0: all there, -1: no luck, -404 */
    while (r > 0) r = stop && stop(NULL) ? call("download", NULL, "") : call("download", NULL, NULL);
    return !r ? 0 : r == -404 ? 1 : 2;
}
bool mm6_android_install(const char *path) { return call("install", path, NULL) == 0; }

/* GameActivity.post() returns "200 the answer's text" (mm6_bug_post.c). */
int mm6_android_post(const char *url, const char *zip, char *out, size_t cap)
{
    JNIEnv *env = (JNIEnv *)SDL_AndroidGetJNIEnv();
    jobject activity = (jobject)SDL_AndroidGetActivity();
    if (!env || !activity) return -1;
    int status = 0;
    jclass cls = (*env)->GetObjectClass(env, activity);
    jmethodID id = (*env)->GetMethodID(env, cls, "post", "(Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;");
    jstring where = (*env)->NewStringUTF(env, url), file = (*env)->NewStringUTF(env, zip);
    jstring text = id && where && file ? (jstring)(*env)->CallObjectMethod(env, activity, id, where, file) : NULL;
    if ((*env)->ExceptionCheck(env)) { (*env)->ExceptionDescribe(env); (*env)->ExceptionClear(env); text = NULL; }
    if (text) {
        const char *s = (*env)->GetStringUTFChars(env, text, NULL);
        if (s) {
            char *rest;
            status = (int)strtol(s, &rest, 10);
            snprintf(out, cap, "%s", *rest == ' ' ? rest + 1 : rest);
            (*env)->ReleaseStringUTFChars(env, text, s);
        }
        (*env)->DeleteLocalRef(env, text);
    }
    if (where) (*env)->DeleteLocalRef(env, where);
    if (file) (*env)->DeleteLocalRef(env, file);
    (*env)->DeleteLocalRef(env, cls);
    (*env)->DeleteLocalRef(env, activity);
    return status;
}

/* ---- the start -------------------------------------------------------------------------------------------------------------------- */
/* exit() anywhere in the program: at once. Android's own drawing threads still run in this process, and the C library's clean-up of what they
 * use crashes them. The program's handlers are registered later than this one and have run by now. */
static void leave(void)
{
    fflush(NULL);
    _exit(0);
}
int SDL_main(int argc, char **argv)
{
    const char *base = getenv("MM6_BASE_DIR");          /* (GameActivity.java) */
    if (!base || !*base || strlen(base) + 2 > sizeof s_base || chdir(base)) {
        __android_log_print(ANDROID_LOG_ERROR, "MegaManNESRemix", "no folder for the app's files: %s", base ? base : "-");
        return 1;
    }
    snprintf(s_base, sizeof s_base, "%s/", base);
    char program[960];
    snprintf(program, sizeof program, "%sMegaManNESRemix", s_base);
    setenv("APPIMAGE", program, 1);
    setenv("CYC_PIN", "0", 1);                          /* a phone's fast and slow cores are the system's to give */
    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");   /* Back is the menu's key, not the way out */
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    atexit(leave);
    launcher_set_android_open_file_picker(pick_file);
    launcher_set_android_open_folder_picker(pick_folder);
    return main(argc, argv);
}
#endif

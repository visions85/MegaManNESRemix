/* For tinyfiledialogs.c, which looks for a desktop: there is none. */
#ifndef MM6_SWITCH_UTSNAME_H
#define MM6_SWITCH_UTSNAME_H
struct utsname { char sysname[16], nodename[16], release[16], version[16], machine[16]; };
static inline int uname(struct utsname *u) { (void)u; return -1; }
#endif

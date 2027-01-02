/* What the Switch's C library (newlib, libnx) leaves out, in front of every source file (tools/switch/inside.sh): the libraries below nesrecomp/
 * and recomp-ui/ stay as they are. Keep it short, every file is compiled again after a change; a missing header goes beside this one. */
#ifndef MM6_SWITCH_LIBC_GAPS_H
#define MM6_SWITCH_LIBC_GAPS_H
#include <limits.h>
#ifndef SSIZE_MAX
#define SSIZE_MAX LONG_MAX
#endif
#ifndef SA_RESTART
#define SA_RESTART 0                                    /* (no signals there) */
#endif
#endif

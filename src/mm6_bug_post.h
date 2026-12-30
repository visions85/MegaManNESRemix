/* A bug report on its way to the remix's maker (mm6_bug_post.c). */
#ifndef MM6_BUG_POST_H
#define MM6_BUG_POST_H
#include <stddef.h>
/* CycHostExtras.post_bug_report */
int mm6_bug_post(void *ctx, const char *zip, char *answer, size_t cap);
#endif

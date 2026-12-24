#ifndef MM6_KEEP_H
#define MM6_KEEP_H
/* Small variables a module carries from one hook, or one frame, to the next, in every save state. Online play steps back
 * and plays frames again, and both computers must end up with the same: a variable that stays as the undone frames left it
 * is a desync. Call it once from a constructor; a state without the entry gives the value the variable had then. */
#include "mod_runtime.h"
#include <stddef.h>
void mm6_keep(const char *id, void *var, size_t size);
#define MM6_KEEP(id, var) mm6_keep(id, &(var), sizeof(var))
#endif

/* mm6_keep.h: the savestate record "mm6.keep": "KP", 1, the number of entries, then each one's name (a length byte, no
 * terminator), size (16 bits, low first) and bytes, by name: the constructors' order is the linker's own. */
#include "mm6_keep.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAX_VARS = 128, MAX_SIZE = 1024 };   /* (the count is one byte in the record) */
static struct { const char *id; uint8_t *var, *first; uint16_t size; } s_var[MAX_VARS];
static int s_n;

void mm6_keep(const char *id, void *var, size_t size)
{
    int at = 0;
    while (at < s_n && strcmp(s_var[at].id, id) < 0) ++at;
    uint8_t *first = malloc(size);
    if (s_n >= MAX_VARS || !size || size > MAX_SIZE || strlen(id) > 63 || !first || (at < s_n && !strcmp(s_var[at].id, id))) {
        fprintf(stderr, "[keep] cannot register %s\n", id);
        abort();
    }
    memcpy(first, var, size);
    memmove(s_var + at + 1, s_var + at, (size_t)(s_n - at) * sizeof s_var[0]);
    s_var[at].id = id; s_var[at].var = var; s_var[at].first = first; s_var[at].size = (uint16_t)size;
    ++s_n;
}

static int ss_get(uint8_t *out, int cap)
{
    int n = 4;
    for (int i = 0; i < s_n; ++i) n += 3 + (int)strlen(s_var[i].id) + s_var[i].size;
    if (cap < n) return -1;
    out[0] = 'K'; out[1] = 'P'; out[2] = 1; out[3] = (uint8_t)s_n;
    uint8_t *p = out + 4;
    for (int i = 0; i < s_n; ++i) {
        const size_t l = strlen(s_var[i].id);
        *p++ = (uint8_t)l; memcpy(p, s_var[i].id, l); p += l;
        *p++ = (uint8_t)s_var[i].size; *p++ = (uint8_t)(s_var[i].size >> 8);
        memcpy(p, s_var[i].var, s_var[i].size); p += s_var[i].size;
    }
    return n;
}
/* walks the record; put: also into the variables (an unknown name or another size: left out) */
static int walk(const uint8_t *in, int len, int put)
{
    if (len < 4 || in[0] != 'K' || in[1] != 'P' || in[2] != 1) return 0;
    int at = 4;
    for (int k = 0; k < in[3]; ++k) {
        if (at >= len) return 0;
        const int l = in[at++];
        if (at + l + 2 > len) return 0;
        const char *id = (const char *)in + at;
        at += l;
        const int size = in[at] | in[at + 1] << 8;
        at += 2;
        if (at + size > len) return 0;
        for (int i = 0; put && i < s_n; ++i)
            if ((int)strlen(s_var[i].id) == l && !memcmp(s_var[i].id, id, (size_t)l) && s_var[i].size == size) memcpy(s_var[i].var, in + at, (size_t)size);
        at += size;
    }
    return at == len;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && walk(in, len, 0)); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    for (int i = 0; i < s_n; ++i) memcpy(s_var[i].var, s_var[i].first, s_var[i].size);
    return !len || walk(in, len, 1);
}
NES_MOD_CONSTRUCTOR(register_mm6_keep)
{
    nes_mod_register_savestate_hook("mm6.keep", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.keep", ss_valid);
}

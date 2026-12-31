/* Checks src/mm6_ed25519.c. cc -Isrc -o t tools/crossover/qa/ed25519_test.c src/mm6_ed25519.c
 *   t                      RFC 8032's examples (7.1, tests 1 to 3), and what must fail
 *   t KEY.hex SIG FILE     prints "good" (status 0) or "bad" (1): for comparing with OpenSSL */
#include "mm6_ed25519.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t hex(const char *s, uint8_t *out)
{
    size_t n = 0;
    for (unsigned v; s[0] && s[1] && sscanf(s, "%2x", &v) == 1; s += 2) out[n++] = (uint8_t)v;
    return n;
}
static uint8_t *load(const char *p, size_t *n)
{
    FILE *f = fopen(p, "rb");
    if (!f) exit(2);
    uint8_t *d = malloc(1 << 24);
    *n = fread(d, 1, 1 << 24, f);
    fclose(f);
    return d;
}
int main(int argc, char **argv)
{
    static const char *const v[][3] = {
        {"d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a", "",
         "e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b"},
        {"3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c", "72",
         "92a009a9f0d4cab8720e820b5f642540a2b27b5416503f8fb3762223ebdb69da085ac1e43e15996e458f3613d0f11d8c387b2eaeb4302aeeb00d291612bb0c00"},
        {"fc51cd8e6218a1a38da47ed00230f0580816ed13ba3303ac5deb911548908025", "af82",
         "6291d657deec24024827e69c3abe01a30ce548a284743a445e3680d7db5ac3ac18ff9b538d16f290ae67f760984dc6594a7c15e9716ed28dc027beceea1ec40a"}};
    uint8_t key[64], text[64], sig[64];
    int bad = 0;
    if (argc == 4) {
        size_t nk, ns, nf;
        uint8_t *k = load(argv[1], &nk), *s = load(argv[2], &ns), *f = load(argv[3], &nf);
        k[nk] = 0;
        const int ok = hex((char *)k, key) == 32 && ns == 64 && mm6_ed25519_ok(s, f, nf, key);
        puts(ok ? "good" : "bad");
        return !ok;
    }
    for (size_t i = 0; i < 3; ++i) {
        hex(v[i][0], key); hex(v[i][2], sig);
        const size_t n = hex(v[i][1], text);
        bad += !mm6_ed25519_ok(sig, text, n, key);
        for (int k = 0; k < 64; ++k) { sig[k] ^= 1; bad += mm6_ed25519_ok(sig, text, n, key); sig[k] ^= 1; }
        for (int k = 0; k < 32; ++k) { key[k] ^= 4; bad += mm6_ed25519_ok(sig, text, n, key); key[k] ^= 4; }
        text[n] = 0; bad += mm6_ed25519_ok(sig, text, n + 1, key);
    }
    memset(sig, 0, sizeof sig); bad += mm6_ed25519_ok(sig, text, 0, key);
    printf("%d wrong\n", bad);
    return bad != 0;
}

/* Ed25519: 1 when SIG is the signature of TEXT with the private half of KEY (mm6_ed25519.c). */
#ifndef MM6_ED25519_H
#define MM6_ED25519_H
#include <stddef.h>
#include <stdint.h>
int mm6_ed25519_ok(const uint8_t sig[64], const void *text, size_t n, const uint8_t key[32]);
#endif

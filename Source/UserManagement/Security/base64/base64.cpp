/* LibTomCrypt, modular cryptographic library -- Tom St Denis */
/* SPDX-License-Identifier: Unlicense */
#include "base64.h"

/**
  @file base64_decode.c
  Compliant base64 code donated by Wayne Scott (wscott@bitmover.com)
*/

// Non-URL safe variant
static const unsigned char map_base64[256] = {
    255, 255, 255, 255, 255, 255, 255, 255, 255, 253, 253, 255, 255, 253, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 253, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 62,  255, 255, 255, 63,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,
    255, 255, 255, 254, 255, 255, 255, 0,   1,   2,   3,   4,   5,   6,   7,   8,   9,   10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,
    22,  23,  24,  25,  255, 255, 255, 255, 255, 255, 26,  27,  28,  29,  30,  31,  32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,
    45,  46,  47,  48,  49,  50,  51,  255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255
};

long
base64_decode(const char* in, unsigned long inlen, unsigned char* out, unsigned long maxoutlen)
{
    unsigned long t, x, y, z;
    unsigned char c;
    int g;

    g = 0; /* '=' counter */
    for (x = y = z = t = 0; x < inlen; x++) {
        c = map_base64[(unsigned char)in[x] & 0xFF];
        if (c == 254) {
            g++;
            continue;
        }
        if (c == 253) {
            return -1;
        }
        if (c == 255) {
            return -1;
        }
        if ((g > 0)) {
            /* we only allow '=' to be at the end (strict+relaxed) */
            return -1;
        }

        t = (t << 6) | c;

        if (++y == 4) {
            if (z + 3 > maxoutlen)
                return -1;
            out[z++] = (unsigned char)((t >> 16) & 255);
            out[z++] = (unsigned char)((t >> 8) & 255);
            out[z++] = (unsigned char)(t & 255);
            y = t = 0;
        }
    }

    if (y != 0) {
        if (y == 1)
            return -1;
        t = t << (6 * (4 - y));
        if (z + y - 1 > maxoutlen)
            return -1;
        if (y >= 2)
            out[z++] = (unsigned char)((t >> 16) & 255);
        if (y == 3)
            out[z++] = (unsigned char)((t >> 8) & 255);
    }
    return static_cast<long>(z);
}

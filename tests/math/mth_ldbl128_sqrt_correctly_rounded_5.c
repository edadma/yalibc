#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
static void pe(void) { ps(errno == ERANGE ? "R " : errno == EDOM ? "D " : "0 "); }
static void pl(long long v) { printf("%lld ", v); }

int main(void) {
    static const uint64_t b[][2] = {
        {0x2e4ff47212a3c115ULL, 0x40ff761e1832dd00ULL},
        {0x0cff57165d5e9232ULL, 0xb737a8fb3aa80219ULL},
        {0x3fc7190ab6063af3ULL, 0x9d15f685812d6b06ULL},
        {0x0000257596bde3a8ULL, 0x4ed5a7960b80ddd7ULL},
        {0x25d6d34fd507a0e1ULL, 0x5bee37f6a18367dcULL},
        {0x273a9db73267a06eULL, 0x759f3bfb443b46a5ULL},
        {0x41eb57abc8963a5fULL, 0x346b44aaee0fe502ULL},
        {0x27f8168edd123604ULL, 0xf462b49e7cbafc03ULL},
        {0x70a915f02fe4d2edULL, 0x171044f0073527f8ULL},
        {0x3386a8304ba665eaULL, 0x7d9461c099688171ULL},
        {0x176b296c83709a0bULL, 0x9f2016fadb050a3eULL},
        {0x7a8b067c3adea5a0ULL, 0x360e3a6baad4fe6fULL},
        {0x2ae608b87f880339ULL, 0xa2070b55a8165954ULL},
        {0x4249839bd55b7ea6ULL, 0x0800bfc3daef1e7dULL},
        {0x54c39011e4caa5f7ULL, 0x14969ac7a41f36baULL},
        {0x502096094904ee7cULL, 0x3c0588d1ddc0f11bULL},
        {0x464882bd855a1dc5ULL, 0x5ad7d9e1ecac77f0ULL},
        {0x336e305169d0c6a2ULL, 0x59684142d7eec9c9ULL},
        {0x2a871632ebb3ea23ULL, 0x57b0c2c1518e0676ULL},
        {0x2c681729cb460c98ULL, 0x0e8d7be9e76f2007ULL},
        {0x05b6e9fc2c6c4e91ULL, 0xb7c7bcb647d03fccULL},
        {0x224d4b2c0b5559deULL, 0x902ddf3d83336f55ULL},
        {0x000017ac3642328fULL, 0x225c7e5c395a5572ULL},
        {0x4a7d68b2f05e3bf4ULL, 0x1b3ca2bb4cba1733ULL},
    };
    size_t i;
    long double ip;
    (void)ip;
    for (i = 0; i < sizeof b / sizeof b[0]; i++) {
        long double x = lb(b[i][0], b[i][1]);
        errno = 0; hq(sqrtl(x)); pe();
        nl();
    }
    return 0;
}

#include "test.h"
#include <errno.h>
static long double lb(uint64_t hi, uint64_t lo) { union { long double q; uint64_t w[2]; } x; x.w[0] = lo; x.w[1] = hi; return x.q; }
static void hq(long double v) { union { long double q; uint64_t w[2]; } x; x.q = v; printf("%016llx%016llx ", (unsigned long long)x.w[1], (unsigned long long)x.w[0]); }

#include <math.h>
static void pe(void) { ps(errno == ERANGE ? "R " : errno == EDOM ? "D " : "0 "); }
static void pl(long long v) { printf("%lld ", v); }

int main(void) {
    static const uint64_t b[][2] = {
        {0x599929b44444019dULL, 0xf81c16b54089ace8ULL},
        {0x3d3ad70ac979945aULL, 0xf399d9f7c2c13b21ULL},
        {0x643d4d3b83fd8b3bULL, 0xdc0262b680623faeULL},
        {0x4758d02c0360f890ULL, 0x44889b741692a29fULL},
        {0x00005d249de6e2e9ULL, 0xaae16ef8812bfb44ULL},
        {0x517d921e6d8b1216ULL, 0xbf77745e45a0992dULL},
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
